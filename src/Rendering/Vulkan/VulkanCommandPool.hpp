#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <cstdint>

namespace sya
{

class VulkanCommandPool
{
public:
    VulkanCommandPool(VkDevice _device, std::uint32_t queueFamilyIndex, std::uint32_t count);
    ~VulkanCommandPool();

    VulkanCommandPool(const VulkanCommandPool&) = delete;
    VulkanCommandPool& operator=(const VulkanCommandPool&) = delete;

    const std::vector<VkCommandBuffer>& getCommandBuffers() const noexcept;

private:
    void allocateCommandBuffers(std::uint32_t count);

    VkCommandPool m_commandPool{VK_NULL_HANDLE};
    std::vector<VkCommandBuffer> m_commandBuffers{};
    VkDevice m_device;
};

} // namespace sya
