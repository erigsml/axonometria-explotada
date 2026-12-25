GLSL(
in vec4 vc; in float vd; flat in float vtramo; out vec4 o;
void main() { if (vtramo > 0. && mod(vd, vtramo) > vtramo * .55) discard; o = vc; }
)
