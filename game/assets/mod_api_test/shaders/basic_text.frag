#version 330 core

in vec3 vTexCoord;

uniform sampler2DArray u_fontArray;
uniform vec4 u_color;

out vec4 FragColor;

void main() {
    vec4 alpha = texture(u_fontArray, vTexCoord);
    FragColor = u_color * alpha;
}
