#include "pch.h"

#include "Window.h"
#include "glad/glad.h"

#include <iostream>

Window::Window(const char* title, const int32 width, const int32 height)
    : m_title(title), m_width(width), m_height(height)
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW!"<< std::endl;
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(m_width, m_height, m_title, nullptr, nullptr);
    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD!" << std::endl;
        return;
    }

    glViewport(0, 0, m_width, m_height);
    
}

Window::~Window()
{
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

GLFWwindow* Window::GetWindow()
{
    return m_window;
}