#ifndef NET_ANALYZER_APPWINDOW_H
#define NET_ANALYZER_APPWINDOW_H

#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>


class AppWindow {
public:
  AppWindow(const wchar_t *title, int width, int height);

  ~AppWindow();

  AppWindow(const AppWindow &) = delete;

  AppWindow &operator=(const AppWindow &) = delete;

  bool begin_frame();

  void end_frame();

private:
  static LRESULT WINAPI wnd_proc(HWND hwnd, UINT msg, WPARAM wparam,
                                 LPARAM lparam);

  LRESULT handle_message(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

  bool create_device(HWND hWnd);

  void create_render_target();

  void cleanup_render_target();

  void apply_pending_resize();

  template <typename T> using ComPtr = Microsoft::WRL::ComPtr<T>;

  ComPtr<ID3D11Device> device;
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<IDXGISwapChain> swap_chain;
  ComPtr<ID3D11RenderTargetView> render_target;

  static constexpr wchar_t class_name[] = L"AppWindow";

  HWND hwnd = nullptr;
  bool swap_chain_occluded = false;
  UINT resize_width = 0, resize_height = 0;

};


#endif //NET_ANALYZER_APPWINDOW_H