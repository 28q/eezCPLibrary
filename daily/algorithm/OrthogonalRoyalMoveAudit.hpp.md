---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalRoyalMoveAudit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalRoyalMoveAudit.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrthogonalRoyalMoveAudit.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalRoyalMoveAudit.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalRoyalMoveAudit.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nenum class RoyalMoveStatus { illegal_state, illegal_move, not_allowed, go,\
    \ stop };\nstruct RoyalMoveAudit {\n  RoyalMoveStatus status;\n  std::vector<Cell>\
    \ replies;\n};\ninline RoyalMoveAudit orthogonal_royal_move_audit(int h, int w,\
    \ Cell k, Cell q, Cell t) {\n  auto inside = [&](Cell p) { return p.r >= 0 &&\
    \ p.r < h && p.c >= 0 && p.c < w; };\n  if (!inside(k) || !inside(q) || !inside(t))\
    \ {\n    throw std::out_of_range(\"cell\");\n  }\n  if (k == q) {\n    return\
    \ {RoyalMoveStatus::illegal_state, {}};\n  }\n  bool crosses = std::min(q.r, t.r)\
    \ <= k.r && k.r <= std::max(q.r, t.r) &&\n                 std::min(q.c, t.c)\
    \ <= k.c && k.c <= std::max(q.c, t.c);\n  if (q == t || (q.r != t.r && q.c !=\
    \ t.c) || crosses) {\n    return {RoyalMoveStatus::illegal_move, {}};\n  }\n \
    \ if (std::abs(std::int64_t(k.r) - t.r) + std::abs(std::int64_t(k.c) - t.c) ==\
    \ 1) {\n    return {RoyalMoveStatus::not_allowed, {}};\n  }\n  RoyalMoveAudit\
    \ z{RoyalMoveStatus::go, {}};\n  for (int d = 0; d < 4; ++d) {\n    Cell p{k.r\
    \ + detail::dr[d], k.c + detail::dc[d]};\n    if (inside(p) && p.r != t.r && p.c\
    \ != t.c) {\n      z.replies.push_back(p);\n    }\n  }\n  if (z.replies.empty())\
    \ {\n    z.status = RoyalMoveStatus::stop;\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrthogonalRoyalMoveAudit.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrthogonalRoyalMoveAudit.hpp
layout: document
title: "\u76F4\u4EA4\u4E8C\u99D2\u306E\u6307\u793A\u624B\u3092\u9055\u53CD\u30FB\u7D99\
  \u7D9A\u30FB\u624B\u8A70\u307E\u308A\u306B\u5206\u985E\u3059\u308B"
---

一歩の直交駒Kと飛車型の駒Qがあり、相手が到達可能なマスには動けない。Qの指示手に対し、状態違反・移動違反・相手隣接・継続・手詰まりを区別する。

## API

`orthogonal_royal_move_audit(h,w,k,q,to)`。QはKを飛び越せない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalRoyalMoveAudit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(orthogonal_royal_move_audit(8,8,{0,0},{1,7},{1,1}).status==RoyalMoveStatus::stop);
}
~~~
{% endraw %}

## 正当性

Qの非零移動線分にKが含まれる指示を除外し、Kが次に動ける四候補から盤外とQの射線上を取り除く。

## 計算量・制約

時間・空間 $O(1)$。
