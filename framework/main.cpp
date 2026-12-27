#include "headers/host.hpp"
#include "headers/menu.hpp"

namespace octagon {
struct Program : rez::App {
    Menu menu;
    bool placed = false;
    const wchar_t* Title() const override { return L"Octagon"; }
    void Fonts(rez::FontSet& set) override { octagon::Fonts(set); }
    bool Start(rez::Gpu& gpu, rez::Context& ctx) override {
        (void)ctx;
        return menu.Start(gpu);
    }
    void Frame(rez::Canvas& stage) override {
        if (!placed) {
            const rez::Box w = menu.Window();
            menu.x = std::max(0.f, (stage.ctx->size.x / stage.z - w.w) / 2), menu.y = std::max(0.f, (stage.ctx->size.y / stage.z - w.h) / 2);
            placed = true;
        }
        menu.Draw(stage);
        close = menu.close;
        if (menu.minimised) {
            menu.minimised = false;
            if (const HWND window = GetActiveWindow()) ShowWindow(window, SW_MINIMIZE);
        }
    }
    void Solid(std::vector<rez::Box>& parts) override { parts.push_back(menu.Window()); }
    void Command(const std::vector<std::string>& words) override {
        if (!words.empty() && words[0] == "window") placed = true;
        menu.Command(words);
    }
};
} // namespace octagon

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    static octagon::Program app;
    return rez::Main(instance, app);
}
