---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_07.cpp
    title: tests/sequence_grid_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestIslandPaintCross.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestIslandPaintCross.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestIslandPaintCross.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestIslandPaintCross.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ IslandPaintCross {\n    int area;\n    Cell center;\n};\n// Paint all cells\
    \ in one chosen row AND one chosen column. Return the largest obtainable island.\n\
    inline IslandPaintCross largest_island_paint_cross(const Bits &p) {\n    auto\
    \ [h, w] = detail::bits(p);\n    if (!h || !w)\n        return {0, {-1, -1}};\n\
    \    int n = h * w;\n    std::vector<int> rz(h), cz(w);\n    std::vector<std::int64_t>\
    \ row(h + 1), col(w + 1), twice(n);\n    std::vector<bool> seen(n);\n    for (int\
    \ i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j) {\n            if (p[i][j]\
    \ == '0') {\n                ++rz[i];\n                ++cz[j];\n            \
    \    continue;\n            }\n            if (seen[i * w + j])\n            \
    \    continue;\n            int t = i, b = i, l = j, r = j;\n            seen[i\
    \ * w + j] = true;\n            std::vector<Cell> q{{i, j}};\n            for\
    \ (std::size_t k = 0; k < q.size(); ++k) {\n                auto x = q[k];\n \
    \               t = std::min(t, x.r);\n                b = std::max(b, x.r);\n\
    \                l = std::min(l, x.c);\n                r = std::max(r, x.c);\n\
    \                for (int d = 0; d < 4; ++d) {\n                    int y = x.r\
    \ + detail::dr[d], z = x.c + detail::dc[d];\n                    if (y >= 0 &&\
    \ y < h && z >= 0 && z < w && p[y][z] == '1' && !seen[y * w + z]) {\n        \
    \                seen[y * w + z] = true;\n                        q.push_back({y,\
    \ z});\n                    }\n                }\n            }\n            int\
    \ size = static_cast<int>(q.size());\n            t = std::max(t - 1, 0);\n  \
    \          b = std::min(h - 1, b + 1);\n            l = std::max(l - 1, 0);\n\
    \            r = std::min(w - 1, r + 1);\n            row[t] += size;\n      \
    \      row[b + 1] -= size;\n            col[l] += size;\n            col[r + 1]\
    \ -= size;\n            twice[t * w + l] += size;\n            if (b + 1 < h)\n\
    \                twice[(b + 1) * w + l] -= size;\n            if (r + 1 < w)\n\
    \                twice[t * w + r + 1] -= size;\n            if (b + 1 < h && r\
    \ + 1 < w)\n                twice[(b + 1) * w + r + 1] += size;\n        }\n \
    \   for (int i = 1; i < h; ++i)\n        row[i] += row[i - 1];\n    for (int j\
    \ = 1; j < w; ++j)\n        col[j] += col[j - 1];\n    IslandPaintCross out{-1,\
    \ {0, 0}};\n    for (int i = 0; i < h; ++i) {\n        std::int64_t acc = 0;\n\
    \        for (int j = 0; j < w; ++j) {\n            int id = i * w + j;\n    \
    \        acc += twice[id];\n            twice[id] = acc + (i ? twice[id - w] :\
    \ 0);\n            auto score = row[i] + col[j] - twice[id] + rz[i] + cz[j] -\
    \ (p[i][j] == '0');\n            if (score > out.area)\n                out =\
    \ {static_cast<int>(score), {i, j}};\n        }\n    }\n    return out;\n}\n}\
    \ // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestIslandPaintCross.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestIslandPaintCross.hpp
layout: document
title: "\u4E00\u884C\u3068\u4E00\u5217\u30921\u306B\u3057\u3066\u6700\u5927\u56DB\u9023\
  \u7D50\u6210\u5206\u30B5\u30A4\u30BA\u3092\u6700\u5927\u5316"
---

二値盤面に対し、一行と一列を選び、その全セルを陸にする。四近傍で連結な最大の島の面積と選択する行列を求める。

## API

`largest_island_paint_cross(p)`（名前空間 `eez::daily::board`）

`IslandPaintCross{area,center}`。`center` の行・列を両方塗る。空盤面なら面積零・中心 `{-1,-1}`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LargestIslandPaintCross.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=largest_island_paint_cross({"000","000","000"});
    assert(p.area==5);
}
~~~
{% endraw %}

## 判定の根拠

各島の占める行番号・列番号は連続区間。塗る線が対応区間またはその隣にあれば島が十字と連結する。島面積をこの行範囲・列範囲へ加算し、両方が当たる交差長方形で一度引く。元の海で新たに塗ったセル数も加える。元の最大島を通す十字を選べるため、十字に接しない島を個別に比較しなくても全体最適を失わない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
