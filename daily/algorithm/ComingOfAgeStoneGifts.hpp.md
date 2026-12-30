---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComingOfAgeStoneGifts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComingOfAgeStoneGifts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ComingOfAgeStoneGifts.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComingOfAgeStoneGifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ComingOfAgeStoneGifts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ coming_of_age_stone_gifts(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::int64_t>\
    \ delta(a.size() + 1), ans;\n  int n = (int)a.size();\n  std::int64_t giving =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative inventory\");\n    }\n    giving += delta[i];\n    auto total = a[i]\
    \ + giving;\n    int t = (int)std::min<std::int64_t>(n - i - 1, total);\n    ++delta[i\
    \ + 1];\n    --delta[i + 1 + t];\n    ans.push_back(total - t);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComingOfAgeStoneGifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ComingOfAgeStoneGifts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ coming_of_age_stone_gifts(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::int64_t>\
    \ delta(a.size() + 1), ans;\n  int n = (int)a.size();\n  std::int64_t giving =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative inventory\");\n    }\n    giving += delta[i];\n    auto total = a[i]\
    \ + giving;\n    int t = (int)std::min<std::int64_t>(n - i - 1, total);\n    ++delta[i\
    \ + 1];\n    --delta[i + 1 + t];\n    ans.push_back(total - t);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComingOfAgeStoneGifts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComingOfAgeStoneGifts.hpp
layout: document
title: "\u5404 i \u3078\u5168 j<i \u306E\u6B63\u306E\u8981\u7D20\u304B\u30891\u305A\
  \u3064\u79FB\u9001\u3059\u308B\u6700\u7D42\u5217"
---

非負整数列 A を先頭から順に処理する。位置 i を処理するとき、各 j<i で A[j]>0 を満たす要素から1を減らし、その分を A[i] に加える。全位置を処理した後の列を求める。

## API

`eez::daily::coming_of_age_stone_gifts(stones)`

全員の最終個数を `int64_t` の列で返す。 初期個数は非負。贈与は後続の成人時だけ。新成人はその回の贈与元にはならない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ComingOfAgeStoneGifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=coming_of_age_stone_gifts({5,0,9,3}); assert((p==std::vector<std::int64_t>{2,0,10,5}));
}
~~~

## 成立する理由

自分の成人以後に新たな石を受け取らないため、所持数と残りの人数の小さい方だけ、直後の連続した人に贈る。その加算を開始・終了イベントに分ける。

**関連問題：** [ABC388D](https://atcoder.jp/contests/abc388/tasks/abc388_d)
