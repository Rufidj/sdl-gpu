/* Pipelines, descriptor sets and drawing. */

static GPU_bool create_module(const uint32_t* code, size_t size, VkShaderModule* module)
{
    VkShaderModuleCreateInfo info = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
    info.codeSize = size;
    info.pCode = code;
    return vk_check(vkCreateShaderModule(vk.device, &info, NULL, module), "vkCreateShaderModule");
}

// Layouts, shaders and the index buffer shared by all quads
static GPU_bool create_draw_resources(void)
{
    VkDescriptorSetLayoutBinding binding = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, NULL };
    VkDescriptorSetLayoutCreateInfo set_layout = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
    VkPushConstantRange range = { VK_SHADER_STAGE_VERTEX_BIT, 0, 16 * sizeof(float) };
    VkPipelineLayoutCreateInfo layout = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    void* map;
    Uint16* index;
    Uint16 i;

    set_layout.bindingCount = 1;
    set_layout.pBindings = &binding;
    if(!vk_check(vkCreateDescriptorSetLayout(vk.device, &set_layout, NULL, &vk.set_layout), "vkCreateDescriptorSetLayout"))
        return GPU_FALSE;
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &vk.set_layout;
    layout.pushConstantRangeCount = 1;
    layout.pPushConstantRanges = &range;
    if(!vk_check(vkCreatePipelineLayout(vk.device, &layout, NULL, &vk.layout), "vkCreatePipelineLayout")
       || !create_module(spv_vertex, sizeof(spv_vertex), &vk.vertex)
       || !create_module(spv_textured, sizeof(spv_textured), &vk.textured)
       || !create_module(spv_untextured, sizeof(spv_untextured), &vk.untextured)
       || !create_buffer(MAX_BATCH_QUADS * 6 * sizeof(Uint16), GPU_FALSE, &vk.quad_indices, &vk.quad_indices_memory, &map))
        return GPU_FALSE;
    index = (Uint16*)map;
    for(i = 0; i < MAX_BATCH_QUADS; i++, index += 6)
    {
        index[0] = index[3] = i * 4;
        index[1] = i * 4 + 1;
        index[2] = index[4] = i * 4 + 2;
        index[5] = i * 4 + 3;
    }
    return GPU_TRUE;
}

static void destroy_draw_resources(void)
{
    int i, x, y;
    for(i = 0; i < vk.num_pipelines; i++)
        vkDestroyPipeline(vk.device, vk.pipelines[i], NULL);
    SDL_free(vk.pipelines);
    SDL_free(vk.keys);
    for(i = 0; i < vk.num_pools; i++)
        vkDestroyDescriptorPool(vk.device, vk.pools[i], NULL);
    for(i = 0; i < 4; i++)
        for(x = 0; x < 3; x++)
            for(y = 0; y < 3; y++)
                vkDestroySampler(vk.device, vk.samplers[i][x][y], NULL);
    vkDestroyShaderModule(vk.device, vk.vertex, NULL);
    vkDestroyShaderModule(vk.device, vk.textured, NULL);
    vkDestroyShaderModule(vk.device, vk.untextured, NULL);
    vkDestroyBuffer(vk.device, vk.quad_indices, NULL);
    vkFreeMemory(vk.device, vk.quad_indices_memory, NULL);
    vkDestroyPipelineLayout(vk.device, vk.layout, NULL);
    vkDestroyDescriptorSetLayout(vk.device, vk.set_layout, NULL);
}


/* ---------------------------------------------------------------- samplers and descriptor sets */

static VkSamplerAddressMode address_mode(GPU_WrapEnum wrap)
{
    if(wrap == GPU_WRAP_REPEAT)
        return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    if(wrap == GPU_WRAP_MIRRORED)
        return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
}

// The set to sample the image with its current filter and wrap modes
static VkDescriptorSet image_set(GPU_Image* image)
{
    VkTex* tex = (VkTex*)image->data;
    // 0 nearest, 1 linear, 2 linear with nearest mipmap, 3 trilinear
    int filter = image->filter_mode == GPU_FILTER_NEAREST ? 0 :
                 tex->res.levels < 2 ? 1 : image->filter_mode == GPU_FILTER_LINEAR_MIPMAP ? 3 : 2;
    int x = image->wrap_mode_x, y = image->wrap_mode_y;
    int key = filter * 9 + x * 3 + y;
    VkSampler* sampler = &vk.samplers[filter][x][y];
    VkDescriptorSetAllocateInfo alloc = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
    VkDescriptorImageInfo info = { VK_NULL_HANDLE, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_GENERAL };
    VkWriteDescriptorSet write = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    int i;

    if(tex->set != VK_NULL_HANDLE && tex->sampler_key == key)
        return tex->set;
    retire_set(tex);
    if(*sampler == VK_NULL_HANDLE)
    {
        VkSamplerCreateInfo create = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        create.magFilter = create.minFilter = filter == 0 ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
        create.mipmapMode = filter == 3 ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
        create.maxLod = filter >= 2 ? 32.0f : 0.0f;
        create.addressModeU = address_mode((GPU_WrapEnum)x);
        create.addressModeV = address_mode((GPU_WrapEnum)y);
        create.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if(!vk_check(vkCreateSampler(vk.device, &create, NULL, sampler), "vkCreateSampler"))
            return VK_NULL_HANDLE;
    }

    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &vk.set_layout;
    // Vulkan 1.0 does not allow asking a full pool: keep the count
    for(i = vk.num_pools - 1; i >= 0 && vk.pool_used[i] >= SETS_PER_POOL; i--) {}
    if(i >= 0)
    {
        alloc.descriptorPool = vk.pools[i];
        if(!vk_check(vkAllocateDescriptorSets(vk.device, &alloc, &tex->set), "vkAllocateDescriptorSets"))
            return VK_NULL_HANDLE;
    }
    else
    {
        VkDescriptorPoolSize size = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, SETS_PER_POOL };
        VkDescriptorPoolCreateInfo pool = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        pool.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        pool.maxSets = SETS_PER_POOL;
        pool.poolSizeCount = 1;
        pool.pPoolSizes = &size;
        if(vk.num_pools == MAX_DESCRIPTOR_POOLS
           || !vk_check(vkCreateDescriptorPool(vk.device, &pool, NULL, &vk.pools[vk.num_pools]), "vkCreateDescriptorPool"))
            return VK_NULL_HANDLE;
        i = vk.num_pools++;
        alloc.descriptorPool = vk.pools[i];
        if(!vk_check(vkAllocateDescriptorSets(vk.device, &alloc, &tex->set), "vkAllocateDescriptorSets"))
            return VK_NULL_HANDLE;
    }
    vk.pool_used[i]++;
    tex->set_pool = alloc.descriptorPool;
    tex->sampler_key = key;
    info.sampler = *sampler;
    info.imageView = tex->res.view;
    write.dstSet = tex->set;
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    write.pImageInfo = &info;
    vkUpdateDescriptorSets(vk.device, 1, &write, 0, NULL);
    return tex->set;
}


/* ---------------------------------------------------------------- pipelines */

static VkBlendFactor blend_factor(int func)
{
    switch(func)
    {
        case GPU_FUNC_ZERO: return VK_BLEND_FACTOR_ZERO;
        case GPU_FUNC_SRC_COLOR: return VK_BLEND_FACTOR_SRC_COLOR;
        case GPU_FUNC_DST_COLOR: return VK_BLEND_FACTOR_DST_COLOR;
        case GPU_FUNC_ONE_MINUS_SRC: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
        case GPU_FUNC_ONE_MINUS_DST: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
        case GPU_FUNC_SRC_ALPHA: return VK_BLEND_FACTOR_SRC_ALPHA;
        case GPU_FUNC_DST_ALPHA: return VK_BLEND_FACTOR_DST_ALPHA;
        case GPU_FUNC_ONE_MINUS_SRC_ALPHA: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        case GPU_FUNC_ONE_MINUS_DST_ALPHA: return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
        default: return VK_BLEND_FACTOR_ONE;
    }
}

static VkBlendOp blend_op(int equation)
{
    if(equation == GPU_EQ_SUBTRACT)
        return VK_BLEND_OP_SUBTRACT;
    if(equation == GPU_EQ_REVERSE_SUBTRACT)
        return VK_BLEND_OP_REVERSE_SUBTRACT;
    return VK_BLEND_OP_ADD;
}

static VkPipeline create_pipeline(const VkPipelineKey* key)
{
    VkPipelineShaderStageCreateInfo stages[2] = { { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO }, { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO } };
    VkVertexInputBindingDescription binding = { 0, FLOATS_PER_VERTEX * sizeof(float), VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription attributes[3] = {
        { 0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0 },
        { 1, 0, VK_FORMAT_R32G32_SFLOAT, 3 * sizeof(float) },
        { 2, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 5 * sizeof(float) } };
    VkPipelineVertexInputStateCreateInfo input = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
    VkPipelineInputAssemblyStateCreateInfo assembly = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
    VkPipelineViewportStateCreateInfo viewport = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
    VkPipelineRasterizationStateCreateInfo raster = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
    VkPipelineMultisampleStateCreateInfo multisample = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
    VkPipelineColorBlendAttachmentState attachment = { 0 };
    VkPipelineColorBlendStateCreateInfo blend = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
    VkDynamicState states[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
    VkPipelineDynamicStateCreateInfo dynamic = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
    VkGraphicsPipelineCreateInfo info = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
    VkPipeline pipeline = VK_NULL_HANDLE;

    if(key->compact)  // The layout of the shapes: x y, s t, r g b a
    {
        binding.stride = 8 * sizeof(float);
        attributes[0].format = VK_FORMAT_R32G32_SFLOAT;
        attributes[1].offset = 2 * sizeof(float);
        attributes[2].offset = 4 * sizeof(float);
    }
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vk.vertex;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = key->textured ? vk.textured : vk.untextured;
    stages[0].pName = stages[1].pName = "main";
    input.vertexBindingDescriptionCount = 1;
    input.pVertexBindingDescriptions = &binding;
    input.vertexAttributeDescriptionCount = 3;
    input.pVertexAttributeDescriptions = attributes;
    assembly.topology = (VkPrimitiveTopology)key->topology;
    viewport.viewportCount = viewport.scissorCount = 1;
    raster.polygonMode = VK_POLYGON_MODE_FILL;
    raster.lineWidth = 1.0f;
    multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    attachment.blendEnable = key->blending;
    attachment.srcColorBlendFactor = blend_factor(key->source_color);
    attachment.dstColorBlendFactor = blend_factor(key->dest_color);
    attachment.srcAlphaBlendFactor = blend_factor(key->source_alpha);
    attachment.dstAlphaBlendFactor = blend_factor(key->dest_alpha);
    attachment.colorBlendOp = blend_op(key->color_equation);
    attachment.alphaBlendOp = blend_op(key->alpha_equation);
    attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT
                              | (key->opaque ? 0 : VK_COLOR_COMPONENT_A_BIT);
    blend.attachmentCount = 1;
    blend.pAttachments = &attachment;
    dynamic.dynamicStateCount = 2;
    dynamic.pDynamicStates = states;

    info.stageCount = 2;
    info.pStages = stages;
    info.pVertexInputState = &input;
    info.pInputAssemblyState = &assembly;
    info.pViewportState = &viewport;
    info.pRasterizationState = &raster;
    info.pMultisampleState = &multisample;
    info.pColorBlendState = &blend;
    info.pDynamicState = &dynamic;
    info.layout = vk.layout;
    info.renderPass = vk.pass;
    vk_check(vkCreateGraphicsPipelines(vk.device, VK_NULL_HANDLE, 1, &info, NULL, &pipeline), "vkCreateGraphicsPipelines");
    return pipeline;
}

// 'image' is NULL for shapes, which use the blend mode of the context
static VkPipeline get_pipeline(GPU_Renderer* renderer, GPU_Image* image, GPU_Target* target, VkPrimitiveTopology topology, GPU_bool compact)
{
    GPU_Context* context = renderer->current_context_target->context;
    const GPU_BlendMode* mode = image != NULL ? &image->blend_mode : &context->shapes_blend_mode;
    VkPipelineKey key;
    int i;

    key.textured = image != NULL;
    key.compact = compact;
    key.topology = topology;
    key.blending = image != NULL ? image->use_blending != 0 : context->shapes_use_blending != 0;
    key.opaque = target_tex(target)->opaque;
    key.source_color = mode->source_color;
    key.dest_color = mode->dest_color;
    key.source_alpha = mode->source_alpha;
    key.dest_alpha = mode->dest_alpha;
    key.color_equation = mode->color_equation;
    key.alpha_equation = mode->alpha_equation;

    if(vk.last_pipeline < vk.num_pipelines && memcmp(&vk.keys[vk.last_pipeline], &key, sizeof(key)) == 0)
        return vk.pipelines[vk.last_pipeline];
    for(i = 0; i < vk.num_pipelines; i++)
    {
        if(memcmp(&vk.keys[i], &key, sizeof(key)) == 0)
        {
            vk.last_pipeline = i;
            return vk.pipelines[i];
        }
    }
    vk.keys = (VkPipelineKey*)SDL_realloc(vk.keys, (i + 1) * sizeof(key));
    vk.pipelines = (VkPipeline*)SDL_realloc(vk.pipelines, (i + 1) * sizeof(VkPipeline));
    vk.keys[i] = key;
    vk.pipelines[i] = create_pipeline(&key);
    vk.num_pipelines = i + 1;
    vk.last_pipeline = i;
    return vk.pipelines[i];
}


/* ---------------------------------------------------------------- drawing */

static void camera_matrix(GPU_Target* target, float* result)
{
    float x = 0.0f, y = 0.0f;
    GPU_MatrixIdentity(result);
    GPU_MatrixTranslate(result, -target->camera.x, -target->camera.y, -target->camera.z);
    if(target->camera.use_centered_origin)
    {
        x = target->w / 2.0f;
        y = target->h / 2.0f;
        GPU_MatrixTranslate(result, x, y, 0);
    }
    GPU_MatrixRotate(result, target->camera.angle, 0, 0, 1);
    GPU_MatrixScale(result, target->camera.zoom_x, target->camera.zoom_y, 1.0f);
    if(target->camera.use_centered_origin)
        GPU_MatrixTranslate(result, -x, -y, 0);
}

// Binds the target, its viewport, clip and matrix. Returns false when nothing would be drawn.
static GPU_bool record_state(GPU_Renderer* renderer, GPU_Target* target, VkPipeline pipeline, VkDescriptorSet set)
{
    VkTex* tex = target_tex(target);
    VkRect2D scissor = clip_area(renderer, target, tex);
    VkViewport viewport = { 0, 0, 0, 0, 0.0f, 1.0f };
    VkCommandBuffer cmd;
    float mvp[16], camera[16];
    int i;

    if(scissor.extent.width == 0 || scissor.extent.height == 0 || pipeline == VK_NULL_HANDLE
       || target->viewport.w <= 0 || target->viewport.h <= 0)
        return GPU_FALSE;

    GPU_MatrixCopy(mvp, GPU_GetTopMatrix(&target->projection_matrix));
    if(target->use_camera)
    {
        camera_matrix(target, camera);
        GPU_MultiplyAndAssign(mvp, camera);
    }
    else
        GPU_MultiplyAndAssign(mvp, GPU_GetTopMatrix(&target->view_matrix));
    GPU_MultiplyAndAssign(mvp, GPU_GetTopMatrix(&target->model_matrix));
    for(i = 0; i < 4; i++)  // Depth from [-w, w] (OpenGL) to [0, w]
        mvp[i * 4 + 2] = (mvp[i * 4 + 2] + mvp[i * 4 + 3]) * 0.5f;

    viewport.x = target->viewport.x;
    viewport.y = target->viewport.y;
    viewport.width = target->viewport.w;
    viewport.height = target->viewport.h;
    if(renderer->coordinate_mode == 0)
        viewport.y = tex->res.h - target->viewport.h - target->viewport.y;

    if(target->context != NULL)  // The window is stored upright: mirror what GL would draw
    {
        viewport.y = tex->res.h - viewport.y - viewport.height;
        for(i = 0; i < 4; i++)
            mvp[i * 4 + 1] = -mvp[i * 4 + 1];
    }

    begin_pass(tex);
    cmd = commands();
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    if(set != VK_NULL_HANDLE)
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, vk.layout, 0, 1, &set, 0, NULL);
    vkCmdPushConstants(cmd, vk.layout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(mvp), mvp);
    return GPU_TRUE;
}

static void flush_quads(void)
{
    GPU_Target* target = vk.batch.target;

    if(target == NULL)
        return;
    vk.batch.target = NULL;
    if(record_state(target->renderer, target, vk.batch.pipeline, vk.batch.set))
    {
        VkCommandBuffer cmd = commands();
        vkCmdBindVertexBuffers(cmd, 0, 1, &vk.batch.buffer, &vk.batch.offset);
        vkCmdBindIndexBuffer(cmd, vk.quad_indices, 0, VK_INDEX_TYPE_UINT16);
        vkCmdDrawIndexed(cmd, vk.batch.quads * 6, 1, 0, 0, 0);
    }
}

// Draws everything pending: only one of the two queues has something at a time
static void flush_batch(void)
{
    flush_quads();
    flush_shapes();
}

// Room for the four vertices of a textured quad, joining the pending batch when the state allows it
static float* add_quad(GPU_Renderer* renderer, GPU_Image* image, GPU_Target* target)
{
    VkDescriptorSet set = image_set(image);
    VkPipeline pipeline = get_pipeline(renderer, image, target, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, GPU_FALSE);
    VkDeviceSize size = 4 * FLOATS_PER_VERTEX * sizeof(float);  // A multiple of 16
    VkBuffer buffer;
    VkDeviceSize offset;
    float* vertices = (float*)frame_alloc(size, &buffer, &offset);

    if(vertices == NULL)
        return NULL;
    flush_shapes();
    if(vk.batch.target != target || vk.batch.pipeline != pipeline || vk.batch.set != set || vk.batch.buffer != buffer
       || offset != vk.batch.offset + vk.batch.quads * size || vk.batch.quads >= MAX_BATCH_QUADS
       || memcmp(&vk.batch.viewport, &target->viewport, sizeof(GPU_Rect)) != 0)
    {
        flush_quads();
        vk.batch.target = target;
        vk.batch.pipeline = pipeline;
        vk.batch.set = set;
        vk.batch.viewport = target->viewport;
        vk.batch.buffer = buffer;
        vk.batch.offset = offset;
        vk.batch.quads = 0;
    }
    vk.batch.quads++;
    return vertices;
}

static void quad_color(GPU_Image* image, GPU_Target* target, float* color)
{
    color[0] = image->color.r / 255.0f;
    color[1] = image->color.g / 255.0f;
    color[2] = image->color.b / 255.0f;
    color[3] = image->color.a / 255.0f;
    if(target->use_color)
    {
        color[0] *= target->color.r / 255.0f;
        color[1] *= target->color.g / 255.0f;
        color[2] *= target->color.b / 255.0f;
        color[3] *= target->color.a / 255.0f;
    }
}

static float* put_vertex(float* v, float x, float y, float s, float t, const float* color)
{
    v[0] = x; v[1] = y; v[2] = 0.0f; v[3] = s; v[4] = t;
    memcpy(v + 5, color, 4 * sizeof(float));
    return v + FLOATS_PER_VERTEX;
}
