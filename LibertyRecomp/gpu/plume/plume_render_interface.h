//
// plume_render_interface.h
//
// Interfaz de render minima (namespace plume) para LibertyRecomp en Windows 8.1 RT.
// Backend unico: Direct3D 11 Feature Level 9_1 / 9_3 (ver plume_d3d11.cpp).
//
// Compilable con MSVC (ARM32) + Windows 8.1 SDK. Requiere C++14 o superior.
//
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace plume
{
#ifdef _WIN32
    typedef HWND RenderWindow;
#else
    typedef void *RenderWindow;
#endif

    // ------------------------------------------------------------------
    // Formatos
    // ------------------------------------------------------------------
    enum class RenderFormat : uint32_t
    {
        UNKNOWN,
        R32G32B32A32_FLOAT,
        R32G32B32_FLOAT,
        R32G32_FLOAT,
        R32_FLOAT,
        R16G16B16A16_FLOAT,
        R16G16B16A16_SNORM,
        R16G16B16A16_SINT,
        R16G16_FLOAT,
        R16G16_UNORM,
        R16G16_SNORM,
        R16G16_SINT,
        R16_FLOAT,
        R16_UINT,
        R32_UINT,
        R8G8B8A8_UNORM,
        R8G8B8A8_SNORM,
        B8G8R8A8_UNORM,
        R8G8_UNORM,
        R8_UNORM,
        D16_UNORM,
        D24_UNORM_S8_UINT,
        D32_FLOAT,
        BC1_UNORM,
        BC2_UNORM,
        BC3_UNORM,

        // --- Enteros (UINT / SINT)
        R32G32B32A32_UINT,
        R32G32B32A32_SINT,
        R32G32B32_UINT,
        R32G32B32_SINT,
        R32G32_UINT,
        R32G32_SINT,
        R32_SINT,
        R16G16B16A16_UINT,
        R16G16_UINT,
        R16_SINT,
        R8G8B8A8_UINT,
        R8G8B8A8_SINT,
        R8G8_UINT,
        R8G8_SINT,
        R8_UINT,
        R8_SINT,

        // --- Bloques comprimidos (BC1..BC7)
        BC1_TYPELESS,
        BC1_UNORM_SRGB,
        BC2_TYPELESS,
        BC2_UNORM_SRGB,
        BC3_TYPELESS,
        BC3_UNORM_SRGB,
        BC4_TYPELESS,
        BC4_UNORM,
        BC4_SNORM,
        BC5_TYPELESS,
        BC5_UNORM,
        BC5_SNORM,
        BC6H_TYPELESS,
        BC6H_UF16,
        BC6H_SF16,
        BC7_TYPELESS,
        BC7_UNORM,
        BC7_UNORM_SRGB
    };

    // Bytes por pixel; para formatos BC devuelve bytes por bloque 4x4.
    inline uint32_t RenderFormatSize(RenderFormat format)
    {
        switch (format)
        {
        case RenderFormat::R32G32B32A32_FLOAT: return 16;
        case RenderFormat::R32G32B32_FLOAT:    return 12;
        case RenderFormat::R32G32_FLOAT:       return 8;
        case RenderFormat::R32_FLOAT:          return 4;
        case RenderFormat::R16G16B16A16_FLOAT:
        case RenderFormat::R16G16B16A16_SNORM:
        case RenderFormat::R16G16B16A16_SINT:  return 8;
        case RenderFormat::R16G16_FLOAT:
        case RenderFormat::R16G16_UNORM:
        case RenderFormat::R16G16_SNORM:
        case RenderFormat::R16G16_SINT:        return 4;
        case RenderFormat::R16_FLOAT:
        case RenderFormat::R16_UINT:           return 2;
        case RenderFormat::R32_UINT:           return 4;
        case RenderFormat::R8G8B8A8_UNORM:
        case RenderFormat::R8G8B8A8_SNORM:
        case RenderFormat::B8G8R8A8_UNORM:     return 4;
        case RenderFormat::R8G8_UNORM:         return 2;
        case RenderFormat::R8_UNORM:           return 1;
        case RenderFormat::D16_UNORM:          return 2;
        case RenderFormat::D24_UNORM_S8_UINT:  return 4;
        case RenderFormat::D32_FLOAT:          return 4;
        case RenderFormat::R32G32B32A32_UINT:
        case RenderFormat::R32G32B32A32_SINT:  return 16;
        case RenderFormat::R32G32B32_UINT:
        case RenderFormat::R32G32B32_SINT:     return 12;
        case RenderFormat::R32G32_UINT:
        case RenderFormat::R32G32_SINT:
        case RenderFormat::R16G16B16A16_UINT:  return 8;
        case RenderFormat::R32_SINT:
        case RenderFormat::R16G16_UINT:
        case RenderFormat::R8G8B8A8_UINT:
        case RenderFormat::R8G8B8A8_SINT:      return 4;
        case RenderFormat::R16_SINT:
        case RenderFormat::R8G8_UINT:
        case RenderFormat::R8G8_SINT:          return 2;
        case RenderFormat::R8_UINT:
        case RenderFormat::R8_SINT:            return 1;
        // Bytes por bloque 4x4.
        case RenderFormat::BC1_UNORM:
        case RenderFormat::BC1_TYPELESS:
        case RenderFormat::BC1_UNORM_SRGB:
        case RenderFormat::BC4_TYPELESS:
        case RenderFormat::BC4_UNORM:
        case RenderFormat::BC4_SNORM:          return 8;
        case RenderFormat::BC2_UNORM:
        case RenderFormat::BC2_TYPELESS:
        case RenderFormat::BC2_UNORM_SRGB:
        case RenderFormat::BC3_UNORM:
        case RenderFormat::BC3_TYPELESS:
        case RenderFormat::BC3_UNORM_SRGB:
        case RenderFormat::BC5_TYPELESS:
        case RenderFormat::BC5_UNORM:
        case RenderFormat::BC5_SNORM:
        case RenderFormat::BC6H_TYPELESS:
        case RenderFormat::BC6H_UF16:
        case RenderFormat::BC6H_SF16:
        case RenderFormat::BC7_TYPELESS:
        case RenderFormat::BC7_UNORM:
        case RenderFormat::BC7_UNORM_SRGB:     return 16;
        default:                               return 0;
        }
    }

    inline bool RenderFormatIsDepth(RenderFormat format)
    {
        return format == RenderFormat::D16_UNORM ||
               format == RenderFormat::D24_UNORM_S8_UINT ||
               format == RenderFormat::D32_FLOAT;
    }

    inline bool RenderFormatIsCompressed(RenderFormat format)
    {
        return (format >= RenderFormat::BC1_UNORM && format <= RenderFormat::BC3_UNORM) ||
               (format >= RenderFormat::BC1_TYPELESS && format <= RenderFormat::BC7_UNORM_SRGB);
    }

    inline bool RenderFormatIsInteger(RenderFormat format)
    {
        switch (format)
        {
        case RenderFormat::R16G16B16A16_SINT:
        case RenderFormat::R16G16_SINT:
        case RenderFormat::R16_UINT:
        case RenderFormat::R32_UINT:
            return true;
        default:
            return format >= RenderFormat::R32G32B32A32_UINT && format <= RenderFormat::R8_SINT;
        }
    }

    // ------------------------------------------------------------------
    // Enums simples
    // ------------------------------------------------------------------
    enum class RenderShaderFormat : uint32_t { UNKNOWN, DXBC };

    enum class RenderCommandListType : uint32_t { UNKNOWN, DIRECT, COPY };

    enum class RenderDeviceType : uint32_t { UNKNOWN, OTHER, INTEGRATED, DISCRETE, VIRTUAL, CPU };

    enum class RenderTextureDimension : uint32_t { UNKNOWN, TEXTURE_1D, TEXTURE_2D, TEXTURE_3D };

    enum class RenderTextureViewDimension : uint32_t { UNKNOWN, TEXTURE_1D, TEXTURE_2D, TEXTURE_3D, TEXTURE_CUBE };

    enum class RenderTextureLayout : uint32_t
    {
        UNKNOWN, GENERAL, SHADER_READ, COLOR_WRITE, DEPTH_WRITE, DEPTH_READ,
        COPY_SOURCE, COPY_DEST, RESOLVE_SOURCE, RESOLVE_DEST, PRESENT
    };

    enum class RenderHeapType : uint32_t { UNKNOWN, DEFAULT, UPLOAD, READBACK, GPU_UPLOAD };

    enum class RenderPrimitiveTopology : uint32_t
    {
        UNKNOWN, POINT_LIST, LINE_LIST, LINE_STRIP, TRIANGLE_LIST, TRIANGLE_STRIP,
        TRIANGLE_FAN // No existe en D3D11: el backend lo trata como TRIANGLE_LIST (convertir indices en video.cpp).
    };

    enum class RenderCullMode : uint32_t { UNKNOWN, NONE, FRONT, BACK };

    enum class RenderFrontFace : uint32_t { CLOCKWISE, COUNTER_CLOCKWISE };

    enum class RenderComparisonFunction : uint32_t
    {
        UNKNOWN, NEVER, LESS, EQUAL, LESS_EQUAL, GREATER, NOT_EQUAL, GREATER_EQUAL, ALWAYS
    };

    enum class RenderBlend : uint32_t
    {
        ZERO, ONE, SRC_COLOR, INV_SRC_COLOR, SRC_ALPHA, INV_SRC_ALPHA,
        DEST_ALPHA, INV_DEST_ALPHA, DEST_COLOR, INV_DEST_COLOR
    };

    enum class RenderBlendOperation : uint32_t { ADD, SUBTRACT, REV_SUBTRACT, MIN, MAX };

    enum class RenderStencilOp : uint32_t
    {
        KEEP, ZERO, REPLACE, INCREMENT_AND_CLAMP, DECREMENT_AND_CLAMP, INVERT,
        INCREMENT_AND_WRAP, DECREMENT_AND_WRAP
    };

    enum class RenderFilter : uint32_t { NEAREST, LINEAR };

    enum class RenderMipmapMode : uint32_t { NEAREST, LINEAR };

    enum class RenderTextureAddressMode : uint32_t { WRAP, MIRROR, CLAMP, BORDER, MIRROR_ONCE };

    enum class RenderBorderColor : uint32_t { TRANSPARENT_BLACK, OPAQUE_BLACK, OPAQUE_WHITE };

    enum class RenderSwizzle : uint32_t { IDENTITY, ZERO, ONE, R, G, B, A };

    enum class RenderInputSlotClassification : uint32_t { PER_VERTEX_DATA, PER_INSTANCE_DATA };

    enum class RenderRootDescriptorType : uint32_t { UNKNOWN, CONSTANT_BUFFER };

    enum class RenderDescriptorRangeType : uint32_t { UNKNOWN, TEXTURE, SAMPLER, CONSTANT_BUFFER };

    // ------------------------------------------------------------------
    // Enums "bitmask" (estilo plume: struct + enum anonimo + typedef)
    // ------------------------------------------------------------------
    struct RenderTextureFlag
    {
        enum Bits : uint32_t { NONE = 0x0, RENDER_TARGET = 0x1, DEPTH_TARGET = 0x2, STORAGE = 0x4, UNORDERED_ACCESS = 0x8 };
    };
    typedef uint32_t RenderTextureFlags;

    struct RenderBufferFlag
    {
        enum Bits : uint32_t { NONE = 0x0, VERTEX = 0x1, INDEX = 0x2, STORAGE = 0x4, CONSTANT = 0x8, FORMATTED = 0x10, UNORDERED_ACCESS = 0x20 };
    };
    typedef uint32_t RenderBufferFlags;

    struct RenderColorWriteEnable
    {
        enum Bits : uint32_t { RED = 0x1, GREEN = 0x2, BLUE = 0x4, ALPHA = 0x8, ALL = 0xF };
    };
    typedef uint32_t RenderColorWriteEnables;

    struct RenderSampleCount
    {
        enum Bits : uint32_t { COUNT_1 = 0x1, COUNT_2 = 0x2, COUNT_4 = 0x4, COUNT_8 = 0x8 };
    };
    typedef uint32_t RenderSampleCounts;

    struct RenderShaderStageFlag
    {
        enum Bits : uint32_t { NONE = 0x0, VERTEX = 0x1, PIXEL = 0x2, COMPUTE = 0x4 };
    };
    typedef uint32_t RenderShaderStageFlags;

    struct RenderBarrierStage
    {
        enum Bits : uint32_t { NONE = 0x0, GRAPHICS = 0x1, COMPUTE = 0x2, COPY = 0x4, ALL = 0x7 };
    };
    typedef uint32_t RenderBarrierStages;

    struct RenderBufferAccess
    {
        enum Bits : uint32_t { NONE = 0x0, READ = 0x1, WRITE = 0x2 };
    };

    // ------------------------------------------------------------------
    // Estructuras basicas
    // ------------------------------------------------------------------
    struct RenderComponentMapping
    {
        RenderSwizzle r = RenderSwizzle::IDENTITY;
        RenderSwizzle g = RenderSwizzle::IDENTITY;
        RenderSwizzle b = RenderSwizzle::IDENTITY;
        RenderSwizzle a = RenderSwizzle::IDENTITY;

        RenderComponentMapping() = default;
        RenderComponentMapping(RenderSwizzle r, RenderSwizzle g, RenderSwizzle b, RenderSwizzle a)
            : r(r), g(g), b(b), a(a) {}
    };

    struct RenderRange
    {
        uint64_t begin = 0;
        uint64_t end = 0;
    };

    struct RenderViewport
    {
        float x = 0.0f, y = 0.0f, width = 0.0f, height = 0.0f;
        float minDepth = 0.0f, maxDepth = 1.0f;

        RenderViewport() = default;
        RenderViewport(float x, float y, float width, float height, float minDepth = 0.0f, float maxDepth = 1.0f)
            : x(x), y(y), width(width), height(height), minDepth(minDepth), maxDepth(maxDepth) {}
    };

    struct RenderRect
    {
        int32_t left = 0, top = 0, right = 0, bottom = 0;

        RenderRect() = default;
        RenderRect(int32_t left, int32_t top, int32_t right, int32_t bottom)
            : left(left), top(top), right(right), bottom(bottom) {}
    };

    struct RenderBox
    {
        int32_t left = 0, top = 0, front = 0, right = 0, bottom = 0, back = 1;

        RenderBox() = default;
        RenderBox(int32_t left, int32_t top, int32_t front, int32_t right, int32_t bottom, int32_t back)
            : left(left), top(top), front(front), right(right), bottom(bottom), back(back) {}
    };

    struct RenderColor
    {
        float r = 0.0f, g = 0.0f, b = 0.0f, a = 0.0f;

        RenderColor() = default;
        RenderColor(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}
    };

    struct RenderMultisamplingLocation
    {
        int8_t x = 0;
        int8_t y = 0;
    };

    struct RenderMultisampling
    {
        uint32_t sampleCount = 1;
        bool sampleLocationsEnabled = false;
        const RenderMultisamplingLocation *sampleLocations = nullptr;
        uint32_t sampleLocationsCount = 0;

        RenderMultisampling() = default;
        RenderMultisampling(uint32_t sampleCount) : sampleCount(sampleCount) {}
    };

    // ------------------------------------------------------------------
    // Forward declarations
    // ------------------------------------------------------------------
    struct RenderBuffer;
    struct RenderTexture;
    struct RenderTextureView;
    struct RenderSampler;
    struct RenderShader;
    struct RenderPipelineLayout;
    struct RenderDescriptorSet;
    struct RenderFramebuffer;
    struct RenderDevice;

    // ------------------------------------------------------------------
    // Capacidades / descripcion del dispositivo
    // ------------------------------------------------------------------
    struct RenderDeviceCapabilities
    {
        uint32_t maxTextureSize = 2048;
        bool sampleLocations = false;
        bool descriptorIndexing = false; // true => bindless (emulado por CPU en este backend)
        bool scalarBlockLayout = false;
        bool presentWait = false;
        bool displayTiming = false;
        bool preferHDR = false;
        bool dynamicDepthBias = false;
        bool uma = false;
        bool gpuUploadHeap = false;
        bool triangleFan = false;
    };

    struct RenderInterfaceCapabilities
    {
        RenderShaderFormat shaderFormat = RenderShaderFormat::DXBC;
    };

    struct RenderDeviceDescription
    {
        std::string name = "Unknown";
        RenderDeviceType type = RenderDeviceType::UNKNOWN;
        uint32_t driverVersion = 0;
        uint32_t vendor = 0;
        uint64_t dedicatedVideoMemory = 0;
    };

    // ------------------------------------------------------------------
    // Barreras y referencias a buffers
    // ------------------------------------------------------------------
    struct RenderTextureBarrier
    {
        RenderTexture *texture = nullptr;
        RenderTextureLayout layout = RenderTextureLayout::UNKNOWN;

        RenderTextureBarrier() = default;
        RenderTextureBarrier(RenderTexture *texture, RenderTextureLayout layout) : texture(texture), layout(layout) {}
    };

    struct RenderBufferBarrier
    {
        RenderBuffer *buffer = nullptr;
        uint32_t access = RenderBufferAccess::NONE;

        RenderBufferBarrier() = default;
        RenderBufferBarrier(RenderBuffer *buffer, uint32_t access) : buffer(buffer), access(access) {}
    };

    struct RenderBufferReference
    {
        const RenderBuffer *ref = nullptr;
        uint64_t offset = 0;

        RenderBufferReference() = default;
        RenderBufferReference(const RenderBuffer *ref, uint64_t offset = 0) : ref(ref), offset(offset) {}

        bool operator==(const RenderBufferReference &other) const { return ref == other.ref && offset == other.offset; }
        bool operator!=(const RenderBufferReference &other) const { return !(*this == other); }
    };

    struct RenderVertexBufferView
    {
        RenderBufferReference buffer;
        uint32_t size = 0;

        RenderVertexBufferView() = default;
        RenderVertexBufferView(RenderBufferReference buffer, uint32_t size) : buffer(buffer), size(size) {}
    };

    struct RenderIndexBufferView
    {
        RenderBufferReference buffer;
        uint32_t size = 0;
        RenderFormat format = RenderFormat::R16_UINT;

        RenderIndexBufferView() = default;
        RenderIndexBufferView(RenderBufferReference buffer, uint32_t size, RenderFormat format)
            : buffer(buffer), size(size), format(format) {}
    };

    // ------------------------------------------------------------------
    // Pipeline
    // ------------------------------------------------------------------
    struct RenderInputElement
    {
        const char *semanticName = nullptr;
        uint32_t semanticIndex = 0;
        uint32_t location = 0; // Solo relevante para SPIR-V; ignorado en D3D11.
        RenderFormat format = RenderFormat::UNKNOWN;
        uint32_t slotIndex = 0;
        uint32_t alignedByteOffset = 0;

        RenderInputElement() = default;
        RenderInputElement(const char *semanticName, uint32_t semanticIndex, uint32_t location,
                           RenderFormat format, uint32_t slotIndex, uint32_t alignedByteOffset)
            : semanticName(semanticName), semanticIndex(semanticIndex), location(location),
              format(format), slotIndex(slotIndex), alignedByteOffset(alignedByteOffset) {}
    };

    struct RenderInputSlot
    {
        uint32_t index = 0;
        uint32_t stride = 0;
        RenderInputSlotClassification classification = RenderInputSlotClassification::PER_VERTEX_DATA;

        RenderInputSlot() = default;
        RenderInputSlot(uint32_t index, uint32_t stride,
                        RenderInputSlotClassification classification = RenderInputSlotClassification::PER_VERTEX_DATA)
            : index(index), stride(stride), classification(classification) {}
    };

    struct RenderSpecConstant
    {
        uint32_t index = 0;
        uint32_t value = 0;

        RenderSpecConstant() = default;
        RenderSpecConstant(uint32_t index, uint32_t value) : index(index), value(value) {}
    };

    struct RenderBlendDesc
    {
        bool blendEnabled = false;
        RenderBlend srcBlend = RenderBlend::ONE;
        RenderBlend dstBlend = RenderBlend::ZERO;
        RenderBlendOperation blendOp = RenderBlendOperation::ADD;
        RenderBlend srcBlendAlpha = RenderBlend::ONE;
        RenderBlend dstBlendAlpha = RenderBlend::ZERO;
        RenderBlendOperation blendOpAlpha = RenderBlendOperation::ADD;
        uint32_t renderTargetWriteMask = RenderColorWriteEnable::ALL;

        static RenderBlendDesc Copy() { return RenderBlendDesc(); }
    };

    struct RenderStencilFaceDesc
    {
        RenderStencilOp failOp = RenderStencilOp::KEEP;
        RenderStencilOp depthFailOp = RenderStencilOp::KEEP;
        RenderStencilOp passOp = RenderStencilOp::KEEP;
        RenderComparisonFunction func = RenderComparisonFunction::ALWAYS;
    };

    struct RenderGraphicsPipelineDesc
    {
        const RenderPipelineLayout *pipelineLayout = nullptr;
        const RenderShader *vertexShader = nullptr;
        const RenderShader *pixelShader = nullptr;

        RenderFormat renderTargetFormat[8] = {};
        RenderBlendDesc renderTargetBlend[8] = {};
        RenderFormat depthTargetFormat = RenderFormat::UNKNOWN;
        uint32_t renderTargetCount = 0;
        RenderMultisampling multisampling;
        RenderPrimitiveTopology primitiveTopology = RenderPrimitiveTopology::TRIANGLE_LIST;

        const RenderInputSlot *inputSlots = nullptr;
        uint32_t inputSlotsCount = 0;
        const RenderInputElement *inputElements = nullptr;
        uint32_t inputElementsCount = 0;

        RenderCullMode cullMode = RenderCullMode::NONE;
        RenderFrontFace frontFace = RenderFrontFace::CLOCKWISE;
        bool depthClipEnabled = true;
        bool depthEnabled = false;
        bool depthWriteEnabled = false;
        RenderComparisonFunction depthFunction = RenderComparisonFunction::LESS;
        int32_t depthBias = 0;
        float slopeScaledDepthBias = 0.0f;
        bool dynamicDepthBiasEnabled = false;
        bool alphaToCoverageEnabled = false;

        bool stencilEnabled = false;
        uint8_t stencilReadMask = 0xFF;
        uint8_t stencilWriteMask = 0xFF;
        uint8_t stencilReference = 0;
        RenderStencilFaceDesc stencilFront;
        RenderStencilFaceDesc stencilBack;

        const RenderSpecConstant *specConstants = nullptr;
        uint32_t specConstantsCount = 0;
    };

    // ------------------------------------------------------------------
    // Descriptores de recursos
    // ------------------------------------------------------------------
    struct RenderSwapChainDesc
    {
        RenderWindow window = RenderWindow();
        uint32_t textureCount = 2;
        RenderFormat format = RenderFormat::B8G8R8A8_UNORM;
        uint32_t maxFrameLatency = 1;
    };

    struct RenderFramebufferDesc
    {
        const RenderTexture *const *colorAttachments = nullptr;
        uint32_t colorAttachmentsCount = 0;
        const RenderTexture *depthAttachment = nullptr;
        bool depthAttachmentReadOnly = false;

        RenderFramebufferDesc() = default;
        RenderFramebufferDesc(const RenderTexture *const *colorAttachments, uint32_t colorAttachmentsCount,
                              const RenderTexture *depthAttachment = nullptr, bool depthAttachmentReadOnly = false)
            : colorAttachments(colorAttachments), colorAttachmentsCount(colorAttachmentsCount),
              depthAttachment(depthAttachment), depthAttachmentReadOnly(depthAttachmentReadOnly) {}
    };

    struct RenderTextureDesc
    {
        RenderTextureDimension dimension = RenderTextureDimension::UNKNOWN;
        uint32_t width = 0;
        uint32_t height = 0;
        uint32_t depth = 1;
        uint32_t mipLevels = 1;
        uint32_t arraySize = 1;
        RenderMultisampling multisampling;
        RenderFormat format = RenderFormat::UNKNOWN;
        uint32_t flags = RenderTextureFlag::NONE;
        bool cubeMap = false;
        const RenderColor *optimizedClearValue = nullptr; // Informativo; D3D11 no lo usa.

        static RenderTextureDesc Texture2D(uint32_t width, uint32_t height, uint32_t mipLevels, RenderFormat format,
                                           uint32_t flags = RenderTextureFlag::NONE)
        {
            RenderTextureDesc d;
            d.dimension = RenderTextureDimension::TEXTURE_2D;
            d.width = width; d.height = height; d.mipLevels = mipLevels; d.format = format; d.flags = flags;
            return d;
        }

        static RenderTextureDesc Texture3D(uint32_t width, uint32_t height, uint32_t depth, uint32_t mipLevels,
                                           RenderFormat format, uint32_t flags = RenderTextureFlag::NONE)
        {
            RenderTextureDesc d = Texture2D(width, height, mipLevels, format, flags);
            d.dimension = RenderTextureDimension::TEXTURE_3D;
            d.depth = depth;
            return d;
        }

        static RenderTextureDesc ColorTarget(uint32_t width, uint32_t height, RenderFormat format,
                                             const RenderMultisampling &ms = RenderMultisampling(),
                                             const RenderColor *clear = nullptr)
        {
            RenderTextureDesc d = Texture2D(width, height, 1, format, RenderTextureFlag::RENDER_TARGET);
            d.multisampling = ms;
            d.optimizedClearValue = clear;
            return d;
        }

        static RenderTextureDesc DepthTarget(uint32_t width, uint32_t height, RenderFormat format,
                                             const RenderMultisampling &ms = RenderMultisampling())
        {
            RenderTextureDesc d = Texture2D(width, height, 1, format, RenderTextureFlag::DEPTH_TARGET);
            d.multisampling = ms;
            return d;
        }
    };

    struct RenderTextureViewDesc
    {
        RenderFormat format = RenderFormat::UNKNOWN;
        RenderTextureViewDimension dimension = RenderTextureViewDimension::UNKNOWN;
        uint32_t mipLevels = 1;
        uint32_t mipSlice = 0;
        RenderComponentMapping componentMapping; // D3D11 no soporta swizzle de SRV: se ignora.

        static RenderTextureViewDesc Texture2D(RenderFormat format, uint32_t mipLevels = 1, uint32_t mipSlice = 0,
                                               const RenderComponentMapping &mapping = RenderComponentMapping())
        {
            RenderTextureViewDesc d;
            d.format = format; d.dimension = RenderTextureViewDimension::TEXTURE_2D;
            d.mipLevels = mipLevels; d.mipSlice = mipSlice; d.componentMapping = mapping;
            return d;
        }

        static RenderTextureViewDesc TextureCube(RenderFormat format, uint32_t mipLevels = 1, uint32_t mipSlice = 0)
        {
            RenderTextureViewDesc d = Texture2D(format, mipLevels, mipSlice);
            d.dimension = RenderTextureViewDimension::TEXTURE_CUBE;
            return d;
        }
    };

    struct RenderBufferDesc
    {
        uint32_t size = 0;
        RenderHeapType heapType = RenderHeapType::DEFAULT;
        uint32_t flags = RenderBufferFlag::NONE;

        RenderBufferDesc() = default;
        RenderBufferDesc(uint32_t size, RenderHeapType heapType, uint32_t flags = RenderBufferFlag::NONE)
            : size(size), heapType(heapType), flags(flags) {}

        static RenderBufferDesc DefaultBuffer(uint32_t size, uint32_t flags = RenderBufferFlag::NONE)
        { return RenderBufferDesc(size, RenderHeapType::DEFAULT, flags); }
        static RenderBufferDesc UploadBuffer(uint32_t size, uint32_t flags = RenderBufferFlag::NONE)
        { return RenderBufferDesc(size, RenderHeapType::UPLOAD, flags); }
        static RenderBufferDesc ReadbackBuffer(uint32_t size, uint32_t flags = RenderBufferFlag::NONE)
        { return RenderBufferDesc(size, RenderHeapType::READBACK, flags); }
        static RenderBufferDesc VertexBuffer(uint32_t size, RenderHeapType heapType, uint32_t flags = RenderBufferFlag::NONE)
        { return RenderBufferDesc(size, heapType, flags | RenderBufferFlag::VERTEX); }
        static RenderBufferDesc IndexBuffer(uint32_t size, RenderHeapType heapType, uint32_t flags = RenderBufferFlag::NONE)
        { return RenderBufferDesc(size, heapType, flags | RenderBufferFlag::INDEX); }
    };

    struct RenderSamplerDesc
    {
        RenderFilter minFilter = RenderFilter::LINEAR;
        RenderFilter magFilter = RenderFilter::LINEAR;
        RenderMipmapMode mipmapMode = RenderMipmapMode::LINEAR;
        RenderTextureAddressMode addressU = RenderTextureAddressMode::WRAP;
        RenderTextureAddressMode addressV = RenderTextureAddressMode::WRAP;
        RenderTextureAddressMode addressW = RenderTextureAddressMode::WRAP;
        float mipLODBias = 0.0f;
        uint32_t maxAnisotropy = 1;
        bool anisotropyEnabled = false;
        bool comparisonEnabled = false;
        RenderComparisonFunction comparisonFunc = RenderComparisonFunction::LESS_EQUAL;
        RenderBorderColor borderColor = RenderBorderColor::TRANSPARENT_BLACK;
        float minLOD = 0.0f;
        float maxLOD = 1000.0f;
    };

    struct RenderTextureCopyLocation
    {
        enum class Type : uint32_t { UNKNOWN, SUBRESOURCE, PLACED_FOOTPRINT };

        Type type = Type::UNKNOWN;
        const RenderTexture *texture = nullptr;
        uint32_t subresource = 0;
        const RenderBuffer *buffer = nullptr;
        RenderFormat format = RenderFormat::UNKNOWN;
        uint32_t width = 0;
        uint32_t height = 0;
        uint32_t depth = 1;
        uint32_t rowWidth = 0; // En texeles.
        uint64_t offset = 0;

        static RenderTextureCopyLocation Subresource(const RenderTexture *texture, uint32_t index = 0)
        {
            RenderTextureCopyLocation l;
            l.type = Type::SUBRESOURCE; l.texture = texture; l.subresource = index;
            return l;
        }

        // Subresource por (mip, slice de array): index = mipSlice + arraySlice * mipLevels.
        // Definida mas abajo, cuando RenderTexture ya esta completo.
        static inline RenderTextureCopyLocation Subresource(const RenderTexture *texture, uint32_t mipSlice, uint32_t arraySlice);

        static RenderTextureCopyLocation PlacedFootprint(const RenderBuffer *buffer, RenderFormat format,
                                                         uint32_t width, uint32_t height, uint32_t depth,
                                                         uint32_t rowWidth, uint64_t offset = 0)
        {
            RenderTextureCopyLocation l;
            l.type = Type::PLACED_FOOTPRINT; l.buffer = buffer; l.format = format;
            l.width = width; l.height = height; l.depth = depth; l.rowWidth = rowWidth; l.offset = offset;
            return l;
        }
    };

    // ------------------------------------------------------------------
    // Descriptor sets / pipeline layout (builders)
    // ------------------------------------------------------------------
    struct RenderDescriptorRange
    {
        RenderDescriptorRangeType type = RenderDescriptorRangeType::UNKNOWN;
        uint32_t binding = 0;
        uint32_t count = 0;
    };

    struct RenderDescriptorSetDesc
    {
        std::vector<RenderDescriptorRange> ranges;
        bool lastRangeIsBoundless = false;
        uint32_t boundlessRangeSize = 0;
    };

    struct RenderPushConstantRange
    {
        uint32_t binding = 0;   // Registro bN
        uint32_t set = 0;       // Espacio (ignorado en D3D11)
        uint32_t offset = 0;
        uint32_t size = 0;
        uint32_t stageFlags = 0;
    };

    struct RenderRootDescriptorDesc
    {
        uint32_t binding = 0;   // Registro bN
        uint32_t space = 0;     // Ignorado en D3D11
        RenderRootDescriptorType type = RenderRootDescriptorType::CONSTANT_BUFFER;
    };

    struct RenderPipelineLayoutDesc
    {
        bool isLocal = false;
        bool allowInputLayout = false;
        std::vector<RenderPushConstantRange> pushConstantRanges;
        std::vector<RenderDescriptorSetDesc> descriptorSetDescs;
        std::vector<RenderRootDescriptorDesc> rootDescriptors;
    };

    // ------------------------------------------------------------------
    // Interfaces virtuales
    // ------------------------------------------------------------------
    struct RenderShader
    {
        virtual ~RenderShader() {}
    };

    struct RenderBuffer
    {
        virtual ~RenderBuffer() {}
        virtual void *map(uint32_t subresource = 0, const RenderRange *readRange = nullptr) = 0;
        virtual void unmap(uint32_t subresource = 0, const RenderRange *writtenRange = nullptr) = 0;
        virtual uint64_t getDeviceAddress() const = 0;
        virtual void setName(const std::string &name) = 0;

        RenderBufferReference at(uint64_t offset) const { return RenderBufferReference(this, offset); }
    };

    struct RenderTextureView
    {
        virtual ~RenderTextureView() {}
    };

    struct RenderTexture
    {
        virtual ~RenderTexture() {}
        virtual std::unique_ptr<RenderTextureView> createTextureView(const RenderTextureViewDesc &desc) = 0;
        virtual void setName(const std::string &name) = 0;
        // Numero de mips de la textura (para calcular indices de subresource).
        virtual uint32_t getMipLevels() const { return 1; }
    };

    inline RenderTextureCopyLocation RenderTextureCopyLocation::Subresource(const RenderTexture *texture, uint32_t mipSlice, uint32_t arraySlice)
    {
        const uint32_t mipLevels = texture ? texture->getMipLevels() : 1;
        return Subresource(texture, mipSlice + arraySlice * mipLevels);
    }

    struct RenderSampler
    {
        virtual ~RenderSampler() {}
    };

    struct RenderDescriptorSet
    {
        virtual ~RenderDescriptorSet() {}
        virtual void setTexture(uint32_t descriptorIndex, const RenderTexture *texture, RenderTextureLayout textureLayout,
                                const RenderTextureView *textureView = nullptr) = 0;
        virtual void setSampler(uint32_t descriptorIndex, const RenderSampler *sampler) = 0;
    };

    struct RenderPipelineLayout
    {
        virtual ~RenderPipelineLayout() {}
    };

    struct RenderPipeline
    {
        virtual ~RenderPipeline() {}
        virtual void setName(const std::string &name) = 0;
    };

    struct RenderFramebuffer
    {
        virtual ~RenderFramebuffer() {}
        virtual uint32_t getWidth() const = 0;
        virtual uint32_t getHeight() const = 0;
    };

    struct RenderCommandFence
    {
        virtual ~RenderCommandFence() {}
    };

    struct RenderCommandSemaphore
    {
        virtual ~RenderCommandSemaphore() {}
    };

    struct RenderQueryPool
    {
        virtual ~RenderQueryPool() {}
        virtual void queryResults() = 0;
        virtual const uint64_t *getResults() const = 0;
        virtual uint32_t getCount() const = 0;
    };

    struct RenderCommandList
    {
        virtual ~RenderCommandList() {}
        virtual void begin() = 0;
        virtual void end() = 0;
        virtual void barriers(RenderBarrierStages stages, const RenderBufferBarrier *bufferBarriers, uint32_t bufferBarriersCount,
                              const RenderTextureBarrier *textureBarriers, uint32_t textureBarriersCount) = 0;
        virtual void setFramebuffer(const RenderFramebuffer *framebuffer) = 0;
        virtual void clearColor(uint32_t attachmentIndex = 0, RenderColor colorValue = RenderColor(),
                                const RenderRect *clearRects = nullptr, uint32_t clearRectsCount = 0) = 0;
        virtual void clearDepthStencil(bool clearDepth = true, bool clearStencil = true, float depthValue = 1.0f,
                                       uint8_t stencilValue = 0, const RenderRect *clearRects = nullptr,
                                       uint32_t clearRectsCount = 0) = 0;
        virtual void setViewports(const RenderViewport *viewports, uint32_t count) = 0;
        virtual void setScissors(const RenderRect *scissorRects, uint32_t count) = 0;
        virtual void setGraphicsPipelineLayout(const RenderPipelineLayout *pipelineLayout) = 0;
        virtual void setPipeline(const RenderPipeline *pipeline) = 0;
        virtual void setGraphicsDescriptorSet(RenderDescriptorSet *descriptorSet, uint32_t setIndex) = 0;
        virtual void setGraphicsRootDescriptor(RenderBufferReference bufferReference, uint32_t rootDescriptorIndex) = 0;
        virtual void setGraphicsPushConstants(uint32_t rangeIndex, const void *data, uint32_t offset = 0, uint32_t size = 0) = 0;
        virtual void setVertexBuffers(uint32_t startSlot, const RenderVertexBufferView *views, uint32_t viewCount,
                                      const RenderInputSlot *inputSlots) = 0;
        virtual void setIndexBuffer(const RenderIndexBufferView *view) = 0;
        virtual void setDepthBias(float depthBias, float depthBiasClamp, float slopeScaledDepthBias) = 0;
        virtual void drawInstanced(uint32_t vertexCountPerInstance, uint32_t instanceCount, uint32_t startVertexLocation,
                                   uint32_t startInstanceLocation) = 0;
        virtual void drawIndexedInstanced(uint32_t indexCountPerInstance, uint32_t instanceCount, uint32_t startIndexLocation,
                                          int32_t baseVertexLocation, uint32_t startInstanceLocation) = 0;
        virtual void copyTextureRegion(const RenderTextureCopyLocation &dstLocation, const RenderTextureCopyLocation &srcLocation,
                                       uint32_t dstX = 0, uint32_t dstY = 0, uint32_t dstZ = 0,
                                       const RenderBox *srcBox = nullptr) = 0;
        virtual void copyBufferRegion(RenderBufferReference dstBuffer, RenderBufferReference srcBuffer, uint32_t size) = 0;
        virtual void copyBuffer(const RenderBuffer *dstBuffer, const RenderBuffer *srcBuffer) = 0;
        virtual void copyTexture(const RenderTexture *dstTexture, const RenderTexture *srcTexture) = 0;
        virtual void resolveTexture(const RenderTexture *dstTexture, const RenderTexture *srcTexture) = 0;
        virtual void resetQueryPool(const RenderQueryPool *queryPool, uint32_t queryFirstIndex, uint32_t queryCount) = 0;
        virtual void writeTimestamp(const RenderQueryPool *queryPool, uint32_t queryIndex) = 0;

        // Sobrecargas de conveniencia (no virtuales).
        void barriers(RenderBarrierStages stages, const std::vector<RenderBufferBarrier> &b, const std::vector<RenderTextureBarrier> &t)
        { barriers(stages, b.data(), (uint32_t)b.size(), t.data(), (uint32_t)t.size()); }
        void barriers(RenderBarrierStages stages, const RenderTextureBarrier &t)
        { barriers(stages, nullptr, 0, &t, 1); }
        void barriers(RenderBarrierStages stages, const std::vector<RenderTextureBarrier> &t)
        { barriers(stages, nullptr, 0, t.data(), (uint32_t)t.size()); }
        void barriers(RenderBarrierStages stages, const RenderBufferBarrier &b)
        { barriers(stages, &b, 1, nullptr, 0); }
        void setViewports(const RenderViewport &v) { setViewports(&v, 1); }
        void setViewports(const std::vector<RenderViewport> &v) { setViewports(v.data(), (uint32_t)v.size()); }
        void setScissors(const RenderRect &r) { setScissors(&r, 1); }
        void setScissors(const std::vector<RenderRect> &r) { setScissors(r.data(), (uint32_t)r.size()); }
        void setVertexBuffers(uint32_t startSlot, const std::vector<RenderVertexBufferView> &views,
                              const std::vector<RenderInputSlot> &slots)
        { setVertexBuffers(startSlot, views.data(), (uint32_t)views.size(), slots.data()); }
    };

    struct RenderSwapChain
    {
        virtual ~RenderSwapChain() {}
        virtual bool present(uint32_t textureIndex, RenderCommandSemaphore **waitSemaphores, uint32_t waitSemaphoreCount) = 0;
        virtual bool resize() = 0;
        virtual bool needsResize() const = 0;
        virtual void setVsyncEnabled(bool vsyncEnabled) = 0;
        virtual bool isVsyncEnabled() const = 0;
        virtual uint32_t getWidth() const = 0;
        virtual uint32_t getHeight() const = 0;
        virtual RenderTexture *getTexture(uint32_t textureIndex) = 0;
        virtual bool acquireTexture(RenderCommandSemaphore *signalSemaphore, uint32_t *textureIndex) = 0;
        virtual uint32_t getTextureCount() const = 0;
        virtual uint32_t getRefreshRate() const = 0;
        virtual bool wait() = 0;
        virtual bool isEmpty() const = 0;
    };

    struct RenderCommandQueue
    {
        virtual ~RenderCommandQueue() {}
        virtual std::unique_ptr<RenderCommandList> createCommandList(RenderCommandListType type = RenderCommandListType::DIRECT) = 0;
        virtual std::unique_ptr<RenderSwapChain> createSwapChain(RenderWindow renderWindow, uint32_t textureCount,
                                                                 RenderFormat format, uint32_t maxFrameLatency) = 0;
        virtual void executeCommandLists(const RenderCommandList **commandLists, uint32_t commandListCount,
                                         RenderCommandSemaphore **waitSemaphores = nullptr, uint32_t waitSemaphoreCount = 0,
                                         RenderCommandSemaphore **signalSemaphores = nullptr, uint32_t signalSemaphoreCount = 0,
                                         RenderCommandFence *signalFence = nullptr) = 0;
        virtual void waitForCommandFence(RenderCommandFence *fence) = 0;

        // Conveniencia.
        std::unique_ptr<RenderSwapChain> createSwapChain(const RenderSwapChainDesc &d)
        { return createSwapChain(d.window, d.textureCount, d.format, d.maxFrameLatency); }
        void executeCommandLists(const RenderCommandList *commandList, RenderCommandFence *signalFence = nullptr)
        { executeCommandLists(&commandList, 1, nullptr, 0, nullptr, 0, signalFence); }
    };

    struct RenderDevice
    {
        virtual ~RenderDevice() {}
        virtual std::unique_ptr<RenderDescriptorSet> createDescriptorSet(const RenderDescriptorSetDesc &desc) = 0;
        virtual std::unique_ptr<RenderShader> createShader(const void *data, uint64_t size, const char *entryPointName,
                                                           RenderShaderFormat format) = 0;
        virtual std::unique_ptr<RenderSampler> createSampler(const RenderSamplerDesc &desc) = 0;
        virtual std::unique_ptr<RenderPipeline> createGraphicsPipeline(const RenderGraphicsPipelineDesc &desc) = 0;
        virtual std::unique_ptr<RenderCommandQueue> createCommandQueue(RenderCommandListType type) = 0;
        virtual std::unique_ptr<RenderBuffer> createBuffer(const RenderBufferDesc &desc) = 0;
        virtual std::unique_ptr<RenderTexture> createTexture(const RenderTextureDesc &desc) = 0;
        virtual std::unique_ptr<RenderCommandFence> createCommandFence() = 0;
        virtual std::unique_ptr<RenderCommandSemaphore> createCommandSemaphore() = 0;
        virtual std::unique_ptr<RenderFramebuffer> createFramebuffer(const RenderFramebufferDesc &desc) = 0;
        virtual std::unique_ptr<RenderQueryPool> createQueryPool(uint32_t queryCount) = 0;
        virtual std::unique_ptr<RenderPipelineLayout> createPipelineLayout(const RenderPipelineLayoutDesc &desc) = 0;
        virtual const RenderDeviceCapabilities &getCapabilities() const = 0;
        virtual const RenderDeviceDescription &getDescription() const = 0;
        virtual RenderSampleCounts getSampleCountsSupported(RenderFormat format) const = 0;
        virtual void waitIdle() = 0;
    };

    struct RenderInterface
    {
        virtual ~RenderInterface() {}
        virtual std::unique_ptr<RenderDevice> createDevice(const std::string &preferredDeviceName = std::string()) = 0;
        virtual const RenderInterfaceCapabilities &getCapabilities() const = 0;
        virtual const std::string &getAPIName() const = 0;
        virtual std::vector<std::string> getDeviceNames() const = 0;
        virtual bool isValid() const = 0;
    };

    // ------------------------------------------------------------------
    // Builders (definidos tras RenderDevice porque llaman a createX)
    // ------------------------------------------------------------------
    struct RenderDescriptorSetBuilder
    {
        RenderDescriptorSetDesc desc;

        void begin() { desc = RenderDescriptorSetDesc(); }

        uint32_t addTexture(uint32_t binding, uint32_t count) { return add(RenderDescriptorRangeType::TEXTURE, binding, count); }
        uint32_t addSampler(uint32_t binding, uint32_t count) { return add(RenderDescriptorRangeType::SAMPLER, binding, count); }
        uint32_t addConstantBuffer(uint32_t binding, uint32_t count) { return add(RenderDescriptorRangeType::CONSTANT_BUFFER, binding, count); }

        void end(bool lastRangeIsBoundless = false, uint32_t boundlessRangeSize = 0)
        {
            desc.lastRangeIsBoundless = lastRangeIsBoundless;
            desc.boundlessRangeSize = boundlessRangeSize;
        }

        std::unique_ptr<RenderDescriptorSet> create(RenderDevice *device) const { return device->createDescriptorSet(desc); }

    private:
        uint32_t add(RenderDescriptorRangeType type, uint32_t binding, uint32_t count)
        {
            RenderDescriptorRange r;
            r.type = type; r.binding = binding; r.count = count;
            desc.ranges.push_back(r);
            return (uint32_t)desc.ranges.size() - 1;
        }
    };

    struct RenderPipelineLayoutBuilder
    {
        RenderPipelineLayoutDesc desc;

        void begin(bool isLocal = false, bool allowInputLayout = false)
        {
            desc = RenderPipelineLayoutDesc();
            desc.isLocal = isLocal;
            desc.allowInputLayout = allowInputLayout;
        }

        void addPushConstant(uint32_t binding, uint32_t set, uint32_t size, RenderShaderStageFlags stageFlags, uint32_t offset = 0)
        {
            RenderPushConstantRange r;
            r.binding = binding; r.set = set; r.size = size; r.stageFlags = stageFlags; r.offset = offset;
            desc.pushConstantRanges.push_back(r);
        }

        void addDescriptorSet(const RenderDescriptorSetBuilder &setBuilder) { desc.descriptorSetDescs.push_back(setBuilder.desc); }
        void addDescriptorSet(const RenderDescriptorSetDesc &setDesc) { desc.descriptorSetDescs.push_back(setDesc); }

        void addRootDescriptor(uint32_t binding, uint32_t space, RenderRootDescriptorType type = RenderRootDescriptorType::CONSTANT_BUFFER)
        {
            RenderRootDescriptorDesc r;
            r.binding = binding; r.space = space; r.type = type;
            desc.rootDescriptors.push_back(r);
        }

        void end() {}

        std::unique_ptr<RenderPipelineLayout> create(RenderDevice *device) const { return device->createPipelineLayout(desc); }
    };

    // ------------------------------------------------------------------
    // Fabrica del backend (implementada en plume_d3d11.cpp)
    // ------------------------------------------------------------------
    std::unique_ptr<RenderInterface> CreateD3D11Interface();
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
