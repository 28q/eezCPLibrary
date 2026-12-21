---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerPartitions.hpp
    title: "\u6574\u6570\u5206\u5272\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/partition_function
    links:
    - https://judge.yosupo.jp/problem/partition_function
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/partition_function\"\n#line\
    \ 2 \"daily/math/IntegerPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Result[s] is the number of partitions\
    \ of s with each part <= max_part.\ntemplate<class T>\nstd::vector<T> integer_partitions(std::size_t\
    \ n, std::size_t max_part,\n                                  const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"partition table size overflows\");\n    std::vector<T> p(n+1,\
    \ zero);\n    p[0] = one;\n    for (std::size_t part=1; part<=std::min(n, max_part);\
    \ ++part)\n        for (std::size_t s=part; s<=n; ++s)\n            p[s] = p[s]+p[s-part];\n\
    \    return p;\n}\n\n// Result[s] is the unrestricted partition count p(s), using\
    \ Euler's\n// pentagonal recurrence. Unlike the bounded version, requires subtraction.\n\
    template<class T>\nstd::vector<T> partition_numbers(std::size_t n, const T& zero,\
    \ const T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"partition table size overflows\");\n    std::vector<T>\
    \ p(n+1, zero);\n    p[0] = one;\n    std::vector<std::size_t> offsets;\n    for\
    \ (std::size_t k=1, x=1; x<=n; ++k) {\n        offsets.push_back(x);\n       \
    \ if (k<=n-x) offsets.push_back(x+k);\n        if (k>(n-x)/3 || 3*k==n-x) break;\n\
    \        x+=3*k+1;\n    }\n    for (std::size_t s=1; s<=n; ++s) {\n        T value=zero;\n\
    \        for (std::size_t i=0; i<offsets.size() && offsets[i]<=s; ++i) {\n   \
    \         if (i%4<2) value=value+p[s-offsets[i]];\n            else value=value-p[s-offsets[i]];\n\
    \        }\n        p[s]=value;\n    }\n    return p;\n}\n\n// Result[k] is the\
    \ number of partitions of n with exactly k positive parts.\ntemplate<class T>\n\
    std::vector<T> integer_partitions_by_count(std::size_t n, std::size_t max_count,\n\
    \                                          const T& zero, const T& one) {\n  \
    \  if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    partition table size overflows\");\n    const std::size_t kmax = std::min(n, max_count);\n\
    \    std::vector<T> result(kmax+1, zero), p(n+1, zero);\n    p[0] = one;\n   \
    \ result[0] = p[n];\n    // Removing one from each of k positive parts leaves\
    \ a partition of n-k\n    // with at most k parts. Conjugation exchanges part\
    \ count and largest part.\n    for (std::size_t k=1; k<=kmax; ++k) {\n       \
    \ for (std::size_t s=k; s<=n-k; ++s) p[s] = p[s]+p[s-k];\n        result[k] =\
    \ p[n-k];\n    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if (!(std::cin >> n)) return\
    \ 0;\n    using M = eez::daily::ModInt<998244353>;\n    auto p = eez::daily::partition_numbers(n,M{0},M{1});\n\
    \    for (std::size_t i=0; i<=n; ++i) std::cout << (i ? \" \" : \"\") << p[i];\n\
    \    std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/partition_function\"\n\
    #include \"../../daily/math/IntegerPartitions.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if (!(std::cin >> n)) return\
    \ 0;\n    using M = eez::daily::ModInt<998244353>;\n    auto p = eez::daily::partition_numbers(n,M{0},M{1});\n\
    \    for (std::size_t i=0; i<=n; ++i) std::cout << (i ? \" \" : \"\") << p[i];\n\
    \    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/math/IntegerPartitions.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
---
