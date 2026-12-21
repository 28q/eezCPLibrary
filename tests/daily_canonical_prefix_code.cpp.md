---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/CanonicalPrefixCode.hpp
    title: "\u7B26\u53F7\u9577\u304B\u3089\u6B63\u6E96\u63A5\u982D\u8F9E\u7B26\u53F7\
      \u3092\u69CB\u7BC9\u30FB\u7B26\u53F7\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_canonical_prefix_code.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 6 \"tests/daily_canonical_prefix_code.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 10 \"tests/daily_canonical_prefix_code.cpp\"\
    \n\nint main() {\n    using eez::daily::CanonicalPrefixCode;\n    std::mt19937\
    \ g(108203);\n    for (int t = 0; t < 8900; ++t) {\n        std::vector<unsigned>\
    \ length(g() % 65);\n        if (t % 2) for (auto& k : length) k = g() % 13;\n\
    \        else {\n            // A multiset of valid leaf lengths via splitting\
    \ and then discarding leaves.\n            std::vector<unsigned> leaves{1, 1};\n\
    \            while (leaves.size() < length.size()) {\n                const auto\
    \ j = g() % leaves.size();\n                if (leaves[j] == 12) continue;\n \
    \               ++leaves[j];\n                leaves.push_back(leaves[j]);\n \
    \           }\n            for (std::size_t j = 0; j < length.size(); ++j) if\
    \ (g() % 4) length[j] = leaves[j];\n            std::shuffle(length.begin(), length.end(),\
    \ g);\n        }\n        std::vector<std::size_t> active;\n        unsigned sum\
    \ = 0;\n        for (std::size_t i = 0; i < length.size(); ++i) if (length[i])\
    \ {\n            sum += 1u << (12 - length[i]);\n            active.push_back(i);\n\
    \        }\n        try {\n            const CanonicalPrefixCode code(length);\n\
    \            assert(sum <= (1u << 12));\n            std::stable_sort(active.begin(),\
    \ active.end(), [&](auto a, auto b) { return length[a] < length[b]; });\n    \
    \        unsigned point = 0;\n            for (auto i : active) {\n          \
    \      const auto c = code.code(i);\n                assert(c && c->length ==\
    \ length[i] && c->value == (point >> (12 - length[i])));\n                point\
    \ += 1u << (12 - length[i]);\n            }\n            std::vector<std::size_t>\
    \ message;\n            if (!active.empty()) for (unsigned j = 0, n = g() % 80;\
    \ j < n; ++j)\n                message.push_back(active[g() % active.size()]);\n\
    \            const auto bits = code.encode(message);\n            assert(code.decode(bits.bytes,\
    \ bits.bits) == message);\n            if (bits.bits > 0 && message.size() ==\
    \ 1 && length[message[0]] > 1)\n                assert(!code.decode(bits.bytes,\
    \ bits.bits - 1));\n        } catch (const std::invalid_argument&) {\n       \
    \     assert(sum > (1u << 12));\n        }\n    }\n    {\n        const unsigned\
    \ a[]{63, 1, 0};\n        const CanonicalPrefixCode code(a);\n        auto c =\
    \ code.code(0);\n        assert(c && c->length == 63 && c->value == (std::uint64_t{1}\
    \ << 62));\n        assert(!code.code(2));\n        const std::size_t v[]{1, 0,\
    \ 1, 0, 0};\n        const auto data = code.encode(v);\n        assert(code.decode(data.bytes,\
    \ data.bits) == (std::vector<std::size_t>{1, 0, 1, 0, 0}));\n        const std::uint8_t\
    \ bad[]{0b11000000};\n        assert(!code.decode(bad, 2) && !code.decode(bad,\
    \ 9));\n    }\n}\n"
  code: "#include \"../daily/string/CanonicalPrefixCode.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nint main() {\n \
    \   using eez::daily::CanonicalPrefixCode;\n    std::mt19937 g(108203);\n    for\
    \ (int t = 0; t < 8900; ++t) {\n        std::vector<unsigned> length(g() % 65);\n\
    \        if (t % 2) for (auto& k : length) k = g() % 13;\n        else {\n   \
    \         // A multiset of valid leaf lengths via splitting and then discarding\
    \ leaves.\n            std::vector<unsigned> leaves{1, 1};\n            while\
    \ (leaves.size() < length.size()) {\n                const auto j = g() % leaves.size();\n\
    \                if (leaves[j] == 12) continue;\n                ++leaves[j];\n\
    \                leaves.push_back(leaves[j]);\n            }\n            for\
    \ (std::size_t j = 0; j < length.size(); ++j) if (g() % 4) length[j] = leaves[j];\n\
    \            std::shuffle(length.begin(), length.end(), g);\n        }\n     \
    \   std::vector<std::size_t> active;\n        unsigned sum = 0;\n        for (std::size_t\
    \ i = 0; i < length.size(); ++i) if (length[i]) {\n            sum += 1u << (12\
    \ - length[i]);\n            active.push_back(i);\n        }\n        try {\n\
    \            const CanonicalPrefixCode code(length);\n            assert(sum <=\
    \ (1u << 12));\n            std::stable_sort(active.begin(), active.end(), [&](auto\
    \ a, auto b) { return length[a] < length[b]; });\n            unsigned point =\
    \ 0;\n            for (auto i : active) {\n                const auto c = code.code(i);\n\
    \                assert(c && c->length == length[i] && c->value == (point >> (12\
    \ - length[i])));\n                point += 1u << (12 - length[i]);\n        \
    \    }\n            std::vector<std::size_t> message;\n            if (!active.empty())\
    \ for (unsigned j = 0, n = g() % 80; j < n; ++j)\n                message.push_back(active[g()\
    \ % active.size()]);\n            const auto bits = code.encode(message);\n  \
    \          assert(code.decode(bits.bytes, bits.bits) == message);\n          \
    \  if (bits.bits > 0 && message.size() == 1 && length[message[0]] > 1)\n     \
    \           assert(!code.decode(bits.bytes, bits.bits - 1));\n        } catch\
    \ (const std::invalid_argument&) {\n            assert(sum > (1u << 12));\n  \
    \      }\n    }\n    {\n        const unsigned a[]{63, 1, 0};\n        const CanonicalPrefixCode\
    \ code(a);\n        auto c = code.code(0);\n        assert(c && c->length == 63\
    \ && c->value == (std::uint64_t{1} << 62));\n        assert(!code.code(2));\n\
    \        const std::size_t v[]{1, 0, 1, 0, 0};\n        const auto data = code.encode(v);\n\
    \        assert(code.decode(data.bytes, data.bits) == (std::vector<std::size_t>{1,\
    \ 0, 1, 0, 0}));\n        const std::uint8_t bad[]{0b11000000};\n        assert(!code.decode(bad,\
    \ 2) && !code.decode(bad, 9));\n    }\n}\n"
  dependsOn:
  - daily/string/CanonicalPrefixCode.hpp
  isVerificationFile: false
  path: tests/daily_canonical_prefix_code.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_canonical_prefix_code.cpp
layout: document
redirect_from:
- /library/tests/daily_canonical_prefix_code.cpp
- /library/tests/daily_canonical_prefix_code.cpp.html
title: tests/daily_canonical_prefix_code.cpp
---
