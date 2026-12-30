---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestSeatRoom.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestSeatRoom.hpp
  bundledCode: "#line 2 \"daily/algorithm/FarthestSeatRoom.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestSeatRoom.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestSeatRoom.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass FarthestSeatRoom {\n  int n_;\n\
    \  std::set<int> occ_;\n  using Gap = std::tuple<int, int, int, int>;\n  std::set<Gap>\
    \ gaps_;\n  Gap key(int l, int r) const {\n    int place = l < 0 ? 0 : r == n_\
    \ ? n_ - 1 : l + (r - l) / 2;\n    int d = l < 0 ? r - place : r == n_ ? place\
    \ - l : std::min(place - l, r - place);\n    return {-d, place, l, r};\n  }\n\
    \  void change(int l, int r, bool insert) {\n    if (r - l <= 1) {\n      return;\n\
    \    }\n    auto g = key(l, r);\n    if (insert) {\n      gaps_.insert(g);\n \
    \   } else {\n      gaps_.erase(g);\n    }\n  }\n\npublic:\n  explicit FarthestSeatRoom(int\
    \ n) : n_(n) {\n    if (n < 0) {\n      throw std::invalid_argument(\"negative\
    \ seats\");\n    }\n    if (n > std::numeric_limits<int>::max() / 2) {\n     \
    \ throw std::length_error(\"too many seats\");\n    }\n    change(-1, n, true);\n\
    \  }\n  std::optional<int> seat() {\n    if (gaps_.empty()) {\n      return std::nullopt;\n\
    \    }\n    auto [neg, s, l, r] = *gaps_.begin();\n    (void)neg;\n    gaps_.erase(gaps_.begin());\n\
    \    occ_.insert(s);\n    change(l, s, true);\n    change(s, r, true);\n    return\
    \ s;\n  }\n  void leave(int s) {\n    auto it = occ_.find(s);\n    if (it == occ_.end())\
    \ {\n      throw std::invalid_argument(\"seat not occupied\");\n    }\n    auto\
    \ next = std::next(it);\n    int l = it == occ_.begin() ? -1 : *std::prev(it),\
    \ r = next == occ_.end() ? n_ : *next;\n    change(l, s, false);\n    change(s,\
    \ r, false);\n    occ_.erase(it);\n    change(l, r, true);\n  }\n  std::vector<int>\
    \ occupied() const { return {occ_.begin(), occ_.end()}; }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestSeatRoom.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestSeatRoom.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass FarthestSeatRoom {\n  int n_;\n\
    \  std::set<int> occ_;\n  using Gap = std::tuple<int, int, int, int>;\n  std::set<Gap>\
    \ gaps_;\n  Gap key(int l, int r) const {\n    int place = l < 0 ? 0 : r == n_\
    \ ? n_ - 1 : l + (r - l) / 2;\n    int d = l < 0 ? r - place : r == n_ ? place\
    \ - l : std::min(place - l, r - place);\n    return {-d, place, l, r};\n  }\n\
    \  void change(int l, int r, bool insert) {\n    if (r - l <= 1) {\n      return;\n\
    \    }\n    auto g = key(l, r);\n    if (insert) {\n      gaps_.insert(g);\n \
    \   } else {\n      gaps_.erase(g);\n    }\n  }\n\npublic:\n  explicit FarthestSeatRoom(int\
    \ n) : n_(n) {\n    if (n < 0) {\n      throw std::invalid_argument(\"negative\
    \ seats\");\n    }\n    if (n > std::numeric_limits<int>::max() / 2) {\n     \
    \ throw std::length_error(\"too many seats\");\n    }\n    change(-1, n, true);\n\
    \  }\n  std::optional<int> seat() {\n    if (gaps_.empty()) {\n      return std::nullopt;\n\
    \    }\n    auto [neg, s, l, r] = *gaps_.begin();\n    (void)neg;\n    gaps_.erase(gaps_.begin());\n\
    \    occ_.insert(s);\n    change(l, s, true);\n    change(s, r, true);\n    return\
    \ s;\n  }\n  void leave(int s) {\n    auto it = occ_.find(s);\n    if (it == occ_.end())\
    \ {\n      throw std::invalid_argument(\"seat not occupied\");\n    }\n    auto\
    \ next = std::next(it);\n    int l = it == occ_.begin() ? -1 : *std::prev(it),\
    \ r = next == occ_.end() ? n_ : *next;\n    change(l, s, false);\n    change(s,\
    \ r, false);\n    occ_.erase(it);\n    change(l, r, true);\n  }\n  std::vector<int>\
    \ occupied() const { return {occ_.begin(), occ_.end()}; }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FarthestSeatRoom.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FarthestSeatRoom.hpp
layout: document
title: "\u6700\u8FD1\u508D\u9078\u629E\u70B9\u304B\u3089\u306E\u8DDD\u96E2\u3092\u6700\
  \u5927\u306B\u3059\u308B\u7A7A\u70B9\u306E\u633F\u5165\u30FB\u524A\u9664"
---

1列の N 点から、選択済みのどの点にも属さない位置を追加する。最近傍選択点との距離が最大の点を選び、同距離なら最左を選ぶ。指定点の削除操作も処理する。

## API

`eez::daily::FarthestSeatRoom(n); seat(); leave(i); occupied()`

`seat()` が着席位置を返し、満席なら `nullopt`。`leave(i)` で席を空ける。 全て空なら左端。零席を許す。不正な席・空席からの退出は例外。`occupied()` は昇順の在席位置。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 着席・離席 $O(\log(G+2))$、在席出力 $O(G)$、空間 $O(G+1)$。$G$ は現在の在席数。

## 使用例

~~~cpp
#include "daily/algorithm/FarthestSeatRoom.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FarthestSeatRoom s(10); assert(s.seat()==0 && s.seat()==9 && s.seat()==4 && s.seat()==2); s.leave(4); assert(s.seat()==5);
}
~~~

## 成立する理由

連続空席ごとの最良席は内側なら両端の中点、外側なら列の端。候補を距離の降順、座席の昇順に保持する。着席は一つの空間を二分し、退出はその左右を結合するだけでよい。

**関連問題：** [LC855](https://leetcode.com/problems/exam-room/)
