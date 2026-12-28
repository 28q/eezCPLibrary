---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentMiddleSandwichTriples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentMiddleSandwichTriples.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DifferentMiddleSandwichTriples.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentMiddleSandwichTriples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentMiddleSandwichTriples.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::int64_t> different_middle_sandwich_triples(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<int,\
    \ std::pair<I, I>> freq;\n  for (int x : a) {\n    ++freq[x].second;\n  }\n  I\
    \ pairs = 0;\n  std::vector<I> out;\n  for (int x : a) {\n    auto &[l, r] = freq[x];\n\
    \    --r;\n    pairs -= l;\n    out.push_back(pairs - l * r);\n    ++l;\n    pairs\
    \ += r;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DifferentMiddleSandwichTriples.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DifferentMiddleSandwichTriples.hpp
layout: document
title: "\u4E21\u7AEF\u304C\u540C\u5024\u3067\u4E2D\u592E\u304C\u5225\u306E\u4E09\u3064\
  \u7D44\u3092\u4E2D\u5FC3\u5225\u306B\u6570\u3048\u308B"
---

整数列に対し、$i<j<k$、$A_i=A_k\ne A_j$ を満たす添字三つ組の個数を、各中央位置 $j$ ごとに求める。

## API

`eez::daily::different_middle_sandwich_triples(a)`

出力 [j] は両端の選び方の個数。添字は連続でなくてよい。 負値と重複を許す。各中心の値は int64。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる値数を $D$ として $O(N\log(D+1))$ 時間、出力外は $O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DifferentMiddleSandwichTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=different_middle_sandwich_triples({1,2,1}); assert(z[1]==1 && z[0]==0);
}
~~~

## 成立する理由

中央の左と右の頻度ベクトルの内積は、左右から同じ値を一つずつ選ぶ組数。中央の値の項だけを除く。中央を一つ移すと該当値の頻度だけが変わるため内積を差分更新できる。

**関連問題：** [ABC318E](https://atcoder.jp/contests/abc318/tasks/abc318_e)
