#version 330 core

in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D backgroundTexture;
uniform float opacity;

void main()
{
    vec4 color = texture(backgroundTexture, TexCoord);

    color.a *= opacity;

    FragColor = color;
}