#version 460 core

in vec3 exNormal;
out vec4 FragmentColor;

void main(void)
{
    vec3 N = normalize(exNormal);
/** /
    vec3 color = (N + vec3(1.0)) * 0.5;
/**/
    vec3 pos = max(N, 0.0);
    vec3 neg = max(-N, 0.0);

    vec3 color = vec3(
        pos.x + neg.y + neg.z,
        pos.y + neg.x + neg.z,
        pos.z + neg.x + neg.y
    );
/**/
    FragmentColor = vec4(color, 1.0);
}
