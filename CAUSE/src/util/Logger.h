#pragma once
#include <iostream>
#include <string>

namespace cause {
inline void logInfo(const std::string& m)  { std::cout << "[INFO] "  << m << std::endl; }
inline void logWarn(const std::string& m)  { std::cout << "[WARN] "  << m << std::endl; }
inline void logError(const std::string& m) { std::cerr << "[ERRO] "  << m << std::endl; }
}
