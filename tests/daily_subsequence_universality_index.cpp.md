---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/SubsequenceUniversalityIndex.hpp
    title: "\u533A\u9593\u306B\u5168\u7A2E\u985E\u306E\u90E8\u5206\u5217\u304C\u305D\
      \u308D\u3046\u6700\u5927\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/SubsequenceUniversalityIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceUniversalityIndex.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubsequenceUniversalityIndex\
    \ {\n    std::string text_;\n    std::array<bool, 256> alphabet_{};\n    std::size_t\
    \ sigma_ = 0;\n    std::vector<std::vector<std::size_t>> jump_;\n    void check(std::size_t\
    \ l, std::size_t r) const {\n        if (l > r || r > text_.size()) throw std::out_of_range(\"\
    subsequence universality interval\");\n    }\npublic:\n    SubsequenceUniversalityIndex(std::string_view\
    \ text, std::string_view alphabet) : text_(text) {\n        for (unsigned char\
    \ c : alphabet) if (!alphabet_[c]) { alphabet_[c] = true; ++sigma_; }\n      \
    \  if (!sigma_) throw std::invalid_argument(\"empty universality alphabet\");\n\
    \        const auto n = text_.size();\n        if (n > std::numeric_limits<std::size_t>::max()\
    \ - 2) throw std::length_error(\"universality index length\");\n        const\
    \ auto none = n + 1;\n        std::vector<std::size_t> first(n + 2, none);\n \
    \       std::array<std::size_t, 256> freq{};\n        std::size_t missing = sigma_,\
    \ r = 0;\n        for (std::size_t l = 0; l < n; ++l) {\n            while (missing\
    \ && r < n) {\n                const auto c = static_cast<unsigned char>(text_[r++]);\n\
    \                if (alphabet_[c] && !freq[c]++) --missing;\n            }\n \
    \           if (!missing) first[l] = r;\n            const auto c = static_cast<unsigned\
    \ char>(text_[l]);\n            if (alphabet_[c] && !--freq[c]) ++missing;\n \
    \       }\n        jump_.push_back(std::move(first));\n        const auto levels\
    \ = std::bit_width(n / sigma_);\n        for (int b = 1; b < levels; ++b) {\n\
    \            const auto& prev = jump_.back();\n            std::vector<std::size_t>\
    \ next(n + 2);\n            for (std::size_t i = 0; i <= none; ++i) next[i] =\
    \ prev[prev[i]];\n            jump_.push_back(std::move(next));\n        }\n \
    \   }\n    std::size_t query(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::size_t answer = 0;\n        for (std::size_t b = jump_.size();\
    \ b > 0; --b)\n            if (const auto next = jump_[b - 1][l]; next <= r) {\n\
    \                answer += std::size_t{1} << (b - 1);\n                l = next;\n\
    \            }\n        return answer;\n    }\n    // Return one shortest absent\
    \ subsequence of the interval; not necessarily lexicographically smallest.\n \
    \   std::string witness(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::string answer;\n        while (jump_[0][l] <= r) {\n     \
    \       l = jump_[0][l];\n            answer.push_back(text_[l - 1]);\n      \
    \  }\n        std::array<bool, 256> present{};\n        for (std::size_t i = l;\
    \ i < r; ++i) present[static_cast<unsigned char>(text_[i])] = true;\n        for\
    \ (unsigned c = 0; c < 256; ++c)\n            if (alphabet_[c] && !present[c])\
    \ { answer.push_back(static_cast<char>(c)); break; }\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_subsequence_universality_index.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 5 \"tests/daily_subsequence_universality_index.cpp\"\
    \n#include <random>\n#line 9 \"tests/daily_subsequence_universality_index.cpp\"\
    \n\nstatic bool subsequence(std::string_view text, std::string_view p) {\n   \
    \ std::size_t n = 0;\n    for (char c : text) if (n < p.size() && p[n] == c) ++n;\n\
    \    return n == p.size();\n}\nstatic std::size_t brute(std::string_view text,\
    \ std::string_view alpha) {\n    std::vector<std::string> q{\"\"};\n    for (std::size_t\
    \ j = 0; j < q.size(); ++j) {\n        const auto p = q[j];\n        if (!subsequence(text,\
    \ p)) return p.size() - 1;\n        for (char c : alpha) q.push_back(p + c);\n\
    \    }\n    return 0;\n}\nint main() {\n    std::mt19937 g(16822);\n    for (int\
    \ t = 0; t < 9000; ++t) {\n        const unsigned base = t % 2 ? 250 : 0;\n  \
    \      std::string alphabet;\n        for (unsigned i = 0, n = 1 + g() % 4; i\
    \ < n; ++i) alphabet.push_back(char(base + i));\n        std::string s(g() % 19,\
    \ '\\0');\n        for (auto& x : s) x = char(base + g() % 5);\n        const\
    \ eez::daily::SubsequenceUniversalityIndex index(s, alphabet + alphabet);\n  \
    \      for (int rep = 0; rep < 15; ++rep) {\n            auto l = g() % (s.size()\
    \ + 1), r = g() % (s.size() + 1);\n            if (l > r) std::swap(l, r);\n \
    \           const auto text = std::string_view(s).substr(l, r - l);\n        \
    \    const auto count = brute(text, alphabet);\n            const auto witness\
    \ = index.witness(l, r);\n            assert(index.query(l, r) == count && witness.size()\
    \ == count + 1 && !subsequence(text, witness));\n            for (char c : witness)\
    \ assert(alphabet.find(c) != alphabet.npos);\n        }\n    }\n    {\n      \
    \  bool bad = false;\n        try { (void)eez::daily::SubsequenceUniversalityIndex(\"\
    ab\", \"\"); }\n        catch (const std::invalid_argument&) { bad = true; }\n\
    \        assert(bad);\n        std::string s;\n        for (int i = 0; i < 140000;\
    \ ++i) s += \"abc\";\n        const eez::daily::SubsequenceUniversalityIndex index(s,\
    \ \"cba\");\n        assert(index.query(0, s.size()) == 140000);\n        assert(index.query(1,\
    \ s.size()) == 139999);\n        assert(index.witness(0, s.size()) == std::string(140000,\
    \ 'c') + \"a\");\n    }\n}\n"
  code: "#include \"../daily/string/SubsequenceUniversalityIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <random>\n#include <string>\n\
    #include <string_view>\n#include <vector>\n\nstatic bool subsequence(std::string_view\
    \ text, std::string_view p) {\n    std::size_t n = 0;\n    for (char c : text)\
    \ if (n < p.size() && p[n] == c) ++n;\n    return n == p.size();\n}\nstatic std::size_t\
    \ brute(std::string_view text, std::string_view alpha) {\n    std::vector<std::string>\
    \ q{\"\"};\n    for (std::size_t j = 0; j < q.size(); ++j) {\n        const auto\
    \ p = q[j];\n        if (!subsequence(text, p)) return p.size() - 1;\n       \
    \ for (char c : alpha) q.push_back(p + c);\n    }\n    return 0;\n}\nint main()\
    \ {\n    std::mt19937 g(16822);\n    for (int t = 0; t < 9000; ++t) {\n      \
    \  const unsigned base = t % 2 ? 250 : 0;\n        std::string alphabet;\n   \
    \     for (unsigned i = 0, n = 1 + g() % 4; i < n; ++i) alphabet.push_back(char(base\
    \ + i));\n        std::string s(g() % 19, '\\0');\n        for (auto& x : s) x\
    \ = char(base + g() % 5);\n        const eez::daily::SubsequenceUniversalityIndex\
    \ index(s, alphabet + alphabet);\n        for (int rep = 0; rep < 15; ++rep) {\n\
    \            auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);\n      \
    \      if (l > r) std::swap(l, r);\n            const auto text = std::string_view(s).substr(l,\
    \ r - l);\n            const auto count = brute(text, alphabet);\n           \
    \ const auto witness = index.witness(l, r);\n            assert(index.query(l,\
    \ r) == count && witness.size() == count + 1 && !subsequence(text, witness));\n\
    \            for (char c : witness) assert(alphabet.find(c) != alphabet.npos);\n\
    \        }\n    }\n    {\n        bool bad = false;\n        try { (void)eez::daily::SubsequenceUniversalityIndex(\"\
    ab\", \"\"); }\n        catch (const std::invalid_argument&) { bad = true; }\n\
    \        assert(bad);\n        std::string s;\n        for (int i = 0; i < 140000;\
    \ ++i) s += \"abc\";\n        const eez::daily::SubsequenceUniversalityIndex index(s,\
    \ \"cba\");\n        assert(index.query(0, s.size()) == 140000);\n        assert(index.query(1,\
    \ s.size()) == 139999);\n        assert(index.witness(0, s.size()) == std::string(140000,\
    \ 'c') + \"a\");\n    }\n}\n"
  dependsOn:
  - daily/string/SubsequenceUniversalityIndex.hpp
  isVerificationFile: false
  path: tests/daily_subsequence_universality_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_subsequence_universality_index.cpp
layout: document
redirect_from:
- /library/tests/daily_subsequence_universality_index.cpp
- /library/tests/daily_subsequence_universality_index.cpp.html
title: tests/daily_subsequence_universality_index.cpp
---
