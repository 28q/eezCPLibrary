---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/BinomialPrefixQueries.hpp
    title: "\u4E8C\u9805\u4FC2\u6570\u306E\u524D\u65B9\u548C\u30AF\u30A8\u30EA"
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
    PROBLEM: https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient
    links:
    - https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient\"\
    \n#line 2 \"daily/math/BinomialPrefixQueries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html\n\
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
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t t;\n    if(!(std::cin>>t))return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ q(t);\n    for(auto& [n,k]:q)std::cin>>n>>k;\n    for(auto a:eez::daily::binomial_prefix_queries(q,998244353))std::cout<<a<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient\"\
    \n#include \"../../daily/math/BinomialPrefixQueries.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <utility>\n#include <vector>\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t t;\n    if(!(std::cin>>t))return\
    \ 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>> q(t);\n    for(auto&\
    \ [n,k]:q)std::cin>>n>>k;\n    for(auto a:eez::daily::binomial_prefix_queries(q,998244353))std::cout<<a<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/math/BinomialPrefixQueries.hpp
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-binomial-prefix.test.cpp
---
