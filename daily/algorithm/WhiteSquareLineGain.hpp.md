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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteSquareLineGain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteSquareLineGain.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteSquareLineGain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteSquareLineGain.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ WhiteSquarePlan {\n    int white_lines;\n    Cell top_left;\n};\n// Repaint\
    \ one k x k square to 0; maximize number of entirely zero rows plus zero columns.\n\
    inline std::optional<WhiteSquarePlan> white_square_line_gain(const Bits &p, int\
    \ k) {\n    if (k <= 0)\n        throw std::invalid_argument(\"nonpositive square\"\
    );\n    auto [h, w] = detail::bits(p);\n    if (k > h || k > w)\n        return\
    \ {};\n    int H = h - k + 1, W = w - k + 1, base = 0;\n    std::vector<std::int64_t>\
    \ d(H * W);\n    auto add = [&](int t, int l, int b, int r) {\n        t = std::max(t,\
    \ 0);\n        l = std::max(l, 0);\n        b = std::min(b, H - 1);\n        r\
    \ = std::min(r, W - 1);\n        if (t > b || l > r)\n            return;\n  \
    \      ++d[t * W + l];\n        if (b + 1 < H)\n            --d[(b + 1) * W +\
    \ l];\n        if (r + 1 < W)\n            --d[t * W + (r + 1)];\n        if (b\
    \ + 1 < H && r + 1 < W)\n            ++d[(b + 1) * W + (r + 1)];\n    };\n   \
    \ for (int i = 0; i < h; ++i) {\n        int l = w, r = -1;\n        for (int\
    \ j = 0; j < w; ++j)\n            if (p[i][j] == '1') {\n                l = std::min(l,\
    \ j);\n                r = j;\n            }\n        if (r < 0)\n           \
    \ ++base;\n        else\n            add(i - k + 1, r - k + 1, i, l);\n    }\n\
    \    for (int j = 0; j < w; ++j) {\n        int t = h, b = -1;\n        for (int\
    \ i = 0; i < h; ++i)\n            if (p[i][j] == '1') {\n                t = std::min(t,\
    \ i);\n                b = i;\n            }\n        if (b < 0)\n           \
    \ ++base;\n        else\n            add(b - k + 1, j - k + 1, t, j);\n    }\n\
    \    WhiteSquarePlan out{-1, {0, 0}};\n    for (int i = 0; i < H; ++i) {\n   \
    \     std::int64_t acc = 0;\n        for (int j = 0; j < W; ++j) {\n         \
    \   int x = i * W + j;\n            acc += d[x];\n            d[x] = acc + (i\
    \ ? d[x - W] : 0);\n            auto v = base + d[x];\n            if (v > out.white_lines)\n\
    \                out = {static_cast<int>(v), {i, j}};\n        }\n    }\n    return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WhiteSquareLineGain.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WhiteSquareLineGain.hpp
layout: document
title: "\u767D\u3044\u6B63\u65B9\u5F62\u3092\u4E00\u679A\u7F6E\u3044\u3066\u771F\u767D\
  \u306A\u884C\u30FB\u5217\u3092\u6700\u5927\u5316\u3059\u308B"
---

二値盤面の盤内に $K\times K$ の白い正方形を一枚置き、覆ったセルをすべて 0 にする。全セルが 0 の行数と列数の和の最大値を求める。

## API

`white_square_line_gain(p,k)`（名前空間 `eez::daily::board`）

`optional<WhiteSquarePlan>` は `white_lines` と `top_left`。盤面に入りきらなければ `nullopt`、$K\le0$ は不正。元から真白な線も数える。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteSquareLineGain.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=white_square_line_gain({"100","000","001"},1);
    assert(p && p->white_lines==4);
}
~~~
{% endraw %}

## 判定の根拠

ある非白行が白になる条件は、その行が縦の塗り範囲に入り、最左・最右の 1 がともに横の塗り範囲に入ること。これは配置左上の集合上の長方形になる。列も同様。各長方形へ一ずつ二次元差分加算し、最大の点を読む。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
