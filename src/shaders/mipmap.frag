#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D checkerTexture;

void main() {
    FragColor = texture(checkerTexture, TexCoord);
}
