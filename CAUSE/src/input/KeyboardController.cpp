#include "input/KeyboardController.h"
#include "util/Logger.h"
#include <algorithm>

#if defined(_WIN32)
#include <windows.h>
#include <shellapi.h>

namespace cause {

static WORD vkFromName(std::string n) {
    std::transform(n.begin(), n.end(), n.begin(), ::toupper);
    if (n == "CTRL") return VK_CONTROL;
    if (n == "SHIFT") return VK_SHIFT;
    if (n == "ALT") return VK_MENU;
    if (n == "WIN") return VK_LWIN;
    if (n == "ENTER") return VK_RETURN;
    if (n == "TAB") return VK_TAB;
    if (n == "ESC") return VK_ESCAPE;
    if (n == "BACKSPACE") return VK_BACK;
    if (n == "DELETE") return VK_DELETE;
    if (n == "SPACE") return VK_SPACE;
    if (n.size() == 1) return (WORD)VkKeyScanA(n[0]) & 0xFF;
    return 0;
}

static void key(WORD vk, bool up) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    SendInput(1, &in, sizeof(INPUT));
}

void KeyboardController::typeText(const std::string& utf8) {
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    if (n <= 1) return;
    std::wstring w(n - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, w.data(), n);
    for (wchar_t c : w) {
        INPUT in[2]{};
        in[0].type = in[1].type = INPUT_KEYBOARD;
        in[0].ki.wScan = in[1].ki.wScan = c;
        in[0].ki.dwFlags = KEYEVENTF_UNICODE;
        in[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        SendInput(2, in, sizeof(INPUT));
    }
}

void KeyboardController::shortcut(const std::vector<std::string>& keys) {
    std::vector<WORD> vks;
    for (auto& k : keys) { WORD v = vkFromName(k); if (v) vks.push_back(v); else logWarn("Tecla desconhecida: " + k); }
    for (WORD v : vks) key(v, false);
    for (auto it = vks.rbegin(); it != vks.rend(); ++it) key(*it, true);
}

void KeyboardController::launch(const std::string& program) {
    ShellExecuteA(nullptr, "open", program.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

}

#elif defined(__linux__)
#include "input/UInput.h"
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <linux/input-event-codes.h>
#include <thread>

namespace cause {

static int keyFromName(std::string n) {
    std::transform(n.begin(), n.end(), n.begin(), ::toupper);
    if (n == "CTRL") return KEY_LEFTCTRL;
    if (n == "SHIFT") return KEY_LEFTSHIFT;
    if (n == "ALT") return KEY_LEFTALT;
    if (n == "WIN") return KEY_LEFTMETA;
    if (n == "ENTER") return KEY_ENTER;
    if (n == "TAB") return KEY_TAB;
    if (n == "ESC") return KEY_ESC;
    if (n == "BACKSPACE") return KEY_BACKSPACE;
    if (n == "DELETE") return KEY_DELETE;
    if (n == "SPACE") return KEY_SPACE;
    if (n.size() == 1) {
        char c = n[0];
        static const char rowQ[] = "QWERTYUIOP";   // KEY_Q = 16
        static const char rowA[] = "ASDFGHJKL";    // KEY_A = 30
        static const char rowZ[] = "ZXCVBNM";      // KEY_Z = 44
        for (int i = 0; rowQ[i]; ++i) if (rowQ[i] == c) return 16 + i;
        for (int i = 0; rowA[i]; ++i) if (rowA[i] == c) return 30 + i;
        for (int i = 0; rowZ[i]; ++i) if (rowZ[i] == c) return 44 + i;
        if (c >= '1' && c <= '9') return KEY_1 + (c - '1');
        if (c == '0') return KEY_0;
    }
    return 0;
}

void KeyboardController::shortcut(const std::vector<std::string>& keys) {
    auto& u = UInput::instance();
    std::vector<int> codes;
    for (auto& k : keys) { int c = keyFromName(k); if (c) codes.push_back(c); else logWarn("Tecla desconhecida: " + k); }
    for (int c : codes) u.key(c, true);
    for (auto it = codes.rbegin(); it != codes.rend(); ++it) u.key(*it, false);
}

// uinput envia códigos de tecla (layout), não Unicode: acentos e "ç" não saem direito.
// Solução: copia o texto para a área de transferência e cola com Ctrl+V.
// Requer: wl-clipboard (Wayland) ou xclip (X11). Em terminais, a colagem costuma ser Ctrl+Shift+V.
void KeyboardController::typeText(const std::string& utf8) {
    if (utf8.empty()) return;
    const bool wayland = std::getenv("WAYLAND_DISPLAY") != nullptr;
    FILE* p = popen(wayland ? "wl-copy" : "xclip -selection clipboard -i", "w");
    if (!p) { logError("Não foi possível executar wl-copy/xclip (instale wl-clipboard e xclip)"); return; }
    std::fwrite(utf8.data(), 1, utf8.size(), p);
    pclose(p);
    std::this_thread::sleep_for(std::chrono::milliseconds(40));
    shortcut({"CTRL", "V"});
}

void KeyboardController::launch(const std::string& program) {
    std::signal(SIGCHLD, SIG_IGN);   // evita processos zumbis
    std::string cmd = program + " >/dev/null 2>&1 &";
    if (std::system(cmd.c_str()) != 0) logWarn("Falha ao abrir: " + program);
}

}

#else
namespace cause {   // Outras plataformas: sem efeito (apenas para compilar).
void KeyboardController::typeText(const std::string&) {}
void KeyboardController::shortcut(const std::vector<std::string>&) {}
void KeyboardController::launch(const std::string&) {}
}
#endif
