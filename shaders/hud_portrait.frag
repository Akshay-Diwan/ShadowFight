#version 330 core
in vec2 vUV;

uniform sampler2D uImage;
uniform vec3 uUvScale;

out vec4 FragColor;

void main()
{
    float d  = length(vUV - 0.5) * 2.0;   // 0 = center, 1 = edge
    float aa = fwidth(d);

    // Portrait over a pale yellow-green radial background
    vec3 bg  = mix(vec3(0.93, 0.95, 0.70), vec3(0.62, 0.68, 0.36), smoothstep(0.1, 0.9, d));
    vec4 tex = texture(uImage, (vUV - 0.5) * uUvScale.xy + 0.5);
    vec3 color = mix(bg, tex.rgb, tex.a);

    // Rings: dark, olive-bronze, dark rim
    vec3 dark = vec3(0.10, 0.08, 0.04);
    vec3 ring = mix(vec3(0.52, 0.45, 0.18), vec3(0.27, 0.22, 0.09), vUV.y);
    color = mix(color, dark, smoothstep(0.85 - aa, 0.85, d));
    color = mix(color, ring, smoothstep(0.88 - aa, 0.88, d));
    color = mix(color, dark, smoothstep(0.96 - aa, 0.96, d));

    float alpha = 1.0 - smoothstep(1.0 - aa, 1.0, d);
    FragColor = vec4(color, alpha);
}