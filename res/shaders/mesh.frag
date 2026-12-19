#version 330 core

in vec4 vColor;
in vec2 vTexCoord;

out vec4 FragColor;

uniform sampler2D uTexture;

void main()
{
    vec4 texColor = texture(uTexture, vTexCoord) * vColor;
    if (texColor.a < 0.01)
    {
        discard;
    }
    FragColor = texColor;
}
