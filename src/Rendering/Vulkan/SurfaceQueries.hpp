#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace sya
{

[[nodiscard]] VkSurfaceCapabilitiesKHR querySurfaceCapabilities(VkPhysicalDevice device, VkSurfaceKHR surface);

[[nodiscard]] std::vector<VkSurfaceFormatKHR> querySurfaceFormats(VkPhysicalDevice device, VkSurfaceKHR surface);

[[nodiscard]] std::vector<VkPresentModeKHR> querySurfacePresentModes(VkPhysicalDevice device, VkSurfaceKHR surface);

} // namespace sya
