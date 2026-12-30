---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SightlineEliminationRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SightlineEliminationRounds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SightlineEliminationRounds.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SightlineEliminationRounds.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SightlineEliminationRounds.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct SightlineRounds {\n  std::int64_t total\
    \ = 0;\n  std::vector<std::int64_t> sums;\n};\ninline SightlineRounds sightline_elimination_rounds(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  SightlineRounds\
    \ ans;\n  if (!n) {\n    return ans;\n  }\n  std::vector<std::array<int, 4>> nb(n);\n\
    \  std::vector<int> cand(n), tag(n, -1);\n  std::vector<bool> alive(n, true);\n\
    \  std::int64_t sum = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i / w][i\
    \ % w] < 1) {\n      throw std::invalid_argument(\"nonpositive skill\");\n   \
    \ }\n    sum += a[i / w][i % w];\n    cand[i] = i;\n    for (int d = 0; d < 4;\
    \ ++d) {\n      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];\n  \
    \    nb[i][d] = (r >= 0 && c >= 0 && r < h && c < w) ? r * w + c : -1;\n    }\n\
    \  }\n  for (int round = 0;; ++round) {\n    if (ans.total > INT64_MAX - sum)\
    \ {\n      throw std::overflow_error(\"total interest\");\n    }\n    ans.sums.push_back(sum);\n\
    \    ans.total += sum;\n    std::vector<int> gone;\n    for (int i : cand) {\n\
    \      if (!alive[i]) {\n        continue;\n      }\n      int count = 0;\n  \
    \    std::int64_t s = 0;\n      for (int j : nb[i]) {\n        if (j >= 0) {\n\
    \          ++count;\n          s += a[j / w][j % w];\n        }\n      }\n   \
    \   if (std::int64_t(a[i / w][i % w]) * count < s) {\n        gone.push_back(i);\n\
    \      }\n    }\n    if (gone.empty()) {\n      return ans;\n    }\n    cand.clear();\n\
    \    for (int i : gone) {\n      alive[i] = false;\n      sum -= a[i / w][i %\
    \ w];\n    }\n    for (int i : gone) {\n      for (int d = 0; d < 4; ++d) {\n\
    \        int j = nb[i][d];\n        if (j >= 0) {\n          nb[j][(d + 2) % 4]\
    \ = nb[i][(d + 2) % 4];\n          if (alive[j] && tag[j] != round) {\n      \
    \      tag[j] = round;\n            cand.push_back(j);\n          }\n        }\n\
    \      }\n    }\n  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SightlineEliminationRounds.hpp
  requiredBy:
  - tests/sequence_grid2_28.cpp
  - tests/sequence_grid2_28_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SightlineEliminationRounds.hpp
layout: document
title: "\u4E0A\u4E0B\u5DE6\u53F3\u306E\u6700\u5BC4\u308A\u6B8B\u5B58\u30BB\u30EB\u306E\
  \u5E73\u5747\u672A\u6E80\u3092\u540C\u6642\u524A\u9664\u3059\u308B\u53CD\u5FA9\u306E\
  \u91CD\u307F\u548C\u7D2F\u8A08"
---

正の整数行列に対し、各残存セルを上下左右それぞれの最寄り残存セルの平均と比較する。平均未満のセルを同時削除し、削除するセルがなくなるまで繰り返す。 削除が生じない最終反復も含む各反復開始時の残存重み和とその総和を求める。

## API

`sightline_elimination_rounds(scores)`。空盤のラウンド数は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SightlineEliminationRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=sightline_elimination_rounds({{3,1,2}}); assert(v.total==14 && v.sums.size()==3);
}
~~~
{% endraw %}

## 正当性

四方向の隣人を双方向リストで管理する。脱落の判定が変わるのは、直前に脱落したマスの隣人だけである。各ラウンドの脱落者を全員決定してからリストから外すので、同時判定を保存する。

## 計算量・制約

時間・空間ともに $O(HW)$。累計が符号付き64ビットを超えれば例外。
