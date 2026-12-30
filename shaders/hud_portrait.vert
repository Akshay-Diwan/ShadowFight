#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 uProjection;
uniform vec3 uPos;
uniform vec3 uSize;

out vec2 vUV;

void main()
{
    vUV = aPos;
    gl_Position = uProjection * vec4(uPos.xy + aPos * uSize.xy, 0.0, 1.0);
}