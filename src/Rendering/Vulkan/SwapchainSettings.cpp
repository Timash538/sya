#include <SwapchainSettings.hpp>

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace sya
{

SwapchainSettings chooseSwapchainSettings(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    const auto capabilities = querySurfaceCapabilities(device, surface);
    const auto formats = querySurfaceFormats(device, surface);
    const auto presentModes = querySurfacePresentModes(device, surface);

    const auto surfaceFormat = std::ranges::find_if(
        formats,
        [](const VkSurfaceFormatKHR& format)
        {
            return format.format == VK_FORMAT_B8G8R8A8_SRGB &&
                   format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        });

    if (surfaceFormat == formats.end())
    {
        throw std::runtime_error{"Surface does not support the requested BGRA sRGB format"};
    }

    const auto presentMode = std::ranges::find(presentModes, VK_PRESENT_MODE_FIFO_KHR);
    if (presentMode == presentModes.end())
    {
        throw std::runtime_error{"Surface does not support FIFO presentation mode"};
    }

    return {capabilities, *surfaceFormat, *presentMode};
}

} // namespace sya
