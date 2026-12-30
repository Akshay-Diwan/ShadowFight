#version 330 core
in float vY;

uniform vec3 uTopColor;
uniform vec3 uBottomColor;

out vec4 FragColor;

void main()
{
    FragColor = vec4(mix(uTopColor, uBottomColor, vY), 1.0);
}
