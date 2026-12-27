---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedDirectionKeypadCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedDirectionKeypadCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NestedDirectionKeypadCosts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedDirectionKeypadCosts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedDirectionKeypadCosts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\nclass NestedDirectionKeypadCosts {\n  using U =\
    \ std::uint64_t;\n  using Table = std::vector<std::vector<U>>;\n  static Table\
    \ layer(const std::vector<std::string> &pad, const std::string &symbols,\n   \
    \                  const Table &up) {\n    int n = symbols.size(), h = pad.size(),\
    \ w = pad[0].size();\n    std::vector<Cell> p(n);\n    for (int i = 0; i < h;\
    \ ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (pad[i][j] != ' ') {\n\
    \          p[symbols.find(pad[i][j])] = {i, j};\n        }\n      }\n    }\n \
    \   Table result(n, std::vector<U>(n, UINT64_MAX));\n    for (int a = 0; a < n;\
    \ ++a) {\n      std::vector<U> d(n * 5, UINT64_MAX);\n      using P = std::pair<U,\
    \ int>;\n      std::priority_queue<P, std::vector<P>, std::greater<P>> q;\n  \
    \    d[5 * a + 4] = 0;\n      q.emplace(0, 5 * a + 4);\n      while (!q.empty())\
    \ {\n        auto [cost, s] = q.top();\n        q.pop();\n        if (cost !=\
    \ d[s]) {\n          continue;\n        }\n        int at = s / 5, last = s %\
    \ 5;\n        result[a][at] = std::min(result[a][at], cost + up[last][4]);\n \
    \       for (int k = 0; k < 4; ++k) {\n          int y = p[at].r + detail::dr[k],\
    \ x = p[at].c + detail::dc[k];\n          if (y < 0 || x < 0 || y >= h || x >=\
    \ w || pad[y][x] == ' ') {\n            continue;\n          }\n          int\
    \ v = 5 * int(symbols.find(pad[y][x])) + k;\n          U nc = cost + up[last][k];\n\
    \          if (nc < d[v]) {\n            d[v] = nc;\n            q.emplace(nc,\
    \ v);\n          }\n        }\n      }\n    }\n    return result;\n  }\n  Table\
    \ costs;\n  std::string digit = \"0123456789A\";\n\npublic:\n  explicit NestedDirectionKeypadCosts(int\
    \ count) {\n    if (count < 0 || count > 25) {\n      throw std::invalid_argument(\"\
    keypad layers\");\n    }\n    Table d(5, std::vector<U>(5, 1));\n    for (int\
    \ i = 0; i < count; ++i) {\n      d = layer({\" ^A\", \"<v>\"}, \"^>v<A\", d);\n\
    \    }\n    costs = layer({\"789\", \"456\", \"123\", \" 0A\"}, digit, d);\n \
    \ }\n  U presses(const std::string &known) const {\n    U sum = 0;\n    int prev\
    \ = 10;\n    for (char c : known) {\n      auto p = digit.find(c);\n      if (p\
    \ == std::string::npos) {\n        throw std::invalid_argument(\"numeric keypad\
    \ symbol\");\n      }\n      U x = costs[prev][p];\n      if (sum > UINT64_MAX\
    \ - x) {\n        throw std::overflow_error(\"key presses\");\n      }\n     \
    \ sum += x;\n      prev = int(p);\n    }\n    return sum;\n  }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedDirectionKeypadCosts.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedDirectionKeypadCosts.hpp
layout: document
title: "\u56FA\u5B9A\u306E\u65B9\u5411\u30AD\u30FC\u76E4\u3092\u591A\u6BB5\u306B\u3064\
  \u306A\u3044\u3060\u3068\u304D\u306E\u6700\u5C11\u62BC\u4E0B\u6570\u3092\u6C42\u3081\
  \u308B"
---

下段の数値盤を0個以上の方向キー盤を経由して操作し、与えた既知の数字列とAを入力する。方向は移動、Aは現在キーの押下で、穴へは進めない。最上段の人によるボタン押下数の最小を求める。

## API

`NestedDirectionKeypadCosts(layers)` で0〜25段を前計算し、`presses(known_digits_and_A)`。全カーソルはAから開始。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedDirectionKeypadCosts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    NestedDirectionKeypadCosts p(2); assert(p.presses("029A")==68);
}
~~~
{% endraw %}

## 正当性

あるキーを押し終えると直接上の盤はAに戻る。上段を一つ動かし押すコスト表が分かれば、現在の盤上位置と上段の直前の押下キーの対でDijkstraし、任意の有効な移動列と最後のAを最小化できる。これを人の単位押下から数値盤まで積み上げる。幾何学的な最短移動だけに限定しない。

## 計算量・制約

二種の盤サイズは固定。段数 $L$ の前計算は $O(L+1)$、以後は入力長 $N$ ごとに $O(N)$。状態表の空間は $O(1)$。
