---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_15.cpp
    title: tests/sequence_transforms/range2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDequeHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDequeHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingDequeHarvest.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDequeHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDequeHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::string increasing_deque_harvest(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  int l = 0, r\
    \ = (int)a.size() - 1;\n  std::int64_t prev = std::numeric_limits<std::int64_t>::min();\n\
    \  std::string answer;\n  while (l <= r) {\n    bool L = a[l] > prev, R = a[r]\
    \ > prev;\n    if (!L && !R) {\n      break;\n    }\n    if (L && R && a[l] ==\
    \ a[r]) {\n      int x = l + 1, y = r - 1;\n      while (x <= r && a[x] > a[x\
    \ - 1]) {\n        ++x;\n      }\n      while (y >= l && a[y] > a[y + 1]) {\n\
    \        --y;\n      }\n      if (x - l >= r - y) {\n        answer.append(x -\
    \ l, 'L');\n      } else {\n        answer.append(r - y, 'R');\n      }\n    \
    \  break;\n    }\n    if (L && (!R || a[l] < a[r])) {\n      prev = a[l++];\n\
    \      answer += 'L';\n    } else {\n      prev = a[r--];\n      answer += 'R';\n\
    \    }\n  }\n  return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDequeHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDequeHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::string increasing_deque_harvest(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  int l = 0, r\
    \ = (int)a.size() - 1;\n  std::int64_t prev = std::numeric_limits<std::int64_t>::min();\n\
    \  std::string answer;\n  while (l <= r) {\n    bool L = a[l] > prev, R = a[r]\
    \ > prev;\n    if (!L && !R) {\n      break;\n    }\n    if (L && R && a[l] ==\
    \ a[r]) {\n      int x = l + 1, y = r - 1;\n      while (x <= r && a[x] > a[x\
    \ - 1]) {\n        ++x;\n      }\n      while (y >= l && a[y] > a[y + 1]) {\n\
    \        --y;\n      }\n      if (x - l >= r - y) {\n        answer.append(x -\
    \ l, 'L');\n      } else {\n        answer.append(r - y, 'R');\n      }\n    \
    \  break;\n    }\n    if (L && (!R || a[l] < a[r])) {\n      prev = a[l++];\n\
    \      answer += 'L';\n    } else {\n      prev = a[r--];\n      answer += 'R';\n\
    \    }\n  }\n  return answer;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingDequeHarvest.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingDequeHarvest.hpp
layout: document
title: "\u4E21\u7AEF\u304B\u3089\u53D6\u3063\u305F\u9806\u304C\u53B3\u5BC6\u5897\u52A0\
  \u306B\u306A\u308B\u6700\u9577\u306E\u53D6\u308A\u51FA\u3057\u5217"
---

整数列の左端か右端を一つずつ取り、取り出した値が狭義増加になるようにする。最大回数の取り方を求める。

## API

`eez::daily::increasing_deque_harvest(a)`

最長手順を L（左）と R（右）の文字列で返す。 負値・重複を許す。どちらからも続けられないと終了。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingDequeHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=increasing_deque_harvest({2,3,4,2}); assert(p=="LLL");
}
~~~

## 成立する理由

両端が異なれば、使えるうち小さい方を先にしても大きい方から始める続きは失われない。同値なら片方を取った後、反対の同値端は永久に使えないので、左右それぞれの増加する連続長を比較する。

**関連問題：** [CF1157C2](https://codeforces.com/contest/1157/problem/C2)
