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
static void SDLCALL vk_Pixel(GPU_Renderer* renderer, GPU_Target* target, float x, float y, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)color; GPU_PushErrorCode("Pixel", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Line(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)color; GPU_PushErrorCode("Line", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Arc(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float radius, float start_angle, float end_angle, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)radius; (void)start_angle; (void)end_angle; (void)color; GPU_PushErrorCode("Arc", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_ArcFilled(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float radius, float start_angle, float end_angle, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)radius; (void)start_angle; (void)end_angle; (void)color; GPU_PushErrorCode("ArcFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Circle(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float radius, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)radius; (void)color; GPU_PushErrorCode("Circle", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_CircleFilled(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float radius, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)radius; (void)color; GPU_PushErrorCode("CircleFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Ellipse(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float rx, float ry, float degrees, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)rx; (void)ry; (void)degrees; (void)color; GPU_PushErrorCode("Ellipse", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_EllipseFilled(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float rx, float ry, float degrees, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)rx; (void)ry; (void)degrees; (void)color; GPU_PushErrorCode("EllipseFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Sector(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float inner_radius, float outer_radius, float start_angle, float end_angle, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)inner_radius; (void)outer_radius; (void)start_angle; (void)end_angle; (void)color; GPU_PushErrorCode("Sector", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SectorFilled(GPU_Renderer* renderer, GPU_Target* target, float x, float y, float inner_radius, float outer_radius, float start_angle, float end_angle, SDL_Color color) { (void)renderer; (void)target; (void)x; (void)y; (void)inner_radius; (void)outer_radius; (void)start_angle; (void)end_angle; (void)color; GPU_PushErrorCode("SectorFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Tri(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, float x3, float y3, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)x3; (void)y3; (void)color; GPU_PushErrorCode("Tri", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_TriFilled(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, float x3, float y3, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)x3; (void)y3; (void)color; GPU_PushErrorCode("TriFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Rectangle(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)color; GPU_PushErrorCode("Rectangle", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_RectangleFilled(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)color; GPU_PushErrorCode("RectangleFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_RectangleRound(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, float radius, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)radius; (void)color; GPU_PushErrorCode("RectangleRound", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_RectangleRoundFilled(GPU_Renderer* renderer, GPU_Target* target, float x1, float y1, float x2, float y2, float radius, SDL_Color color) { (void)renderer; (void)target; (void)x1; (void)y1; (void)x2; (void)y2; (void)radius; (void)color; GPU_PushErrorCode("RectangleRoundFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Polygon(GPU_Renderer* renderer, GPU_Target* target, unsigned int num_vertices, float* vertices, SDL_Color color) { (void)renderer; (void)target; (void)num_vertices; (void)vertices; (void)color; GPU_PushErrorCode("Polygon", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_Polyline(GPU_Renderer* renderer, GPU_Target* target, unsigned int num_vertices, float* vertices, SDL_Color color, GPU_bool close_loop) { (void)renderer; (void)target; (void)num_vertices; (void)vertices; (void)color; (void)close_loop; GPU_PushErrorCode("Polyline", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_PolygonFilled(GPU_Renderer* renderer, GPU_Target* target, unsigned int num_vertices, float* vertices, SDL_Color color) { (void)renderer; (void)target; (void)num_vertices; (void)vertices; (void)color; GPU_PushErrorCode("PolygonFilled", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }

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
    impl->Pixel = &vk_Pixel;
    impl->Line = &vk_Line;
    impl->Arc = &vk_Arc;
    impl->ArcFilled = &vk_ArcFilled;
    impl->Circle = &vk_Circle;
    impl->CircleFilled = &vk_CircleFilled;
    impl->Ellipse = &vk_Ellipse;
    impl->EllipseFilled = &vk_EllipseFilled;
    impl->Sector = &vk_Sector;
    impl->SectorFilled = &vk_SectorFilled;
    impl->Tri = &vk_Tri;
    impl->TriFilled = &vk_TriFilled;
    impl->Rectangle = &vk_Rectangle;
    impl->RectangleFilled = &vk_RectangleFilled;
    impl->RectangleRound = &vk_RectangleRound;
    impl->RectangleRoundFilled = &vk_RectangleRoundFilled;
    impl->Polygon = &vk_Polygon;
    impl->Polyline = &vk_Polyline;
    impl->PolygonFilled = &vk_PolygonFilled;
}
