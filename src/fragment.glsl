#version 330 core
out vec4 FragColor;
in vec3 outColor;
in vec2 texCoord;

uniform sampler2D ourTexture1;
uniform sampler2D ourTexture2;
in float fOffset;
void main()
{
    FragColor = mix( texture(ourTexture2, texCoord), texture(ourTexture1, texCoord), (fOffset+1)/2 );
}
