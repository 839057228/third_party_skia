/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: vulkan api partial render extended function. Will delete when vulkan-headers heuristic
 * Create: 2023/11/27
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

const uint32_t VK_DEVICE_CREATE_HTS_ENABLE_BIT = 0x80000000; // for device using hts
typedef enum VkStructureTypeHUAWEI {
    /* for hps 2.0 */
    VK_STRUCTURE_TYPE_IMAGE_MESA_BLUR_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 46,
    VK_STRUCTURE_TYPE_IMAGE_STRETCH_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 45,
    VK_STRUCTURE_TYPE_IMAGE_GRAY_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 44,
    VK_STRUCTURE_TYPE_IMAGE_AIBAR_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 43,
    VK_STRUCTURE_TYPE_IMAGE_GAUSSIAN_BLUR_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 42,
    VK_STRUCTURE_TYPE_IMAGE_GRADIENT_BLUR_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 41,
    VK_STRUCTURE_TYPE_IMAGE_EFFECT_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 40,

    VK_STRUCTURE_TYPE_BLUR_COLOR_FILTER_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 15,
    VK_STRUCTURE_TYPE_BLUR_NOISE_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 14,
    VK_STRUCTURE_TYPE_DRAW_BLUR_IMAGE_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 13,
    /* for hts/ffts semaphore */
    VK_STRUCTURE_TYPE_SEMAPHORE_EXT_CREATE_INFO_HUAWEI = VK_STRUCTURE_TYPE_MAX_ENUM - 11,
    VK_STRUCTURE_TYPE_RENDER_PASS_DAMAGE_REGION_BEGIN_INFO_TYPE = VK_STRUCTURE_TYPE_MAX_ENUM - 7
} VkstructureTypeHUAWEI;

typedef struct VkRenderPassDamageRegionBeginInfo {
    VkStructureTypeHUAWEI       sType;
    const void*                 pNext;
    uint32_t                    regionCount;
    const VkRect2D*             regions;
} VkRenderPassDamageRegionBeginInfo;

#define VK_HUAWEI_DRAW_BLUR_IMAGE 1
#define VK_HUAWEI_DRAW_BLUR_IMAGE_SPEC_VERSION 10
#define VK_HUAWEI_DRAW_BLUR_IMAGE_EXTENSION_NAME "VK_HUAWEI_draw_hps_image"
#define VK_HUAWEI_GPU_ERROR_RECOVER (-199999999)

#define VK_HUAWEI_draw_image_effect 1
#define VK_HUAWEI_DRAW_IMAGE_EFFECT_SPEC_VERSION 10
#define VK_HUAWEI_DRAW_IMAGE_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_effect"

#define VK_HUAWEI_draw_image_gaussian_blur_effect 2
#define VK_HUAWEI_DRAW_IMAGE_GAUSSIAN_BLUR_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_gaussian_blur_effect"
#define VK_HUAWEI_draw_image_gray_effect 3
#define VK_HUAWEI_DRAW_IMAGE_GRAY_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_gray_effect"
#define VK_HUAWEI_draw_image_stretch_effect 4
#define VK_HUAWEI_DRAW_IMAGE_STRETCH_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_stretch_effect"
#define VK_HUAWEI_draw_image_gradient_blur_effect 5
#define VK_HUAWEI_DRAW_IMAGE_GRADIENT_BLUR_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_gradient_blur_effect"
#define VK_HUAWEI_draw_image_aibar_effect 6
#define VK_HUAWEI_DRAW_IMAGE_AIBAR_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_aibar_effect"
#define VK_HUAWEI_draw_image_mesa_blur_effect 7
#define VK_HUAWEI_DRAW_IMAGE_MESA_BLUR_EFFECT_EXTENSION_NAME "VK_HUAWEI_draw_image_mesa_blur_effect"

inline constexpr const char* HpsEffectExtesions[] = {
    VK_HUAWEI_DRAW_IMAGE_GAUSSIAN_BLUR_EFFECT_EXTENSION_NAME,
    VK_HUAWEI_DRAW_IMAGE_GRAY_EFFECT_EXTENSION_NAME,
    VK_HUAWEI_DRAW_IMAGE_STRETCH_EFFECT_EXTENSION_NAME,
    VK_HUAWEI_DRAW_IMAGE_GRADIENT_BLUR_EFFECT_EXTENSION_NAME,
    VK_HUAWEI_DRAW_IMAGE_AIBAR_EFFECT_EXTENSION_NAME,
    VK_HUAWEI_DRAW_IMAGE_MESA_BLUR_EFFECT_EXTENSION_NAME
};

typedef enum VkBlurOriginTypeHUAWEI {
    BLUR_ORIGIN_NONE_FLIP_HUAWEI = 0,
    BLUR_ORIGIN_Y_AXIS_FLIP_HUAWEI = 1,
} VkBlurOriginTypeHUAWEI;

typedef struct VkDrawBlurImageInfoHUAWEI {
    VkStructureTypeHUAWEI             sType;
    const void*                       pNext;
    float                             sigma;
    VkBlurOriginTypeHUAWEI            origin;
    VkRect2D                          srcRegion;
    VkRect2D                          dstRegion;
    VkImageView                       srcImageView;
} VkDrawBlurImageInfoHUAWEI;

typedef struct VkBlurNoiseInfoHUAWEI {
    VkStructureTypeHUAWEI             sType;
    const void*                       pNext;
    float                             noiseRatio;
} VkBlurNoiseInfoHUAWEI;

typedef struct VkBlurColorFilterInfoHUAWEI {
    VkStructureTypeHUAWEI             sType;
    const void*                       pNext;
    float                             saturation;
    float                             brightness;
} VkBlurColorFilterInfoHUAWEI;

typedef enum VkImageOrientationHUAWEI {
    VK_IMAGE_ORIGIN_TYPE_NONE_FLIP = 0,
    VK_IMAGE_ORIGIN_TYPE_Y_AXIS_FLIP = 1,
} VkImageOrientationHUAWEI;

typedef struct VkImageEffectInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    VkImageView                         srcImageView;
    VkImageOrientationHUAWEI            orientation;
    VkRect2D                            srcRegion;
    VkRect2D                            dstRegion;
} VkImageEffectInfoHUAWEI;

typedef struct VkImageMesaBlurInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               sigma;
    float                               grayCoefLow;
    float                               grayCoefHigh;
    float                               offsetX;
    float                               offsetY;
    float                               offsetZ;
    float                               offsetW;
    int                                 tileMode;
} VkImageMesaBlurInfoHUAWEI;

typedef struct VkStructPnextHUAWEI {
    VkStructureTypeHUAWEI               sType;
    void*                               pNext;
} VkStructPnextHUAWEI;

// HPS模糊
typedef struct VkImageGaussianBlurNoiseInfoHUAWEI {
    float                               noiseRatio;
} VkImageGaussianBlurNoiseInfoHUAWEI;

typedef struct VkImageGaussianBlurColorFilterInfoHUAWEI {
    float                               saturation;
    float                               brightness;
} VkImageGaussianBlurColorFilterInfoHUAWEI;

typedef struct VkImageGaussianBlurInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               sigma;
    VkImageGaussianBlurNoiseInfoHUAWEI*         pNoise;
    VkImageGaussianBlurColorFilterInfoHUAWEI*   pColorfilter;
} VkImageGaussianBlurInfoHUAWEI;

// HPS灰阶
typedef struct VkImageGrayInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               grayCoefLow;
    float                               grayCoefHigh;
} VkImageGrayInfoHUAWEI;

typedef struct VkImageAiBarInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               low;
    float                               high;
    float                               threshold;
    float                               opacity;
    float                               saturation;
} VkImageAiBarInfoHUAWEI;

// HPS像素扩展
typedef struct VkImageStretchInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               offsetX;
    float                               offsetY;
    float                               offsetZ;
    float                               offsetW;
    int                                 tileMode;
} VkImageStretchInfoHUAWEI;

// HPS渐变模糊
typedef struct VkImageGradientBlurInfoHUAWEI {
    VkStructureTypeHUAWEI               sType;
    const void*                         pNext;
    float                               blurRadius;
    const float*                        fractionStops;
    uint32_t                            fractionStopsCount;
    int                                 direction;
    float                               mat[9];
} VkImageGradientBlurInfoHUAWEI;

typedef void (VKAPI_PTR *PFN_vkCmdDrawBlurImageHUAWEI)(VkCommandBuffer commandBuffer,\
    const VkDrawBlurImageInfoHUAWEI* drawBlurImageInfo);

typedef VkResult (VKAPI_PTR *PFN_vkGetBlurImageSizeHUAWEI)(VkDevice device, \
    const VkDrawBlurImageInfoHUAWEI *drawBlurImageInfo, VkRect2D *pSize);

typedef void (VKAPI_PTR *PFN_vkCmdDrawImageEffectHUAWEI)(VkCommandBuffer commandBuffer, \
    const vkImageEffectInfoHUAWEI *hpsEffectImageInfo);

#ifndef VK_NO_PROTOTYPES
VKAPI_ATTR void VKAPI_CALL vkCmdDrawBlurImageHUAWEI(
    VkCommandBuffer                   commandBuffer,
    const VkDrawBlurImageInfoHUAWEI*  drawBlurImageInfo);

VKAPI_ATTR VkResult VKAPI_CALL vkGetBlurImageSizeHUAWEI(
    VkDevice                          device,
    const VkDrawBlurImageInfoHUAWEI*  drawBlurImageInfo,
    VkRect2D*                         pSize);
#endif

VKAPI_ATTR void VKAPI_CALL vkDrawImageEffectHUAWEI(
    VkCommandBuffer                 commandBuffer,
    const vkImageEffectInfoHUAWEI*  hpsEffectImageInfo);

#ifdef SUPPORT_OPAQUE_OPTIMIZATION
typedef void (VKAPI_PTR* PFN_vkCmdSetOpaqueRegionHUAWEI)(VkCommandBuffer commandBuffer,\
    uint32_t scissorCount, VkRect2D* pScissors);

#ifndef VK_NO_PROTOTYPES
VKAPI_ATTR void VKAPI_CALL vkCmdSetOpaqueRegionHUAWEI(
    VkCommandBuffer                             commandBuffer,
    uint32_t                                    scissorCount,
    VkRect2D                                    *pScissors);
#endif
#endif

#ifdef __cplusplus
}
#endif