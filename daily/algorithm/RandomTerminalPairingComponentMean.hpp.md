---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RandomTerminalPairingComponentMean.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomTerminalPairingComponentMean.hpp
  bundledCode: "#line 2 \"daily/algorithm/RandomTerminalPairingComponentMean.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomTerminalPairingComponentMean.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 5 \"daily/algorithm/RandomTerminalPairingComponentMean.hpp\"\
    \n#include <bit>\n\nnamespace eez::daily {\nstruct RandomTerminalPairingComponentMean\
    \ {\n    static std::uint32_t solve(int n,std::span<const int> red,std::span<const\
    \ int> blue){\n        using namespace transport_detail;using V=ModInt<998244353>;check(0<=n&&n<=17&&red.size()==blue.size()&&red.size()<998244353);int\
    \ m=size(red.size());\n        std::vector<int> a(n),b(n);for(int x:red){check(0<=x&&x<n);++a[x];}for(int\
    \ x:blue){check(0<=x&&x<n);++b[x];}\n        std::vector<V> fact(m+1,1);for(int\
    \ i=1;i<=m;++i)fact[i]=fact[i-1]*V(i);\n        int lim=1<<n;std::vector<int>\
    \ r(lim),s(lim);std::vector<V> all(lim),connected(lim);all[0]=1;\n        for(int\
    \ mask=1;mask<lim;++mask){int v=std::countr_zero(unsigned(mask)),p=mask&(mask-1);\n\
    \            r[mask]=r[p]+a[v];s[mask]=s[p]+b[v];if(r[mask]!=s[mask])continue;\n\
    \            all[mask]=fact[r[mask]];V count=all[mask];\n            // Enumerate\
    \ complements of the component containing the least vertex.\n            for(int\
    \ u=p;u;u=(u-1)&p)count-=connected[mask^u]*all[u];\n            connected[mask]=count;}\n\
    \        V total=0;for(int i=1;i<lim;++i)total+=connected[i]*all[(lim-1)^i];return\
    \ (total/fact[m]).value();\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomTerminalPairingComponentMean.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomTerminalPairingComponentMean.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../math/ModInt.hpp\"\n#include\
    \ <bit>\n\nnamespace eez::daily {\nstruct RandomTerminalPairingComponentMean {\n\
    \    static std::uint32_t solve(int n,std::span<const int> red,std::span<const\
    \ int> blue){\n        using namespace transport_detail;using V=ModInt<998244353>;check(0<=n&&n<=17&&red.size()==blue.size()&&red.size()<998244353);int\
    \ m=size(red.size());\n        std::vector<int> a(n),b(n);for(int x:red){check(0<=x&&x<n);++a[x];}for(int\
    \ x:blue){check(0<=x&&x<n);++b[x];}\n        std::vector<V> fact(m+1,1);for(int\
    \ i=1;i<=m;++i)fact[i]=fact[i-1]*V(i);\n        int lim=1<<n;std::vector<int>\
    \ r(lim),s(lim);std::vector<V> all(lim),connected(lim);all[0]=1;\n        for(int\
    \ mask=1;mask<lim;++mask){int v=std::countr_zero(unsigned(mask)),p=mask&(mask-1);\n\
    \            r[mask]=r[p]+a[v];s[mask]=s[p]+b[v];if(r[mask]!=s[mask])continue;\n\
    \            all[mask]=fact[r[mask]];V count=all[mask];\n            // Enumerate\
    \ complements of the component containing the least vertex.\n            for(int\
    \ u=p;u;u=(u-1)&p)count-=connected[mask^u]*all[u];\n            connected[mask]=count;}\n\
    \        V total=0;for(int i=1;i<lim;++i)total+=connected[i]*all[(lim-1)^i];return\
    \ (total/fact[m]).value();\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/RandomTerminalPairingComponentMean.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RandomTerminalPairingComponentMean.hpp
layout: document
title: "\u9802\u70B9\u306E\u7570\u8272\u7AEF\u70B9\u3092\u4E00\u69D8\u5B8C\u5168\u30DE\
  \u30C3\u30C1\u30F3\u30B0\u3057\u305F\u30B0\u30E9\u30D5\u306E\u9023\u7D50\u6210\u5206\
  \u6570\u671F\u5F85\u5024"
---

## 問題

駅に付いた赤端子と青端子を一様な全単射で結ぶ。同じ駅同士も結べるとき、出来た無向網の連結成分数の期待値を求める。

## API

`RandomTerminalPairingComponentMean::solve(n,red,blue)`。各端子の所属駅を 0 始まりで渡す。両色同数、駅は最大17、端子対数は法未満。空の端子・孤立駅も可。各端子は区別する。

## 計算量

$N$ 駅、各色 $M$ 端子で時間 $O(3^N+M)$、空間 $O(2^N+M)$。

## なぜ正しいか

駅集合 $S$ 内で全端子を対にできる総数 $A(S)$ は両色の本数が等しければその階乗、他は 0。集合の最小駅が属す真部分成分 $T$ を分類し、$C(S)=A(S)-\sum C(T)A(S\setminus T)$ で連結な対応数を数える。$S$ が全体の一成分となる確率 $C(S)A(\bar S)/M!$ を、非空集合について足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RandomTerminalPairingComponentMean.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> red{0,1},blue{0,1};
    assert(RandomTerminalPairingComponentMean::solve(2,red,blue)==499122178);
}
~~~
{% endraw %}
