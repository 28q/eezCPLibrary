---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_formal_and_tensor.cpp
    title: tests/daily_formal_and_tensor.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PerfectPowerPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PerfectPowerPairs.hpp
  bundledCode: "#line 2 \"daily/math/PerfectPowerPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PerfectPowerPairs.hpp.html\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 6 \"daily/math/PerfectPowerPairs.hpp\"\
    \n#include <limits>\n#include <map>\n#include <span>\n#line 10 \"daily/math/PerfectPowerPairs.hpp\"\
    \n#include <utility>\n#line 12 \"daily/math/PerfectPowerPairs.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Counts i<j whose product is a kth power of a signed integer,\
    \ including zero.\ninline std::uint64_t perfect_power_pairs(std::span<const std::int64_t>\
    \ a,unsigned k) {\n    using U=std::uint64_t;\n    using Key=std::vector<std::pair<U,unsigned>>;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(!k)\
    \ throw std::invalid_argument(\"perfect power exponent zero\");\n    std::map<U,std::pair<Key,Key>>\
    \ cache;\n    std::map<std::pair<bool,Key>,U> seen;\n    U count=0,zeroes=0,prior=0;\n\
    \    const auto add=[&](U x) {\n        if(x>std::numeric_limits<U>::max()-count)\
    \ throw std::overflow_error(\"perfect power pair count overflows\");\n       \
    \ count+=x;\n    };\n    for(const auto x:a) {\n        if(k==1 || !x) { add(prior);++zeroes;\
    \ }\n        else {\n            add(zeroes);\n            const bool sign=(x<0\
    \ && k%2==0);\n            const U m=x<0?U{0}-static_cast<U>(x):static_cast<U>(x);\n\
    \            if(k<=126 || m==1) {\n                const auto [it,fresh]=cache.try_emplace(m);\n\
    \                if(fresh && m>1) {\n                    const auto p=factorize_64(m);\n\
    \                    for(std::size_t i=0;i<p.size();) {\n                    \
    \    auto j=i+1;\n                        while(j<p.size() && p[j]==p[i]) ++j;\n\
    \                        const auto r=static_cast<unsigned>(j-i)%k;\n        \
    \                if(r) { it->second.first.push_back({p[i],r});it->second.second.push_back({p[i],k-r});\
    \ }\n                        i=j;\n                    }\n                }\n\
    \                const auto other=seen.find({sign,it->second.second});\n     \
    \           if(other!=seen.end()) add(other->second);\n                ++seen[{sign,it->second.first}];\n\
    \            }\n        }\n        ++prior;\n    }\n    return count;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PerfectPowerPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PerfectPowerPairs.hpp.html\n\
    #include \"Factor64.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Counts i<j whose product is a kth power\
    \ of a signed integer, including zero.\ninline std::uint64_t perfect_power_pairs(std::span<const\
    \ std::int64_t> a,unsigned k) {\n    using U=std::uint64_t;\n    using Key=std::vector<std::pair<U,unsigned>>;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(!k)\
    \ throw std::invalid_argument(\"perfect power exponent zero\");\n    std::map<U,std::pair<Key,Key>>\
    \ cache;\n    std::map<std::pair<bool,Key>,U> seen;\n    U count=0,zeroes=0,prior=0;\n\
    \    const auto add=[&](U x) {\n        if(x>std::numeric_limits<U>::max()-count)\
    \ throw std::overflow_error(\"perfect power pair count overflows\");\n       \
    \ count+=x;\n    };\n    for(const auto x:a) {\n        if(k==1 || !x) { add(prior);++zeroes;\
    \ }\n        else {\n            add(zeroes);\n            const bool sign=(x<0\
    \ && k%2==0);\n            const U m=x<0?U{0}-static_cast<U>(x):static_cast<U>(x);\n\
    \            if(k<=126 || m==1) {\n                const auto [it,fresh]=cache.try_emplace(m);\n\
    \                if(fresh && m>1) {\n                    const auto p=factorize_64(m);\n\
    \                    for(std::size_t i=0;i<p.size();) {\n                    \
    \    auto j=i+1;\n                        while(j<p.size() && p[j]==p[i]) ++j;\n\
    \                        const auto r=static_cast<unsigned>(j-i)%k;\n        \
    \                if(r) { it->second.first.push_back({p[i],r});it->second.second.push_back({p[i],k-r});\
    \ }\n                        i=j;\n                    }\n                }\n\
    \                const auto other=seen.find({sign,it->second.second});\n     \
    \           if(other!=seen.end()) add(other->second);\n                ++seen[{sign,it->second.first}];\n\
    \            }\n        }\n        ++prior;\n    }\n    return count;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/PerfectPowerPairs.hpp
  requiredBy:
  - tests/daily_formal_and_tensor.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PerfectPowerPairs.hpp
layout: document
title: "\u7A4D\u304C\u5B8C\u5168\u51AA\u306B\u306A\u308B\u7B26\u53F7\u4ED8\u304D\u6574\
  \u6570\u306E\u7D44\u6570"
---

## 問題

符号付き整数列と正の整数 $$K$$ が与えられる。積が整数の $$K$$ 乗になる添字対 $$i<j$$ を数える。

## API

`perfect_power_pairs(values,k)`

`span<const int64_t>` と `unsigned k` を渡す。答えは `uint64_t` で、範囲外なら `std::overflow_error`。
$K=0$ は `std::invalid_argument`。$K=1$ は全ての添字対が対象。空または1要素の列は0対。
$$0^K=0$$。偶数乗では非負の積のみ、奇数乗では負の積も数える。実際の積は計算しない。
必要な素因数分解は、絶対値ごとに一度だけ行う。$K>126$ では0・$1$・$-1$ 以外の積が $K$ 乗になることはなく、素因数分解しない。計算量は固定 64 ビット幅で、分解時間は入力の値に依存する。

## 計算量

素因数分解を除き、$N\ge2$ で時間 $$O(N\log N)$$、領域 $$O(N)$$。$N\le1$ は定数。

## 使用例

~~~cpp
#include "daily/math/PerfectPowerPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::int64_t> a{-2,-8,2,8,0};
    assert(eez::daily::perfect_power_pairs(a,2)==6);
}
~~~
