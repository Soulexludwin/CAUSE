# CAUSE

Controle do computador por webcam (mouse) e microfone (teclado/atalhos), 100% offline, em C++.
Funciona em **Linux (Wayland e X11)** e Windows.

## Marcos
1. Webcam + 68 landmarks na tela (modo debug)  <- este esqueleto já faz isso
2. Cursor pelo nariz (modo joystick)           <- tecla `m` liga/desliga o controle
3. Piscadas (esq/dir) e boca (roda)
4. Voz com Vosk (`-DCAUSE_ENABLE_AUDIO=ON`)
5. Língua e olhos como fontes do ponteiro (stubs em src/vision)

---------------------------------------------------------------------

## Linux (CachyOS / Arch)

### 1. Dependências
```bash
sudo pacman -S --needed base-devel cmake ninja pkgconf opencv dlib nlohmann-json portaudio wl-clipboard xclip
```
(`wl-clipboard` é usado no Wayland e `xclip` no X11, para digitar texto com acentos.)

### 2. Permissão para o mouse/teclado virtual (uinput) — uma vez só
```bash
echo uinput | sudo tee /etc/modules-load.d/uinput.conf
sudo modprobe uinput
echo 'KERNEL=="uinput", SUBSYSTEM=="misc", GROUP="input", MODE="0660", OPTIONS+="static_node=uinput"' | sudo tee /etc/udev/rules.d/99-uinput.rules
sudo usermod -aG input $USER
sudo udevadm control --reload-rules && sudo udevadm trigger
```
Depois **saia da sessão e entre de novo** (ou reinicie) para o grupo `input` valer. Teste com `ls -l /dev/uinput`
(deve mostrar o grupo `input` com `rw`) e `id` (deve listar `input`).

### 3. Modelo de rosto (dlib)
```bash
curl -L -o models/shape_predictor_68_face_landmarks.dat.bz2 http://dlib.net/files/shape_predictor_68_face_landmarks.dat.bz2
bunzip2 models/shape_predictor_68_face_landmarks.dat.bz2
```

### 4. Build e execução
```bash
cmake -S . -B build -G Ninja
cmake --build build
cd build && ./cause        # rode de dentro de build/ (config/ e models/ são copiados para lá)
```

### 5. Voz offline (opcional)
1. Baixe o `vosk-linux-x86_64-*.zip` na página de releases do vosk-api (github.com/alphacep/vosk-api)
   e extraia em `third_party/vosk/` (devem ficar `vosk_api.h` e `libvosk.so`).
2. Baixe o modelo `vosk-model-small-pt-0.3` em alphacephei.com/vosk/models e extraia em `models/`.
3. Ative `"voice": { "enabled": true }` em `config/config.json` e compile com:
```bash
cmake -S . -B build -G Ninja -DCAUSE_ENABLE_AUDIO=ON
cmake --build build
```

### Observações Linux
- O cursor é movido por eventos virtuais do kernel (uinput), então funciona igual em KDE/GNOME/Hyprland, Wayland ou X11.
- Digitação por voz usa a área de transferência + Ctrl+V (sobrescreve o que estiver copiado). Em terminais, a colagem é Ctrl+Shift+V.
- Os comandos de `config/commands.json` abrem `kate` e `kcalc` (KDE); troque pelos programas que você usa.
- Se a webcam não abrir: `ls /dev/video*` e ajuste `camera_index` em `config/config.json`.

---------------------------------------------------------------------

## Windows
- Visual Studio 2022 (C++), CMake 3.20+, vcpkg (`vcpkg.json` já lista as dependências)
- Modelo dlib em `models/`; para voz, Vosk em `third_party/vosk/` (vosk_api.h, libvosk.lib, DLL)
```
cmake -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

## Teclas (janela de debug)
`c` calibrar ponto neutro | `m` ligar/desligar controle do mouse | `ESC` sair
