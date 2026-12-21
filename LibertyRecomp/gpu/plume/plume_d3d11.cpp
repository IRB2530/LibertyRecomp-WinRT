//
// plume_d3d11.cpp
//
// Backend minimo de plume sobre Direct3D 11 Feature Level 9_1 / 9_3
// para LibertyRecomp en Windows 8.1 RT (ARM32, MSVC, Windows 8.1 SDK).
//
// Diseno:
//  - Los RenderCommandList graban lambdas que se reproducen en el contexto
//    inmediato al llamar a RenderCommandQueue::executeCommandLists.
//  - "Bindless" emulado: cada RenderDescriptorSet guarda arrays CPU de SRV
//    (hasta 32768) y samplers (hasta 1024). Antes de cada Draw se leen los
//    indices del constant buffer compartido (b2) y se bindean los slots
//    t0..t15 / s0..s15 con PSSetShaderResources / PSSetSamplers (y VS solo si
//    el feature level >= 10_0, ya que FL9_x no permite muestrear en VS).
//  - Los buffers en heap UPLOAD / READBACK mantienen una copia CPU ("shadow")
//    que es lo que devuelve map(); se sincroniza a la GPU al usarse
//    (vertex/index: UpdateSubresource por rango; constantes: buffer scratch).
//  - R16G16B16A16_FLOAT cae a B8G8R8A8_UNORM si el dispositivo no lo soporta
//    como render target + textura muestreable.
//
// Limitaciones conocidas (inherentes a D3D11 FL9_x):
//  - Sin swizzle de SRV (RenderComponentMapping se ignora).
//  - Sin TRIANGLE_FAN (se trata como lista de triangulos).
//  - Blend independiente solo en FL >= 10_0; en FL9 se usa renderTargetBlend[0].
//  - Instancing real solo en FL9_3; con instanceCount == 1 se usa Draw normal.
//
#include "plume_render_interface.h"

#include <d3d11_1.h>
#include <dxgi.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

#define PLUME_LOG(...) do { fprintf(stderr, "[plume-d3d11] " __VA_ARGS__); fprintf(stderr, "\n"); } while (0)

namespace plume
{
namespace
{
    // ------------------------------------------------------------------
    // Constantes de configuracion del emulador "bindless"
    // ------------------------------------------------------------------
    constexpr uint32_t kMaxSrvDescriptors     = 32768;
    constexpr uint32_t kMaxSamplerDescriptors = 1024;
    constexpr uint32_t kBoundSlots            = 16;      // t0..t15 / s0..s15 (limite FL9_x)
    constexpr uint32_t kMaxSets               = 8;
    constexpr uint32_t kMaxRoots              = 16;
    constexpr uint32_t kMaxVertexSlots        = 16;
    constexpr uint32_t kRootCBSize            = 16 * 1024; // Tamano del CB scratch por root descriptor.

    // Constant buffer compartido (b2). Layout asumido (uint32 cada entrada):
    //   texture2DIndices[16], texture3DIndices[16], textureCubeIndices[16], samplerIndices[16]
    // Ajustar si SharedConstants de video.cpp es distinto.
    constexpr uint32_t kSharedCBRegister      = 2;
    constexpr uint32_t kSharedTexture2DOffset = 0;
    constexpr uint32_t kSharedSamplerOffset   = 48 * sizeof(uint32_t);

    template <typename T> inline T AlignUp(T v, T a) { return (v + a - 1) / a * a; }

    // ------------------------------------------------------------------
    // Conversiones de formato / enums
    // ------------------------------------------------------------------
    DXGI_FORMAT ToDXGI(RenderFormat f)
    {
        switch (f)
        {
        case RenderFormat::R32G32B32A32_FLOAT: return DXGI_FORMAT_R32G32B32A32_FLOAT;
        case RenderFormat::R32G32B32_FLOAT:    return DXGI_FORMAT_R32G32B32_FLOAT;
        case RenderFormat::R32G32_FLOAT:       return DXGI_FORMAT_R32G32_FLOAT;
        case RenderFormat::R32_FLOAT:          return DXGI_FORMAT_R32_FLOAT;
        case RenderFormat::R16G16B16A16_FLOAT: return DXGI_FORMAT_R16G16B16A16_FLOAT;
        case RenderFormat::R16G16B16A16_SNORM: return DXGI_FORMAT_R16G16B16A16_SNORM;
        case RenderFormat::R16G16B16A16_SINT:  return DXGI_FORMAT_R16G16B16A16_SINT;
        case RenderFormat::R16G16_FLOAT:       return DXGI_FORMAT_R16G16_FLOAT;
        case RenderFormat::R16G16_UNORM:       return DXGI_FORMAT_R16G16_UNORM;
        case RenderFormat::R16G16_SNORM:       return DXGI_FORMAT_R16G16_SNORM;
        case RenderFormat::R16G16_SINT:        return DXGI_FORMAT_R16G16_SINT;
        case RenderFormat::R16_FLOAT:          return DXGI_FORMAT_R16_FLOAT;
        case RenderFormat::R16_UINT:           return DXGI_FORMAT_R16_UINT;
        case RenderFormat::R32_UINT:           return DXGI_FORMAT_R32_UINT;
        case RenderFormat::R8G8B8A8_UNORM:     return DXGI_FORMAT_R8G8B8A8_UNORM;
        case RenderFormat::R8G8B8A8_SNORM:     return DXGI_FORMAT_R8G8B8A8_SNORM;
        case RenderFormat::B8G8R8A8_UNORM:     return DXGI_FORMAT_B8G8R8A8_UNORM;
        case RenderFormat::R8G8_UNORM:         return DXGI_FORMAT_R8G8_UNORM;
        case RenderFormat::R8_UNORM:           return DXGI_FORMAT_R8_UNORM;
        case RenderFormat::D16_UNORM:          return DXGI_FORMAT_D16_UNORM;
        case RenderFormat::D24_UNORM_S8_UINT:  return DXGI_FORMAT_D24_UNORM_S8_UINT;
        case RenderFormat::D32_FLOAT:          return DXGI_FORMAT_D32_FLOAT;
        case RenderFormat::BC1_UNORM:          return DXGI_FORMAT_BC1_UNORM;
        case RenderFormat::BC2_UNORM:          return DXGI_FORMAT_BC2_UNORM;
        case RenderFormat::BC3_UNORM:          return DXGI_FORMAT_BC3_UNORM;

        case RenderFormat::R32G32B32A32_UINT:  return DXGI_FORMAT_R32G32B32A32_UINT;
        case RenderFormat::R32G32B32A32_SINT:  return DXGI_FORMAT_R32G32B32A32_SINT;
        case RenderFormat::R32G32B32_UINT:     return DXGI_FORMAT_R32G32B32_UINT;
        case RenderFormat::R32G32B32_SINT:     return DXGI_FORMAT_R32G32B32_SINT;
        case RenderFormat::R32G32_UINT:        return DXGI_FORMAT_R32G32_UINT;
        case RenderFormat::R32G32_SINT:        return DXGI_FORMAT_R32G32_SINT;
        case RenderFormat::R32_SINT:           return DXGI_FORMAT_R32_SINT;
        case RenderFormat::R16G16B16A16_UINT:  return DXGI_FORMAT_R16G16B16A16_UINT;
        case RenderFormat::R16G16_UINT:        return DXGI_FORMAT_R16G16_UINT;
        case RenderFormat::R16_SINT:           return DXGI_FORMAT_R16_SINT;
        case RenderFormat::R8G8B8A8_UINT:      return DXGI_FORMAT_R8G8B8A8_UINT;
        case RenderFormat::R8G8B8A8_SINT:      return DXGI_FORMAT_R8G8B8A8_SINT;
        case RenderFormat::R8G8_UINT:          return DXGI_FORMAT_R8G8_UINT;
        case RenderFormat::R8G8_SINT:          return DXGI_FORMAT_R8G8_SINT;
        case RenderFormat::R8_UINT:            return DXGI_FORMAT_R8_UINT;
        case RenderFormat::R8_SINT:            return DXGI_FORMAT_R8_SINT;

        case RenderFormat::BC1_TYPELESS:       return DXGI_FORMAT_BC1_TYPELESS;
        case RenderFormat::BC1_UNORM_SRGB:     return DXGI_FORMAT_BC1_UNORM_SRGB;
        case RenderFormat::BC2_TYPELESS:       return DXGI_FORMAT_BC2_TYPELESS;
        case RenderFormat::BC2_UNORM_SRGB:     return DXGI_FORMAT_BC2_UNORM_SRGB;
        case RenderFormat::BC3_TYPELESS:       return DXGI_FORMAT_BC3_TYPELESS;
        case RenderFormat::BC3_UNORM_SRGB:     return DXGI_FORMAT_BC3_UNORM_SRGB;
        case RenderFormat::BC4_TYPELESS:       return DXGI_FORMAT_BC4_TYPELESS;
        case RenderFormat::BC4_UNORM:          return DXGI_FORMAT_BC4_UNORM;
        case RenderFormat::BC4_SNORM:          return DXGI_FORMAT_BC4_SNORM;
        case RenderFormat::BC5_TYPELESS:       return DXGI_FORMAT_BC5_TYPELESS;
        case RenderFormat::BC5_UNORM:          return DXGI_FORMAT_BC5_UNORM;
        case RenderFormat::BC5_SNORM:          return DXGI_FORMAT_BC5_SNORM;
        case RenderFormat::BC6H_TYPELESS:      return DXGI_FORMAT_BC6H_TYPELESS;
        case RenderFormat::BC6H_UF16:          return DXGI_FORMAT_BC6H_UF16;
        case RenderFormat::BC6H_SF16:          return DXGI_FORMAT_BC6H_SF16;
        case RenderFormat::BC7_TYPELESS:       return DXGI_FORMAT_BC7_TYPELESS;
        case RenderFormat::BC7_UNORM:          return DXGI_FORMAT_BC7_UNORM;
        case RenderFormat::BC7_UNORM_SRGB:     return DXGI_FORMAT_BC7_UNORM_SRGB;
        default:                               return DXGI_FORMAT_UNKNOWN;
        }
    }

    uint32_t RowPitch(RenderFormat f, uint32_t widthTexels)
    {
        if (RenderFormatIsCompressed(f))
            return std::max(1u, (widthTexels + 3) / 4) * RenderFormatSize(f);
        return widthTexels * RenderFormatSize(f);
    }

    uint32_t RowCount(RenderFormat f, uint32_t heightTexels)
    {
        return RenderFormatIsCompressed(f) ? std::max(1u, (heightTexels + 3) / 4) : heightTexels;
    }

    D3D11_COMPARISON_FUNC ToD3D(RenderComparisonFunction f)
    {
        switch (f)
        {
        case RenderComparisonFunction::NEVER:         return D3D11_COMPARISON_NEVER;
        case RenderComparisonFunction::LESS:          return D3D11_COMPARISON_LESS;
        case RenderComparisonFunction::EQUAL:         return D3D11_COMPARISON_EQUAL;
        case RenderComparisonFunction::LESS_EQUAL:    return D3D11_COMPARISON_LESS_EQUAL;
        case RenderComparisonFunction::GREATER:       return D3D11_COMPARISON_GREATER;
        case RenderComparisonFunction::NOT_EQUAL:     return D3D11_COMPARISON_NOT_EQUAL;
        case RenderComparisonFunction::GREATER_EQUAL: return D3D11_COMPARISON_GREATER_EQUAL;
        default:                                      return D3D11_COMPARISON_ALWAYS;
        }
    }

    D3D11_BLEND ToD3D(RenderBlend b)
    {
        switch (b)
        {
        case RenderBlend::ZERO:          return D3D11_BLEND_ZERO;
        case RenderBlend::ONE:           return D3D11_BLEND_ONE;
        case RenderBlend::SRC_COLOR:     return D3D11_BLEND_SRC_COLOR;
        case RenderBlend::INV_SRC_COLOR: return D3D11_BLEND_INV_SRC_COLOR;
        case RenderBlend::SRC_ALPHA:     return D3D11_BLEND_SRC_ALPHA;
        case RenderBlend::INV_SRC_ALPHA: return D3D11_BLEND_INV_SRC_ALPHA;
        case RenderBlend::DEST_ALPHA:    return D3D11_BLEND_DEST_ALPHA;
        case RenderBlend::INV_DEST_ALPHA:return D3D11_BLEND_INV_DEST_ALPHA;
        case RenderBlend::DEST_COLOR:    return D3D11_BLEND_DEST_COLOR;
        case RenderBlend::INV_DEST_COLOR:return D3D11_BLEND_INV_DEST_COLOR;
        default:                         return D3D11_BLEND_ONE;
        }
    }

    D3D11_BLEND_OP ToD3D(RenderBlendOperation o)
    {
        switch (o)
        {
        case RenderBlendOperation::SUBTRACT:     return D3D11_BLEND_OP_SUBTRACT;
        case RenderBlendOperation::REV_SUBTRACT: return D3D11_BLEND_OP_REV_SUBTRACT;
        case RenderBlendOperation::MIN:          return D3D11_BLEND_OP_MIN;
        case RenderBlendOperation::MAX:          return D3D11_BLEND_OP_MAX;
        default:                                 return D3D11_BLEND_OP_ADD;
        }
    }

    D3D11_STENCIL_OP ToD3D(RenderStencilOp o)
    {
        switch (o)
        {
        case RenderStencilOp::ZERO:                return D3D11_STENCIL_OP_ZERO;
        case RenderStencilOp::REPLACE:             return D3D11_STENCIL_OP_REPLACE;
        case RenderStencilOp::INCREMENT_AND_CLAMP: return D3D11_STENCIL_OP_INCR_SAT;
        case RenderStencilOp::DECREMENT_AND_CLAMP: return D3D11_STENCIL_OP_DECR_SAT;
        case RenderStencilOp::INVERT:              return D3D11_STENCIL_OP_INVERT;
        case RenderStencilOp::INCREMENT_AND_WRAP:  return D3D11_STENCIL_OP_INCR;
        case RenderStencilOp::DECREMENT_AND_WRAP:  return D3D11_STENCIL_OP_DECR;
        default:                                   return D3D11_STENCIL_OP_KEEP;
        }
    }

    D3D11_TEXTURE_ADDRESS_MODE ToD3D(RenderTextureAddressMode m)
    {
        switch (m)
        {
        case RenderTextureAddressMode::MIRROR:      return D3D11_TEXTURE_ADDRESS_MIRROR;
        case RenderTextureAddressMode::CLAMP:       return D3D11_TEXTURE_ADDRESS_CLAMP;
        case RenderTextureAddressMode::BORDER:      return D3D11_TEXTURE_ADDRESS_BORDER;
        case RenderTextureAddressMode::MIRROR_ONCE: return D3D11_TEXTURE_ADDRESS_MIRROR_ONCE;
        default:                                    return D3D11_TEXTURE_ADDRESS_WRAP;
        }
    }

    D3D11_PRIMITIVE_TOPOLOGY ToD3D(RenderPrimitiveTopology t)
    {
        switch (t)
        {
        case RenderPrimitiveTopology::POINT_LIST:     return D3D11_PRIMITIVE_TOPOLOGY_POINTLIST;
        case RenderPrimitiveTopology::LINE_LIST:      return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
        case RenderPrimitiveTopology::LINE_STRIP:     return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
        case RenderPrimitiveTopology::TRIANGLE_STRIP: return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
        default:                                      return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST; // incluye TRIANGLE_FAN
        }
    }

    std::string WideToUtf8(const wchar_t *w)
    {
        int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
        if (n <= 1) return std::string();
        std::string s((size_t)n - 1, '\0');
        WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
        return s;
    }

    template <typename T> std::string KeyOf(const T &pod) { return std::string(reinterpret_cast<const char *>(&pod), sizeof(T)); }
}

    class D3D11Device;

    // ==================================================================
    // Objetos simples
    // ==================================================================
    class D3D11Shader : public RenderShader
    {
    public:
        std::vector<uint8_t> code;
        std::string entry;
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
    };

    class D3D11Buffer : public RenderBuffer
    {
    public:
        D3D11Device *dev = nullptr;
        RenderBufferDesc desc;
        ComPtr<ID3D11Buffer> gpu;        // Gemelo GPU (vertex/index o default). Puede ser null.
        std::vector<uint8_t> shadow;     // Copia CPU para heaps UPLOAD/READBACK.
        std::string name;

        void *map(uint32_t, const RenderRange *) override { return shadow.empty() ? nullptr : shadow.data(); }
        void unmap(uint32_t, const RenderRange *) override {}
        uint64_t getDeviceAddress() const override { return (uint64_t)(uintptr_t)this; }
        void setName(const std::string &n) override { name = n; }
    };

    class D3D11Sampler : public RenderSampler
    {
    public:
        ComPtr<ID3D11SamplerState> state;
    };

    class D3D11TextureView : public RenderTextureView
    {
    public:
        ComPtr<ID3D11ShaderResourceView> srv;
    };

    class D3D11Texture : public RenderTexture
    {
    public:
        D3D11Device *dev = nullptr;
        RenderTextureDesc desc;
        DXGI_FORMAT storageFormat = DXGI_FORMAT_UNKNOWN;
        DXGI_FORMAT srvFormat = DXGI_FORMAT_UNKNOWN;
        ComPtr<ID3D11Resource> resource;
        ComPtr<ID3D11ShaderResourceView> srv;
        ComPtr<ID3D11RenderTargetView> rtv;
        ComPtr<ID3D11DepthStencilView> dsv;
        std::string name;

        std::unique_ptr<RenderTextureView> createTextureView(const RenderTextureViewDesc &vd) override;
        void setName(const std::string &n) override { name = n; }
        uint32_t getMipLevels() const override { return std::max(1u, desc.mipLevels); }
    };

    class D3D11Framebuffer : public RenderFramebuffer
    {
    public:
        std::vector<const D3D11Texture *> colors;
        const D3D11Texture *depth = nullptr;
        uint32_t width = 0, height = 0;

        uint32_t getWidth() const override { return width; }
        uint32_t getHeight() const override { return height; }
    };

    class D3D11DescriptorSet : public RenderDescriptorSet
    {
    public:
        std::vector<ComPtr<ID3D11ShaderResourceView>> srvs;
        std::vector<ComPtr<ID3D11SamplerState>> samplers;

        void setTexture(uint32_t index, const RenderTexture *texture, RenderTextureLayout, const RenderTextureView *view) override
        {
            if (index >= srvs.size()) return;
            if (view) srvs[index] = static_cast<const D3D11TextureView *>(view)->srv;
            else if (texture) srvs[index] = static_cast<const D3D11Texture *>(texture)->srv;
            else srvs[index].Reset();
        }

        void setSampler(uint32_t index, const RenderSampler *sampler) override
        {
            if (index >= samplers.size()) return;
            if (sampler) samplers[index] = static_cast<const D3D11Sampler *>(sampler)->state;
            else samplers[index].Reset();
        }
    };

    class D3D11PipelineLayout : public RenderPipelineLayout
    {
    public:
        struct Push { uint32_t binding = 0, size = 0, stages = 0; ComPtr<ID3D11Buffer> cb; std::vector<uint8_t> shadow; };
        struct Root { uint32_t binding = 0; ComPtr<ID3D11Buffer> cb; };

        std::vector<Push> pushes;
        std::vector<Root> roots;
        std::vector<RenderDescriptorSetDesc> sets;
        bool allowInputLayout = false;
    };

    class D3D11Pipeline : public RenderPipeline
    {
    public:
        const D3D11PipelineLayout *layout = nullptr;
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
        ComPtr<ID3D11InputLayout> inputLayout;
        ComPtr<ID3D11BlendState> blend;
        ComPtr<ID3D11DepthStencilState> depthStencil;
        D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        UINT stencilRef = 0;
        // Rasterizer (depende del depth bias dinamico, se resuelve en el draw)
        RenderCullMode cull = RenderCullMode::NONE;
        bool frontCCW = false;
        bool depthClip = true;
        bool msaa = false;
        bool dynamicBias = false;
        int32_t bias = 0;
        float slope = 0.0f;
        std::string name;

        void setName(const std::string &n) override { name = n; }
    };

    class D3D11Fence : public RenderCommandFence {};
    class D3D11Semaphore : public RenderCommandSemaphore {};

    class D3D11QueryPool : public RenderQueryPool
    {
    public:
        ID3D11DeviceContext *ctx = nullptr;
        std::vector<ComPtr<ID3D11Query>> timestamps;
        std::vector<ComPtr<ID3D11Query>> disjoints;
        std::vector<uint64_t> results;

        void queryResults() override
        {
            for (size_t i = 0; i < results.size(); i++)
            {
                results[i] = 0;
                if (!timestamps[i] || !disjoints[i]) continue;
                UINT64 ts = 0;
                D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj = {};
                int guard = 0;
                while (ctx->GetData(disjoints[i].Get(), &dj, sizeof(dj), 0) == S_FALSE && guard++ < 100000) {}
                guard = 0;
                while (ctx->GetData(timestamps[i].Get(), &ts, sizeof(ts), 0) == S_FALSE && guard++ < 100000) {}
                if (!dj.Disjoint && dj.Frequency != 0)
                    results[i] = (uint64_t)((double)ts * 1.0e9 / (double)dj.Frequency); // nanosegundos
            }
        }

        const uint64_t *getResults() const override { return results.data(); }
        uint32_t getCount() const override { return (uint32_t)results.size(); }
    };

    // ==================================================================
    // Estado de ejecucion (contexto inmediato unico)
    // ==================================================================
    struct ExecState
    {
        const D3D11Framebuffer *fb = nullptr;
        const D3D11Pipeline *pipe = nullptr;
        const D3D11PipelineLayout *layout = nullptr;
        const D3D11DescriptorSet *sets[kMaxSets] = {};
        RenderBufferReference root[kMaxRoots];
        float depthBias = 0.0f, depthBiasClamp = 0.0f, slopeBias = 0.0f;
        bool rasterDirty = true;
        std::vector<D3D11_RECT> scissors;
        ID3D11ShaderResourceView *lastSrv[kBoundSlots] = {};
        ID3D11SamplerState *lastSamp[kBoundSlots] = {};
    };

    // ==================================================================
    // Dispositivo
    // ==================================================================
    class D3D11Device : public RenderDevice
    {
    public:
        ComPtr<ID3D11Device> device;
        ComPtr<ID3D11DeviceContext> ctx;
        ComPtr<ID3D11DeviceContext1> ctx1; // Opcional
        ComPtr<IDXGIFactory> factory;
        D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_9_1;
        bool fp16RenderTarget = false;
        RenderDeviceCapabilities caps;
        RenderDeviceDescription description;
        ExecState st;
        std::vector<uint8_t> scratch;

        std::map<std::string, ComPtr<ID3D11RasterizerState>> rasterCache;
        std::map<std::string, ComPtr<ID3D11BlendState>> blendCache;
        std::map<std::string, ComPtr<ID3D11DepthStencilState>> depthCache;

        bool init(IDXGIAdapter *adapter);

        // --- RenderDevice
        std::unique_ptr<RenderDescriptorSet> createDescriptorSet(const RenderDescriptorSetDesc &desc) override;
        std::unique_ptr<RenderShader> createShader(const void *data, uint64_t size, const char *entry, RenderShaderFormat format) override;
        std::unique_ptr<RenderSampler> createSampler(const RenderSamplerDesc &desc) override;
        std::unique_ptr<RenderPipeline> createGraphicsPipeline(const RenderGraphicsPipelineDesc &desc) override;
        std::unique_ptr<RenderCommandQueue> createCommandQueue(RenderCommandListType type) override;
        std::unique_ptr<RenderBuffer> createBuffer(const RenderBufferDesc &desc) override;
        std::unique_ptr<RenderTexture> createTexture(const RenderTextureDesc &desc) override;
        std::unique_ptr<RenderCommandFence> createCommandFence() override { return std::make_unique<D3D11Fence>(); }
        std::unique_ptr<RenderCommandSemaphore> createCommandSemaphore() override { return std::make_unique<D3D11Semaphore>(); }
        std::unique_ptr<RenderFramebuffer> createFramebuffer(const RenderFramebufferDesc &desc) override;
        std::unique_ptr<RenderQueryPool> createQueryPool(uint32_t queryCount) override;
        std::unique_ptr<RenderPipelineLayout> createPipelineLayout(const RenderPipelineLayoutDesc &desc) override;
        const RenderDeviceCapabilities &getCapabilities() const override { return caps; }
        const RenderDeviceDescription &getDescription() const override { return description; }
        RenderSampleCounts getSampleCountsSupported(RenderFormat) const override { return RenderSampleCount::COUNT_1; }
        void waitIdle() override { ctx->Flush(); }

        // --- Helpers de formato
        DXGI_FORMAT colorFormat(RenderFormat f) const
        {
            if (f == RenderFormat::R16G16B16A16_FLOAT && !fp16RenderTarget)
                return DXGI_FORMAT_B8G8R8A8_UNORM;
            return ToDXGI(f);
        }

        DXGI_FORMAT depthFormat(RenderFormat f) const
        {
            DXGI_FORMAT candidates[3];
            int n = 0;
            DXGI_FORMAT want = ToDXGI(f);
            candidates[n++] = want;
            if (want == DXGI_FORMAT_D32_FLOAT) candidates[n++] = DXGI_FORMAT_D24_UNORM_S8_UINT;
            candidates[n++] = DXGI_FORMAT_D16_UNORM;
            for (int i = 0; i < n; i++)
            {
                UINT s = 0;
                if (SUCCEEDED(device->CheckFormatSupport(candidates[i], &s)) && (s & D3D11_FORMAT_SUPPORT_DEPTH_STENCIL))
                    return candidates[i];
            }
            return want;
        }

        // --- Comandos (se ejecutan en el contexto inmediato)
        void syncBuffer(const D3D11Buffer *b, uint64_t offset, uint64_t size);
        void unbindTargetsAndTextures();
        void cmdSetFramebuffer(const D3D11Framebuffer *fb);
        void cmdClearColor(uint32_t idx, const RenderColor &c, const std::vector<RenderRect> &rects);
        void cmdClearDepth(bool d, bool s, float dv, uint8_t sv);
        void cmdSetViewports(const std::vector<RenderViewport> &v);
        void cmdSetScissors(const std::vector<RenderRect> &r);
        void cmdSetLayout(const D3D11PipelineLayout *l);
        void cmdSetPipeline(const D3D11Pipeline *p);
        void cmdSetRoot(const RenderBufferReference &ref, uint32_t index);
        void cmdSetPush(uint32_t index, const std::vector<uint8_t> &data, uint32_t offset, uint32_t size);
        void cmdSetVertexBuffers(uint32_t start, const std::vector<RenderVertexBufferView> &views, const std::vector<RenderInputSlot> &slots);
        void cmdSetIndexBuffer(const RenderIndexBufferView &view);
        void cmdDraw(uint32_t vc, uint32_t ic, uint32_t sv, uint32_t si);
        void cmdDrawIndexed(uint32_t ic, uint32_t instc, uint32_t si, int32_t bv, uint32_t sinst);
        void cmdCopyTextureRegion(const RenderTextureCopyLocation &dst, const RenderTextureCopyLocation &src,
                                  uint32_t dx, uint32_t dy, uint32_t dz, bool hasBox, const RenderBox &box);
        void cmdCopyBufferRegion(const RenderBufferReference &dst, const RenderBufferReference &src, uint64_t size);
        void cmdCopyTexture(const D3D11Texture *dst, const D3D11Texture *src);
        void cmdResolveTexture(const D3D11Texture *dst, const D3D11Texture *src);
        void cmdTimestamp(D3D11QueryPool *pool, uint32_t index);

        void releaseOutputBindings()
        {
            ctx->OMSetRenderTargets(0, nullptr, nullptr);
            st.fb = nullptr;
            ctx->Flush();
        }

    private:
        void applyRaster();
        void bindRoot(uint32_t index);
        void bindDescriptors();
        void prepareDraw();
        ID3D11RasterizerState *getRaster();
    };

    // ==================================================================
    // Textura: vistas
    // ==================================================================
    std::unique_ptr<RenderTextureView> D3D11Texture::createTextureView(const RenderTextureViewDesc &vd)
    {
        if (!dev || !resource) return nullptr;
        auto v = std::make_unique<D3D11TextureView>();
        D3D11_SHADER_RESOURCE_VIEW_DESC sd = {};
        sd.Format = (vd.format == RenderFormat::UNKNOWN) ? srvFormat : static_cast<D3D11Device *>(dev)->colorFormat(vd.format);
        UINT mips = vd.mipLevels ? vd.mipLevels : (UINT)-1;
        bool ms = desc.multisampling.sampleCount > 1;

        switch (vd.dimension)
        {
        case RenderTextureViewDimension::TEXTURE_3D:
            sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
            sd.Texture3D.MostDetailedMip = vd.mipSlice; sd.Texture3D.MipLevels = mips;
            break;
        case RenderTextureViewDimension::TEXTURE_CUBE:
            sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
            sd.TextureCube.MostDetailedMip = vd.mipSlice; sd.TextureCube.MipLevels = mips;
            break;
        case RenderTextureViewDimension::TEXTURE_1D:
        case RenderTextureViewDimension::TEXTURE_2D:
        default:
            if (ms) sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS;
            else
            {
                sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                sd.Texture2D.MostDetailedMip = vd.mipSlice; sd.Texture2D.MipLevels = mips;
            }
            break;
        }

        if (FAILED(static_cast<D3D11Device *>(dev)->device->CreateShaderResourceView(resource.Get(), &sd, v->srv.GetAddressOf())))
        {
            PLUME_LOG("CreateShaderResourceView (view) fallo");
            return nullptr;
        }
        return v;
    }

    // ==================================================================
    // Command list / queue / swapchain
    // ==================================================================
    class D3D11CommandList : public RenderCommandList
    {
    public:
        typedef std::function<void(D3D11Device &)> Cmd;
        D3D11Device *dev = nullptr;
        std::vector<Cmd> cmds;

        void begin() override { cmds.clear(); }
        void end() override {}

        void barriers(RenderBarrierStages, const RenderBufferBarrier *, uint32_t, const RenderTextureBarrier *, uint32_t) override {}

        void setFramebuffer(const RenderFramebuffer *fb) override
        {
            auto f = static_cast<const D3D11Framebuffer *>(fb);
            cmds.push_back([f](D3D11Device &d) { d.cmdSetFramebuffer(f); });
        }

        void clearColor(uint32_t idx, RenderColor c, const RenderRect *rects, uint32_t count) override
        {
            std::vector<RenderRect> r(rects, rects + (rects ? count : 0));
            cmds.push_back([idx, c, r](D3D11Device &d) { d.cmdClearColor(idx, c, r); });
        }

        void clearDepthStencil(bool cd, bool cs, float dv, uint8_t sv, const RenderRect *, uint32_t) override
        {
            cmds.push_back([cd, cs, dv, sv](D3D11Device &d) { d.cmdClearDepth(cd, cs, dv, sv); });
        }

        void setViewports(const RenderViewport *v, uint32_t count) override
        {
            std::vector<RenderViewport> vv(v, v + count);
            cmds.push_back([vv](D3D11Device &d) { d.cmdSetViewports(vv); });
        }

        void setScissors(const RenderRect *r, uint32_t count) override
        {
            std::vector<RenderRect> rr(r, r + count);
            cmds.push_back([rr](D3D11Device &d) { d.cmdSetScissors(rr); });
        }

        void setGraphicsPipelineLayout(const RenderPipelineLayout *l) override
        {
            auto p = static_cast<const D3D11PipelineLayout *>(l);
            cmds.push_back([p](D3D11Device &d) { d.cmdSetLayout(p); });
        }

        void setPipeline(const RenderPipeline *pl) override
        {
            auto p = static_cast<const D3D11Pipeline *>(pl);
            cmds.push_back([p](D3D11Device &d) { d.cmdSetPipeline(p); });
        }

        void setGraphicsDescriptorSet(RenderDescriptorSet *set, uint32_t index) override
        {
            auto s = static_cast<const D3D11DescriptorSet *>(set);
            cmds.push_back([s, index](D3D11Device &d) { if (index < kMaxSets) d.st.sets[index] = s; });
        }

        void setGraphicsRootDescriptor(RenderBufferReference ref, uint32_t index) override
        {
            cmds.push_back([ref, index](D3D11Device &d) { d.cmdSetRoot(ref, index); });
        }

        void setGraphicsPushConstants(uint32_t index, const void *data, uint32_t offset, uint32_t size) override
        {
            // Si size == 0 se asume el rango completo (se resuelve al ejecutar).
            const uint8_t *p = static_cast<const uint8_t *>(data);
            std::vector<uint8_t> bytes;
            if (size) bytes.assign(p, p + size);
            else bytes.assign(p, p + 4096); // se recorta al tamano real del rango al ejecutar
            cmds.push_back([index, bytes, offset, size](D3D11Device &d) { d.cmdSetPush(index, bytes, offset, size); });
        }

        void setVertexBuffers(uint32_t start, const RenderVertexBufferView *views, uint32_t count, const RenderInputSlot *slots) override
        {
            std::vector<RenderVertexBufferView> v(views, views + count);
            std::vector<RenderInputSlot> s;
            if (slots) s.assign(slots, slots + count);
            cmds.push_back([start, v, s](D3D11Device &d) { d.cmdSetVertexBuffers(start, v, s); });
        }

        void setIndexBuffer(const RenderIndexBufferView *view) override
        {
            if (!view) return;
            RenderIndexBufferView v = *view;
            cmds.push_back([v](D3D11Device &d) { d.cmdSetIndexBuffer(v); });
        }

        void setDepthBias(float bias, float clamp, float slope) override
        {
            cmds.push_back([bias, clamp, slope](D3D11Device &d)
            {
                d.st.depthBias = bias; d.st.depthBiasClamp = clamp; d.st.slopeBias = slope; d.st.rasterDirty = true;
            });
        }

        void drawInstanced(uint32_t vc, uint32_t ic, uint32_t sv, uint32_t si) override
        {
            cmds.push_back([=](D3D11Device &d) { d.cmdDraw(vc, ic, sv, si); });
        }

        void drawIndexedInstanced(uint32_t ic, uint32_t instc, uint32_t si, int32_t bv, uint32_t sinst) override
        {
            cmds.push_back([=](D3D11Device &d) { d.cmdDrawIndexed(ic, instc, si, bv, sinst); });
        }

        void copyTextureRegion(const RenderTextureCopyLocation &dst, const RenderTextureCopyLocation &src,
                               uint32_t dx, uint32_t dy, uint32_t dz, const RenderBox *srcBox) override
        {
            bool hasBox = srcBox != nullptr;
            RenderBox box = srcBox ? *srcBox : RenderBox();
            cmds.push_back([=](D3D11Device &d) { d.cmdCopyTextureRegion(dst, src, dx, dy, dz, hasBox, box); });
        }

        void copyBufferRegion(RenderBufferReference dst, RenderBufferReference src, uint32_t size) override
        {
            cmds.push_back([=](D3D11Device &d) { d.cmdCopyBufferRegion(dst, src, size); });
        }

        void copyBuffer(const RenderBuffer *dst, const RenderBuffer *src) override
        {
            auto d0 = static_cast<const D3D11Buffer *>(dst);
            auto s0 = static_cast<const D3D11Buffer *>(src);
            uint32_t size = std::min(d0->desc.size, s0->desc.size);
            cmds.push_back([=](D3D11Device &d) { d.cmdCopyBufferRegion(RenderBufferReference(d0, 0), RenderBufferReference(s0, 0), size); });
        }

        void copyTexture(const RenderTexture *dst, const RenderTexture *src) override
        {
            auto d0 = static_cast<const D3D11Texture *>(dst);
            auto s0 = static_cast<const D3D11Texture *>(src);
            cmds.push_back([=](D3D11Device &d) { d.cmdCopyTexture(d0, s0); });
        }

        void resolveTexture(const RenderTexture *dst, const RenderTexture *src) override
        {
            auto d0 = static_cast<const D3D11Texture *>(dst);
            auto s0 = static_cast<const D3D11Texture *>(src);
            cmds.push_back([=](D3D11Device &d) { d.cmdResolveTexture(d0, s0); });
        }

        void resetQueryPool(const RenderQueryPool *, uint32_t, uint32_t) override {}

        void writeTimestamp(const RenderQueryPool *pool, uint32_t index) override
        {
            auto p = const_cast<D3D11QueryPool *>(static_cast<const D3D11QueryPool *>(pool));
            cmds.push_back([p, index](D3D11Device &d) { d.cmdTimestamp(p, index); });
        }
    };

    class D3D11SwapChain : public RenderSwapChain
    {
    public:
        D3D11Device *dev = nullptr;
        ComPtr<IDXGISwapChain> sc;
        RenderWindow window = RenderWindow();
        RenderFormat format = RenderFormat::B8G8R8A8_UNORM;
        uint32_t width = 0, height = 0;
        bool vsync = true;
        std::unique_ptr<D3D11Texture> backbuffer;

        bool create(D3D11Device *d, RenderWindow wnd, RenderFormat fmt)
        {
            dev = d; window = wnd; format = fmt;
            queryClientSize(width, height);

            DXGI_SWAP_CHAIN_DESC sd = {};
            sd.BufferDesc.Width = width;
            sd.BufferDesc.Height = height;
            sd.BufferDesc.Format = dev->colorFormat(fmt == RenderFormat::UNKNOWN ? RenderFormat::B8G8R8A8_UNORM : fmt);
            sd.SampleDesc.Count = 1;
            sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            sd.BufferCount = 2;
            sd.OutputWindow = wnd;
            sd.Windowed = TRUE;
            sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

            if (FAILED(dev->factory->CreateSwapChain(dev->device.Get(), &sd, sc.GetAddressOf())))
            {
                PLUME_LOG("CreateSwapChain fallo");
                return false;
            }
            dev->factory->MakeWindowAssociation(wnd, DXGI_MWA_NO_ALT_ENTER);
            return fetchBackbuffer();
        }

        void queryClientSize(uint32_t &w, uint32_t &h) const
        {
            RECT rc = {};
            if (window && GetClientRect(window, &rc))
            {
                w = (uint32_t)std::max<LONG>(1, rc.right - rc.left);
                h = (uint32_t)std::max<LONG>(1, rc.bottom - rc.top);
            }
            else { w = std::max(1u, width); h = std::max(1u, height); }
        }

        bool fetchBackbuffer()
        {
            ComPtr<ID3D11Texture2D> tex;
            if (FAILED(sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void **>(tex.GetAddressOf())))) return false;

            D3D11_TEXTURE2D_DESC td = {};
            tex->GetDesc(&td);

            backbuffer = std::make_unique<D3D11Texture>();
            backbuffer->dev = dev;
            backbuffer->desc = RenderTextureDesc::Texture2D(td.Width, td.Height, 1, format, RenderTextureFlag::RENDER_TARGET);
            backbuffer->storageFormat = td.Format;
            backbuffer->resource = tex;
            if (FAILED(dev->device->CreateRenderTargetView(tex.Get(), nullptr, backbuffer->rtv.GetAddressOf()))) return false;
            width = td.Width; height = td.Height;
            return true;
        }

        bool present(uint32_t, RenderCommandSemaphore **, uint32_t) override
        {
            HRESULT hr = sc->Present(vsync ? 1 : 0, 0);
            return SUCCEEDED(hr) || hr == DXGI_STATUS_OCCLUDED;
        }

        bool resize() override
        {
            uint32_t w, h;
            queryClientSize(w, h);
            dev->releaseOutputBindings();
            backbuffer.reset();
            if (FAILED(sc->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0))) { PLUME_LOG("ResizeBuffers fallo"); return false; }
            return fetchBackbuffer();
        }

        bool needsResize() const override
        {
            uint32_t w, h;
            queryClientSize(w, h);
            return w != width || h != height;
        }

        void setVsyncEnabled(bool v) override { vsync = v; }
        bool isVsyncEnabled() const override { return vsync; }
        uint32_t getWidth() const override { return width; }
        uint32_t getHeight() const override { return height; }
        RenderTexture *getTexture(uint32_t) override { return backbuffer.get(); }

        bool acquireTexture(RenderCommandSemaphore *, uint32_t *textureIndex) override
        {
            if (textureIndex) *textureIndex = 0; // DXGI clasico: siempre el buffer 0.
            return backbuffer != nullptr;
        }

        uint32_t getTextureCount() const override { return 1; }

        uint32_t getRefreshRate() const override
        {
            DEVMODEW dm = {};
            dm.dmSize = sizeof(dm);
            if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 1)
                return dm.dmDisplayFrequency;
            return 60;
        }

        bool wait() override { return true; }
        bool isEmpty() const override { return sc == nullptr; }
    };

    class D3D11CommandQueue : public RenderCommandQueue
    {
    public:
        D3D11Device *dev = nullptr;

        std::unique_ptr<RenderCommandList> createCommandList(RenderCommandListType = RenderCommandListType::DIRECT) override
        {
            auto l = std::make_unique<D3D11CommandList>();
            l->dev = dev;
            return l;
        }

        std::unique_ptr<RenderSwapChain> createSwapChain(RenderWindow wnd, uint32_t, RenderFormat format, uint32_t) override
        {
            auto s = std::make_unique<D3D11SwapChain>();
            if (!s->create(dev, wnd, format)) return nullptr;
            return s;
        }

        void executeCommandLists(const RenderCommandList **lists, uint32_t count, RenderCommandSemaphore **, uint32_t,
                                 RenderCommandSemaphore **, uint32_t, RenderCommandFence *) override
        {
            for (uint32_t i = 0; i < count; i++)
            {
                auto l = static_cast<const D3D11CommandList *>(lists[i]);
                for (const auto &c : l->cmds) c(*dev);
            }
        }

        void waitForCommandFence(RenderCommandFence *) override {} // Contexto inmediato: ya ejecutado.
    };

    // ==================================================================
    // Implementacion de D3D11Device
    // ==================================================================
    bool D3D11Device::init(IDXGIAdapter *adapter)
    {
        const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_9_3, D3D_FEATURE_LEVEL_9_1 };
        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#if defined(_DEBUG)
        flags |= D3D11_CREATE_DEVICE_DEBUG; // Solo en Debug; Release nunca activa la debug layer.
#endif
        D3D_DRIVER_TYPE type = adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE;
        HRESULT hr = D3D11CreateDevice(adapter, type, nullptr, flags, levels, 2, D3D11_SDK_VERSION,
                                       device.GetAddressOf(), &featureLevel, ctx.GetAddressOf());
#if defined(_DEBUG)
        if (FAILED(hr))
        {
            flags &= ~D3D11_CREATE_DEVICE_DEBUG;
            hr = D3D11CreateDevice(adapter, type, nullptr, flags, levels, 2, D3D11_SDK_VERSION,
                                   device.GetAddressOf(), &featureLevel, ctx.GetAddressOf());
        }
#endif
        if (FAILED(hr) && !adapter)
            hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, levels, 2, D3D11_SDK_VERSION,
                                   device.GetAddressOf(), &featureLevel, ctx.GetAddressOf());
        if (FAILED(hr))
        {
            PLUME_LOG("D3D11CreateDevice fallo (0x%08X)", (unsigned)hr);
            return false;
        }

        ctx.As(&ctx1); // Puede fallar en runtimes sin 11.1: se ignora.

        ComPtr<IDXGIDevice> dxgiDevice;
        ComPtr<IDXGIAdapter> dxgiAdapter;
        if (SUCCEEDED(device.As(&dxgiDevice)) && SUCCEEDED(dxgiDevice->GetAdapter(dxgiAdapter.GetAddressOf())))
        {
            DXGI_ADAPTER_DESC ad = {};
            if (SUCCEEDED(dxgiAdapter->GetDesc(&ad)))
            {
                description.name = WideToUtf8(ad.Description);
                description.vendor = ad.VendorId;
                description.dedicatedVideoMemory = ad.DedicatedVideoMemory;
                description.type = RenderDeviceType::INTEGRATED;
            }
            dxgiAdapter->GetParent(__uuidof(IDXGIFactory), reinterpret_cast<void **>(factory.GetAddressOf()));
        }
        if (!factory) return false;

        UINT s = 0;
        const UINT need = D3D11_FORMAT_SUPPORT_RENDER_TARGET | D3D11_FORMAT_SUPPORT_TEXTURE2D | D3D11_FORMAT_SUPPORT_SHADER_SAMPLE;
        fp16RenderTarget = SUCCEEDED(device->CheckFormatSupport(DXGI_FORMAT_R16G16B16A16_FLOAT, &s)) && ((s & need) == need);

        caps.maxTextureSize = featureLevel >= D3D_FEATURE_LEVEL_10_0 ? 8192 : (featureLevel >= D3D_FEATURE_LEVEL_9_3 ? 4096 : 2048);
        caps.descriptorIndexing = true;   // Emulado por CPU.
        caps.dynamicDepthBias = true;     // Se resuelve con rasterizer states cacheados.
        caps.uma = true;
        caps.triangleFan = false;

        scratch.resize(kRootCBSize);
        PLUME_LOG("Dispositivo: %s | FL=0x%X | FP16 RT=%d", description.name.c_str(), (unsigned)featureLevel, (int)fp16RenderTarget);
        return true;
    }

    std::unique_ptr<RenderDescriptorSet> D3D11Device::createDescriptorSet(const RenderDescriptorSetDesc &desc)
    {
        auto set = std::make_unique<D3D11DescriptorSet>();
        uint32_t srvCount = 0, sampCount = 0;
        for (size_t i = 0; i < desc.ranges.size(); i++)
        {
            uint32_t count = desc.ranges[i].count;
            if (desc.lastRangeIsBoundless && i + 1 == desc.ranges.size() && desc.boundlessRangeSize)
                count = desc.boundlessRangeSize;
            if (desc.ranges[i].type == RenderDescriptorRangeType::TEXTURE) srvCount += count;
            else if (desc.ranges[i].type == RenderDescriptorRangeType::SAMPLER) sampCount += count;
        }
        set->srvs.resize(std::min(srvCount, kMaxSrvDescriptors));
        set->samplers.resize(std::min(sampCount, kMaxSamplerDescriptors));
        return set;
    }

    std::unique_ptr<RenderShader> D3D11Device::createShader(const void *data, uint64_t size, const char *entry, RenderShaderFormat format)
    {
        if (format != RenderShaderFormat::DXBC || !data || !size) return nullptr;
        auto s = std::make_unique<D3D11Shader>();
        s->code.assign(static_cast<const uint8_t *>(data), static_cast<const uint8_t *>(data) + size);
        if (entry) s->entry = entry;
        return s; // VS/PS se crean al construir el pipeline (alli se sabe la etapa).
    }

    std::unique_ptr<RenderSampler> D3D11Device::createSampler(const RenderSamplerDesc &d)
    {
        D3D11_SAMPLER_DESC sd = {};
        D3D11_FILTER_REDUCTION_TYPE red = d.comparisonEnabled ? D3D11_FILTER_REDUCTION_TYPE_COMPARISON : D3D11_FILTER_REDUCTION_TYPE_STANDARD;
        UINT minF = d.minFilter == RenderFilter::LINEAR ? 1 : 0;
        UINT magF = d.magFilter == RenderFilter::LINEAR ? 1 : 0;
        UINT mipF = d.mipmapMode == RenderMipmapMode::LINEAR ? 1 : 0;
        sd.Filter = d.anisotropyEnabled
            ? (D3D11_FILTER)(D3D11_ANISOTROPIC_FILTERING_BIT | D3D11_ENCODE_BASIC_FILTER(1, 1, 1, red))
            : D3D11_ENCODE_BASIC_FILTER(minF, magF, mipF, red);
        sd.AddressU = ToD3D(d.addressU);
        sd.AddressV = ToD3D(d.addressV);
        sd.AddressW = ToD3D(d.addressW);
        sd.MipLODBias = d.mipLODBias;
        UINT maxAniso = featureLevel >= D3D_FEATURE_LEVEL_9_3 ? 16u : 2u;
        sd.MaxAnisotropy = std::max(1u, std::min(d.maxAnisotropy, maxAniso));
        sd.ComparisonFunc = d.comparisonEnabled ? ToD3D(d.comparisonFunc) : D3D11_COMPARISON_NEVER;
        float bc = d.borderColor == RenderBorderColor::OPAQUE_WHITE ? 1.0f : 0.0f;
        float ba = d.borderColor == RenderBorderColor::TRANSPARENT_BLACK ? 0.0f : 1.0f;
        sd.BorderColor[0] = sd.BorderColor[1] = sd.BorderColor[2] = bc;
        sd.BorderColor[3] = ba;
        sd.MinLOD = d.minLOD;
        sd.MaxLOD = d.maxLOD;

        auto s = std::make_unique<D3D11Sampler>();
        if (FAILED(device->CreateSamplerState(&sd, s->state.GetAddressOf())))
        {
            PLUME_LOG("CreateSamplerState fallo");
            return nullptr;
        }
        return s;
    }

    std::unique_ptr<RenderCommandQueue> D3D11Device::createCommandQueue(RenderCommandListType)
    {
        auto q = std::make_unique<D3D11CommandQueue>();
        q->dev = this;
        return q;
    }

    std::unique_ptr<RenderBuffer> D3D11Device::createBuffer(const RenderBufferDesc &d)
    {
        auto b = std::make_unique<D3D11Buffer>();
        b->dev = this;
        b->desc = d;

        bool cpuSide = d.heapType == RenderHeapType::UPLOAD || d.heapType == RenderHeapType::READBACK || d.heapType == RenderHeapType::GPU_UPLOAD;
        if (cpuSide) b->shadow.assign(d.size, 0);

        UINT bind = 0;
        if (d.flags & RenderBufferFlag::VERTEX) bind |= D3D11_BIND_VERTEX_BUFFER;
        if (d.flags & RenderBufferFlag::INDEX)  bind |= D3D11_BIND_INDEX_BUFFER;
        // D3D11 no permite combinar CONSTANT con otros bind flags. Las constantes de buffers
        // con shadow pasan por un CB scratch; solo los buffers DEFAULT puramente "constant" tienen CB real.
        if (bind == 0 && (d.flags & RenderBufferFlag::CONSTANT) && !cpuSide) bind = D3D11_BIND_CONSTANT_BUFFER;
        if (bind == 0 && !cpuSide) bind = D3D11_BIND_VERTEX_BUFFER; // Destino de copias.

        if (bind != 0 && d.heapType != RenderHeapType::READBACK)
        {
            D3D11_BUFFER_DESC bd = {};
            bd.ByteWidth = AlignUp<UINT>(std::max(16u, d.size), 16u);
            bd.Usage = D3D11_USAGE_DEFAULT;
            bd.BindFlags = bind;
            if (FAILED(device->CreateBuffer(&bd, nullptr, b->gpu.GetAddressOf())))
            {
                PLUME_LOG("CreateBuffer fallo (size=%u)", d.size);
                return nullptr;
            }
        }
        return b;
    }

    std::unique_ptr<RenderTexture> D3D11Device::createTexture(const RenderTextureDesc &d)
    {
        auto t = std::make_unique<D3D11Texture>();
        t->dev = this;
        t->desc = d;

        bool depth = RenderFormatIsDepth(d.format) || (d.flags & RenderTextureFlag::DEPTH_TARGET);
        bool rt = (d.flags & RenderTextureFlag::RENDER_TARGET) != 0;
        bool depthSampleable = depth && featureLevel >= D3D_FEATURE_LEVEL_10_0; // FL9_x no muestrea depth.

        DXGI_FORMAT dsvFmt = DXGI_FORMAT_UNKNOWN;
        DXGI_FORMAT fmt = depth ? depthFormat(d.format) : colorFormat(d.format);
        DXGI_FORMAT srvFmt = fmt;
        if (depthSampleable)
        {
            dsvFmt = fmt;
            switch (fmt)
            {
            case DXGI_FORMAT_D16_UNORM:          fmt = DXGI_FORMAT_R16_TYPELESS;   srvFmt = DXGI_FORMAT_R16_UNORM; break;
            case DXGI_FORMAT_D24_UNORM_S8_UINT: fmt = DXGI_FORMAT_R24G8_TYPELESS; srvFmt = DXGI_FORMAT_R24_UNORM_X8_TYPELESS; break;
            case DXGI_FORMAT_D32_FLOAT:          fmt = DXGI_FORMAT_R32_TYPELESS;   srvFmt = DXGI_FORMAT_R32_FLOAT; break;
            default: break;
            }
        }
        else if (depth) dsvFmt = fmt;

        UINT bind = 0;
        if (!depth || depthSampleable) bind |= D3D11_BIND_SHADER_RESOURCE;
        if (rt) bind |= D3D11_BIND_RENDER_TARGET;
        if (depth) bind |= D3D11_BIND_DEPTH_STENCIL;

        UINT sc = std::max(1u, d.multisampling.sampleCount);
        if (sc > 1)
        {
            UINT q = 0;
            if (FAILED(device->CheckMultisampleQualityLevels(fmt, sc, &q)) || q == 0) sc = 1;
        }

        t->storageFormat = fmt;
        t->srvFormat = srvFmt;
        UINT mips = std::max(1u, d.mipLevels);

        if (d.dimension == RenderTextureDimension::TEXTURE_3D)
        {
            D3D11_TEXTURE3D_DESC td = {};
            td.Width = d.width; td.Height = d.height; td.Depth = std::max(1u, d.depth);
            td.MipLevels = mips; td.Format = fmt; td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = bind;
            ComPtr<ID3D11Texture3D> tex;
            if (FAILED(device->CreateTexture3D(&td, nullptr, tex.GetAddressOf()))) { PLUME_LOG("CreateTexture3D fallo"); return nullptr; }
            t->resource = tex;
        }
        else
        {
            D3D11_TEXTURE2D_DESC td = {};
            td.Width = d.width;
            td.Height = std::max(1u, d.height); // TEXTURE_1D se emula como 2D con alto 1.
            td.MipLevels = mips;
            td.ArraySize = d.cubeMap ? 6 : std::max(1u, d.arraySize);
            td.Format = fmt;
            td.SampleDesc.Count = sc;
            td.Usage = D3D11_USAGE_DEFAULT;
            td.BindFlags = bind;
            td.MiscFlags = d.cubeMap ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
            ComPtr<ID3D11Texture2D> tex;
            if (FAILED(device->CreateTexture2D(&td, nullptr, tex.GetAddressOf())))
            {
                PLUME_LOG("CreateTexture2D fallo (%ux%u fmt=%d)", d.width, d.height, (int)fmt);
                return nullptr;
            }
            t->resource = tex;
        }

        if (bind & D3D11_BIND_SHADER_RESOURCE)
        {
            D3D11_SHADER_RESOURCE_VIEW_DESC sd = {};
            sd.Format = srvFmt;
            if (d.dimension == RenderTextureDimension::TEXTURE_3D)
            { sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D; sd.Texture3D.MipLevels = mips; }
            else if (d.cubeMap)
            { sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE; sd.TextureCube.MipLevels = mips; }
            else if (sc > 1)
            { sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS; }
            else
            { sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sd.Texture2D.MipLevels = mips; }
            device->CreateShaderResourceView(t->resource.Get(), &sd, t->srv.GetAddressOf());
        }
        if (rt)
            device->CreateRenderTargetView(t->resource.Get(), nullptr, t->rtv.GetAddressOf());
        if (depth)
        {
            D3D11_DEPTH_STENCIL_VIEW_DESC dd = {};
            dd.Format = dsvFmt;
            dd.ViewDimension = sc > 1 ? D3D11_DSV_DIMENSION_TEXTURE2DMS : D3D11_DSV_DIMENSION_TEXTURE2D;
            device->CreateDepthStencilView(t->resource.Get(), &dd, t->dsv.GetAddressOf());
        }
        return t;
    }

    std::unique_ptr<RenderFramebuffer> D3D11Device::createFramebuffer(const RenderFramebufferDesc &d)
    {
        auto f = std::make_unique<D3D11Framebuffer>();
        for (uint32_t i = 0; i < d.colorAttachmentsCount; i++)
            f->colors.push_back(static_cast<const D3D11Texture *>(d.colorAttachments[i]));
        f->depth = static_cast<const D3D11Texture *>(d.depthAttachment); // DSV de solo lectura no disponible en FL9: se usa el normal.
        const D3D11Texture *ref = !f->colors.empty() ? f->colors[0] : f->depth;
        if (ref) { f->width = ref->desc.width; f->height = ref->desc.height; }
        return f;
    }

    std::unique_ptr<RenderQueryPool> D3D11Device::createQueryPool(uint32_t count)
    {
        auto p = std::make_unique<D3D11QueryPool>();
        p->ctx = ctx.Get();
        p->timestamps.resize(count);
        p->disjoints.resize(count);
        p->results.assign(count, 0);
        D3D11_QUERY_DESC qd = {};
        for (uint32_t i = 0; i < count; i++)
        {
            qd.Query = D3D11_QUERY_TIMESTAMP;
            device->CreateQuery(&qd, p->timestamps[i].GetAddressOf());
            qd.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
            device->CreateQuery(&qd, p->disjoints[i].GetAddressOf());
        }
        return p;
    }

    std::unique_ptr<RenderPipelineLayout> D3D11Device::createPipelineLayout(const RenderPipelineLayoutDesc &d)
    {
        auto l = std::make_unique<D3D11PipelineLayout>();
        l->allowInputLayout = d.allowInputLayout;
        l->sets = d.descriptorSetDescs;

        for (const auto &pr : d.pushConstantRanges)
        {
            D3D11PipelineLayout::Push p;
            p.binding = pr.binding;
            p.size = std::max(16u, AlignUp(pr.offset + pr.size, 16u));
            p.stages = pr.stageFlags;
            p.shadow.assign(p.size, 0);
            D3D11_BUFFER_DESC bd = {};
            bd.ByteWidth = p.size; bd.Usage = D3D11_USAGE_DEFAULT; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            if (FAILED(device->CreateBuffer(&bd, nullptr, p.cb.GetAddressOf()))) return nullptr;
            l->pushes.push_back(std::move(p));
        }

        for (const auto &rd : d.rootDescriptors)
        {
            D3D11PipelineLayout::Root r;
            r.binding = rd.binding;
            D3D11_BUFFER_DESC bd = {};
            bd.ByteWidth = kRootCBSize; bd.Usage = D3D11_USAGE_DEFAULT; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            if (FAILED(device->CreateBuffer(&bd, nullptr, r.cb.GetAddressOf()))) return nullptr;
            l->roots.push_back(std::move(r));
        }
        return l;
    }

    std::unique_ptr<RenderPipeline> D3D11Device::createGraphicsPipeline(const RenderGraphicsPipelineDesc &d)
    {
        auto p = std::make_unique<D3D11Pipeline>();
        p->layout = static_cast<const D3D11PipelineLayout *>(d.pipelineLayout);
        p->topology = ToD3D(d.primitiveTopology);
        p->cull = d.cullMode;
        p->frontCCW = d.frontFace == RenderFrontFace::COUNTER_CLOCKWISE;
        p->depthClip = d.depthClipEnabled;
        p->msaa = d.multisampling.sampleCount > 1;
        p->dynamicBias = d.dynamicDepthBiasEnabled;
        p->bias = d.depthBias;
        p->slope = d.slopeScaledDepthBias;
        p->stencilRef = d.stencilReference;

        // --- Shaders (DXBC)
        auto vsh = static_cast<D3D11Shader *>(const_cast<RenderShader *>(d.vertexShader));
        auto psh = static_cast<D3D11Shader *>(const_cast<RenderShader *>(d.pixelShader));
        if (vsh)
        {
            if (!vsh->vs && FAILED(device->CreateVertexShader(vsh->code.data(), vsh->code.size(), nullptr, vsh->vs.GetAddressOf())))
            { PLUME_LOG("CreateVertexShader fallo"); return nullptr; }
            p->vs = vsh->vs;
        }
        if (psh)
        {
            if (!psh->ps && FAILED(device->CreatePixelShader(psh->code.data(), psh->code.size(), nullptr, psh->ps.GetAddressOf())))
            { PLUME_LOG("CreatePixelShader fallo"); return nullptr; }
            p->ps = psh->ps;
        }

        // --- Input layout
        if (vsh && d.inputElementsCount)
        {
            std::vector<D3D11_INPUT_ELEMENT_DESC> els(d.inputElementsCount);
            for (uint32_t i = 0; i < d.inputElementsCount; i++)
            {
                const RenderInputElement &e = d.inputElements[i];
                bool perInstance = false;
                for (uint32_t s = 0; s < d.inputSlotsCount; s++)
                    if (d.inputSlots[s].index == e.slotIndex && d.inputSlots[s].classification == RenderInputSlotClassification::PER_INSTANCE_DATA)
                        perInstance = true;
                D3D11_INPUT_ELEMENT_DESC &o = els[i];
                o.SemanticName = e.semanticName;
                o.SemanticIndex = e.semanticIndex;
                o.Format = ToDXGI(e.format);
                o.InputSlot = e.slotIndex;
                o.AlignedByteOffset = e.alignedByteOffset;
                o.InputSlotClass = perInstance ? D3D11_INPUT_PER_INSTANCE_DATA : D3D11_INPUT_PER_VERTEX_DATA;
                o.InstanceDataStepRate = perInstance ? 1 : 0;
            }
            if (FAILED(device->CreateInputLayout(els.data(), (UINT)els.size(), vsh->code.data(), vsh->code.size(), p->inputLayout.GetAddressOf())))
            { PLUME_LOG("CreateInputLayout fallo"); return nullptr; }
        }

        // --- Blend (cacheado). FL9_x: sin blend independiente, se usa RT0.
        {
            struct BlendKey { uint8_t a2c, independent, count, pad; RenderBlendDesc rt[8]; } bk;
            memset(&bk, 0, sizeof(bk));
            bk.a2c = d.alphaToCoverageEnabled;
            bk.independent = featureLevel >= D3D_FEATURE_LEVEL_10_0 && d.renderTargetCount > 1;
            bk.count = (uint8_t)std::max(1u, std::min(d.renderTargetCount, 8u));
            for (int i = 0; i < 8; i++) bk.rt[i] = bk.independent ? d.renderTargetBlend[i] : d.renderTargetBlend[0];
            std::string key = KeyOf(bk);
            auto it = blendCache.find(key);
            if (it == blendCache.end())
            {
                D3D11_BLEND_DESC bd = {};
                bd.AlphaToCoverageEnable = d.alphaToCoverageEnabled;
                bd.IndependentBlendEnable = bk.independent;
                for (int i = 0; i < 8; i++)
                {
                    const RenderBlendDesc &r = bk.rt[i];
                    D3D11_RENDER_TARGET_BLEND_DESC &o = bd.RenderTarget[i];
                    o.BlendEnable = r.blendEnabled;
                    o.SrcBlend = ToD3D(r.srcBlend); o.DestBlend = ToD3D(r.dstBlend); o.BlendOp = ToD3D(r.blendOp);
                    o.SrcBlendAlpha = ToD3D(r.srcBlendAlpha); o.DestBlendAlpha = ToD3D(r.dstBlendAlpha); o.BlendOpAlpha = ToD3D(r.blendOpAlpha);
                    o.RenderTargetWriteMask = (UINT8)r.renderTargetWriteMask;
                }
                ComPtr<ID3D11BlendState> bs;
                if (FAILED(device->CreateBlendState(&bd, bs.GetAddressOf()))) { PLUME_LOG("CreateBlendState fallo"); return nullptr; }
                it = blendCache.emplace(key, bs).first;
            }
            p->blend = it->second;
        }

        // --- Depth / stencil (cacheado)
        {
            struct DsKey { uint8_t depth, write, func, stencil, rmask, wmask, pad0, pad1; uint8_t f[8]; } dk;
            memset(&dk, 0, sizeof(dk));
            dk.depth = d.depthEnabled; dk.write = d.depthWriteEnabled; dk.func = (uint8_t)d.depthFunction;
            dk.stencil = d.stencilEnabled; dk.rmask = d.stencilReadMask; dk.wmask = d.stencilWriteMask;
            dk.f[0] = (uint8_t)d.stencilFront.failOp; dk.f[1] = (uint8_t)d.stencilFront.depthFailOp;
            dk.f[2] = (uint8_t)d.stencilFront.passOp; dk.f[3] = (uint8_t)d.stencilFront.func;
            dk.f[4] = (uint8_t)d.stencilBack.failOp;  dk.f[5] = (uint8_t)d.stencilBack.depthFailOp;
            dk.f[6] = (uint8_t)d.stencilBack.passOp;  dk.f[7] = (uint8_t)d.stencilBack.func;
            std::string key = KeyOf(dk);
            auto it = depthCache.find(key);
            if (it == depthCache.end())
            {
                D3D11_DEPTH_STENCIL_DESC dd = {};
                dd.DepthEnable = d.depthEnabled;
                dd.DepthWriteMask = d.depthWriteEnabled ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
                dd.DepthFunc = ToD3D(d.depthFunction);
                dd.StencilEnable = d.stencilEnabled;
                dd.StencilReadMask = d.stencilReadMask;
                dd.StencilWriteMask = d.stencilWriteMask;
                dd.FrontFace.StencilFailOp = ToD3D(d.stencilFront.failOp);
                dd.FrontFace.StencilDepthFailOp = ToD3D(d.stencilFront.depthFailOp);
                dd.FrontFace.StencilPassOp = ToD3D(d.stencilFront.passOp);
                dd.FrontFace.StencilFunc = ToD3D(d.stencilFront.func);
                dd.BackFace.StencilFailOp = ToD3D(d.stencilBack.failOp);
                dd.BackFace.StencilDepthFailOp = ToD3D(d.stencilBack.depthFailOp);
                dd.BackFace.StencilPassOp = ToD3D(d.stencilBack.passOp);
                dd.BackFace.StencilFunc = ToD3D(d.stencilBack.func);
                ComPtr<ID3D11DepthStencilState> ds;
                if (FAILED(device->CreateDepthStencilState(&dd, ds.GetAddressOf()))) { PLUME_LOG("CreateDepthStencilState fallo"); return nullptr; }
                it = depthCache.emplace(key, ds).first;
            }
            p->depthStencil = it->second;
        }
        return p;
    }

    // ------------------------------------------------------------------
    // Ejecucion de comandos
    // ------------------------------------------------------------------
    void D3D11Device::syncBuffer(const D3D11Buffer *b, uint64_t offset, uint64_t size)
    {
        if (!b || !b->gpu || b->shadow.empty()) return;
        uint64_t total = b->shadow.size();
        if (offset >= total) return;
        if (size == 0 || offset + size > total) size = total - offset;
        D3D11_BOX box = {};
        box.left = (UINT)offset; box.right = (UINT)(offset + size);
        box.top = 0; box.bottom = 1; box.front = 0; box.back = 1;
        ctx->UpdateSubresource(b->gpu.Get(), 0, &box, b->shadow.data() + offset, 0, 0);
    }

    void D3D11Device::unbindTargetsAndTextures()
    {
        ID3D11ShaderResourceView *nulls[kBoundSlots] = {};
        ctx->PSSetShaderResources(0, kBoundSlots, nulls);
        if (featureLevel >= D3D_FEATURE_LEVEL_10_0) ctx->VSSetShaderResources(0, kBoundSlots, nulls);
        memset(st.lastSrv, 0, sizeof(st.lastSrv));
    }

    void D3D11Device::cmdSetFramebuffer(const D3D11Framebuffer *fb)
    {
        st.fb = fb;
        unbindTargetsAndTextures(); // Evita hazards SRV/RTV.
        ID3D11RenderTargetView *rtvs[8] = {};
        UINT n = 0;
        ID3D11DepthStencilView *dsv = nullptr;
        if (fb)
        {
            for (size_t i = 0; i < fb->colors.size() && i < 8; i++) { rtvs[i] = fb->colors[i] ? fb->colors[i]->rtv.Get() : nullptr; n++; }
            if (fb->depth) dsv = fb->depth->dsv.Get();
        }
        ctx->OMSetRenderTargets(n, rtvs, dsv);

        if (fb)
        {
            if (!st.scissors.empty()) ctx->RSSetScissorRects((UINT)st.scissors.size(), st.scissors.data());
            else
            {
                D3D11_RECT r = { 0, 0, (LONG)fb->width, (LONG)fb->height };
                ctx->RSSetScissorRects(1, &r);
            }
        }
    }

    void D3D11Device::cmdClearColor(uint32_t idx, const RenderColor &c, const std::vector<RenderRect> &rects)
    {
        if (!st.fb || idx >= st.fb->colors.size() || !st.fb->colors[idx]) return;
        ID3D11RenderTargetView *rtv = st.fb->colors[idx]->rtv.Get();
        if (!rtv) return;
        const FLOAT col[4] = { c.r, c.g, c.b, c.a };
        if (!rects.empty() && ctx1)
        {
            std::vector<D3D11_RECT> rr(rects.size());
            for (size_t i = 0; i < rects.size(); i++) { rr[i].left = rects[i].left; rr[i].top = rects[i].top; rr[i].right = rects[i].right; rr[i].bottom = rects[i].bottom; }
            ctx->ClearRenderTargetView(rtv, col); return;
        }
        ctx->ClearRenderTargetView(rtv, col);
    }

    void D3D11Device::cmdClearDepth(bool d, bool s, float dv, uint8_t sv)
    {
        if (!st.fb || !st.fb->depth || !st.fb->depth->dsv) return;
        UINT flags = 0;
        if (d) flags |= D3D11_CLEAR_DEPTH;
        if (s && st.fb->depth->desc.format == RenderFormat::D24_UNORM_S8_UINT) flags |= D3D11_CLEAR_STENCIL;
        if (flags) ctx->ClearDepthStencilView(st.fb->depth->dsv.Get(), flags, dv, sv);
    }

    void D3D11Device::cmdSetViewports(const std::vector<RenderViewport> &v)
    {
        D3D11_VIEWPORT vp[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE];
        UINT n = (UINT)std::min<size_t>(v.size(), 1); // FL9_x: un solo viewport.
        for (UINT i = 0; i < n; i++)
        {
            vp[i].TopLeftX = v[i].x; vp[i].TopLeftY = v[i].y; vp[i].Width = v[i].width; vp[i].Height = v[i].height;
            vp[i].MinDepth = v[i].minDepth; vp[i].MaxDepth = v[i].maxDepth;
        }
        if (n) ctx->RSSetViewports(n, vp);
    }

    void D3D11Device::cmdSetScissors(const std::vector<RenderRect> &r)
    {
        st.scissors.resize(std::min<size_t>(r.size(), 1));
        for (size_t i = 0; i < st.scissors.size(); i++)
        {
            st.scissors[i].left = r[i].left; st.scissors[i].top = r[i].top;
            st.scissors[i].right = r[i].right; st.scissors[i].bottom = r[i].bottom;
        }
        if (!st.scissors.empty()) ctx->RSSetScissorRects((UINT)st.scissors.size(), st.scissors.data());
    }

    void D3D11Device::cmdSetLayout(const D3D11PipelineLayout *l)
    {
        st.layout = l;
        for (auto &s : st.sets) s = nullptr;
        if (!l) return;
        for (const auto &p : l->pushes)
        {
            ID3D11Buffer *cb = p.cb.Get();
            if (p.stages & RenderShaderStageFlag::VERTEX) ctx->VSSetConstantBuffers(p.binding, 1, &cb);
            if (p.stages & RenderShaderStageFlag::PIXEL)  ctx->PSSetConstantBuffers(p.binding, 1, &cb);
        }
    }

    void D3D11Device::cmdSetPipeline(const D3D11Pipeline *p)
    {
        st.pipe = p;
        if (!p) return;
        ctx->VSSetShader(p->vs.Get(), nullptr, 0);
        ctx->PSSetShader(p->ps.Get(), nullptr, 0);
        ctx->IASetInputLayout(p->inputLayout.Get());
        ctx->IASetPrimitiveTopology(p->topology);
        const FLOAT bf[4] = { 0, 0, 0, 0 };
        ctx->OMSetBlendState(p->blend.Get(), bf, 0xFFFFFFFF);
        ctx->OMSetDepthStencilState(p->depthStencil.Get(), p->stencilRef);
        st.rasterDirty = true;
    }

    void D3D11Device::cmdSetRoot(const RenderBufferReference &ref, uint32_t index)
    {
        if (index >= kMaxRoots) return;
        st.root[index] = ref;
        bindRoot(index);
    }

    void D3D11Device::bindRoot(uint32_t index)
    {
        if (!st.layout || index >= st.layout->roots.size()) return;
        const auto &rd = st.layout->roots[index];
        auto b = static_cast<const D3D11Buffer *>(st.root[index].ref);
        if (!b) return;

        ID3D11Buffer *cb = nullptr;
        if (!b->shadow.empty())
        {
            std::fill(scratch.begin(), scratch.end(), (uint8_t)0);
            uint64_t off = st.root[index].offset;
            if (off < b->shadow.size())
            {
                size_t n = (size_t)std::min<uint64_t>(kRootCBSize, b->shadow.size() - off);
                memcpy(scratch.data(), b->shadow.data() + off, n);
            }
            ctx->UpdateSubresource(rd.cb.Get(), 0, nullptr, scratch.data(), 0, 0);
            cb = rd.cb.Get();
        }
        else if (b->gpu)
        {
            cb = b->gpu.Get();
        }
        if (!cb) return;
        ctx->VSSetConstantBuffers(rd.binding, 1, &cb);
        ctx->PSSetConstantBuffers(rd.binding, 1, &cb);
    }

    void D3D11Device::cmdSetPush(uint32_t index, const std::vector<uint8_t> &data, uint32_t offset, uint32_t size)
    {
        if (!st.layout || index >= st.layout->pushes.size()) return;
        auto &p = const_cast<D3D11PipelineLayout::Push &>(st.layout->pushes[index]);
        uint32_t n = size ? size : (p.size > offset ? p.size - offset : 0);
        n = std::min<uint32_t>(n, (uint32_t)data.size());
        if (offset >= p.size) return;
        n = std::min(n, p.size - offset);
        memcpy(p.shadow.data() + offset, data.data(), n);
        ctx->UpdateSubresource(p.cb.Get(), 0, nullptr, p.shadow.data(), 0, 0);
    }

    void D3D11Device::cmdSetVertexBuffers(uint32_t start, const std::vector<RenderVertexBufferView> &views, const std::vector<RenderInputSlot> &slots)
    {
        ID3D11Buffer *bufs[kMaxVertexSlots] = {};
        UINT strides[kMaxVertexSlots] = {}, offsets[kMaxVertexSlots] = {};
        UINT n = (UINT)std::min<size_t>(views.size(), kMaxVertexSlots);
        if (start >= kMaxVertexSlots) return;
        n = std::min<UINT>(n, kMaxVertexSlots - start);
        for (UINT i = 0; i < n; i++)
        {
            auto b = static_cast<const D3D11Buffer *>(views[i].buffer.ref);
            if (!b) continue;
            syncBuffer(b, views[i].buffer.offset, views[i].size);
            bufs[i] = b->gpu.Get();
            offsets[i] = 0; // El offset ya se aplica a traves de StartVertexLocation? No: se pasa explicito.
            offsets[i] = (UINT)views[i].buffer.offset;
            strides[i] = i < slots.size() ? slots[i].stride : 0;
        }
        ctx->IASetVertexBuffers(start, n, bufs, strides, offsets);
    }

    void D3D11Device::cmdSetIndexBuffer(const RenderIndexBufferView &v)
    {
        auto b = static_cast<const D3D11Buffer *>(v.buffer.ref);
        if (!b) return;
        syncBuffer(b, v.buffer.offset, v.size);
        ctx->IASetIndexBuffer(b->gpu.Get(), ToDXGI(v.format), (UINT)v.buffer.offset);
    }

    ID3D11RasterizerState *D3D11Device::getRaster()
    {
        const D3D11Pipeline *p = st.pipe;
        struct RasterKey { uint8_t cull, ccw, clip, msaa; int32_t bias; float slope, clamp; } k;
        memset(&k, 0, sizeof(k));
        k.cull = (uint8_t)p->cull; k.ccw = p->frontCCW; k.clip = p->depthClip; k.msaa = p->msaa;
        if (p->dynamicBias) { k.bias = (int32_t)std::lrintf(st.depthBias); k.slope = st.slopeBias; k.clamp = st.depthBiasClamp; }
        else { k.bias = p->bias; k.slope = p->slope; }

        std::string key = KeyOf(k);
        auto it = rasterCache.find(key);
        if (it != rasterCache.end()) return it->second.Get();

        D3D11_RASTERIZER_DESC rd = {};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = k.cull == (uint8_t)RenderCullMode::FRONT ? D3D11_CULL_FRONT
                    : k.cull == (uint8_t)RenderCullMode::BACK  ? D3D11_CULL_BACK : D3D11_CULL_NONE;
        rd.FrontCounterClockwise = k.ccw;
        rd.DepthBias = k.bias;
        rd.DepthBiasClamp = k.clamp;
        rd.SlopeScaledDepthBias = k.slope;
        rd.DepthClipEnable = (featureLevel < D3D_FEATURE_LEVEL_10_0) ? TRUE : (BOOL)k.clip; // FL9_x exige TRUE.
        rd.ScissorEnable = TRUE;
        rd.MultisampleEnable = k.msaa;
        ComPtr<ID3D11RasterizerState> rs;
        if (FAILED(device->CreateRasterizerState(&rd, rs.GetAddressOf()))) { PLUME_LOG("CreateRasterizerState fallo"); return nullptr; }
        return rasterCache.emplace(key, rs).first->second.Get();
    }

    void D3D11Device::applyRaster()
    {
        if (!st.pipe) return;
        ctx->RSSetState(getRaster());
        st.rasterDirty = false;
    }

    void D3D11Device::bindDescriptors()
    {
        if (!st.layout) return;

        const D3D11DescriptorSet *texSet = nullptr, *sampSet = nullptr;
        for (uint32_t i = 0; i < kMaxSets; i++)
        {
            const D3D11DescriptorSet *s = st.sets[i];
            if (!s) continue;
            if (!texSet && !s->srvs.empty()) texSet = s;
            if (!sampSet && !s->samplers.empty()) sampSet = s;
        }

        // Localiza el CB compartido (b2) y lee sus indices desde la copia CPU.
        const uint8_t *shared = nullptr;
        for (size_t r = 0; r < st.layout->roots.size() && r < kMaxRoots; r++)
        {
            if (st.layout->roots[r].binding != kSharedCBRegister) continue;
            auto b = static_cast<const D3D11Buffer *>(st.root[r].ref);
            if (b && !b->shadow.empty() && st.root[r].offset + kSharedSamplerOffset + kBoundSlots * sizeof(uint32_t) <= b->shadow.size())
                shared = b->shadow.data() + st.root[r].offset;
        }
        if (!shared) return;

        ID3D11ShaderResourceView *srvs[kBoundSlots] = {};
        ID3D11SamplerState *samps[kBoundSlots] = {};
        for (uint32_t i = 0; i < kBoundSlots; i++)
        {
            uint32_t ti, si;
            memcpy(&ti, shared + kSharedTexture2DOffset + i * sizeof(uint32_t), sizeof(ti));
            memcpy(&si, shared + kSharedSamplerOffset + i * sizeof(uint32_t), sizeof(si));
            if (texSet && ti < texSet->srvs.size()) srvs[i] = texSet->srvs[ti].Get();
            if (sampSet && si < sampSet->samplers.size()) samps[i] = sampSet->samplers[si].Get();
        }

        if (memcmp(srvs, st.lastSrv, sizeof(srvs)) != 0)
        {
            ctx->PSSetShaderResources(0, kBoundSlots, srvs);
            if (featureLevel >= D3D_FEATURE_LEVEL_10_0) ctx->VSSetShaderResources(0, kBoundSlots, srvs);
            memcpy(st.lastSrv, srvs, sizeof(srvs));
        }
        if (memcmp(samps, st.lastSamp, sizeof(samps)) != 0)
        {
            ctx->PSSetSamplers(0, kBoundSlots, samps);
            if (featureLevel >= D3D_FEATURE_LEVEL_10_0) ctx->VSSetSamplers(0, kBoundSlots, samps);
            memcpy(st.lastSamp, samps, sizeof(samps));
        }
    }

    void D3D11Device::prepareDraw()
    {
        if (st.rasterDirty) applyRaster();
        bindDescriptors();
    }

    void D3D11Device::cmdDraw(uint32_t vc, uint32_t ic, uint32_t sv, uint32_t si)
    {
        prepareDraw();
        if (ic <= 1 && si == 0) ctx->Draw(vc, sv);
        else ctx->DrawInstanced(vc, ic, sv, si);
    }

    void D3D11Device::cmdDrawIndexed(uint32_t ic, uint32_t instc, uint32_t si, int32_t bv, uint32_t sinst)
    {
        prepareDraw();
        if (instc <= 1 && sinst == 0) ctx->DrawIndexed(ic, si, bv);
        else ctx->DrawIndexedInstanced(ic, instc, si, bv, sinst);
    }

    void D3D11Device::cmdCopyBufferRegion(const RenderBufferReference &dst, const RenderBufferReference &src, uint64_t size)
    {
        auto d = const_cast<D3D11Buffer *>(static_cast<const D3D11Buffer *>(dst.ref));
        auto s = static_cast<const D3D11Buffer *>(src.ref);
        if (!d || !s || size == 0) return;

        bool sCpu = !s->shadow.empty(), dCpu = !d->shadow.empty();

        if (sCpu && dCpu)
        {
            if (dst.offset + size <= d->shadow.size() && src.offset + size <= s->shadow.size())
                memmove(d->shadow.data() + dst.offset, s->shadow.data() + src.offset, (size_t)size);
            if (d->gpu) syncBuffer(d, dst.offset, size);
        }
        else if (sCpu && d->gpu)
        {
            if (src.offset + size > s->shadow.size()) return;
            D3D11_BOX box = {};
            box.left = (UINT)dst.offset; box.right = (UINT)(dst.offset + size); box.bottom = 1; box.back = 1;
            D3D11_BUFFER_DESC bd; d->gpu->GetDesc(&bd);
            if (bd.BindFlags & D3D11_BIND_CONSTANT_BUFFER)
            {
                std::vector<uint8_t> full(bd.ByteWidth, 0); // CB: sin box parcial en D3D11.0.
                memcpy(full.data() + dst.offset, s->shadow.data() + src.offset, (size_t)size);
                ctx->UpdateSubresource(d->gpu.Get(), 0, nullptr, full.data(), 0, 0);
            }
            else ctx->UpdateSubresource(d->gpu.Get(), 0, &box, s->shadow.data() + src.offset, 0, 0);
        }
        else if (s->gpu && d->gpu)
        {
            D3D11_BOX box = {};
            box.left = (UINT)src.offset; box.right = (UINT)(src.offset + size); box.bottom = 1; box.back = 1;
            ctx->CopySubresourceRegion(d->gpu.Get(), 0, (UINT)dst.offset, 0, 0, s->gpu.Get(), 0, &box);
        }
        else if (s->gpu && dCpu)
        {
            // GPU -> readback: buffer staging temporal.
            D3D11_BUFFER_DESC bd = {};
            bd.ByteWidth = (UINT)size; bd.Usage = D3D11_USAGE_STAGING; bd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            ComPtr<ID3D11Buffer> stg;
            if (FAILED(device->CreateBuffer(&bd, nullptr, stg.GetAddressOf()))) return;
            D3D11_BOX box = {};
            box.left = (UINT)src.offset; box.right = (UINT)(src.offset + size); box.bottom = 1; box.back = 1;
            ctx->CopySubresourceRegion(stg.Get(), 0, 0, 0, 0, s->gpu.Get(), 0, &box);
            D3D11_MAPPED_SUBRESOURCE m;
            if (SUCCEEDED(ctx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &m)))
            {
                if (dst.offset + size <= d->shadow.size()) memcpy(d->shadow.data() + dst.offset, m.pData, (size_t)size);
                ctx->Unmap(stg.Get(), 0);
            }
        }
    }

    void D3D11Device::cmdCopyTexture(const D3D11Texture *dst, const D3D11Texture *src)
    {
        if (dst && src && dst->resource && src->resource) ctx->CopyResource(dst->resource.Get(), src->resource.Get());
    }

    void D3D11Device::cmdResolveTexture(const D3D11Texture *dst, const D3D11Texture *src)
    {
        if (!dst || !src || !dst->resource || !src->resource) return;
        if (src->desc.multisampling.sampleCount > 1)
            ctx->ResolveSubresource(dst->resource.Get(), 0, src->resource.Get(), 0, dst->storageFormat);
        else
            ctx->CopyResource(dst->resource.Get(), src->resource.Get());
    }

    void D3D11Device::cmdTimestamp(D3D11QueryPool *pool, uint32_t index)
    {
        if (!pool || index >= pool->timestamps.size() || !pool->timestamps[index] || !pool->disjoints[index]) return;
        ctx->Begin(pool->disjoints[index].Get());
        ctx->End(pool->timestamps[index].Get());
        ctx->End(pool->disjoints[index].Get());
    }

    void D3D11Device::cmdCopyTextureRegion(const RenderTextureCopyLocation &dst, const RenderTextureCopyLocation &src,
                                           uint32_t dx, uint32_t dy, uint32_t dz, bool hasBox, const RenderBox &box)
    {
        typedef RenderTextureCopyLocation::Type LT;

        // Buffer (footprint) -> textura: subida de datos.
        if (dst.type == LT::SUBRESOURCE && src.type == LT::PLACED_FOOTPRINT)
        {
            auto t = static_cast<const D3D11Texture *>(dst.texture);
            auto b = static_cast<const D3D11Buffer *>(src.buffer);
            if (!t || !b || b->shadow.empty() || src.offset >= b->shadow.size()) return;

            uint32_t mip = dst.subresource % std::max(1u, t->desc.mipLevels);
            uint32_t mw = std::max(1u, t->desc.width >> mip);
            uint32_t mh = std::max(1u, t->desc.height >> mip);
            uint32_t pitch = RowPitch(src.format, src.rowWidth ? src.rowWidth : src.width);
            uint32_t slice = pitch * RowCount(src.format, src.height);

            D3D11_BOX db = {};
            bool full = (dx == 0 && dy == 0 && dz == 0 && src.width >= mw && src.height >= mh);
            if (!full)
            {
                db.left = dx; db.top = dy; db.front = dz;
                db.right = dx + src.width; db.bottom = dy + src.height; db.back = dz + std::max(1u, src.depth);
            }
            ctx->UpdateSubresource(t->resource.Get(), dst.subresource, full ? nullptr : &db, b->shadow.data() + src.offset, pitch, slice);
            return;
        }

        // Textura -> buffer (footprint): readback con textura staging.
        if (dst.type == LT::PLACED_FOOTPRINT && src.type == LT::SUBRESOURCE)
        {
            auto t = static_cast<const D3D11Texture *>(src.texture);
            auto b = const_cast<D3D11Buffer *>(static_cast<const D3D11Buffer *>(dst.buffer));
            if (!t || !b || b->shadow.empty()) return;

            uint32_t mip = src.subresource % std::max(1u, t->desc.mipLevels);
            D3D11_TEXTURE2D_DESC td = {};
            td.Width = std::max(1u, t->desc.width >> mip);
            td.Height = std::max(1u, t->desc.height >> mip);
            td.MipLevels = 1; td.ArraySize = 1; td.Format = t->storageFormat;
            td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_STAGING; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            ComPtr<ID3D11Texture2D> stg;
            if (FAILED(device->CreateTexture2D(&td, nullptr, stg.GetAddressOf()))) return;
            ctx->CopySubresourceRegion(stg.Get(), 0, 0, 0, 0, t->resource.Get(), src.subresource, nullptr);

            D3D11_MAPPED_SUBRESOURCE m;
            if (FAILED(ctx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &m))) return;
            RenderFormat fmt = dst.format != RenderFormat::UNKNOWN ? dst.format : t->desc.format;
            uint32_t srcPitch = m.RowPitch;
            uint32_t dstPitch = RowPitch(fmt, dst.rowWidth ? dst.rowWidth : td.Width);
            uint32_t rowBytes = std::min(RowPitch(fmt, td.Width), std::min(srcPitch, dstPitch));
            uint32_t rows = RowCount(fmt, td.Height);
            for (uint32_t r = 0; r < rows; r++)
            {
                uint64_t o = dst.offset + (uint64_t)r * dstPitch;
                if (o + rowBytes > b->shadow.size()) break;
                memcpy(b->shadow.data() + o, static_cast<const uint8_t *>(m.pData) + (size_t)r * srcPitch, rowBytes);
            }
            ctx->Unmap(stg.Get(), 0);
            return;
        }

        // Textura -> textura.
        if (dst.type == LT::SUBRESOURCE && src.type == LT::SUBRESOURCE)
        {
            auto d = static_cast<const D3D11Texture *>(dst.texture);
            auto s = static_cast<const D3D11Texture *>(src.texture);
            if (!d || !s) return;
            D3D11_BOX sb = {};
            if (hasBox) { sb.left = box.left; sb.top = box.top; sb.front = box.front; sb.right = box.right; sb.bottom = box.bottom; sb.back = box.back; }
            ctx->CopySubresourceRegion(d->resource.Get(), dst.subresource, dx, dy, dz, s->resource.Get(), src.subresource, hasBox ? &sb : nullptr);
        }
    }

    // ==================================================================
    // RenderInterface
    // ==================================================================
    class D3D11Interface : public RenderInterface
    {
    public:
        RenderInterfaceCapabilities caps;
        std::string apiName = "D3D11 (FL9)";
        ComPtr<IDXGIFactory> factory;

        D3D11Interface() { CreateDXGIFactory(__uuidof(IDXGIFactory), reinterpret_cast<void **>(factory.GetAddressOf())); }

        bool isValid() const override { return factory != nullptr; }
        const RenderInterfaceCapabilities &getCapabilities() const override { return caps; }
        const std::string &getAPIName() const override { return apiName; }

        std::vector<std::string> getDeviceNames() const override
        {
            std::vector<std::string> names;
            if (!factory) return names;
            ComPtr<IDXGIAdapter> a;
            for (UINT i = 0; factory->EnumAdapters(i, a.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; i++)
            {
                DXGI_ADAPTER_DESC ad = {};
                if (SUCCEEDED(a->GetDesc(&ad))) names.push_back(WideToUtf8(ad.Description));
            }
            return names;
        }

        std::unique_ptr<RenderDevice> createDevice(const std::string &preferred) override
        {
            ComPtr<IDXGIAdapter> chosen;
            if (factory && !preferred.empty())
            {
                ComPtr<IDXGIAdapter> a;
                for (UINT i = 0; factory->EnumAdapters(i, a.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; i++)
                {
                    DXGI_ADAPTER_DESC ad = {};
                    if (SUCCEEDED(a->GetDesc(&ad)) && WideToUtf8(ad.Description) == preferred) { chosen = a; break; }
                }
            }
            auto dev = std::make_unique<D3D11Device>();
            if (!dev->init(chosen.Get()))
            {
                if (chosen)
                {
                    dev = std::make_unique<D3D11Device>();
                    if (!dev->init(nullptr)) return nullptr;
                }
                else return nullptr;
            }
            return dev;
        }
    };

    std::unique_ptr<RenderInterface> CreateD3D11Interface()
    {
        auto i = std::make_unique<D3D11Interface>();
        if (!i->isValid()) return nullptr;
        return i;
    }
}



 (https://github.com)
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
