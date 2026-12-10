#include <VulkanDevice.hpp>

#include <stdexcept>

using namespace sya;

VulkanDevice::VulkanDevice(VkPhysicalDevice _device, std::uint32_t _queueFamilyIndex)
{
    const float queuePriority = 1.0f;

    VkDeviceQueueCreateInfo queueInfo{};
    queueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueInfo.queueFamilyIndex = _queueFamilyIndex;
    queueInfo.queueCount = 1;
    queueInfo.pQueuePriorities = &queuePriority;

    const char* requiredExtensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

    VkDeviceCreateInfo deviceInfo{};
    deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceInfo.queueCreateInfoCount = 1;
    deviceInfo.pQueueCreateInfos = &queueInfo;
    deviceInfo.enabledExtensionCount = 1;
    deviceInfo.ppEnabledExtensionNames = requiredExtensions;

    VkPhysicalDeviceVulkan13Features vulkan13Features{};
    vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

    VkPhysicalDeviceFeatures2 features{};
    features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    features.pNext = &vulkan13Features;

    vkGetPhysicalDeviceFeatures2(_device, &features);

    if (vulkan13Features.dynamicRendering != VK_TRUE)
    {
        throw std::runtime_error{"Physical device does not support dynamic rendering"};
    }

    VkPhysicalDeviceVulkan13Features enabledFeatures{};
    enabledFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    enabledFeatures.dynamicRendering = VK_TRUE;

    deviceInfo.pNext = &enabledFeatures;

    VkResult result = vkCreateDevice(_device, &deviceInfo, nullptr, &m_device);

    if (result != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create Vulkan device");
    }

    vkGetDeviceQueue(m_device, _queueFamilyIndex, 0, &m_queue);
}

VulkanDevice::~VulkanDevice()
{
    vkDestroyDevice(m_device, nullptr);
}

VkDevice VulkanDevice::nativeHandle() const noexcept
{
    return m_device;
}

VkQueue VulkanDevice::getQueue() const noexcept
{
    return m_queue;
}
