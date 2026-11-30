#version 460 core

in vec3 exNormal;
out vec4 FragmentColor;

uniform float Time0_1;
const float PI = 3.141592;

void main(void)
{
	vec3 N = normalize(exNormal);

  vec3 pos = max(N, 0.0);
  vec3 neg = max(-N, 0.0);

  vec3 color = vec3(
    pos.x + neg.y + neg.z,
    pos.y + neg.x + neg.z,
    pos.z + neg.x + neg.y
  );

	float k = sin(Time0_1 * 2.0 * PI);
	color *= 1.0 - 0.5 * k;

	FragmentColor = vec4(color, 1.0);
}
