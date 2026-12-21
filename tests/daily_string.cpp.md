---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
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
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #line 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 7 \"tests/daily_string.cpp\"\n#include <string>\n\
    #include <string_view>\n#line 11 \"tests/daily_string.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing namespace std::literals;\n\ntemplate<class Seq>\nbool pal(const\
    \ Seq& s, std::size_t l, std::size_t r) {\n    for (std::size_t k = 0; k < (r\
    \ - l) / 2; ++k)\n        if (!(s[l + k] == s[r - 1 - k])) return false;\n   \
    \ return true;\n}\n\ntemplate<class Seq>\nvoid compare(const Seq& s) {\n    const\
    \ std::size_t n = s.size();\n    const auto pi = prefix_function(s), z = z_algorithm(s);\n\
    \    const Manacher m(s);\n    assert(pi.size() == n && z.size() == n && m.odd().size()\
    \ == n && m.even().size() == n);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        std::size_t want_pi = 0, want_z = 0, want_even = 0, want_odd = 0;\n \
    \       for (std::size_t k = 1; k <= i; ++k) {\n            bool same = true;\n\
    \            for (std::size_t j = 0; j < k; ++j) same &= s[j] == s[i + 1 - k +\
    \ j];\n            if (same) want_pi = k;\n        }\n        while (i + want_z\
    \ < n && s[want_z] == s[i + want_z]) ++want_z;\n        for (std::size_t k = 1;\
    \ k <= i && i + k <= n; ++k)\n            if (pal(s, i - k, i + k)) want_even\
    \ = k;\n        for (std::size_t k = 1; k <= i + 1 && i + k <= n; ++k)\n     \
    \       if (pal(s, i + 1 - k, i + k)) want_odd = k;\n        assert(pi[i] == want_pi\
    \ && z[i] == want_z);\n        assert(m.odd()[i] == want_odd && m.even()[i] ==\
    \ want_even);\n    }\n    std::pair<std::size_t, std::size_t> longest{0, 0};\n\
    \    for (std::size_t l = 0; l <= n; ++l) {\n        for (std::size_t r = l; r\
    \ <= n; ++r) {\n            const bool want = pal(s, l, r);\n            assert(m.is_palindrome(l,\
    \ r) == want);\n            if (want && r - l > longest.second - longest.first)\
    \ longest = {l, r};\n        }\n    }\n    assert(m.longest() == longest);\n}\n\
    \nint main() {\n    for (std::size_t n = 0, total = 1; n <= 8; ++n, total *= 3)\
    \ {\n        for (std::size_t x = 0; x < total; ++x) {\n            std::vector<int>\
    \ a(n);\n            std::size_t t = x;\n            for (auto& v : a) { v = 100\
    \ * static_cast<int>(t % 3) - 100; t /= 3; }\n            compare(a);\n      \
    \  }\n    }\n    std::vector<std::string> binary;\n    for (std::size_t n = 0;\
    \ n <= 7; ++n) {\n        for (std::size_t x = 0; x < (1U << n); ++x) {\n    \
    \        std::string s(n, 'a');\n            for (std::size_t i = 0; i < n; ++i)\
    \ if ((x >> i) & 1) s[i] = 'b';\n            binary.push_back(s);\n        }\n\
    \    }\n    for (const auto& text : binary) {\n        for (const auto& pattern\
    \ : binary) {\n            std::vector<std::size_t> expected;\n            for\
    \ (std::size_t i = 0; i + pattern.size() <= text.size(); ++i)\n              \
    \  if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);\n\
    \            assert(kmp_occurrences(text, std::string_view(pattern)) == expected);\n\
    \        }\n    }\n    const std::vector<char> bytes{'x', '\\0', 'x', '\\0', 'x'};\n\
    \    compare(bytes);\n    assert((kmp_occurrences(bytes, \"x\\0x\"sv) == std::vector<std::size_t>{0,\
    \ 2}));\n    assert((Manacher(\"abab\"sv).longest() == std::pair<std::size_t,\
    \ std::size_t>{0, 3}));\n    constexpr std::size_t n = 500000;\n    const std::string\
    \ same(n, 'a');\n    const auto pi = prefix_function(same), z = z_algorithm(same);\n\
    \    const Manacher m(same);\n    for (std::size_t i = 0; i < n; ++i) {\n    \
    \    assert(pi[i] == i && z[i] == n - i);\n        assert(m.odd()[i] == std::min(i\
    \ + 1, n - i));\n        assert(m.even()[i] == std::min(i, n - i));\n    }\n \
    \   const auto hits = kmp_occurrences(same, std::string(n / 2, 'a'));\n    assert(hits.size()\
    \ == n / 2 + 1);\n    for (std::size_t i = 0; i < hits.size(); ++i) assert(hits[i]\
    \ == i);\n}\n"
  code: "#include \"../daily/string/Manacher.hpp\"\n#include \"../daily/string/PrefixFunction.hpp\"\
    \n#include \"../daily/string/ZAlgorithm.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <string>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing namespace\
    \ std::literals;\n\ntemplate<class Seq>\nbool pal(const Seq& s, std::size_t l,\
    \ std::size_t r) {\n    for (std::size_t k = 0; k < (r - l) / 2; ++k)\n      \
    \  if (!(s[l + k] == s[r - 1 - k])) return false;\n    return true;\n}\n\ntemplate<class\
    \ Seq>\nvoid compare(const Seq& s) {\n    const std::size_t n = s.size();\n  \
    \  const auto pi = prefix_function(s), z = z_algorithm(s);\n    const Manacher\
    \ m(s);\n    assert(pi.size() == n && z.size() == n && m.odd().size() == n &&\
    \ m.even().size() == n);\n    for (std::size_t i = 0; i < n; ++i) {\n        std::size_t\
    \ want_pi = 0, want_z = 0, want_even = 0, want_odd = 0;\n        for (std::size_t\
    \ k = 1; k <= i; ++k) {\n            bool same = true;\n            for (std::size_t\
    \ j = 0; j < k; ++j) same &= s[j] == s[i + 1 - k + j];\n            if (same)\
    \ want_pi = k;\n        }\n        while (i + want_z < n && s[want_z] == s[i +\
    \ want_z]) ++want_z;\n        for (std::size_t k = 1; k <= i && i + k <= n; ++k)\n\
    \            if (pal(s, i - k, i + k)) want_even = k;\n        for (std::size_t\
    \ k = 1; k <= i + 1 && i + k <= n; ++k)\n            if (pal(s, i + 1 - k, i +\
    \ k)) want_odd = k;\n        assert(pi[i] == want_pi && z[i] == want_z);\n   \
    \     assert(m.odd()[i] == want_odd && m.even()[i] == want_even);\n    }\n   \
    \ std::pair<std::size_t, std::size_t> longest{0, 0};\n    for (std::size_t l =\
    \ 0; l <= n; ++l) {\n        for (std::size_t r = l; r <= n; ++r) {\n        \
    \    const bool want = pal(s, l, r);\n            assert(m.is_palindrome(l, r)\
    \ == want);\n            if (want && r - l > longest.second - longest.first) longest\
    \ = {l, r};\n        }\n    }\n    assert(m.longest() == longest);\n}\n\nint main()\
    \ {\n    for (std::size_t n = 0, total = 1; n <= 8; ++n, total *= 3) {\n     \
    \   for (std::size_t x = 0; x < total; ++x) {\n            std::vector<int> a(n);\n\
    \            std::size_t t = x;\n            for (auto& v : a) { v = 100 * static_cast<int>(t\
    \ % 3) - 100; t /= 3; }\n            compare(a);\n        }\n    }\n    std::vector<std::string>\
    \ binary;\n    for (std::size_t n = 0; n <= 7; ++n) {\n        for (std::size_t\
    \ x = 0; x < (1U << n); ++x) {\n            std::string s(n, 'a');\n         \
    \   for (std::size_t i = 0; i < n; ++i) if ((x >> i) & 1) s[i] = 'b';\n      \
    \      binary.push_back(s);\n        }\n    }\n    for (const auto& text : binary)\
    \ {\n        for (const auto& pattern : binary) {\n            std::vector<std::size_t>\
    \ expected;\n            for (std::size_t i = 0; i + pattern.size() <= text.size();\
    \ ++i)\n                if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);\n\
    \            assert(kmp_occurrences(text, std::string_view(pattern)) == expected);\n\
    \        }\n    }\n    const std::vector<char> bytes{'x', '\\0', 'x', '\\0', 'x'};\n\
    \    compare(bytes);\n    assert((kmp_occurrences(bytes, \"x\\0x\"sv) == std::vector<std::size_t>{0,\
    \ 2}));\n    assert((Manacher(\"abab\"sv).longest() == std::pair<std::size_t,\
    \ std::size_t>{0, 3}));\n    constexpr std::size_t n = 500000;\n    const std::string\
    \ same(n, 'a');\n    const auto pi = prefix_function(same), z = z_algorithm(same);\n\
    \    const Manacher m(same);\n    for (std::size_t i = 0; i < n; ++i) {\n    \
    \    assert(pi[i] == i && z[i] == n - i);\n        assert(m.odd()[i] == std::min(i\
    \ + 1, n - i));\n        assert(m.even()[i] == std::min(i, n - i));\n    }\n \
    \   const auto hits = kmp_occurrences(same, std::string(n / 2, 'a'));\n    assert(hits.size()\
    \ == n / 2 + 1);\n    for (std::size_t i = 0; i < hits.size(); ++i) assert(hits[i]\
    \ == i);\n}\n"
  dependsOn:
  - daily/string/Manacher.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/daily_string.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_string.cpp
layout: document
redirect_from:
- /library/tests/daily_string.cpp
- /library/tests/daily_string.cpp.html
title: tests/daily_string.cpp
---
