#version 450
layout(location=1) in vec4 v_color;
layout(location=0) out vec4 frag;
void main() { frag = v_color; }
