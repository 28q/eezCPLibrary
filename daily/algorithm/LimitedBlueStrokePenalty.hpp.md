---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedBlueStrokePenalty.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedBlueStrokePenalty.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedBlueStrokePenalty.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedBlueStrokePenalty.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedBlueStrokePenalty.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BlueStrokePlan {\n  int penalty;\n  std::vector<std::pair<int, int>>\
    \ strokes;\n};\ninline BlueStrokePlan limited_blue_stroke_penalty(const std::vector<int>\
    \ &a,\n                                                  const std::vector<int>\
    \ &penalty, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != penalty.size() || k < 0) {\n    throw std::invalid_argument(\"invalid costs\
    \ or stroke count\");\n  }\n  int high = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if ((a[i] != 0 && a[i] != 1) || penalty[i] < 0) {\n      throw std::invalid_argument(\"\
    invalid color or penalty\");\n    }\n    high = std::max(high, penalty[i]);\n\
    \  }\n  auto scan = [&](int t, std::vector<std::pair<int, int>> *out) {\n    int\
    \ count = 0, l = -1, r = -1;\n    for (int i = 0; i <= (int)a.size(); ++i) {\n\
    \      if (i == (int)a.size() || (!a[i] && penalty[i] > t)) {\n        if (l >=\
    \ 0) {\n          ++count;\n          if (out) {\n            out->emplace_back(l,\
    \ r + 1);\n          }\n          l = -1;\n        }\n      } else if (a[i] &&\
    \ penalty[i] > t) {\n        if (l < 0) {\n          l = i;\n        }\n     \
    \   r = i;\n      }\n    }\n    return count;\n  };\n  int low = 0;\n  while (low\
    \ < high) {\n    int mid = low + (high - low) / 2;\n    if (scan(mid, nullptr)\
    \ <= k) {\n      high = mid;\n    } else {\n      low = mid + 1;\n    }\n  }\n\
    \  BlueStrokePlan z{low, {}};\n  scan(low, &z.strokes);\n  return z;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedBlueStrokePenalty.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedBlueStrokePenalty.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BlueStrokePlan {\n  int penalty;\n  std::vector<std::pair<int, int>>\
    \ strokes;\n};\ninline BlueStrokePlan limited_blue_stroke_penalty(const std::vector<int>\
    \ &a,\n                                                  const std::vector<int>\
    \ &penalty, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != penalty.size() || k < 0) {\n    throw std::invalid_argument(\"invalid costs\
    \ or stroke count\");\n  }\n  int high = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if ((a[i] != 0 && a[i] != 1) || penalty[i] < 0) {\n      throw std::invalid_argument(\"\
    invalid color or penalty\");\n    }\n    high = std::max(high, penalty[i]);\n\
    \  }\n  auto scan = [&](int t, std::vector<std::pair<int, int>> *out) {\n    int\
    \ count = 0, l = -1, r = -1;\n    for (int i = 0; i <= (int)a.size(); ++i) {\n\
    \      if (i == (int)a.size() || (!a[i] && penalty[i] > t)) {\n        if (l >=\
    \ 0) {\n          ++count;\n          if (out) {\n            out->emplace_back(l,\
    \ r + 1);\n          }\n          l = -1;\n        }\n      } else if (a[i] &&\
    \ penalty[i] > t) {\n        if (l < 0) {\n          l = i;\n        }\n     \
    \   r = i;\n      }\n    }\n    return count;\n  };\n  int low = 0;\n  while (low\
    \ < high) {\n    int mid = low + (high - low) / 2;\n    if (scan(mid, nullptr)\
    \ <= k) {\n      high = mid;\n    } else {\n      low = mid + 1;\n    }\n  }\n\
    \  BlueStrokePlan z{low, {}};\n  scan(low, &z.strokes);\n  return z;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LimitedBlueStrokePenalty.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedBlueStrokePenalty.hpp
layout: document
title: "\u4E8C\u5024\u5217\u3078\u306E\u533A\u9593\u4EE3\u51651\u3092\u9AD8\u3005\
  \ K \u56DE\u884C\u3046\u6700\u5927\u4E0D\u4E00\u81F4\u91CD\u307F\u306E\u6700\u5C0F\
  \u5316"
---

初期値0の列に対し、区間の全点を1にする操作を高々 K 回行う。目標二値列と異なる位置に指定の罰則重みがあるとき、その最大値を最小化する。

## API

`eez::daily::limited_blue_stroke_penalty(target,penalty,k)`

最小の最大罰と、塗る半開区間の列。 目標色は0が赤・1が青、罰は非負。すべて一致するか誤りが零罰だけなら値零。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+2))$ 時間、出力以外は $O(1)$ 空間（$V$ は最大罰）。

## 使用例

~~~cpp
#include "daily/algorithm/LimitedBlueStrokePenalty.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=limited_blue_stroke_penalty({1,0,1},{7,2,9},1); assert(p.penalty==2 && p.strokes.size()==1);
}
~~~

## 成立する理由

罰の候補 $t$ を決めれば、それより高い罰の点だけ指定色を守ればよい。必須赤をまたぐ一筆は不可で、赤の間の必須青は一筆でまとめて塗れる。必要筆数が単調なので二分する。

**関連問題：** [CF2070C](https://codeforces.com/contest/2070/problem/C)
