---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OneIntervalRearrangement.hpp
    title: "1 \u533A\u9593\u306E\u53CD\u8EE2\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u3067\
      \ 2 \u5217\u3092\u4E00\u81F4\u3055\u305B\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OneIntervalRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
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
    #line 6 \"daily/algorithm/OneIntervalRearrangement.hpp\"\n#include <optional>\n\
    #include <stdexcept>\n#line 10 \"daily/algorithm/OneIntervalRearrangement.hpp\"\
    \n\nnamespace eez::daily {\n\n// Shortest half-open interval whose reversal changes\
    \ p into q; [0,0) for equality.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>> one_reversal(const P& p, const Q& q) {\n    const std::size_t\
    \ n = p.size();\n    if (n != q.size()) return std::nullopt;\n    std::size_t\
    \ l = 0, r = n;\n    while (l < n && p[l] == q[l]) ++l;\n    if (l == n) return\
    \ std::pair{std::size_t{0}, std::size_t{0}};\n    while (p[r - 1] == q[r - 1])\
    \ --r; // l is known to differ.\n    for (std::size_t i = l, j = r; i < r; ++i)\n\
    \        if (!(p[i] == q[--j])) return std::nullopt;\n    return std::pair{l,\
    \ r};\n}\n\n// Leftmost witnessing interval of exactly k positions, including\
    \ no-change reversals.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\none_reversal_of_length(const P& p, const Q& q, std::size_t k)\
    \ {\n    const std::size_t n = p.size();\n    if (k > n) return std::nullopt;\n\
    \    const auto core = one_reversal(p, q);\n    if (!core) return std::nullopt;\n\
    \    auto [l, r] = *core;\n    if (l == r) {\n        if (k <= 1) return std::pair{std::size_t{0},\
    \ k};\n        const Manacher pal(p);\n        for (std::size_t a = 0; a <= n\
    \ - k; ++a)\n            if (pal.is_palindrome(a, a + k)) return std::pair{a,\
    \ a + k};\n        return std::nullopt;\n    }\n    const auto len = r - l;\n\
    \    if (k < len || (k - len) % 2) return std::nullopt;\n    const auto extra\
    \ = (k - len) / 2;\n    if (extra > l || extra > n - r) return std::nullopt;\n\
    \    for (std::size_t i = 0; i < extra; ++i)\n        if (!(p[l - i - 1] == q[r\
    \ + i])) return std::nullopt;\n    return std::pair{l - extra, r + extra};\n}\n\
    \nnamespace one_interval_detail {\ntemplate<class Seq> struct Slice {\n    const\
    \ Seq& s;\n    std::size_t start, length;\n    std::size_t size() const { return\
    \ length; }\n    decltype(auto) operator[](std::size_t i) const { return s[start\
    \ + i]; }\n};\n} // namespace one_interval_detail\n\n// All normalized left shifts\
    \ of the specified [l,r) turning the entire p into q.\n// Empty interval: {0}\
    \ for equality. Invalid interval on p: std::out_of_range.\ntemplate<class P, class\
    \ Q>\nstd::vector<std::size_t> interval_rotation_shifts(\n        const P& p,\
    \ const Q& q, std::size_t l, std::size_t r) {\n    const std::size_t n = p.size();\n\
    \    if (l > r || r > n) throw std::out_of_range(\"interval_rotation_shifts: invalid\
    \ interval\");\n    if (n != q.size()) return {};\n    for (std::size_t i = 0;\
    \ i < l; ++i) if (!(p[i] == q[i])) return {};\n    for (std::size_t i = r; i <\
    \ n; ++i) if (!(p[i] == q[i])) return {};\n    const auto m = r - l;\n    if (!m)\
    \ return {0};\n    const one_interval_detail::Slice<Q> pattern{q, l, m};\n   \
    \ const auto pi = prefix_function(pattern);\n    std::size_t k = 0;\n    auto\
    \ found = [&](std::size_t i) {\n        while (k && !(p[l + i] == pattern[k]))\
    \ k = pi[k - 1];\n        if (p[l + i] == pattern[k]) ++k;\n        if (k != m)\
    \ return false;\n        k = pi[m - 1];\n        return true;\n    };\n    std::vector<std::size_t>\
    \ shifts;\n    // Stream a full lap plus its first m-1 symbols. No doubled array\
    \ or 2*m counter.\n    for (std::size_t i = 0; i < m; ++i) if (found(i)) shifts.push_back(0);\n\
    \    for (std::size_t i = 0; i < m - 1; ++i) if (found(i)) shifts.push_back(i\
    \ + 1);\n    return shifts;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_one_interval_rearrangement.cpp\"\
    \n#include <array>\n#line 6 \"tests/daily_one_interval_rearrangement.cpp\"\n#include\
    \ <iostream>\n#line 9 \"tests/daily_one_interval_rearrangement.cpp\"\n#include\
    \ <string>\n#line 11 \"tests/daily_one_interval_rearrangement.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing Indices = std::pair<std::size_t, std::size_t>;\nusing Opt\
    \ = std::optional<Indices>;\n\nstatic std::vector<int> word(int x, int n, int\
    \ base) {\n    std::vector<int> a(n);\n    for (int& v : a) { v = x % base; x\
    \ /= base; }\n    return a;\n}\n\nstatic std::size_t pairs = 0, intervals = 0;\n\
    static void check(const std::vector<int>& p, const std::vector<int>& q) {\n  \
    \  const auto n = p.size();\n    Opt shortest;\n    std::vector<Opt> fixed(n +\
    \ 1);\n    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <= n;\
    \ ++r) {\n        const auto m = r - l;\n        auto c = p;\n        std::reverse(c.begin()\
    \ + l, c.begin() + r);\n        if (c == q) {\n            if (!fixed[m]) fixed[m]\
    \ = Indices{l, r};\n            if (!shortest || m < shortest->second - shortest->first)\
    \ shortest = Indices{l, r};\n        }\n        std::vector<std::size_t> shifts;\n\
    \        for (std::size_t s = 0; s < std::max<std::size_t>(1, m); ++s) {\n   \
    \         c = p;\n            std::rotate(c.begin() + l, c.begin() + l + s, c.begin()\
    \ + r);\n            if (c == q) shifts.push_back(s);\n        }\n        assert(interval_rotation_shifts(p,\
    \ q, l, r) == shifts);\n        ++intervals;\n    }\n    assert(one_reversal(p,\
    \ q) == shortest);\n    for (std::size_t k = 0; k <= n; ++k) assert(one_reversal_of_length(p,\
    \ q, k) == fixed[k]);\n    ++pairs;\n}\n\nstruct Counted {\n    int v;\n    static\
    \ inline std::size_t comparisons = 0;\n    bool operator==(const Counted& other)\
    \ const { ++comparisons; return v == other.v; }\n};\n\nint main() {\n    for (int\
    \ n = 0, num = 1; n <= 5; ++n, num *= 3)\n        for (int a = 0; a < num; ++a)\
    \ for (int b = 0; b < num; ++b)\n            check(word(a, n, 3), word(b, n, 3));\n\
    \n    const std::vector<int> p{1, 2, 2, 3}, short_q{1, 2};\n    assert(!one_reversal(p,short_q));\n\
    \    assert(!one_reversal_of_length(p,short_q,0));\n    assert(!one_reversal_of_length(short_q,short_q,3));\n\
    \    assert(interval_rotation_shifts(p,short_q,1,3).empty());\n    for (const\
    \ auto& [l,r] : {Indices{1,0},Indices{2,5},Indices{8,8}}) {\n        bool threw\
    \ = false;\n        try { (void)interval_rotation_shifts(p,short_q,l,r); }\n \
    \       catch (const std::out_of_range&) { threw = true; }\n        assert(threw);\n\
    \    }\n    const std::array<char,5> a{'z','a','b','a','z'};\n    const std::string\
    \ q = \"zbaaz\";\n    assert(interval_rotation_shifts(a,q,1,4) == std::vector<std::size_t>{1});\n\
    \    assert((one_reversal_of_length(a,a,3) == Opt{Indices{1,4}}));\n    const\
    \ std::vector<bool> bits{false,true,false,true}, swapped{true,false,true,false};\n\
    \    assert((interval_rotation_shifts(bits,swapped,0,4) == std::vector<std::size_t>{1,3}));\n\
    \n    const std::size_t n = 200000;\n    std::vector<Counted> x(n, Counted{1});\
    \ x.back().v = 0;\n    auto y = x;\n    std::rotate(y.begin(), y.begin() + 54321,\
    \ y.end());\n    assert(interval_rotation_shifts(x,y,0,n) == std::vector<std::size_t>{54321});\n\
    \    assert(Counted::comparisons < 20 * n);\n    Counted::comparisons = 0;\n \
    \   assert(!one_reversal_of_length(x,x,n));\n    assert(Counted::comparisons <\
    \ 20 * n);\n    std::cout << pairs << \" exhaustive pairs; \" << intervals <<\
    \ \" rotation intervals\\n\";\n}\n"
  code: "#include \"../daily/algorithm/OneIntervalRearrangement.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <iostream>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing Indices = std::pair<std::size_t, std::size_t>;\n\
    using Opt = std::optional<Indices>;\n\nstatic std::vector<int> word(int x, int\
    \ n, int base) {\n    std::vector<int> a(n);\n    for (int& v : a) { v = x % base;\
    \ x /= base; }\n    return a;\n}\n\nstatic std::size_t pairs = 0, intervals =\
    \ 0;\nstatic void check(const std::vector<int>& p, const std::vector<int>& q)\
    \ {\n    const auto n = p.size();\n    Opt shortest;\n    std::vector<Opt> fixed(n\
    \ + 1);\n    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <=\
    \ n; ++r) {\n        const auto m = r - l;\n        auto c = p;\n        std::reverse(c.begin()\
    \ + l, c.begin() + r);\n        if (c == q) {\n            if (!fixed[m]) fixed[m]\
    \ = Indices{l, r};\n            if (!shortest || m < shortest->second - shortest->first)\
    \ shortest = Indices{l, r};\n        }\n        std::vector<std::size_t> shifts;\n\
    \        for (std::size_t s = 0; s < std::max<std::size_t>(1, m); ++s) {\n   \
    \         c = p;\n            std::rotate(c.begin() + l, c.begin() + l + s, c.begin()\
    \ + r);\n            if (c == q) shifts.push_back(s);\n        }\n        assert(interval_rotation_shifts(p,\
    \ q, l, r) == shifts);\n        ++intervals;\n    }\n    assert(one_reversal(p,\
    \ q) == shortest);\n    for (std::size_t k = 0; k <= n; ++k) assert(one_reversal_of_length(p,\
    \ q, k) == fixed[k]);\n    ++pairs;\n}\n\nstruct Counted {\n    int v;\n    static\
    \ inline std::size_t comparisons = 0;\n    bool operator==(const Counted& other)\
    \ const { ++comparisons; return v == other.v; }\n};\n\nint main() {\n    for (int\
    \ n = 0, num = 1; n <= 5; ++n, num *= 3)\n        for (int a = 0; a < num; ++a)\
    \ for (int b = 0; b < num; ++b)\n            check(word(a, n, 3), word(b, n, 3));\n\
    \n    const std::vector<int> p{1, 2, 2, 3}, short_q{1, 2};\n    assert(!one_reversal(p,short_q));\n\
    \    assert(!one_reversal_of_length(p,short_q,0));\n    assert(!one_reversal_of_length(short_q,short_q,3));\n\
    \    assert(interval_rotation_shifts(p,short_q,1,3).empty());\n    for (const\
    \ auto& [l,r] : {Indices{1,0},Indices{2,5},Indices{8,8}}) {\n        bool threw\
    \ = false;\n        try { (void)interval_rotation_shifts(p,short_q,l,r); }\n \
    \       catch (const std::out_of_range&) { threw = true; }\n        assert(threw);\n\
    \    }\n    const std::array<char,5> a{'z','a','b','a','z'};\n    const std::string\
    \ q = \"zbaaz\";\n    assert(interval_rotation_shifts(a,q,1,4) == std::vector<std::size_t>{1});\n\
    \    assert((one_reversal_of_length(a,a,3) == Opt{Indices{1,4}}));\n    const\
    \ std::vector<bool> bits{false,true,false,true}, swapped{true,false,true,false};\n\
    \    assert((interval_rotation_shifts(bits,swapped,0,4) == std::vector<std::size_t>{1,3}));\n\
    \n    const std::size_t n = 200000;\n    std::vector<Counted> x(n, Counted{1});\
    \ x.back().v = 0;\n    auto y = x;\n    std::rotate(y.begin(), y.begin() + 54321,\
    \ y.end());\n    assert(interval_rotation_shifts(x,y,0,n) == std::vector<std::size_t>{54321});\n\
    \    assert(Counted::comparisons < 20 * n);\n    Counted::comparisons = 0;\n \
    \   assert(!one_reversal_of_length(x,x,n));\n    assert(Counted::comparisons <\
    \ 20 * n);\n    std::cout << pairs << \" exhaustive pairs; \" << intervals <<\
    \ \" rotation intervals\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/OneIntervalRearrangement.hpp
  - daily/string/Manacher.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/daily_one_interval_rearrangement.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:29:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_one_interval_rearrangement.cpp
layout: document
redirect_from:
- /library/tests/daily_one_interval_rearrangement.cpp
- /library/tests/daily_one_interval_rearrangement.cpp.html
title: tests/daily_one_interval_rearrangement.cpp
---
