---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowBeltFates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowBeltFates.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ArrowBeltFates.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowBeltFates.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowBeltFates.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\nstruct BeltFate {\n  Cell anchor;\n  int distance,\
    \ period;\n};\ninline std::vector<std::vector<BeltFate>> arrow_belt_fates(const\
    \ Bits &g) {\n  auto [h, w] = detail::shape(g);\n  int n = h * w;\n  std::vector<int>\
    \ to(n, -1), state(n), where(n);\n  for (int i = 0; i < h; ++i) {\n    for (int\
    \ j = 0; j < w; ++j) {\n      auto d = std::string_view(\"URDL\").find(g[i][j]);\n\
    \      if (d >= 4) {\n        throw std::invalid_argument(\"belt\");\n      }\n\
    \      int r = i + detail::dr[d], c = j + detail::dc[d];\n      if (r >= 0 &&\
    \ r < h && c >= 0 && c < w) {\n        to[i * w + j] = r * w + c;\n      }\n \
    \   }\n  }\n  std::vector<std::vector<BeltFate>> out(h, std::vector<BeltFate>(w));\n\
    \  auto at = [&](int v) -> BeltFate & { return out[v / w][v % w]; };\n  std::vector<int>\
    \ path;\n  for (int v = 0; v < n; ++v) {\n    if (!state[v]) {\n      path.clear();\n\
    \      int x = v;\n      while (x >= 0 && !state[x]) {\n        state[x] = 1;\n\
    \        where[x] = static_cast<int>(path.size());\n        path.push_back(x);\n\
    \        x = to[x];\n      }\n      int pending = static_cast<int>(path.size());\n\
    \      if (x < 0) {\n        int u = path[--pending];\n        at(u) = {{u / w,\
    \ u % w}, 0, 0};\n        state[u] = 2;\n      } else if (state[x] == 1) {\n \
    \       pending = where[x];\n        int period = static_cast<int>(path.size())\
    \ - pending;\n        for (int k = pending; k < static_cast<int>(path.size());\
    \ ++k) {\n          int u = path[k];\n          at(u) = {{u / w, u % w}, 0, period};\n\
    \          state[u] = 2;\n        }\n      }\n      while (pending) {\n      \
    \  int u = path[--pending];\n        at(u) = at(to[u]);\n        ++at(u).distance;\n\
    \        state[u] = 2;\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ArrowBeltFates.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArrowBeltFates.hpp
layout: document
title: "\u5168\u958B\u59CB\u30BB\u30EB\u304B\u3089\u30D9\u30EB\u30C8\u306E\u51FA\u53E3\
  \u307E\u305F\u306F\u5DE1\u56DE\u5165\u53E3\u3092\u6C42\u3081\u308B"
---

各セルの矢印に従って毎回1セルだけ上下左右に運ばれる。全ての開始位置について、盤外に出る直前のセルか最初に入る閉路セル、そのセルまでの歩数と周期を求める。

## API

`arrow_belt_fates(g)`。文字は URDL。盤外に向くセルでは移動前に終了する。閉路上のセルを起点にすると入口は自身、歩数0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowBeltFates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=arrow_belt_fates({"RRD","ULL"});
    assert(a[0][0].period==6&&a[0][0].distance==0);
}
~~~
{% endraw %}

## 正当性

未処理セルから矢印をたどって経路に通し番号を付ける。盤外なら末尾を終了セル、今回の経路内で再訪ならその区間を一つの閉路と決定する。既知のセルに出た場合も含め、それより手前を逆順に後続の結果から埋められる。

## 計算量・制約

時間・領域 $O(HW)$。幅0は行数 $H$ に比例。
