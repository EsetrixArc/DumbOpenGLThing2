
#pragma once

#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <cctype>

struct Colors {
    // ANSI escape codes
    static constexpr const char* ESC   = "\033[";
    static constexpr const char* RESET = "\033[0m";

    // Text styles
    static constexpr const char* BOLD          = "\033[1m";
    static constexpr const char* DIM           = "\033[2m";
    static constexpr const char* ITALIC        = "\033[3m";
    static constexpr const char* UNDERLINE     = "\033[4m";
    static constexpr const char* BLINK         = "\033[5m";
    static constexpr const char* INVERSE       = "\033[7m";
    static constexpr const char* HIDDEN        = "\033[8m";
    static constexpr const char* STRIKETHROUGH = "\033[9m";

    static constexpr const char* NO_BOLD      = "\033[22m";
    static constexpr const char* NO_ITALIC    = "\033[23m";
    static constexpr const char* NO_UNDERLINE = "\033[24m";
    static constexpr const char* NO_INVERSE   = "\033[27m";
    static constexpr const char* NO_STRIKE    = "\033[29m";

    // Reset individual color channels
    static constexpr const char* FG_RESET = "\033[39m";
    static constexpr const char* BG_RESET = "\033[49m";

    // Normal foreground colors
    static constexpr const char* BLACK   = "\033[30m";
    static constexpr const char* RED     = "\033[31m";
    static constexpr const char* GREEN   = "\033[32m";
    static constexpr const char* YELLOW  = "\033[33m";
    static constexpr const char* BLUE    = "\033[34m";
    static constexpr const char* MAGENTA = "\033[35m";
    static constexpr const char* CYAN    = "\033[36m";
    static constexpr const char* WHITE   = "\033[37m";
    static constexpr const char* DEFAULT = "\033[39m";

    // Bright foreground colors
    static constexpr const char* BRIGHT_BLACK   = "\033[90m";
    static constexpr const char* BRIGHT_RED     = "\033[91m";
    static constexpr const char* BRIGHT_GREEN   = "\033[92m";
    static constexpr const char* BRIGHT_YELLOW  = "\033[93m";
    static constexpr const char* BRIGHT_BLUE    = "\033[94m";
    static constexpr const char* BRIGHT_MAGENTA = "\033[95m";
    static constexpr const char* BRIGHT_CYAN    = "\033[96m";
    static constexpr const char* BRIGHT_WHITE   = "\033[97m";

    // Normal background colors
    static constexpr const char* BG_BLACK   = "\033[40m";
    static constexpr const char* BG_RED     = "\033[41m";
    static constexpr const char* BG_GREEN   = "\033[42m";
    static constexpr const char* BG_YELLOW  = "\033[43m";
    static constexpr const char* BG_BLUE    = "\033[44m";
    static constexpr const char* BG_MAGENTA = "\033[45m";
    static constexpr const char* BG_CYAN    = "\033[46m";
    static constexpr const char* BG_WHITE   = "\033[47m";
    static constexpr const char* BG_DEFAULT = "\033[49m";

    // Bright background colors
    static constexpr const char* BG_BRIGHT_BLACK   = "\033[100m";
    static constexpr const char* BG_BRIGHT_RED     = "\033[101m";
    static constexpr const char* BG_BRIGHT_GREEN   = "\033[102m";
    static constexpr const char* BG_BRIGHT_YELLOW  = "\033[103m";
    static constexpr const char* BG_BRIGHT_BLUE    = "\033[104m";
    static constexpr const char* BG_BRIGHT_MAGENTA = "\033[105m";
    static constexpr const char* BG_BRIGHT_CYAN   = "\033[106m";
    static constexpr const char* BG_BRIGHT_WHITE  = "\033[107m";

    // 256-color foreground: ESC[38;5;Nm
    static std::string FG(int color) {
        check256(color);
        return "\033[38;5;" + std::to_string(color) + "m";
    }

    // 256-color background: ESC[48;5;Nm
    static std::string BG(int color) {
        check256(color);
        return "\033[48;5;" + std::to_string(color) + "m";
    }

    // True color (24-bit RGB)
    static std::string RGB(int r, int g, int b, bool fg = true) {
        checkRGB(r, g, b);
        return std::string("\033[") + (fg ? "38;2;" : "48;2;")
             + std::to_string(r) + ";"
             + std::to_string(g) + ";"
             + std::to_string(b) + "m";
    }

    // Hex string: "#RRGGBB" or "RRGGBB"
    static std::string HexColor(std::string hexcode) {
        if (!hexcode.empty() && hexcode[0] == '#')
            hexcode.erase(0, 1);

        if (hexcode.size() != 6 ||
            !std::all_of(hexcode.begin(), hexcode.end(),
                [](unsigned char c) { return std::isxdigit(c); })) {
            throw std::invalid_argument(
                "HexColor expects #RRGGBB or RRGGBB");
        }

        auto parse = [&](std::size_t pos) {
            return std::stoi(hexcode.substr(pos, 2), nullptr, 16);
        };

        return RGB(parse(0), parse(2), parse(4));
    }

    // RGB values with foreground/background selection.
    static std::string HexColor(int r, int g, int b, bool fg) {
        return RGB(r, g, b, fg);
    }

private:
    static void checkRGB(int r, int g, int b) {
        if (r < 0 || r > 255 ||
            g < 0 || g > 255 ||
            b < 0 || b > 255) {
            throw std::out_of_range("RGB values must be between 0 and 255");
        }
    }

    static void check256(int color) {
        if (color < 0 || color > 255)
            throw std::out_of_range("ANSI color index must be 0-255");
    }
};
