---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BoundedCompositionCounts.hpp
    title: "\u4E0A\u4E0B\u9650\u4ED8\u304D\u6574\u6570\u5217\u306E\u548C\u3054\u3068\
      \u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/dp/tasks/dp_m
  bundledCode: "#line 1 \"verify/custom/atcoder-dp-m.cpp\"\n// Local sample verifier\
    \ for https://atcoder.jp/contests/dp/tasks/dp_m\n#line 2 \"daily/math/BoundedCompositionCounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient s is the number of tuples with sum s and lower[i]<=x[i]<=upper[i].\n\
    template<class T>\nstd::vector<T> bounded_composition_counts(\n    std::span<const\
    \ std::pair<std::size_t,std::size_t>> ranges,std::size_t max_sum) {\n    if(max_sum==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"composition table too long\");\n    std::size_t base=0;\n\
    \    bool empty=false;\n    for(const auto& [l,r]:ranges) {\n        if(l>r) throw\
    \ std::invalid_argument(\"reversed composition range\");\n        if(!empty &&\
    \ l>max_sum-base) empty=true;\n        if(!empty) base+=l;\n    }\n    std::vector<T>\
    \ answer(max_sum+1,T{0});\n    if(empty) return answer;\n    const auto cap=max_sum-base;\n\
    \    std::vector<T> a(cap+1,T{0}),b(cap+1,T{0});\n    a[0]=T{1};\n    auto hi=std::size_t{0};\n\
    \    for(const auto& [l,r]:ranges) {\n        const auto width=std::min(r-l,cap-hi),next=hi+width;\n\
    \        const auto limit=std::min(r-l,cap);\n        T sum{0};\n        for(std::size_t\
    \ s=0;s<=next;++s) {\n            if(s<=hi) sum=sum+a[s];\n            if(s>limit\
    \ && s-limit-1<=hi) sum=sum-a[s-limit-1];\n            b[s]=sum;\n        }\n\
    \        a.swap(b);\n        hi=next;\n    }\n    for(std::size_t s=0;s<=hi;++s)\
    \ answer[base+s]=std::move(a[s]);\n    return answer;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 5 \"verify/custom/atcoder-dp-m.cpp\"\
    \n#include <iostream>\n#line 8 \"verify/custom/atcoder-dp-m.cpp\"\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n,s;\n    if(!(std::cin>>n>>s)) return 0;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ bounds(n);\n    for(auto& x:bounds) std::cin>>x.second;\n    using F=eez::daily::ModInt<1000000007>;\n\
    \    std::cout<<eez::daily::bounded_composition_counts<F>(bounds,s)[s]<<'\\n';\n\
    }\n"
  code: "// Local sample verifier for https://atcoder.jp/contests/dp/tasks/dp_m\n\
    #include \"../../daily/math/BoundedCompositionCounts.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n#include <utility>\n#include <vector>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,s;\n    if(!(std::cin>>n>>s)) return 0;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ bounds(n);\n    for(auto& x:bounds) std::cin>>x.second;\n    using F=eez::daily::ModInt<1000000007>;\n\
    \    std::cout<<eez::daily::bounded_composition_counts<F>(bounds,s)[s]<<'\\n';\n\
    }\n"
  dependsOn:
  - daily/math/BoundedCompositionCounts.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: verify/custom/atcoder-dp-m.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/atcoder-dp-m.cpp
layout: document
redirect_from:
- /library/verify/custom/atcoder-dp-m.cpp
- /library/verify/custom/atcoder-dp-m.cpp.html
title: verify/custom/atcoder-dp-m.cpp
---
