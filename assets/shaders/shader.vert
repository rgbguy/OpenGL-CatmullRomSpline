#version 460 core

in vec4 aPosition;
in vec3 aColor;
in vec2 aTexCoord;
uniform mat4 uMVPMatrix;
out vec3 out_Color;
out vec2 out_TexCoord;
void main(void)
{
   gl_Position = uMVPMatrix * aPosition;
   out_Color = aColor;
   out_TexCoord = aTexCoord;
};
