#include "overlay_text.h"
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace {
std::wstring wide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}
}  // namespace

int ov_render(const std::vector<OvLine>& lines, int width, int row_h, int px, std::vector<uint8_t>& rgba) {
    const int margin = row_h / 2;
    const int height = margin * 2 + (int)lines.size() * row_h;
    if (lines.empty() || width < 16 || height > 4096) return 0;
    HDC dc = CreateCompatibleDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp || !bits) { DeleteDC(dc); return 0; }
    HGDIOBJ old = SelectObject(dc, bmp);
    RECT all{0, 0, width, height};
    HBRUSH panel = CreateSolidBrush(RGB(14, 14, 22)), yellow = CreateSolidBrush(RGB(255, 204, 0));
    FillRect(dc, &all, panel);
    FrameRect(dc, &all, yellow);
    RECT in{1, 1, width - 1, height - 1};
    FrameRect(dc, &in, yellow);
    HFONT normal = CreateFontW(-px, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
    HFONT title = CreateFontW(-px * 5 / 4, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Impact");
    SetBkMode(dc, TRANSPARENT);
    for (size_t i = 0; i < lines.size(); ++i) {
        const OvLine& l = lines[i];
        RECT r{margin, margin + (int)i * row_h, width - margin, margin + (int)(i + 1) * row_h};
        if (l.style == 2) { RECT b{4, r.top, width - 4, r.bottom}; FillRect(dc, &b, yellow); }
        SelectObject(dc, l.style == 1 ? title : normal);
        SetTextColor(dc, l.style == 1 ? RGB(255, 204, 0) : l.style == 2 ? RGB(10, 10, 14) : l.style == 3 ? RGB(150, 150, 160) : RGB(255, 255, 255));
        size_t tab = l.text.find('\t');
        std::wstring a = wide(tab == std::string::npos ? l.text : l.text.substr(0, tab));
        DrawTextW(dc, a.c_str(), (int)a.size(), &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (tab != std::string::npos) {
            std::wstring v = wide(l.text.substr(tab + 1));
            DrawTextW(dc, v.c_str(), (int)v.size(), &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }
    GdiFlush();
    rgba.resize((size_t)width * height * 4);
    const uint8_t* s = (const uint8_t*)bits;
    for (size_t i = 0; i < (size_t)width * height; ++i) {
        rgba[i * 4] = s[i * 4 + 2]; rgba[i * 4 + 1] = s[i * 4 + 1]; rgba[i * 4 + 2] = s[i * 4]; rgba[i * 4 + 3] = 238;
    }
    SelectObject(dc, old);
    DeleteObject(normal); DeleteObject(title); DeleteObject(panel); DeleteObject(yellow);
    DeleteObject(bmp);
    DeleteDC(dc);
    return height;
}
#else
int ov_render(const std::vector<OvLine>&, int, int, int, std::vector<uint8_t>&) { return 0; }
#endif
