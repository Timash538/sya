#pragma once

#include <SurfaceQueries.hpp>

namespace sya
{

struct SwapchainSettings
{
    VkSurfaceCapabilitiesKHR m_capabilities{};
    VkSurfaceFormatKHR m_surfaceFormat{};
    VkPresentModeKHR m_presentMode{VK_PRESENT_MODE_FIFO_KHR};
};

[[nodiscard]] SwapchainSettings chooseSwapchainSettings(VkPhysicalDevice device, VkSurfaceKHR surface);

} // namespace sya
