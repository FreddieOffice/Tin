#pragma once

// For use by Tin applications

// Core
#include "Tin/Core/Application.hpp"
#include "Tin/Core/Logger.hpp"
#include "Tin/Core/Platform.hpp"
#include "Tin/Core/Utils.hpp"
#include "Tin/Core/Assertions.hpp"

//// Window
#include "Tin/Core/Window/Window.hpp"
#include "Tin/Core/Window/InputHandler.hpp"

//// Math
#include "Tin/Core/Math/Color.hpp"

// Renderer
#include "Tin/Renderer/Renderer.hpp"

//// Objects
#include "Tin/Renderer/Objects/Camera.hpp"
#include "Tin/Renderer/Objects/Framebuffer.hpp"
#include "Tin/Renderer/Objects/Mesh.hpp"
#include "Tin/Renderer/Objects/Skybox.hpp"

//// Resources
#include "Tin/Renderer/Resources/Shader.hpp"
#include "Tin/Renderer/Resources/Texture.hpp"
#include "Tin/Renderer/Resources/Material.hpp"
#include "Tin/Renderer/Resources/Vertex.hpp"

// Scene
#include "Tin/Scene/Scene.hpp"
#include "Tin/Scene/SceneManager.hpp"

//// Components
#include "Tin/Scene/Components/BasicComponents.hpp"
#include "Tin/Scene/Components/LightComponents.hpp"
#include "Tin/Scene/Components/MeshRenderer.hpp"
#include "Tin/Scene/Components/Transform.hpp"

// Audio
#include "Tin/Audio/AudioEngine.hpp"
#include "Tin/Audio/Sound.hpp"
