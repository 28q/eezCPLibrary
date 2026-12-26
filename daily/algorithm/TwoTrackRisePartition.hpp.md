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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTrackRisePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTrackRisePartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTrackRisePartition.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTrackRisePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTrackRisePartition.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct TwoTrackRisePlan {\n  int rises;\n  std::vector<int> track;\n};\n\
    inline TwoTrackRisePlan two_track_rise_partition(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::int64_t,\
    \ 2> ends{std::numeric_limits<std::int64_t>::max(),\n                        \
    \           std::numeric_limits<std::int64_t>::max()};\n  TwoTrackRisePlan out{0,\
    \ {}};\n  out.track.reserve(a.size());\n  for (int v : a) {\n    int small = (ends[0]\
    \ <= ends[1] ? 0 : 1), large = 1 - small;\n    int slot = (ends[small] >= v ||\
    \ ends[large] < v) ? small : large;\n    out.rises += ends[slot] < v;\n    ends[slot]\
    \ = v;\n    out.track.push_back(slot);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTrackRisePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTrackRisePartition.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct TwoTrackRisePlan {\n  int rises;\n  std::vector<int> track;\n};\n\
    inline TwoTrackRisePlan two_track_rise_partition(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::int64_t,\
    \ 2> ends{std::numeric_limits<std::int64_t>::max(),\n                        \
    \           std::numeric_limits<std::int64_t>::max()};\n  TwoTrackRisePlan out{0,\
    \ {}};\n  out.track.reserve(a.size());\n  for (int v : a) {\n    int small = (ends[0]\
    \ <= ends[1] ? 0 : 1), large = 1 - small;\n    int slot = (ends[small] >= v ||\
    \ ends[large] < v) ? small : large;\n    out.rises += ends[slot] < v;\n    ends[slot]\
    \ = v;\n    out.track.push_back(slot);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTrackRisePartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTrackRisePartition.hpp
layout: document
title: "\u4E8C\u3064\u306E\u90E8\u5206\u5217\u3078\u306E\u632F\u308A\u5206\u3051\u3067\
  \u5897\u52A0\u3059\u308B\u96A3\u63A5\u5BFE\u3092\u6700\u5C11\u5316\u3059\u308B"
---

整数列を元の順序を保った二列へ振り分ける。二列のそれぞれで直前より値が大きい箇所の総数を最小化する。

## API

`eez::daily::two_track_rise_partition(a)`

最小個数と各位置の振り分け先（0 または 1）。 片方または双方の列が空でもよい。負値・重複値に対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、出力を除く補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/TwoTrackRisePartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_track_rise_partition({1,2,3,4}); assert(p.rises==2 && p.track.size()==4);
}
~~~

## 成立する理由

空の末尾を $+\infty$ とする。追加先が二つとも無償なら小さい末尾を置換し、大きい末尾を残す。両方で増加なら同じ理由で小さい末尾を置換する。一方だけが無償ならそこを選ぶ。有償の方を選んで温存した大きい末尾が後で節約できるのは、その列の次の採用時の一回までで、それ以降は末尾が同じになる。

**関連問題：** [CF1919C](https://codeforces.com/problemset/problem/1919/C)
