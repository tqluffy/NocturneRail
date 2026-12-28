#pragma once
#include "paint.hpp"
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
namespace rail {
using Microsoft::WRL::ComPtr;
struct Display {
    HWND window{};
    RECT area{};
    int width = 0, height = 0;
    bool gpu = false;
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> chain;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11Texture2D> surface;
    ComPtr<ID3D11ShaderResourceView> view;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> ps;
    bool init(HWND hwnd);
    void resize();
    void present(const Canvas &c, bool sync);
};
} // namespace rail
