---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EvenCommitteeTie.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenCommitteeTie.hpp
  bundledCode: "#line 2 \"daily/algorithm/EvenCommitteeTie.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenCommitteeTie.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct EvenCommitteePlan\
    \ {\n    long double probability = 0;\n    std::vector<std::size_t> members;\n\
    };\ninline EvenCommitteePlan even_committee_tie(std::span<const long double> p,\
    \ std::size_t k) {\n    if (k % 2 || k > p.size() || k > 1000)\n        throw\
    \ std::invalid_argument(\"even feasible committee <=1000\");\n    for (auto x\
    \ : p)\n        if (!(x >= 0 && x <= 1))\n            throw std::out_of_range(\"\
    probability\");\n    std::vector<std::size_t> ix(p.size());\n    std::iota(ix.begin(),\
    \ ix.end(), std::size_t(0));\n    std::sort(ix.begin(), ix.end(), [&](auto i,\
    \ auto j) { return p[i] < p[j]; });\n    auto pmf = [&](bool rev) {\n        std::vector<std::vector<long\
    \ double>> f(k + 1, std::vector<long double>(k / 2 + 1));\n        f[0][0] = 1;\n\
    \        for (std::size_t i = 0; i < k; ++i) {\n            auto q = p[ix[rev\
    \ ? ix.size() - 1 - i : i]];\n            for (std::size_t j = 0; j <= k / 2;\
    \ ++j)\n                f[i + 1][j] = f[i][j] * (1 - q) + (j ? f[i][j - 1] * q\
    \ : 0);\n        }\n        return f;\n    };\n    auto a = pmf(false), b = pmf(true);\n\
    \    long double hi = -1;\n    std::size_t choose = 0;\n    for (std::size_t i\
    \ = 0; i <= k; ++i) {\n        long double prob = 0;\n        for (std::size_t\
    \ j = 0; j <= k / 2; ++j)\n            prob += a[i][j] * b[k - i][k / 2 - j];\n\
    \        if (prob > hi) {\n            hi = prob;\n            choose = i;\n \
    \       }\n    }\n    EvenCommitteePlan z;\n    z.probability = hi;\n    z.members.insert(z.members.end(),\
    \ ix.begin(), ix.begin() + choose);\n    z.members.insert(z.members.end(), ix.end()\
    \ - (k - choose), ix.end());\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenCommitteeTie.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EvenCommitteeTie.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct EvenCommitteePlan\
    \ {\n    long double probability = 0;\n    std::vector<std::size_t> members;\n\
    };\ninline EvenCommitteePlan even_committee_tie(std::span<const long double> p,\
    \ std::size_t k) {\n    if (k % 2 || k > p.size() || k > 1000)\n        throw\
    \ std::invalid_argument(\"even feasible committee <=1000\");\n    for (auto x\
    \ : p)\n        if (!(x >= 0 && x <= 1))\n            throw std::out_of_range(\"\
    probability\");\n    std::vector<std::size_t> ix(p.size());\n    std::iota(ix.begin(),\
    \ ix.end(), std::size_t(0));\n    std::sort(ix.begin(), ix.end(), [&](auto i,\
    \ auto j) { return p[i] < p[j]; });\n    auto pmf = [&](bool rev) {\n        std::vector<std::vector<long\
    \ double>> f(k + 1, std::vector<long double>(k / 2 + 1));\n        f[0][0] = 1;\n\
    \        for (std::size_t i = 0; i < k; ++i) {\n            auto q = p[ix[rev\
    \ ? ix.size() - 1 - i : i]];\n            for (std::size_t j = 0; j <= k / 2;\
    \ ++j)\n                f[i + 1][j] = f[i][j] * (1 - q) + (j ? f[i][j - 1] * q\
    \ : 0);\n        }\n        return f;\n    };\n    auto a = pmf(false), b = pmf(true);\n\
    \    long double hi = -1;\n    std::size_t choose = 0;\n    for (std::size_t i\
    \ = 0; i <= k; ++i) {\n        long double prob = 0;\n        for (std::size_t\
    \ j = 0; j <= k / 2; ++j)\n            prob += a[i][j] * b[k - i][k / 2 - j];\n\
    \        if (prob > hi) {\n            hi = prob;\n            choose = i;\n \
    \       }\n    }\n    EvenCommitteePlan z;\n    z.probability = hi;\n    z.members.insert(z.members.end(),\
    \ ix.begin(), ix.begin() + choose);\n    z.members.insert(z.members.end(), ix.end()\
    \ - (k - choose), ix.end());\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EvenCommitteeTie.hpp
  requiredBy:
  - tests/multiset_expansion_19_samples.cpp
  - tests/multiset_expansion_19.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EvenCommitteeTie.hpp
layout: document
title: "\u72EC\u7ACB\u306B\u6295\u7968\u3059\u308B\u4EBA\u304B\u3089\u5076\u6570\u4EBA\
  \u3092\u9078\u3073\u8CDB\u5426\u304C\u540C\u6570\u306B\u306A\u308B\u78BA\u7387\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

各人の賛成確率が既知で投票は互いに独立である。ちょうど偶数 $K$ 人を選んで一人一票を投じる。 賛否同数となる最大確率と選んだ元添字を返す。

## API

`even_committee_tie(probabilities,k)`。$K$ は偶数かつ人数以下、$K\le 1000$。空委員会は確率1。

~~~cpp
#include "daily/algorithm/EvenCommitteeTie.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<long double>a{0,0.5L,1}; auto z=even_committee_tie(a,2); assert(z.probability==1 && z.members.size()==2);
}
~~~

## 正当性と計算量

ほかの選択を固定すると同票確率は選ぶ一人の賛成率の一次関数なので、残り全候補の端点のどちらかに置き換えても下がらない。固定した端を除いてこれを繰り返すと、最小側 $i$ 人と最大側 $K-i$ 人を合わせる最適解がある。それぞれの接頭辞について賛成人数分布をDPし、和が $K/2$ になる項を足す。

人数 $N$ に対し時間 $O(N\log N+K^2)$、空間 $O(N+K^2)$。
