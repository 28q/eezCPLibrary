---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicCrosswordFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicCrosswordFill.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicCrosswordFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicCrosswordFill.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ PalindromeCrossword {\n    Bits filled;\n    int forced;\n};\ninline std::optional<PalindromeCrossword>\
    \ palindromic_crossword_fill(const Bits &g) {\n    auto [h, w] = detail::shape(g);\n\
    \    int n = h * w;\n    std::vector<int> par(n, -1);\n    auto root = [&](int\
    \ v) {\n        int r = v;\n        while (par[r] >= 0)\n            r = par[r];\n\
    \        while (v != r) {\n            int u = par[v];\n            par[v] = r;\n\
    \            v = u;\n        }\n        return r;\n    };\n    auto join = [&](int\
    \ a, int b) {\n        a = root(a);\n        b = root(b);\n        if (a == b)\n\
    \            return;\n        if (par[a] > par[b])\n            std::swap(a, b);\n\
    \        par[a] += par[b];\n        par[b] = a;\n    };\n    for (int i = 0; i\
    \ < h; ++i)\n        for (int j = 0; j < w; ++j) {\n            char c = g[i][j];\n\
    \            if (c != '.' && c != '#' && (c < 'A' || c > 'Z'))\n             \
    \   throw std::invalid_argument(\"invalid crossword cell\");\n        }\n    for\
    \ (bool flip : {false, true}) {\n        int outer = flip ? w : h, inner = flip\
    \ ? h : w;\n        auto id = [&](int i, int j) { return flip ? j * w + i : i\
    \ * w + j; };\n        for (int i = 0; i < outer; ++i)\n            for (int j\
    \ = 0; j < inner;) {\n                int k = j;\n                while (k < inner\
    \ && g[id(i, k) / w][id(i, k) % w] != '#')\n                    ++k;\n       \
    \         for (int a = j, b = k - 1; a < b; ++a, --b)\n                    join(id(i,\
    \ a), id(i, b));\n                j = k + 1;\n            }\n    }\n    std::vector<char>\
    \ val(n, 0);\n    for (int i = 0; i < n; ++i) {\n        char c = g[i / w][i %\
    \ w];\n        if (c >= 'A' && c <= 'Z') {\n            int r = root(i);\n   \
    \         if (val[r] && val[r] != c)\n                return std::nullopt;\n \
    \           val[r] = c;\n        }\n    }\n    PalindromeCrossword out{g, 0};\n\
    \    for (int i = 0; i < n; ++i)\n        if (g[i / w][i % w] == '.' && val[root(i)])\
    \ {\n            out.filled[i / w][i % w] = val[root(i)];\n            ++out.forced;\n\
    \        }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PalindromicCrosswordFill.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PalindromicCrosswordFill.hpp
layout: document
title: "\u5168\u6C34\u5E73\u30FB\u5782\u76F4\u6975\u5927\u9023\u7D9A\u533A\u9593\u306E\
  \u56DE\u6587\u5236\u7D04\u306B\u3088\u308B\u5F37\u5236\u30E9\u30D9\u30EB"
---

壁と一部の大文字が書かれた盤で、縦横の各極大な連続非壁区間を回文にする。矛盾の有無と、全ての完成盤で共通に定まる文字を求める。

## API

`palindromic_crossword_fill(P)`（名前空間 `eez::daily::board`）

`.` は空欄、`#` は壁、他は `A`～`Z`。`filled` は確定した文字だけ埋め、未確定を `.` のまま残す。`forced` は新規確定マス数。矛盾は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicCrosswordFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=palindromic_crossword_fill({"A.",".."}); assert(r && r->forced==3 && r->filled[1]=="AA");
}
~~~
{% endraw %}

## 判定の根拠

回文の対称位置は同じ文字でなければならない。それを縦横すべてでUnion-Findに記録する。同一成分に固定文字が二種なら矛盾、一種なら全点が強制、なければ成分ごとに文字を自由に選べる。

## 計算量と契約

時間 $O(HW\,\alpha(HW)+H+W)$、領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
