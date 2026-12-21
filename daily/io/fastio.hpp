#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/io/fastio.hpp
// https://28q.github.io/eezCPLibrary/daily/io/fastio.hpp.html
#include <charconv>
#include <concepts>
#include <cstdio>
#include <string>
#include <string_view>
#include <type_traits>

namespace eez::daily {
template<class T>
concept io_integer = std::integral<T> && sizeof(T) <= sizeof(unsigned long long)
    && !std::same_as<T, char> && requires(char* p, T& x) {
        std::from_chars(p, p, x);
        std::to_chars(p, p, x);
    };

class fastio {
    static constexpr std::size_t block = 1 << 15;
    std::FILE *in, *out;
    unsigned char ibuf[block];
    char obuf[block];
    std::size_t pos = 0, end = 0, used = 0;
    bool good = true;
    int get() {
        if (pos == end) {
            end = std::fread(ibuf, 1, block, in);
            pos = 0;
            if (!end) return EOF;
        }
        return ibuf[pos++];
    }
    static bool space(int c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
    int first() { int c; do c = get(); while (space(c)); return c; }
    bool drain() {
        if (good && used && std::fwrite(obuf, 1, used, out) != used) good = false;
        used = 0;
        return good;
    }
public:
    explicit fastio(std::FILE* input = stdin, std::FILE* output = stdout) : in(input), out(output) {}
    fastio(const fastio&) = delete;
    fastio& operator=(const fastio&) = delete;
    ~fastio() { drain(); }

    bool read_one(std::string& s) {
        int c = first();
        if (c == EOF) return false;
        s.clear();
        do { s.push_back(static_cast<char>(c)); c = get(); } while (c != EOF && !space(c));
        return true;
    }

    template<io_integer T> bool read_one(T& x) {
        int c = first();
        if (c == EOF) return false;
        char buf[32];
        char* p = buf;
        // Ignore the optional '+'; from_chars already checks '-' and integer bounds.
        if (c == '+') {
            c = get();
            if (c < '0' || c > '9') {
                while (c != EOF && !space(c)) c = get();
                return false;
            }
        }
        bool long_token = false;
        do {
            if (p != buf + sizeof(buf)) *p++ = static_cast<char>(c);
            else long_token = true;
            c = get();
        } while (c != EOF && !space(c));
        T value{};
        const auto r = std::from_chars(buf, p, value);
        if (long_token || r.ec != std::errc{} || r.ptr != p) return false;
        x = value;
        return true;
    }

    template<class... T> bool read(T&... x) { return (read_one(x) && ...); }

    bool write(char c) {
        if (used == block && !drain()) return false;
        if (!good) return false;
        obuf[used++] = c;
        return true;
    }
    bool write(std::string_view s) { for (char c : s) if (!write(c)) return false; return good; }

    template<io_integer T> bool write(T value) {
        char buf[32];
        const auto r = std::to_chars(buf, buf + sizeof(buf), value);
        return r.ec == std::errc{} && write(std::string_view(buf, r.ptr - buf));
    }

    template<class... T> bool print(const T&... x) {
        bool first_item = true;
        return (((first_item ? (first_item = false, true) : write(' ')) && write(x)) && ...)
            && write('\n');
    }
    bool flush() { return drain() && (good = std::fflush(out) == 0); }
};
}
