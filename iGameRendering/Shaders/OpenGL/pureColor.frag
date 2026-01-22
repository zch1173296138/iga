#version 410 core

out vec4 outColor;
in vec3 fragColor;

uniform int colorMode = 1;
uniform vec3 inputColor = vec3(0.5, 0.2, 0.8);

void main() {
    if (colorMode == 1) outColor = vec4(0.1,0.1,0.1, 1.0);
    else outColor = vec4(inputColor, 1.0);
}
