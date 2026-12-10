#pragma once

#include <GLFW/glfw3.h>
#include <string>
#include <utility>

namespace sya
{

class Window
{
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const noexcept;
    GLFWwindow* nativeHandle() const noexcept;
    std::pair<int, int> framebufferSize() const;

private:
    GLFWwindow* m_window{nullptr};
};

} // namespace sya
