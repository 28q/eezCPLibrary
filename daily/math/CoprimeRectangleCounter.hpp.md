---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_factorial_coprime_and_chain.cpp
    title: tests/daily_factorial_coprime_and_chain.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/CoprimeRectangleCounter.hpp
  bundledCode: "#line 2 \"daily/math/CoprimeRectangleCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html\n\
    #line 2 \"daily/math/PrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PrimeSieve\
    \ {\n    std::vector<std::uint32_t> least_, primes_;\n\npublic:\n    explicit\
    \ PrimeSieve(std::uint32_t n) {\n        if (n >= least_.max_size()) throw std::length_error(\"\
    prime sieve too large\");\n        least_.resize(std::size_t(n) + 1);\n      \
    \  if (n >= 1) least_[1] = 1;\n        for (std::uint64_t i = 2; i <= n; ++i)\
    \ {\n            const auto x = static_cast<std::uint32_t>(i);\n            if\
    \ (!least_[x]) {\n                least_[x] = x;\n                primes_.push_back(x);\n\
    \            }\n            for (auto p : primes_) {\n                const std::uint64_t\
    \ y = i * p;\n                if (y > n) break;\n                least_[y] = p;\n\
    \                if (p == least_[x]) break;\n            }\n        }\n    }\n\
    \n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 4 \"daily/math/CoprimeRectangleCounter.hpp\"\n#include <algorithm>\n\
    #line 8 \"daily/math/CoprimeRectangleCounter.hpp\"\n#include <unordered_map>\n\
    #line 10 \"daily/math/CoprimeRectangleCounter.hpp\"\n\nnamespace eez::daily {\n\
    \n// Z controls result arithmetic. Use an exact signed integer or a modular type.\n\
    template<class Z>\nclass CoprimeRectangleCounter {\n    using U=std::uint64_t;\n\
    \    std::vector<std::int64_t> small_;\n    std::unordered_map<U,Z> memo_;\n\n\
    public:\n    explicit CoprimeRectangleCounter(std::uint32_t cutoff=100000) {\n\
    \        if(!cutoff) throw std::invalid_argument(\"Mertens cutoff must be positive\"\
    );\n        const auto mu=PrimeSieve(cutoff).mobius();\n        small_.resize(mu.size());\n\
    \        for(std::size_t i=1;i<mu.size();++i) small_[i]=small_[i-1]+mu[i];\n \
    \   }\n\n    Z mertens(U x) {\n        if(x<small_.size()) return Z(small_[x]);\n\
    \        if(const auto it=memo_.find(x);it!=memo_.end()) return it->second;\n\
    \        Z answer{1};\n        for(U l=2;l<=x;) {\n            const auto q=x/l,r=x/q;\n\
    \            answer=answer-Z(r-l+1)*mertens(q);\n            if(r==x) break;\n\
    \            l=r+1;\n        }\n        memo_.emplace(x,answer);\n        return\
    \ answer;\n    }\n\n    // 1<=a<=x, 1<=b<=y with gcd(a,b)=1.\n    Z count_leq(U\
    \ x,U y) {\n        const auto end=std::min(x,y);\n        Z answer{0};\n    \
    \    for(U l=1;l<=end;) {\n            const auto a=x/l,b=y/l,r=std::min(x/a,y/b);\n\
    \            const auto weight=mertens(r)-mertens(l-1);\n            answer=answer+weight*Z(a)*Z(b);\n\
    \            if(r==end) break;\n            l=r+1;\n        }\n        return\
    \ answer;\n    }\n\n    Z count_rectangle(U lx,U rx,U ly,U ry) {\n        if(lx>rx\
    \ || ly>ry) return Z{0};\n        if(!lx || !ly) throw std::invalid_argument(\"\
    positive coprime rectangle endpoints required\");\n        return count_leq(rx,ry)-count_leq(lx-1,ry)-count_leq(rx,ly-1)+count_leq(lx-1,ly-1);\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/CoprimeRectangleCounter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html\n\
    #include \"PrimeSieve.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Z controls result arithmetic. Use an exact signed\
    \ integer or a modular type.\ntemplate<class Z>\nclass CoprimeRectangleCounter\
    \ {\n    using U=std::uint64_t;\n    std::vector<std::int64_t> small_;\n    std::unordered_map<U,Z>\
    \ memo_;\n\npublic:\n    explicit CoprimeRectangleCounter(std::uint32_t cutoff=100000)\
    \ {\n        if(!cutoff) throw std::invalid_argument(\"Mertens cutoff must be\
    \ positive\");\n        const auto mu=PrimeSieve(cutoff).mobius();\n        small_.resize(mu.size());\n\
    \        for(std::size_t i=1;i<mu.size();++i) small_[i]=small_[i-1]+mu[i];\n \
    \   }\n\n    Z mertens(U x) {\n        if(x<small_.size()) return Z(small_[x]);\n\
    \        if(const auto it=memo_.find(x);it!=memo_.end()) return it->second;\n\
    \        Z answer{1};\n        for(U l=2;l<=x;) {\n            const auto q=x/l,r=x/q;\n\
    \            answer=answer-Z(r-l+1)*mertens(q);\n            if(r==x) break;\n\
    \            l=r+1;\n        }\n        memo_.emplace(x,answer);\n        return\
    \ answer;\n    }\n\n    // 1<=a<=x, 1<=b<=y with gcd(a,b)=1.\n    Z count_leq(U\
    \ x,U y) {\n        const auto end=std::min(x,y);\n        Z answer{0};\n    \
    \    for(U l=1;l<=end;) {\n            const auto a=x/l,b=y/l,r=std::min(x/a,y/b);\n\
    \            const auto weight=mertens(r)-mertens(l-1);\n            answer=answer+weight*Z(a)*Z(b);\n\
    \            if(r==end) break;\n            l=r+1;\n        }\n        return\
    \ answer;\n    }\n\n    Z count_rectangle(U lx,U rx,U ly,U ry) {\n        if(lx>rx\
    \ || ly>ry) return Z{0};\n        if(!lx || !ly) throw std::invalid_argument(\"\
    positive coprime rectangle endpoints required\");\n        return count_leq(rx,ry)-count_leq(lx-1,ry)-count_leq(rx,ly-1)+count_leq(lx-1,ly-1);\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeSieve.hpp
  isVerificationFile: false
  path: daily/math/CoprimeRectangleCounter.hpp
  requiredBy:
  - tests/daily_factorial_coprime_and_chain.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
documentation_of: daily/math/CoprimeRectangleCounter.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6574\u6570\u533A\u9593\u306E\u4E92\u3044\u306B\u7D20\u306A\
  \u7D44\u6570"
---

## 問題

二つの正整数の区間が与えられる。$$\gcd(x,y)=1$$ となる組を数える。

## API

`CoprimeRectangleCounter<Z>(cutoff), mertens(x), count_leq(x,y), count_rectangle(lx,rx,ly,ry)`

端点は `uint64_t`。両方とも閉区間で、逆順の端点があれば空区間として0を返す。
逆順でない長方形の下端が0なら `std::invalid_argument`。`count_leq(x,y)` は各下端を 1 とし、上端 0 なら 0。
`mertens(x)` は $\sum_{i=1}^x\mu(i)$、`mertens(0)` は0。
`cutoff` は正（既定100000）で、0を渡すと `std::invalid_argument`。
$Z$ は全中間値を表す符号付き整数または剰余型。答えが大きいときは固定幅でのあふれを利用側で避ける。
$$B$$ は先に計算する範囲、$$G$$ は商のブロック数、和は照会中に初めて計算する Mertens 引数 $$t$$ について取る。新たに計算した $C$ 件をオブジェクト内に保存し、その後の照会で使い回す。件数の上限や自動削除はない。

## 計算量

構築 $O(B)$、ハッシュの参照・挿入を平均 $O(1)$ とした照会時間 $O(G+\sum\sqrt t)$。領域 $O(B+C)$。

## 使用例

~~~cpp
#include "daily/math/CoprimeRectangleCounter.hpp"
#include <cassert>
#include <vector>
int main() {
    eez::daily::CoprimeRectangleCounter<long long> c(64);
    assert(c.count_leq(3,3)==7 && c.count_rectangle(2,3,2,3)==2);
}
~~~
