---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/RencontresNumbers.hpp
    title: "\u5B8C\u5168\u9806\u5217\u3068\u4E0D\u52D5\u70B9\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/montmort_number_mod
    links:
    - https://judge.yosupo.jp/problem/montmort_number_mod
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-montmort-number.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/montmort_number_mod\"\n#line\
    \ 2 \"daily/math/RencontresNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RencontresNumbers.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// T only needs addition, multiplication and a constructor\
    \ from size_t.\ntemplate<class T>\nstd::vector<T> derangement_numbers(std::size_t\
    \ n) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    derangement table too large\");\n    std::vector<T> d(n + 1, T{0});\n    d[0]\
    \ = T{1};\n    for (std::size_t i = 2; i <= n; ++i)\n        d[i] = static_cast<T>(i\
    \ - 1) * (d[i - 1] + d[i - 2]);\n    return d;\n}\n\n// Pascal update in one row;\
    \ works without factorial division over arbitrary rings.\ntemplate<class T>\n\
    std::vector<T> rencontres_numbers(std::size_t n) {\n    const auto d = derangement_numbers<T>(n);\n\
    \    std::vector<T> ans(n + 1, T{0});\n    ans[0] = T{1};\n    for (std::size_t\
    \ i = 1; i <= n; ++i)\n        for (auto j = i; j != 0; --j) ans[j] = ans[j] +\
    \ ans[j - 1];\n    for (std::size_t k = 0; k <= n; ++k) ans[k] = ans[k] * d[n\
    \ - k];\n    return ans;\n}\n}  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-montmort-number.test.cpp\"\
    \n\n#line 5 \"verify/verify-yosupo-math/yosupo-montmort-number.test.cpp\"\n#include\
    \ <cstdint>\n#include <iostream>\n\nstruct Residue {\n    static inline std::uint64_t\
    \ mod = 1;\n    std::uint32_t value;\n    explicit Residue(std::size_t x) : value(static_cast<std::uint32_t>(x\
    \ % mod)) {}\n    friend Residue operator+(Residue a, Residue b) {\n        a.value\
    \ = static_cast<std::uint32_t>((std::uint64_t{a.value} + b.value) % mod);\n  \
    \      return a;\n    }\n    friend Residue operator*(Residue a, Residue b) {\n\
    \        a.value = static_cast<std::uint32_t>((std::uint64_t{a.value} * b.value)\
    \ % mod);\n        return a;\n    }\n};\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if (!(std::cin >> n >> Residue::mod))\
    \ return 0;\n    const auto d = eez::daily::derangement_numbers<Residue>(n);\n\
    \    for (std::size_t i = 1; i <= n; ++i) {\n        if (i != 1) std::cout <<\
    \ ' ';\n        std::cout << d[i].value;\n    }\n    std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/montmort_number_mod\"\n\
    #include \"../../daily/math/RencontresNumbers.hpp\"\n\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <iostream>\n\nstruct Residue {\n    static inline std::uint64_t\
    \ mod = 1;\n    std::uint32_t value;\n    explicit Residue(std::size_t x) : value(static_cast<std::uint32_t>(x\
    \ % mod)) {}\n    friend Residue operator+(Residue a, Residue b) {\n        a.value\
    \ = static_cast<std::uint32_t>((std::uint64_t{a.value} + b.value) % mod);\n  \
    \      return a;\n    }\n    friend Residue operator*(Residue a, Residue b) {\n\
    \        a.value = static_cast<std::uint32_t>((std::uint64_t{a.value} * b.value)\
    \ % mod);\n        return a;\n    }\n};\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if (!(std::cin >> n >> Residue::mod))\
    \ return 0;\n    const auto d = eez::daily::derangement_numbers<Residue>(n);\n\
    \    for (std::size_t i = 1; i <= n; ++i) {\n        if (i != 1) std::cout <<\
    \ ' ';\n        std::cout << d[i].value;\n    }\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/math/RencontresNumbers.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-montmort-number.test.cpp.html
title: verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
---
