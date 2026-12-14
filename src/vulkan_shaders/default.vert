#version 450
layout(push_constant) uniform P { mat4 mvp; };
layout(location=0) in vec3 position;
layout(location=1) in vec2 texcoord;
layout(location=2) in vec4 color;
layout(location=0) out vec2 v_texcoord;
layout(location=1) out vec4 v_color;
void main() { v_texcoord = texcoord; v_color = color; gl_PointSize = 1.0; gl_Position = mvp * vec4(position, 1.0); }
