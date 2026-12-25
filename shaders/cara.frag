GLSL(
in vec3 vn; in vec4 vc, vl; out vec4 o; uniform sampler2DShadow uSombra; uniform vec3 uSol;
float sombra() {
    vec3 q = vl.xyz * .5 + .5; float s = 0;
    for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) s += texture(uSombra, vec3(q.xy + vec2(x, y) * .0004, q.z - .0012));
    return s / 9.;
}
void main() {
    float s = sombra();
    if (dot(vn, vn) < .1) { o = vec4(vc.rgb * mix(1. - .16 * vc.a, 1., s), 1); return; } float l = .60 + .50 * max(dot(vn, uSol), 0.) * mix(.25, 1., s) + .10 * max(vn.x, 0.);
    o = vec4(vc.rgb * min(l, 1.04), vc.a);
}
)
