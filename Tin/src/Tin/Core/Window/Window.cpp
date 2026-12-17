#include "Tin/TinPCH.hpp"
#include "Tin/Core/Window/Window.hpp"

#include "stb/stb_image.h"

namespace Tin {
    #if !defined(TIN_DIST)

    static void GlfwErrorCallback(int32_t error, const char* description) {
        Logger::Error("GLFW error ({}): {}", error, description);
    }

    static void GlDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, [[maybe_unused]] GLsizei length, const GLchar* message, [[maybe_unused]] const void* userParam) {
        // Get the source as a string
        std::string sourceString = "";
        switch (source) {
        case GL_DEBUG_SOURCE_API: sourceString = "API"; break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM: sourceString = "Window system"; break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER: sourceString = "Shader compiler"; break;
        case GL_DEBUG_SOURCE_THIRD_PARTY: sourceString = "Third party"; break;
        case GL_DEBUG_SOURCE_APPLICATION: sourceString = "Application"; break;
        case GL_DEBUG_SOURCE_OTHER: sourceString = "Other"; break;
        }

        // Get the type as a string
        std::string typeString = "";
        switch (type) {
        case GL_DEBUG_TYPE_ERROR: typeString = "Error"; break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: typeString = "Deprecated behaviour"; break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR: typeString = "Undefined behaviour"; break;
        case GL_DEBUG_TYPE_PORTABILITY: typeString = "Portability"; break;
        case GL_DEBUG_TYPE_PERFORMANCE: typeString = "Performance"; break;
        case GL_DEBUG_TYPE_MARKER: typeString = "Marker"; break;
        case GL_DEBUG_TYPE_PUSH_GROUP: typeString = "Push group"; break;
        case GL_DEBUG_TYPE_POP_GROUP: typeString = "Pop group"; break;
        case GL_DEBUG_TYPE_OTHER: typeString = "Other"; break;
        }

        // Different log for each severity level
        std::string severityString = "";
        switch (severity) {
        case GL_DEBUG_SEVERITY_LOW:
            severityString = "Low";
            Logger::Warn("OpenGL warning ({}): {}\nSource: {}\nType: {}\nSeverity: {}", id, message, sourceString, typeString, severityString);
            break;
        case GL_DEBUG_SEVERITY_MEDIUM:
            severityString = "Medium";
            Logger::Warn("OpenGL warning ({}): {}\nSource: {}\nType: {}\nSeverity: {}", id, message, sourceString, typeString, severityString);
            break;
        case GL_DEBUG_SEVERITY_HIGH:
            severityString = "High";
            Logger::Error("OpenGL error ({}): {}\nSource: {}\nType: {}\nSeverity: {}", id, message, sourceString, typeString, severityString);
            break;
        }
    }

    #endif

    Window::Window(const WindowConfig& config) : m_config(config) {
        glfwDefaultWindowHints();

        // OpenGL context related window hints
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        // Debugging
        #if !defined(TIN_DIST)

        // GLFW error callback
        glfwSetErrorCallback(GlfwErrorCallback);

        // Create OpenGL debug context
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

        #endif

        // Get the video mode
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* videoMode = glfwGetVideoMode(monitor);

        // Configure size
        // If either coordinate is below 0, set the window size to monitor size on that axis
        if (config.size.x < 0) {
            m_config.size.x = videoMode->width;
        }
        if (config.size.y < 0) {
            m_config.size.y = videoMode->height;
        }

        // Configure position
        // If either coordinate is below 0, center the window on that axis
        if (config.position.x < 0) {
            m_config.position.x = static_cast<int32_t>((videoMode->width - m_config.size.x) / 2);
        }
        if (config.position.y < 0) {
            m_config.position.y = static_cast<int32_t>((videoMode->height - m_config.size.y) / 2);
        }

        // Window related hints
        glfwWindowHint(GLFW_VISIBLE, config.visible);
        glfwWindowHint(GLFW_MAXIMIZED, config.maximized);
        glfwWindowHint(GLFW_RESIZABLE, config.resizable);
        glfwWindowHint(GLFW_DECORATED, config.decorated);
        glfwWindowHint(GLFW_FLOATING, config.floating);

        glfwWindowHint(GLFW_POSITION_X, m_config.position.x);
        glfwWindowHint(GLFW_POSITION_Y, m_config.position.y);

        m_glfwHandle = glfwCreateWindow(m_config.size.x, m_config.size.y, config.title.c_str(), nullptr, nullptr);
        if (!m_glfwHandle) {
            Logger::Error("Failed to create window!");
            return;
        }

        Logger::Info("Window created successfully");

        // Set icon
        if (!config.icon.empty()) {
            GLFWimage image[1];

            stbi_set_flip_vertically_on_load(false); // Just in case
            image[0].pixels = stbi_load(config.icon.c_str(), &image[0].width, &image[0].height, nullptr, STBI_rgb_alpha);

            if (!image[0].pixels) {
                Logger::Error("Failed to load icon with filename {}:\n{}", config.icon, stbi_failure_reason());
            } else {
                glfwSetWindowIcon(m_glfwHandle, 1, image);
            }

            stbi_image_free(image[0].pixels);
        }

        glfwMakeContextCurrent(m_glfwHandle);
        glfwSwapInterval(config.vsync ? true : false);
        glfwPollEvents();

        // Create an OpenGL context
        int32_t version = gladLoadGL(glfwGetProcAddress);
        if (version == 0) {
            Logger::Error("Failed to create OpenGL context!");
            return;
        }

        Logger::Info("OpenGL context created successfully");

        // Print OpenGL info
		Logger::Info("OpenGL version: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
		Logger::Info("GLSL version: {}", reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION)));
		Logger::Info("OpenGL vendor: {}", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
		Logger::Info("OpenGL renderer: {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

        // Set framebuffer size and glViewport
        glfwGetFramebufferSize(m_glfwHandle, &m_framebufferSize.x, &m_framebufferSize.y);
        glViewport(0, 0, m_framebufferSize.x, m_framebufferSize.y);

        // Set up OpenGL debug context
        #if !defined(TIN_DIST)

        GLint flags{};
        glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
        if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
            // Initialize debug output
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

            // Set the debug callback
            glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
            glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
            glDebugMessageCallback(GlDebugCallback, nullptr);
        }

        #endif
    }

    Window::~Window() {
        glfwDestroyWindow(m_glfwHandle);
    }

    void Window::SwapBuffers() const {
        glfwSwapBuffers(m_glfwHandle);
    }

    void Window::Update() {
        glm::ivec2 size;
        glm::ivec2 framebufferSize;
        glm::ivec2 position;

        glfwGetWindowSize(m_glfwHandle, &size.x, &size.y);
        glfwGetFramebufferSize(m_glfwHandle, &framebufferSize.x, &framebufferSize.y);
        glfwGetWindowPos(m_glfwHandle, &position.x, &position.y);

        if (m_config.size.x != size.x || m_config.size.y != size.y) {
            m_config.size = size;
            m_framebufferSize = framebufferSize;
        }

        if (m_config.position.x != position.x || m_config.position.y != position.y) {
            m_config.position = position;
        }
    }

    bool Window::IsOpen() const {
        return !glfwWindowShouldClose(m_glfwHandle);
    }

    void Window::Close() const {
        glfwSetWindowShouldClose(m_glfwHandle, 1);
    }

    void Window::SetAttribute(WindowAttribute attribute, bool value) {
        switch (attribute) {
        case WindowAttribute::Vsync:
            glfwMakeContextCurrent(m_glfwHandle);
            glfwSwapInterval(value ? true : false);
            m_config.vsync = value;
            break;
        case WindowAttribute::Maximized:
            if (value) {
                glfwMaximizeWindow(m_glfwHandle);
            } else {
                glfwRestoreWindow(m_glfwHandle);
            }

            m_config.maximized = value;

            break;
        case WindowAttribute::Visible:
            if (value) {
                glfwShowWindow(m_glfwHandle);
            } else {
                glfwHideWindow(m_glfwHandle);
            }

            m_config.visible = value;

            break;
        case WindowAttribute::Resizable:
            glfwSetWindowAttrib(m_glfwHandle, GLFW_RESIZABLE, value);
            m_config.resizable = value;
            break;
        case WindowAttribute::Decorated:
            glfwSetWindowAttrib(m_glfwHandle, GLFW_DECORATED, value);
            m_config.decorated = value;
            break;
        case WindowAttribute::Floating:
            glfwSetWindowAttrib(m_glfwHandle, GLFW_FLOATING, value);
            m_config.floating = value;
            break;
        }
    }

    void Window::SetIcon(const std::string& filename) {
        if (filename.empty()) {
            glfwSetWindowIcon(m_glfwHandle, 0, nullptr);
        } else {
            GLFWimage image[1];

            stbi_set_flip_vertically_on_load(false);
            image[0].pixels = stbi_load(filename.c_str(), &image[0].width, &image[0].height, nullptr, STBI_rgb_alpha);

            if (!image[0].pixels) {
                Logger::Error("Failed to load icon with filename {}:\n{}", filename, stbi_failure_reason());
            } else {
                glfwSetWindowIcon(m_glfwHandle, 1, image);
            }

            stbi_image_free(image[0].pixels);
        }

        m_config.icon = filename;
    }

    void Window::SetTitle(const std::string& title) {
        glfwSetWindowTitle(m_glfwHandle, title.c_str());
        m_config.title = title;
    }

    void Window::SetSize(const glm::ivec2& size) {
        glfwSetWindowSize(m_glfwHandle, size.x, size.y);
        m_config.size = size;
    }

    void Window::SetPosition(const glm::ivec2& position) {
        glfwSetWindowPos(m_glfwHandle, position.x, position.y);
        m_config.position = position;
    }

    bool Window::GetAttribute(WindowAttribute attribute) const {
        switch (attribute) {
        case WindowAttribute::Vsync:
            return m_config.vsync;
        case WindowAttribute::Maximized:
            return m_config.maximized;
        case WindowAttribute::Visible:
            return m_config.visible;
        case WindowAttribute::Resizable:
            return m_config.resizable;
        case WindowAttribute::Decorated:
            return m_config.decorated;
        case WindowAttribute::Floating:
            return m_config.floating;
        default:
            return false;
        }
    }

    std::string Window::GetIcon() const {
        return m_config.icon;
    }

    std::string Window::GetTitle() const {
        return m_config.title;
    }

    glm::ivec2 Window::GetSize() const {
        return m_config.size;
    }

    glm::ivec2 Window::GetFramebufferSize() const {
        return m_framebufferSize;
    }

    glm::ivec2 Window::GetPosition() const {
        return m_config.position;
    }

    GLFWwindow* Window::GetGlfwHandle() const {
        return m_glfwHandle;
    }
}
