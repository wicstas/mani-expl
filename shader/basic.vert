#version 450 core

layout(location = 0) in vec2 in_pos;
out vec2 p;

void main() {
  gl_Position = vec4(in_pos, 0, 1);
  p = (in_pos + vec2(1.0)) / 2;
}