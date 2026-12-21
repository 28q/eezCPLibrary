---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/ArithmeticSubsequenceCounts.hpp
    title: "\u9577\u3055\u3054\u3068\u306E\u7B49\u5DEE\u90E8\u5206\u5217\u6570"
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
    - https://atcoder.jp/contests/abc362/tasks/abc362_e
  bundledCode: "#line 1 \"verify/custom/atcoder-abc362-e.cpp\"\n// Local sample verifier\
    \ for https://atcoder.jp/contests/abc362/tasks/abc362_e\n#line 2 \"daily/dp/ArithmeticSubsequenceCounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Entries are counts by length; subsequences at different\
    \ positions are distinct.\ntemplate<class T>\nstd::vector<T> arithmetic_subsequence_counts(std::span<const\
    \ std::int64_t> values) {\n    using I=std::size_t;\n    struct Edge { bool negative;std::uint64_t\
    \ magnitude;I to,from; };\n    const auto n=values.size();\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"arithmetic sequence too long\");\n    std::vector<T>\
    \ out(n+1,T{0});\n    out[0]=T{1};\n    if(!n) return out;\n    std::vector<Edge>\
    \ edges;\n    for(I i=0;i<n;++i) {\n        out[1]=out[1]+T{1};\n        for(I\
    \ j=0;j<i;++j) {\n            const auto a=values[i],b=values[j];\n          \
    \  const auto x=static_cast<std::uint64_t>(a),y=static_cast<std::uint64_t>(b);\n\
    \            edges.push_back({a<b,a<b?y-x:x-y,i,j});\n        }\n    }\n    std::sort(edges.begin(),edges.end(),[](const\
    \ Edge& a,const Edge& b) {\n        return std::tie(a.negative,a.magnitude,a.to,a.from)<std::tie(b.negative,b.magnitude,b.to,b.from);\n\
    \    });\n    std::vector<std::vector<T>> ways(n);\n    std::vector<I> active;\n\
    \    for(I l=0;l<edges.size();) {\n        I r=l;\n        for(;r<edges.size()\
    \ && edges[r].negative==edges[l].negative &&\n             edges[r].magnitude==edges[l].magnitude;++r)\
    \ {\n            const auto i=edges[r].to,j=edges[r].from;\n            auto&\
    \ to=ways[i];\n            const auto& from=ways[j];\n            if(to.empty())\
    \ active.push_back(i);\n            const auto size=std::max<I>(3,from.size()+1);\n\
    \            if(to.size()<size) to.resize(size,T{0});\n            to[2]=to[2]+T{1};\n\
    \            out[2]=out[2]+T{1};\n            for(I k=2;k<from.size();++k) {\n\
    \                to[k+1]=to[k+1]+from[k];\n                out[k+1]=out[k+1]+from[k];\n\
    \            }\n        }\n        for(auto i:active) ways[i].clear();\n     \
    \   active.clear();l=r;\n    }\n    return out;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 6 \"verify/custom/atcoder-abc362-e.cpp\"\
    \n#include <iostream>\n#line 8 \"verify/custom/atcoder-abc362-e.cpp\"\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    if(!(std::cin>>n)) return 0;\n    std::vector<std::int64_t> a(n);\n\
    \    for(auto& x:a) std::cin>>x;\n    using F=eez::daily::ModInt<998244353>;\n\
    \    const auto ans=eez::daily::arithmetic_subsequence_counts<F>(a);\n    for(std::size_t\
    \ i=1;i<=n;++i) std::cout<<ans[i]<<(i==n?'\\n':' ');\n}\n"
  code: "// Local sample verifier for https://atcoder.jp/contests/abc362/tasks/abc362_e\n\
    #include \"../../daily/dp/ArithmeticSubsequenceCounts.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <vector>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if(!(std::cin>>n)) return 0;\n    std::vector<std::int64_t>\
    \ a(n);\n    for(auto& x:a) std::cin>>x;\n    using F=eez::daily::ModInt<998244353>;\n\
    \    const auto ans=eez::daily::arithmetic_subsequence_counts<F>(a);\n    for(std::size_t\
    \ i=1;i<=n;++i) std::cout<<ans[i]<<(i==n?'\\n':' ');\n}\n"
  dependsOn:
  - daily/dp/ArithmeticSubsequenceCounts.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: verify/custom/atcoder-abc362-e.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/atcoder-abc362-e.cpp
layout: document
redirect_from:
- /library/verify/custom/atcoder-abc362-e.cpp
- /library/verify/custom/atcoder-abc362-e.cpp.html
title: verify/custom/atcoder-abc362-e.cpp
---
