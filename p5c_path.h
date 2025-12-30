//
// P5c_path.h - Path utility functions
// Part of P5c library
//

#ifndef P5C_PATH_H
#define P5C_PATH_H

#include "p5c_window.h"

inline std::string getExecutablePath() {
#ifdef P5C_PLATFORM_WINDOWS
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    return std::string(buffer);
#elif defined(P5C_PLATFORM_MACOS)
    char buffer[1024];
    uint32_t size = sizeof(buffer);
    if (_NSGetExecutablePath(buffer, &size) == 0) {
        char realPath[PATH_MAX];
        if (realpath(buffer, realPath)) {
            return std::string(realPath);
        }
        return std::string(buffer);
    }
    return "";
#elif defined(P5C_PLATFORM_LINUX)
    char buffer[1024];
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len != -1) {
        buffer[len] = '\0';
        return std::string(buffer);
    }
    return "";
#else
    return "";
#endif
}

inline std::string getPath() {
    return getExecutablePath();
}

inline std::string getFolder(std::string fullPath) {
    size_t pos = fullPath.find_last_of("/\\");
    if (pos != std::string::npos) {
        return fullPath.substr(0, pos);
    }
    return fullPath;
}

inline std::string sketchDirectory(const char input[] = "") {
    std::string exePath = getExecutablePath();
    std::string dir = getFolder(exePath);
    if (input != nullptr && strlen(input) > 0) {
        dir += "/";
        dir += input;
    }
    return dir;
}

inline std::string dataDirectory(const char input[] = "") {
    std::string dir = sketchDirectory("data");
    if (input != nullptr && strlen(input) > 0) {
        dir += "/";
        dir += input;
    }
    return dir;
}

inline bool endsWith(const char string[], const char check[]) {
    if (strlen(string) >= strlen(check)) {
        auto offset = int(strlen(string) - strlen(check));
        for (size_t i = offset; i < strlen(string); i++) {
            if (string[i] != check[i - offset]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

inline bool startsWith(const char string[], const char check[]) {
    if (strlen(string) >= strlen(check)) {
        auto offset = static_cast<int>(strlen(check));
        for (int i = 0; i < offset; i++) {
            if (string[i] != check[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

#endif // P5C_PATH_H

