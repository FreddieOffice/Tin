#include "Tin/TinPCH.hpp"
#include "Tin/Renderer/Resources/Material.hpp"

namespace Tin {
    Material::Material(const Color& color, std::shared_ptr<Texture> colorMap) : color(color), colorMap(colorMap) {}

    void Material::Bind(Shader& shader) const {
        shader.SetUniformVec3("u_color", glm::vec3(color.r, color.g, color.b));

		// Check if the material has a color map
		if (!colorMap) {
			shader.SetUniformInt("u_hasColorMap", 0);
		} else {
			shader.SetUniformInt("u_hasColorMap", 1);
            colorMap->Bind();
	        colorMap->TextureUnit(shader, "u_colorMap");
		}
    }
}
