---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_09.cpp
    title: tests/sequence_grid_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalPipeMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalPipeMaze.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalPipeMaze.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalPipeMaze.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\ninline std::optional<std::string> global_pipe_maze(const\
    \ Bits &g, Cell a, Cell b) {\n    auto [h, w] = detail::shape(g);\n    if (1LL\
    \ * h * w > std::numeric_limits<int>::max() / 4)\n        throw std::length_error(\"\
    phase graph\");\n    auto idx = [&](Cell p) {\n        if (p.r < 0 || p.r >= h\
    \ || p.c < 0 || p.c >= w)\n            throw std::invalid_argument(\"coordinate\"\
    );\n        return p.r * w + p.c;\n    };\n    int st = 4 * idx(a), dest = idx(b);\n\
    \    std::vector<int> mask;\n    for (auto &row : g)\n        for (char c : row)\
    \ {\n            auto j = std::string(\"+ -|^>v<URDL*\").find(c);\n          \
    \  static constexpr int m[] = {15, -1, 10, 5, 1, 2, 4, 8, 14, 13, 11, 7, 0};\n\
    \            if (j == std::string::npos || m[j] < 0)\n                throw std::invalid_argument(\"\
    pipe glyph\");\n            mask.push_back(m[j]);\n        }\n    std::vector<int>\
    \ par(4 * h * w, -1), q{st};\n    std::vector<char> step(4 * h * w);\n    par[st]\
    \ = st;\n    auto add = [&](int u, int v, char ch) {\n        if (par[v] < 0)\
    \ {\n            par[v] = u;\n            step[v] = ch;\n            q.push_back(v);\n\
    \        }\n    };\n    for (std::size_t k = 0; k < q.size(); ++k) {\n       \
    \ int u = q[k], p = u / 4, t = u % 4;\n        if (p == dest) {\n            std::string\
    \ s;\n            for (; u != st; u = par[u])\n                s += step[u];\n\
    \            std::reverse(s.begin(), s.end());\n            return s;\n      \
    \  }\n        add(u, p * 4 + (t + 1) % 4, 'C');\n        for (int d = 0; d < 4;\
    \ ++d) {\n            int r = p / w + detail::dr[d], c = p % w + detail::dc[d];\n\
    \            if (r < 0 || r >= h || c < 0 || c >= w)\n                continue;\n\
    \            int v = r * w + c, j = (d - t + 4) % 4;\n            if ((mask[p]\
    \ >> j & 1) && (mask[v] >> ((j + 2) % 4) & 1))\n                add(u, 4 * v +\
    \ t, \"URDL\"[d]);\n        }\n    }\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GlobalPipeMaze.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GlobalPipeMaze.hpp
layout: document
title: "\u5168\u9802\u70B9\u306E\u65B9\u5411\u5C5E\u6027\u306E\u4E00\u6589\u56DE\u8EE2\
  \u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
---

通路の口が描かれた各マスを上下左右に進むか、全マスの口を一斉に時計回りに90度回せる。始点から終点までの最少操作列を求める。

## API

`global_pipe_maze(P,start,goal)`（名前空間 `eez::daily::board`）

`+ - |` は十字・横・縦、`^ > v <` は一口、`U R D L` はその向きだけ閉じる三口、`*` は閉鎖。移動は両端とも口が通じる時だけ。`C` は回転、`URDL` は移動。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GlobalPipeMaze.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=global_pipe_maze({"||"},{0,0},{0,1}); assert(s && *s=="CR");
}
~~~
{% endraw %}

## 判定の根拠

回転位相は4通り。位置・位相を頂点にすれば、回転も移動も重み1の辺になる。元の向きへ逆回転して二つの口が向き合うことを確認する。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
