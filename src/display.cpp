#include "display.hpp"
#include <d3dcompiler.h>
namespace rail {
bool Display::init(HWND hwnd) {
    window = hwnd;
    DXGI_SWAP_CHAIN_DESC sc{};
    sc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sc.SampleDesc.Count = 1;
    sc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sc.BufferCount = 2;
    sc.OutputWindow = hwnd;
    sc.Windowed = TRUE;
    sc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
                                             D3D11_SDK_VERSION, &sc, &chain, &dev, nullptr, &ctx)))
        return false;
    ComPtr<IDXGIFactory> factory;
    if (SUCCEEDED(chain->GetParent(IID_PPV_ARGS(&factory))))
        factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
    const char shader[] = R"(
    struct Pixel {float4 position:SV_POSITION; float2 uv:TEXCOORD0;};
    Pixel vertex(uint id:SV_VertexID){
        Pixel o; o.uv=float2((id<<1)&2,id&2);
        o.position=float4(o.uv*float2(2,-2)+float2(-1,1),0,1);
        return o;
    }
    Texture2D frame;
    float4 shade(Pixel p):SV_TARGET{
        return float4(frame.Load(int3(p.uv*float2(640,360),0)).rgb,1);
    })";
    ComPtr<ID3DBlob> a, b;
    if (FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "vertex", "vs_4_0", 0, 0, &a,
                          nullptr)) ||
        FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "shade", "ps_4_0", 0, 0, &b,
                          nullptr)))
        return false;
    if (FAILED(dev->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &vs)) ||
        FAILED(dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &ps)))
        return false;
    D3D11_TEXTURE2D_DESC t{};
    t.Width = W;
    t.Height = H;
    t.MipLevels = t.ArraySize = t.SampleDesc.Count = 1;
    t.Format = sc.BufferDesc.Format;
    t.Usage = D3D11_USAGE_DYNAMIC;
    t.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    t.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(dev->CreateTexture2D(&t, nullptr, &surface)) ||
        FAILED(dev->CreateShaderResourceView(surface.Get(), nullptr, &view)))
        return false;
    gpu = true;
    resize();
    return gpu;
}
void Display::resize() {
    RECT r{};
    GetClientRect(window, &r);
    width = r.right;
    height = r.bottom;
    int w = std::min(width, height * 16 / 9), h = w * 9 / 16;
    area = {(width - w) / 2, (height - h) / 2, (width - w) / 2 + w, (height - h) / 2 + h};
    if (!gpu || !w || !h)
        return;
    ctx->OMSetRenderTargets(0, nullptr, nullptr);
    target.Reset();
    ComPtr<ID3D11Texture2D> buffer;
    gpu = SUCCEEDED(chain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0)) &&
          SUCCEEDED(chain->GetBuffer(0, IID_PPV_ARGS(&buffer))) &&
          SUCCEEDED(dev->CreateRenderTargetView(buffer.Get(), nullptr, &target));
}
void Display::present(const Canvas &c, bool sync) {
    int w = area.right - area.left, h = area.bottom - area.top;
    if (w < 1 || h < 1)
        return;
    if (!gpu) {
        HDC dc = GetDC(window);
        BITMAPINFO bi{};
        auto &b = bi.bmiHeader;
        b.biSize = sizeof(b);
        b.biWidth = W;
        b.biHeight = -H;
        b.biBitCount = 32;
        b.biPlanes = 1;
        ExcludeClipRect(dc, area.left, area.top, area.right, area.bottom);
        PatBlt(dc, 0, 0, width, height, BLACKNESS);
        SelectClipRgn(dc, nullptr);
        StretchDIBits(dc, area.left, area.top, w, h, 0, 0, W, H, c.pix.data(), &bi, DIB_RGB_COLORS, SRCCOPY);
        ReleaseDC(window, dc);
        return;
    }
    D3D11_MAPPED_SUBRESOURCE data{};
    if (FAILED(ctx->Map(surface.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &data))) {
        gpu = false;
        return;
    }
    for (int j = 0; j < H; j++)
        memcpy(static_cast<char *>(data.pData) + j * data.RowPitch, c.row(j), 4 * W);
    ctx->Unmap(surface.Get(), 0);
    D3D11_VIEWPORT vp{float(area.left), float(area.top), float(w), float(h), 0, 1};
    ctx->RSSetViewports(1, &vp);
    const float clear[] = {0, 0, 0, 1};
    ctx->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
    ctx->ClearRenderTargetView(target.Get(), clear);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vs.Get(), nullptr, 0);
    ctx->PSSetShader(ps.Get(), nullptr, 0);
    ctx->PSSetShaderResources(0, 1, view.GetAddressOf());
    ctx->Draw(3, 0);
    if (FAILED(chain->Present(sync ? 1 : 0, 0)))
        gpu = false;
}
} // namespace rail
