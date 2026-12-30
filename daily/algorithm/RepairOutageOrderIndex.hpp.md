---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_27.cpp
    title: tests/sequence_transforms/range2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOutageOrderIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOutageOrderIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepairOutageOrderIndex.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOutageOrderIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOutageOrderIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RepairOutageOrderIndex {\n\
    \  using I = std::int64_t;\n  int n_, a_, b_;\n  std::vector<int> demand_;\n \
    \ FenwickTree<I> pre_, post_;\n  static int size(int n) {\n    if (n < 0) {\n\
    \      throw std::invalid_argument(\"negative length\");\n    }\n    if (n > std::numeric_limits<int>::max()\
    \ / 2) {\n      throw std::length_error(\"too long\");\n    }\n    return n;\n\
    \  }\n  void check(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid day\");\n    }\n  }\n\npublic:\n  RepairOutageOrderIndex(int n, int before,\
    \ int after)\n      : n_(size(n)), a_(before), b_(after), demand_(n_), pre_(n_),\
    \ post_(n_) {\n    if (before < 0 || after < 0) {\n      throw std::invalid_argument(\"\
    negative capacity\");\n    }\n  }\n  void set(int i, I x) {\n    check(i);\n \
    \   if (x < 0) {\n      throw std::invalid_argument(\"negative demand\");\n  \
    \  }\n    int v = static_cast<int>(std::min<I>(x, std::max(a_, b_)));\n    pre_.add(i,\
    \ std::min(v, a_) - std::min(demand_[i], a_));\n    post_.add(i, std::min(v, b_)\
    \ - std::min(demand_[i], b_));\n    demand_[i] = v;\n  }\n  void add(int i, I\
    \ x) {\n    check(i);\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative increment\");\n    }\n    int remaining = std::max(a_, b_) - demand_[i];\n\
    \    set(i, demand_[i] + std::min<I>(x, remaining));\n  }\n  I fulfilled(int l,\
    \ int r) const {\n    if (l < 0 || r < l || r > n_) {\n      throw std::out_of_range(\"\
    outage range\");\n    }\n    return pre_.prefix_sum(l) + post_.sum(r, n_);\n \
    \ }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RepairOutageOrderIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepairOutageOrderIndex.hpp
layout: document
title: "\u4F11\u696D\u671F\u9593\u306E\u524D\u5F8C\u3067\u751F\u7523\u4E0A\u9650\u304C\
  \u5207\u308A\u66FF\u308F\u308B\u53D7\u6CE8\u6570\u3092\u6C42\u3081\u308B"
---

非負整数列を点更新する。各問い合わせで指定区間は0、それ以前は上限 A、それ以後は上限 B として各値を切り詰め、その総和を求める。

## API

`eez::daily::RepairOutageOrderIndex(n,before,after); set(i,x); add(i,x); fulfilled(l,r)`

現在の受注を反映した最大出荷件数。 窓は0始まり半開で空でも可。件数・能力は非負。add は追加専用、set は減らす変更にも使える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、更新・取得 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepairOutageOrderIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepairOutageOrderIndex q(3,2,5); q.add(0,7); q.add(2,4); assert(q.fulfilled(1,2)==6);
}
~~~

## 成立する理由

各日の実出荷数は受注とそのときの能力の小さい方で決まる。二つの能力ごとにこの寄与を持ち、休業区間の前を第一の木、後ろを第二の木から集める。

**関連問題：** [CF627B](https://codeforces.com/contest/627/problem/B)
