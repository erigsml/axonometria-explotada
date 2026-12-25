GLSL(
layout(location=0) in vec4 a; layout(location=1) in vec4 b; layout(location=2) in vec4 c;
uniform mat4 uVP; uniform vec2 uRes; uniform float uAcerca;
out vec4 vc; out float vd; flat out float vtramo;
void main() {
    vec4 A = uVP * vec4(a.xyz, 1), B = uVP * vec4(b.xyz, 1);
    vec2 u = float(gl_VertexID & 1) * vec2(1, 0) + float(gl_VertexID >> 1) * vec2(0, 1);
    vec2 pa = A.xy * uRes * .5, pb = B.xy * uRes * .5, d = pb - pa; float l = length(d); d = l > .001 ? d / l : vec2(1, 0);
    float t = mix(-a.w * .5, l + a.w * .5, u.x);
    vec2 p = pa + d * t + vec2(-d.y, d.x) * (u.y - .5) * a.w;
    vc = c; vd = t; vtramo = b.w;
    gl_Position = vec4(p / (uRes * .5), mix(A.z, B.z, l > .001 ? clamp(t / l, 0., 1.) : 0.) - uAcerca, 1);
}
)
