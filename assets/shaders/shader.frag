#version 460 core

in vec3 out_Color;
in vec2 out_TexCoord;
out vec4 FragColor;
uniform sampler2D uTexture;
void main(void)
{
   vec4 texColor = texture(uTexture, out_TexCoord);
   FragColor = texColor;
};
