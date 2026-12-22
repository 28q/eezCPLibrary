---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fastio.hpp
    title: "\u9AD8\u901F\u5165\u51FA\u529B\u306E\u4E92\u63DB\u30D8\u30C3\u30C0\u30FC"
  - icon: ':warning:'
    path: tests/daily.cpp
    title: tests/daily.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/io/fastio.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/io/fastio.hpp
  bundledCode: "#line 2 \"daily/io/fastio.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/io/fastio.hpp.html\n\
    #include <charconv>\n#include <concepts>\n#include <cstdio>\n#include <string>\n\
    #include <string_view>\n#include <type_traits>\n\nnamespace eez::daily {\ntemplate<class\
    \ T>\nconcept io_integer = std::integral<T> && sizeof(T) <= sizeof(unsigned long\
    \ long)\n    && !std::same_as<T, char> && requires(char* p, T& x) {\n        std::from_chars(p,\
    \ p, x);\n        std::to_chars(p, p, x);\n    };\n\nclass fastio {\n    static\
    \ constexpr std::size_t block = 1 << 15;\n    std::FILE *in, *out;\n    unsigned\
    \ char ibuf[block];\n    char obuf[block];\n    std::size_t pos = 0, end = 0,\
    \ used = 0;\n    bool good = true;\n    int get() {\n        if (pos == end) {\n\
    \            end = std::fread(ibuf, 1, block, in);\n            pos = 0;\n   \
    \         if (!end) return EOF;\n        }\n        return ibuf[pos++];\n    }\n\
    \    static bool space(int c) { return c == ' ' || (c >= '\\t' && c <= '\\r');\
    \ }\n    int first() { int c; do c = get(); while (space(c)); return c; }\n  \
    \  bool drain() {\n        if (good && used && std::fwrite(obuf, 1, used, out)\
    \ != used) good = false;\n        used = 0;\n        return good;\n    }\npublic:\n\
    \    explicit fastio(std::FILE* input = stdin, std::FILE* output = stdout) : in(input),\
    \ out(output) {}\n    fastio(const fastio&) = delete;\n    fastio& operator=(const\
    \ fastio&) = delete;\n    ~fastio() { drain(); }\n\n    bool read_one(std::string&\
    \ s) {\n        int c = first();\n        if (c == EOF) return false;\n      \
    \  s.clear();\n        do { s.push_back(static_cast<char>(c)); c = get(); } while\
    \ (c != EOF && !space(c));\n        return true;\n    }\n\n    template<io_integer\
    \ T> bool read_one(T& x) {\n        int c = first();\n        if (c == EOF) return\
    \ false;\n        char buf[32];\n        char* p = buf;\n        // Ignore the\
    \ optional '+'; from_chars already checks '-' and integer bounds.\n        if\
    \ (c == '+') {\n            c = get();\n            if (c < '0' || c > '9') {\n\
    \                while (c != EOF && !space(c)) c = get();\n                return\
    \ false;\n            }\n        }\n        bool long_token = false;\n       \
    \ do {\n            if (p != buf + sizeof(buf)) *p++ = static_cast<char>(c);\n\
    \            else long_token = true;\n            c = get();\n        } while\
    \ (c != EOF && !space(c));\n        T value{};\n        const auto r = std::from_chars(buf,\
    \ p, value);\n        if (long_token || r.ec != std::errc{} || r.ptr != p) return\
    \ false;\n        x = value;\n        return true;\n    }\n\n    template<class...\
    \ T> bool read(T&... x) { return (read_one(x) && ...); }\n\n    bool write(char\
    \ c) {\n        if (used == block && !drain()) return false;\n        if (!good)\
    \ return false;\n        obuf[used++] = c;\n        return true;\n    }\n    bool\
    \ write(std::string_view s) { for (char c : s) if (!write(c)) return false; return\
    \ good; }\n\n    template<io_integer T> bool write(T value) {\n        char buf[32];\n\
    \        const auto r = std::to_chars(buf, buf + sizeof(buf), value);\n      \
    \  return r.ec == std::errc{} && write(std::string_view(buf, r.ptr - buf));\n\
    \    }\n\n    template<class... T> bool print(const T&... x) {\n        bool first_item\
    \ = true;\n        return (((first_item ? (first_item = false, true) : write('\
    \ ')) && write(x)) && ...)\n            && write('\\n');\n    }\n    bool flush()\
    \ { return drain() && (good = std::fflush(out) == 0); }\n};\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/io/fastio.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/io/fastio.hpp.html\n#include <charconv>\n\
    #include <concepts>\n#include <cstdio>\n#include <string>\n#include <string_view>\n\
    #include <type_traits>\n\nnamespace eez::daily {\ntemplate<class T>\nconcept io_integer\
    \ = std::integral<T> && sizeof(T) <= sizeof(unsigned long long)\n    && !std::same_as<T,\
    \ char> && requires(char* p, T& x) {\n        std::from_chars(p, p, x);\n    \
    \    std::to_chars(p, p, x);\n    };\n\nclass fastio {\n    static constexpr std::size_t\
    \ block = 1 << 15;\n    std::FILE *in, *out;\n    unsigned char ibuf[block];\n\
    \    char obuf[block];\n    std::size_t pos = 0, end = 0, used = 0;\n    bool\
    \ good = true;\n    int get() {\n        if (pos == end) {\n            end =\
    \ std::fread(ibuf, 1, block, in);\n            pos = 0;\n            if (!end)\
    \ return EOF;\n        }\n        return ibuf[pos++];\n    }\n    static bool\
    \ space(int c) { return c == ' ' || (c >= '\\t' && c <= '\\r'); }\n    int first()\
    \ { int c; do c = get(); while (space(c)); return c; }\n    bool drain() {\n \
    \       if (good && used && std::fwrite(obuf, 1, used, out) != used) good = false;\n\
    \        used = 0;\n        return good;\n    }\npublic:\n    explicit fastio(std::FILE*\
    \ input = stdin, std::FILE* output = stdout) : in(input), out(output) {}\n   \
    \ fastio(const fastio&) = delete;\n    fastio& operator=(const fastio&) = delete;\n\
    \    ~fastio() { drain(); }\n\n    bool read_one(std::string& s) {\n        int\
    \ c = first();\n        if (c == EOF) return false;\n        s.clear();\n    \
    \    do { s.push_back(static_cast<char>(c)); c = get(); } while (c != EOF && !space(c));\n\
    \        return true;\n    }\n\n    template<io_integer T> bool read_one(T& x)\
    \ {\n        int c = first();\n        if (c == EOF) return false;\n        char\
    \ buf[32];\n        char* p = buf;\n        // Ignore the optional '+'; from_chars\
    \ already checks '-' and integer bounds.\n        if (c == '+') {\n          \
    \  c = get();\n            if (c < '0' || c > '9') {\n                while (c\
    \ != EOF && !space(c)) c = get();\n                return false;\n           \
    \ }\n        }\n        bool long_token = false;\n        do {\n            if\
    \ (p != buf + sizeof(buf)) *p++ = static_cast<char>(c);\n            else long_token\
    \ = true;\n            c = get();\n        } while (c != EOF && !space(c));\n\
    \        T value{};\n        const auto r = std::from_chars(buf, p, value);\n\
    \        if (long_token || r.ec != std::errc{} || r.ptr != p) return false;\n\
    \        x = value;\n        return true;\n    }\n\n    template<class... T> bool\
    \ read(T&... x) { return (read_one(x) && ...); }\n\n    bool write(char c) {\n\
    \        if (used == block && !drain()) return false;\n        if (!good) return\
    \ false;\n        obuf[used++] = c;\n        return true;\n    }\n    bool write(std::string_view\
    \ s) { for (char c : s) if (!write(c)) return false; return good; }\n\n    template<io_integer\
    \ T> bool write(T value) {\n        char buf[32];\n        const auto r = std::to_chars(buf,\
    \ buf + sizeof(buf), value);\n        return r.ec == std::errc{} && write(std::string_view(buf,\
    \ r.ptr - buf));\n    }\n\n    template<class... T> bool print(const T&... x)\
    \ {\n        bool first_item = true;\n        return (((first_item ? (first_item\
    \ = false, true) : write(' ')) && write(x)) && ...)\n            && write('\\\
    n');\n    }\n    bool flush() { return drain() && (good = std::fflush(out) ==\
    \ 0); }\n};\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/io/fastio.hpp
  requiredBy:
  - daily/fastio.hpp
  - tests/daily.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/io/fastio.hpp
layout: document
title: "\u30D0\u30C3\u30D5\u30A1\u4ED8\u304D\u5165\u51FA\u529B\uFF08daily\uFF09"
---

## API

名前空間は `eez::daily` です。

`fastio io;` で用意し、`io.read(n, s)` の成否を確認してから処理します。
`io.print(n, s)` は空白区切りで 1 行出力します。整数と文字列のバッチ入出力向けです。

## 計算量

L バイトの読み書きで合計 O(L) 時間。入出力バッファは固定長で、文字列の格納領域は別です。
