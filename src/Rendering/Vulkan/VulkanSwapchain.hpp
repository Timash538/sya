#pragma once
#include <vulkan/vulkan.h>
#include <SwapchainSettings.hpp>
#include <Window.hpp>


namespace sya
{
class VulkanSwapchain
{
public:
    VulkanSwapchain(VkDevice logicalDevice,
                    VkSurfaceKHR surface,
                    const SwapchainSettings& settings, const Window& window);
    ~VulkanSwapchain();

    VulkanSwapchain(const VulkanSwapchain&) = delete;
    VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;

private:
    VkSwapchainKHR swapchain{VK_NULL_HANDLE};
    VkDevice device{VK_NULL_HANDLE};
};
} // namespace sya
