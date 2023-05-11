// Main entry-point - Al Lansley, May 2023.
// This class is my follow-along-and-learn from: https://vulkan-tutorial.com/en/

#include <iostream>
#include <stdexcept>
#include <cstdlib>

// Pull in glf3, telling it to pull in "vulkan/vulkan.h" automatically for us
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

// Our custom includes
#include <string>
#include <vector>

#include "HelloTriangleDemo.hpp"

const uint32_t WindowWidthPixels  = 800;
const uint32_t WindowHeightPixels = 600;

// When debugging we'll request these validation layers (in this case it's just one)
const std::vector<const char*> requestedValidationLayers = { "VK_LAYER_KHRONOS_validation" };

// If we're debugging we'll enable validation layers to help us track down Vulkan issues, otherwise we won't
#ifdef NDEBUG
	const bool enableValidationLayers = false;
#else
	const bool enableValidationLayers = true;
#endif

// Out global vulkan instance which we'll set up in the `initVulkan` method below
VkInstance vulkanInstance;

// Method to setup vulkan
void initVulkan()
{
    // Create the `ApplicationInfo` object
    // Note: The VK_MAKE_VERSION macro takes (Major, Minor, Patch) version numbers.
    VkApplicationInfo appInfo{};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = "cpp_glfw3_vulkan_basecode";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName        = "No Engine";
    appInfo.engineVersion      = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_0;

    // Create the `InstanceCreateInfo` object
    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    // Get the count and names of enabled extensions. Note: We set the createInfo.enabledLayerCount & ppEnabledLayerNames below
    // if we're debugging and hence using validation layers.
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    createInfo.enabledExtensionCount = glfwExtensionCount;
    createInfo.ppEnabledExtensionNames = glfwExtensions;

    // Query for available instance extensions
    uint32_t extensionCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> extensions(extensionCount);
    VkResult result = vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());
    if (result != VK_SUCCESS) { throw std::runtime_error("Could not enumerate vulkan instance extension properties."); }
    std::cout << "Available vulkan extensions: " << extensionCount << std::endl;
    for (const auto& extension : extensions) { std::cout << '\t' << extension.extensionName << std::endl; }

    // Query for validation layer support if we're not debugging
    if (enableValidationLayers)
    {
        // Get the validation layer count
        uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
        if (layerCount == 0)
        {
	        throw std::runtime_error("Failed to get a valid layer count for vulkan instance layer properties - got: " + std::to_string(layerCount));
        }

        // Get the details for each validation layer found in out vk_layer_settings.txt file
        std::vector<VkLayerProperties> availableLayers(layerCount);
        result = vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());
        if (result != VK_SUCCESS) { throw std::runtime_error("Failed to get details of available vulkan instance layer properties."); }

        // Ensure we have details about each validation layer that we requested
        for (const char* layerName : requestedValidationLayers)
        {
            bool foundLayer = false;
            for (const auto& layerProperties : availableLayers)
            {
                if (strcmp(layerName, layerProperties.layerName) == 0)
                {
                    foundLayer = true;
                    break;	                
                }
            }

            if (!foundLayer)
            {
                const std::string layerNameString = layerName;
                std::string msg = "The " + layerNameString + " validation layer was requested but not found in vk_layer_settings.txt";
                throw new std::runtime_error(msg);
            }
        }

        // Set the validations layers we've requested on our VkCreateInfo object
        createInfo.enabledLayerCount = static_cast<uint32_t>(requestedValidationLayers.size());
        createInfo.ppEnabledLayerNames = requestedValidationLayers.data();

        std::cout << "Using vulkan validation layers as we are running a debug build." << std::endl;        
    }
    else // No validation layers because we're not debugging!
    {
        createInfo.enabledLayerCount = 0;
    }

    // Create the vulkan instance
    result = vkCreateInstance(&createInfo, nullptr, &vulkanInstance);
    if (result != VK_SUCCESS)
    {
	    throw std::runtime_error("Failed to create vulkan instance!");
    }
    else { std::cout << "Vulkan instance created successfully." << std::endl; }
}

int main()
{
    // Initialise GLFW and tell it to open a window that does NOT use OpenGL, then initialise vulkan.
    // Note: Passing nullptr for the monitor argument places the window on the primary monitor, and the
    // final `share` argument is only applicable to OpenGL.
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* window = glfwCreateWindow(WindowWidthPixels, WindowHeightPixels, "C++ GLFW3 Vulkan Basecode", nullptr, nullptr);
    initVulkan();

    // Create our demo object
    HelloTriangleDemo demo;

    // TODO: I am up to the "Message callback" heading of this: https://vulkan-tutorial.com/en/Drawing_a_triangle/Setup/Validation_layers
    
    // ----- Main loop -----
    while (!glfwWindowShouldClose(window))
    {
        demo.drawFrame();

        glfwPollEvents();
    }

    // ----- Clean up and exit -----
    vkDestroyInstance(vulkanInstance, nullptr);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
