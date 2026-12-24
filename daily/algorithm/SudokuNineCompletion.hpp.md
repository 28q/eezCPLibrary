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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SudokuNineCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SudokuNineCompletion.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SudokuNineCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SudokuNineCompletion.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nenum class SudokuVerdict { none, unique, multiple,\
    \ search_limit };\nstruct SudokuNineResult {\n    SudokuVerdict verdict;\n   \
    \ Bits example;\n    std::size_t visited;\n};\ninline SudokuNineResult sudoku_nine_completion(Bits\
    \ grid, std::size_t limit = 1000000) {\n    auto [h, w] = detail::shape(grid);\n\
    \    if (h != 9 || w != 9)\n        throw std::invalid_argument(\"expected 9x9\"\
    );\n    std::array<int, 9> row{}, col{}, box{};\n    bool conflict = false;\n\
    \    for (int r = 0; r < 9; ++r)\n        for (int c = 0; c < 9; ++c) {\n    \
    \        char x = grid[r][c];\n            if (x == '.')\n                continue;\n\
    \            if (x < '1' || x > '9')\n                throw std::invalid_argument(\"\
    digit or . required\");\n            int k = (r / 3) * 3 + c / 3, b = 1 << (x\
    \ - '1');\n            conflict |= (row[r] | col[c] | box[k]) & b ? true : false;\n\
    \            row[r] |= b;\n            col[c] |= b;\n            box[k] |= b;\n\
    \        }\n    if (conflict)\n        return {SudokuVerdict::none, {}, 0};\n\
    \    SudokuNineResult out{SudokuVerdict::none, {}, 0};\n    int found = 0;\n \
    \   bool stopped = false;\n    auto visit = [&](auto &&self) -> void {\n     \
    \   if (found == 2 || stopped)\n            return;\n        if (out.visited >=\
    \ limit) {\n            stopped = true;\n            return;\n        }\n    \
    \    ++out.visited;\n        int best = 10, r = -1, c = -1, choice = 0;\n    \
    \    for (int i = 0; i < 9; ++i)\n            for (int j = 0; j < 9; ++j)\n  \
    \              if (grid[i][j] == '.') {\n                    int m = 511 & ~(row[i]\
    \ | col[j] | box[(i / 3) * 3 + j / 3]);\n                    int n = std::popcount(unsigned(m));\n\
    \                    if (n < best) {\n                        best = n;\n    \
    \                    r = i;\n                        c = j;\n                \
    \        choice = m;\n                    }\n                }\n        if (r\
    \ < 0) {\n            if (++found == 1)\n                out.example = grid;\n\
    \            return;\n        }\n        int k = (r / 3) * 3 + c / 3;\n      \
    \  for (int m = choice; m; m &= m - 1) {\n            int b = m & -m;\n      \
    \      grid[r][c] = char('1' + std::countr_zero(unsigned(b)));\n            row[r]\
    \ ^= b;\n            col[c] ^= b;\n            box[k] ^= b;\n            self(self);\n\
    \            row[r] ^= b;\n            col[c] ^= b;\n            box[k] ^= b;\n\
    \            grid[r][c] = '.';\n        }\n    };\n    visit(visit);\n    out.verdict\
    \ = found == 2 ? SudokuVerdict::multiple\n                  : stopped  ? SudokuVerdict::search_limit\n\
    \                  : found    ? SudokuVerdict::unique\n                      \
    \       : SudokuVerdict::none;\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SudokuNineCompletion.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SudokuNineCompletion.hpp
layout: document
title: "9\xD79 \u6570\u72EC\u306E\u89E3\u306E\u6709\u7121\u3068\u4E00\u610F\u6027"
---

与えられた9×9の数字盤の空所を埋め、各行、列、3×3ブロックで1～9が一度ずつ現れるようにする。解なし・唯一・複数を判定する。

## API

`sudoku_nine_completion(P,limit=1000000)`（名前空間 `eez::daily::board`）

`.` は空き、`1`～`9` は固定値。`example` は発見済みの解、`visited` は探索局面数。`search_limit` は証明未完であって解なしではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SudokuNineCompletion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    Bits empty(9,std::string(9,'.')); auto r=sudoku_nine_completion(empty,0); assert(r.verdict==SudokuVerdict::search_limit);
}
~~~
{% endraw %}

## 判定の根拠

制約から候補を除き、候補が最も少ない空所から分岐する。二解発見で複数は確定し、打ち切らず全探索できた場合だけ解なし・唯一を確定する。固定値同士の衝突は探索前に弾く。

## 計算量と契約

訪問数 $T$、81マス固定として時間 $O(81T)$、探索スタック深さは高々82。上限は壁時計時間ではなく訪問局面数。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
