#pragma once

#include <vulkan/vulkan.h>
#include <span>

namespace sya
{

class VulkanInstance
{
public:
    explicit VulkanInstance(std::span<const char* const> extensions);
    ~VulkanInstance();

    VulkanInstance(const VulkanInstance&) = delete;
    VulkanInstance& operator=(const VulkanInstance&) = delete;

    VkInstance nativeHandle() const noexcept;

private:
    VkInstance m_instance{VK_NULL_HANDLE};

    VkDebugUtilsMessengerEXT m_debugMessenger{VK_NULL_HANDLE};
    PFN_vkDestroyDebugUtilsMessengerEXT m_destroyDebugMessenger{nullptr};
};

} // namespace sya
