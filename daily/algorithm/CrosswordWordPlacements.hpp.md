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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrosswordWordPlacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrosswordWordPlacements.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrosswordWordPlacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CrosswordWordPlacements.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ CrosswordPlacement {\n    Cell start;\n    int dr, dc;\n};\n// A word fills\
    \ an entire maximal unblocked horizontal/vertical slot in either reading direction.\n\
    inline std::vector<CrosswordPlacement> crossword_word_placements(const Bits &p,\
    \ const std::string &word) {\n    auto [h, w] = detail::shape(p);\n    if (word.empty())\n\
    \        throw std::invalid_argument(\"empty word\");\n    for (char c : word)\n\
    \        if (c == '.' || c == '#')\n            throw std::invalid_argument(\"\
    reserved word character\");\n    std::vector<CrosswordPlacement> out;\n    auto\
    \ slot = [&](int r, int c, int dr, int dc, int len) {\n        if (static_cast<std::size_t>(len)\
    \ != word.size())\n            return;\n        for (int rev : {0, 1}) {\n   \
    \         int y = r + (rev ? (len - 1) * dr : 0), x = c + (rev ? (len - 1) * dc\
    \ : 0);\n            int a = rev ? -dr : dr, b = rev ? -dc : dc;\n           \
    \ bool ok = true;\n            for (int k = 0; k < len; ++k) {\n             \
    \   char v = p[y + k * a][x + k * b];\n                if (v != '.' && v != word[k])\
    \ {\n                    ok = false;\n                    break;\n           \
    \     }\n            }\n            if (ok)\n                out.push_back({{y,\
    \ x}, a, b});\n        }\n    };\n    for (int i = 0; i < h; ++i)\n        for\
    \ (int j = 0; j < w;) {\n            if (p[i][j] == '#') {\n                ++j;\n\
    \                continue;\n            }\n            int l = j;\n          \
    \  while (j < w && p[i][j] != '#')\n                ++j;\n            slot(i,\
    \ l, 0, 1, j - l);\n        }\n    for (int j = 0; j < w; ++j)\n        for (int\
    \ i = 0; i < h;) {\n            if (p[i][j] == '#') {\n                ++i;\n\
    \                continue;\n            }\n            int l = i;\n          \
    \  while (i < h && p[i][j] != '#')\n                ++i;\n            slot(l,\
    \ j, 1, 0, i - l);\n        }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrosswordWordPlacements.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrosswordWordPlacements.hpp
layout: document
title: "\u30AF\u30ED\u30B9\u30EF\u30FC\u30C9\u306E\u4E00\u67A0\u306B\u5358\u8A9E\u3092\
  \u633F\u3059"
---

黒マス、空白、既知文字の盤面と単語に対し、水平または垂直の黒で区切られた最大区間をちょうど使う合法な書き込み位置をすべて求める。逆読みも許す。

## API

`crossword_word_placements(p,word)`（名前空間 `eez::daily::board`）

`#` は黒、`.` は空き、それ以外は既存の 1 バイト文字。返す `{start,dr,dc}` は先頭位置と進行方向。長さ一や回文の場合でも、別の向きでの読みは別の位置付けとして列挙する。空単語は不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrosswordWordPlacements.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=crossword_word_placements({"#a.#"},"ab");
    assert(p.size()==1 && p[0].start.c==1);
}
~~~
{% endraw %}

## 判定の根拠

各行・列を黒マスで最大区間に分割する。長さが一致する区間だけ、両方向について既知文字がすべて一致するか調べる。一方向の走査で各セルが候補区間に含まれる回数は高々一。

## 計算量と契約

時間 $O(HW+L)$（単語長 $L$）、出力を除く追加空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
