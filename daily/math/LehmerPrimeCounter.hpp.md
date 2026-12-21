---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lehmer_prime_counter.cpp
    title: tests/daily_lehmer_prime_counter.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
    title: verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/LehmerPrimeCounter.hpp
  bundledCode: "#line 2 \"daily/math/LehmerPrimeCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LehmerPrimeCounter {\n    using U=std::uint64_t;\n\
    \    using P=std::uint32_t;\n    static constexpr std::size_t phi_width=32768,\
    \ phi_rows=64;\n    static constexpr std::array<U,7> period{1,2,6,30,210,2310,30030};\n\
    \    U max_;\n    std::size_t cache_limit_;\n    std::vector<P> primes_,prefix_,small_phi_;\n\
    \    std::unordered_map<U,U> memo_;\n\n    static U isqrt(U x) {\n        U z=static_cast<U>(std::sqrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z) --z;\n        while (z+1<=x/(z+1)) ++z;\n\
    \        return z;\n    }\n    static U icbrt(U x) {\n        U z=static_cast<U>(std::cbrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z/z) --z;\n        while (z+1<=x/(z+1)/(z+1))\
    \ ++z;\n        return z;\n    }\n\n    U table_phi(U x,std::size_t a) const {\
    \ return small_phi_[a*phi_width+x]; }\n\n    U phi(U x,std::size_t a) const {\n\
    \        if (!a||!x) return x;\n        if (x<phi_width&&a<phi_rows) return table_phi(x,a);\n\
    \        if (a<period.size()) {\n            const auto p=period[a];\n       \
    \     return (x/p)*table_phi(p,a)+table_phi(x%p,a);\n        }\n        if (x<prefix_.size())\
    \ {\n            const U pi=prefix_[x];\n            if (a>=pi) return 1;\n  \
    \          const U p=primes_[a-1];\n            if (p>x/p) return pi-a+1;\n  \
    \      }\n        return phi(x,a-1)-phi(x/primes_[a-1],a-1);\n    }\n\n    U count_impl(U\
    \ x) {\n        if (x<prefix_.size()) return prefix_[x];\n        if (const auto\
    \ it=memo_.find(x);it!=memo_.end()) return it->second;\n        const auto a=count_impl(isqrt(isqrt(x))),b=count_impl(isqrt(x)),c=count_impl(icbrt(x));\n\
    \        const auto v=b-a+1,w=b+a-2;\n        const U triangular=v%2?v*(w/2):(v/2)*w;\n\
    \        U ans=phi(x,a)+triangular;\n        for (U i=a;i<b;++i) {\n         \
    \   const U q=x/primes_[i];\n            ans-=count_impl(q);\n            if (i<c)\
    \ {\n                const U stop=count_impl(isqrt(q));\n                for (U\
    \ j=i;j<stop;++j) ans-=count_impl(q/primes_[j])-j;\n            }\n        }\n\
    \        if (memo_.size()<cache_limit_) memo_.emplace(x,ans);\n        return\
    \ ans;\n    }\n\npublic:\n    // All queries use a common upper bound; max_sieve\
    \ caps initialization memory.\n    explicit LehmerPrimeCounter(U max_value,std::size_t\
    \ max_sieve=4000000,\n                                std::size_t max_cache=65536):max_(max_value),cache_limit_(max_cache)\
    \ {\n        const U limit=std::min(max_,std::max<U>(512,isqrt(max_)));\n    \
    \    if (limit>max_sieve || limit>=prefix_.max_size())\n            throw std::length_error(\"\
    prime count sieve budget\");\n        prefix_.resize(static_cast<std::size_t>(limit)+1);\n\
    \        std::vector<bool> composite(prefix_.size());\n        for (U p=2;p<=limit;++p)\
    \ {\n            if (!composite[p]) {\n                primes_.push_back(static_cast<P>(p));\n\
    \                if (p<=limit/p)\n                    for (U x=p*p;x<=limit;x+=p)\
    \ composite[x]=true;\n            }\n            prefix_[p]=static_cast<P>(primes_.size());\n\
    \        }\n        if (max_==limit) return;\n        small_phi_.resize(phi_width*phi_rows);\n\
    \        for (std::size_t x=0;x<phi_width;++x) small_phi_[x]=static_cast<P>(x);\n\
    \        for (std::size_t a=1;a<phi_rows;++a)\n            for (std::size_t x=0;x<phi_width;++x)\n\
    \                small_phi_[a*phi_width+x]=static_cast<P>(table_phi(x,a-1)-table_phi(x/primes_[a-1],a-1));\n\
    \    }\n\n    U count(U x) {\n        if (x>max_) throw std::out_of_range(\"prime\
    \ count outside universe\");\n        return count_impl(x);\n    }\n\n    U count_range(U\
    \ first,U last) {\n        if (last<first) return 0;\n        return count(last)-(first?count(first-1):0);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LehmerPrimeCounter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LehmerPrimeCounter {\n    using U=std::uint64_t;\n\
    \    using P=std::uint32_t;\n    static constexpr std::size_t phi_width=32768,\
    \ phi_rows=64;\n    static constexpr std::array<U,7> period{1,2,6,30,210,2310,30030};\n\
    \    U max_;\n    std::size_t cache_limit_;\n    std::vector<P> primes_,prefix_,small_phi_;\n\
    \    std::unordered_map<U,U> memo_;\n\n    static U isqrt(U x) {\n        U z=static_cast<U>(std::sqrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z) --z;\n        while (z+1<=x/(z+1)) ++z;\n\
    \        return z;\n    }\n    static U icbrt(U x) {\n        U z=static_cast<U>(std::cbrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z/z) --z;\n        while (z+1<=x/(z+1)/(z+1))\
    \ ++z;\n        return z;\n    }\n\n    U table_phi(U x,std::size_t a) const {\
    \ return small_phi_[a*phi_width+x]; }\n\n    U phi(U x,std::size_t a) const {\n\
    \        if (!a||!x) return x;\n        if (x<phi_width&&a<phi_rows) return table_phi(x,a);\n\
    \        if (a<period.size()) {\n            const auto p=period[a];\n       \
    \     return (x/p)*table_phi(p,a)+table_phi(x%p,a);\n        }\n        if (x<prefix_.size())\
    \ {\n            const U pi=prefix_[x];\n            if (a>=pi) return 1;\n  \
    \          const U p=primes_[a-1];\n            if (p>x/p) return pi-a+1;\n  \
    \      }\n        return phi(x,a-1)-phi(x/primes_[a-1],a-1);\n    }\n\n    U count_impl(U\
    \ x) {\n        if (x<prefix_.size()) return prefix_[x];\n        if (const auto\
    \ it=memo_.find(x);it!=memo_.end()) return it->second;\n        const auto a=count_impl(isqrt(isqrt(x))),b=count_impl(isqrt(x)),c=count_impl(icbrt(x));\n\
    \        const auto v=b-a+1,w=b+a-2;\n        const U triangular=v%2?v*(w/2):(v/2)*w;\n\
    \        U ans=phi(x,a)+triangular;\n        for (U i=a;i<b;++i) {\n         \
    \   const U q=x/primes_[i];\n            ans-=count_impl(q);\n            if (i<c)\
    \ {\n                const U stop=count_impl(isqrt(q));\n                for (U\
    \ j=i;j<stop;++j) ans-=count_impl(q/primes_[j])-j;\n            }\n        }\n\
    \        if (memo_.size()<cache_limit_) memo_.emplace(x,ans);\n        return\
    \ ans;\n    }\n\npublic:\n    // All queries use a common upper bound; max_sieve\
    \ caps initialization memory.\n    explicit LehmerPrimeCounter(U max_value,std::size_t\
    \ max_sieve=4000000,\n                                std::size_t max_cache=65536):max_(max_value),cache_limit_(max_cache)\
    \ {\n        const U limit=std::min(max_,std::max<U>(512,isqrt(max_)));\n    \
    \    if (limit>max_sieve || limit>=prefix_.max_size())\n            throw std::length_error(\"\
    prime count sieve budget\");\n        prefix_.resize(static_cast<std::size_t>(limit)+1);\n\
    \        std::vector<bool> composite(prefix_.size());\n        for (U p=2;p<=limit;++p)\
    \ {\n            if (!composite[p]) {\n                primes_.push_back(static_cast<P>(p));\n\
    \                if (p<=limit/p)\n                    for (U x=p*p;x<=limit;x+=p)\
    \ composite[x]=true;\n            }\n            prefix_[p]=static_cast<P>(primes_.size());\n\
    \        }\n        if (max_==limit) return;\n        small_phi_.resize(phi_width*phi_rows);\n\
    \        for (std::size_t x=0;x<phi_width;++x) small_phi_[x]=static_cast<P>(x);\n\
    \        for (std::size_t a=1;a<phi_rows;++a)\n            for (std::size_t x=0;x<phi_width;++x)\n\
    \                small_phi_[a*phi_width+x]=static_cast<P>(table_phi(x,a-1)-table_phi(x/primes_[a-1],a-1));\n\
    \    }\n\n    U count(U x) {\n        if (x>max_) throw std::out_of_range(\"prime\
    \ count outside universe\");\n        return count_impl(x);\n    }\n\n    U count_range(U\
    \ first,U last) {\n        if (last<first) return 0;\n        return count(last)-(first?count(first-1):0);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/LehmerPrimeCounter.hpp
  requiredBy:
  - tests/daily_lehmer_prime_counter.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
documentation_of: daily/math/LehmerPrimeCounter.hpp
layout: document
title: "Lehmer \u6CD5\u306B\u3088\u308B\u7D20\u6570\u306E\u500B\u6570"
---

## 問題

全クエリの上限と複数の照会区間に対して、各区間に含まれる素数の個数を求める。
区間端点を固定した商列に限定せず、前計算と計算済みの部分問題を使い回す。

## API

- `LehmerPrimeCounter(max_value, max_sieve=4000000, max_cache=65536)`: 照会できる上限を指定する。
  ふるいの必要な最大添字が予算を超えたら std::length_error。`max_cache` は保存する照会値の個数。上限に達すると既存の項目を残し、新規項目は追加しない。0ならメモ化しない。
- `count(x)`: \\(x\\) 以下の素数の個数。\\(x=0,1\\) はゼロ。
- `count_range(first,last)`: 両端を含む区間の素数の個数。逆順の端点は空区間。
  非空の照会で上限を超えると std::out_of_range。端点と個数は uint64_t。

照会はキャッシュを更新する。同一インスタンスへの並行アクセスは同期が必要。
重み付き集計や固定した商列の全項を必要とする場合は PrimeFloorTable を使う。

## 計算量

上限を \\(U\\)、ふるいの最大添字を \\(S=\min(U,\max(512,\lfloor\sqrt U\rfloor))\\) とする。
ふるいの前計算は \\(O(S\log\log S)\\)。\\(U>S\\) の場合は別途 $64\cdot 32768$ 個の `uint32_t` を持つ除外個数表（8 MiB）を作る。
`max_sieve` はふるいの添字の上限であり、この表を含む総メモリの上限ではない。
この表を除く保存領域は \\(O(S+C)\\)（\\(C\\) はキャッシュの上限）。
ふるい内の照会は \\(O(1)\\)。

ふるい外は Lehmer の公式で、\\(x^{1/4}\\) 以下の素数を除外してから
二つまたは三つの素因数を持つ積を補正する。
除外個数は再帰・小表・周期表を併用する。
実行時間は初計算の部分問題、除外個数の再帰、補正項の個数に依存し、
キャッシュにある値はハッシュ表で参照する。

[Library Checker: Counting Primes](https://judge.yosupo.jp/problem/counting_primes) の公式生成ケースで確認した。

## 使用例

~~~cpp
#include "daily/math/LehmerPrimeCounter.hpp"
#include <cassert>
int main() {
    eez::daily::LehmerPrimeCounter counter(10000);
    assert(counter.count(1000)==168);
    assert(counter.count_range(11,20)==4);
}
~~~
