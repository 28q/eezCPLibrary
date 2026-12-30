---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StickyMagnetGrid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickyMagnetGrid.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickyMagnetGrid.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StickyMagnetGrid.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    class StickyMagnetGrid {\n    int h, w;\n    std::vector<int> label, reach;\n\
    \    int best = 0;\n    int id(Cell p) const {\n        if (p.r < 0 || p.r >=\
    \ h || p.c < 0 || p.c >= w)\n            throw std::out_of_range(\"cell\");\n\
    \        return p.r * w + p.c;\n    }\n    template <class F> void neighbors(int\
    \ v, F f) const {\n        for (int d = 0; d < 4; ++d) {\n            int r =\
    \ v / w + detail::dr[d], c = v % w + detail::dc[d];\n            if (r >= 0 &&\
    \ r < h && c >= 0 && c < w)\n                f(r * w + c);\n        }\n    }\n\
    \n  public:\n    explicit StickyMagnetGrid(const Bits &g) {\n        auto s =\
    \ detail::shape(g);\n        h = s.h;\n        w = s.w;\n        label.assign(h\
    \ * w, -1);\n        for (int i = 0; i < h; ++i)\n            for (int j = 0;\
    \ j < w; ++j) {\n                if (g[i][j] == '#')\n                    label[i\
    \ * w + j] = -3;\n                else if (g[i][j] != '.')\n                 \
    \   throw std::invalid_argument(\"terrain\");\n            }\n        for (int\
    \ u = 0; u < h * w; ++u)\n            if (label[u] == -3)\n                neighbors(u,\
    \ [&](int v) {\n                    if (label[v] == -1)\n                    \
    \    label[v] = -2;\n                });\n        std::vector<int> seen(h * w,\
    \ -1), q;\n        for (int u = 0; u < h * w; ++u) {\n            if (label[u]\
    \ == -2)\n                best = std::max(best, 1);\n            if (label[u]\
    \ != -1)\n                continue;\n            int k = static_cast<int>(reach.size()),\
    \ count = 0;\n            q = {u};\n            label[u] = k;\n            for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n                ++count;\n       \
    \         neighbors(q[i], [&](int v) {\n                    if (label[v] == -1)\
    \ {\n                        label[v] = k;\n                        q.push_back(v);\n\
    \                    } else if (label[v] == -2 && seen[v] != k) {\n          \
    \              seen[v] = k;\n                        ++count;\n              \
    \      }\n                });\n            }\n            reach.push_back(count);\n\
    \            best = std::max(best, count);\n        }\n    }\n    int reachable_count(Cell\
    \ p) const {\n        int l = label[id(p)];\n        return l >= 0 ? reach[l]\
    \ : (l == -2);\n    }\n    int maximum() const { return best; }\n    bool reachable(Cell\
    \ a, Cell b) const {\n        int u = id(a), v = id(b);\n        if (label[u]\
    \ == -3 || label[v] == -3)\n            return false;\n        if (u == v)\n \
    \           return true;\n        if (label[u] < 0)\n            return false;\n\
    \        if (label[v] >= 0)\n            return label[u] == label[v];\n      \
    \  bool ok = false;\n        neighbors(v, [&](int x) { ok |= label[x] == label[u];\
    \ });\n        return ok;\n    }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StickyMagnetGrid.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StickyMagnetGrid.hpp
layout: document
title: "\u969C\u5BB3\u7269\u96A3\u63A5\u30BB\u30EB\u3067\u79FB\u52D5\u505C\u6B62\u3059\
  \u308B\u683C\u5B50\u306E\u51FA\u767A\u70B9\u5225\u5230\u9054\u30BB\u30EB\u6570"
---

磁石 `#` と床 `.` の盤で、磁石に上下左右から隣接する床に入ると以後動けない。任意の出発点から何マスに到達できるかを求める。

## API

`StickyMagnetGrid(P); index.reachable_count(p); index.reachable(p,q); index.maximum()`（名前空間 `eez::daily::board`）

出発マス自身も到達先。磁石からの到達数は0。範囲外の座標はエラー。隣接停止床からは自身だけに到達する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StickyMagnetGrid.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    StickyMagnetGrid g({"#..","..."}); assert(g.reachable_count({0,1})==1 && g.maximum()==5);
}
~~~
{% endraw %}

## 判定の根拠

自由床の連結成分は行き来でき、その境界の停止床には最後の一歩で到達できる。境界セルは成分ごとに一度だけ数える。同じ停止床が複数成分の境界になる場合もある。

## 計算量と契約

前処理時間・領域 $O(HW)$、各問い合わせ $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
