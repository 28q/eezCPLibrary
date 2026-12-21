---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod
    links:
    - https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod\"\
    \n\n#line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n  \
    \  using U = std::uint32_t;\n    using W = std::uint64_t;\n\n    U p_;\n    static\
    \ bool is_prime(U p) {\n        if (p < 2) return false;\n        for (U d = 2;\
    \ d <= p / d; ++d) if (p % d == 0) return false;\n        return true;\n    }\n\
    \n    U mul(U a, U b) const { return W(a) * b % p_; }\n    U power(U a, U e) const\
    \ {\n        U r = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r\
    \ = mul(r, a);\n        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\
    \npublic:\n    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p)\
    \ || n >= p) throw std::invalid_argument(\"need prime p and limit below p\");\n\
    \        if (n >= fact_.max_size()) throw std::length_error(\"factorial table\
    \ too large\");\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp\"\
    \n#include <algorithm>\n#line 6 \"verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp\"\
    \n#include <iostream>\n#include <utility>\n#line 9 \"verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    std::uint32_t p;\n    if (!(std::cin >> t >> p)) return 0;\n\
    \    std::vector<std::pair<std::uint32_t, std::uint32_t>> q(t);\n    std::uint32_t\
    \ max_n = 0;\n    for (auto& [n, k] : q) {\n        std::cin >> n >> k;\n    \
    \    max_n = std::max(max_n, n);\n    }\n    const eez::daily::PrimeCombinatorics\
    \ c(p, max_n);\n    for (auto [n, k] : q) std::cout << c.choose(n, k) << '\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod\"\
    \n\n#include \"../../daily/math/PrimeCombinatorics.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <iostream>\n#include <utility>\n#include <vector>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    std::uint32_t p;\n    if (!(std::cin >> t >> p)) return 0;\n\
    \    std::vector<std::pair<std::uint32_t, std::uint32_t>> q(t);\n    std::uint32_t\
    \ max_n = 0;\n    for (auto& [n, k] : q) {\n        std::cin >> n >> k;\n    \
    \    max_n = std::max(max_n, n);\n    }\n    const eez::daily::PrimeCombinatorics\
    \ c(p, max_n);\n    for (auto [n, k] : q) std::cout << c.choose(n, k) << '\\n';\n\
    }\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp.html
title: verify/verify-yosupo-math/yosupo-binomial-coefficient-prime-mod.test.cpp
---
