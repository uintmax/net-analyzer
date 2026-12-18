#include "AppWindow.h"
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>
#include <implot.h>
#include <stdexcept>

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);


AppWindow::AppWindow(const wchar_t *title, int width, int height) {

  ImGui_ImplWin32_EnableDpiAwareness();
  float main_scale = ImGui_ImplWin32_GetDpiScaleForMonitor(
      ::MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY));

  WNDCLASSEXW wc = {sizeof(wc), CS_CLASSDC, &AppWindow::wnd_proc, 0L, 0L,
                    GetModuleHandleW(nullptr), nullptr, nullptr, nullptr,
                    nullptr, class_name, nullptr};
  ::RegisterClassExW(&wc);
  hwnd = ::CreateWindowW(wc.lpszClassName, title,
                         WS_OVERLAPPEDWINDOW, 100, 100,
                         (int)(width * main_scale), (int)(height * main_scale),
                         nullptr, nullptr, wc.hInstance, this);

  if (!create_device(hwnd)) {
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
    throw std::runtime_error("Could not create d3d device");
  }

  ::ShowWindow(hwnd, SW_SHOWDEFAULT);
  ::UpdateWindow(hwnd);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImPlot::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  ImGuiStyle &style = ImGui::GetStyle();
  ImGui::StyleColorsDark();
  style.FrameRounding = 3.0f;
  style.GrabRounding = 3.0f;

  style.ScaleAllSizes(main_scale);
  style.FontScaleDpi = main_scale;

  ImGui_ImplWin32_Init(hwnd);
  ImGui_ImplDX11_Init(device.Get(), context.Get());
}


bool AppWindow::create_device(HWND hWnd) {
  DXGI_SWAP_CHAIN_DESC sd;
  ZeroMemory(&sd, sizeof(sd));
  sd.BufferCount = 2;
  sd.BufferDesc.Width = 0;
  sd.BufferDesc.Height = 0;
  sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  sd.BufferDesc.RefreshRate.Numerator = 60;
  sd.BufferDesc.RefreshRate.Denominator = 1;
  sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
  sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  sd.OutputWindow = hWnd;
  sd.SampleDesc.Count = 1;
  sd.SampleDesc.Quality = 0;
  sd.Windowed = TRUE;
  sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

  UINT createDeviceFlags = 0;
  D3D_FEATURE_LEVEL featureLevel;
  const D3D_FEATURE_LEVEL featureLevelArray[2] = {
      D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0,};
  HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE,
                                              nullptr, createDeviceFlags,
                                              featureLevelArray, 2,
                                              D3D11_SDK_VERSION, &sd,
                                              swap_chain.
                                              ReleaseAndGetAddressOf(),
                                              device.ReleaseAndGetAddressOf(),
                                              &featureLevel,
                                              context.ReleaseAndGetAddressOf());
  if (res == DXGI_ERROR_UNSUPPORTED)
    res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
                                        createDeviceFlags, featureLevelArray, 2,
                                        D3D11_SDK_VERSION, &sd,
                                        swap_chain.ReleaseAndGetAddressOf(),
                                        device.ReleaseAndGetAddressOf(),
                                        &featureLevel,
                                        context.ReleaseAndGetAddressOf());
  if (res != S_OK)
    return false;

  create_render_target();
  return true;
}


void AppWindow::create_render_target() {
  ComPtr<ID3D11Texture2D> back_buffer;
  swap_chain->GetBuffer(0, IID_PPV_ARGS(back_buffer.GetAddressOf()));
  device->CreateRenderTargetView(back_buffer.Get(), nullptr,
                                 render_target.ReleaseAndGetAddressOf());

}

void AppWindow::cleanup_render_target() {
  render_target.Reset();
}

LRESULT WINAPI AppWindow::wnd_proc(HWND hWnd, UINT msg, WPARAM wParam,
                                   LPARAM lParam) {

  if (msg == WM_NCCREATE) {
    const auto *cs = reinterpret_cast<const CREATESTRUCTW *>(lParam);
    SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
  }

  if (auto *self = reinterpret_cast<AppWindow *>(GetWindowLongPtrW(
      hWnd, GWLP_USERDATA)))
    return self->handle_message(hWnd, msg, wParam, lParam);

  return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}


LRESULT AppWindow::handle_message(HWND hWnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam) {
  if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
    return true;

  switch (msg) {
  case WM_SIZE:
    if (wParam == SIZE_MINIMIZED)
      return 0;
    resize_width = (UINT)LOWORD(lParam);
    resize_height = (UINT)HIWORD(lParam);
    return 0;
  case WM_SYSCOMMAND:
    if ((wParam & 0xfff0) == SC_KEYMENU)
      return 0;
    break;
  case WM_DESTROY:
    ::PostQuitMessage(0);
    return 0;
  case WM_NCDESTROY:
    hwnd = nullptr;
    break;
  }
  return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}


bool AppWindow::begin_frame() {
  for (;;) {
    MSG msg;
    while (::PeekMessageW(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
      ::TranslateMessage(&msg);
      ::DispatchMessageW(&msg);
      if (msg.message == WM_QUIT)
        return false;
    }

    if (swap_chain_occluded &&
        swap_chain->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED) {
      ::Sleep(10);
      continue;
    }
    swap_chain_occluded = false;

    apply_pending_resize();

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    return true;
  }
}

void AppWindow::end_frame() {
  ImGui::Render();
  const float clear_color[4] = {0.10f, 0.10f, 0.12f, 1.00f};
  context->OMSetRenderTargets(1, render_target.GetAddressOf(), nullptr);
  context->ClearRenderTargetView(render_target.Get(), clear_color);
  ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

  HRESULT hr = swap_chain->Present(1, 0); // vsync
  swap_chain_occluded = (hr == DXGI_STATUS_OCCLUDED);
}

void AppWindow::apply_pending_resize() {
  if (resize_width == 0 || resize_height == 0)
    return;
  cleanup_render_target();
  swap_chain->ResizeBuffers(0, resize_width, resize_height, DXGI_FORMAT_UNKNOWN,
                            0);
  resize_width = resize_height = 0;
  create_render_target();
}


AppWindow::~AppWindow() {
  ImGui_ImplDX11_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImPlot::DestroyContext();
  ImGui::DestroyContext();

  if (hwnd)
    ::DestroyWindow(hwnd);
  ::UnregisterClassW(class_name, GetModuleHandleW(nullptr));
}