/* Shaders of the program.  Their state works as in OpenGL: uniforms belong to each
   program, texture units are shared, and unit 0 is the image being blitted. */

static VkShader* find_shader(Uint32 id)
{
    VkShader* s;
    for(s = vk.shaders; s != NULL && s->id != id; s = s->next) {}
    return s;
}

static VkProgram* find_program(Uint32 id)
{
    VkProgram* p;
    for(p = vk.programs; p != NULL && p->id != id; p = p->next) {}
    return p;
}

static void shader_error(const char* stage, const char* text)
{
    SDL_snprintf(vk.shader_message, sizeof(vk.shader_message), "%s%s", stage, text);
}


/* ---------------------------------------------------------------- objects */

static Uint32 SDLCALL vk_CompileShader(GPU_Renderer* renderer, GPU_ShaderEnum shader_type, const char* shader_source)
{
    VkShader* shader;
    int stage = shader_type == GPU_VERTEX_SHADER ? 0 : 1;
    (void)renderer;

    vk.shader_message[0] = '\0';
    if(shader_source == NULL || (shader_type != GPU_VERTEX_SHADER && shader_type != GPU_FRAGMENT_SHADER))
    {
        shader_error("", "Only vertex and fragment shaders are supported.");
        return 0;
    }
    if(!vkglsl_check(stage, shader_source, vk.shader_message, sizeof(vk.shader_message)))
        return 0;

    shader = (VkShader*)SDL_calloc(1, sizeof(*shader));
    shader->id = ++vk.last_id;
    shader->stage = stage;
    shader->source = SDL_strdup(shader_source);
    shader->next = vk.shaders;
    vk.shaders = shader;
    return shader->id;
}

static Uint32 SDLCALL vk_CompileShader_RW(GPU_Renderer* renderer, GPU_ShaderEnum shader_type, SDL_RWops* shader_source, GPU_bool free_rwops)
{
    Uint32 result = 0;
    Sint64 size;
    char* text;

    if(shader_source == NULL)
    {
        shader_error("", "No shader source.");
        return 0;
    }
    size = SDL_RWsize(shader_source);
    if(size >= 0 && (text = (char*)SDL_calloc(1, (size_t)size + 1)) != NULL)
    {
        if(SDL_RWread(shader_source, text, 1, (size_t)size) == (size_t)size)
            result = vk_CompileShader(renderer, shader_type, text);
        else
            shader_error("", "The shader source could not be read.");
        SDL_free(text);
    }
    if(free_rwops)
        SDL_RWclose(shader_source);
    return result;
}

static void SDLCALL vk_FreeShader(GPU_Renderer* renderer, Uint32 shader_object)
{
    VkShader** link;
    VkProgram* p;
    int i;
    (void)renderer;

    for(link = &vk.shaders; *link != NULL && (*link)->id != shader_object; link = &(*link)->next) {}
    if(*link != NULL)
    {
        VkShader* shader = *link;
        *link = shader->next;
        for(p = vk.programs; p != NULL; p = p->next)
            for(i = 0; i < 2; i++)
                if(p->attached[i] == shader->id)
                    p->attached[i] = 0;
        SDL_free(shader->source);
        SDL_free(shader);
    }
}

static Uint32 SDLCALL vk_CreateShaderProgram(GPU_Renderer* renderer)
{
    VkProgram* p = (VkProgram*)SDL_calloc(1, sizeof(*p));
    (void)renderer;
    p->id = ++vk.last_id;
    p->next = vk.programs;
    vk.programs = p;
    return p->id;
}

static void SDLCALL vk_AttachShader(GPU_Renderer* renderer, Uint32 program_object, Uint32 shader_object)
{
    VkProgram* p = find_program(program_object);
    VkShader* s = find_shader(shader_object);
    (void)renderer;
    if(p == NULL || s == NULL)
        return;
    if(p->attached[s->stage] != 0 && p->attached[s->stage] != s->id)
        p->too_many = GPU_TRUE;
    p->attached[s->stage] = s->id;
}

static void SDLCALL vk_DetachShader(GPU_Renderer* renderer, Uint32 program_object, Uint32 shader_object)
{
    VkProgram* p = find_program(program_object);
    int i;
    (void)renderer;
    for(i = 0; p != NULL && i < 2; i++)
        if(p->attached[i] == shader_object)
            p->attached[i] = 0;
}

// The GPU objects of a program live until the frame that may be using them ends
static void destroy_program(VkProgram* p)
{
    VkGarbage item;
    int i, keep = 0;

    memset(&item, 0, sizeof(item));
    for(i = 0; i < vk.num_pipelines; i++)
    {
        if(vk.keys[i].program == (int)p->id)
        {
            item.pipeline = vk.pipelines[i];
            add_garbage(&item);
        }
        else
        {
            vk.keys[keep] = vk.keys[i];
            vk.pipelines[keep++] = vk.pipelines[i];
        }
    }
    vk.num_pipelines = keep;
    vk.last_pipeline = 0;
    item.pipeline = VK_NULL_HANDLE;
    if(p->layout != VK_NULL_HANDLE)
    {
        item.layout = p->layout;
        add_garbage(&item);
        p->layout = VK_NULL_HANDLE;
    }
    free_program(p);
}

static void SDLCALL vk_FreeShaderProgram(GPU_Renderer* renderer, Uint32 program_object)
{
    VkProgram** link;
    (void)renderer;

    for(link = &vk.programs; *link != NULL && (*link)->id != program_object; link = &(*link)->next) {}
    if(*link != NULL)
    {
        VkProgram* p = *link;
        flush_batch();
        if(vk.program == p)
            vk.program = NULL;
        *link = p->next;
        destroy_program(p);
    }
}

static int uniform_location(const VkProgram* p, const char* name);

static GPU_bool create_program_objects(VkProgram* p)
{
    VkDescriptorSetLayoutBinding* bindings;
    VkDescriptorSetLayoutBinding block = { 0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, NULL };
    VkDescriptorSetLayoutCreateInfo set_layout = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
    VkPipelineLayoutCreateInfo layout = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    VkDescriptorSetLayout layouts[2];
    GPU_bool ok;
    int i, n = 0;

    if(!create_module(p->glsl.code[0], p->glsl.size[0], &p->modules[0])
       || !create_module(p->glsl.code[1], p->glsl.size[1], &p->modules[1]))
        return GPU_FALSE;

    bindings = (VkDescriptorSetLayoutBinding*)SDL_calloc(p->glsl.num_uniforms + 1, sizeof(*bindings));
    for(i = 0; i < p->glsl.num_uniforms; i++)
    {
        const VkGlslVar* var = &p->glsl.uniforms[i];
        if(var->kind != VKGLSL_SAMPLER)
            continue;
        bindings[n].binding = var->offset;
        bindings[n].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        bindings[n].descriptorCount = var->count;
        bindings[n].stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        p->num_samplers += var->count;
        n++;
    }
    set_layout.bindingCount = n;
    set_layout.pBindings = bindings;
    ok = vk_check(vkCreateDescriptorSetLayout(vk.device, &set_layout, NULL, &p->sampler_layout), "vkCreateDescriptorSetLayout");
    SDL_free(bindings);

    set_layout.bindingCount = 1;
    set_layout.pBindings = &block;
    ok = ok && vk_check(vkCreateDescriptorSetLayout(vk.device, &set_layout, NULL, &p->block_layout), "vkCreateDescriptorSetLayout");
    layouts[0] = p->sampler_layout;
    layouts[1] = p->block_layout;
    layout.setLayoutCount = 2;
    layout.pSetLayouts = layouts;
    return ok && vk_check(vkCreatePipelineLayout(vk.device, &layout, NULL, &p->layout), "vkCreatePipelineLayout");
}

static GPU_bool SDLCALL vk_LinkShaderProgram(GPU_Renderer* renderer, Uint32 program_object)
{
    VkProgram* p = find_program(program_object);
    VkShader* vertex;
    VkShader* fragment;
    (void)renderer;

    vk.shader_message[0] = '\0';
    if(p == NULL || p->layout != VK_NULL_HANDLE)
        return GPU_FALSE;
    vertex = find_shader(p->attached[0]);
    fragment = find_shader(p->attached[1]);
    if(vertex == NULL || fragment == NULL || p->too_many)
    {
        shader_error("", "A program needs one vertex shader and one fragment shader.");
        return GPU_FALSE;
    }
    if(!vkglsl_link(vertex->source, fragment->source, &p->glsl, vk.shader_message, sizeof(vk.shader_message)))
        return GPU_FALSE;
    if(p->glsl.block_size > 16384)  // The size every device accepts
    {
        shader_error("", "Too many uniforms.");
        return GPU_FALSE;
    }
    if(vk.black == NULL)
    {
        static const Uint8 black[4] = { 0, 0, 0, 255 };
        flush_batch();
        vk.black = create_tex(1, 1, GPU_FALSE);
        if(vk.black == NULL)
            return GPU_FALSE;
        upload_pixels(vk.black, 0, 0, 1, 1, black, 4, 4);
    }
    p->data = (Uint8*)SDL_calloc(1, p->glsl.block_size);
    p->units = (int*)SDL_calloc(p->glsl.num_uniforms + 1, sizeof(int));
    {
        int screen = uniform_location(p, "bgd_Screen");
        p->screen_offset = screen >= 0 ? p->glsl.uniforms[screen].offset : -1;
    }
    if(create_program_objects(p))
        return GPU_TRUE;
    vkDestroyPipelineLayout(vk.device, p->layout, NULL);
    p->layout = VK_NULL_HANDLE;
    return GPU_FALSE;
}

static const char* SDLCALL vk_GetShaderMessage(GPU_Renderer* renderer)
{
    (void)renderer;
    return vk.shader_message;
}


/* ---------------------------------------------------------------- locations and activation */

static int SDLCALL vk_GetAttributeLocation(GPU_Renderer* renderer, Uint32 program_object, const char* attrib_name)
{
    VkProgram* p = find_program(program_object);
    int i;
    (void)renderer;
    for(i = 0; p != NULL && i < p->glsl.num_inputs; i++)
        if(SDL_strcmp(p->glsl.inputs[i].name, attrib_name) == 0)
            return p->glsl.inputs[i].offset;
    return -1;
}

// A location is the index of the uniform, plus the array element in the high half
static int uniform_location(const VkProgram* p, const char* name)
{
    const char* bracket = SDL_strrchr(name, '[');
    int element = 0, i;
    size_t length = SDL_strlen(name);

    if(bracket != NULL && name[length - 1] == ']')
    {
        element = SDL_atoi(bracket + 1);
        length = (size_t)(bracket - name);
    }
    for(i = 0; i < p->glsl.num_uniforms; i++)
    {
        const VkGlslVar* var = &p->glsl.uniforms[i];
        if(SDL_strlen(var->name) == length && SDL_strncmp(var->name, name, length) == 0)
            return element >= 0 && element < var->count ? (element << 16) | i : -1;
    }
    return -1;
}

static int SDLCALL vk_GetUniformLocation(GPU_Renderer* renderer, Uint32 program_object, const char* uniform_name)
{
    VkProgram* p = find_program(program_object);
    (void)renderer;
    return p != NULL && uniform_name != NULL ? uniform_location(p, uniform_name) : -1;
}

static GPU_ShaderBlock SDLCALL vk_LoadShaderBlock(GPU_Renderer* renderer, Uint32 program_object, const char* position_name, const char* texcoord_name, const char* color_name, const char* modelViewMatrix_name)
{
    GPU_ShaderBlock b;
    b.position_loc = position_name != NULL ? vk_GetAttributeLocation(renderer, program_object, position_name) : -1;
    b.texcoord_loc = texcoord_name != NULL ? vk_GetAttributeLocation(renderer, program_object, texcoord_name) : -1;
    b.color_loc = color_name != NULL ? vk_GetAttributeLocation(renderer, program_object, color_name) : -1;
    b.modelViewProjection_loc = modelViewMatrix_name != NULL ? vk_GetUniformLocation(renderer, program_object, modelViewMatrix_name) : -1;
    return b;
}

static void SDLCALL vk_ActivateShaderProgram(GPU_Renderer* renderer, Uint32 program_object, GPU_ShaderBlock* block)
{
    GPU_Context* context = renderer->current_context_target->context;
    VkProgram* p = find_program(program_object);

    if(p != NULL && p->layout == VK_NULL_HANDLE)
        return;  // Not linked
    flush_batch();
    vk.program = p;
    context->current_shader_program = p != NULL ? p->id : 0;
    if(block != NULL)
        context->current_shader_block = *block;
    else
    {
        GPU_ShaderBlock none = { -1, -1, -1, -1 };
        context->current_shader_block = none;
    }
}

static void SDLCALL vk_DeactivateShaderProgram(GPU_Renderer* renderer)
{
    vk_ActivateShaderProgram(renderer, 0, NULL);
}

static void SDLCALL vk_SetShaderBlock(GPU_Renderer* renderer, GPU_ShaderBlock block)
{
    flush_batch();
    renderer->current_context_target->context->current_shader_block = block;
}


/* ---------------------------------------------------------------- uniforms and texture units */

static void forget_unit_image(const GPU_Image* image)
{
    int i;
    for(i = 0; i < MAX_TEXTURE_UNITS; i++)
        if(vk.units[i] == image)
            vk.units[i] = NULL;
}

// The uniform of a location of the active program, for writing.  Draws the pending batch.
static const VkGlslVar* active_uniform(int location, int* element)
{
    VkProgram* p = vk.program;
    int index = location & 0xFFFF;

    if(p == NULL || location < 0 || index >= p->glsl.num_uniforms)
        return NULL;
    flush_batch();
    *element = location >> 16;
    return &p->glsl.uniforms[index];
}

static void set_components(int location, int num_elements, int num_values, const void* values, GPU_bool is_float)
{
    int element, i, j;
    const VkGlslVar* var = active_uniform(location, &element);
    Uint8* data;

    if(var == NULL || values == NULL)
        return;
    if(var->kind == VKGLSL_SAMPLER)
    {
        int unit = *(const int*)values;
        if(!is_float && unit >= 0 && unit < MAX_TEXTURE_UNITS)
            vk.program->units[location & 0xFFFF] = unit;
        return;
    }
    // As OpenGL: the setter has to match the type of the uniform
    if(var->columns != 1 || var->rows != num_elements || (var->kind == VKGLSL_FLOAT) != (is_float != 0))
        return;
    data = vk.program->data + var->offset;
    for(i = 0; i < num_values && element + i < var->count; i++)
        for(j = 0; j < num_elements; j++)  // std140: array elements are 16 bytes apart
            memcpy(data + (element + i) * (var->count > 1 ? 16 : 0) + j * 4, (const Uint8*)values + (i * num_elements + j) * 4, 4);
}

static void SDLCALL vk_SetUniformi(GPU_Renderer* renderer, int location, int value)
{
    (void)renderer;
    set_components(location, 1, 1, &value, GPU_FALSE);
}

static void SDLCALL vk_SetUniformiv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, int* values)
{
    (void)renderer;
    set_components(location, num_elements_per_value, num_values, values, GPU_FALSE);
}

static void SDLCALL vk_SetUniformui(GPU_Renderer* renderer, int location, unsigned int value)
{
    (void)renderer;
    set_components(location, 1, 1, &value, GPU_FALSE);
}

static void SDLCALL vk_SetUniformuiv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, unsigned int* values)
{
    (void)renderer;
    set_components(location, num_elements_per_value, num_values, values, GPU_FALSE);
}

static void SDLCALL vk_SetUniformf(GPU_Renderer* renderer, int location, float value)
{
    (void)renderer;
    set_components(location, 1, 1, &value, GPU_TRUE);
}

static void SDLCALL vk_SetUniformfv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, float* values)
{
    (void)renderer;
    set_components(location, num_elements_per_value, num_values, values, GPU_TRUE);
}

static void SDLCALL vk_SetUniformMatrixfv(GPU_Renderer* renderer, int location, int num_matrices, int num_rows, int num_columns, GPU_bool transpose, float* values)
{
    int element, i, c, r;
    const VkGlslVar* var = active_uniform(location, &element);
    (void)renderer;

    // The dimensions go to glUniformMatrix{rows}x{columns}fv, whose first number is the columns
    if(var == NULL || values == NULL || var->kind != VKGLSL_FLOAT || var->columns != num_rows || var->rows != num_columns)
        return;
    for(i = 0; i < num_matrices && element + i < var->count; i++)
    {
        const float* source = values + i * var->columns * var->rows;
        float* dest = (float*)(vk.program->data + var->offset) + (element + i) * var->columns * 4;
        for(c = 0; c < var->columns; c++)
            for(r = 0; r < var->rows; r++)
                dest[c * 4 + r] = transpose ? source[r * var->columns + c] : source[c * var->rows + r];
    }
}

static void get_components(Uint32 program_object, int location, void* values)
{
    VkProgram* p = find_program(program_object);
    int index = location & 0xFFFF, element = location >> 16, c, r;
    const VkGlslVar* var;

    if(p == NULL || values == NULL || location < 0 || index >= p->glsl.num_uniforms)
        return;
    var = &p->glsl.uniforms[index];
    if(var->kind == VKGLSL_SAMPLER)
    {
        *(int*)values = p->units[index];
        return;
    }
    for(c = 0; c < var->columns; c++)
        for(r = 0; r < var->rows; r++)
            memcpy((Uint8*)values + (c * var->rows + r) * 4,
                   p->data + var->offset + element * var->columns * (var->count > 1 || var->columns > 1 ? 16 : 0) + c * 16 + r * 4, 4);
}

static void SDLCALL vk_GetUniformiv(GPU_Renderer* renderer, Uint32 program_object, int location, int* values)
{
    (void)renderer;
    get_components(program_object, location, values);
}

static void SDLCALL vk_GetUniformuiv(GPU_Renderer* renderer, Uint32 program_object, int location, unsigned int* values)
{
    (void)renderer;
    get_components(program_object, location, values);
}

static void SDLCALL vk_GetUniformfv(GPU_Renderer* renderer, Uint32 program_object, int location, float* values)
{
    (void)renderer;
    get_components(program_object, location, values);
}

static void SDLCALL vk_SetShaderImage(GPU_Renderer* renderer, GPU_Image* image, int location, int image_unit)
{
    int element;
    const VkGlslVar* var = active_uniform(location, &element);
    (void)renderer;

    if(var == NULL || var->kind != VKGLSL_SAMPLER || image_unit < 0 || image_unit >= MAX_TEXTURE_UNITS)
        return;
    vk.program->units[location & 0xFFFF] = image_unit;
    vk.units[image_unit] = image;
}


/* ---------------------------------------------------------------- constant attributes */

static void set_attribute(int location, int num_elements, const void* value)
{
    if(location < 0 || location >= MAX_ATTRIBUTES || num_elements < 1 || num_elements > 4 || value == NULL)
        return;
    flush_batch();
    memcpy(vk.attributes[location], value, num_elements * 4);
}

static void SDLCALL vk_SetAttributef(GPU_Renderer* renderer, int location, float value)
{
    (void)renderer;
    set_attribute(location, 1, &value);
}

static void SDLCALL vk_SetAttributei(GPU_Renderer* renderer, int location, int value)
{
    (void)renderer;
    set_attribute(location, 1, &value);
}

static void SDLCALL vk_SetAttributeui(GPU_Renderer* renderer, int location, unsigned int value)
{
    (void)renderer;
    set_attribute(location, 1, &value);
}

static void SDLCALL vk_SetAttributefv(GPU_Renderer* renderer, int location, int num_elements, float* value)
{
    (void)renderer;
    set_attribute(location, num_elements, value);
}

static void SDLCALL vk_SetAttributeiv(GPU_Renderer* renderer, int location, int num_elements, int* value)
{
    (void)renderer;
    set_attribute(location, num_elements, value);
}

static void SDLCALL vk_SetAttributeuiv(GPU_Renderer* renderer, int location, int num_elements, unsigned int* value)
{
    (void)renderer;
    set_attribute(location, num_elements, value);
}
