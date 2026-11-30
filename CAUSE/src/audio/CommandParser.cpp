#include "audio/CommandParser.h"
#include "util/Logger.h"
#include <fstream>
#include <nlohmann/json.hpp>

namespace cause {

bool CommandParser::load(const std::string& path) {
    std::ifstream f(path);
    if (!f) { logWarn("commands.json não encontrado: " + path); return false; }
    try {
        nlohmann::json j; f >> j;
        dictPhrase_ = j.value("mode_dictation", dictPhrase_);
        cmdPhrase_  = j.value("mode_command", cmdPhrase_);
        for (auto& c : j["commands"]) {
            Cmd cmd;
            cmd.phrase = c.value("phrase", "");
            cmd.action = c.value("action", "");
            cmd.target = c.value("target", "");
            if (c.contains("keys")) for (auto& k : c["keys"]) cmd.keys.push_back(k.get<std::string>());
            cmds_.push_back(cmd);
        }
    } catch (const std::exception& e) { logError(std::string("commands.json inválido: ") + e.what()); return false; }
    return true;
}

VoiceAction CommandParser::parse(const std::string& s) {
    VoiceAction a;
    if (s == dictPhrase_) { mode_ = VoiceMode::Dictation; a.type = VoiceAction::SwitchMode; a.mode = mode_; return a; }
    if (s == cmdPhrase_)  { mode_ = VoiceMode::Command;   a.type = VoiceAction::SwitchMode; a.mode = mode_; return a; }

    if (mode_ == VoiceMode::Dictation) { a.type = VoiceAction::Type_; a.text = s + " "; return a; }

    for (auto& c : cmds_) {
        if (c.phrase != s) continue;
        a.text = c.target; a.keys = c.keys;
        if (c.action == "launch")        a.type = VoiceAction::Launch;
        else if (c.action == "shortcut") a.type = VoiceAction::Shortcut;
        else if (c.action == "function") a.type = VoiceAction::Function;
        return a;
    }
    return a;   // fala não reconhecida como comando: ignora
}

}
