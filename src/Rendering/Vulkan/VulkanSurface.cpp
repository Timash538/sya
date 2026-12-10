#include <VulkanSurface.hpp>
#include <stdexcept>

using namespace sya;

VulkanSurface::VulkanSurface(VkInstance _instance, GLFWwindow* window) : m_instance(_instance)
{
    const VkResult result = glfwCreateWindowSurface(m_instance, window, nullptr, &m_surface);
    if (result != VK_SUCCESS)
    {
        throw std::runtime_error{"Failed to create Vulkan surface"};
    }
}

VulkanSurface::~VulkanSurface()
{
    vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
}

VkSurfaceKHR VulkanSurface::nativeHandle() const noexcept
{
    return m_surface;
}
