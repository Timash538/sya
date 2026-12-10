#include <GLFW/glfw3.h>
#include <GlfwRuntime.hpp>
#include <LogMacros.hpp>
#include <PhysicalDeviceSelection.hpp>
#include <SurfaceQueries.hpp>
#include <SwapchainSettings.hpp>
#include <VulkanDevice.hpp>
#include <VulkanInstance.hpp>
#include <VulkanSurface.hpp>
#include <VulkanSwapchain.hpp>
#include <VulkanCommandPool.hpp>
#include <Window.hpp>
#include <cstdint>
#include <span>
#include <vector>

using namespace sya;

int main()
{
    try
    {

        LOGI("Sya started");
        {
            GlfwRuntime runtime;

            std::uint32_t extensionCount{};
            const char** extensions = glfwGetRequiredInstanceExtensions(&extensionCount);

            if (!extensions)
            {
                throw std::runtime_error{"GLFW could not provide Vulkan surface extensions"};
            }

            std::vector<const char*> instanceExtensions{extensions, extensions + extensionCount};

#ifndef NDEBUG
            instanceExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
#endif

            VulkanInstance vulkan{instanceExtensions};

            Window window(1280, 720, "Sya");

            VulkanSurface surface{vulkan.nativeHandle(), window.nativeHandle()};

            const auto selection = selectPhysicalDevice(vulkan.nativeHandle(), surface.nativeHandle());

            const auto swapchainSettings = chooseSwapchainSettings(selection.m_device, surface.nativeHandle());
            LOGI("Surface minimum image count", swapchainSettings.m_capabilities.minImageCount);
            LOGI("Surface maximum image count", swapchainSettings.m_capabilities.maxImageCount);
            LOGI("Surface current extent",
                 swapchainSettings.m_capabilities.currentExtent.width,
                 "x",
                 swapchainSettings.m_capabilities.currentExtent.height);
            LOGI("Selected BGRA sRGB surface format", static_cast<int>(swapchainSettings.m_surfaceFormat.format));
            LOGI("Selected FIFO present mode", static_cast<int>(swapchainSettings.m_presentMode));

            VulkanDevice device{selection.m_device, selection.m_queueFamilyIndex};
            VulkanSwapchain swapchain{device.nativeHandle(), surface.nativeHandle(), swapchainSettings, window};

            const std::vector<VkImageView>& views(swapchain.views());
            LOGI("Created swapchain views: ", views.size());

            VulkanCommandPool pool{device.nativeHandle(), selection.m_queueFamilyIndex, static_cast<std::uint32_t>(swapchain.images().size())};

            const std::vector<VkCommandBuffer>& buffers{pool.getCommandBuffers()};

            for (const auto& buffer : buffers)
            {
                VkRenderingAttachmentInfo attachmentInfo;
            }
            while (!window.shouldClose())
            {
                glfwWaitEvents();
            }
        }

        LOGI("Sya stopped");
        return 0;
    }
    catch (const std::exception& error)
    {
        LOGE("Application failed: ", error.what());
        return 1;
    }
}
