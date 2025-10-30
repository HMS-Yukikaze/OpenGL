#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D texture1;
uniform vec3 color;


void main() {
    //FragColor = vec4(color, 1.0);
    //FragColor = texture(texture1, TexCoord);
    FragColor = texture(texture1, TexCoord) * vec4(color, 1.0);
}
