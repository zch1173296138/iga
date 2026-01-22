#version 410 core

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec2 inCoord;

out vec2 TexCoord;

void main() {

    gl_Position = proj * view * model * vec4(inPosition, 1.0);
    TexCoord = inCoord;
}