#version 460 core

uniform int Width;

in vec4 mcPosition;
in vec4 ccPosition;

out vec4 FragmentColor;

void main(void)
{
    float cells = 8.0; // Número de divisões por eixo

    // 1. Model Space 
    vec3 mc_color = (mcPosition.xyz + vec3(1.0)) * 0.5;
    vec3 mc_color_cell = floor(mc_color * cells) / (cells - 1.0);

    // 2. Clip Space
    vec2 cc_color = (ccPosition.xy / ccPosition.w + vec2(1.0)) * 0.5;
    vec2 cc_color_cell = floor(cc_color * cells) / (cells - 1.0);

    FragmentColor = vec4(mc_color, 1.0);
    // FragmentColor = vec4(mc_color_cell, 1.0);
    // FragmentColor = vec4(cc_color, 0.0, 1.0);
    // FragmentColor = vec4(cc_color_ cell, 0.0, 1.0);
/** /
    // Side by side comparison
    if (gl_FragCoord.x < Width * 0.5) {
        FragmentColor = vec4(mc_color_cell, 1.0);
    } else {
        FragmentColor = vec4(cc_color_cell, 0.0, 1.0);
    }
/**/
}
