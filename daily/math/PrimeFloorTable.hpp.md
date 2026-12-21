---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/prime_floor_table.cpp
    title: tests/prime_floor_table.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
    title: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
    title: verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFloorTable.hpp
  bundledCode: "#line 2 \"daily/math/PrimeFloorTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass PrimeFloorTable {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    U n_, root_, high_;\n    T zero_;\n    std::vector<T>\
    \ sum_;\n\n    static U isqrt(U n) {\n        U l = 0, r = U(1) << 32;\n     \
    \   while (r - l > 1) {\n            const U mid = l + (r - l) / 2;\n        \
    \    if (mid <= n / mid) l = mid;\n            else r = mid;\n        }\n    \
    \    return l;\n    }\n\npublic:\n    // weight is completely multiplicative;\
    \ prefix2(x) is sum_{2<=j<=x} weight(j).\n    template<class Weight, class Prefix>\n\
    \    PrimeFloorTable(U n, T zero, Weight weight, Prefix prefix2,\n           \
    \         Size max_entries = 4'000'000)\n        : n_(n), root_(isqrt(n)), high_(n\
    \ / (root_ + 1)), zero_(std::move(zero)) {\n        const U total = root_ + high_;\n\
    \        if (total > max_entries || total > sum_.max_size())\n            throw\
    \ std::length_error(\"prime floor table budget exceeded\");\n        sum_.reserve(static_cast<Size>(total));\n\
    \        for (U i = 1; i <= high_; ++i) sum_.push_back(prefix2(n_ / i));\n   \
    \     for (U x = root_; x; --x) sum_.push_back(x == 1 ? zero_ : prefix2(x));\n\
    \n        std::vector<bool> composite(static_cast<Size>(root_) + 1);\n       \
    \ for (U p = 2; p <= root_; ++p) {\n            if (composite[p]) continue;\n\
    \            const U square = p * p;\n            if (square <= root_)\n     \
    \           for (U x = square; x <= root_; x += p) composite[x] = true;\n\n  \
    \          const T coeff = weight(p), before = sum_[total - (p - 1)];\n      \
    \      const U last = std::min(high_, n_ / square);\n            const U high_source\
    \ = std::min(last, high_ / p);\n            U i = 1;\n            for (; i <=\
    \ high_source; ++i)\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[i\
    \ * p - 1] - before);\n            for (; i <= last; ++i) {\n                const\
    \ U v = n_ / (i * p);\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[total\
    \ - v] - before);\n            }\n            for (U v = root_; v >= square; --v)\n\
    \                sum_[total - v] = sum_[total - v] - coeff * (sum_[total - v /\
    \ p] - before);\n        }\n    }\n\n    Size size() const { return sum_.size();\
    \ }\n\n    U quotient_at(Size i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    prime floor table index outside range\");\n        return i < high_ ? n_ / (i\
    \ + 1) : high_ + root_ - i;\n    }\n\n    T at(U v) const {\n        if (!v) return\
    \ zero_;\n        if (v <= root_) return sum_[high_ + root_ - v];\n        const\
    \ U i = n_ / v;\n        if (!i || i > high_ || n_ / i != v)\n            throw\
    \ std::out_of_range(\"value is not a prime floor table quotient\");\n        return\
    \ sum_[i - 1];\n    }\n};\n\ninline std::uint64_t prime_count(std::uint64_t n,\
    \ std::size_t max_entries = 4'000'000) {\n    using U = std::uint64_t;\n    const\
    \ PrimeFloorTable<U> table(\n        n, 0, [](U) { return U(1); }, [](U v) { return\
    \ v - 1; }, max_entries);\n    return table.at(n);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFloorTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nclass PrimeFloorTable {\n    using U = std::uint64_t;\n \
    \   using Size = std::size_t;\n    U n_, root_, high_;\n    T zero_;\n    std::vector<T>\
    \ sum_;\n\n    static U isqrt(U n) {\n        U l = 0, r = U(1) << 32;\n     \
    \   while (r - l > 1) {\n            const U mid = l + (r - l) / 2;\n        \
    \    if (mid <= n / mid) l = mid;\n            else r = mid;\n        }\n    \
    \    return l;\n    }\n\npublic:\n    // weight is completely multiplicative;\
    \ prefix2(x) is sum_{2<=j<=x} weight(j).\n    template<class Weight, class Prefix>\n\
    \    PrimeFloorTable(U n, T zero, Weight weight, Prefix prefix2,\n           \
    \         Size max_entries = 4'000'000)\n        : n_(n), root_(isqrt(n)), high_(n\
    \ / (root_ + 1)), zero_(std::move(zero)) {\n        const U total = root_ + high_;\n\
    \        if (total > max_entries || total > sum_.max_size())\n            throw\
    \ std::length_error(\"prime floor table budget exceeded\");\n        sum_.reserve(static_cast<Size>(total));\n\
    \        for (U i = 1; i <= high_; ++i) sum_.push_back(prefix2(n_ / i));\n   \
    \     for (U x = root_; x; --x) sum_.push_back(x == 1 ? zero_ : prefix2(x));\n\
    \n        std::vector<bool> composite(static_cast<Size>(root_) + 1);\n       \
    \ for (U p = 2; p <= root_; ++p) {\n            if (composite[p]) continue;\n\
    \            const U square = p * p;\n            if (square <= root_)\n     \
    \           for (U x = square; x <= root_; x += p) composite[x] = true;\n\n  \
    \          const T coeff = weight(p), before = sum_[total - (p - 1)];\n      \
    \      const U last = std::min(high_, n_ / square);\n            const U high_source\
    \ = std::min(last, high_ / p);\n            U i = 1;\n            for (; i <=\
    \ high_source; ++i)\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[i\
    \ * p - 1] - before);\n            for (; i <= last; ++i) {\n                const\
    \ U v = n_ / (i * p);\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[total\
    \ - v] - before);\n            }\n            for (U v = root_; v >= square; --v)\n\
    \                sum_[total - v] = sum_[total - v] - coeff * (sum_[total - v /\
    \ p] - before);\n        }\n    }\n\n    Size size() const { return sum_.size();\
    \ }\n\n    U quotient_at(Size i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    prime floor table index outside range\");\n        return i < high_ ? n_ / (i\
    \ + 1) : high_ + root_ - i;\n    }\n\n    T at(U v) const {\n        if (!v) return\
    \ zero_;\n        if (v <= root_) return sum_[high_ + root_ - v];\n        const\
    \ U i = n_ / v;\n        if (!i || i > high_ || n_ / i != v)\n            throw\
    \ std::out_of_range(\"value is not a prime floor table quotient\");\n        return\
    \ sum_[i - 1];\n    }\n};\n\ninline std::uint64_t prime_count(std::uint64_t n,\
    \ std::size_t max_entries = 4'000'000) {\n    using U = std::uint64_t;\n    const\
    \ PrimeFloorTable<U> table(\n        n, 0, [](U) { return U(1); }, [](U v) { return\
    \ v - 1; }, max_entries);\n    return table.at(n);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PrimeFloorTable.hpp
  requiredBy:
  - tests/prime_floor_table.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
  - verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
documentation_of: daily/math/PrimeFloorTable.hpp
layout: document
title: "\u5546\u5217\u306B\u304A\u3051\u308B\u7D20\u6570\u306E\u91CD\u307F\u4ED8\u304D\
  \u7D2F\u7A4D\u548C"
---

## 問題

整数 $N\ge 0$ と完全乗法的な重みに対して、$1\le i\le N$ の相異なる商 $v=\lfloor N/i\rfloor$ ごとに、$v$ 以下の素数の重みの和を求める。

## API

`eez::daily::PrimeFloorTable<T>(n, zero, weight, prefix2, max_entries=4'000'000)` で構築します。
n と照会値は `uint64_t`、T は重みの係数型で、加減算・乗算が必要です。係数型そのものではなく、異なる整数に対する重みの付け方が完全乗法的である必要があります。
`weight(k)` は重み w(k)、`prefix2(v)` は 2 から v までの重みの累積和を返してください。
`w(a*b)=w(a)*w(b)` が任意の正整数 a,b で必要です。互いに素な場合だけの乗法性では使えません。

- `size()`：表に格納する正の商の個数。
- `quotient_at(i)`：降順で第 i 番目（0-index）の商。
- `at(v)`：v 以下の素数の重み和。正の商でない v や添字範囲外は `std::out_of_range` です。
  `at(0)` は格納件数に含まれない特例で `zero`（加法単位元）を返します。$N\ge1$ では `at(1)` も `zero`。$N=0$ では表は空です。
- `prime_count(n, max_entries=4'000'000)`：全ての重みを1とした場合の、n 以下の素数の個数。
- 表が予算を超える場合は割り当て前に `std::length_error` を送出します。

```cpp
#include "daily/math/PrimeFloorTable.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using U = std::uint64_t;
    const eez::daily::PrimeFloorTable<U> table(100, 0,
        [](U p) { return p; },
        [](U v) { return v*(v+1)/2-1; }); // この小さい例での 2+...+v
    assert(table.at(100) == 1060);
    assert(table.at(10) == 17 && table.at(0) == 0);
    assert(eez::daily::prime_count(100) == 25);
}
```

## アルゴリズムと計算量

全整数の重み和から始め、小さい素数 p から順に、最小素因数が p となる合成数の重みを引きます。
v が p² 以上のとき、差し引く重みは `w(p)*(g(floor(v/p))-g(p-1))` です。
v が商なら `floor(v/p)` も商であり、v を降順に更新すれば同じ段の更新前の値を参照できます。
素数の判定には別の篩を使うため、係数環で重みが0になる場合でも正しく動作します。

メモリは O(√n)、時間は O(n^(3/4)) 環演算と、各商の `prefix2`・各小素数の `weight` の計算時間です。
構築後の照会は O(1) です。係数環での除算は不要です。

検証：[Counting Primes](https://judge.yosupo.jp/problem/counting_primes)。
重み付きの各商の照会は別のエラトステネスの篩と比較します。
