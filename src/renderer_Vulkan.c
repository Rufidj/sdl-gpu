/* Vulkan renderer for SDL_gpu.

   libvulkan is loaded at run time through SDL, so there is nothing to link against.
   The window target is drawn into an offscreen image that is copied to the swapchain
   on flip: its contents survive the flip, can be read back and use the same format as
   any other image.  Commands are recorded into one command buffer per frame. */

#include "SDL_gpu.h"
#include "SDL_gpu_RendererImpl.h"

#ifndef SDL_GPU_ENABLE_VULKAN

// Dummy implementations
GPU_Renderer* GPU_CreateRenderer_Vulkan(GPU_RendererID request) { (void)request; return NULL; }
void GPU_FreeRenderer_Vulkan(GPU_Renderer* renderer) { (void)renderer; }

#else

#include "SDL_vulkan.h"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <string.h>

#define VK_GLOBAL_FUNCTIONS(X) X(vkCreateInstance)

#define VK_INSTANCE_FUNCTIONS(X) \
    X(vkDestroyInstance) X(vkDestroySurfaceKHR) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceSurfaceSupportKHR) \
    X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) X(vkGetPhysicalDeviceSurfaceFormatsKHR) \
    X(vkGetPhysicalDeviceSurfacePresentModesKHR) X(vkGetPhysicalDeviceMemoryProperties) \
    X(vkEnumerateDeviceExtensionProperties) X(vkCreateDevice) X(vkGetDeviceProcAddr)

#define VK_DEVICE_FUNCTIONS(X) \
    X(vkDestroyDevice) X(vkGetDeviceQueue) X(vkDeviceWaitIdle) X(vkQueueSubmit) X(vkQueuePresentKHR) X(vkQueueWaitIdle) \
    X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) \
    X(vkCreateCommandPool) X(vkDestroyCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) \
    X(vkEndCommandBuffer) X(vkResetCommandBuffer) X(vkCreateFence) X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) \
    X(vkCreateSemaphore) X(vkDestroySemaphore) X(vkCreateImage) X(vkDestroyImage) X(vkGetImageMemoryRequirements) \
    X(vkBindImageMemory) X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateBuffer) X(vkDestroyBuffer) \
    X(vkGetBufferMemoryRequirements) X(vkBindBufferMemory) X(vkAllocateMemory) X(vkFreeMemory) X(vkMapMemory) \
    X(vkUnmapMemory) X(vkCreateRenderPass) X(vkDestroyRenderPass) X(vkCreateFramebuffer) X(vkDestroyFramebuffer) \
    X(vkCmdPipelineBarrier) X(vkCmdBeginRenderPass) X(vkCmdEndRenderPass) X(vkCmdClearAttachments) \
    X(vkCmdBlitImage) X(vkCmdCopyImageToBuffer)

#define VK_DECLARE(f) static PFN_##f f;
static PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr;
VK_GLOBAL_FUNCTIONS(VK_DECLARE)
VK_INSTANCE_FUNCTIONS(VK_DECLARE)
VK_DEVICE_FUNCTIONS(VK_DECLARE)

#define FRAMES_IN_FLIGHT 2
#define MAX_SWAPCHAIN_IMAGES 8
#define TARGET_FORMAT VK_FORMAT_R8G8B8A8_UNORM

typedef struct VkFrame
{
    VkCommandPool pool;
    VkCommandBuffer cmd;
    VkFence fence;
    VkSemaphore acquired;
} VkFrame;

typedef struct VkImageData
{
    VkImage image;
    VkDeviceMemory memory;
    VkImageView view;
    VkFramebuffer framebuffer;
    int w, h;
    GPU_bool initialized;  // Has left VK_IMAGE_LAYOUT_UNDEFINED
} VkImageData;

typedef struct VkContextData
{
    SDL_Window* window;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapchain;
    VkImage images[MAX_SWAPCHAIN_IMAGES];
    VkSemaphore rendered[MAX_SWAPCHAIN_IMAGES];
    Uint32 num_images;
    VkExtent2D extent;
    VkImageData screen;
} VkContextData;

static struct
{
    VkInstance instance;
    VkPhysicalDevice physical;
    VkPhysicalDeviceMemoryProperties memory;
    VkDevice device;
    VkQueue queue;
    Uint32 queue_family;
    VkRenderPass pass;
    VkFrame frames[FRAMES_IN_FLIGHT];
    int frame;
    GPU_bool recording;
    VkImageData* pass_image;  // Image of the open render pass, or NULL
    SDL_bool loaded_library;
} vk;

static GPU_bool vk_check(VkResult result, const char* what)
{
    if(result >= 0)
        return GPU_TRUE;
    GPU_PushErrorCode("Vulkan", GPU_ERROR_BACKEND_ERROR, "%s failed (VkResult %d).", what, (int)result);
    return GPU_FALSE;
}


/* ---------------------------------------------------------------- instance and device */

static GPU_bool load_instance_functions(void)
{
    #define VK_LOAD(f) f = (PFN_##f)vkGetInstanceProcAddr(vk.instance, #f); if(f == NULL) return GPU_FALSE;
    VK_INSTANCE_FUNCTIONS(VK_LOAD)
    #undef VK_LOAD
    return GPU_TRUE;
}

static GPU_bool create_instance(SDL_Window* window)
{
    const char* extensions[16];
    unsigned int count = 16;
    VkApplicationInfo app = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    VkInstanceCreateInfo info = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };

    vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    if(vkGetInstanceProcAddr == NULL)
        return GPU_FALSE;
    vkCreateInstance = (PFN_vkCreateInstance)vkGetInstanceProcAddr(NULL, "vkCreateInstance");
    if(vkCreateInstance == NULL || !SDL_Vulkan_GetInstanceExtensions(window, &count, extensions))
    {
        GPU_PushErrorCode("Vulkan", GPU_ERROR_BACKEND_ERROR, "No Vulkan instance extensions: %s", SDL_GetError());
        return GPU_FALSE;
    }

    app.apiVersion = VK_API_VERSION_1_0;
    info.pApplicationInfo = &app;
    info.enabledExtensionCount = count;
    info.ppEnabledExtensionNames = extensions;
    return vk_check(vkCreateInstance(&info, NULL, &vk.instance), "vkCreateInstance") && load_instance_functions();
}

static GPU_bool has_swapchain_extension(VkPhysicalDevice device)
{
    Uint32 i, count = 0;
    VkExtensionProperties* list;
    GPU_bool found = GPU_FALSE;

    vkEnumerateDeviceExtensionProperties(device, NULL, &count, NULL);
    list = (VkExtensionProperties*)SDL_malloc(sizeof(*list) * (count + 1));
    vkEnumerateDeviceExtensionProperties(device, NULL, &count, list);
    for(i = 0; i < count; i++)
        found |= (strcmp(list[i].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0);
    SDL_free(list);
    return found;
}

// Picks a device that can draw and present to the surface, preferring a discrete GPU
static GPU_bool create_device(VkSurfaceKHR surface)
{
    VkPhysicalDevice devices[16];
    Uint32 i, q, count = 16;
    int best = 0;
    const char* extension = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
    float priority = 1.0f;
    VkDeviceQueueCreateInfo queue = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    VkDeviceCreateInfo info = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };

    if(vkEnumeratePhysicalDevices(vk.instance, &count, devices) < 0)
        return GPU_FALSE;
    for(i = 0; i < count; i++)
    {
        VkQueueFamilyProperties families[16];
        VkPhysicalDeviceProperties props;
        Uint32 num_families = 16;
        int score;

        if(!has_swapchain_extension(devices[i]))
            continue;
        vkGetPhysicalDeviceProperties(devices[i], &props);
        score = props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3 :
                props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2 : 1;
        if(score <= best)
            continue;
        vkGetPhysicalDeviceQueueFamilyProperties(devices[i], &num_families, families);
        for(q = 0; q < num_families; q++)
        {
            VkBool32 present = VK_FALSE;
            vkGetPhysicalDeviceSurfaceSupportKHR(devices[i], q, surface, &present);
            if(present && (families[q].queueFlags & VK_QUEUE_GRAPHICS_BIT))
            {
                best = score;
                vk.physical = devices[i];
                vk.queue_family = q;
                break;
            }
        }
    }
    if(best == 0)
    {
        GPU_PushErrorCode("Vulkan", GPU_ERROR_BACKEND_ERROR, "No device can draw to this window.");
        return GPU_FALSE;
    }

    queue.queueFamilyIndex = vk.queue_family;
    queue.queueCount = 1;
    queue.pQueuePriorities = &priority;
    info.queueCreateInfoCount = 1;
    info.pQueueCreateInfos = &queue;
    info.enabledExtensionCount = 1;
    info.ppEnabledExtensionNames = &extension;
    if(!vk_check(vkCreateDevice(vk.physical, &info, NULL, &vk.device), "vkCreateDevice"))
        return GPU_FALSE;

    #define VK_LOAD(f) f = (PFN_##f)vkGetDeviceProcAddr(vk.device, #f); if(f == NULL) return GPU_FALSE;
    VK_DEVICE_FUNCTIONS(VK_LOAD)
    #undef VK_LOAD
    vkGetDeviceQueue(vk.device, vk.queue_family, 0, &vk.queue);
    vkGetPhysicalDeviceMemoryProperties(vk.physical, &vk.memory);
    return GPU_TRUE;
}

static GPU_bool create_frames(void)
{
    int i;
    for(i = 0; i < FRAMES_IN_FLIGHT; i++)
    {
        VkFrame* f = &vk.frames[i];
        VkCommandPoolCreateInfo pool = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
        VkCommandBufferAllocateInfo cmd = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        VkFenceCreateInfo fence = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
        VkSemaphoreCreateInfo semaphore = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };

        pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool.queueFamilyIndex = vk.queue_family;
        if(!vk_check(vkCreateCommandPool(vk.device, &pool, NULL, &f->pool), "vkCreateCommandPool"))
            return GPU_FALSE;
        cmd.commandPool = f->pool;
        cmd.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        cmd.commandBufferCount = 1;
        fence.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        if(!vk_check(vkAllocateCommandBuffers(vk.device, &cmd, &f->cmd), "vkAllocateCommandBuffers")
           || !vk_check(vkCreateFence(vk.device, &fence, NULL, &f->fence), "vkCreateFence")
           || !vk_check(vkCreateSemaphore(vk.device, &semaphore, NULL, &f->acquired), "vkCreateSemaphore"))
            return GPU_FALSE;
    }
    return GPU_TRUE;
}

static GPU_bool create_render_pass(void)
{
    VkAttachmentDescription color = { 0 };
    VkAttachmentReference ref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkSubpassDescription subpass = { 0 };
    VkRenderPassCreateInfo info = { VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO };

    color.format = TARGET_FORMAT;
    color.samples = VK_SAMPLE_COUNT_1_BIT;
    color.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color.initialLayout = color.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &ref;
    info.attachmentCount = 1;
    info.pAttachments = &color;
    info.subpassCount = 1;
    info.pSubpasses = &subpass;
    return vk_check(vkCreateRenderPass(vk.device, &info, NULL, &vk.pass), "vkCreateRenderPass");
}

static void destroy_device(void)
{
    int i;
    if(vk.device != VK_NULL_HANDLE)
    {
        vkDeviceWaitIdle(vk.device);
        for(i = 0; i < FRAMES_IN_FLIGHT; i++)
        {
            vkDestroySemaphore(vk.device, vk.frames[i].acquired, NULL);
            vkDestroyFence(vk.device, vk.frames[i].fence, NULL);
            vkDestroyCommandPool(vk.device, vk.frames[i].pool, NULL);
        }
        vkDestroyRenderPass(vk.device, vk.pass, NULL);
        vkDestroyDevice(vk.device, NULL);
    }
    if(vk.instance != VK_NULL_HANDLE)
        vkDestroyInstance(vk.instance, NULL);
    if(vk.loaded_library)
        SDL_Vulkan_UnloadLibrary();
    memset(&vk, 0, sizeof(vk));
}


/* ---------------------------------------------------------------- command recording */

static VkCommandBuffer commands(void)
{
    VkFrame* f = &vk.frames[vk.frame];
    if(!vk.recording)
    {
        VkCommandBufferBeginInfo begin = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        vkWaitForFences(vk.device, 1, &f->fence, VK_TRUE, UINT64_MAX);
        vkResetCommandBuffer(f->cmd, 0);
        begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(f->cmd, &begin);
        vk.recording = GPU_TRUE;
    }
    return f->cmd;
}

static void image_barrier(VkImage image, VkImageLayout from, VkImageLayout to)
{
    VkImageMemoryBarrier barrier = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    barrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    barrier.oldLayout = from;
    barrier.newLayout = to;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.levelCount = barrier.subresourceRange.layerCount = 1;
    vkCmdPipelineBarrier(commands(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                         0, 0, NULL, 0, NULL, 1, &barrier);
}

static void end_pass(void)
{
    if(vk.pass_image != NULL)
    {
        vkCmdEndRenderPass(vk.frames[vk.frame].cmd);
        vk.pass_image = NULL;
    }
}

static void prepare_image(VkImageData* image)
{
    if(!image->initialized)
    {
        image_barrier(image->image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        image->initialized = GPU_TRUE;
    }
}

static void begin_pass(VkImageData* image)
{
    VkRenderPassBeginInfo begin = { VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO };
    if(vk.pass_image == image)
        return;
    end_pass();
    prepare_image(image);
    begin.renderPass = vk.pass;
    begin.framebuffer = image->framebuffer;
    begin.renderArea.extent.width = image->w;
    begin.renderArea.extent.height = image->h;
    vkCmdBeginRenderPass(commands(), &begin, VK_SUBPASS_CONTENTS_INLINE);
    vk.pass_image = image;
}

// Sends the recorded commands to the GPU. 'wait' and 'signal' may be null.
static GPU_bool submit(VkSemaphore wait, VkSemaphore signal)
{
    VkFrame* f = &vk.frames[vk.frame];
    VkSubmitInfo info = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkPipelineStageFlags stage = VK_PIPELINE_STAGE_TRANSFER_BIT;

    commands();
    end_pass();
    vkEndCommandBuffer(f->cmd);
    vk.recording = GPU_FALSE;
    info.commandBufferCount = 1;
    info.pCommandBuffers = &f->cmd;
    if(wait != VK_NULL_HANDLE)
    {
        info.waitSemaphoreCount = 1;
        info.pWaitSemaphores = &wait;
        info.pWaitDstStageMask = &stage;
    }
    if(signal != VK_NULL_HANDLE)
    {
        info.signalSemaphoreCount = 1;
        info.pSignalSemaphores = &signal;
    }
    vkResetFences(vk.device, 1, &f->fence);
    return vk_check(vkQueueSubmit(vk.queue, 1, &info, f->fence), "vkQueueSubmit");
}


/* ---------------------------------------------------------------- images and swapchain */

static int memory_type(Uint32 allowed, VkMemoryPropertyFlags wanted)
{
    Uint32 i;
    for(i = 0; i < vk.memory.memoryTypeCount; i++)
    {
        if((allowed & (1u << i)) && (vk.memory.memoryTypes[i].propertyFlags & wanted) == wanted)
            return (int)i;
    }
    return -1;
}

static void destroy_image(VkImageData* image)
{
    vkDestroyFramebuffer(vk.device, image->framebuffer, NULL);
    vkDestroyImageView(vk.device, image->view, NULL);
    vkDestroyImage(vk.device, image->image, NULL);
    vkFreeMemory(vk.device, image->memory, NULL);
    memset(image, 0, sizeof(*image));
}

static GPU_bool create_image(VkImageData* image, int w, int h)
{
    VkImageCreateInfo info = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkMemoryRequirements req;
    VkMemoryAllocateInfo alloc = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    VkImageViewCreateInfo view = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkFramebufferCreateInfo framebuffer = { VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO };

    info.imageType = VK_IMAGE_TYPE_2D;
    info.format = TARGET_FORMAT;
    info.extent.width = w;
    info.extent.height = h;
    info.extent.depth = info.mipLevels = info.arrayLayers = 1;
    info.samples = VK_SAMPLE_COUNT_1_BIT;
    info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT
               | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    if(!vk_check(vkCreateImage(vk.device, &info, NULL, &image->image), "vkCreateImage"))
        return GPU_FALSE;
    vkGetImageMemoryRequirements(vk.device, image->image, &req);
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = memory_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if(!vk_check(vkAllocateMemory(vk.device, &alloc, NULL, &image->memory), "vkAllocateMemory")
       || !vk_check(vkBindImageMemory(vk.device, image->image, image->memory, 0), "vkBindImageMemory"))
        return GPU_FALSE;
    view.image = image->image;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = TARGET_FORMAT;
    view.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    view.subresourceRange.levelCount = view.subresourceRange.layerCount = 1;
    if(!vk_check(vkCreateImageView(vk.device, &view, NULL, &image->view), "vkCreateImageView"))
        return GPU_FALSE;
    framebuffer.renderPass = vk.pass;
    framebuffer.attachmentCount = 1;
    framebuffer.pAttachments = &image->view;
    framebuffer.width = w;
    framebuffer.height = h;
    framebuffer.layers = 1;
    image->w = w;
    image->h = h;
    return vk_check(vkCreateFramebuffer(vk.device, &framebuffer, NULL, &image->framebuffer), "vkCreateFramebuffer");
}

static VkPresentModeKHR choose_present_mode(VkSurfaceKHR surface, GPU_InitFlagEnum flags)
{
    VkPresentModeKHR modes[16];
    Uint32 i, count = 16;
    VkPresentModeKHR wanted[2];
    int w;

    // Same defaults as the OpenGL renderers: late swap vsync if available
    if(flags & GPU_INIT_DISABLE_VSYNC)
    {
        wanted[0] = VK_PRESENT_MODE_IMMEDIATE_KHR;
        wanted[1] = VK_PRESENT_MODE_MAILBOX_KHR;
    }
    else
    {
        wanted[0] = (flags & GPU_INIT_ENABLE_VSYNC) ? VK_PRESENT_MODE_FIFO_KHR : VK_PRESENT_MODE_FIFO_RELAXED_KHR;
        wanted[1] = VK_PRESENT_MODE_FIFO_KHR;
    }
    vkGetPhysicalDeviceSurfacePresentModesKHR(vk.physical, surface, &count, modes);
    for(w = 0; w < 2; w++)
    {
        for(i = 0; i < count; i++)
        {
            if(modes[i] == wanted[w])
                return modes[i];
        }
    }
    return VK_PRESENT_MODE_FIFO_KHR;  // Always available
}

static void destroy_swapchain(VkContextData* cdata)
{
    Uint32 i;
    for(i = 0; i < cdata->num_images; i++)
    {
        vkDestroySemaphore(vk.device, cdata->rendered[i], NULL);
        cdata->rendered[i] = VK_NULL_HANDLE;
    }
    cdata->num_images = 0;
    vkDestroySwapchainKHR(vk.device, cdata->swapchain, NULL);
    cdata->swapchain = VK_NULL_HANDLE;
}

// Leaves the swapchain empty (and returns true) while the window has no area
static GPU_bool create_swapchain(VkContextData* cdata, GPU_InitFlagEnum flags)
{
    VkSurfaceCapabilitiesKHR caps;
    VkSurfaceFormatKHR formats[64];
    Uint32 i, num_formats = 64;
    VkSwapchainCreateInfoKHR info = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    VkSemaphoreCreateInfo semaphore = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    int w, h;

    vkDeviceWaitIdle(vk.device);
    destroy_swapchain(cdata);
    if(!vk_check(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(vk.physical, cdata->surface, &caps), "vkGetPhysicalDeviceSurfaceCapabilitiesKHR"))
        return GPU_FALSE;
    vkGetPhysicalDeviceSurfaceFormatsKHR(vk.physical, cdata->surface, &num_formats, formats);
    if(num_formats == 0 || !(caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT))
    {
        GPU_PushErrorCode("Vulkan", GPU_ERROR_BACKEND_ERROR, "The window surface cannot be used as a copy destination.");
        return GPU_FALSE;
    }

    SDL_Vulkan_GetDrawableSize(cdata->window, &w, &h);
    info.imageExtent = caps.currentExtent;
    if(caps.currentExtent.width == 0xFFFFFFFF)
    {
        info.imageExtent.width = SDL_clamp((Uint32)w, caps.minImageExtent.width, caps.maxImageExtent.width);
        info.imageExtent.height = SDL_clamp((Uint32)h, caps.minImageExtent.height, caps.maxImageExtent.height);
    }
    if(info.imageExtent.width == 0 || info.imageExtent.height == 0)
        return GPU_TRUE;

    info.surface = cdata->surface;
    info.imageFormat = formats[0].format;
    info.imageColorSpace = formats[0].colorSpace;
    for(i = 0; i < num_formats; i++)
    {
        // A UNORM format: colors reach the screen unchanged, as with OpenGL
        if(formats[i].format == VK_FORMAT_B8G8R8A8_UNORM || formats[i].format == VK_FORMAT_R8G8B8A8_UNORM)
        {
            info.imageFormat = formats[i].format;
            info.imageColorSpace = formats[i].colorSpace;
            break;
        }
    }
    info.minImageCount = caps.minImageCount + 1;
    if(caps.maxImageCount != 0 && info.minImageCount > caps.maxImageCount)
        info.minImageCount = caps.maxImageCount;
    info.imageArrayLayers = 1;
    info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    info.preTransform = caps.currentTransform;
    info.compositeAlpha = (caps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR)
                        ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR : VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    info.presentMode = choose_present_mode(cdata->surface, flags);
    info.clipped = VK_TRUE;
    if(!vk_check(vkCreateSwapchainKHR(vk.device, &info, NULL, &cdata->swapchain), "vkCreateSwapchainKHR"))
        return GPU_FALSE;

    cdata->extent = info.imageExtent;
    cdata->num_images = MAX_SWAPCHAIN_IMAGES;
    if(!vk_check(vkGetSwapchainImagesKHR(vk.device, cdata->swapchain, &cdata->num_images, cdata->images), "vkGetSwapchainImagesKHR"))
        return GPU_FALSE;
    for(i = 0; i < cdata->num_images; i++)
    {
        if(!vk_check(vkCreateSemaphore(vk.device, &semaphore, NULL, &cdata->rendered[i]), "vkCreateSemaphore"))
            return GPU_FALSE;
    }
    return GPU_TRUE;
}


/* ---------------------------------------------------------------- targets */

// Recreates the screen image when the drawable size changes and updates the sizes of the target
static GPU_bool resize_screen(GPU_Target* target)
{
    GPU_Context* context = target->context;
    VkContextData* cdata = (VkContextData*)context->data;

    SDL_GetWindowSize(cdata->window, &context->window_w, &context->window_h);
    SDL_Vulkan_GetDrawableSize(cdata->window, &context->drawable_w, &context->drawable_h);
    if(context->drawable_w < 1 || context->drawable_h < 1)
        return GPU_TRUE;
    if(context->drawable_w != cdata->screen.w || context->drawable_h != cdata->screen.h)
    {
        VkClearAttachment clear = { VK_IMAGE_ASPECT_COLOR_BIT, 0, { { { 0 } } } };
        VkClearRect rect = { { { 0, 0 }, { 0, 0 } }, 0, 1 };

        // Nothing recorded may still refer to the old image
        if(vk.recording)
            submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
        vkDeviceWaitIdle(vk.device);
        destroy_image(&cdata->screen);
        if(!create_image(&cdata->screen, context->drawable_w, context->drawable_h))
            return GPU_FALSE;
        begin_pass(&cdata->screen);
        rect.rect.extent.width = cdata->screen.w;
        rect.rect.extent.height = cdata->screen.h;
        vkCmdClearAttachments(commands(), 1, &clear, 1, &rect);
    }
    if(!target->using_virtual_resolution)
    {
        target->w = (Uint16)context->drawable_w;
        target->h = (Uint16)context->drawable_h;
    }
    target->base_w = (Uint16)context->drawable_w;
    target->base_h = (Uint16)context->drawable_h;
    target->viewport = GPU_MakeRect(0, 0, (float)context->drawable_w, (float)context->drawable_h);
    return GPU_TRUE;
}

static VkImageData* target_image(GPU_Target* target)
{
    if(target == NULL || target->context == NULL)
        return NULL;  // Image targets are not implemented yet
    return &((VkContextData*)target->context->data)->screen;
}

// The clip rect of the target in pixels of its image
static VkRect2D clip_area(GPU_Renderer* renderer, GPU_Target* target, const VkImageData* image)
{
    VkRect2D area;
    int x0 = 0, y0 = 0, x1 = image->w, y1 = image->h;

    if(target->use_clip_rect)
    {
        float fx = target->context != NULL ? (float)target->context->drawable_w / target->w : 1.0f;
        float fy = target->context != NULL ? (float)target->context->drawable_h / target->h : 1.0f;
        float y = renderer->coordinate_mode ? target->h - (target->clip_rect.y + target->clip_rect.h) : target->clip_rect.y;
        x0 = SDL_max((int)(target->clip_rect.x * fx), 0);
        y0 = SDL_max((int)(y * fy), 0);
        x1 = SDL_min((int)(target->clip_rect.x * fx) + (int)(target->clip_rect.w * fx), image->w);
        y1 = SDL_min((int)(y * fy) + (int)(target->clip_rect.h * fy), image->h);
    }
    area.offset.x = x0;
    area.offset.y = y0;
    area.extent.width = SDL_max(x1 - x0, 0);
    area.extent.height = SDL_max(y1 - y0, 0);
    return area;
}

// Frees a window target that may be only partly initialized
static void destroy_window_target(GPU_Target* target)
{
    VkContextData* cdata = (VkContextData*)target->context->data;

    GPU_RemoveWindowMappingByTarget(target);
    if(vk.device != VK_NULL_HANDLE)
    {
        if(vk.recording)
            submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
        vkDeviceWaitIdle(vk.device);
        destroy_swapchain(cdata);
        destroy_image(&cdata->screen);
    }
    if(cdata->surface != VK_NULL_HANDLE)
        vkDestroySurfaceKHR(vk.instance, cdata->surface, NULL);
    GPU_ClearMatrixStack(&target->projection_matrix);
    GPU_ClearMatrixStack(&target->view_matrix);
    GPU_ClearMatrixStack(&target->model_matrix);
    SDL_free(cdata);
    SDL_free(target->context);
    SDL_free(target);
}

static GPU_Target* SDLCALL vk_CreateTargetFromWindow(GPU_Renderer* renderer, Uint32 windowID, GPU_Target* target)
{
    SDL_Window* window = SDL_GetWindowFromID(windowID);
    SDL_Color white = { 255, 255, 255, 255 };
    VkContextData* cdata;

    if(window == NULL || !(SDL_GetWindowFlags(window) & SDL_WINDOW_VULKAN))
    {
        GPU_PushErrorCode("GPU_CreateTargetFromWindow", GPU_ERROR_BACKEND_ERROR, "The window was not created with SDL_WINDOW_VULKAN.");
        return NULL;
    }
    if(target != NULL || renderer->current_context_target != NULL)
    {
        GPU_PushErrorCode("GPU_CreateTargetFromWindow", GPU_ERROR_UNSUPPORTED_FUNCTION, "The Vulkan renderer supports only one window for now.");
        return NULL;
    }

    target = (GPU_Target*)SDL_calloc(1, sizeof(GPU_Target));
    target->context = (GPU_Context*)SDL_calloc(1, sizeof(GPU_Context));
    cdata = (VkContextData*)SDL_calloc(1, sizeof(VkContextData));
    target->context->data = cdata;
    target->context->refcount = 1;
    target->context->windowID = windowID;
    target->refcount = 1;
    target->renderer = renderer;
    target->context_target = target;
    cdata->window = window;

    if((vk.instance == VK_NULL_HANDLE && !create_instance(window))
       || !SDL_Vulkan_CreateSurface(window, vk.instance, &cdata->surface)
       || (vk.device == VK_NULL_HANDLE && !(create_device(cdata->surface) && create_frames() && create_render_pass())))
    {
        GPU_PushErrorCode("GPU_CreateTargetFromWindow", GPU_ERROR_BACKEND_ERROR, "Failed to initialize Vulkan: %s", SDL_GetError());
        destroy_window_target(target);
        return NULL;
    }

    GPU_InitMatrixStack(&target->projection_matrix);
    GPU_InitMatrixStack(&target->view_matrix);
    GPU_InitMatrixStack(&target->model_matrix);
    target->matrix_mode = GPU_MODEL;
    target->camera = GPU_GetDefaultCamera();
    target->use_camera = GPU_TRUE;
    target->color = white;
    target->context->line_thickness = 1.0f;
    target->context->shapes_use_blending = GPU_TRUE;
    target->context->shapes_blend_mode = GPU_GetBlendModeFromPreset(GPU_BLEND_NORMAL);

    GPU_AddWindowMapping(target);
    renderer->current_context_target = target;
    if(!resize_screen(target) || !create_swapchain(cdata, renderer->GPU_init_flags))
    {
        renderer->current_context_target = NULL;
        destroy_window_target(target);
        return NULL;
    }
    target->context->stored_window_w = target->context->window_w;
    target->context->stored_window_h = target->context->window_h;
    GPU_ResetProjection(target);
    return target;
}

static GPU_Target* SDLCALL vk_Init(GPU_Renderer* renderer, GPU_RendererID renderer_request, Uint16 w, Uint16 h, GPU_WindowFlagEnum SDL_flags)
{
    SDL_Window* window;
    GPU_Target* target;

    renderer->requested_id = renderer_request;
    renderer->GPU_init_flags = GPU_GetPreInitFlags();
    renderer->enabled_features = GPU_FEATURE_NON_POWER_OF_TWO;

    if(SDL_Vulkan_LoadLibrary(NULL) != 0)
    {
        GPU_PushErrorCode("GPU_Init", GPU_ERROR_BACKEND_ERROR, "Vulkan is not available: %s", SDL_GetError());
        return NULL;
    }
    vk.loaded_library = SDL_TRUE;

    window = SDL_GetWindowFromID(GPU_GetInitWindow());
    if(window == NULL)
    {
        SDL_flags |= SDL_WINDOW_VULKAN;
        if(!(SDL_flags & SDL_WINDOW_HIDDEN))
            SDL_flags |= SDL_WINDOW_SHOWN;
        window = SDL_CreateWindow("", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_flags);
        if(window == NULL)
        {
            GPU_PushErrorCode("GPU_Init", GPU_ERROR_BACKEND_ERROR, "Window creation failed: %s", SDL_GetError());
            destroy_device();
            return NULL;
        }
        GPU_SetInitWindow(SDL_GetWindowID(window));
    }
    renderer->SDL_init_flags = SDL_flags;

    target = vk_CreateTargetFromWindow(renderer, SDL_GetWindowID(window), NULL);
    if(target == NULL)
    {
        destroy_device();
        return NULL;
    }
    if(!(renderer->GPU_init_flags & GPU_INIT_DISABLE_AUTO_VIRTUAL_RESOLUTION) && w != 0 && h != 0 && (w != target->w || h != target->h))
    {
        target->w = w;
        target->h = h;
        target->using_virtual_resolution = GPU_TRUE;
        GPU_ResetProjection(target);
    }
    return target;
}

static void SDLCALL vk_SetAsCurrent(GPU_Renderer* renderer)
{
    (void)renderer;
}

static void SDLCALL vk_MakeCurrent(GPU_Renderer* renderer, GPU_Target* target, Uint32 windowID)
{
    (void)windowID;
    if(target != NULL && target->context != NULL)
        renderer->current_context_target = target;
}

static void SDLCALL vk_ResetRendererState(GPU_Renderer* renderer)
{
    (void)renderer;  // No state is shared with the application
}

static void SDLCALL vk_FlushBlitBuffer(GPU_Renderer* renderer)
{
    (void)renderer;  // Commands are recorded as they arrive
}

static void SDLCALL vk_FreeTarget(GPU_Renderer* renderer, GPU_Target* target)
{
    if(target == NULL || target->context == NULL)
        return;
    if(target->refcount > 1)
    {
        target->refcount--;
        return;
    }
    if(target == renderer->current_context_target)
        renderer->current_context_target = NULL;
    destroy_window_target(target);
}

static void SDLCALL vk_Quit(GPU_Renderer* renderer)
{
    vk_FreeTarget(renderer, renderer->current_context_target);
    destroy_device();
}

static GPU_bool SDLCALL vk_SetWindowResolution(GPU_Renderer* renderer, Uint16 w, Uint16 h)
{
    GPU_Target* target = renderer->current_context_target;

    if(target == NULL)
        return GPU_FALSE;
    SDL_SetWindowSize(((VkContextData*)target->context->data)->window, w, h);
    target->using_virtual_resolution = GPU_FALSE;
    target->use_clip_rect = GPU_FALSE;
    if(!resize_screen(target))
        return GPU_FALSE;
    GPU_ResetProjection(target);
    return GPU_TRUE;
}

static GPU_bool SDLCALL vk_SetFullscreen(GPU_Renderer* renderer, GPU_bool enable_fullscreen, GPU_bool use_desktop_resolution)
{
    GPU_Target* target = renderer->current_context_target;
    SDL_Window* window = ((VkContextData*)target->context->data)->window;
    GPU_bool was_fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
    GPU_bool is_fullscreen = was_fullscreen;
    Uint32 flags = 0;

    if(enable_fullscreen)
        flags = use_desktop_resolution ? SDL_WINDOW_FULLSCREEN_DESKTOP : SDL_WINDOW_FULLSCREEN;
    if(SDL_SetWindowFullscreen(window, flags) >= 0)
    {
        is_fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
        if(!was_fullscreen && is_fullscreen)
        {
            target->context->stored_window_w = target->context->window_w;
            target->context->stored_window_h = target->context->window_h;
        }
        if(was_fullscreen && !is_fullscreen && target->context->stored_window_w != 0 && target->context->stored_window_h != 0)
            SDL_SetWindowSize(window, target->context->stored_window_w, target->context->stored_window_h);
    }
    if(is_fullscreen != was_fullscreen)
    {
        target->use_clip_rect = GPU_FALSE;
        resize_screen(target);
    }
    return is_fullscreen;
}

static void SDLCALL vk_SetVirtualResolution(GPU_Renderer* renderer, GPU_Target* target, Uint16 w, Uint16 h)
{
    (void)renderer;
    if(target == NULL)
        return;
    target->w = w;
    target->h = h;
    target->using_virtual_resolution = GPU_TRUE;
    GPU_ResetProjection(target);
}

static void SDLCALL vk_UnsetVirtualResolution(GPU_Renderer* renderer, GPU_Target* target)
{
    (void)renderer;
    if(target == NULL)
        return;
    target->w = target->base_w;
    target->h = target->base_h;
    target->using_virtual_resolution = GPU_FALSE;
    GPU_ResetProjection(target);
}

static GPU_Camera SDLCALL vk_SetCamera(GPU_Renderer* renderer, GPU_Target* target, GPU_Camera* cam)
{
    GPU_Camera old;
    (void)renderer;
    if(target == NULL)
    {
        GPU_PushErrorCode("GPU_SetCamera", GPU_ERROR_NULL_ARGUMENT, "target");
        return GPU_GetDefaultCamera();
    }
    old = target->camera;
    target->camera = cam != NULL ? *cam : GPU_GetDefaultCamera();
    return old;
}

static GPU_Rect SDLCALL vk_SetClip(GPU_Renderer* renderer, GPU_Target* target, Sint16 x, Sint16 y, Uint16 w, Uint16 h)
{
    GPU_Rect old = { 0, 0, 0, 0 };
    (void)renderer;
    if(target == NULL)
        return old;
    target->use_clip_rect = GPU_TRUE;
    old = target->clip_rect;
    target->clip_rect = GPU_MakeRect(x, y, w, h);
    return old;
}

static void SDLCALL vk_UnsetClip(GPU_Renderer* renderer, GPU_Target* target)
{
    (void)renderer;
    if(target != NULL)
        target->use_clip_rect = GPU_FALSE;
}

static float SDLCALL vk_SetLineThickness(GPU_Renderer* renderer, float thickness)
{
    float old;
    if(renderer->current_context_target == NULL)
        return 1.0f;
    old = renderer->current_context_target->context->line_thickness;
    renderer->current_context_target->context->line_thickness = thickness;
    return old;
}

static float SDLCALL vk_GetLineThickness(GPU_Renderer* renderer)
{
    return renderer->current_context_target != NULL ? renderer->current_context_target->context->line_thickness : 1.0f;
}

static void SDLCALL vk_ClearRGBA(GPU_Renderer* renderer, GPU_Target* target, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    VkImageData* image = target_image(target);
    VkClearAttachment clear = { VK_IMAGE_ASPECT_COLOR_BIT, 0, { { { r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f } } } };
    VkClearRect rect = { { { 0, 0 }, { 0, 0 } }, 0, 1 };

    if(image == NULL || image->image == VK_NULL_HANDLE)
    {
        if(target != NULL && target->context == NULL)
            GPU_PushErrorCode("GPU_ClearRGBA", GPU_ERROR_UNSUPPORTED_FUNCTION, "Image targets are not implemented by the Vulkan renderer yet.");
        return;
    }
    rect.rect = clip_area(renderer, target, image);
    if(rect.rect.extent.width == 0 || rect.rect.extent.height == 0)
        return;
    begin_pass(image);
    vkCmdClearAttachments(commands(), 1, &clear, 1, &rect);
}

static void SDLCALL vk_Flip(GPU_Renderer* renderer, GPU_Target* target)
{
    VkContextData* cdata;
    VkPresentInfoKHR present = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    VkImageBlit region = { 0 };
    VkFrame* f;
    VkResult result;
    Uint32 index;
    int w, h;

    if(target == NULL || target->context == NULL)
        return;
    cdata = (VkContextData*)target->context->data;

    SDL_Vulkan_GetDrawableSize(cdata->window, &w, &h);
    if(w < 1 || h < 1 || cdata->screen.image == VK_NULL_HANDLE)
        return;  // Minimized
    if(cdata->swapchain == VK_NULL_HANDLE || (Uint32)w != cdata->extent.width || (Uint32)h != cdata->extent.height)
    {
        if(!create_swapchain(cdata, renderer->GPU_init_flags) || cdata->swapchain == VK_NULL_HANDLE)
            return;
    }

    commands();  // Waits until this frame's semaphore is free again
    f = &vk.frames[vk.frame];
    result = vkAcquireNextImageKHR(vk.device, cdata->swapchain, UINT64_MAX, f->acquired, VK_NULL_HANDLE, &index);
    if(result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        if(!create_swapchain(cdata, renderer->GPU_init_flags) || cdata->swapchain == VK_NULL_HANDLE)
            return;
        result = vkAcquireNextImageKHR(vk.device, cdata->swapchain, UINT64_MAX, f->acquired, VK_NULL_HANDLE, &index);
    }
    if(!vk_check(result, "vkAcquireNextImageKHR"))
        return;

    end_pass();
    prepare_image(&cdata->screen);
    image_barrier(cdata->screen.image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    image_barrier(cdata->images[index], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    region.srcSubresource.aspectMask = region.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.srcSubresource.layerCount = region.dstSubresource.layerCount = 1;
    region.srcOffsets[1].x = cdata->screen.w;
    region.srcOffsets[1].y = cdata->screen.h;
    region.dstOffsets[1].x = (int)cdata->extent.width;
    region.dstOffsets[1].y = (int)cdata->extent.height;
    region.srcOffsets[1].z = region.dstOffsets[1].z = 1;
    vkCmdBlitImage(commands(), cdata->screen.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                   cdata->images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region, VK_FILTER_LINEAR);
    image_barrier(cdata->images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    image_barrier(cdata->screen.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if(!submit(f->acquired, cdata->rendered[index]))
        return;

    present.waitSemaphoreCount = 1;
    present.pWaitSemaphores = &cdata->rendered[index];
    present.swapchainCount = 1;
    present.pSwapchains = &cdata->swapchain;
    present.pImageIndices = &index;
    result = vkQueuePresentKHR(vk.queue, &present);
    vk.frame = (vk.frame + 1) % FRAMES_IN_FLIGHT;
    if(result == VK_ERROR_OUT_OF_DATE_KHR)
        create_swapchain(cdata, renderer->GPU_init_flags);
    else
        vk_check(result, "vkQueuePresentKHR");
}

// Copies the screen image to a new RGBA surface. Waits for the GPU.
static SDL_Surface* SDLCALL vk_CopySurfaceFromTarget(GPU_Renderer* renderer, GPU_Target* target)
{
    VkImageData* image = target_image(target);
    VkBufferCreateInfo info = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryAllocateInfo alloc = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    VkMemoryRequirements req;
    VkBufferImageCopy region = { 0 };
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    SDL_Surface* surface = NULL;
    void* data;
    int y, type;

    (void)renderer;
    if(image == NULL || image->image == VK_NULL_HANDLE)
    {
        GPU_PushErrorCode("GPU_CopySurfaceFromTarget", GPU_ERROR_UNSUPPORTED_FUNCTION, "Only the window target is implemented by the Vulkan renderer yet.");
        return NULL;
    }

    info.size = (VkDeviceSize)image->w * image->h * 4;
    info.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    if(!vk_check(vkCreateBuffer(vk.device, &info, NULL, &buffer), "vkCreateBuffer"))
        return NULL;
    vkGetBufferMemoryRequirements(vk.device, buffer, &req);
    alloc.allocationSize = req.size;
    type = memory_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
    if(type < 0)
        type = memory_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    alloc.memoryTypeIndex = type;
    if(vk_check(vkAllocateMemory(vk.device, &alloc, NULL, &memory), "vkAllocateMemory")
       && vk_check(vkBindBufferMemory(vk.device, buffer, memory, 0), "vkBindBufferMemory"))
    {
        commands();
        end_pass();
        prepare_image(image);
        image_barrier(image->image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.layerCount = 1;
        region.imageExtent.width = image->w;
        region.imageExtent.height = image->h;
        region.imageExtent.depth = 1;
        vkCmdCopyImageToBuffer(commands(), image->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buffer, 1, &region);
        image_barrier(image->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        if(submit(VK_NULL_HANDLE, VK_NULL_HANDLE) && vk_check(vkQueueWaitIdle(vk.queue), "vkQueueWaitIdle")
           && vk_check(vkMapMemory(vk.device, memory, 0, VK_WHOLE_SIZE, 0, &data), "vkMapMemory"))
        {
            surface = SDL_CreateRGBSurfaceWithFormat(0, image->w, image->h, 32, SDL_PIXELFORMAT_RGBA32);
            for(y = 0; surface != NULL && y < image->h; y++)
                memcpy((Uint8*)surface->pixels + y * surface->pitch, (Uint8*)data + (size_t)y * image->w * 4, (size_t)image->w * 4);
            vkUnmapMemory(vk.device, memory);
        }
    }
    vkDestroyBuffer(vk.device, buffer, NULL);
    vkFreeMemory(vk.device, memory, NULL);
    return surface;
}

#include "renderer_Vulkan_stubs.inl"

GPU_Renderer* GPU_CreateRenderer_Vulkan(GPU_RendererID request)
{
    GPU_Renderer* renderer = (GPU_Renderer*)SDL_calloc(1, sizeof(GPU_Renderer));
    GPU_RendererImpl* impl;

    if(renderer == NULL)
        return NULL;
    renderer->id = request;
    renderer->id.renderer = GPU_RENDERER_VULKAN;
    renderer->shader_language = GPU_LANGUAGE_GLSL;
    renderer->min_shader_version = 100;
    renderer->max_shader_version = 450;
    renderer->default_image_anchor_x = 0.5f;
    renderer->default_image_anchor_y = 0.5f;
    renderer->impl = impl = (GPU_RendererImpl*)SDL_calloc(1, sizeof(GPU_RendererImpl));

    vk_set_stubs(impl);
    #define SET(name) impl->name = &vk_##name
    SET(Init); SET(CreateTargetFromWindow); SET(SetAsCurrent); SET(MakeCurrent); SET(ResetRendererState);
    SET(FlushBlitBuffer); SET(FreeTarget); SET(Quit); SET(SetWindowResolution); SET(SetFullscreen);
    SET(SetVirtualResolution); SET(UnsetVirtualResolution); SET(SetCamera); SET(SetClip); SET(UnsetClip);
    SET(SetLineThickness); SET(GetLineThickness); SET(ClearRGBA); SET(Flip); SET(CopySurfaceFromTarget);
    #undef SET
    return renderer;
}

void GPU_FreeRenderer_Vulkan(GPU_Renderer* renderer)
{
    if(renderer == NULL)
        return;
    SDL_free(renderer->impl);
    SDL_free(renderer);
}

#endif
