#pragma once

#include <SurfaceQueries.hpp>

namespace sya
{

struct SwapchainSettings
{
    VkSurfaceCapabilitiesKHR capabilities{};
    VkSurfaceFormatKHR surfaceFormat{};
    VkPresentModeKHR presentMode{VK_PRESENT_MODE_FIFO_KHR};
};

[[nodiscard]] SwapchainSettings chooseSwapchainSettings(VkPhysicalDevice device, VkSurfaceKHR surface);

} // namespace sya
