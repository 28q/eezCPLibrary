---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_canonical_prefix_code.cpp
    title: tests/daily_canonical_prefix_code.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/CanonicalPrefixCode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CanonicalPrefixCode.hpp
  bundledCode: "#line 2 \"daily/string/CanonicalPrefixCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CanonicalPrefixCode.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass CanonicalPrefixCode {\npublic:\n    struct Code\
    \ {\n        std::uint64_t value;\n        unsigned length;\n    };\n    struct\
    \ BitStream {\n        std::vector<std::uint8_t> bytes;\n        std::size_t bits\
    \ = 0;\n    };\nprivate:\n    static constexpr auto none = std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::array<std::size_t, 2> child{none, none}; std::size_t symbol\
    \ = none; };\n    std::vector<Code> codes_;\n    std::vector<Node> tree_{1};\n\
    public:\n    // Zero length excludes the symbol. Remaining code lengths are in\
    \ [1,63].\n    explicit CanonicalPrefixCode(std::span<const unsigned> length)\
    \ : codes_(length.size()) {\n        using U = std::uint64_t;\n        std::array<U,\
    \ 64> counts{}, next{};\n        for (unsigned x : length) {\n            if (x\
    \ > 63) throw std::invalid_argument(\"canonical code length must be at most 63\"\
    );\n            if (x) ++counts[x];\n        }\n        for (unsigned k = 1; k\
    \ <= 63; ++k) {\n            next[k] = (next[k - 1] + counts[k - 1]) << 1;\n \
    \           if (counts[k] > (U{1} << k) - next[k])\n                throw std::invalid_argument(\"\
    oversubscribed canonical prefix code\");\n        }\n        for (std::size_t\
    \ i = 0; i < length.size(); ++i) if (const unsigned k = length[i]) {\n       \
    \     const U x = next[k]++;\n            codes_[i] = {x, k};\n            std::size_t\
    \ v = 0;\n            for (unsigned d = k; d > 0; --d) {\n                const\
    \ bool b = (x >> (d - 1)) & 1;\n                auto j = tree_[v].child[b];\n\
    \                if (j == none) {\n                    j = tree_.size();\n   \
    \                 tree_[v].child[b] = j;\n                    tree_.emplace_back();\n\
    \                }\n                v = j;\n            }\n            tree_[v].symbol\
    \ = i;\n        }\n    }\n    std::optional<Code> code(std::size_t symbol) const\
    \ {\n        const auto x = codes_.at(symbol);\n        if (!x.length) return\
    \ std::nullopt;\n        return x;\n    }\n    BitStream encode(std::span<const\
    \ std::size_t> symbols) const {\n        BitStream out;\n        for (auto i :\
    \ symbols) {\n            const auto c = code(i);\n            if (!c) throw std::invalid_argument(\"\
    symbol has no canonical code\");\n            if (c->length > none - out.bits)\
    \ throw std::length_error(\"bit stream too long\");\n            out.bits += c->length;\n\
    \        }\n        out.bytes.resize(out.bits / 8 + (out.bits % 8 != 0));\n  \
    \      std::size_t i = 0;\n        for (auto symbol : symbols) {\n           \
    \ const auto [c, n] = codes_[symbol];\n            for (unsigned k = n; k > 0;\
    \ --k, ++i)\n                if ((c >> (k - 1)) & 1) out.bytes[i / 8] |= static_cast<std::uint8_t>(1u\
    \ << (7 - i % 8));\n        }\n        return out;\n    }\n    std::optional<std::vector<std::size_t>>\
    \ decode(std::span<const std::uint8_t> bytes,\n                              \
    \                     std::size_t bits) const {\n        if (bits / 8 + (bits\
    \ % 8 != 0) > bytes.size()) return std::nullopt;\n        std::vector<std::size_t>\
    \ out;\n        std::size_t v = 0;\n        for (std::size_t i = 0; i < bits;\
    \ ++i) {\n            const bool b = (bytes[i / 8] >> (7 - i % 8)) & 1;\n    \
    \        v = tree_[v].child[b];\n            if (v == none) return std::nullopt;\n\
    \            if (tree_[v].symbol != none) {\n                out.push_back(tree_[v].symbol);\n\
    \                v = 0;\n            }\n        }\n        if (v) return std::nullopt;\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CanonicalPrefixCode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CanonicalPrefixCode.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass CanonicalPrefixCode {\npublic:\n    struct Code\
    \ {\n        std::uint64_t value;\n        unsigned length;\n    };\n    struct\
    \ BitStream {\n        std::vector<std::uint8_t> bytes;\n        std::size_t bits\
    \ = 0;\n    };\nprivate:\n    static constexpr auto none = std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::array<std::size_t, 2> child{none, none}; std::size_t symbol\
    \ = none; };\n    std::vector<Code> codes_;\n    std::vector<Node> tree_{1};\n\
    public:\n    // Zero length excludes the symbol. Remaining code lengths are in\
    \ [1,63].\n    explicit CanonicalPrefixCode(std::span<const unsigned> length)\
    \ : codes_(length.size()) {\n        using U = std::uint64_t;\n        std::array<U,\
    \ 64> counts{}, next{};\n        for (unsigned x : length) {\n            if (x\
    \ > 63) throw std::invalid_argument(\"canonical code length must be at most 63\"\
    );\n            if (x) ++counts[x];\n        }\n        for (unsigned k = 1; k\
    \ <= 63; ++k) {\n            next[k] = (next[k - 1] + counts[k - 1]) << 1;\n \
    \           if (counts[k] > (U{1} << k) - next[k])\n                throw std::invalid_argument(\"\
    oversubscribed canonical prefix code\");\n        }\n        for (std::size_t\
    \ i = 0; i < length.size(); ++i) if (const unsigned k = length[i]) {\n       \
    \     const U x = next[k]++;\n            codes_[i] = {x, k};\n            std::size_t\
    \ v = 0;\n            for (unsigned d = k; d > 0; --d) {\n                const\
    \ bool b = (x >> (d - 1)) & 1;\n                auto j = tree_[v].child[b];\n\
    \                if (j == none) {\n                    j = tree_.size();\n   \
    \                 tree_[v].child[b] = j;\n                    tree_.emplace_back();\n\
    \                }\n                v = j;\n            }\n            tree_[v].symbol\
    \ = i;\n        }\n    }\n    std::optional<Code> code(std::size_t symbol) const\
    \ {\n        const auto x = codes_.at(symbol);\n        if (!x.length) return\
    \ std::nullopt;\n        return x;\n    }\n    BitStream encode(std::span<const\
    \ std::size_t> symbols) const {\n        BitStream out;\n        for (auto i :\
    \ symbols) {\n            const auto c = code(i);\n            if (!c) throw std::invalid_argument(\"\
    symbol has no canonical code\");\n            if (c->length > none - out.bits)\
    \ throw std::length_error(\"bit stream too long\");\n            out.bits += c->length;\n\
    \        }\n        out.bytes.resize(out.bits / 8 + (out.bits % 8 != 0));\n  \
    \      std::size_t i = 0;\n        for (auto symbol : symbols) {\n           \
    \ const auto [c, n] = codes_[symbol];\n            for (unsigned k = n; k > 0;\
    \ --k, ++i)\n                if ((c >> (k - 1)) & 1) out.bytes[i / 8] |= static_cast<std::uint8_t>(1u\
    \ << (7 - i % 8));\n        }\n        return out;\n    }\n    std::optional<std::vector<std::size_t>>\
    \ decode(std::span<const std::uint8_t> bytes,\n                              \
    \                     std::size_t bits) const {\n        if (bits / 8 + (bits\
    \ % 8 != 0) > bytes.size()) return std::nullopt;\n        std::vector<std::size_t>\
    \ out;\n        std::size_t v = 0;\n        for (std::size_t i = 0; i < bits;\
    \ ++i) {\n            const bool b = (bytes[i / 8] >> (7 - i % 8)) & 1;\n    \
    \        v = tree_[v].child[b];\n            if (v == none) return std::nullopt;\n\
    \            if (tree_[v].symbol != none) {\n                out.push_back(tree_[v].symbol);\n\
    \                v = 0;\n            }\n        }\n        if (v) return std::nullopt;\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/CanonicalPrefixCode.hpp
  requiredBy:
  - tests/daily_canonical_prefix_code.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CanonicalPrefixCode.hpp
layout: document
title: "\u7B26\u53F7\u9577\u304B\u3089\u6B63\u6E96\u63A5\u982D\u8F9E\u7B26\u53F7\u3092\
  \u69CB\u7BC9\u30FB\u7B26\u53F7\u5316"
---

## 問題

各記号に割り当てる二進符号の長さに対して、同じ長さの記号をID順に割り当てた正準の接頭辞符号を構築する。
記号列とビット列を相互に変換する。

## API

- `eez::daily::CanonicalPrefixCode(lengths)`：記号ID順の符号長列を渡す。長さ0の記号は使わず、正なら $1$～$63$。接頭辞の枠を使い切らない割り当ても許すが、枠を超える場合は例外。
- `code(id)`：`Code{value,length}` を返す。長さ0の記号は `std::nullopt`、ID範囲外は `std::out_of_range`。値は上位の0を省略せず、指定長だけ読む。
- `encode(ids)`： `{bytes,bits}` を返す。各バイトでは最上位ビットが先で、最終バイトの未使用ビットは0。長さ0の記号を含めると `std::invalid_argument`、ID範囲外なら `std::out_of_range`。
- `decode(bytes,bits)`：有効ビットだけを復号する。有効ビット数に対してバイトが不足する、未割当の枝に進む、または最後の符号が途中で切れる場合は `std::nullopt`。余分なバイトやパディングの値は検査しない。0ビットなら空の記号列を返す。

~~~cpp
#include "daily/string/CanonicalPrefixCode.hpp"
#include <cassert>
#include <vector>
int main() {
    const unsigned lengths[]{1, 2, 2};
    const eez::daily::CanonicalPrefixCode code(lengths);
    const std::size_t ids[]{2, 0, 1};
    const auto bits = code.encode(ids);
    assert(bits.bits == 5 && code.decode(bits.bytes, bits.bits) == (std::vector<std::size_t>{2, 0, 1}));
}
~~~

## 計算量

記号数 $S$、符号長の総和 $L$ に対して構築時間・空間 $O(S+L)$。
$B$ 有効ビット、$K$ 記号の符号化・復号は各 $O(B+K)$。
