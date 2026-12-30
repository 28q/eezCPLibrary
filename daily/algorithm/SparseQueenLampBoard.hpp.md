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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseQueenLampBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseQueenLampBoard.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseQueenLampBoard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseQueenLampBoard.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace eez::daily::board\
    \ {\nclass SparseQueenLampBoard {\n    int n_;\n    std::set<std::pair<int, int>>\
    \ active_;\n    std::map<std::int64_t, std::int64_t> row_, col_, plus_, minus_;\n\
    \    bool in(Cell x) const { return x.r >= 0 && x.c >= 0 && x.r < n_ && x.c <\
    \ n_; }\n    void valid(Cell x) const {\n        if (!in(x))\n            throw\
    \ std::out_of_range(\"lamp cell\");\n    }\n    void counts(Cell x, int delta)\
    \ {\n        auto set = [&](auto &m, std::int64_t k) {\n            auto &v =\
    \ m[k];\n            v += delta;\n            if (!v)\n                m.erase(k);\n\
    \        };\n        set(row_, x.r);\n        set(col_, x.c);\n        set(plus_,\
    \ std::int64_t(x.r) + x.c);\n        set(minus_, std::int64_t(x.r) - x.c);\n \
    \   }\n\n  public:\n    explicit SparseQueenLampBoard(int n) : n_(n) {\n     \
    \   if (n < 0)\n            throw std::invalid_argument(\"negative lamp board\"\
    );\n    }\n    bool enable(Cell x) {\n        valid(x);\n        if (!active_.emplace(x.r,\
    \ x.c).second)\n            return false;\n        counts(x, 1);\n        return\
    \ true;\n    }\n    bool disable(Cell x) {\n        valid(x);\n        if (!active_.erase({x.r,\
    \ x.c}))\n            return false;\n        counts(x, -1);\n        return true;\n\
    \    }\n    bool lit(Cell x) const {\n        valid(x);\n        return row_.contains(x.r)\
    \ || col_.contains(x.c) || plus_.contains(std::int64_t(x.r) + x.c) ||\n      \
    \         minus_.contains(std::int64_t(x.r) - x.c);\n    }\n    bool query_and_extinguish(Cell\
    \ x) {\n        bool b = lit(x);\n        for (int dr = -1; dr <= 1; ++dr)\n \
    \           for (int dc = -1; dc <= 1; ++dc) {\n                Cell y{x.r + dr,\
    \ x.c + dc};\n                if (in(y))\n                    disable(y);\n  \
    \          }\n        return b;\n    }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseQueenLampBoard.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseQueenLampBoard.hpp
layout: document
title: "\u884C\u30FB\u5217\u30FB\u5BFE\u89D2\u7DDA\u306E\u70B9\u5B58\u5728\u7167\u4F1A\
  \u3068\u516B\u8FD1\u508D\u30FB\u81EA\u8EAB\u306E\u70B9\u524A\u9664"
---

巨大な正方形盤面で点灯中のランプは同じ行・列・二方向の斜線を照らす。あるセルが照らされているかを調べた直後、その周囲八マスと自身を一斉に消灯する操作を扱う。

## API

`SparseQueenLampBoard(n)`（名前空間 `eez::daily::board`）

`enable(cell),disable(cell)` は状態が変わったかを返す。`lit(cell)` は非破壊。`query_and_extinguish(cell)` は消灯**前**の判定値。点灯重複を数えない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseQueenLampBoard.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    SparseQueenLampBoard g(1000000000);
    g.enable({3,4});
    assert(g.query_and_extinguish({4,5}) && !g.lit({3,4}));
}
~~~
{% endraw %}

## 判定の根拠

点灯セル集合に加え、行番号・列番号・座標和・座標差ごとに点灯個数を管理する。対象線のどれかの個数が正なら点灯状態。周囲の高々九セルのみを集合から引く。盤面全体を確保しない。

## 計算量と契約

点灯数 $L\ge2$ で各操作 $O(\log L)$、空間 $O(L)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
