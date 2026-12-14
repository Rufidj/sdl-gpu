/* The shaders of the programs (OpenGL GLSL) compiled to the SPIR-V of Vulkan with glslang.

   The source is the one given to the OpenGL renderers: loose uniforms, attribute, varying,
   texture2D() and gl_FragColor work.  Loose uniforms are gathered in one block (set 1);
   samplers go to set 0.

   'bgd_Screen' adapts the results to the storage of the target: x mirrors gl_Position
   (the window is stored upright), y and z give gl_FragCoord.y as OpenGL counts it. */

#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <glslang/SPIRV/GlslangToSpv.h>
#include <SDL_stdinc.h>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "renderer_Vulkan_glsl.h"

static bool initialized = false;

static const EShMessages messages = EShMessages(EShMsgSpvRules | EShMsgVulkanRules);

static std::string upgrade(const std::string& source, bool vertex)
{
    std::istringstream in(source);
    std::string line, body;
    bool frag_color = source.find("gl_FragColor") != std::string::npos;
    bool frag_data = source.find("gl_FragData") != std::string::npos;

    while(std::getline(in, line))
    {
        size_t start = line.find_first_not_of(" \t");
        bool version = start != std::string::npos && line.compare(start, 8, "#version") == 0;
        body += (version ? std::string() : line) + "\n";
    }

    // The helpers come before the source: a uniform called "texture" does not hide them
    std::string head = "#version 450\nuniform vec4 bgd_Screen;\n"
                       "vec4 bgd_tex2D(sampler2D s, vec2 p) { return texture(s, p); }\n";
    if(vertex)
    {
        head += "#define attribute in\n#define varying out\n";
        if(body.find("gl_PointSize") == std::string::npos)
            body = body + "#undef main\nvoid main() { gl_PointSize = 1.0; bgd_main(); ";
        else
            body = body + "#undef main\nvoid main() { bgd_main(); ";
        // Mirror for the window, and depth from [-w, w] (OpenGL) to [0, w]
        body += "gl_Position.y *= bgd_Screen.x; gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5; }\n";
        head += "#define main bgd_main\n";
    }
    else
    {
        head += "vec4 bgd_tex2D(sampler2D s, vec2 p, float b) { return texture(s, p, b); }\n#define varying in\n";
        if(frag_color)
            head += "layout(location = 0) out vec4 bgd_FragColor;\n#define gl_FragColor bgd_FragColor\n";
        else if(frag_data)
            head += "layout(location = 0) out vec4 bgd_FragData[1];\n#define gl_FragData bgd_FragData\n";
        if(body.find("gl_FragCoord") != std::string::npos)
        {
            head += "vec4 bgd_coord() { return vec4(gl_FragCoord.x, bgd_Screen.y + bgd_Screen.z * gl_FragCoord.y, gl_FragCoord.zw); }\n"
                    "#define gl_FragCoord bgd_coord()\n";
        }
    }
    head += "#define texture2D bgd_tex2D\n#line 1\n";
    return head + body;
}

static void set_log(char* log, int log_size, const char* text)
{
    SDL_strlcpy(log, text, log_size);
}

// The caller owns the shader; 'code' has to live while the shader does
static glslang::TShader* parse(int stage, const std::string& code, char* log, int log_size)
{
    const EShLanguage language = stage == 0 ? EShLangVertex : EShLangFragment;
    const char* text = code.c_str();

    if(!initialized)
        initialized = glslang::InitializeProcess();

    glslang::TShader* shader = new glslang::TShader(language);
    shader->setStrings(&text, 1);
    shader->setEnvInput(glslang::EShSourceGlsl, language, glslang::EShClientVulkan, 100);
    shader->setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
    shader->setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);
    shader->setEnvInputVulkanRulesRelaxed();
    shader->setAutoMapBindings(true);
    shader->setAutoMapLocations(true);
    shader->setGlobalUniformBlockName("bgd_uniforms");
    shader->setGlobalUniformSet(1);
    shader->setGlobalUniformBinding(0);
    if(!shader->parse(GetDefaultResources(), 450, false, messages))
    {
        set_log(log, log_size, shader->getInfoLog());
        delete shader;
        return NULL;
    }
    return shader;
}

static void set_type(VkGlslVar* var, int gl_type)
{
    var->columns = 1;
    var->rows = 1;
    var->kind = VKGLSL_FLOAT;
    if(gl_type == 0x1406)  // float
        return;
    if(gl_type >= 0x8B50 && gl_type <= 0x8B52)  // vec
        var->rows = gl_type - 0x8B50 + 2;
    else if(gl_type == 0x1404)  // int
        var->kind = VKGLSL_INT;
    else if(gl_type >= 0x8B53 && gl_type <= 0x8B55)
        var->kind = VKGLSL_INT, var->rows = gl_type - 0x8B53 + 2;
    else if(gl_type == 0x1405 || gl_type == 0x8B56)  // uint, bool
        var->kind = VKGLSL_UINT;
    else if(gl_type >= 0x8DC6 && gl_type <= 0x8DC8)
        var->kind = VKGLSL_UINT, var->rows = gl_type - 0x8DC6 + 2;
    else if(gl_type >= 0x8B57 && gl_type <= 0x8B59)  // bvec
        var->kind = VKGLSL_UINT, var->rows = gl_type - 0x8B57 + 2;
    else if(gl_type >= 0x8B5A && gl_type <= 0x8B5C)  // square matrices
        var->rows = var->columns = gl_type - 0x8B5A + 2;
    else if(gl_type >= 0x8B65 && gl_type <= 0x8B6A)
    {
        static const int size[6][2] = { {2, 3}, {2, 4}, {3, 2}, {3, 4}, {4, 2}, {4, 3} };
        var->columns = size[gl_type - 0x8B65][0];
        var->rows = size[gl_type - 0x8B65][1];
    }
    else
        var->kind = VKGLSL_SAMPLER;
}

static bool set_name(VkGlslVar* var, std::string name)
{
    if(name.size() > 3 && name.compare(name.size() - 3, 3, "[0]") == 0)
        name.resize(name.size() - 3);
    return SDL_strlcpy(var->name, name.c_str(), sizeof(var->name)) < sizeof(var->name);
}

static void reflect(glslang::TProgram& program, VkGlslProgram* result)
{
    int i, count = program.getNumUniformVariables();

    result->uniforms = (VkGlslVar*)SDL_calloc(count + 1, sizeof(VkGlslVar));
    for(i = 0; i < count; i++)
    {
        const glslang::TObjectReflection& u = program.getUniform(i);
        VkGlslVar* var = &result->uniforms[result->num_uniforms];
        set_type(var, u.glDefineType);
        var->count = u.size > 0 ? u.size : 1;
        var->offset = var->kind == VKGLSL_SAMPLER ? u.getBinding() : u.offset;
        if(var->offset >= 0 && set_name(var, u.name))
            result->num_uniforms++;
    }
    for(i = 0; i < program.getNumUniformBlocks(); i++)
    {
        if(program.getUniformBlock(i).name == "bgd_uniforms")
            result->block_size = program.getUniformBlock(i).size;
    }

    count = program.getNumPipeInputs();
    result->inputs = (VkGlslVar*)SDL_calloc(count + 1, sizeof(VkGlslVar));
    for(i = 0; i < count; i++)
    {
        const glslang::TObjectReflection& in = program.getPipeInput(i);
        VkGlslVar* var = &result->inputs[result->num_inputs];
        set_type(var, in.glDefineType);
        var->count = 1;
        var->offset = in.layoutLocation();
        if(var->offset >= 0 && in.name.compare(0, 3, "gl_") != 0 && set_name(var, in.name))
            result->num_inputs++;
    }
}

extern "C" int vkglsl_check(int stage, const char* source, char* log, int log_size)
{
    std::string code = upgrade(source, stage == 0);
    glslang::TShader* shader = parse(stage, code, log, log_size);
    delete shader;
    return shader != NULL;
}

extern "C" int vkglsl_link(const char* vertex, const char* fragment, VkGlslProgram* result, char* log, int log_size)
{
    std::string code[2] = { upgrade(vertex, true), upgrade(fragment, false) };
    glslang::TShader* shaders[2] = { NULL, NULL };
    int ok = 0, i;

    SDL_memset(result, 0, sizeof(*result));
    for(i = 0; i < 2; i++)
        shaders[i] = parse(i, code[i], log, log_size);

    if(shaders[0] != NULL && shaders[1] != NULL)
    {
        glslang::TProgram program;  // Destroyed before the shaders, as glslang requires
        program.addShader(shaders[0]);
        program.addShader(shaders[1]);
        // The GLSL resolver gives the varyings of both stages the same location by name
        std::unique_ptr<glslang::TIoMapper> mapper(glslang::GetGlslIoMapper());
        if(!program.link(messages) || !program.mapIO(program.getGlslIoResolver(EShLangVertex), mapper.get()))
            set_log(log, log_size, program.getInfoLog());
        else
        {
            program.buildReflection();
            reflect(program, result);
            for(i = 0; i < 2; i++)
            {
                std::vector<unsigned int> spirv;
                glslang::GlslangToSpv(*program.getIntermediate(i == 0 ? EShLangVertex : EShLangFragment), spirv);
                result->size[i] = spirv.size() * sizeof(unsigned int);
                result->code[i] = (uint32_t*)SDL_malloc(result->size[i]);
                SDL_memcpy(result->code[i], spirv.data(), result->size[i]);
            }
            ok = 1;
        }
    }
    delete shaders[0];
    delete shaders[1];
    return ok;
}

extern "C" void vkglsl_free(VkGlslProgram* program)
{
    SDL_free(program->code[0]);
    SDL_free(program->code[1]);
    SDL_free(program->uniforms);
    SDL_free(program->inputs);
    SDL_memset(program, 0, sizeof(*program));
}

extern "C" void vkglsl_shutdown(void)
{
    if(initialized)
        glslang::FinalizeProcess();
    initialized = false;
}
