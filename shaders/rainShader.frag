
#version 330 compatibility

in float rainAlpha;

out vec4 fragColor;

void main() {
    fragColor = vec4(0.65, 0.75, 0.85, rainAlpha*0.75);
}
