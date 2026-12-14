/* VULKAN_SHADERS=OFF: the renderer without glslang.  The shaders of the programs cannot be compiled;
 * the renderer's own shaders are already SPIR-V. */
#include "renderer_Vulkan_glsl.h"
#include <string.h>

static void no_compiler(char* log, int log_size)
{
    if(log != NULL && log_size > 0)
    {
        strncpy(log, "SDL_gpu was built without the Vulkan shader compiler (VULKAN_SHADERS=OFF).", log_size - 1);
        log[log_size - 1] = '\0';
    }
}

int vkglsl_check(int stage, const char* source, char* log, int log_size)
{
    (void)stage;
    (void)source;
    no_compiler(log, log_size);
    return 0;
}

int vkglsl_link(const char* vertex, const char* fragment, VkGlslProgram* result, char* log, int log_size)
{
    (void)vertex;
    (void)fragment;
    memset(result, 0, sizeof(*result));
    no_compiler(log, log_size);
    return 0;
}

void vkglsl_free(VkGlslProgram* program) { (void)program; }

void vkglsl_shutdown(void) {}
