---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleABCBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleABCBoard.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleABCBoard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleABCBoard.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\n// N is 3,4,5. Put A,B,C once in each row and column with given first visible\
    \ letters.\ninline std::optional<Bits> visible_abc_board(const std::string &left,\
    \ const std::string &top) {\n    if (left.size() != top.size() || left.size()\
    \ < 3 || left.size() > 5)\n        throw std::invalid_argument(\"visible ABC board\
    \ needs N=3..5\");\n    auto valid = [](char c) { return c >= 'A' && c <= 'C';\
    \ };\n    for (char c : left)\n        if (!valid(c))\n            throw std::invalid_argument(\"\
    invalid row clue\");\n    for (char c : top)\n        if (!valid(c))\n       \
    \     throw std::invalid_argument(\"invalid column clue\");\n    int n = static_cast<int>(left.size());\n\
    \    Bits board(n, std::string(n, '.'));\n    std::vector<std::vector<std::string>>\
    \ options(n);\n    for (int a = 0; a < n; ++a)\n        for (int b = 0; b < n;\
    \ ++b)\n            for (int c = 0; c < n; ++c) {\n                if (a == b\
    \ || a == c || b == c)\n                    continue;\n                std::string\
    \ row(n, '.');\n                row[a] = 'A';\n                row[b] = 'B';\n\
    \                row[c] = 'C';\n                for (int i = 0; i < n; ++i)\n\
    \                    if (row[std::min({a, b, c})] == left[i])\n              \
    \          options[i].push_back(row);\n            }\n    auto dfs = [&](auto\
    \ &&self, int i, std::array<int, 5> seen) -> bool {\n        if (i == n)\n   \
    \         return true;\n        for (auto const &row : options[i]) {\n       \
    \     auto s = seen;\n            bool ok = true;\n            for (int j = 0;\
    \ j < n; ++j) {\n                if (row[j] != '.') {\n                    int\
    \ b = 1 << (row[j] - 'A');\n                    if ((s[j] & b) || (!s[j] && row[j]\
    \ != top[j])) {\n                        ok = false;\n                       \
    \ break;\n                    }\n                    s[j] |= b;\n            \
    \    }\n                if (3 - std::popcount(static_cast<unsigned>(s[j])) > n\
    \ - i - 1) {\n                    ok = false;\n                    break;\n  \
    \              }\n            }\n            if (!ok)\n                continue;\n\
    \            board[i] = row;\n            if (self(self, i + 1, s))\n        \
    \        return true;\n        }\n        return false;\n    };\n    if (!dfs(dfs,\
    \ 0, {}))\n        return {};\n    return board;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VisibleABCBoard.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VisibleABCBoard.hpp
layout: document
title: "\u884C\u30FB\u5217\u306E\u30E9\u30D9\u30EB\u6570\u3068\u6700\u521D\u306E\u975E\
  \u7A7A\u30E9\u30D9\u30EB\u6307\u5B9A\u306B\u3088\u308B\u914D\u7F6E\u69CB\u6210"
---

$3\le N\le5$ の正方形に A,B,C を各行各列にちょうど一個ずつ配置する。左から見た各行、上から見た各列の最初の文字が指定どおりになる盤面を求める。

## API

`visible_abc_board(left,top)`（名前空間 `eez::daily::board`）

`optional<vector<string>>`。空きは `.`。文字・長さが契約外なら `invalid_argument`、有効な指定で解がなければ `nullopt`。任意サイズのラテン方陣ソルバーではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisibleABCBoard.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=visible_abc_board("ABC","ABC");
    assert(p && p->size()==3);
}
~~~
{% endraw %}

## 判定の根拠

各行で A,B,C を置く相異なる三マスを列挙し、左端の手掛かりで絞る。行を上から決めると各列の最初の文字と、既に使った色の集合だけで矛盾と残りマス数不足を判定できる。枝を捨てるのはこれらの必要条件を破ったときだけなので解を取りこぼさない。

## 計算量と契約

行ごとの候補上限は $B=N(N-1)(N-2)/3$。最悪時間 $O(N^2B^N)$、空間 $O(N^2 B)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
