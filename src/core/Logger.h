#pragma once

#include <string>

struct LoggerOptions {
    bool bold   = false;
    bool format = true;
    bool nl     = false;
};

class Logger {
    std::string parent;
public:
    void Error(std::string str, LoggerOptions = {});
    void Warn (std::string str, LoggerOptions = {});
    void Safe (std::string str, LoggerOptions = {});
    void Debug(std::string str, LoggerOptions = {});
    void Fatal(std::string str, LoggerOptions = {});
    std::string getNamespace()       { return parent; }
    void        setNamespace(std::string p) { parent = p; }
    Logger(std::string p);
};
