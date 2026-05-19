#version 330 core
in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D uTexture_0;
uniform sampler2D uTexture_1;

void main()
{
  if (gl_FrontFacing) {
    FragColor = texture(uTexture_0, TexCoord);
  }
  else {
    FragColor = texture(uTexture_1, TexCoord);
  }
}
