#include "Tin/TinPCH.hpp"
#include "Tin/Renderer/Resources/Material.hpp"

namespace Tin {
    Material::Material(const Color& color, std::shared_ptr<Texture> colorMap, std::shared_ptr<Texture> specularMap) : color(color), colorMap(colorMap), specularMap(specularMap) {}

    void Material::Bind(Shader& shader) const {
        shader.SetUniformVec3("u_material.color", glm::vec3(color.r, color.g, color.b));

		// Check if the material has a color map
		if (!colorMap) {
			shader.SetUniformInt("u_material.hasColorMap", 0);
		} else {
			shader.SetUniformInt("u_material.hasColorMap", 1);
            colorMap->Bind();
	        colorMap->TextureUnit(shader, "u_material.colorMap");
		}

        // Check if the material has a specular map
		if (!specularMap) {
			shader.SetUniformInt("u_material.hasSpecularMap", 0);
		} else {
			shader.SetUniformInt("u_material.hasSpecularMap", 1);
            specularMap->Bind();
	        specularMap->TextureUnit(shader, "u_material.specularMap");
		}

        shader.SetUniformFloat("u_material.specularStrength", specularStrength);
        shader.SetUniformFloat("u_material.shininess", shininess);
    }
}
