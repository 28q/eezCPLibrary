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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalPreferenceResets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalPreferenceResets.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalPreferenceResets.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalPreferenceResets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalPreferenceResets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PreferenceBlock {\n  int end, value;\n};\ninline std::vector<PreferenceBlock>\n\
    interval_preference_resets(const std::vector<std::pair<int, int>> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<PreferenceBlock>\
    \ out;\n  int l = 0, r = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [lo, hi] = a[i];\n    if (lo > hi) {\n      throw std::invalid_argument(\"\
    empty band\");\n    }\n    if (i == 0) {\n      l = lo;\n      r = hi;\n     \
    \ continue;\n    }\n    if (hi < l || r < lo) {\n      out.push_back({i, l});\n\
    \      l = lo;\n      r = hi;\n    } else {\n      l = std::max(l, lo);\n    \
    \  r = std::min(r, hi);\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ l});\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalPreferenceResets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalPreferenceResets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PreferenceBlock {\n  int end, value;\n};\ninline std::vector<PreferenceBlock>\n\
    interval_preference_resets(const std::vector<std::pair<int, int>> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<PreferenceBlock>\
    \ out;\n  int l = 0, r = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [lo, hi] = a[i];\n    if (lo > hi) {\n      throw std::invalid_argument(\"\
    empty band\");\n    }\n    if (i == 0) {\n      l = lo;\n      r = hi;\n     \
    \ continue;\n    }\n    if (hi < l || r < lo) {\n      out.push_back({i, l});\n\
    \      l = lo;\n      r = hi;\n    } else {\n      l = std::max(l, lo);\n    \
    \  r = std::min(r, hi);\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ l});\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalPreferenceResets.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalPreferenceResets.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u8A31\u5BB9\u533A\u9593\u3092\u6E80\u305F\u3059\u5217\
  \u306E\u96A3\u63A5\u5909\u5316\u6570\u306E\u6700\u5C0F\u5316"
---

時刻ごとに許容される整数区間が与えられる。各時刻の設定値を一つ選び、隣接時刻で値を変更する回数を最小化する。

## API

`eez::daily::interval_preference_resets(bands)`

最少個数の定値区間。各区間の右端は開区間、位置は 0 始まり。 逆順の許容区間は `invalid_argument`。空列の答えは空。変更回数は非空なら区間数から 1 を引く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 出力込み時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalPreferenceResets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=interval_preference_resets({ {1,3},{2,6},{5,7} }); assert(s.size()==2 && s[0].end==2);
}
~~~

## 成立する理由

一つの設定で賄える必要十分条件は全区間に共通点があること。先頭区間を実現可能な限り右へ伸ばしても、それ以後に必要な区間が増えることはない。空交差になった点から同じ議論を繰り返す。

**関連問題：** [CF1704B](https://codeforces.com/problemset/problem/1704/B)
