#include <string>
#include <iostream>

#include "../color.h"
#include "../Logger.h"

static std::string fmt(std::string np, std::string color, std::string wcolor, std::string t, std::string prefix = "") {
    if (np.empty()) return "";
    return wcolor + "[" + np + ";" + prefix + "]:" + color + t + Colors::RESET;
}

static std::string Bold(std::string t) {
    return std::string(Colors::BOLD) + t;
}

Logger::Logger(std::string p) : parent(p) {}

void Logger::Error(std::string str, LoggerOptions opt) {
    std::cout << fmt(
        opt.format ? parent : "",
        opt.bold ? Bold(Colors::WHITE) : Colors::WHITE,
        Colors::BRIGHT_RED,
        opt.nl ? str + "\n" : str,
        "ERROR");
}
void Logger::Warn(std::string str, LoggerOptions opt) {
    std::cout << fmt(
        opt.format ? parent : "",
        opt.bold ? Bold(Colors::WHITE) : Colors::WHITE,
        Colors::RGB(125, 125, 0, true),
        opt.nl ? str + "\n" : str,
        "WARN");
}
void Logger::Safe(std::string str, LoggerOptions opt) {
    std::cout << fmt(
        opt.format ? parent : "",
        opt.bold ? Bold(Colors::WHITE) : Colors::WHITE,
        Colors::BRIGHT_BLUE,
        opt.nl ? str + "\n" : str,
        "SAFE");
}
void Logger::Debug(std::string str, LoggerOptions opt) {
    std::cout << fmt(
        opt.format ? parent : "",
        opt.bold ? Bold(Colors::WHITE) : Colors::WHITE,
        Colors::BRIGHT_CYAN,
        opt.nl ? str + "\n" : str,
        "DEBUG");
}
void Logger::Fatal(std::string str, LoggerOptions opt) {
    std::cout << fmt(
        opt.format ? parent : "",
        opt.bold ? Bold(Colors::WHITE) : Colors::WHITE,
        Colors::BG_RED,
        opt.nl ? str + "\n" : str,
        "FATAL");
}
