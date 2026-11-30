#include "input/MouseController.h"

#if defined(_WIN32)
#include <windows.h>

namespace cause {
static void send(DWORD flags, LONG dx = 0, LONG dy = 0) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dx = dx; in.mi.dy = dy; in.mi.dwFlags = flags;
    SendInput(1, &in, sizeof(INPUT));
}
void MouseController::moveRelative(int dx, int dy) { if (dx || dy) send(MOUSEEVENTF_MOVE, dx, dy); }
void MouseController::leftClick()  { send(MOUSEEVENTF_LEFTDOWN);  send(MOUSEEVENTF_LEFTUP); }
void MouseController::rightClick() { send(MOUSEEVENTF_RIGHTDOWN); send(MOUSEEVENTF_RIGHTUP); }
void MouseController::middleDown() { send(MOUSEEVENTF_MIDDLEDOWN); }
void MouseController::middleUp()   { send(MOUSEEVENTF_MIDDLEUP); }
}

#elif defined(__linux__)
#include "input/UInput.h"
#include <linux/input-event-codes.h>

namespace cause {
void MouseController::moveRelative(int dx, int dy) {
    if (!dx && !dy) return;
    auto& u = UInput::instance();
    if (dx) u.emit(EV_REL, REL_X, dx);
    if (dy) u.emit(EV_REL, REL_Y, dy);
    u.sync();
}
void MouseController::leftClick()  { auto& u = UInput::instance(); u.key(BTN_LEFT, true);  u.key(BTN_LEFT, false); }
void MouseController::rightClick() { auto& u = UInput::instance(); u.key(BTN_RIGHT, true); u.key(BTN_RIGHT, false); }
void MouseController::middleDown() { UInput::instance().key(BTN_MIDDLE, true); }
void MouseController::middleUp()   { UInput::instance().key(BTN_MIDDLE, false); }
}

#else
namespace cause {   // Outras plataformas: sem efeito (apenas para compilar).
void MouseController::moveRelative(int, int) {}
void MouseController::leftClick() {}
void MouseController::rightClick() {}
void MouseController::middleDown() {}
void MouseController::middleUp() {}
}
#endif
