#pragma once

#include <cstdint>
#include <vulkan/vulkan.h>

namespace sya
{

struct PhysicalDeviceSelection
{
    VkPhysicalDevice m_device;
    std::uint32_t m_queueFamilyIndex;
};

[[nodiscard]] PhysicalDeviceSelection selectPhysicalDevice(VkInstance instance, VkSurfaceKHR surface);

} // namespace sya
