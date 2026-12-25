GLSL(
layout(location=0) in vec3 p; layout(location=1) in vec3 n; layout(location=2) in vec4 c;
uniform mat4 uVP, uLuz; out vec3 vn; out vec4 vc, vl;
void main() { vn = n; vc = c; vl = uLuz * vec4(p + n * .05, 1); gl_Position = uVP * vec4(p, 1); }
)
