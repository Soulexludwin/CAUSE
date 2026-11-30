#include "input/UInput.h"
#ifdef __linux__
#include "util/Logger.h"
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <linux/uinput.h>
#include <thread>
#include <chrono>
#include <unistd.h>

namespace cause {

UInput& UInput::instance() {
    static UInput u;
    return u;
}

UInput::UInput() {
    fd_ = ::open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (fd_ < 0) {
        logError(std::string("Não foi possível abrir /dev/uinput: ") + std::strerror(errno) +
                 " (veja a seção Linux do README: módulo uinput + grupo input)");
        return;
    }
    ioctl(fd_, UI_SET_EVBIT, EV_KEY);
    ioctl(fd_, UI_SET_EVBIT, EV_REL);
    ioctl(fd_, UI_SET_EVBIT, EV_SYN);
    ioctl(fd_, UI_SET_RELBIT, REL_X);
    ioctl(fd_, UI_SET_RELBIT, REL_Y);
    ioctl(fd_, UI_SET_RELBIT, REL_WHEEL);
    for (int k = 1; k < 256; ++k) ioctl(fd_, UI_SET_KEYBIT, k);
    ioctl(fd_, UI_SET_KEYBIT, BTN_LEFT);
    ioctl(fd_, UI_SET_KEYBIT, BTN_RIGHT);
    ioctl(fd_, UI_SET_KEYBIT, BTN_MIDDLE);

    uinput_setup us{};
    us.id.bustype = BUS_USB;
    us.id.vendor = 0x1209;
    us.id.product = 0xCA05;
    std::strncpy(us.name, "CAUSE virtual input", UINPUT_MAX_NAME_SIZE - 1);
    ioctl(fd_, UI_DEV_SETUP, &us);
    ioctl(fd_, UI_DEV_CREATE);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));   // o compositor precisa detectar o dispositivo
}

UInput::~UInput() {
    if (fd_ >= 0) { ioctl(fd_, UI_DEV_DESTROY); ::close(fd_); }
}

void UInput::emit(int type, int code, int value) {
    if (fd_ < 0) return;
    input_event ev{};
    ev.type = (unsigned short)type;
    ev.code = (unsigned short)code;
    ev.value = value;
    if (::write(fd_, &ev, sizeof ev) < 0) { /* ignora: fila cheia */ }
}

void UInput::sync() { emit(EV_SYN, SYN_REPORT, 0); }

void UInput::key(int code, bool down) { emit(EV_KEY, code, down ? 1 : 0); sync(); }

}
#endif
