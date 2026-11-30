#pragma once
#include <string>
#include <vector>

namespace cause {

enum class VoiceMode { Command, Dictation };

struct VoiceAction {
    enum Type { None, Type_, Launch, Shortcut, Function, SwitchMode } type = None;
    std::string text;                 // texto a digitar, programa ou nome da função
    std::vector<std::string> keys;    // atalho
    VoiceMode mode = VoiceMode::Command;
};

// Converte a fala reconhecida em uma ação, de acordo com o modo atual.
class CommandParser {
public:
    bool load(const std::string& path);
    VoiceAction parse(const std::string& spoken);
    VoiceMode mode() const { return mode_; }
private:
    struct Cmd { std::string phrase, action, target; std::vector<std::string> keys; };
    std::vector<Cmd> cmds_;
    std::string dictPhrase_ = "ditar", cmdPhrase_ = "comando";
    VoiceMode mode_ = VoiceMode::Command;
};

}
