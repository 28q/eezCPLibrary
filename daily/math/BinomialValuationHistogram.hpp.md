---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_carry_and_convex.cpp
    title: tests/daily_rank_carry_and_convex.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BinomialValuationHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialValuationHistogram.hpp
  bundledCode: "#line 2 \"daily/math/BinomialValuationHistogram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinomialValuationHistogram.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline\
    \ constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\n\
    inline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a,\
    \ U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U\
    \ a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n   \
    \     if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s)\
    \ {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 7 \"daily/math/BinomialValuationHistogram.hpp\"\
    \n#include <limits>\n#line 10 \"daily/math/BinomialValuationHistogram.hpp\"\n\n\
    namespace eez::daily {\n\nstruct BinomialValuationCount {\n    std::uint64_t value=0;\n\
    \    bool two_to_64=false;\n};\n\n// Entry e counts k in [0,n] for which v_p(C(n,k))=e.\n\
    inline std::vector<BinomialValuationCount> binomial_valuation_histogram(std::uint64_t\
    \ n,\n                                                                       std::uint64_t\
    \ p) {\n    using U=std::uint64_t;\n    using C=BinomialValuationCount;\n    constexpr\
    \ auto max=std::numeric_limits<U>::max();\n    if(!is_prime_64(p)) throw std::invalid_argument(\"\
    Kummer base must be prime\");\n    const auto plus=[](C a,C b) {\n        if(a.two_to_64\
    \ || b.two_to_64 || a.value>max-b.value) return C{0,true};\n        return C{a.value+b.value,false};\n\
    \    };\n    const auto times=[](C a,U b) {\n        if(!b) return C{};\n    \
    \    if(a.two_to_64 || a.value>max/b) return C{0,true};\n        return C{a.value*b,false};\n\
    \    };\n    std::vector<std::array<C,2>> dp(1);\n    dp[0][0]={1,false};\n  \
    \  do {\n        const auto digit=n%p;\n        std::vector<std::array<C,2>> next(dp.size()+1);\n\
    \        for(std::size_t e=0;e<dp.size();++e) for(U borrow=0;borrow<2;++borrow)\
    \ {\n            const auto no=digit+1-borrow;\n            next[e][0]=plus(next[e][0],times(dp[e][borrow],no));\n\
    \            next[e+1][1]=plus(next[e+1][1],times(dp[e][borrow],p-no));\n    \
    \    }\n        dp.swap(next);\n        n/=p;\n    } while(n);\n    std::vector<C>\
    \ out;\n    out.reserve(dp.size());\n    for(const auto& a:dp) out.push_back(a[0]);\n\
    \    while(out.size()>1 && !out.back().two_to_64 && !out.back().value) out.pop_back();\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialValuationHistogram.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BinomialValuationHistogram.hpp.html\n\
    #include \"Factor64.hpp\"\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BinomialValuationCount {\n    std::uint64_t value=0;\n    bool two_to_64=false;\n\
    };\n\n// Entry e counts k in [0,n] for which v_p(C(n,k))=e.\ninline std::vector<BinomialValuationCount>\
    \ binomial_valuation_histogram(std::uint64_t n,\n                            \
    \                                           std::uint64_t p) {\n    using U=std::uint64_t;\n\
    \    using C=BinomialValuationCount;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(!is_prime_64(p)) throw std::invalid_argument(\"Kummer base must be prime\"\
    );\n    const auto plus=[](C a,C b) {\n        if(a.two_to_64 || b.two_to_64 ||\
    \ a.value>max-b.value) return C{0,true};\n        return C{a.value+b.value,false};\n\
    \    };\n    const auto times=[](C a,U b) {\n        if(!b) return C{};\n    \
    \    if(a.two_to_64 || a.value>max/b) return C{0,true};\n        return C{a.value*b,false};\n\
    \    };\n    std::vector<std::array<C,2>> dp(1);\n    dp[0][0]={1,false};\n  \
    \  do {\n        const auto digit=n%p;\n        std::vector<std::array<C,2>> next(dp.size()+1);\n\
    \        for(std::size_t e=0;e<dp.size();++e) for(U borrow=0;borrow<2;++borrow)\
    \ {\n            const auto no=digit+1-borrow;\n            next[e][0]=plus(next[e][0],times(dp[e][borrow],no));\n\
    \            next[e+1][1]=plus(next[e+1][1],times(dp[e][borrow],p-no));\n    \
    \    }\n        dp.swap(next);\n        n/=p;\n    } while(n);\n    std::vector<C>\
    \ out;\n    out.reserve(dp.size());\n    for(const auto& a:dp) out.push_back(a[0]);\n\
    \    while(out.size()>1 && !out.back().two_to_64 && !out.back().value) out.pop_back();\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/BinomialValuationHistogram.hpp
  requiredBy:
  - tests/daily_rank_carry_and_convex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BinomialValuationHistogram.hpp
layout: document
title: "\u4E8C\u9805\u4FC2\u6570\u884C\u306E p \u9032\u4ED8\u5024\u5206\u5E03"
---

## 問題

非負整数 $$n$$ と素数 $$p$$ が与えられる。$$0\le k\le n$$ を動かしたとき、$$\binom{n}{k}$$ に含まれる $$p$$ の指数ごとの個数を求める。

## API

`binomial_valuation_histogram(n,p)`

添字 $$e$$ が $$p$$ の指数。末尾の0を省くが、途中で0件となる指数の要素は残す。素数でない基数は `std::invalid_argument`。
$$n,p$$ は符号なし 64 ビット。行の要素数が $$2^{64}$$ になりうるので、個数がちょうど $$2^{64}$$ のときは `two_to_64=true` と `value=0` を返す。この場合の0は個数ではない。それ以外は `value` が正確な個数。
$n=0$ では $\binom{0}{0}=1$ のため、指数0の個数1だけを返す。
$$D$$ は $$n$$ の p 進桁数。二項係数そのものは計算しない。

## 計算量

時間 $$O(D^2)$$、領域 $$O(D)$$。素数判定は別。

## 使用例

~~~cpp
#include "daily/math/BinomialValuationHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto h=eez::daily::binomial_valuation_histogram(4,2);
    assert(h.size()==3 && h[0].value==2 && h[1].value==1 && h[2].value==2);
}
~~~
