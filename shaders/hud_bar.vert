#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 uProjection;
uniform vec3 uPos;
uniform vec3 uSize;
uniform float uSkew;

out float vY;

void main()
{
    vec2 p = uPos.xy + aPos * uSize.xy;
    p.x += (1.0 - aPos.y) * uSkew;   // slanted ends
    vY = aPos.y;
    gl_Position = uProjection * vec4(p, 0.0, 1.0);
}