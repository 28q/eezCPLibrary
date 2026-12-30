---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityScentWalkers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityScentWalkers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PriorityScentWalkers.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityScentWalkers.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityScentWalkers.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ScentWalker {\n  Cell cell;\n  int facing;\n\
    \  std::array<std::array<int, 4>, 4> order;\n};\ninline int priority_scent_walkers(int\
    \ h, int w, std::vector<ScentWalker> a, int life, int limit) {\n  if (h < 1 ||\
    \ w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max() || life < 1\
    \ ||\n      limit < 0 || a.empty() || a.size() > static_cast<std::size_t>(h *\
    \ w)) {\n    throw std::invalid_argument(\"board or limits\");\n  }\n  int n =\
    \ h * w, m = static_cast<int>(a.size());\n  std::vector<int> owner(n, -1), claim(n,\
    \ -1);\n  std::vector<std::int64_t> expires(n);\n  for (int i = 0; i < m; ++i)\
    \ {\n    auto [r, c] = a[i].cell;\n    if (r < 0 || r >= h || c < 0 || c >= w\
    \ || owner[r * w + c] != -1 || a[i].facing < 0 ||\n        a[i].facing >= 4) {\n\
    \      throw std::invalid_argument(\"walker\");\n    }\n    for (auto row : a[i].order)\
    \ {\n      std::sort(row.begin(), row.end());\n      if (row != std::array<int,\
    \ 4>{0, 1, 2, 3}) {\n        throw std::invalid_argument(\"priority\");\n    \
    \  }\n    }\n    owner[r * w + c] = i;\n    expires[r * w + c] = life;\n  }\n\
    \  if (m == 1) {\n    return 0;\n  }\n  for (int t = 0; t < limit; ++t) {\n  \
    \  std::fill(claim.begin(), claim.end(), -1);\n    for (int i = 0; i < m; ++i)\
    \ {\n      auto &x = a[i];\n      if (x.cell.r < 0) {\n        continue;\n   \
    \   }\n      auto [r, c] = x.cell;\n      int choice = -1;\n      for (int pass\
    \ = 0; pass < 2 && choice < 0; ++pass) {\n        for (int d : x.order[x.facing])\
    \ {\n          int y = r + detail::dr[d], z = c + detail::dc[d];\n          if\
    \ (y < 0 || y >= h || z < 0 || z >= w) {\n            continue;\n          }\n\
    \          int j = y * w + z;\n          if ((pass == 0 && expires[j] <= t) ||\
    \ (pass == 1 && owner[j] == i && expires[j] > t)) {\n            choice = d;\n\
    \            break;\n          }\n        }\n      }\n      if (choice >= 0) {\n\
    \        x.cell = {r + detail::dr[choice], c + detail::dc[choice]};\n        x.facing\
    \ = choice;\n      }\n      int j = x.cell.r * w + x.cell.c;\n      if (claim[j]\
    \ < 0) {\n        claim[j] = i;\n      } else {\n        x.cell.r = -1;\n    \
    \  }\n    }\n    int alive = 0;\n    for (int j = 0; j < n; ++j) {\n      if (claim[j]\
    \ >= 0) {\n        ++alive;\n        owner[j] = claim[j];\n        expires[j]\
    \ = std::int64_t(t) + 1 + life;\n      }\n    }\n    if (alive == 1) {\n     \
    \ return t + 1;\n    }\n  }\n  return -1;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PriorityScentWalkers.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityScentWalkers.hpp
layout: document
title: "\u6709\u52B9\u671F\u9650\u4ED8\u304D\u30BB\u30EB\u5370\u3068\u65B9\u5411\u512A\
  \u5148\u9806\u3092\u7528\u3044\u305F\u8907\u6570\u70B9\u306E\u5408\u6D41\u6642\u523B"
---

複数の駒が各位置に期限付きの自分の印を残す。各手で無印の隣マスを最優先、なければ自分の印を選び、向き別の優先順で同時移動する。同着は最小番号だけを残す。1駒になる最初の手を求める。

## API

`priority_scent_walkers(h,w,walkers,life,limit)`。番号は入力順。各 `ScentWalker` に位置、向き、各向きでの優先順を与える。0/1/2/3 は上・右・下・左。合法手がない場合はその場に留まる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityScentWalkers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ScentWalker x{{0,0},0,{}}; for(auto& row:x.order) row={0,1,2,3}; assert(priority_scent_walkers(1,1,{x},2,6)==0);
}
~~~
{% endraw %}

## 正当性

移動候補は移動前の印だけで決定する。到着先ごとに最小番号を残してから印を上書きすることで、同時移動の順序に依存しない。印には最後に有効な時刻を記録する。

## 計算量・制約

$S=HW$、駒数 $M$、実行手数 $T$ として時間 $O(S+M+T(S+M))$、空間 $O(S+M)$。
