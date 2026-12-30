---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPaintOrderOmissions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPaintOrderOmissions.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoPaintOrderOmissions.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPaintOrderOmissions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPaintOrderOmissions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PaintOmissionPair {\n  int covered, first, second;\n};\ninline PaintOmissionPair\
    \ two_paint_order_omissions(int n,\n                                         \
    \          const std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0 || a.size() < 2) {\n    throw std::invalid_argument(\"domain or number of\
    \ orders invalid\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2) {\n\
    \    throw std::length_error(\"domain too large\");\n  }\n  std::vector<int> diff(n\
    \ + 1), once(n + 1), twice(n + 1);\n  for (auto [l, r] : a) {\n    if (l < 0 ||\
    \ r > n || r <= l) {\n      throw std::invalid_argument(\"paint range\");\n  \
    \  }\n    ++diff[l];\n    --diff[r];\n  }\n  int c = 0, base = 0;\n  for (int\
    \ i = 0; i < n; ++i) {\n    c += diff[i];\n    base += (c > 0);\n    once[i +\
    \ 1] = once[i] + (c == 1);\n    twice[i + 1] = twice[i] + (c == 2);\n  }\n  PaintOmissionPair\
    \ best{-1, 0, 1};\n  for (int i = 0; i < (int)a.size(); ++i) {\n    for (int j\
    \ = 0; j < i; ++j) {\n      auto [l, r] = a[i];\n      auto [u, v] = a[j];\n \
    \     int x = std::max(l, u), y = std::min(r, v);\n      int rem =\n         \
    \ base - (once[r] - once[l]) - (once[v] - once[u]) - (x < y ? twice[y] - twice[x]\
    \ : 0);\n      if (rem > best.covered) {\n        best = {rem, j, i};\n      }\n\
    \    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPaintOrderOmissions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPaintOrderOmissions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PaintOmissionPair {\n  int covered, first, second;\n};\ninline PaintOmissionPair\
    \ two_paint_order_omissions(int n,\n                                         \
    \          const std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0 || a.size() < 2) {\n    throw std::invalid_argument(\"domain or number of\
    \ orders invalid\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2) {\n\
    \    throw std::length_error(\"domain too large\");\n  }\n  std::vector<int> diff(n\
    \ + 1), once(n + 1), twice(n + 1);\n  for (auto [l, r] : a) {\n    if (l < 0 ||\
    \ r > n || r <= l) {\n      throw std::invalid_argument(\"paint range\");\n  \
    \  }\n    ++diff[l];\n    --diff[r];\n  }\n  int c = 0, base = 0;\n  for (int\
    \ i = 0; i < n; ++i) {\n    c += diff[i];\n    base += (c > 0);\n    once[i +\
    \ 1] = once[i] + (c == 1);\n    twice[i + 1] = twice[i] + (c == 2);\n  }\n  PaintOmissionPair\
    \ best{-1, 0, 1};\n  for (int i = 0; i < (int)a.size(); ++i) {\n    for (int j\
    \ = 0; j < i; ++j) {\n      auto [l, r] = a[i];\n      auto [u, v] = a[j];\n \
    \     int x = std::max(l, u), y = std::min(r, v);\n      int rem =\n         \
    \ base - (once[r] - once[l]) - (once[v] - once[u]) - (x < y ? twice[y] - twice[x]\
    \ : 0);\n      if (rem > best.covered) {\n        best = {rem, j, i};\n      }\n\
    \    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoPaintOrderOmissions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPaintOrderOmissions.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u3092\u3061\u3087\u3046\u30692\u500B\u524A\u9664\u3057\
  \u305F\u3068\u304D\u306E\u6700\u5927\u88AB\u8986\u70B9\u6570"
---

点列に塗る区間が複数与えられる。ちょうど二つの指示を取り消し、残る指示が一回以上塗る点の総数を最大化する。

## API

`eez::daily::two_paint_order_omissions(n,intervals)`

被覆点数と取り消す二つの0始まり指示番号。 指示は非空半開区間で、少なくとも二つ必要。重複区間を別指示として受け付ける。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M^2)$ 時間、$O(N)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoPaintOrderOmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_paint_order_omissions(5,{ {0,2},{1,4},{3,5} }); assert(p.covered==3);
}
~~~

## 成立する理由

一重被覆点は、それぞれの取り消す区間に入れば失われる。二重被覆点は、両方の共通部分にあるときだけ失われる。それ以外は残るので、被覆深さ別の累積和から各組の損失を定数時間で評価する。

**関連問題：** [CF1132C](https://codeforces.com/contest/1132/problem/C)
