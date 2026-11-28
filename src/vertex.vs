#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 color;
layout (location = 2) in vec2 aTexCoord;
out vec3 outColor;
out vec2 texCoord;
out float fOffset;
uniform float offset;
uniform mat4 transform;
void main()
{
    gl_Position = transform * vec4(offset*aPos.x, aPos.y, aPos.z, 1.0);
    outColor = color;
    texCoord = aTexCoord;
    fOffset = offset;
}
