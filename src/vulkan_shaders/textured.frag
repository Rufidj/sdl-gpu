#version 450
layout(set=0, binding=0) uniform sampler2D tex;
layout(location=0) in vec2 v_texcoord;
layout(location=1) in vec4 v_color;
layout(location=0) out vec4 frag;
void main() { frag = texture(tex, v_texcoord) * v_color; }
