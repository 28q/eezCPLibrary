---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_integer_and_sparse_tools.cpp
    title: tests/daily_integer_and_sparse_tools.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialPrefixQueries.hpp
  bundledCode: "#line 2 \"daily/math/BinomialPrefixQueries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html\n\
    #line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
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
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 4 \"daily/math/BinomialPrefixQueries.hpp\"\
    \n#include <algorithm>\n#include <cmath>\n#line 8 \"daily/math/BinomialPrefixQueries.hpp\"\
    \n#include <span>\n#include <utility>\n#line 11 \"daily/math/BinomialPrefixQueries.hpp\"\
    \n\nnamespace eez::daily {\n\n// For each (n,k) compute sum_{j=0}^{min(n,k)} C(n,j)\
    \ mod prime.\ninline std::vector<std::uint32_t> binomial_prefix_queries(\n   \
    \ std::span<const std::pair<std::uint32_t,std::uint32_t>> queries,std::uint32_t\
    \ prime) {\n    using U=std::uint32_t;\n    using W=std::uint64_t;\n    struct\
    \ Query{U n,k;std::size_t index;W block;};\n    U limit=0;\n    for(auto [n,k]:queries){(void)k;limit=std::max(limit,n);}\n\
    \    const PrimeCombinatorics fact(prime,limit);\n    const auto sq=std::max<std::size_t>(1,std::size_t(std::sqrt(static_cast<long\
    \ double>(queries.size()))));\n    const W width=std::max<W>(1,(W(limit)+1)/sq);\n\
    \    std::vector<Query> order;\n    order.reserve(queries.size());\n    for(std::size_t\
    \ i=0;i<queries.size();++i){\n        auto [n,k]=queries[i];k=std::min(n,k);\n\
    \        order.push_back({n,k,i,k/width});\n    }\n    std::sort(order.begin(),order.end(),[](const\
    \ Query& a,const Query& b){\n        if(a.block!=b.block)return a.block<b.block;\n\
    \        if(a.n!=b.n)return a.n<b.n;\n        return a.k<b.k;\n    });\n    const\
    \ auto add=[&](U a,U b){const W s=W(a)+b;return U(s>=prime?s-prime:s);};\n   \
    \ const auto sub=[&](U a,U b){return a>=b?a-b:a+(prime-b);};\n    W block=~W{0};\n\
    \    U n=0,k=0,s=1;\n    std::vector<U> ans(queries.size());\n    for(const auto&\
    \ q:order){\n        if(q.block!=block){block=q.block;n=k=0;s=1;}\n        //\
    \ Traverse n only upwards inside a block; no inverse of 2 is required.\n     \
    \   while(n<q.n){s=sub(add(s,s),fact.choose(n,k));++n;}\n        while(k<q.k){++k;s=add(s,fact.choose(n,k));}\n\
    \        while(k>q.k){s=sub(s,fact.choose(n,k));--k;}\n        ans[q.index]=s;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialPrefixQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html\n\
    #include \"PrimeCombinatorics.hpp\"\n#include <algorithm>\n#include <cmath>\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// For each (n,k) compute sum_{j=0}^{min(n,k)}\
    \ C(n,j) mod prime.\ninline std::vector<std::uint32_t> binomial_prefix_queries(\n\
    \    std::span<const std::pair<std::uint32_t,std::uint32_t>> queries,std::uint32_t\
    \ prime) {\n    using U=std::uint32_t;\n    using W=std::uint64_t;\n    struct\
    \ Query{U n,k;std::size_t index;W block;};\n    U limit=0;\n    for(auto [n,k]:queries){(void)k;limit=std::max(limit,n);}\n\
    \    const PrimeCombinatorics fact(prime,limit);\n    const auto sq=std::max<std::size_t>(1,std::size_t(std::sqrt(static_cast<long\
    \ double>(queries.size()))));\n    const W width=std::max<W>(1,(W(limit)+1)/sq);\n\
    \    std::vector<Query> order;\n    order.reserve(queries.size());\n    for(std::size_t\
    \ i=0;i<queries.size();++i){\n        auto [n,k]=queries[i];k=std::min(n,k);\n\
    \        order.push_back({n,k,i,k/width});\n    }\n    std::sort(order.begin(),order.end(),[](const\
    \ Query& a,const Query& b){\n        if(a.block!=b.block)return a.block<b.block;\n\
    \        if(a.n!=b.n)return a.n<b.n;\n        return a.k<b.k;\n    });\n    const\
    \ auto add=[&](U a,U b){const W s=W(a)+b;return U(s>=prime?s-prime:s);};\n   \
    \ const auto sub=[&](U a,U b){return a>=b?a-b:a+(prime-b);};\n    W block=~W{0};\n\
    \    U n=0,k=0,s=1;\n    std::vector<U> ans(queries.size());\n    for(const auto&\
    \ q:order){\n        if(q.block!=block){block=q.block;n=k=0;s=1;}\n        //\
    \ Traverse n only upwards inside a block; no inverse of 2 is required.\n     \
    \   while(n<q.n){s=sub(add(s,s),fact.choose(n,k));++n;}\n        while(k<q.k){++k;s=add(s,fact.choose(n,k));}\n\
    \        while(k>q.k){s=sub(s,fact.choose(n,k));--k;}\n        ans[q.index]=s;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/math/BinomialPrefixQueries.hpp
  requiredBy:
  - tests/daily_integer_and_sparse_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
documentation_of: daily/math/BinomialPrefixQueries.hpp
layout: document
title: "\u4E8C\u9805\u4FC2\u6570\u306E\u524D\u65B9\u548C\u30AF\u30A8\u30EA"
---

複数の $(n,k)$ に対して、$\sum_{i=0}^{\min(n,k)}\binom ni$ の剰余を求める。

## API

- `binomial_prefix_queries(queries,p)`：クエリは `span<const pair<uint32_t,uint32_t>>`。答えは元の順序の `vector<uint32_t>`。
- $p$ は32ビット素数、すべての $n$ は $p$ 未満。$k\ge n$ も許す。$p=2$ にも対応する。素数でない法や $n\ge p$ は `std::invalid_argument`。空のクエリ列でも法を検査する。
- すべての照会を先に渡すオフライン処理。階乗と逆階乗の表を最大の $n$ まで確保するので、32ビットの法でも大きい $n$ ではメモリに注意。

## 計算量

最大の $n$ を $N$、クエリ数を $Q$ とし、$k$ をブロックに分けて各ブロック内を $n$ の昇順に処理する。$Q\ge2$ では時間 $O(N\sqrt Q+Q\log Q+\sqrt p)$、領域 $O(N+Q)$。$Q=1$ は $O(N+\sqrt p)$ 時間。空の照会列も法を検査するため $O(\sqrt p)$ 時間・定数領域。

~~~cpp
#include "daily/math/BinomialPrefixQueries.hpp"
#include <cassert>
int main() {
    std::vector<std::pair<unsigned,unsigned>> q;
    q.emplace_back(4,2);q.emplace_back(4,7);
    const auto a=eez::daily::binomial_prefix_queries(q,101);
    assert(a[0]==11 && a[1]==16);
}
~~~
