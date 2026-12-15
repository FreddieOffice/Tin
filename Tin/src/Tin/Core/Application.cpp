#include "Tin/TinPCH.hpp"
#include "Tin/Core/Application.hpp"

namespace Tin {
    static void GLFWErrorCallback(int32_t error, const char* description) {
        Logger::Error(std::string(description));
    }

    Application::Application() {
        // Initialize glfw
        if (!glfwInit()) {
            Logger::Error("Failed to initialize GLFW!");
            return;
        }

        Logger::Info("GLFW initialized successfully");
        glfwSetErrorCallback(GLFWErrorCallback);

        Logger::Info("Application created successfully");
    }

    Application::~Application() {
        glfwTerminate();
    }

    void Application::PollEvents() const {
        glfwPollEvents();
    }

    double Application::GetTime() const {
        return glfwGetTime();
    }
}
