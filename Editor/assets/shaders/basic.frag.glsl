#version 330 core

in vec2 TexCoord;

out vec4 FragColor;

// Material uniforms
uniform vec3 u_color;
uniform sampler2D u_colorMap;

uniform bool u_hasColorMap;

void main() {
    vec4 finalColor;

    if (u_hasColorMap) {
        finalColor = texture(u_colorMap, TexCoord) * vec4(u_color, 1.0);
    }
    else {
        finalColor = vec4(u_color, 1.0);
    }

    FragColor = finalColor;
}
