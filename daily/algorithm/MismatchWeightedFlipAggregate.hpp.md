---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MismatchWeightedFlipAggregate.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MismatchWeightedFlipAggregate.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MismatchWeightedFlipAggregate.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MismatchWeightedFlipAggregate.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MismatchWeightedFlipAggregate.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int mismatch_weighted_flip_aggregate(std::vector<int> costs) {\n  constexpr\
    \ int mod = 1000000007;\n  using I = std::int64_t;\n  if (costs.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many costs\");\n  }\n  for (int c\
    \ : costs) {\n    if (c < 0) {\n      throw std::invalid_argument(\"nonnegative\
    \ costs required\");\n    }\n  }\n  std::sort(costs.begin(), costs.end());\n \
    \ int n = int(costs.size());\n  if (!n) {\n    return 0;\n  }\n  I all = 1;\n\
    \  for (int i = 0; i < n; ++i) {\n    all = all * 2 % mod;\n  }\n  I singleton\
    \ = all * ((mod + 1) / 2) % mod, together = singleton * ((mod + 1) / 2) % mod,\n\
    \    total = 0;\n  for (int i = 0; i < n; ++i) {\n    I coefficient = (singleton\
    \ + (n - 1 - i) * together) % mod;\n    total = (total + coefficient * costs[i])\
    \ % mod;\n  }\n  return int(total * all % mod);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MismatchWeightedFlipAggregate.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MismatchWeightedFlipAggregate.hpp
layout: document
title: "\u6B8B\u308A\u4E0D\u4E00\u81F4\u6570\u3092\u8CBB\u7528\u306B\u639B\u3051\u308B\
  \u30D3\u30C3\u30C8\u4FEE\u6B63\u306E\u6700\u77ED\u8CBB\u7528\u3092\u5168\u5165\u529B\
  \u5BFE\u3067\u5408\u8A08\u3059\u308B"
---

各位置の反転費用 $c_i$ が与えられる。反転時に目標と異なる位置数を $D$ として $Dc_i$ を支払う。すべての二値列の順序対について最小費用を合計する。

## API

`eez::daily::mismatch_weighted_flip_aggregate(costs)`

総和を法 1000000007 で返す。同じ二列の費用は0。 各費用は非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MismatchWeightedFlipAggregate.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(mismatch_weighted_flip_aggregate({2})==4);
}
~~~

## 成立する理由

正しい位置を余分に反転して後で戻す手は除去しても他の費用を増やさない。不一致は安い順に直す。各選択位置は自分自身の1回分と、後に直す各位置との組の分だけ課金される。部分集合全体への各寄与を足してから初期列数を掛ける。

**関連問題：** [ABC150E](https://atcoder.jp/contests/abc150/tasks/abc150_e)
