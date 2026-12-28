---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicAddMultiplyFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicAddMultiplyFold.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DynamicAddMultiplyFold.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicAddMultiplyFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicAddMultiplyFold.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <set>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass DynamicAddMultiplyFold\
    \ {\n  using U = std::uint64_t;\n  std::vector<int> a, b;\n  FenwickTree<std::int64_t>\
    \ sums;\n  std::set<int> nontrivial;\n  static U add(U x, U y) {\n    if (y >\
    \ std::numeric_limits<U>::max() - x) {\n      throw std::overflow_error(\"fold\
    \ exceeds uint64\");\n    }\n    return x + y;\n  }\n\npublic:\n  DynamicAddMultiplyFold(std::vector<int>\
    \ increments, std::vector<int> factors)\n      : a(std::move(increments)), b(std::move(factors)),\
    \ sums(a.size()) {\n    if (a.size() != b.size()) {\n      throw std::invalid_argument(\"\
    unequal lengths\");\n    }\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many entries\");\n    }\n    for\
    \ (int i = 0; i < int(a.size()); ++i) {\n      if (a[i] < 1 || b[i] < 1) {\n \
    \       throw std::invalid_argument(\"parameters must be positive\");\n      }\n\
    \      sums.add(i, a[i]);\n      if (b[i] > 1) {\n        nontrivial.insert(i);\n\
    \      }\n    }\n  }\n  void set_add(int i, int x) {\n    if (i < 0 || i >= int(a.size()))\
    \ {\n      throw std::out_of_range(\"index\");\n    }\n    if (x <= 0) {\n   \
    \   throw std::invalid_argument(\"nonpositive increment\");\n    }\n    sums.add(i,\
    \ std::int64_t(x) - a[i]);\n    a[i] = x;\n  }\n  void set_factor(int i, int x)\
    \ {\n    if (i < 0 || i >= int(a.size())) {\n      throw std::out_of_range(\"\
    index\");\n    }\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ factor\");\n    }\n    b[i] = x;\n    if (x > 1) {\n      nontrivial.insert(i);\n\
    \    } else {\n      nontrivial.erase(i);\n    }\n  }\n  U maximum(int l, int\
    \ r, U start = 0) const {\n    if (l < 0 || r < l || r > int(a.size())) {\n  \
    \    throw std::out_of_range(\"range\");\n    }\n    U v = start;\n    int next\
    \ = l;\n    for (auto it = nontrivial.lower_bound(l); it != nontrivial.end() &&\
    \ *it < r; ++it) {\n      int j = *it;\n      v = add(v, U(sums.sum(next, j)));\n\
    \      U up = add(v, U(a[j]));\n      if (v > std::numeric_limits<U>::max() /\
    \ U(b[j])) {\n        throw std::overflow_error(\"fold exceeds uint64\");\n  \
    \    }\n      v = std::max(up, v * U(b[j]));\n      next = j + 1;\n    }\n   \
    \ return add(v, U(sums.sum(next, r)));\n  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DynamicAddMultiplyFold.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DynamicAddMultiplyFold.hpp
layout: document
title: "\u533A\u9593\u3067\u52A0\u7B97\u304B\u4E57\u7B97\u3092\u9078\u3093\u3060\u6700\
  \u5927\u5024\u3092\u70B9\u66F4\u65B0\u4ED8\u304D\u3067\u6C42\u3081\u308B"
---

二つの正整数列 $A,B$ に点代入を行いつつ、指定区間を順に走査して $v+A_i$ または $vB_i$ を選んだ最終値を最大化する。

## API

`eez::daily::DynamicAddMultiplyFold(increments,factors)`

maximum(l,r,start) は半開区間の最大値。set_add(i,x), set_factor(i,x) が各列を更新する。 start は非負 uint64（既定0）。最大値が uint64 の上限を超えれば overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新 $O(\log N)$、照会は $B_i>1$ を通った個数 $S$ に対して $O((S+1)\log N)$。空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicAddMultiplyFold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicAddMultiplyFold q({5,2},{1,3}); assert(q.maximum(0,2)==15); q.set_factor(1,1); assert(q.maximum(0,2)==7);
}
~~~

## 成立する理由

両候補とも単調なので途中で小さい方を残す必要はない。倍率1の連続部分は加算和でまとめる。倍率2以上が来るたび正の値は少なくとも倍になるため、64ビットに収まる答えで現れる特別な位置は高々65。

**関連問題：** [ABC368G](https://atcoder.jp/contests/abc368/tasks/abc368_g)
