#pragma once
#include <vulkan/vulkan.h>
#include <SwapchainSettings.hpp>
#include <Window.hpp>
#include <vector>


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

    const std::vector<VkImage>& images();
    const std::vector<VkImageView>& views() const noexcept;
    VkExtent2D getExtent();

private:
    void createViews(VkFormat);

    VkSwapchainKHR m_swapchain{VK_NULL_HANDLE};
    VkDevice m_device{VK_NULL_HANDLE};
    std::vector<VkImage> m_swapchainImages;
    std::vector<VkImageView> m_swapchainViews;
    VkExtent2D m_extent{};
};

} // namespace sya
