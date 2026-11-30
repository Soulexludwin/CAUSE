#pragma once
#ifdef __linux__

namespace cause {

// Dispositivo virtual de mouse+teclado via /dev/uinput.
// Funciona em Wayland e X11, pois o kernel entrega os eventos como se fossem hardware real.
class UInput {
public:
    static UInput& instance();
    bool ok() const { return fd_ >= 0; }
    void emit(int type, int code, int value);
    void sync();
    void key(int code, bool down);   // emite o evento de tecla/botão e sincroniza
private:
    UInput();
    ~UInput();
    int fd_ = -1;
};

}
#endif
