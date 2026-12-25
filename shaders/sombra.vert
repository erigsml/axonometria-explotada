GLSL(
layout(location=0) in vec3 p; uniform mat4 uLuz; void main() { gl_Position = uLuz * vec4(p, 1); }
)
