---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fraction_free_smooth_chebyshev.cpp
    title: tests/daily_fraction_free_smooth_chebyshev.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/SmoothNumberIndex.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SmoothNumberIndex {\n   \
    \ using U=std::uint64_t;\n    U limit_;\n    std::vector<U> left_,right_;\n\n\
    \    static void append_prime(std::vector<U>& products,U prime,U limit,std::size_t\
    \ max_products) {\n        const auto n=products.size();\n        for (std::size_t\
    \ i=0;i<n;++i)\n            for (U x=products[i];x<=limit/prime;) {\n        \
    \        x*=prime;\n                if (products.size()==max_products) throw std::length_error(\"\
    smooth product budget\");\n                products.push_back(x);\n          \
    \  }\n    }\n\npublic:\n    // All supplied generators must be prime; testing\
    \ primality is the caller's responsibility.\n    SmoothNumberIndex(std::vector<U>\
    \ primes,U limit,std::size_t max_products=1000000):limit_(limit) {\n        std::sort(primes.begin(),primes.end());\n\
    \        primes.erase(std::unique(primes.begin(),primes.end()),primes.end());\n\
    \        if (!primes.empty()&&primes.front()<2) throw std::invalid_argument(\"\
    invalid prime factor\");\n        if (!limit_) return;\n        if (!max_products)\
    \ throw std::length_error(\"smooth product budget\");\n        left_.push_back(1);\n\
    \        right_.push_back(1);\n        for (std::size_t i=0;i<primes.size()&&primes[i]<=limit;++i)\n\
    \            append_prime(i%2?right_:left_,primes[i],limit,max_products);\n  \
    \      std::sort(left_.begin(),left_.end());\n        std::sort(right_.begin(),right_.end());\n\
    \    }\n\n    // Count admissible positive integers <= x within the constructed\
    \ universe.\n    U count_leq(U x) const noexcept {\n        x=std::min(x,limit_);\n\
    \        auto j=right_.size();\n        U count=0;\n        for (const auto a:left_)\
    \ {\n            const auto cut=x/a;\n            while (j&&right_[j-1]>cut) --j;\n\
    \            if (!j) break;\n            count+=j;\n        }\n        return\
    \ count;\n    }\n\n    U count_range(U first,U last) const noexcept {\n      \
    \  if (last<first) return 0;\n        return count_leq(last)-(first?count_leq(first-1):0);\n\
    \    }\n\n    // Zero-based order statistic. Empty when rank >= total.\n    std::optional<U>\
    \ kth(U rank) const noexcept {\n        if (rank>=count_leq(limit_)) return std::nullopt;\n\
    \        U l=1,r=limit_;\n        while (l<r) {\n            const auto m=l+(r-l)/2;\n\
    \            if (count_leq(m)>rank) r=m;\n            else l=m+1;\n        }\n\
    \        return l;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass SmoothNumberIndex {\n    using U=std::uint64_t;\n    U limit_;\n\
    \    std::vector<U> left_,right_;\n\n    static void append_prime(std::vector<U>&\
    \ products,U prime,U limit,std::size_t max_products) {\n        const auto n=products.size();\n\
    \        for (std::size_t i=0;i<n;++i)\n            for (U x=products[i];x<=limit/prime;)\
    \ {\n                x*=prime;\n                if (products.size()==max_products)\
    \ throw std::length_error(\"smooth product budget\");\n                products.push_back(x);\n\
    \            }\n    }\n\npublic:\n    // All supplied generators must be prime;\
    \ testing primality is the caller's responsibility.\n    SmoothNumberIndex(std::vector<U>\
    \ primes,U limit,std::size_t max_products=1000000):limit_(limit) {\n        std::sort(primes.begin(),primes.end());\n\
    \        primes.erase(std::unique(primes.begin(),primes.end()),primes.end());\n\
    \        if (!primes.empty()&&primes.front()<2) throw std::invalid_argument(\"\
    invalid prime factor\");\n        if (!limit_) return;\n        if (!max_products)\
    \ throw std::length_error(\"smooth product budget\");\n        left_.push_back(1);\n\
    \        right_.push_back(1);\n        for (std::size_t i=0;i<primes.size()&&primes[i]<=limit;++i)\n\
    \            append_prime(i%2?right_:left_,primes[i],limit,max_products);\n  \
    \      std::sort(left_.begin(),left_.end());\n        std::sort(right_.begin(),right_.end());\n\
    \    }\n\n    // Count admissible positive integers <= x within the constructed\
    \ universe.\n    U count_leq(U x) const noexcept {\n        x=std::min(x,limit_);\n\
    \        auto j=right_.size();\n        U count=0;\n        for (const auto a:left_)\
    \ {\n            const auto cut=x/a;\n            while (j&&right_[j-1]>cut) --j;\n\
    \            if (!j) break;\n            count+=j;\n        }\n        return\
    \ count;\n    }\n\n    U count_range(U first,U last) const noexcept {\n      \
    \  if (last<first) return 0;\n        return count_leq(last)-(first?count_leq(first-1):0);\n\
    \    }\n\n    // Zero-based order statistic. Empty when rank >= total.\n    std::optional<U>\
    \ kth(U rank) const noexcept {\n        if (rank>=count_leq(limit_)) return std::nullopt;\n\
    \        U l=1,r=limit_;\n        while (l<r) {\n            const auto m=l+(r-l)/2;\n\
    \            if (count_leq(m)>rank) r=m;\n            else l=m+1;\n        }\n\
    \        return l;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SmoothNumberIndex.hpp
  requiredBy:
  - tests/daily_fraction_free_smooth_chebyshev.cpp
  timestamp: '2026-12-19 04:19:38+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/SmoothNumberIndex.hpp
layout: document
title: "\u6307\u5B9A\u7D20\u56E0\u6570\u3060\u3051\u304B\u3089\u306A\u308B\u6574\u6570\
  \u306E\u9806\u4F4D\u30FB\u500B\u6570"
---

## 問題

利用できる素数の集合と上限に対して、その素数だけを使う正整数の区間個数と k 番目の値を求める。

## API

- `SmoothNumberIndex(primes, limit, max_products=1000000)`:
  1 以上 limit 以下を対象とし、1 は素数集合が空でも含む。重複素数をまとめる。
  渡す値は実際に素数であること。2 未満は拒否するが、素数判定はしない。
  片側でも積の保存数が予算を超えれば std::length_error。
- `count_leq(x)` / `count_range(a,b)`: 上限以内の \\([1,x]\\) / \\([a,b]\\) の該当数。
  引数・結果は uint64_t。
- `kth(rank)`: 0-indexed の昇順順位。範囲外なら std::nullopt。

## 計算量

片側の列挙数を \\(L,R\\)、入力素数数を \\(P\\)、正の上限を \\(U\\) とする。
前計算は \\(O(P\log P+P(L+R)+L\log L+R\log R)\\)、保存領域 \\(O(L+R)\\)。
各個数は \\(O(L+R)\\)、順位選択は \\(O((L+R)(1+\log U))\\)。
素因数分解の一意性により、各整数は左右のちょうど一組に対応する。
積の比較は除算で行い、閾値を超える乗算を避ける。素数群が大きいと列挙数は急増する。

## 使用例

~~~cpp
#include "daily/math/SmoothNumberIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::SmoothNumberIndex index({2,3},20);
    assert(index.count_leq(10)==7);
    assert(index.kth(5)==8);
}
~~~
