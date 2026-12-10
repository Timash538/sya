#pragma once

#include <cstdint>

#include <vulkan/vulkan.h>

namespace sya
{
class VulkanDevice
{
public:
    explicit VulkanDevice(VkPhysicalDevice _device, std::uint32_t _queueFamilyIndex);
    ~VulkanDevice();

    VulkanDevice(const VulkanDevice&) = delete;
    VulkanDevice& operator=(const VulkanDevice&) = delete;

    VkDevice nativeHandle() const noexcept;
    VkQueue getQueue() const noexcept;

private:
    VkDevice m_device{VK_NULL_HANDLE};
    VkQueue m_queue{VK_NULL_HANDLE};
};
} // namespace sya
