---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorGroupSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorGroupSpectrum.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctColorGroupSpectrum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorGroupSpectrum.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> distinct_color_group_spectrum(std::span<const\
    \ std::uint32_t> counts,\n                                                   \
    \             std::uint32_t mod = 998244353) {\n    if (!mod)\n        throw std::invalid_argument(\"\
    zero modulus\");\n    unsigned n = 0;\n    for (auto f : counts) {\n        if\
    \ (f > 5000 - n)\n            throw std::length_error(\"team DP\");\n        n\
    \ += f;\n    }\n    std::vector<std::uint32_t> d(n + 1);\n    d[0] = 1 % mod;\n\
    \    unsigned t = 0;\n    for (auto f : counts)\n        for (unsigned s = 0;\
    \ s < f; ++s) {\n            ++t;\n            for (unsigned j = t; j > 0; --j)\n\
    \                d[j] =\n                    static_cast<std::uint32_t>((d[j -\
    \ 1] + std::uint64_t(d[j]) * (j > s ? j - s : 0)) % mod);\n            d[0] =\
    \ 0;\n        }\n    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorGroupSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorGroupSpectrum.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> distinct_color_group_spectrum(std::span<const\
    \ std::uint32_t> counts,\n                                                   \
    \             std::uint32_t mod = 998244353) {\n    if (!mod)\n        throw std::invalid_argument(\"\
    zero modulus\");\n    unsigned n = 0;\n    for (auto f : counts) {\n        if\
    \ (f > 5000 - n)\n            throw std::length_error(\"team DP\");\n        n\
    \ += f;\n    }\n    std::vector<std::uint32_t> d(n + 1);\n    d[0] = 1 % mod;\n\
    \    unsigned t = 0;\n    for (auto f : counts)\n        for (unsigned s = 0;\
    \ s < f; ++s) {\n            ++t;\n            for (unsigned j = t; j > 0; --j)\n\
    \                d[j] =\n                    static_cast<std::uint32_t>((d[j -\
    \ 1] + std::uint64_t(d[j]) * (j > s ? j - s : 0)) % mod);\n            d[0] =\
    \ 0;\n        }\n    return d;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctColorGroupSpectrum.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctColorGroupSpectrum.hpp
layout: document
title: "\u540C\u8272\u3092\u540C\u3058\u73ED\u306B\u5165\u308C\u306A\u3044\u30E9\u30D9\
  \u30EB\u4ED8\u304D\u500B\u4EBA\u306E\u73ED\u5206\u3051\u3092\u3001\u5168\u73ED\u6570\
  \u306B\u3064\u3044\u3066\u6570\u3048\u308B"
---

色ごとの人数が与えられる。人は区別し、同一色から各班に入る人数は高々一人とする。班には名前がなく空班は作らない。 班数ごとの相異なる分割数を指定した法で返す。

## API

`distinct_color_group_spectrum(counts,mod=998244353)`。総人数5000以下。合成数を含む正の32ビット法。

~~~cpp
#include "daily/algorithm/DistinctColorGroupSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,2};auto a=distinct_color_group_spectrum(c);assert(a[1]==0 && a[2]==2 && a[3]==4 && a[4]==1);
}
~~~

## 正当性と計算量

同色の人を連続して処理する。同色の先行者が $s$ 人なら既に相異なる $s$ 班が埋まっている。現在 $j$ 班からは既存の $j-s$ 班のどれかに加わるか、新しい一班を作る。各完成分割では最新の人を取り除く逆操作が一意。

色数 $C$、総人数 $N$ に対し時間 $O(C+N^2)$、空間 $O(N)$。
