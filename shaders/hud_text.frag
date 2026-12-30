#version 330 core
in vec2 vUV;

uniform sampler2D uFont;
uniform vec3 uColor;

out vec4 FragColor;

void main()
{
    FragColor = vec4(uColor, texture(uFont, vUV).r);
}