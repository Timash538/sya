#include <Window.hpp>
#include <stdexcept>

using namespace sya;

Window::Window(int width, int height, const std::string& title)
{
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);

    if (!m_window)
    {
        throw std::runtime_error{"Failed to initialize Window " + title};
    }
}

Window::~Window()
{
    glfwDestroyWindow(m_window);
}

bool Window::shouldClose() const noexcept
{
    return glfwWindowShouldClose(m_window) != 0;
}

GLFWwindow* Window::nativeHandle() const noexcept
{
    return m_window;
}

std::pair<int, int> Window::framebufferSize() const
{
    int width{};
    int height{};
    glfwGetFramebufferSize(m_window, &width, &height);
    return {width, height};
}
