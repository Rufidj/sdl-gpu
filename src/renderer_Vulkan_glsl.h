/* The shaders of the programs (OpenGL GLSL) compiled to the SPIR-V of Vulkan.  C interface to glslang. */
#ifndef RENDERER_VULKAN_GLSL_H__
#define RENDERER_VULKAN_GLSL_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { VKGLSL_FLOAT, VKGLSL_INT, VKGLSL_UINT, VKGLSL_SAMPLER } VkGlslKind;

typedef struct VkGlslVar
{
    char name[96];
    VkGlslKind kind;    // Booleans are VKGLSL_UINT
    int columns, rows;  // Components of a scalar or vector are rows; columns is 1
    int count;          // Array elements
    int offset;         // In the uniform block; binding of samplers; location of inputs
} VkGlslVar;

typedef struct VkGlslProgram
{
    uint32_t* code[2];  // Vertex and fragment
    size_t size[2];     // In bytes
    VkGlslVar* uniforms;
    int num_uniforms;
    VkGlslVar* inputs;
    int num_inputs;
    int block_size;
} VkGlslProgram;

// 'stage' is 0 for vertex, 1 for fragment.  On errors returns 0 and writes the log.
int vkglsl_check(int stage, const char* source, char* log, int log_size);
// The result is freed with vkglsl_free(), also after an error
int vkglsl_link(const char* vertex, const char* fragment, VkGlslProgram* result, char* log, int log_size);
void vkglsl_free(VkGlslProgram* program);
void vkglsl_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
