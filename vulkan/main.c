#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <vulkan/vulkan_core.h>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <stdlib.h>

#define ERROR_ACTION glfwTerminate();

#define WIDTH 800
#define HEIGHT 600

void errorCallbackGLFW(int error_code, const char *description) {
  fprintf(stderr, "\033[2;255;0;0mERROR::GLFW \033[0m%s\n", description);
  ERROR_ACTION
}

struct HelloTriangleApplication {
  GLFWwindow *window;
  VkInstance instance;
  VkPhysicalDevice physicalDevice;
  VkDevice device;
  VkQueue graphicsQueue;
  VkQueue presentQueue;
  VkSurfaceKHR surface;
};

struct QueueFamilyIndices {
  uint32_t graphicsFamily;
  uint32_t presentFamily;
  bool graphicsFamilyAvailable;
  bool presentFamilyAvailable;
  bool available;
};

struct QueueFamilyIndices findQueueFamilies(struct HelloTriangleApplication *app,VkPhysicalDevice device) {
  struct QueueFamilyIndices indices;
  indices.graphicsFamilyAvailable = false;
  indices.presentFamilyAvailable = false;
  indices.available = false;

  uint32_t QueueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(device, &QueueFamilyCount, NULL);

  VkQueueFamilyProperties *queueFamilies =
      malloc(QueueFamilyCount * sizeof(VkQueueFamilyProperties));
  vkGetPhysicalDeviceQueueFamilyProperties(device, &QueueFamilyCount,
                                           queueFamilies);

  VkBool32 presentSupport = false;
  uint32_t i = 0;

  for (VkQueueFamilyProperties queueFamily; i < QueueFamilyCount;
       queueFamily = queueFamilies[i++]) {
    vkGetPhysicalDeviceSurfaceSupportKHR(device, i, app->surface, &presentSupport);

    if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
      indices.graphicsFamily = i;
      indices.graphicsFamilyAvailable = true;

      // we know the graphics family has a value
      // so we simply need to check if the other one has a value
      indices.available = indices.presentFamilyAvailable;
    }
    if (presentSupport) {
      indices.presentFamily = i;
      indices.presentFamilyAvailable = true;
      indices.available = indices.graphicsFamilyAvailable;
    }

    if (indices.available) {
      break;
    }
  }

  return indices;
}

void initWindow(struct HelloTriangleApplication *app) {
  glfwSetErrorCallback(errorCallbackGLFW);
  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  app->window = glfwCreateWindow(WIDTH, HEIGHT, "vulkan triangle", NULL, NULL);
}

void createInstance(struct HelloTriangleApplication *app) {
  VkApplicationInfo appInfo;
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "triangle";
  appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion = VK_API_VERSION_1_0;

  VkInstanceCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  uint32_t glfwExtensionCount = 0;
  const char **glfwExtensions;
  glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

  createInfo.enabledExtensionCount = glfwExtensionCount;
  createInfo.ppEnabledExtensionNames = glfwExtensions;
  createInfo.enabledLayerCount = 0;
  VkResult result = vkCreateInstance(&createInfo, NULL, &app->instance);
  if (result != VK_SUCCESS) {
    fprintf(stderr, "ERROR::VULKAN::INSTANCE %d", result);
    exit(1);
  }
}

bool isDeviceSuitable(struct HelloTriangleApplication *app, VkPhysicalDevice device) {
  struct QueueFamilyIndices indices = findQueueFamilies(app, device);
  return indices.available;
}

void pickPhysicalDevice(struct HelloTriangleApplication *app) {
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices(app->instance, &deviceCount, NULL);

  if (deviceCount == 0) {
    fprintf(stderr, "failed to find GPU with vulkan support");
    exit(2);
  }
  VkPhysicalDevice *devices = malloc(deviceCount * sizeof(VkPhysicalDevice));
  vkEnumeratePhysicalDevices(app->instance, &deviceCount, devices);

  int i = 0;
  for (VkPhysicalDevice device = VK_NULL_HANDLE; i < deviceCount;
       device = devices[i++]) {
    if (isDeviceSuitable(app, device)) {
      app->physicalDevice = device;
      break;
    }
  }

  free(devices);

  if (app->physicalDevice == VK_NULL_HANDLE) {
    fprintf(stderr, "failed to find suitable GPU");
    exit(3);
  }
}

void createLogicalDevice(struct HelloTriangleApplication *app) {
  struct QueueFamilyIndices indices = findQueueFamilies(app, app->physicalDevice);

  VkDeviceQueueCreateInfo queueCreateInfos[2];
  // we always create the graphics queue
  uint32_t queueCreateInfoCount = 1;

  float queuePriority = 1.0f;
  queueCreateInfos[0].sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  queueCreateInfos[0].queueFamilyIndex = indices.graphicsFamily;
  queueCreateInfos[0].queueCount = 1;
  queueCreateInfos[0].pQueuePriorities = &queuePriority;

  if (indices.graphicsFamily != indices.presentFamily) {
    queueCreateInfoCount++;
    queueCreateInfos[1].sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    queueCreateInfos[1].queueFamilyIndex = indices.presentFamily;
    queueCreateInfos[1].queueCount = 1;
    queueCreateInfos[1].pQueuePriorities = &queuePriority;
  }

  VkPhysicalDeviceFeatures deviceFeatures;

  VkDeviceCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

  createInfo.queueCreateInfoCount = queueCreateInfoCount;
  createInfo.pQueueCreateInfos = &queueCreateInfos;

  createInfo.pEnabledFeatures = &deviceFeatures;

  createInfo.enabledExtensionCount = 0;
  createInfo.enabledLayerCount = 0;

  if (vkCreateDevice(app->physicalDevice, &createInfo, NULL, app->device) != VK_SUCCESS) {
    fprintf(stderr, "failed to create logical device");
  }

  vkGetDeviceQueue(app->device, indices.graphicsFamily, 0, &app->graphicsQueue);
  vkGetDeviceQueue(app->device, indices.presentFamily, 0, &app->presentQueue);
}

void createSurface(struct HelloTriangleApplication *app) {
  if (glfwCreateWindowSurface(app->instance, app->window, NULL, &app->surface) != VK_SUCCESS) {
    fprintf(stderr, "failed to create window surface");
  }
}

void initVulkan(struct HelloTriangleApplication *app) {
  createInstance(app);
  createSurface(app);
  pickPhysicalDevice(app);
  createLogicalDevice(app);
}

void mainLoop(struct HelloTriangleApplication *app) {
  while (!glfwWindowShouldClose(app->window)) {
    glfwPollEvents();
  }
}

void cleanup(struct HelloTriangleApplication *app) {
  vkDestroyDevice(app->device, NULL);
  vkDestroySurfaceKHR(app->instance, app->surface, NULL);
  vkDestroyInstance(app->instance, NULL);
  glfwDestroyWindow(app->window);
  glfwTerminate();
  free(app);
}

void run(struct HelloTriangleApplication *app) {
  initWindow(app);
  initVulkan(app);
  mainLoop(app);
  cleanup(app);
}

int main(void) {
  struct HelloTriangleApplication *app =
      malloc(sizeof(struct HelloTriangleApplication));

  run(app);

  return 0;
}
