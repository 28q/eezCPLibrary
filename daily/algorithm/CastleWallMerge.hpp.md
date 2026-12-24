---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CastleWallMerge.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CastleWallMerge.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CastleWallMerge.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CastleWallMerge.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ CastleMerge {\n    int rooms, largest_before, largest_after;\n    std::optional<std::pair<Cell,\
    \ Cell>> removed;\n};\n// Wall mask bits W=1,N=2,E=4,S=8; at most one internal\
    \ wall may be removed.\ninline CastleMerge castle_wall_merge(const Matrix &wall)\
    \ {\n    auto [h, w] = detail::shape(wall);\n    constexpr int flag[] = {2, 4,\
    \ 8, 1};\n    auto in = [&](int y, int x) { return y >= 0 && x >= 0 && y < h &&\
    \ x < w; };\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\
    \ {\n            if (wall[i][j] < 0 || wall[i][j] > 15)\n                throw\
    \ std::invalid_argument(\"bad wall mask\");\n            for (int d = 0; d < 4;\
    \ ++d) {\n                int r = i + detail::dr[d], c = j + detail::dc[d];\n\
    \                if (in(r, c) && bool(wall[i][j] & flag[d]) != bool(wall[r][c]\
    \ & flag[d ^ 2]))\n                    throw std::invalid_argument(\"asymmetric\
    \ wall\");\n            }\n        }\n    std::vector<int> comp(h * w, -1), size;\n\
    \    CastleMerge out{0, 0, 0, {}};\n    for (int i = 0; i < h; ++i)\n        for\
    \ (int j = 0; j < w; ++j)\n            if (comp[i * w + j] < 0) {\n          \
    \      int k = out.rooms++;\n                std::vector<Cell> q{{i, j}};\n  \
    \              comp[i * w + j] = k;\n                for (std::size_t z = 0; z\
    \ < q.size(); ++z) {\n                    auto x = q[z];\n                   \
    \ for (int d = 0; d < 4; ++d) {\n                        int r = x.r + detail::dr[d],\
    \ c = x.c + detail::dc[d];\n                        if (in(r, c) && !(wall[x.r][x.c]\
    \ & flag[d]) && comp[r * w + c] < 0) {\n                            comp[r * w\
    \ + c] = k;\n                            q.push_back({r, c});\n              \
    \          }\n                    }\n                }\n                size.push_back(static_cast<int>(q.size()));\n\
    \                out.largest_before = std::max(out.largest_before, size.back());\n\
    \            }\n    out.largest_after = out.largest_before;\n    for (int i =\
    \ 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\n            for (int d\
    \ : {1, 2}) {\n                int r = i + detail::dr[d], c = j + detail::dc[d];\n\
    \                if (!in(r, c))\n                    continue;\n             \
    \   int a = comp[i * w + j], b = comp[r * w + c];\n                if (a != b\
    \ && size[a] + size[b] > out.largest_after) {\n                    out.largest_after\
    \ = size[a] + size[b];\n                    out.removed = std::pair{Cell{i, j},\
    \ Cell{r, c}};\n                }\n            }\n    return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CastleWallMerge.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CastleWallMerge.hpp
layout: document
title: "\u5185\u58C1\u4E00\u679A\u306E\u64A4\u53BB\u3067\u6700\u5927\u306E\u90E8\u5C4B\
  \u3092\u4F5C\u308B"
---

壁マスクの長方形盤面に対し、内壁を高々一枚撤去した後の最大連結部屋の面積と撤去例を求める。

## API

`castle_wall_merge(wall)`（名前空間 `eez::daily::board`）

`rooms,largest_before,largest_after,removed` を返す。壁ビットは西 1・北 2・東 4・南 8。隣り合うセル間の指定は両側で矛盾してはならない。既に最適なら `removed` は空。特定問題の同順位出力順は課さない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CastleWallMerge.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=castle_wall_merge({{4,1}});
    assert(p.rooms==2 && p.largest_after==2 && p.removed);
}
~~~
{% endraw %}

## 判定の根拠

現在の部屋を塗り分け、サイズを求める。一枚の壁を取り除いて変化するのは、その壁の両側が別の部屋のときだけであり、新面積は二部屋の面積和。すべての内壁を一度ずつ見れば最適例が得られる。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
