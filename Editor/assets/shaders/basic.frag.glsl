#version 330 core

in vec3 v_FragPos;
in vec3 v_Normal;
in vec2 v_TexCoord;

out vec4 FragColor;

// Material uniforms
struct Material {
    vec3 color;
    sampler2D colorMap;
    sampler2D specularMap;

    bool hasColorMap;
    bool hasSpecularMap;

    float specularStrength;
    float shininess;
};

uniform Material u_material;

// Light uniforms
uniform float u_ambientStrength;
uniform vec3 u_lightDirection; // Only directional light for now
uniform vec3 u_lightColor;
uniform float u_lightIntensity;

uniform vec3 u_camPosition;

void main() {
    vec4 finalColor;

    // Lighting base for phong lighting model
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    // Calculations for diffuse lighting
    vec3 norm = normalize(v_Normal);
    vec3 lightDirection = normalize(-u_lightDirection); // u_lightPosition - v_FragPos
    float diff = max(dot(norm, lightDirection), 0.0);

    // Calculations for specular lighting
    vec3 viewDirection = normalize(u_camPosition - v_FragPos);
    vec3 reflectDirection = reflect(-lightDirection, norm);
    float spec = pow(max(dot(viewDirection, reflectDirection), 0.0), u_material.shininess);

    // Material
    vec4 matColor = vec4(u_material.color, 1.0);

    // Color (albedo) map
    if (u_material.hasColorMap) {
        matColor *= texture(u_material.colorMap, v_TexCoord);
    }

    // Calculate all 3
    ambient = u_ambientStrength * u_lightColor * matColor.rgb;
    diffuse = diff * u_lightColor * u_lightIntensity * matColor.rgb;
    specular = u_material.specularStrength * spec * u_lightColor;

    // If specular map is present add it onto the specular calculations
    if (u_material.hasSpecularMap) {
        specular *= vec3(texture(u_material.specularMap, v_TexCoord)).r; // r is grayscale
    }

    finalColor = vec4(ambient + diffuse + specular, 1.0);

    FragColor = finalColor;
}
