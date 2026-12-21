---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_arithmetic_and_cyclic.cpp
    title: tests/daily_text_arithmetic_and_cyclic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LzwCompression.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LzwCompression.hpp
  bundledCode: "#line 2 \"daily/string/LzwCompression.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LzwCompression.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <unordered_map>\n#include <vector>\n\nnamespace eez::daily {\n\n// Codes\
    \ are integers, not a GIF/TIFF bitstream. The dictionary stops growing at limit.\n\
    inline std::vector<std::uint32_t> lzw_encode(std::string_view text, std::uint32_t\
    \ limit = 65536) {\n    if (limit < 256) throw std::invalid_argument(\"LZW limit\
    \ is below byte alphabet\");\n    std::vector<std::uint32_t> out;\n    if (text.empty())\
    \ return out;\n    std::unordered_map<std::uint64_t, std::uint32_t> transitions;\n\
    \    std::uint32_t code = static_cast<unsigned char>(text.front()), next = 256;\n\
    \    for (std::size_t i = 1; i < text.size(); ++i) {\n        const auto c = static_cast<unsigned\
    \ char>(text[i]);\n        const auto key = (std::uint64_t(code) << 8) | c;\n\
    \        if (const auto it = transitions.find(key); it != transitions.end()) code\
    \ = it->second;\n        else {\n            out.push_back(code);\n          \
    \  if (next < limit) transitions.emplace(key, next++);\n            code = c;\n\
    \        }\n    }\n    out.push_back(code);\n    return out;\n}\n\ninline std::optional<std::string>\
    \ lzw_decode(std::span<const std::uint32_t> codes,\n    std::uint32_t limit =\
    \ 65536, std::size_t max_output = std::numeric_limits<std::size_t>::max()) {\n\
    \    if (limit < 256) throw std::invalid_argument(\"LZW limit is below byte alphabet\"\
    );\n    if (codes.empty()) return std::string{};\n    if (codes.front() >= 256)\
    \ return std::nullopt;\n    struct Entry { std::uint32_t parent; unsigned char\
    \ tail, first; std::size_t length; };\n    std::vector<Entry> dict;\n    std::string\
    \ out;\n    const auto emit = [&](std::uint32_t code) {\n        const auto len\
    \ = code < 256 ? 1 : dict[code - 256].length;\n        if (len > max_output -\
    \ out.size() || len > out.max_size() - out.size()) return false;\n        const\
    \ auto start = out.size();\n        out.resize(start + len);\n        auto at\
    \ = out.size();\n        while (code >= 256) {\n            const auto& node =\
    \ dict[code - 256];\n            out[--at] = static_cast<char>(node.tail);\n \
    \           code = node.parent;\n        }\n        out[--at] = static_cast<char>(code);\n\
    \        return true;\n    };\n    auto prev = codes.front();\n    if (!emit(prev))\
    \ return std::nullopt;\n    for (const auto code : codes.subspan(1)) {\n     \
    \   const auto next = 256 + dict.size();\n        if (code > next || (code ==\
    \ next && next == limit)) return std::nullopt;\n        const auto first = [&](std::uint32_t\
    \ k) {\n            return k < 256 ? static_cast<unsigned char>(k) : dict[k -\
    \ 256].first;\n        };\n        if (next < limit) {\n            const auto\
    \ size = prev < 256 ? 1 : dict[prev - 256].length;\n            dict.push_back({prev,\
    \ first(code == next ? prev : code), first(prev), size + 1});\n        }\n   \
    \     if (!emit(code)) return std::nullopt;\n        prev = code;\n    }\n   \
    \ return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LzwCompression.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LzwCompression.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <unordered_map>\n#include <vector>\n\nnamespace eez::daily {\n\n// Codes are\
    \ integers, not a GIF/TIFF bitstream. The dictionary stops growing at limit.\n\
    inline std::vector<std::uint32_t> lzw_encode(std::string_view text, std::uint32_t\
    \ limit = 65536) {\n    if (limit < 256) throw std::invalid_argument(\"LZW limit\
    \ is below byte alphabet\");\n    std::vector<std::uint32_t> out;\n    if (text.empty())\
    \ return out;\n    std::unordered_map<std::uint64_t, std::uint32_t> transitions;\n\
    \    std::uint32_t code = static_cast<unsigned char>(text.front()), next = 256;\n\
    \    for (std::size_t i = 1; i < text.size(); ++i) {\n        const auto c = static_cast<unsigned\
    \ char>(text[i]);\n        const auto key = (std::uint64_t(code) << 8) | c;\n\
    \        if (const auto it = transitions.find(key); it != transitions.end()) code\
    \ = it->second;\n        else {\n            out.push_back(code);\n          \
    \  if (next < limit) transitions.emplace(key, next++);\n            code = c;\n\
    \        }\n    }\n    out.push_back(code);\n    return out;\n}\n\ninline std::optional<std::string>\
    \ lzw_decode(std::span<const std::uint32_t> codes,\n    std::uint32_t limit =\
    \ 65536, std::size_t max_output = std::numeric_limits<std::size_t>::max()) {\n\
    \    if (limit < 256) throw std::invalid_argument(\"LZW limit is below byte alphabet\"\
    );\n    if (codes.empty()) return std::string{};\n    if (codes.front() >= 256)\
    \ return std::nullopt;\n    struct Entry { std::uint32_t parent; unsigned char\
    \ tail, first; std::size_t length; };\n    std::vector<Entry> dict;\n    std::string\
    \ out;\n    const auto emit = [&](std::uint32_t code) {\n        const auto len\
    \ = code < 256 ? 1 : dict[code - 256].length;\n        if (len > max_output -\
    \ out.size() || len > out.max_size() - out.size()) return false;\n        const\
    \ auto start = out.size();\n        out.resize(start + len);\n        auto at\
    \ = out.size();\n        while (code >= 256) {\n            const auto& node =\
    \ dict[code - 256];\n            out[--at] = static_cast<char>(node.tail);\n \
    \           code = node.parent;\n        }\n        out[--at] = static_cast<char>(code);\n\
    \        return true;\n    };\n    auto prev = codes.front();\n    if (!emit(prev))\
    \ return std::nullopt;\n    for (const auto code : codes.subspan(1)) {\n     \
    \   const auto next = 256 + dict.size();\n        if (code > next || (code ==\
    \ next && next == limit)) return std::nullopt;\n        const auto first = [&](std::uint32_t\
    \ k) {\n            return k < 256 ? static_cast<unsigned char>(k) : dict[k -\
    \ 256].first;\n        };\n        if (next < limit) {\n            const auto\
    \ size = prev < 256 ? 1 : dict[prev - 256].length;\n            dict.push_back({prev,\
    \ first(code == next ? prev : code), first(prev), size + 1});\n        }\n   \
    \     if (!emit(code)) return std::nullopt;\n        prev = code;\n    }\n   \
    \ return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LzwCompression.hpp
  requiredBy:
  - tests/daily_text_arithmetic_and_cyclic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LzwCompression.hpp
layout: document
title: "\u8F9E\u66F8\u4E0A\u9650\u4ED8\u304DLZW\u306E\u7B26\u53F7\u5316\u3068\u5FA9\
  \u53F7"
---

## 問題

バイト列と辞書サイズ上限に対して、LZW方式の整数符号列を求める。また、同じ辞書サイズ上限で符号列を復号する。

## API

- `eez::daily::lzw_encode(text,limit=65536)`：初期符号 $0$ から $255$ を符号なしバイト値と対応させ、`uint32_t` の符号列を返す。`limit` は初期256項目も含む上限で、到達後は辞書を固定し、リセットしない。
- `lzw_decode(codes,limit=65536,max_output=SIZE_MAX)`：同じ辞書上限で復号する。先頭符号が初期辞書の外にある場合、以後の辞書参照が不正な場合、または復号バイト数が `max_output` や文字列の長さ上限を超える場合は `nullopt`。
- 辞書上限は両APIとも `uint32_t` で、256未満には `invalid_argument`。空入力は空の符号列または空文字列。
- 出力は整数の列であり、GIFなどで使われるビット列・リセット符号とは形式が異なる。

~~~cpp
#include "daily/string/LzwCompression.hpp"
#include <cassert>
int main() {
    const auto code = eez::daily::lzw_encode("aaaaaa", 260);
    const auto text = eez::daily::lzw_decode(code, 260, 6);
    assert(code.size() == 3 && text && *text == "aaaaaa");
}
~~~

## 計算量

元のバイト数を $N$、最終辞書サイズを $D$、符号数を $K$ とする。符号化はハッシュ表を用いるので期待時間 $O(N)$、正常な非空入力の復号は時間 $O(N+K)$。空入力は定数時間。
作業領域は出力を除いて $O(D)$ で、指定された辞書上限分をあらかじめ確保するわけではない。
