---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixSolventRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixSolventRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixSolventRetention.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixSolventRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixSolventRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<int> prefix_solvent_retention(const\
    \ std::vector<int> &a, int initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (initial\
    \ < 0) {\n    throw std::invalid_argument(\"negative initial balance\");\n  }\n\
    \  std::int64_t balance = initial;\n  std::priority_queue<std::pair<std::int64_t,\
    \ int>> cost;\n  std::vector<bool> keep(a.size(), true);\n  for (int i = 0; i\
    \ < static_cast<int>(a.size()); ++i) {\n    balance += a[i];\n    if (a[i] < 0)\
    \ {\n      cost.emplace(-std::int64_t(a[i]), i);\n    }\n    if (balance < 0)\
    \ {\n      int j = cost.top().second;\n      cost.pop();\n      balance -= a[j];\n\
    \      keep[j] = false;\n    }\n  }\n  std::vector<int> out;\n  for (int i = 0;\
    \ i < static_cast<int>(a.size()); ++i) {\n    if (keep[i]) {\n      out.push_back(i);\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixSolventRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixSolventRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<int> prefix_solvent_retention(const\
    \ std::vector<int> &a, int initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (initial\
    \ < 0) {\n    throw std::invalid_argument(\"negative initial balance\");\n  }\n\
    \  std::int64_t balance = initial;\n  std::priority_queue<std::pair<std::int64_t,\
    \ int>> cost;\n  std::vector<bool> keep(a.size(), true);\n  for (int i = 0; i\
    \ < static_cast<int>(a.size()); ++i) {\n    balance += a[i];\n    if (a[i] < 0)\
    \ {\n      cost.emplace(-std::int64_t(a[i]), i);\n    }\n    if (balance < 0)\
    \ {\n      int j = cost.top().second;\n      cost.pop();\n      balance -= a[j];\n\
    \      keep[j] = false;\n    }\n  }\n  std::vector<int> out;\n  for (int i = 0;\
    \ i < static_cast<int>(a.size()); ++i) {\n    if (keep[i]) {\n      out.push_back(i);\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixSolventRetention.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixSolventRetention.hpp
layout: document
title: "\u7D2F\u7A4D\u6B8B\u9AD8\u3092\u8CA0\u306B\u305B\u305A\u6700\u5927\u500B\u6570\
  \u306E\u5897\u6E1B\u3092\u63A1\u7528\u3059\u308B"
---

符号付きの増減列を左から処理し、各値を採用するか飛ばす。すべての時点で残高を非負に保ちながら採用できる最大の個数を求める。

## API

`eez::daily::prefix_solvent_retention(a, initial = 0)`

最大個数を達成する位置の昇順リスト。 初期資金は非負の int。負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixSolventRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(prefix_solvent_retention({4,-4,1,-3,1,-3}).size()==5);
}
~~~

## 成立する理由

各候補をいったん残し、残高が負になった時だけ、これまで残した中で最大の支出を一つ外す。新しい要素を外せば直前の状態に戻れるので一個で十分である。これは支出を処理順の期限までに収める最大件数スケジューリングに等しい。全ての非負収入は残し、支出だけを仕事とすれば各期限はその時点までの収入合計であり、超過時に最長仕事を外す交換法が適用できる。

**関連問題：** [CF1526C2](https://codeforces.com/problemset/problem/1526/C2)
