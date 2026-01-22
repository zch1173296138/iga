#version 410 core

uniform sampler2D textures[3];
uniform int idx = 0;

in vec2 TexCoord;
out vec4 outColor;
void main() {
    outColor = texture(textures[idx], TexCoord);
}