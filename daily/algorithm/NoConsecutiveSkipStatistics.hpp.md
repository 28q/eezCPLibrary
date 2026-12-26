---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_16.cpp
    title: tests/sequence_transforms/range2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoConsecutiveSkipStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoConsecutiveSkipStatistics.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoConsecutiveSkipStatistics.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoConsecutiveSkipStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoConsecutiveSkipStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct NoSkipStatistics {\n  long double average;\n  int median;\n  std::vector<int>\
    \ average_indices, median_indices;\n};\ninline NoSkipStatistics no_consecutive_skip_statistics(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty sequence\");\n  }\n  int n = (int)a.size();\n\
    \  auto best = [&](auto weight, bool restore) {\n    using T = long double;\n\
    \    T take = 0, skip = -std::numeric_limits<T>::infinity();\n    std::vector<bool>\
    \ came;\n    if (restore) {\n      came.resize(n);\n    }\n    for (int i = 0;\
    \ i < n; ++i) {\n      bool from = take >= skip;\n      T next = (from ? take\
    \ : skip) + weight(a[i]);\n      if (restore) {\n        came[i] = from;\n   \
    \   }\n      skip = take;\n      take = next;\n    }\n    bool yes = n == 1 ||\
    \ take >= skip;\n    T value = yes ? take : skip;\n    std::vector<int> pick;\n\
    \    if (restore) {\n      for (int i = n; i-- > 0;) {\n        if (yes) {\n \
    \         pick.push_back(i);\n          yes = came[i];\n        } else {\n   \
    \       yes = true;\n        }\n      }\n      std::reverse(pick.begin(), pick.end());\n\
    \    }\n    return std::pair(value, std::move(pick));\n  };\n  auto [lo, hi] =\
    \ std::minmax_element(a.begin(), a.end());\n  long double lower = *lo, upper =\
    \ *hi;\n  for (int iter = 0; iter < 70; ++iter) {\n    long double m = (lower\
    \ + upper) / 2;\n    if (best([&](int x) { return x - m; }, false).first >= 0)\
    \ {\n      lower = m;\n    } else {\n      upper = m;\n    }\n  }\n  auto ap =\
    \ best([&](int x) { return x - lower; }, true).second;\n  std::int64_t sum = 0;\n\
    \  for (int i : ap) {\n    sum += a[i];\n  }\n  auto values = a;\n  std::sort(values.begin(),\
    \ values.end());\n  int l = 0, r = n;\n  while (r - l > 1) {\n    int m = l +\
    \ (r - l) / 2;\n    if (best([&](int x) { return x >= values[m] ? 1 : -1; }, false).first\
    \ > 0) {\n      l = m;\n    } else {\n      r = m;\n    }\n  }\n  int med = values[l];\n\
    \  auto mp = best([&](int x) { return x >= med ? 1 : -1; }, true).second;\n  return\
    \ {static_cast<long double>(sum) / ap.size(), med, std::move(ap), std::move(mp)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoConsecutiveSkipStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoConsecutiveSkipStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct NoSkipStatistics {\n  long double average;\n  int median;\n  std::vector<int>\
    \ average_indices, median_indices;\n};\ninline NoSkipStatistics no_consecutive_skip_statistics(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty sequence\");\n  }\n  int n = (int)a.size();\n\
    \  auto best = [&](auto weight, bool restore) {\n    using T = long double;\n\
    \    T take = 0, skip = -std::numeric_limits<T>::infinity();\n    std::vector<bool>\
    \ came;\n    if (restore) {\n      came.resize(n);\n    }\n    for (int i = 0;\
    \ i < n; ++i) {\n      bool from = take >= skip;\n      T next = (from ? take\
    \ : skip) + weight(a[i]);\n      if (restore) {\n        came[i] = from;\n   \
    \   }\n      skip = take;\n      take = next;\n    }\n    bool yes = n == 1 ||\
    \ take >= skip;\n    T value = yes ? take : skip;\n    std::vector<int> pick;\n\
    \    if (restore) {\n      for (int i = n; i-- > 0;) {\n        if (yes) {\n \
    \         pick.push_back(i);\n          yes = came[i];\n        } else {\n   \
    \       yes = true;\n        }\n      }\n      std::reverse(pick.begin(), pick.end());\n\
    \    }\n    return std::pair(value, std::move(pick));\n  };\n  auto [lo, hi] =\
    \ std::minmax_element(a.begin(), a.end());\n  long double lower = *lo, upper =\
    \ *hi;\n  for (int iter = 0; iter < 70; ++iter) {\n    long double m = (lower\
    \ + upper) / 2;\n    if (best([&](int x) { return x - m; }, false).first >= 0)\
    \ {\n      lower = m;\n    } else {\n      upper = m;\n    }\n  }\n  auto ap =\
    \ best([&](int x) { return x - lower; }, true).second;\n  std::int64_t sum = 0;\n\
    \  for (int i : ap) {\n    sum += a[i];\n  }\n  auto values = a;\n  std::sort(values.begin(),\
    \ values.end());\n  int l = 0, r = n;\n  while (r - l > 1) {\n    int m = l +\
    \ (r - l) / 2;\n    if (best([&](int x) { return x >= values[m] ? 1 : -1; }, false).first\
    \ > 0) {\n      l = m;\n    } else {\n      r = m;\n    }\n  }\n  int med = values[l];\n\
    \  auto mp = best([&](int x) { return x >= med ? 1 : -1; }, true).second;\n  return\
    \ {static_cast<long double>(sum) / ap.size(), med, std::move(ap), std::move(mp)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoConsecutiveSkipStatistics.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoConsecutiveSkipStatistics.hpp
layout: document
title: "\u9023\u7D9A\u4E8C\u70B9\u3092\u3068\u3082\u306B\u6368\u3066\u305A\u306B\u6B8B\
  \u3059\u5217\u306E\u5E73\u5747\u30FB\u4E2D\u592E\u5024\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

整数列から非空な部分列を選ぶ。元の任意の隣接二点から少なくとも一方を残す条件で、残存値の平均と下側中央値をそれぞれ最大化する。

## API

`eez::daily::no_consecutive_skip_statistics(a)`

最大下側中央値とその添字列、最大平均の近似とその実現添字列。二つは別々に最適化する。 入力は非空。中央値は偶数長で小さい側、平均は long double の数値近似（厳密有理数ではない）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 固定70回の平均探索と中央値の値域探索で $O(N(70+\log N))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoConsecutiveSkipStatistics.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=no_consecutive_skip_statistics({1,9,1}); assert(p.median==9 && p.average==9);
}
~~~

## 成立する理由

平均の候補を引いた重みの総和が非負となるか、二連続スキップ禁止の二状態DPで調べる。中央値候補では値以上を +1、それ未満を -1 として総和が厳密に正になることが必要十分。各目的で別々の親を追跡する。

**関連問題：** [ABC236E](https://atcoder.jp/contests/abc236/tasks/abc236_e)
