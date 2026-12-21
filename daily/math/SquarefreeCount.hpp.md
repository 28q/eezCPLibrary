---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SquarefreeCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SquarefreeCount.hpp
  bundledCode: "#line 2 \"daily/math/SquarefreeCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SquarefreeCount.hpp.html\n\
    #line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 4 \"daily/math/SquarefreeCount.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/math/SquarefreeCount.hpp\"\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Count positive squarefree integers up to n, with O(n^(2/5)) dense storage.\n\
    inline std::uint64_t squarefree_count(std::uint64_t n) {\n    using U=std::uint64_t;\n\
    \    using I=std::int64_t;\n    if(n>1'000'000'000'000'000'000ULL)throw std::out_of_range(\"\
    squarefree count limit\");\n    if(!n)return 0;\n    const U groups=integer_kth_root(n,5),limit=integer_kth_root(n/groups,2);\n\
    \    std::vector<std::int8_t> mu(limit+1,-2);\n    std::vector<std::uint32_t>\
    \ primes;\n    mu[1]=1;\n    for(U i=2;i<=limit;++i){\n        if(mu[i]==-2){mu[i]=-1;primes.push_back(static_cast<std::uint32_t>(i));}\n\
    \        for(U p:primes){\n            if(p>limit/i)break;\n            if(i%p==0){mu[i*p]=0;break;}\n\
    \            mu[i*p]=-mu[i];\n        }\n    }\n    std::vector<std::int32_t>\
    \ prefix(limit+1);\n    I ans=0;\n    for(U i=1;i<=limit;++i){\n        prefix[i]=prefix[i-1]+mu[i];\n\
    \        if(mu[i])ans+=I(mu[i])*I(n/(i*i));\n    }\n    std::vector<I> tail(groups);\n\
    \    for(U i=groups;i-- >1;){\n        const U x=integer_kth_root(n/i,2);\n  \
    \      I m=1;\n        for(U j=2;j<=x;){\n            const U q=x/j,r=x/q;\n \
    \           // floor(x_i/j) = x_(i*j*j); this index is below groups\n        \
    \    // exactly when we need a value beyond the precomputed prefix.\n        \
    \    m-=I(r-j+1)*(q<=limit?prefix[q]:tail[i*j*j]);\n            j=r+1;\n     \
    \   }\n        tail[i]=m;\n        ans+=m-prefix[limit];\n    }\n    return U(ans);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SquarefreeCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SquarefreeCount.hpp.html\n#include\
    \ \"IntegerKthRoot.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Count positive squarefree integers\
    \ up to n, with O(n^(2/5)) dense storage.\ninline std::uint64_t squarefree_count(std::uint64_t\
    \ n) {\n    using U=std::uint64_t;\n    using I=std::int64_t;\n    if(n>1'000'000'000'000'000'000ULL)throw\
    \ std::out_of_range(\"squarefree count limit\");\n    if(!n)return 0;\n    const\
    \ U groups=integer_kth_root(n,5),limit=integer_kth_root(n/groups,2);\n    std::vector<std::int8_t>\
    \ mu(limit+1,-2);\n    std::vector<std::uint32_t> primes;\n    mu[1]=1;\n    for(U\
    \ i=2;i<=limit;++i){\n        if(mu[i]==-2){mu[i]=-1;primes.push_back(static_cast<std::uint32_t>(i));}\n\
    \        for(U p:primes){\n            if(p>limit/i)break;\n            if(i%p==0){mu[i*p]=0;break;}\n\
    \            mu[i*p]=-mu[i];\n        }\n    }\n    std::vector<std::int32_t>\
    \ prefix(limit+1);\n    I ans=0;\n    for(U i=1;i<=limit;++i){\n        prefix[i]=prefix[i-1]+mu[i];\n\
    \        if(mu[i])ans+=I(mu[i])*I(n/(i*i));\n    }\n    std::vector<I> tail(groups);\n\
    \    for(U i=groups;i-- >1;){\n        const U x=integer_kth_root(n/i,2);\n  \
    \      I m=1;\n        for(U j=2;j<=x;){\n            const U q=x/j,r=x/q;\n \
    \           // floor(x_i/j) = x_(i*j*j); this index is below groups\n        \
    \    // exactly when we need a value beyond the precomputed prefix.\n        \
    \    m-=I(r-j+1)*(q<=limit?prefix[q]:tail[i*j*j]);\n            j=r+1;\n     \
    \   }\n        tail[i]=m;\n        ans+=m-prefix[limit];\n    }\n    return U(ans);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/IntegerKthRoot.hpp
  isVerificationFile: false
  path: daily/math/SquarefreeCount.hpp
  requiredBy:
  - tests/daily_polynomial_and_count_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
documentation_of: daily/math/SquarefreeCount.hpp
layout: document
title: "\u5E73\u65B9\u56E0\u5B50\u3092\u6301\u305F\u306A\u3044\u6574\u6570\u306E\u500B\
  \u6570"
---

非負整数の上限に対して、平方因子を持たない正整数の個数を求める。 対象は $1\le x\le N$。

## API

- `eez::daily::squarefree_count(n)`：`uint64_t` の $N$ を受け取り、個数を `uint64_t` で厳密に返す。$N>10^{18}$ なら `out_of_range`。
- $N=0$ なら0。1は平方因子を持たない。ある素数 $p$ の $p^2$ で割り切れる整数（4、9、12など）は除く。

## 計算量

数える個数は $\sum_{d=1}^{\lfloor\sqrt N\rfloor}\mu(d)\lfloor N/d^2\rfloor$。メビウス関数の和を分割し、大きい引数のMertens和を再利用する。
$N>0$ で時間・領域は $O(N^{2/5})$。$N=10^{18}$ の場合、メビウス値とその累積和の表だけで約76 MiB（これに素数列などが加わる）。

~~~cpp
#include "daily/math/SquarefreeCount.hpp"
#include <cassert>
int main() {
    assert(eez::daily::squarefree_count(10)==7 && eez::daily::squarefree_count(0)==0);
}
~~~
