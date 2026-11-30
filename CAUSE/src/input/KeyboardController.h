#pragma once
#include <string>
#include <vector>

namespace cause {

class KeyboardController {
public:
    void typeText(const std::string& utf8);                    // digita texto (Unicode)
    void shortcut(const std::vector<std::string>& keys);       // ex.: {"CTRL","C"}
    void launch(const std::string& program);                   // abre um aplicativo
};

}
