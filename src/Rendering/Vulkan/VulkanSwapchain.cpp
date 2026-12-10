#include <VulkanSwapchain.hpp>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <limits>
#include <stdexcept>

using namespace sya;

VulkanSwapchain::VulkanSwapchain(VkDevice logicalDevice,
                                 VkSurfaceKHR surface,
                                 const SwapchainSettings& settings,
                                 const Window& window)
    : m_device(logicalDevice)
{
    const auto& capabilities = settings.m_capabilities;
    constexpr auto variableExtent = std::numeric_limits<std::uint32_t>::max();

    VkExtent2D extent{};
    if (capabilities.currentExtent.width != variableExtent)
    {
        extent = capabilities.currentExtent;
    }
    else
    {
        const auto [width, height] = window.framebufferSize();
        if (width <= 0 || height <= 0)
        {
            throw std::runtime_error{"Cannot create a swapchain for a minimized window"};
        }

        extent.width = std::clamp(
            static_cast<std::uint32_t>(width), capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        extent.height = std::clamp(
            static_cast<std::uint32_t>(height), capabilities.minImageExtent.height, capabilities.maxImageExtent.height);
    }

    constexpr std::uint32_t desiredImageCountOffset = 1;
    std::uint32_t imageCount = capabilities.minImageCount + desiredImageCountOffset;
    if (capabilities.maxImageCount != 0 && imageCount > capabilities.maxImageCount)
    {
        imageCount = capabilities.maxImageCount;
    }

    constexpr VkImageUsageFlags requiredUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if ((capabilities.supportedUsageFlags & requiredUsage) == 0)
    {
        throw std::runtime_error{"Surface does not support color attachment swapchain images"};
    }

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface;
    createInfo.minImageCount = imageCount;
    createInfo.imageFormat = settings.m_surfaceFormat.format;
    createInfo.imageColorSpace = settings.m_surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = requiredUsage;
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.preTransform = capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = settings.m_presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

    constexpr VkCompositeAlphaFlagBitsKHR candidates[] = {VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
                                                          VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
                                                          VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
                                                          VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR};

    const auto it = std::ranges::find_if(
        candidates, [&capabilities](auto flag) { return (capabilities.supportedCompositeAlpha & flag) != 0; });

    if (it == std::end(candidates))
    {
        throw std::runtime_error{"Surface supports no composite alpha mode"};
    }

    createInfo.compositeAlpha = *it;

    const VkResult result = vkCreateSwapchainKHR(m_device, &createInfo, nullptr, &m_swapchain);
    if (result != VK_SUCCESS)
    {
        throw std::runtime_error{"Failed to create Vulkan swapchain"};
    }
    try
    {
        createViews(settings.m_surfaceFormat.format);
    }
    catch (...)
    {
        for (const auto view : m_swapchainViews)
        {
            vkDestroyImageView(m_device, view, nullptr);
        }
        m_swapchainViews.clear();

        vkDestroySwapchainKHR(m_device, m_swapchain, nullptr);
        m_swapchain = VK_NULL_HANDLE;

        throw;
    }
}

VulkanSwapchain::~VulkanSwapchain()
{
    if (m_swapchain != VK_NULL_HANDLE)
    {
        for (auto& view : m_swapchainViews)
        {
            vkDestroyImageView(m_device, view, nullptr);
        }
        vkDestroySwapchainKHR(m_device, m_swapchain, nullptr);
    }
}

const std::vector<VkImage>& VulkanSwapchain::images()
{
    if (!m_swapchainImages.empty())
        return m_swapchainImages;
    std::uint32_t count{};
    while (true)
    {
        VkResult result = vkGetSwapchainImagesKHR(m_device, m_swapchain, &count, nullptr);

        if (result != VK_SUCCESS || count == 0)
        {
            throw std::runtime_error("Failed to get swapchain images");
        }

        m_swapchainImages.resize(count);

        result = vkGetSwapchainImagesKHR(m_device, m_swapchain, &count, m_swapchainImages.data());

        if (result == VK_INCOMPLETE)
        {
            continue;
        }

        if (result != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to get swapchain images");
        }
        m_swapchainImages.resize(count);
        return m_swapchainImages;
    }
}

void VulkanSwapchain::createViews(VkFormat format)
{
    if (!m_swapchainViews.empty())
        return;
    if (m_swapchainImages.empty())
        images();
    m_swapchainViews.reserve(m_swapchainImages.size());
    for (const auto& image : m_swapchainImages)
    {
        VkImageViewCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.format = format;
        createInfo.image = image;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.layerCount = 1;
        createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        VkImageView view{};

        const VkResult result = vkCreateImageView(m_device, &createInfo, nullptr, &view);
        if (result != VK_SUCCESS)
        {
            throw std::runtime_error{"Failed to create swapchain image view"};
        }

        m_swapchainViews.push_back(view);
    }
}

const std::vector<VkImageView>& VulkanSwapchain::views() const noexcept
{
    return m_swapchainViews;
}

VkExtent2D sya::VulkanSwapchain::getExtent()
{
    return VkExtent2D();
}