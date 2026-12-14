// Operations the Vulkan renderer does not implement yet: they report an error and do nothing.

static GPU_bool SDLCALL vk_SetActiveTarget(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("SetActiveTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Target* SDLCALL vk_CreateAliasTarget(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("CreateAliasTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_bool SDLCALL vk_AddDepthBuffer(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("AddDepthBuffer", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CreateImage(GPU_Renderer* renderer, Uint16 w, Uint16 h, GPU_FormatEnum format) { (void)renderer; (void)w; (void)h; (void)format; GPU_PushErrorCode("CreateImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CreateImageUsingTexture(GPU_Renderer* renderer, GPU_TextureHandle handle, GPU_bool take_ownership) { (void)renderer; (void)handle; (void)take_ownership; GPU_PushErrorCode("CreateImageUsingTexture", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CreateAliasImage(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("CreateAliasImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_bool SDLCALL vk_SaveImage(GPU_Renderer* renderer, GPU_Image* image, const char* filename, GPU_FileFormatEnum format) { (void)renderer; (void)image; (void)filename; (void)format; GPU_PushErrorCode("SaveImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CopyImage(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("CopyImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_UpdateImage(GPU_Renderer* renderer, GPU_Image* image, const GPU_Rect* image_rect, SDL_Surface* surface, const GPU_Rect* surface_rect) { (void)renderer; (void)image; (void)image_rect; (void)surface; (void)surface_rect; GPU_PushErrorCode("UpdateImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_UpdateImageBytes(GPU_Renderer* renderer, GPU_Image* image, const GPU_Rect* image_rect, const unsigned char* bytes, int bytes_per_row) { (void)renderer; (void)image; (void)image_rect; (void)bytes; (void)bytes_per_row; GPU_PushErrorCode("UpdateImageBytes", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static GPU_bool SDLCALL vk_ReplaceImage(GPU_Renderer* renderer, GPU_Image* image, SDL_Surface* surface, const GPU_Rect* surface_rect) { (void)renderer; (void)image; (void)surface; (void)surface_rect; GPU_PushErrorCode("ReplaceImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CopyImageFromSurface(GPU_Renderer* renderer, SDL_Surface* surface, GPU_Rect *surface_rect) { (void)renderer; (void)surface; (void)surface_rect; GPU_PushErrorCode("CopyImageFromSurface", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static GPU_Image* SDLCALL vk_CopyImageFromTarget(GPU_Renderer* renderer, GPU_Target* target) { (void)renderer; (void)target; GPU_PushErrorCode("CopyImageFromTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static SDL_Surface* SDLCALL vk_CopySurfaceFromImage(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("CopySurfaceFromImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_FreeImage(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("FreeImage", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static GPU_Target* SDLCALL vk_GetTarget(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("GetTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); return 0; }
static void SDLCALL vk_Blit(GPU_Renderer* renderer, GPU_Image* image, GPU_Rect* src_rect, GPU_Target* target, float x, float y) { (void)renderer; (void)image; (void)src_rect; (void)target; (void)x; (void)y; GPU_PushErrorCode("Blit", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_BlitRotate(GPU_Renderer* renderer, GPU_Image* image, GPU_Rect* src_rect, GPU_Target* target, float x, float y, float degrees) { (void)renderer; (void)image; (void)src_rect; (void)target; (void)x; (void)y; (void)degrees; GPU_PushErrorCode("BlitRotate", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_BlitScale(GPU_Renderer* renderer, GPU_Image* image, GPU_Rect* src_rect, GPU_Target* target, float x, float y, float scaleX, float scaleY) { (void)renderer; (void)image; (void)src_rect; (void)target; (void)x; (void)y; (void)scaleX; (void)scaleY; GPU_PushErrorCode("BlitScale", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_BlitTransform(GPU_Renderer* renderer, GPU_Image* image, GPU_Rect* src_rect, GPU_Target* target, float x, float y, float degrees, float scaleX, float scaleY) { (void)renderer; (void)image; (void)src_rect; (void)target; (void)x; (void)y; (void)degrees; (void)scaleX; (void)scaleY; GPU_PushErrorCode("BlitTransform", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_BlitTransformX(GPU_Renderer* renderer, GPU_Image* image, GPU_Rect* src_rect, GPU_Target* target, float x, float y, float pivot_x, float pivot_y, float degrees, float scaleX, float scaleY) { (void)renderer; (void)image; (void)src_rect; (void)target; (void)x; (void)y; (void)pivot_x; (void)pivot_y; (void)degrees; (void)scaleX; (void)scaleY; GPU_PushErrorCode("BlitTransformX", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_PrimitiveBatchV(GPU_Renderer* renderer, GPU_Image* image, GPU_Target* target, GPU_PrimitiveEnum primitive_type, unsigned short num_vertices, void* values, unsigned int num_indices, unsigned short* indices, GPU_BatchFlagEnum flags) { (void)renderer; (void)image; (void)target; (void)primitive_type; (void)num_vertices; (void)values; (void)num_indices; (void)indices; (void)flags; GPU_PushErrorCode("PrimitiveBatchV", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_GenerateMipmaps(GPU_Renderer* renderer, GPU_Image* image) { (void)renderer; (void)image; GPU_PushErrorCode("GenerateMipmaps", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static SDL_Color SDLCALL vk_GetPixel(GPU_Renderer* renderer, GPU_Target* target, Sint16 x, Sint16 y) { (void)renderer; (void)target; (void)x; (void)y; GPU_PushErrorCode("GetPixel", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); { SDL_Color r; memset(&r, 0, sizeof(r)); return r; } }
static void SDLCALL vk_SetImageFilter(GPU_Renderer* renderer, GPU_Image* image, GPU_FilterEnum filter) { (void)renderer; (void)image; (void)filter; GPU_PushErrorCode("SetImageFilter", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
static void SDLCALL vk_SetWrapMode(GPU_Renderer* renderer, GPU_Image* image, GPU_WrapEnum wrap_mode_x, GPU_WrapEnum wrap_mode_y) { (void)renderer; (void)image; (void)wrap_mode_x; (void)wrap_mode_y; GPU_PushErrorCode("SetWrapMode", GPU_ERROR_UNSUPPORTED_FUNCTION, "Not implemented by the Vulkan renderer yet."); }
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
    impl->CreateImage = &vk_CreateImage;
    impl->CreateImageUsingTexture = &vk_CreateImageUsingTexture;
    impl->CreateAliasImage = &vk_CreateAliasImage;
    impl->SaveImage = &vk_SaveImage;
    impl->CopyImage = &vk_CopyImage;
    impl->UpdateImage = &vk_UpdateImage;
    impl->UpdateImageBytes = &vk_UpdateImageBytes;
    impl->ReplaceImage = &vk_ReplaceImage;
    impl->CopyImageFromSurface = &vk_CopyImageFromSurface;
    impl->CopyImageFromTarget = &vk_CopyImageFromTarget;
    impl->CopySurfaceFromImage = &vk_CopySurfaceFromImage;
    impl->FreeImage = &vk_FreeImage;
    impl->GetTarget = &vk_GetTarget;
    impl->Blit = &vk_Blit;
    impl->BlitRotate = &vk_BlitRotate;
    impl->BlitScale = &vk_BlitScale;
    impl->BlitTransform = &vk_BlitTransform;
    impl->BlitTransformX = &vk_BlitTransformX;
    impl->PrimitiveBatchV = &vk_PrimitiveBatchV;
    impl->GenerateMipmaps = &vk_GenerateMipmaps;
    impl->GetPixel = &vk_GetPixel;
    impl->SetImageFilter = &vk_SetImageFilter;
    impl->SetWrapMode = &vk_SetWrapMode;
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
