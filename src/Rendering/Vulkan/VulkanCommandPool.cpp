#include <VulkanCommandPool.hpp>

#include <cstdint>
#include <stdexcept>

using namespace sya;

VulkanCommandPool::VulkanCommandPool(VkDevice _device, std::uint32_t queueFamilyIndex, std::uint32_t count)
    : device(_device)
{
    VkCommandPoolCreateInfo cpInfo{};
    cpInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    cpInfo.queueFamilyIndex = queueFamilyIndex;
    VkResult result = vkCreateCommandPool(device, &cpInfo, nullptr, &commandPool);

    if (result != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create command pool");
    }
    try
    {
        allocateCommandBuffers(count);
    }
    catch (...)
    {
        vkDestroyCommandPool(device, commandPool, nullptr);
        commandBuffers.clear();
        throw;
    }
}

VulkanCommandPool::~VulkanCommandPool()
{
    if (commandPool != VK_NULL_HANDLE)
    {
        vkDestroyCommandPool(device, commandPool, nullptr);
    }
}

void VulkanCommandPool::allocateCommandBuffers(std::uint32_t count)
{
    if (count == 0)
    {
        throw std::invalid_argument{"Command buffer count must be nonzero"};
    }
    if (!commandBuffers.empty())
    {
        throw std::logic_error{"Command buffers have already been allocated"};
    }
    VkCommandBufferAllocateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    bufferInfo.commandPool = commandPool;
    bufferInfo.commandBufferCount = count;
    bufferInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

    commandBuffers.resize(count);

    VkResult result = vkAllocateCommandBuffers(device, &bufferInfo, commandBuffers.data());

    if (result != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to allocate command buffers");
    }
}

const std::vector<VkCommandBuffer>& sya::VulkanCommandPool::getCommandBuffers() const noexcept
{
    return commandBuffers;
}