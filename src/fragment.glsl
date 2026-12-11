#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 normal;

uniform vec3 objColor;
uniform vec3 lightColor;
uniform vec3 lightPos;

void main()
{
    vec3 ray = normalize(lightPos - FragPos);
    float cosVal = dot(ray, normalize(normal));
    float ambientStrength = 0.2f;
    vec3 diffuse = max(cosVal, 0.0f) * lightColor;
    vec3 ambient = ambientStrength * lightColor;
    FragColor = vec4(objColor * ( diffuse), 1.0f);
}
