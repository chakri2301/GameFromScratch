#version 330 core
out vec4 FragColor;
in vec3 outColor;
in vec2 texCoord;

uniform sampler2D ourTexture;// sampler2d is a integer 
void main()
{
    FragColor = texture(ourTexture, texCoord);
}
