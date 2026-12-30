#version 330 core
in vec2 vUV;

uniform sampler2D uImage;
uniform vec3 uUvScale;
uniform vec3 uUvCenter;

out vec4 FragColor;

void main()
{
    float d  = length(vUV - 0.5) * 2.0;   // 0 = center, 1 = edge
    float aa = fwidth(d);

    // Portrait over a pale yellow-green radial background
    vec3 bg  = mix(vec3(0.93, 0.95, 0.70), vec3(0.62, 0.68, 0.36), smoothstep(0.1, 0.9, d));
    vec4 tex = texture(uImage, (vUV - 0.5) * uUvScale.xy + uUvCenter.xy);
    vec3 color = mix(bg, tex.rgb, tex.a);

    float alpha = 1.0 - smoothstep(1.0 - aa, 1.0, d);
    FragColor = vec4(color, alpha);
}