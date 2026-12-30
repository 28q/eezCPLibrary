---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComfortableCowClosure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComfortableCowClosure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ComfortableCowClosure.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ComfortableCowClosure.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComfortableCowClosure.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\ninline std::vector<std::size_t> comfortable_cow_closure(const\
    \ std::vector<Cell> &requested) {\n  using Pt = std::pair<std::int64_t, std::int64_t>;\n\
    \  std::set<Pt> occupied, manual;\n  std::queue<Pt> work;\n  auto place = [&](Pt\
    \ p) {\n    if (!occupied.insert(p).second) {\n      return;\n    }\n    work.push(p);\n\
    \    auto [r, c] = p;\n    for (int d = 0; d < 4; ++d) {\n      Pt q{r + detail::dr[d],\
    \ c + detail::dc[d]};\n      if (occupied.contains(q)) {\n        work.push(q);\n\
    \      }\n    }\n  };\n  std::vector<std::size_t> out;\n  out.reserve(requested.size());\n\
    \  for (auto [i, j] : requested) {\n    Pt p{i, j};\n    manual.insert(p);\n \
    \   place(p);\n    while (!work.empty()) {\n      auto [r, c] = work.front();\n\
    \      work.pop();\n      int cnt = 0;\n      Pt missing{};\n      for (int d\
    \ = 0; d < 4; ++d) {\n        Pt v{r + detail::dr[d], c + detail::dc[d]};\n  \
    \      if (occupied.contains(v)) {\n          ++cnt;\n        } else {\n     \
    \     missing = v;\n        }\n      }\n      if (cnt == 3) {\n        place(missing);\n\
    \      }\n    }\n    out.push_back(occupied.size() - manual.size());\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComfortableCowClosure.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComfortableCowClosure.hpp
layout: document
title: "\u56DB\u8FD1\u508D\u306B\u3061\u3087\u3046\u30693\u70B9\u3092\u6301\u3064\u70B9\
  \u306E\u6B20\u640D\u8FD1\u508D\u3092\u53CD\u5FA9\u8FFD\u52A0\u3059\u308B\u9589\u5305"
---

指定された格子点に牛を1頭ずつ置く。四近傍のうち丁度3セルに仲間がいる牛があれば、残り1セルにも牛を追加する。これをなくなるまで繰り返すとき、各指定挿入後の追加頭数の最小値を求める。

## API

`comfortable_cow_closure(requested)`。座標は負でもよい。重複して同じ場所を指定しても手動配置は一頭と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComfortableCowClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=comfortable_cow_closure({{0,0},{0,1},{1,0},{0,-1},{-1,0}});
    assert((p==std::vector<std::size_t>{0,0,0,1,0}));
}
~~~
{% endraw %}

## 正当性

周囲4セルのうち3セルがある牛では最後のセルも必須であり、どの解もすべての強制追加を含む。1セル追加したとき影響があるのは自身と四近傍だけ。新セルの行±列は既存の隣接セルの値の範囲内にあるので、初期指定座標の斜め境界を超えず、処理は必ず停止する。

## 計算量・制約

指定数 $Q$、全期間に置いた異なる牛数 $A$ とすると、時間 $O((Q+A)\log(A+2))$、領域 $O(Q+A)$（結果込み）。
