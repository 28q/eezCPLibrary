---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DamerauLevenshtein.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u542B\u3080\u7DE8\u96C6\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/string/LongestPalindromicSubsequence.hpp
    title: "\u6700\u9577\u56DE\u6587\u90E8\u5206\u5217\u3068\u6DFB\u5B57\u306E\u5FA9\
      \u5143"
  - icon: ':warning:'
    path: daily/string/PrefixBorderIndex.hpp
    title: "\u63A5\u982D\u8F9E\u3069\u3046\u3057\u306E\u5171\u901A\u30DC\u30FC\u30C0\
      \u30FC\u3068\u51FA\u73FE\u56DE\u6570"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/PrefixFunctionReconstruction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u304B\u3089\u8F9E\u66F8\u9806\u6700\u5C0F\
      \u306E\u5217\u3092\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/string/RunLengthPatternMatching.hpp
    title: "\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\u5727\u7E2E\u306E\u307E\u307E\u30D1\
      \u30BF\u30FC\u30F3\u3092\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DamerauLevenshtein.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DamerauLevenshtein.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unrestricted unit-cost distance, not optimal string\
    \ alignment (OSA).\ninline std::size_t damerau_levenshtein(std::string_view a,\
    \ std::string_view b) {\n    const auto n = a.size(), m = b.size();\n    if (!n\
    \ || !m) return std::max(n, m);\n    constexpr auto max = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> dp;\n    if (n == max || m == max || n + 1 > dp.max_size()\
    \ / (m + 1))\n        throw std::length_error(\"Damerau-Levenshtein table too\
    \ large\");\n    dp.resize((n + 1) * (m + 1));\n    const auto at = [&](std::size_t\
    \ i, std::size_t j) -> std::size_t& { return dp[i * (m + 1) + j]; };\n    for\
    \ (std::size_t i = 1; i <= n; ++i) at(i, 0) = i;\n    for (std::size_t j = 1;\
    \ j <= m; ++j) at(0, j) = j;\n    std::array<std::size_t, 256> last_a{};\n   \
    \ for (std::size_t i = 1; i <= n; ++i) {\n        std::size_t last_b = 0;\n  \
    \      for (std::size_t j = 1; j <= m; ++j) {\n            const auto bi = static_cast<unsigned\
    \ char>(b[j - 1]);\n            const auto p = last_a[bi], q = last_b;\n     \
    \       const bool equal = a[i - 1] == b[j - 1];\n            if (equal) last_b\
    \ = j;\n            auto value = std::min({at(i - 1, j) + 1, at(i, j - 1) + 1,\
    \ at(i - 1, j - 1) + !equal});\n            if (p && q)\n                value\
    \ = std::min(value, at(p - 1, q - 1) + (i - p - 1) + 1 + (j - q - 1));\n     \
    \       at(i, j) = value;\n        }\n        last_a[static_cast<unsigned char>(a[i\
    \ - 1])] = i;\n    }\n    return at(n, m);\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/LongestPalindromicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LongestPalindromicSubsequence.hpp.html\n\
    #line 8 \"daily/string/LongestPalindromicSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct LongestPalindromicSubsequence {\n    std::size_t length;\n    std::vector<std::size_t>\
    \ positions;\n};\n\ntemplate<class Sequence>\nLongestPalindromicSubsequence longest_palindromic_subsequence(const\
    \ Sequence& s, bool traceback = true) {\n    const auto n = s.size();\n    if\
    \ (!n) return {};\n    std::vector<unsigned char> trace;\n    if (traceback) {\n\
    \        if (n > trace.max_size() / n) throw std::length_error(\"palindromic subsequence\
    \ trace too large\");\n        trace.resize(n * n);\n    }\n    std::vector<std::size_t>\
    \ dp(n);\n    for (std::size_t i = n; i-- > 0;) {\n        std::size_t old_diagonal\
    \ = 0;\n        dp[i] = 1;\n        for (std::size_t j = i + 1; j < n; ++j) {\n\
    \            const auto old = dp[j];\n            unsigned char move = 0;\n  \
    \          if (s[i] == s[j]) dp[j] = old_diagonal + 2;\n            else if (dp[j\
    \ - 1] > old) { dp[j] = dp[j - 1]; move = 2; }\n            else move = 1;\n \
    \           if (traceback) trace[i * n + j] = move;\n            old_diagonal\
    \ = old;\n        }\n    }\n    LongestPalindromicSubsequence out{dp.back(), {}};\n\
    \    if (!traceback) return out;\n    out.positions.resize(out.length);\n    std::size_t\
    \ left = 0, right = out.length;\n    for (std::size_t i = 0, j = n - 1; i <= j;)\
    \ {\n        if (i == j) { out.positions[left] = i; break; }\n        const auto\
    \ move = trace[i * n + j];\n        if (move == 0) { out.positions[left++] = i++;\
    \ out.positions[--right] = j--; }\n        else if (move == 1) ++i;\n        else\
    \ --j;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixBorderIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixBorderIndex.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/string/PrefixBorderIndex.hpp\"\n#include <bit>\n#line 10 \"daily/string/PrefixBorderIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrefixBorderIndex {\n    std::vector<std::vector<std::size_t>>\
    \ up_;\n    std::vector<std::size_t> depth_, occurrences_;\n    void check(std::size_t\
    \ n) const {\n        if (n >= depth_.size()) throw std::out_of_range(\"prefix\
    \ length outside text\");\n    }\n    std::size_t climb(std::size_t n, std::size_t\
    \ k) const {\n        for (unsigned bit = 0; k; k >>= 1, ++bit)\n            if\
    \ (k & 1) n = up_[bit][n];\n        return n;\n    }\npublic:\n    template<class\
    \ Sequence>\n    explicit PrefixBorderIndex(const Sequence& s) {\n        const\
    \ std::size_t n = s.size();\n        if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"prefix index too large\");\n        const auto pi\
    \ = prefix_function(s);\n        depth_.assign(n + 1, 0);\n        occurrences_.assign(n\
    \ + 1, 1);\n        std::vector<std::size_t> par(n + 1);\n        for (std::size_t\
    \ i = 1; i <= n; ++i) {\n            par[i] = pi[i - 1];\n            depth_[i]\
    \ = depth_[par[i]] + 1;\n        }\n        for (std::size_t i = n; i > 0; --i)\
    \ occurrences_[par[i]] += occurrences_[i];\n        up_.push_back(std::move(par));\n\
    \        for (int b = 1; b < std::bit_width(n); ++b) {\n            const auto&\
    \ prev = up_.back();\n            std::vector<std::size_t> next(n + 1);\n    \
    \        for (std::size_t i = 0; i <= n; ++i) next[i] = prev[prev[i]];\n     \
    \       up_.push_back(std::move(next));\n        }\n    }\n    std::size_t proper_border(std::size_t\
    \ n) const { check(n); return up_[0][n]; }\n    // The trivial full and empty\
    \ borders are both included (one for empty text).\n    std::size_t border_count(std::size_t\
    \ n) const { check(n); return depth_[n] + 1; }\n    std::size_t kth_border(std::size_t\
    \ n, std::size_t k) const {\n        check(n);\n        if (k > depth_[n]) throw\
    \ std::out_of_range(\"border rank outside prefix\");\n        return climb(n,\
    \ k);\n    }\n    std::size_t occurrences(std::size_t n) const { check(n); return\
    \ occurrences_[n]; }\n    std::size_t common_border(std::size_t n, std::size_t\
    \ m) const {\n        check(n); check(m);\n        if (depth_[n] < depth_[m])\
    \ std::swap(n, m);\n        n = climb(n, depth_[n] - depth_[m]);\n        if (n\
    \ == m) return n;\n        for (std::size_t k = up_.size(); k > 0; --k)\n    \
    \        if (up_[k - 1][n] != up_[k - 1][m]) {\n                n = up_[k - 1][n];\n\
    \                m = up_[k - 1][m];\n            }\n        return up_[0][n];\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunctionReconstruction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunctionReconstruction.hpp.html\n\
    #line 5 \"daily/string/PrefixFunctionReconstruction.hpp\"\n#include <cstdint>\n\
    #line 7 \"daily/string/PrefixFunctionReconstruction.hpp\"\n#include <optional>\n\
    #include <span>\n#line 11 \"daily/string/PrefixFunctionReconstruction.hpp\"\n\n\
    namespace eez::daily {\n\n// Lexicographically smallest symbol sequence in [0,\
    \ alphabet_size).\ninline std::optional<std::vector<unsigned>>\nreconstruct_prefix_function(std::span<const\
    \ std::size_t> pi, unsigned alphabet_size = 64) {\n    if (alphabet_size > 64)\
    \ throw std::invalid_argument(\"at most 64 symbols\");\n    std::vector<unsigned>\
    \ out(pi.size());\n    std::vector<std::uint64_t> outgoing(pi.size());\n    for\
    \ (std::size_t i = 0; i < pi.size(); ++i) {\n        if (pi[i] > i) return std::nullopt;\n\
    \        const auto k = i ? pi[i - 1] : 0;\n        if (!pi[i]) {\n          \
    \  out[i] = i ? unsigned(std::countr_one(outgoing[k])) : 0;\n            if (out[i]\
    \ >= alphabet_size) return std::nullopt;\n        } else {\n            out[i]\
    \ = out[pi[i] - 1];\n        }\n        auto q = k;\n        while (q && out[q]\
    \ != out[i]) q = pi[q - 1];\n        if (i && out[q] == out[i]) ++q;\n       \
    \ if (q != pi[i]) return std::nullopt;\n        outgoing[i] = (i ? outgoing[k]\
    \ : 0) | (std::uint64_t{1} << out[i]);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/RunLengthPatternMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html\n\
    #line 11 \"daily/string/RunLengthPatternMatching.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct TextRun {\n    T symbol;\n    std::uint64_t length;\n\
    \    friend bool operator==(const TextRun&, const TextRun&) = default;\n};\n\n\
    namespace run_length_pattern_detail {\ntemplate<class T>\nstd::pair<std::vector<TextRun<T>>,\
    \ std::vector<std::uint64_t>> normalized(std::span<const TextRun<T>> input) {\n\
    \    std::vector<TextRun<T>> runs;\n    std::vector<std::uint64_t> ends{0};\n\
    \    for (const auto& r : input) {\n        if (!r.length) continue;\n       \
    \ if (r.length > std::numeric_limits<std::uint64_t>::max() - ends.back())\n  \
    \          throw std::length_error(\"decoded length too large\");\n        if\
    \ (!runs.empty() && runs.back().symbol == r.symbol) {\n            runs.back().length\
    \ += r.length;\n            ends.back() += r.length;\n        } else {\n     \
    \       runs.push_back(r);\n            ends.push_back(ends.back() + r.length);\n\
    \        }\n    }\n    return {std::move(runs), std::move(ends)};\n}\n} // namespace\
    \ run_length_pattern_detail\n\n// Result consists of inclusive intervals of starting\
    \ positions, in order.\ntemplate<class T>\nstd::vector<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nrun_length_occurrences(std::span<const TextRun<T>> text, std::span<const\
    \ TextRun<T>> pattern) {\n    const auto [t, ends] = run_length_pattern_detail::normalized(text);\n\
    \    const auto [p, pends] = run_length_pattern_detail::normalized(pattern);\n\
    \    if (p.empty()) return {{0, ends.back()}};\n    if (pends.back() > ends.back())\
    \ return {};\n    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;\n\
    \    if (p.size() == 1) {\n        for (std::size_t i = 0; i < t.size(); ++i)\n\
    \            if (t[i].symbol == p[0].symbol && t[i].length >= p[0].length)\n \
    \               result.emplace_back(ends[i], ends[i + 1] - p[0].length);\n   \
    \     return result;\n    }\n    const auto mid = std::span<const TextRun<T>>(p).subspan(1,\
    \ p.size() - 2);\n    for (const auto j : kmp_occurrences(t, mid)) {\n       \
    \ const std::size_t k = j + mid.size();\n        if (j == 0 || k == t.size())\
    \ continue;\n        if (t[j - 1].symbol == p.front().symbol && t[j - 1].length\
    \ >= p.front().length &&\n            t[k].symbol == p.back().symbol && t[k].length\
    \ >= p.back().length) {\n            const auto start = ends[j] - p.front().length;\n\
    \            result.emplace_back(start, start);\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 7 \"tests/daily_text_structure.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_text_structure.cpp\"\n#include <map>\n\
    #include <queue>\n#include <random>\n#line 15 \"tests/daily_text_structure.cpp\"\
    \n#include <string>\n#line 17 \"tests/daily_text_structure.cpp\"\n#include <unordered_map>\n\
    #line 20 \"tests/daily_text_structure.cpp\"\nusing namespace eez::daily;\n\nstatic\
    \ std::string word(std::mt19937& g, unsigned n, unsigned alph, unsigned offset\
    \ = 0) {\n    std::string s(n, '\\0');\n    for (char& x : s) x = char(offset\
    \ + g() % alph);\n    return s;\n}\n\ntemplate<class S>\nstatic std::vector<std::size_t>\
    \ enumerate_prefix(const S& v) {\n    std::vector<std::size_t> out(v.size());\n\
    \    for (std::size_t i = 1; i < v.size(); ++i)\n        for (std::size_t n =\
    \ 1; n <= i; ++n)\n            if (std::equal(v.begin(), v.begin() + n, v.begin()\
    \ + (i + 1 - n))) out[i] = n;\n    return out;\n}\n\nstatic std::vector<std::string>\
    \ words(unsigned n) {\n    std::vector<std::string> out{\"\"};\n    for (std::size_t\
    \ i = 0; i < out.size(); ++i)\n        if (out[i].size() < n)\n            for\
    \ (char c : {char(0), char(250), char(255)}) out.push_back(out[i] + c);\n    return\
    \ out;\n}\n\nstatic std::unordered_map<std::string, unsigned> edit_oracle(const\
    \ std::string& a) {\n    std::unordered_map<std::string, unsigned> d{{a, 0}};\n\
    \    std::queue<std::string> q;\n    q.push(a);\n    while (!q.empty()) {\n  \
    \      auto s = q.front(); q.pop();\n        const auto next = d.at(s) + 1;\n\
    \        if (next > 3) continue;\n        const auto add = [&](std::string t)\
    \ { if (d.emplace(t, next).second) q.push(std::move(t)); };\n        for (std::size_t\
    \ i = 0; i <= s.size(); ++i) {\n            for (char c : {char(0), char(250),\
    \ char(255)}) {\n                auto t = s; t.insert(i, 1, c); add(t);\n    \
    \            if (i < s.size()) { t = s; t[i] = c; add(t); }\n            }\n \
    \           if (i < s.size()) { auto t = s; t.erase(i, 1); add(t); }\n       \
    \     if (i + 1 < s.size()) { auto t = s; std::swap(t[i], t[i + 1]); add(t); }\n\
    \        }\n    }\n    return d;\n}\n\nint main() {\n    std::mt19937 g(503911);\n\
    \    for (const auto& a : words(3)) {\n        const auto d = edit_oracle(a);\n\
    \        for (const auto& b : words(3)) assert(damerau_levenshtein(a, b) == d.at(b));\n\
    \    }\n    assert(damerau_levenshtein(\"CA\", \"ABC\") == 2);\n    for (int t\
    \ = 0; t < 1200; ++t) {\n        const auto s = word(g, g() % 14, 4, g() % 2 ?\
    \ 250 : 0);\n        std::size_t max = 0;\n        for (unsigned m = 0; m < (1u\
    \ << s.size()); ++m) {\n            std::string chosen;\n            for (std::size_t\
    \ i = 0; i < s.size(); ++i) if (m >> i & 1) chosen.push_back(s[i]);\n        \
    \    if (std::equal(chosen.begin(), chosen.end(), chosen.rbegin()))\n        \
    \        max = std::max(max, chosen.size());\n        }\n        const auto answer\
    \ = longest_palindromic_subsequence(s);\n        assert(answer.length == max &&\
    \ answer.positions.size() == max);\n        std::string witness;\n        for\
    \ (auto i : answer.positions) { assert(i < s.size()); witness.push_back(s[i]);\
    \ }\n        assert(std::is_sorted(answer.positions.begin(), answer.positions.end()));\n\
    \        assert(std::adjacent_find(answer.positions.begin(), answer.positions.end())\
    \ == answer.positions.end());\n        assert(std::equal(witness.begin(), witness.end(),\
    \ witness.rbegin()));\n        const auto score = longest_palindromic_subsequence(s,\
    \ false);\n        assert(score.length == max && score.positions.empty());\n \
    \   }\n    for (std::size_t n = 0; n <= 8; ++n) for (unsigned alph = 1; alph <=\
    \ 4; ++alph) {\n        std::map<std::vector<std::size_t>, std::vector<unsigned>>\
    \ exact;\n        const auto gen = [&](auto&& self, std::vector<unsigned> v) ->\
    \ void {\n            if (v.size() == n) { exact.try_emplace(enumerate_prefix(v),\
    \ v); return; }\n            v.push_back(0);\n            for (unsigned k = 0;\
    \ k < alph; ++k) { v.back() = k; self(self, v); }\n        };\n        gen(gen,\
    \ {});\n        const auto check = [&](auto&& self, std::vector<std::size_t> p)\
    \ -> void {\n            if (p.size() == n) {\n                const auto found\
    \ = exact.find(p);\n                const auto got = reconstruct_prefix_function(p,\
    \ alph);\n                assert(got.has_value() == (found != exact.end()));\n\
    \                if (got) assert(*got == found->second);\n                return;\n\
    \            }\n            p.push_back(0);\n            for (std::size_t i =\
    \ 0; i < p.size(); ++i) { p.back() = i; self(self, p); }\n        };\n       \
    \ check(check, {});\n    }\n    for (int t = 0; t < 300; ++t) {\n        const\
    \ auto s = word(g, g() % 240, g() % 4 + 1);\n        const auto p = enumerate_prefix(s);\n\
    \        const auto out = reconstruct_prefix_function(p);\n        assert(out\
    \ && enumerate_prefix(*out) == p);\n    }\n    assert(!reconstruct_prefix_function(std::vector<std::size_t>{2,\
    \ 0}));\n    assert(!reconstruct_prefix_function(std::vector<std::size_t>{0},\
    \ 0));\n    for (int t = 0; t < 1500; ++t) {\n        const auto s = word(g, g()\
    \ % 26, g() % 4 + 1);\n        const PrefixBorderIndex tree(s);\n        std::vector<std::vector<std::size_t>>\
    \ borders(s.size() + 1);\n        for (std::size_t i = 0; i <= s.size(); ++i)\
    \ {\n            auto& b = borders[i];\n            for (std::size_t len = 0;\
    \ len <= i; ++len)\n                if (s.compare(0, len, s, i - len, len) ==\
    \ 0) b.push_back(len);\n            std::reverse(b.begin(), b.end());\n      \
    \      assert(tree.border_count(i) == b.size());\n            for (std::size_t\
    \ k = 0; k < b.size(); ++k) assert(tree.kth_border(i, k) == b[k]);\n         \
    \   if (i) assert(tree.proper_border(i) == b[1]);\n            std::size_t count\
    \ = 0;\n            for (std::size_t j = 0; j + i <= s.size(); ++j) count += s.compare(0,\
    \ i, s, j, i) == 0;\n            assert(tree.occurrences(i) == count);\n     \
    \   }\n        for (std::size_t i = 0; i <= s.size(); ++i) for (std::size_t j\
    \ = 0; j <= s.size(); ++j) {\n            for (auto k : borders[i]) if (std::find(borders[j].begin(),\
    \ borders[j].end(), k) != borders[j].end()) {\n                assert(tree.common_border(i,\
    \ j) == k);\n                break;\n            }\n        }\n    }\n    for\
    \ (int t = 0; t < 10000; ++t) {\n        const auto s = word(g, g() % 80, 5, t\
    \ % 2 ? 250 : 0), p = word(g, g() % 24, 5, t % 2 ? 250 : 0);\n        const auto\
    \ runs = [&](std::string_view x) {\n            std::vector<TextRun<char>> out;\n\
    \            for (char c : x) {\n                if (g() % 5 == 0) out.push_back({char(100),\
    \ 0});\n                if (!out.empty() && out.back().symbol == c && g() % 2\
    \ == 0) ++out.back().length;\n                else out.push_back({c, 1});\n  \
    \          }\n            return out;\n        };\n        const auto text = runs(s),\
    \ pat = runs(p);\n        std::vector<std::uint64_t> got, expected;\n        for\
    \ (const auto& [l, r] : run_length_occurrences<char>(text, pat))\n           \
    \ for (auto i = l; i <= r; ++i) got.push_back(i);\n        for (std::size_t i\
    \ = 0; i + p.size() <= s.size(); ++i)\n            if (s.compare(i, p.size(),\
    \ p) == 0) expected.push_back(i);\n        assert(got == expected);\n    }\n \
    \   {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const TextRun<int> a[]{{4, max - 3}, {7, 3}}, b[]{{4, 2}, {7, 1}};\n\
    \        const auto result = run_length_occurrences<int>(a, b);\n        assert(result.size()\
    \ == 1 && result[0].first == max - 5 && result[0].second == max - 5);\n      \
    \  const auto empty = run_length_occurrences<int>(a, {});\n        assert(empty.size()\
    \ == 1 && empty[0].first == 0 && empty[0].second == max);\n        const TextRun<int>\
    \ overflow[]{{4, max}, {4, 1}};\n        bool bad = false;\n        try { (void)run_length_occurrences<int>(overflow,\
    \ b); }\n        catch (const std::length_error&) { bad = true; }\n        assert(bad);\n\
    \    }\n    {\n        const std::string s(500000, 'a');\n        const PrefixBorderIndex\
    \ index(s);\n        assert(index.occurrences(2) == 499999 && index.common_border(400000,\
    \ 499999) == 400000);\n        std::vector<TextRun<int>> t(100000), p(3000);\n\
    \        for (std::size_t i = 0; i < t.size(); ++i) t[i] = {int(i & 1), 5};\n\
    \        std::copy_n(t.begin(), p.size(), p.begin());\n        assert(run_length_occurrences<int>(t,\
    \ p).size() == 48501);\n    }\n}\n"
  code: "#include \"../daily/string/DamerauLevenshtein.hpp\"\n#include \"../daily/string/LongestPalindromicSubsequence.hpp\"\
    \n#include \"../daily/string/PrefixBorderIndex.hpp\"\n#include \"../daily/string/PrefixFunctionReconstruction.hpp\"\
    \n#include \"../daily/string/RunLengthPatternMatching.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <queue>\n#include <random>\n#include <span>\n#include\
    \ <string>\n#include <string_view>\n#include <unordered_map>\n#include <utility>\n\
    #include <vector>\nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937&\
    \ g, unsigned n, unsigned alph, unsigned offset = 0) {\n    std::string s(n, '\\\
    0');\n    for (char& x : s) x = char(offset + g() % alph);\n    return s;\n}\n\
    \ntemplate<class S>\nstatic std::vector<std::size_t> enumerate_prefix(const S&\
    \ v) {\n    std::vector<std::size_t> out(v.size());\n    for (std::size_t i =\
    \ 1; i < v.size(); ++i)\n        for (std::size_t n = 1; n <= i; ++n)\n      \
    \      if (std::equal(v.begin(), v.begin() + n, v.begin() + (i + 1 - n))) out[i]\
    \ = n;\n    return out;\n}\n\nstatic std::vector<std::string> words(unsigned n)\
    \ {\n    std::vector<std::string> out{\"\"};\n    for (std::size_t i = 0; i <\
    \ out.size(); ++i)\n        if (out[i].size() < n)\n            for (char c :\
    \ {char(0), char(250), char(255)}) out.push_back(out[i] + c);\n    return out;\n\
    }\n\nstatic std::unordered_map<std::string, unsigned> edit_oracle(const std::string&\
    \ a) {\n    std::unordered_map<std::string, unsigned> d{{a, 0}};\n    std::queue<std::string>\
    \ q;\n    q.push(a);\n    while (!q.empty()) {\n        auto s = q.front(); q.pop();\n\
    \        const auto next = d.at(s) + 1;\n        if (next > 3) continue;\n   \
    \     const auto add = [&](std::string t) { if (d.emplace(t, next).second) q.push(std::move(t));\
    \ };\n        for (std::size_t i = 0; i <= s.size(); ++i) {\n            for (char\
    \ c : {char(0), char(250), char(255)}) {\n                auto t = s; t.insert(i,\
    \ 1, c); add(t);\n                if (i < s.size()) { t = s; t[i] = c; add(t);\
    \ }\n            }\n            if (i < s.size()) { auto t = s; t.erase(i, 1);\
    \ add(t); }\n            if (i + 1 < s.size()) { auto t = s; std::swap(t[i], t[i\
    \ + 1]); add(t); }\n        }\n    }\n    return d;\n}\n\nint main() {\n    std::mt19937\
    \ g(503911);\n    for (const auto& a : words(3)) {\n        const auto d = edit_oracle(a);\n\
    \        for (const auto& b : words(3)) assert(damerau_levenshtein(a, b) == d.at(b));\n\
    \    }\n    assert(damerau_levenshtein(\"CA\", \"ABC\") == 2);\n    for (int t\
    \ = 0; t < 1200; ++t) {\n        const auto s = word(g, g() % 14, 4, g() % 2 ?\
    \ 250 : 0);\n        std::size_t max = 0;\n        for (unsigned m = 0; m < (1u\
    \ << s.size()); ++m) {\n            std::string chosen;\n            for (std::size_t\
    \ i = 0; i < s.size(); ++i) if (m >> i & 1) chosen.push_back(s[i]);\n        \
    \    if (std::equal(chosen.begin(), chosen.end(), chosen.rbegin()))\n        \
    \        max = std::max(max, chosen.size());\n        }\n        const auto answer\
    \ = longest_palindromic_subsequence(s);\n        assert(answer.length == max &&\
    \ answer.positions.size() == max);\n        std::string witness;\n        for\
    \ (auto i : answer.positions) { assert(i < s.size()); witness.push_back(s[i]);\
    \ }\n        assert(std::is_sorted(answer.positions.begin(), answer.positions.end()));\n\
    \        assert(std::adjacent_find(answer.positions.begin(), answer.positions.end())\
    \ == answer.positions.end());\n        assert(std::equal(witness.begin(), witness.end(),\
    \ witness.rbegin()));\n        const auto score = longest_palindromic_subsequence(s,\
    \ false);\n        assert(score.length == max && score.positions.empty());\n \
    \   }\n    for (std::size_t n = 0; n <= 8; ++n) for (unsigned alph = 1; alph <=\
    \ 4; ++alph) {\n        std::map<std::vector<std::size_t>, std::vector<unsigned>>\
    \ exact;\n        const auto gen = [&](auto&& self, std::vector<unsigned> v) ->\
    \ void {\n            if (v.size() == n) { exact.try_emplace(enumerate_prefix(v),\
    \ v); return; }\n            v.push_back(0);\n            for (unsigned k = 0;\
    \ k < alph; ++k) { v.back() = k; self(self, v); }\n        };\n        gen(gen,\
    \ {});\n        const auto check = [&](auto&& self, std::vector<std::size_t> p)\
    \ -> void {\n            if (p.size() == n) {\n                const auto found\
    \ = exact.find(p);\n                const auto got = reconstruct_prefix_function(p,\
    \ alph);\n                assert(got.has_value() == (found != exact.end()));\n\
    \                if (got) assert(*got == found->second);\n                return;\n\
    \            }\n            p.push_back(0);\n            for (std::size_t i =\
    \ 0; i < p.size(); ++i) { p.back() = i; self(self, p); }\n        };\n       \
    \ check(check, {});\n    }\n    for (int t = 0; t < 300; ++t) {\n        const\
    \ auto s = word(g, g() % 240, g() % 4 + 1);\n        const auto p = enumerate_prefix(s);\n\
    \        const auto out = reconstruct_prefix_function(p);\n        assert(out\
    \ && enumerate_prefix(*out) == p);\n    }\n    assert(!reconstruct_prefix_function(std::vector<std::size_t>{2,\
    \ 0}));\n    assert(!reconstruct_prefix_function(std::vector<std::size_t>{0},\
    \ 0));\n    for (int t = 0; t < 1500; ++t) {\n        const auto s = word(g, g()\
    \ % 26, g() % 4 + 1);\n        const PrefixBorderIndex tree(s);\n        std::vector<std::vector<std::size_t>>\
    \ borders(s.size() + 1);\n        for (std::size_t i = 0; i <= s.size(); ++i)\
    \ {\n            auto& b = borders[i];\n            for (std::size_t len = 0;\
    \ len <= i; ++len)\n                if (s.compare(0, len, s, i - len, len) ==\
    \ 0) b.push_back(len);\n            std::reverse(b.begin(), b.end());\n      \
    \      assert(tree.border_count(i) == b.size());\n            for (std::size_t\
    \ k = 0; k < b.size(); ++k) assert(tree.kth_border(i, k) == b[k]);\n         \
    \   if (i) assert(tree.proper_border(i) == b[1]);\n            std::size_t count\
    \ = 0;\n            for (std::size_t j = 0; j + i <= s.size(); ++j) count += s.compare(0,\
    \ i, s, j, i) == 0;\n            assert(tree.occurrences(i) == count);\n     \
    \   }\n        for (std::size_t i = 0; i <= s.size(); ++i) for (std::size_t j\
    \ = 0; j <= s.size(); ++j) {\n            for (auto k : borders[i]) if (std::find(borders[j].begin(),\
    \ borders[j].end(), k) != borders[j].end()) {\n                assert(tree.common_border(i,\
    \ j) == k);\n                break;\n            }\n        }\n    }\n    for\
    \ (int t = 0; t < 10000; ++t) {\n        const auto s = word(g, g() % 80, 5, t\
    \ % 2 ? 250 : 0), p = word(g, g() % 24, 5, t % 2 ? 250 : 0);\n        const auto\
    \ runs = [&](std::string_view x) {\n            std::vector<TextRun<char>> out;\n\
    \            for (char c : x) {\n                if (g() % 5 == 0) out.push_back({char(100),\
    \ 0});\n                if (!out.empty() && out.back().symbol == c && g() % 2\
    \ == 0) ++out.back().length;\n                else out.push_back({c, 1});\n  \
    \          }\n            return out;\n        };\n        const auto text = runs(s),\
    \ pat = runs(p);\n        std::vector<std::uint64_t> got, expected;\n        for\
    \ (const auto& [l, r] : run_length_occurrences<char>(text, pat))\n           \
    \ for (auto i = l; i <= r; ++i) got.push_back(i);\n        for (std::size_t i\
    \ = 0; i + p.size() <= s.size(); ++i)\n            if (s.compare(i, p.size(),\
    \ p) == 0) expected.push_back(i);\n        assert(got == expected);\n    }\n \
    \   {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const TextRun<int> a[]{{4, max - 3}, {7, 3}}, b[]{{4, 2}, {7, 1}};\n\
    \        const auto result = run_length_occurrences<int>(a, b);\n        assert(result.size()\
    \ == 1 && result[0].first == max - 5 && result[0].second == max - 5);\n      \
    \  const auto empty = run_length_occurrences<int>(a, {});\n        assert(empty.size()\
    \ == 1 && empty[0].first == 0 && empty[0].second == max);\n        const TextRun<int>\
    \ overflow[]{{4, max}, {4, 1}};\n        bool bad = false;\n        try { (void)run_length_occurrences<int>(overflow,\
    \ b); }\n        catch (const std::length_error&) { bad = true; }\n        assert(bad);\n\
    \    }\n    {\n        const std::string s(500000, 'a');\n        const PrefixBorderIndex\
    \ index(s);\n        assert(index.occurrences(2) == 499999 && index.common_border(400000,\
    \ 499999) == 400000);\n        std::vector<TextRun<int>> t(100000), p(3000);\n\
    \        for (std::size_t i = 0; i < t.size(); ++i) t[i] = {int(i & 1), 5};\n\
    \        std::copy_n(t.begin(), p.size(), p.begin());\n        assert(run_length_occurrences<int>(t,\
    \ p).size() == 48501);\n    }\n}\n"
  dependsOn:
  - daily/string/DamerauLevenshtein.hpp
  - daily/string/LongestPalindromicSubsequence.hpp
  - daily/string/PrefixBorderIndex.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/PrefixFunctionReconstruction.hpp
  - daily/string/RunLengthPatternMatching.hpp
  isVerificationFile: false
  path: tests/daily_text_structure.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_structure.cpp
layout: document
redirect_from:
- /library/tests/daily_text_structure.cpp
- /library/tests/daily_text_structure.cpp.html
title: tests/daily_text_structure.cpp
---
