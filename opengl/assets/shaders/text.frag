#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D uTexture;
uniform vec3 textColor;

void main()
{
    // Our font atlas is single-channel (stored in the red component).
    // We use this value as the alpha for our text color.
    float alpha = texture(uTexture, TexCoords).r;
    FragColor = vec4(1.0f, 0.0f, 1.0f, 1.0f);
    //FragColor = vec4(textColor, alpha);
}
