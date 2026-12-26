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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AppendRepeatPointIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendRepeatPointIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/AppendRepeatPointIndex.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendRepeatPointIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AppendRepeatPointIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass AppendRepeatPointIndex\
    \ {\n  using U = std::uint64_t;\n  struct Slice {\n    U end, period;\n    int\
    \ value;\n  };\n  std::vector<Slice> steps_;\n  static constexpr U limit = std::numeric_limits<U>::max();\n\
    \npublic:\n  U size() const { return steps_.empty() ? 0 : steps_.back().end; }\n\
    \  void append(int x) {\n    U n = size();\n    if (n < limit) {\n      steps_.push_back({n\
    \ + 1, 0, x});\n    }\n  }\n  void repeat(U extra) {\n    U n = size();\n    if\
    \ (!n || !extra || n == limit) {\n      return;\n    }\n    U r = extra > (limit\
    \ - n) / n ? limit : n + n * extra;\n    steps_.push_back({r, n, 0});\n  }\n \
    \ int at(U i) const {\n    if (i >= size()) {\n      throw std::out_of_range(\"\
    index outside representable prefix\");\n    }\n    for (;;) {\n      auto it =\
    \ std::upper_bound(steps_.begin(), steps_.end(), i,\n                        \
    \         [](U k, const Slice &x) { return k < x.end; });\n      if (!it->period)\
    \ {\n        return it->value;\n      }\n      i %= it->period;\n    }\n  }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendRepeatPointIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AppendRepeatPointIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass AppendRepeatPointIndex\
    \ {\n  using U = std::uint64_t;\n  struct Slice {\n    U end, period;\n    int\
    \ value;\n  };\n  std::vector<Slice> steps_;\n  static constexpr U limit = std::numeric_limits<U>::max();\n\
    \npublic:\n  U size() const { return steps_.empty() ? 0 : steps_.back().end; }\n\
    \  void append(int x) {\n    U n = size();\n    if (n < limit) {\n      steps_.push_back({n\
    \ + 1, 0, x});\n    }\n  }\n  void repeat(U extra) {\n    U n = size();\n    if\
    \ (!n || !extra || n == limit) {\n      return;\n    }\n    U r = extra > (limit\
    \ - n) / n ? limit : n + n * extra;\n    steps_.push_back({r, n, 0});\n  }\n \
    \ int at(U i) const {\n    if (i >= size()) {\n      throw std::out_of_range(\"\
    index outside representable prefix\");\n    }\n    for (;;) {\n      auto it =\
    \ std::upper_bound(steps_.begin(), steps_.end(), i,\n                        \
    \         [](U k, const Slice &x) { return k < x.end; });\n      if (!it->period)\
    \ {\n        return it->value;\n      }\n      i %= it->period;\n    }\n  }\n\
    };\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AppendRepeatPointIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AppendRepeatPointIndex.hpp
layout: document
title: "\u672B\u5C3E\u8FFD\u52A0\u3068\u5217\u5168\u4F53\u306E\u53CD\u5FA9\u3092\u5C55\
  \u958B\u305B\u305A\u6307\u5B9A\u8981\u7D20\u3092\u5F15\u304F"
---

空列から、末尾への整数追加または現在列のコピーの追加を繰り返す。巨大な列を実体化せず、指定位置の要素を答える。

## API

`eez::daily::AppendRepeatPointIndex; append(value); repeat(extra_copies); at(i); size()`

範囲内の点参照、表現可能な接頭辞長。 添字は0始まり。長さは UINT64_MAX で飽和し、その長さ未満の接頭辞だけを扱う。空列の反復と零回反復は無操作。

**計算量：** 操作追記は償却 $O(1)$、参照は $O(64\log Q)$、空間 $O(Q)$。

## 使用例

~~~cpp
#include "daily/algorithm/AppendRepeatPointIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AppendRepeatPointIndex p; p.append(9); p.append(4); p.repeat(9); assert(p.size()==20 && p.at(17)==4);
}
~~~

## 成立する理由

各操作後の長さは単調に増える。添字を初めて含む操作を二分探索し、反復なら直前長による剰余で前へ戻す。反復時に長さは少なくとも二倍になるので、64ビット添字では高々64段で追加元に達する。

**関連問題：** [CF1920D](https://codeforces.com/contest/1920/problem/D)
