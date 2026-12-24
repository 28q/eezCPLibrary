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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleOneCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleOneCover.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleOneCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleOneCover.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n\nnamespace eez::daily::board\
    \ {\nstruct CoverBox {\n    int t, b, l, r;\n};\nstruct ThreeBoxCover {\n    int\
    \ area;\n    std::array<CoverBox, 3> boxes;\n};\ninline std::optional<ThreeBoxCover>\
    \ three_rectangle_one_cover(const Bits &g) {\n    auto [h, w] = detail::bits(g);\n\
    \    if (!h || !w)\n        return std::nullopt;\n    std::vector<std::vector<int>>\
    \ p(h + 1, std::vector<int>(w + 1));\n    for (int i = 0; i < h; ++i) {\n    \
    \    int sum = 0;\n        for (int j = 0; j < w; ++j) {\n            sum += g[i][j]\
    \ == '1';\n            p[i + 1][j + 1] = p[i][j + 1] + sum;\n        }\n    }\n\
    \    auto count = [&](int t, int b, int l, int r) { return (p[b][r] - p[t][r])\
    \ - (p[b][l] - p[t][l]); };\n    if (p[h][w] < 3)\n        return std::nullopt;\n\
    \    auto first = [](int lo, int hi, auto pred) {\n        while (lo < hi) {\n\
    \            int m = lo + (hi - lo) / 2;\n            if (pred(m))\n         \
    \       hi = m;\n            else\n                lo = m + 1;\n        }\n  \
    \      return lo;\n    };\n    auto trim = [&](CoverBox x) {\n        auto [t,\
    \ b, l, r] = x;\n        return CoverBox{first(t, b - 1, [&](int i) { return count(t,\
    \ i + 1, l, r) > 0; }),\n                        first(t + 1, b, [&](int i) {\
    \ return count(i, b, l, r) == 0; }),\n                        first(l, r - 1,\
    \ [&](int j) { return count(t, b, l, j + 1) > 0; }),\n                       \
    \ first(l + 1, r, [&](int j) { return count(t, b, j, r) == 0; })};\n    };\n \
    \   std::optional<ThreeBoxCover> ans;\n    auto offer = [&](CoverBox a, CoverBox\
    \ b, CoverBox c) {\n        std::array<CoverBox, 3> boxes{a, b, c};\n        int\
    \ cost = 0;\n        for (auto &x : boxes) {\n            if (!count(x.t, x.b,\
    \ x.l, x.r))\n                return;\n            x = trim(x);\n            cost\
    \ += (x.b - x.t) * (x.r - x.l);\n        }\n        if (!ans || cost < ans->area)\n\
    \            ans = ThreeBoxCover{cost, boxes};\n    };\n    for (int i = 1; i\
    \ < h; ++i) {\n        for (int k = i + 1; k < h; ++k)\n            offer({0,\
    \ i, 0, w}, {i, k, 0, w}, {k, h, 0, w});\n        for (int j = 1; j < w; ++j)\
    \ {\n            offer({0, i, 0, w}, {i, h, 0, j}, {i, h, j, w});\n          \
    \  offer({i, h, 0, w}, {0, i, 0, j}, {0, i, j, w});\n            offer({0, h,\
    \ 0, j}, {0, i, j, w}, {i, h, j, w});\n            offer({0, h, j, w}, {0, i,\
    \ 0, j}, {i, h, 0, j});\n        }\n    }\n    for (int j = 1; j < w; ++j)\n \
    \       for (int k = j + 1; k < w; ++k)\n            offer({0, h, 0, j}, {0, h,\
    \ j, k}, {0, h, k, w});\n    return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeRectangleOneCover.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeRectangleOneCover.hpp
layout: document
title: "\u9ED2\u30DE\u30B9\u3092\u975E\u4EA4\u5DEE\u306E\u4E09\u9577\u65B9\u5F62\u3067\
  \u8986\u3046\u6700\u5C0F\u9762\u7A4D"
---

二値盤で全黒マスを覆い、各一個以上の黒マスを含む互いに重ならない軸平行長方形をちょうど三つ選び、面積和を最小化する。

## API

`three_rectangle_one_cover(P)`（名前空間 `eez::daily::board`）

`nullopt` は黒が3個未満。`area` と `boxes` を返す。各箱の行区間 `[t,b)`、列区間 `[l,r)` は半開で、辺や角での接触は可。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRectangleOneCover.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=three_rectangle_one_cover({"10101"}); assert(r && r->area==3);
}
~~~
{% endraw %}

## 判定の根拠

各箱対は水平か垂直に分離できる。三対のうち同軸の二対に共通する箱は、片側に偏っていればその箱を、両側に分かれていれば端の箱を一本の直線で切り離せる。二段の切断六配置を列挙し各領域を黒マスの外接矩形へ縮める。

## 計算量と契約

時間 $O(HW+(H^2+W^2+HW)(\log(H+1)+\log(W+1)))$、領域 $O(HW)$。外接矩形の四境界は二次元累積和と二分探索で求める。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
