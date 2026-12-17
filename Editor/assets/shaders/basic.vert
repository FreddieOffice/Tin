#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 v_FragPos;
out vec3 v_Normal;
out vec2 v_TexCoord;

uniform mat4 u_camProjection;
uniform mat4 u_camView;
uniform mat4 u_model;

void main() {
    // PVM order
    gl_Position = u_camProjection * u_camView * u_model * vec4(aPos, 1.0);

    v_FragPos = vec3(u_model * vec4(aPos, 1.0));
    v_TexCoord = aTexCoord;
    v_Normal = mat3(transpose(inverse(u_model))) * aNormal;
}
