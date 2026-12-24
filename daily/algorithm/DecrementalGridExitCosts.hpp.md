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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DecrementalGridExitCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecrementalGridExitCosts.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecrementalGridExitCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecrementalGridExitCosts.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nclass\
    \ DecrementalGridExitCosts {\n    int h_, w_;\n    std::vector<int> d_;\n    std::vector<bool>\
    \ occupied_;\n    int id(Cell c) const {\n        if (c.r < 0 || c.c < 0 || c.r\
    \ >= h_ || c.c >= w_)\n            throw std::out_of_range(\"exit cost cell\"\
    );\n        return c.r * w_ + c.c;\n    }\n\n  public:\n    // Initially every\
    \ cell is occupied. An escape path pays for each occupied cell entered, not the\
    \ start.\n    DecrementalGridExitCosts(int h, int w) : h_(h), w_(w) {\n      \
    \  if (h < 0 || w < 0 || std::int64_t(h) * w > INT32_MAX - 1)\n            throw\
    \ std::length_error(\"exit grid dimensions\");\n        d_.resize(h * w);\n  \
    \      occupied_.assign(h * w, true);\n        for (int i = 0; i < h; ++i)\n \
    \           for (int j = 0; j < w; ++j)\n                d_[i * w + j] = std::min({i,\
    \ j, h - 1 - i, w - 1 - j});\n    }\n    int cost(Cell x) const { return d_[id(x)];\
    \ }\n    std::pair<bool, int> erase(Cell x) {\n        int s = id(x), old = d_[s];\n\
    \        if (!occupied_[s])\n            return {false, old};\n        occupied_[s]\
    \ = false;\n        std::vector<int> q{s};\n        for (std::size_t k = 0; k\
    \ < q.size(); ++k) {\n            int u = q[k], i = u / w_, j = u % w_, v = d_[u]\
    \ + int(occupied_[u]);\n            for (int z = 0; z < 4; ++z) {\n          \
    \      int r = i + detail::dr[z], c = j + detail::dc[z];\n                if (r\
    \ < 0 || c < 0 || r >= h_ || c >= w_)\n                    continue;\n       \
    \         int y = r * w_ + c;\n                if (d_[y] > v) {\n            \
    \        d_[y] = v;\n                    q.push_back(y);\n                }\n\
    \            }\n        }\n        return {true, old};\n    }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DecrementalGridExitCosts.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DecrementalGridExitCosts.hpp
layout: document
title: "\u901A\u884C\u6599\u3092\u9806\u306B\u96F6\u3078\u4E0B\u3052\u308B\u683C\u5B50\
  \u306E\u8131\u51FA\u8CBB\u7528"
---

初めは全セルに入場料一がある長方形盤面に対し、指定セルの入場料を順次零にする。任意のセルから盤外へ逃げるために払う最小入場料を求める。始点自身の入場料は数えない。

## API

`DecrementalGridExitCosts(h,w)`（名前空間 `eez::daily::board`）

`cost(cell)` は現時点の最少額。`erase(cell)` は入場料を零にし、`{変更があったか,変更直前の脱出費用}` を返す。境界セルは一歩で盤外に出られ、常に零。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DecrementalGridExitCosts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    DecrementalGridExitCosts d(3,3);
    assert(d.cost({1,1})==1);
    d.erase({0,1});
    assert(d.cost({1,1})==0);
}
~~~
{% endraw %}

## 判定の根拠

初期費用は最寄り境界までの距離。セル $u$ の入場料だけが減った後、新しく安くなる経路はそこを通る。隣から $u$ に入り、$u$ の最適経路を使う費用が過去値を下回る場合だけ更新を伝播する。一回の変更で各セルの最適値は高々一しか減らない（単純経路で $u$ に入るのは一回以内）。

## 計算量と契約

構築 $O(HW)$、問い合わせ $O(1)$。更新総計は $K$ 回に対し $O(K+HW\min(H,W))$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
