---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_10.cpp
    title: tests/sequence_transforms/range2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalChampionEliminations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalChampionEliminations.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalChampionEliminations.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalChampionEliminations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalChampionEliminations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ChampionRound {\n  int left, right, champion;\n};\ninline std::vector<int>\
    \ interval_champion_eliminations(int n, const std::vector<ChampionRound> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n < 0) {\n\
    \    throw std::invalid_argument(\"negative count\");\n  }\n  if (n > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many positions\");\n  }\n  std::set<int>\
    \ live;\n  for (int i = 0; i < n; ++i) {\n    live.emplace_hint(live.end(), i);\n\
    \  }\n  std::vector<int> by(n, -1);\n  for (auto [l, r, c] : a) {\n    if (l <\
    \ 0 || r > n || l > c || c >= r || by[c] != -1) {\n      throw std::invalid_argument(\"\
    invalid round or eliminated champion\");\n    }\n    for (auto it = live.lower_bound(l);\
    \ it != live.end() && *it < r;) {\n      if (*it == c) {\n        ++it;\n    \
    \  } else {\n        by[*it] = c;\n        it = live.erase(it);\n      }\n   \
    \ }\n  }\n  return by;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalChampionEliminations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalChampionEliminations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ChampionRound {\n  int left, right, champion;\n};\ninline std::vector<int>\
    \ interval_champion_eliminations(int n, const std::vector<ChampionRound> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n < 0) {\n\
    \    throw std::invalid_argument(\"negative count\");\n  }\n  if (n > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many positions\");\n  }\n  std::set<int>\
    \ live;\n  for (int i = 0; i < n; ++i) {\n    live.emplace_hint(live.end(), i);\n\
    \  }\n  std::vector<int> by(n, -1);\n  for (auto [l, r, c] : a) {\n    if (l <\
    \ 0 || r > n || l > c || c >= r || by[c] != -1) {\n      throw std::invalid_argument(\"\
    invalid round or eliminated champion\");\n    }\n    for (auto it = live.lower_bound(l);\
    \ it != live.end() && *it < r;) {\n      if (*it == c) {\n        ++it;\n    \
    \  } else {\n        by[*it] = c;\n        it = live.erase(it);\n      }\n   \
    \ }\n  }\n  return by;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalChampionEliminations.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalChampionEliminations.hpp
layout: document
title: "\u5404\u533A\u9593\u3067\u4E00\u4EBA\u4EE5\u5916\u306E\u751F\u5B58\u70B9\u3092\
  \u6D88\u3057\u3001\u6700\u521D\u306B\u6D88\u3057\u305F\u4EE3\u8868\u3092\u8A18\u9332"
---

順番に与えられる半開区間で、その時点の生存点のうち指定の代表一人以外を消す。各位置を初めて消した代表を求める。

## API

`eez::daily::interval_champion_eliminations(n, rounds)`

位置ごとの代表の元添字。最後まで消えない点は $-1$。 各 `ChampionRound{left,right,champion}` は区間内の生存代表を指定する。無効な指定は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 回の操作で時間 $O((N+M)\log(N+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalChampionEliminations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=interval_champion_eliminations(4,{ {0,3,1},{1,4,3} }); assert(v==std::vector<int>({1,3,1,-1}));
}
~~~

## 成立する理由

生存点だけを順序集合に置き、区間の最左候補から走査する。消去した点は以後集合にないので二度処理することはなく、代表を飛ばす追加走査も一ラウンド一回だけである。

**関連問題：** [CF356A](https://codeforces.com/problemset/problem/356/A)
