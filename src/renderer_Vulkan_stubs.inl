// Operations the Vulkan renderer does not implement yet: they report an error and do nothing.

static GPU_bool SDLCALL vk_SetActiveTarget(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("SetActiveTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Target* SDLCALL vk_CreateAliasTarget(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("CreateAliasTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_bool SDLCALL vk_AddDepthBuffer(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("AddDepthBuffer", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CreateImageUsingTexture(GPU_Renderer* renderer, GPU_TextureHandle handle, GPU_bool take_ownership) { (void)renderer; (void)handle; (void)take_ownership; GPU_PushErrorCode("CreateImageUsingTexture", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_TextureHandle SDLCALL vk_GetTextureHandle(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("GetTextureHandle", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static Uint32 SDLCALL vk_CreateShaderProgram(GPU_Renderer* renderer) { (void)renderer; GPU_PushErrorCode("CreateShaderProgram", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_FreeShaderProgram(GPU_Renderer* renderer, Uint32 program_object) { (void)renderer; (void)program_object; GPU_PushErrorCode("FreeShaderProgram", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static Uint32 SDLCALL vk_CompileShader_RW(GPU_Renderer* renderer, GPU_ShaderEnum shader_type, SDL_RWops* shader_source, GPU_bool free_rwops) { (void)renderer; (void)shader_type; (void)shader_source; (void)free_rwops; GPU_PushErrorCode("CompileShader_RW", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static Uint32 SDLCALL vk_CompileShader(GPU_Renderer* renderer, GPU_ShaderEnum shader_type, const char* shader_source) { (void)renderer; (void)shader_type; (void)shader_source; GPU_PushErrorCode("CompileShader", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_FreeShader(GPU_Renderer* renderer, Uint32 shader_object) { (void)renderer; (void)shader_object; GPU_PushErrorCode("FreeShader", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_AttachShader(GPU_Renderer* renderer, Uint32 program_object, Uint32 shader_object) { (void)renderer; (void)program_object; (void)shader_object; GPU_PushErrorCode("AttachShader", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_DetachShader(GPU_Renderer* renderer, Uint32 program_object, Uint32 shader_object) { (void)renderer; (void)program_object; (void)shader_object; GPU_PushErrorCode("DetachShader", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static GPU_bool SDLCALL vk_LinkShaderProgram(GPU_Renderer* renderer, Uint32 program_object) { (void)renderer; (void)program_object; GPU_PushErrorCode("LinkShaderProgram", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_ActivateShaderProgram(GPU_Renderer* renderer, Uint32 program_object, GPU_ShaderBlock* block) { (void)renderer; (void)program_object; (void)block; GPU_PushErrorCode("ActivateShaderProgram", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_DeactivateShaderProgram(GPU_Renderer* renderer) { (void)renderer; GPU_PushErrorCode("DeactivateShaderProgram", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static const char* SDLCALL vk_GetShaderMessage(GPU_Renderer* renderer) { (void)renderer; GPU_PushErrorCode("GetShaderMessage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static int SDLCALL vk_GetAttributeLocation(GPU_Renderer* renderer, Uint32 program_object, const char* attrib_name) { (void)renderer; (void)program_object; (void)attrib_name; GPU_PushErrorCode("GetAttributeLocation", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static int SDLCALL vk_GetUniformLocation(GPU_Renderer* renderer, Uint32 program_object, const char* uniform_name) { (void)renderer; (void)program_object; (void)uniform_name; GPU_PushErrorCode("GetUniformLocation", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_ShaderBlock SDLCALL vk_LoadShaderBlock(GPU_Renderer* renderer, Uint32 program_object, const char* position_name, const char* texcoord_name, const char* color_name, const char* modelViewMatrix_name) { (void)renderer; (void)program_object; (void)position_name; (void)texcoord_name; (void)color_name; (void)modelViewMatrix_name; GPU_PushErrorCode("LoadShaderBlock", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); { GPU_ShaderBlock r; memset(&r, 0, sizeof(r)); return r; } }
static void SDLCALL vk_SetShaderBlock(GPU_Renderer* renderer, GPU_ShaderBlock block) { (void)renderer; (void)block; GPU_PushErrorCode("SetShaderBlock", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetShaderImage(GPU_Renderer* renderer, GPU_Image* image, int location, int image_unit) { (void)renderer; (void)image; (void)location; (void)image_unit; GPU_PushErrorCode("SetShaderImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_GetUniformiv(GPU_Renderer* renderer, Uint32 program_object, int location, int* values) { (void)renderer; (void)program_object; (void)location; (void)values; GPU_PushErrorCode("GetUniformiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformi(GPU_Renderer* renderer, int location, int value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetUniformi", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformiv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, int* values) { (void)renderer; (void)location; (void)num_elements_per_value; (void)num_values; (void)values; GPU_PushErrorCode("SetUniformiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_GetUniformuiv(GPU_Renderer* renderer, Uint32 program_object, int location, unsigned int* values) { (void)renderer; (void)program_object; (void)location; (void)values; GPU_PushErrorCode("GetUniformuiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformui(GPU_Renderer* renderer, int location, unsigned int value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetUniformui", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformuiv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, unsigned int* values) { (void)renderer; (void)location; (void)num_elements_per_value; (void)num_values; (void)values; GPU_PushErrorCode("SetUniformuiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_GetUniformfv(GPU_Renderer* renderer, Uint32 program_object, int location, float* values) { (void)renderer; (void)program_object; (void)location; (void)values; GPU_PushErrorCode("GetUniformfv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformf(GPU_Renderer* renderer, int location, float value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetUniformf", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformfv(GPU_Renderer* renderer, int location, int num_elements_per_value, int num_values, float* values) { (void)renderer; (void)location; (void)num_elements_per_value; (void)num_values; (void)values; GPU_PushErrorCode("SetUniformfv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetUniformMatrixfv(GPU_Renderer* renderer, int location, int num_matrices, int num_rows, int num_columns, GPU_bool transpose, float* values) { (void)renderer; (void)location; (void)num_matrices; (void)num_rows; (void)num_columns; (void)transpose; (void)values; GPU_PushErrorCode("SetUniformMatrixfv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributef(GPU_Renderer* renderer, int location, float value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetAttributef", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributei(GPU_Renderer* renderer, int location, int value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetAttributei", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributeui(GPU_Renderer* renderer, int location, unsigned int value) { (void)renderer; (void)location; (void)value; GPU_PushErrorCode("SetAttributeui", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributefv(GPU_Renderer* renderer, int location, int num_elements, float* value) { (void)renderer; (void)location; (void)num_elements; (void)value; GPU_PushErrorCode("SetAttributefv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributeiv(GPU_Renderer* renderer, int location, int num_elements, int* value) { (void)renderer; (void)location; (void)num_elements; (void)value; GPU_PushErrorCode("SetAttributeiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributeuiv(GPU_Renderer* renderer, int location, int num_elements, unsigned int* value) { (void)renderer; (void)location; (void)num_elements; (void)value; GPU_PushErrorCode("SetAttributeuiv", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetAttributeSource(GPU_Renderer* renderer, int num_values, GPU_Attribute source) { (void)renderer; (void)num_values; (void)source; GPU_PushErrorCode("SetAttributeSource", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }

static void vk_set_stubs(GPU_RendererImpl* impl)
{
    impl->SetActiveTarget = &vk_SetActiveTarget;
    impl->CreateAliasTarget = &vk_CreateAliasTarget;
    impl->AddDepthBuffer = &vk_AddDepthBuffer;
    impl->CreateImageUsingTexture = &vk_CreateImageUsingTexture;
    impl->GetTextureHandle = &vk_GetTextureHandle;
    impl->CreateShaderProgram = &vk_CreateShaderProgram;
    impl->FreeShaderProgram = &vk_FreeShaderProgram;
    impl->CompileShader_RW = &vk_CompileShader_RW;
    impl->CompileShader = &vk_CompileShader;
    impl->FreeShader = &vk_FreeShader;
    impl->AttachShader = &vk_AttachShader;
    impl->DetachShader = &vk_DetachShader;
    impl->LinkShaderProgram = &vk_LinkShaderProgram;
    impl->ActivateShaderProgram = &vk_ActivateShaderProgram;
    impl->DeactivateShaderProgram = &vk_DeactivateShaderProgram;
    impl->GetShaderMessage = &vk_GetShaderMessage;
    impl->GetAttributeLocation = &vk_GetAttributeLocation;
    impl->GetUniformLocation = &vk_GetUniformLocation;
    impl->LoadShaderBlock = &vk_LoadShaderBlock;
    impl->SetShaderBlock = &vk_SetShaderBlock;
    impl->SetShaderImage = &vk_SetShaderImage;
    impl->GetUniformiv = &vk_GetUniformiv;
    impl->SetUniformi = &vk_SetUniformi;
    impl->SetUniformiv = &vk_SetUniformiv;
    impl->GetUniformuiv = &vk_GetUniformuiv;
    impl->SetUniformui = &vk_SetUniformui;
    impl->SetUniformuiv = &vk_SetUniformuiv;
    impl->GetUniformfv = &vk_GetUniformfv;
    impl->SetUniformf = &vk_SetUniformf;
    impl->SetUniformfv = &vk_SetUniformfv;
    impl->SetUniformMatrixfv = &vk_SetUniformMatrixfv;
    impl->SetAttributef = &vk_SetAttributef;
    impl->SetAttributei = &vk_SetAttributei;
    impl->SetAttributeui = &vk_SetAttributeui;
    impl->SetAttributefv = &vk_SetAttributefv;
    impl->SetAttributeiv = &vk_SetAttributeiv;
    impl->SetAttributeuiv = &vk_SetAttributeuiv;
    impl->SetAttributeSource = &vk_SetAttributeSource;
}
