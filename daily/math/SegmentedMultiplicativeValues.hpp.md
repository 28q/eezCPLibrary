---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/SegmentedPrimeSieve.hpp
    title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\
      \u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SegmentedMultiplicativeValues.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedMultiplicativeValues.hpp
  bundledCode: "#line 2 \"daily/math/SegmentedMultiplicativeValues.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedMultiplicativeValues.hpp.html\n\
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
    \ namespace eez::daily\n#line 2 \"daily/math/SegmentedPrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#include <cstddef>\n#line 7 \"daily/math/SegmentedPrimeSieve.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass SegmentedPrimeSieve {\n    std::uint32_t\
    \ limit_;\n    std::vector<std::uint32_t> primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t\
    \ root_limit) : limit_(root_limit) {\n        using U = std::uint64_t;\n     \
    \   std::vector<bool> composite;\n        if (U(limit_) >= composite.max_size())\
    \ throw std::length_error(\"base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n#line 9 \"daily/math/SegmentedMultiplicativeValues.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SegmentedMultiplicativeValues {\n    using\
    \ U=std::uint64_t;\n    std::uint32_t root_;\n    std::vector<std::uint32_t> primes_;\n\
    \n    std::size_t length(U lo,U hi) const {\n        if(lo>hi) return 0;\n   \
    \     if(!lo) throw std::invalid_argument(\"zero has no finite factorization\"\
    );\n        const U next=U(root_)+1,delta=hi-lo;\n        if(hi/next>=next) throw\
    \ std::out_of_range(\"base factor sieve limit is too small\");\n        if(delta>=std::vector<U>().max_size())\
    \ throw std::length_error(\"factor interval too large\");\n        return static_cast<std::size_t>(delta+1);\n\
    \    }\n\npublic:\n    // Enough base primes for any requested interval with floor(sqrt(hi))\
    \ <= root_limit.\n    explicit SegmentedMultiplicativeValues(std::uint32_t root_limit):root_(root_limit)\
    \ {\n        const SegmentedPrimeSieve sieve(static_cast<std::uint32_t>(integer_kth_root(root_,2)));\n\
    \        const auto flags=sieve.flags(0,root_);\n        for(std::size_t i=2;i<flags.size();++i)\
    \ if(flags[i]) primes_.push_back(static_cast<std::uint32_t>(i));\n    }\n\n  \
    \  // visit(value, prime, exponent); factors of an individual value arrive ascending.\n\
    \    template<class Visitor>\n    void for_each_prime_power(U lo,U hi,Visitor&&\
    \ visit) const {\n        const auto size=length(lo,hi);\n        if(!size) return;\n\
    \        std::vector<U> rem(size);\n        for(std::size_t i=0;i<size;++i) rem[i]=lo+i;\n\
    \        for(const U p:primes_) {\n            if(p>hi/p) break;\n           \
    \ const auto r=lo%p,offset=r?p-r:0;\n            if(offset>hi-lo) continue;\n\
    \            for(U v=lo+offset;;) {\n                auto& q=rem[static_cast<std::size_t>(v-lo)];\n\
    \                unsigned e=0;\n                while(q%p==0) { q/=p;++e; }\n\
    \                if(e) visit(v,p,e);\n                if(hi-v<p) break;\n    \
    \            v+=p;\n            }\n        }\n        for(std::size_t i=0;i<size;++i)\
    \ if(rem[i]>1) visit(lo+i,rem[i],1U);\n    }\n\n    template<class T,class PrimePower>\n\
    \    std::vector<T> evaluate(U lo,U hi,const T& one,PrimePower&& prime_power)\
    \ const {\n        std::vector<T> out(length(lo,hi),one);\n        for_each_prime_power(lo,hi,[&](U\
    \ v,U p,unsigned e) {\n            auto& x=out[static_cast<std::size_t>(v-lo)];\n\
    \            x=x*prime_power(p,e);\n        });\n        return out;\n    }\n\
    };\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedMultiplicativeValues.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SegmentedMultiplicativeValues.hpp.html\n\
    #include \"IntegerKthRoot.hpp\"\n#include \"SegmentedPrimeSieve.hpp\"\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass SegmentedMultiplicativeValues {\n    using U=std::uint64_t;\n\
    \    std::uint32_t root_;\n    std::vector<std::uint32_t> primes_;\n\n    std::size_t\
    \ length(U lo,U hi) const {\n        if(lo>hi) return 0;\n        if(!lo) throw\
    \ std::invalid_argument(\"zero has no finite factorization\");\n        const\
    \ U next=U(root_)+1,delta=hi-lo;\n        if(hi/next>=next) throw std::out_of_range(\"\
    base factor sieve limit is too small\");\n        if(delta>=std::vector<U>().max_size())\
    \ throw std::length_error(\"factor interval too large\");\n        return static_cast<std::size_t>(delta+1);\n\
    \    }\n\npublic:\n    // Enough base primes for any requested interval with floor(sqrt(hi))\
    \ <= root_limit.\n    explicit SegmentedMultiplicativeValues(std::uint32_t root_limit):root_(root_limit)\
    \ {\n        const SegmentedPrimeSieve sieve(static_cast<std::uint32_t>(integer_kth_root(root_,2)));\n\
    \        const auto flags=sieve.flags(0,root_);\n        for(std::size_t i=2;i<flags.size();++i)\
    \ if(flags[i]) primes_.push_back(static_cast<std::uint32_t>(i));\n    }\n\n  \
    \  // visit(value, prime, exponent); factors of an individual value arrive ascending.\n\
    \    template<class Visitor>\n    void for_each_prime_power(U lo,U hi,Visitor&&\
    \ visit) const {\n        const auto size=length(lo,hi);\n        if(!size) return;\n\
    \        std::vector<U> rem(size);\n        for(std::size_t i=0;i<size;++i) rem[i]=lo+i;\n\
    \        for(const U p:primes_) {\n            if(p>hi/p) break;\n           \
    \ const auto r=lo%p,offset=r?p-r:0;\n            if(offset>hi-lo) continue;\n\
    \            for(U v=lo+offset;;) {\n                auto& q=rem[static_cast<std::size_t>(v-lo)];\n\
    \                unsigned e=0;\n                while(q%p==0) { q/=p;++e; }\n\
    \                if(e) visit(v,p,e);\n                if(hi-v<p) break;\n    \
    \            v+=p;\n            }\n        }\n        for(std::size_t i=0;i<size;++i)\
    \ if(rem[i]>1) visit(lo+i,rem[i],1U);\n    }\n\n    template<class T,class PrimePower>\n\
    \    std::vector<T> evaluate(U lo,U hi,const T& one,PrimePower&& prime_power)\
    \ const {\n        std::vector<T> out(length(lo,hi),one);\n        for_each_prime_power(lo,hi,[&](U\
    \ v,U p,unsigned e) {\n            auto& x=out[static_cast<std::size_t>(v-lo)];\n\
    \            x=x*prime_power(p,e);\n        });\n        return out;\n    }\n\
    };\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/IntegerKthRoot.hpp
  - daily/math/SegmentedPrimeSieve.hpp
  isVerificationFile: false
  path: daily/math/SegmentedMultiplicativeValues.hpp
  requiredBy:
  - tests/daily_interval_counts_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/SegmentedMultiplicativeValues.hpp
layout: document
title: "\u6574\u6570\u533A\u9593\u306E\u7D20\u56E0\u6570\u5206\u89E3\u3068\u4E57\u6CD5\
  \u7684\u95A2\u6570"
---

## 問題

正整数の区間 \([L,R]\) と、素数冪での関数値が与えられる。区間内の各整数に対する素因数分解や乗法的関数の値を求める。

## API

- `SegmentedMultiplicativeValues(root_limit)`：$B=\texttt{root_limit}$ 以下の素数を前処理する。$B$ は符号なし32ビット。
- `for_each_prime_power(L,R,visit)`：値 $v$ に素数 $p$ が指数 $e$ で現れるごとに `visit(v,p,e)` を1回呼ぶ。同じ $v$ の素因数は昇順だが、異なる $v$ の呼び出しは混ざる。$v=1$ に対しては呼ばない。
- `evaluate(L,R,one,prime_power)`：`one` を初期値として、右から `prime_power(p,e)` を掛けた結果を `out[v-L]` に格納する。$v=1$ の結果は `one`。型と中間積の表現範囲は呼び出し側で管理する。

$L,R$ は符号なし64ビット。$L>R$ は空区間として扱う。空でなければ $L=0$ は `std::invalid_argument`、$\lfloor\sqrt R\rfloor>B$ は `std::out_of_range`。
区間長が内部配列の上限を超えると `std::length_error`。

## 計算量

前処理の時間は $O(B\log\log B)$（$B\ge4$）、一時領域は $O(B)$、前処理後に保持する素数表は $O(\pi(B))$。
照会の時間は $O(W+\pi(\sqrt R)+F)$、追加領域は $O(W)$。
$W$ は区間長、$F$ は素因数の重複込み個数、$\pi$ は素数計数関数。
コールバックや乗算が定数時間でない場合、その実行費用は別途加える。

## 使用例

~~~cpp
#include "daily/math/SegmentedMultiplicativeValues.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SegmentedMultiplicativeValues sieve(100);
    const auto phi=sieve.evaluate<std::uint64_t>(35,36,1,[](auto p,unsigned e) {
        auto r=p-1;
        for(unsigned j=1;j<e;++j) r*=p;
        return r;
    });
    assert(phi[0]==24 && phi[1]==12);
}
~~~
