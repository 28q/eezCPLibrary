---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveWinnerStaysTournament.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveWinnerStaysTournament.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdaptiveWinnerStaysTournament.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveWinnerStaysTournament.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline double adaptive_winner_stays_tournament(const\
    \ std::vector<std::vector<double>> &p,\n                                     \
    \          std::size_t target) {\n    auto n = p.size();\n    if (!n || n > 18\
    \ || target >= n)\n        throw std::invalid_argument(\"tournament size\");\n\
    \    for (const auto &v : p)\n        if (v.size() != n)\n            throw std::invalid_argument(\"\
    matrix\");\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j)\n            if (!(p[i][j] >= 0 && p[i][j] <= 1 && p[j][i]\
    \ >= 0 && p[j][i] <= 1 &&\n                  std::abs(p[i][j] + p[j][i] - 1) <=\
    \ 1e-9))\n                throw std::invalid_argument(\"probabilities\");\n  \
    \  unsigned end = 1u << n;\n    std::vector<double> d(std::size_t(end) * n);\n\
    \    d[target] = 1;\n    for (unsigned m = 1; m < end; ++m)\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            if (!(m >> i & 1)) {\n                double\
    \ best = 0;\n                for (auto s = m; s; s &= s - 1) {\n             \
    \       unsigned j = std::countr_zero(s);\n                    auto offset = std::size_t(m\
    \ ^ (1u << j)) * n;\n                    best = std::max(best, p[i][j] * d[offset\
    \ + i] + p[j][i] * d[offset + j]);\n                }\n                d[std::size_t(m)\
    \ * n + i] = best;\n            }\n    double best = 0;\n    for (std::size_t\
    \ i = 0; i < n; ++i)\n        best = std::max(best, d[std::size_t((end - 1) ^\
    \ (1u << i)) * n + i]);\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveWinnerStaysTournament.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveWinnerStaysTournament.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline double adaptive_winner_stays_tournament(const\
    \ std::vector<std::vector<double>> &p,\n                                     \
    \          std::size_t target) {\n    auto n = p.size();\n    if (!n || n > 18\
    \ || target >= n)\n        throw std::invalid_argument(\"tournament size\");\n\
    \    for (const auto &v : p)\n        if (v.size() != n)\n            throw std::invalid_argument(\"\
    matrix\");\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j)\n            if (!(p[i][j] >= 0 && p[i][j] <= 1 && p[j][i]\
    \ >= 0 && p[j][i] <= 1 &&\n                  std::abs(p[i][j] + p[j][i] - 1) <=\
    \ 1e-9))\n                throw std::invalid_argument(\"probabilities\");\n  \
    \  unsigned end = 1u << n;\n    std::vector<double> d(std::size_t(end) * n);\n\
    \    d[target] = 1;\n    for (unsigned m = 1; m < end; ++m)\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            if (!(m >> i & 1)) {\n                double\
    \ best = 0;\n                for (auto s = m; s; s &= s - 1) {\n             \
    \       unsigned j = std::countr_zero(s);\n                    auto offset = std::size_t(m\
    \ ^ (1u << j)) * n;\n                    best = std::max(best, p[i][j] * d[offset\
    \ + i] + p[j][i] * d[offset + j]);\n                }\n                d[std::size_t(m)\
    \ * n + i] = best;\n            }\n    double best = 0;\n    for (std::size_t\
    \ i = 0; i < n; ++i)\n        best = std::max(best, d[std::size_t((end - 1) ^\
    \ (1u << i)) * n + i]);\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdaptiveWinnerStaysTournament.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdaptiveWinnerStaysTournament.hpp
layout: document
title: "\u52DD\u8005\u5C45\u6B8B\u308A\u306E\u8A66\u5408\u3067\u6B21\u306E\u6311\u6226\
  \u8005\u3092\u9069\u5FDC\u7684\u306B\u9078\u3073\u3001\u6307\u5B9A\u9078\u624B\u306E\
  \u512A\u52DD\u78BA\u7387\u3092\u6700\u5927\u5316\u3059\u308B"
---

選手間の対戦勝率が既知。初戦の二人を選び、以降は結果を見て未出場者を一人ずつ勝者に対戦させる。 全員が出場した時点で指定選手が優勝する確率の最大を返す。

## API

`adaptive_winner_stays_tournament(win,target)`。1〜18人、両方向の勝率和は誤差 $10^{-9}$ 以内で1。

~~~cpp
#include "daily/algorithm/AdaptiveWinnerStaysTournament.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<double>>p{ {0,0.75},{0.25,0} };assert(adaptive_winner_stays_tournament(p,1)==0.25);
}
~~~

## 正当性と計算量

未出場集合と現勝者を状態とする。指名した選手との勝敗で残集合は確実に一人減るので、二つの次状態の期待値を比べ最も高い相手を選べばよい。初戦の片方を仮の勝者に選べば先発設定も含む。

時間 $O(N^2 2^N)$、空間 $O(N2^N)$。doubleで計算する。
