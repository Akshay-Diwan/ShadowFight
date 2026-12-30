#version 330 core
layout (location = 0) in vec4 aData;   // xy = position, zw = uv

uniform mat4 uProjection;
uniform vec3 uOffset;

out vec2 vUV;

void main()
{
    vUV = aData.zw;
    gl_Position = uProjection * vec4(aData.xy + uOffset.xy, 0.0, 1.0);
}