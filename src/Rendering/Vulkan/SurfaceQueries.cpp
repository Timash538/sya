#include <SurfaceQueries.hpp>

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace sya
{

VkSurfaceCapabilitiesKHR querySurfaceCapabilities(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    VkSurfaceCapabilitiesKHR capabilities{};
    const VkResult result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &capabilities);

    if (result != VK_SUCCESS)
    {
        throw std::runtime_error{"Failed to query Vulkan surface capabilities"};
    }

    return capabilities;
}

std::vector<VkSurfaceFormatKHR> querySurfaceFormats(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    while (true)
    {
        std::uint32_t count{};
        VkResult result = vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &count, nullptr);

        if (result != VK_SUCCESS)
        {
            throw std::runtime_error{"Failed to query Vulkan surface formats"};
        }

        if (count == 0)
            throw std::runtime_error{"Surface returned no formats"};

        std::vector<VkSurfaceFormatKHR> formats(count);

        result = vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &count, formats.data());

        if (result == VK_INCOMPLETE)
        {
            continue;
        }

        if (result != VK_SUCCESS)
        {
            throw std::runtime_error{"Failed to query Vulkan surface formats"};
        }
        formats.resize(count);
        
        return formats;
    }
}

std::vector<VkPresentModeKHR> querySurfacePresentModes(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    while (true)
    {
        std::uint32_t count{};
        VkResult result = vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &count, nullptr);

        if (result != VK_SUCCESS)
        {
            throw std::runtime_error{"Failed to query Vulkan surface present modes"};
        }

        if (count == 0)
            throw std::runtime_error{"Surface returned no present modes"};

        std::vector<VkPresentModeKHR> modes(count);

        result = vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &count, modes.data());

        if (result == VK_INCOMPLETE)
        {
            continue;
        }

        if (result != VK_SUCCESS)
        {
            throw std::runtime_error{"Failed to query Vulkan surface present modes"};
        }
        modes.resize(count);
        return modes;
    }
}

} // namespace sya
