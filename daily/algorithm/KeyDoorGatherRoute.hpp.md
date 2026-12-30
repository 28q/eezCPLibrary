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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorGatherRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorGatherRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorGatherRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorGatherRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nenum\
    \ class KeyDoorVerdict { solved, impossible, state_limit };\nstruct KeyDoorPlan\
    \ {\n    KeyDoorVerdict verdict;\n    std::string commands;\n};\n// Collect all\
    \ distinct lowercase keys a..f; each door A..F needs the corresponding key.\n\
    inline KeyDoorPlan key_door_gather_route(const Bits &field, Cell start, std::size_t\
    \ max_states = 300000) {\n    auto [h, w] = detail::shape(field);\n    unsigned\
    \ goal = 0;\n    for (const auto &row : field)\n        for (char v : row) {\n\
    \            if (v >= 'a' && v <= 'f')\n                goal |= 1U << (v - 'a');\n\
    \            else if (v != '#' && v != '.' && !(v >= 'A' && v <= 'F'))\n     \
    \           throw std::invalid_argument(\"invalid key maze tile\");\n        }\n\
    \    if (start.r < 0 || start.c < 0 || start.r >= h || start.c >= w)\n       \
    \ throw std::invalid_argument(\"bad start\");\n    char first = field[start.r][start.c];\n\
    \    if (first == '#' || (first >= 'A' && first <= 'F'))\n        throw std::invalid_argument(\"\
    start blocked\");\n    unsigned initial = first >= 'a' && first <= 'f' ? 1U <<\
    \ (first - 'a') : 0;\n    if (initial == goal)\n        return {KeyDoorVerdict::solved,\
    \ {}};\n    if (!max_states)\n        return {KeyDoorVerdict::state_limit, {}};\n\
    \    struct Node {\n        Cell p;\n        unsigned keys;\n        std::size_t\
    \ parent;\n        int d;\n    };\n    auto key = [&](Cell x, unsigned k) { return\
    \ (std::uint64_t(x.r * w + x.c) << 6) | k; };\n    std::map<std::uint64_t, std::size_t>\
    \ seen{{key(start, initial), 0}};\n    std::vector<Node> q{{start, initial, 0,\
    \ -1}};\n    for (std::size_t z = 0; z < q.size(); ++z) {\n        auto n = q[z];\n\
    \        for (int d = 0; d < 4; ++d) {\n            Cell y{n.p.r + detail::dr[d],\
    \ n.p.c + detail::dc[d]};\n            if (y.r < 0 || y.c < 0 || y.r >= h || y.c\
    \ >= w)\n                continue;\n            char ch = field[y.r][y.c];\n \
    \           if (ch == '#' || (ch >= 'A' && ch <= 'F' && !(n.keys >> (ch - 'A')\
    \ & 1)))\n                continue;\n            auto k = n.keys;\n          \
    \  if (ch >= 'a' && ch <= 'f')\n                k |= 1U << (ch - 'a');\n     \
    \       if (k == goal) {\n                std::string s(1, \"URDL\"[d]);\n   \
    \             for (auto i = z; q[i].d >= 0; i = q[i].parent)\n               \
    \     s += \"URDL\"[q[i].d];\n                std::reverse(s.begin(), s.end());\n\
    \                return {KeyDoorVerdict::solved, std::move(s)};\n            }\n\
    \            auto id = key(y, k);\n            if (seen.contains(id))\n      \
    \          continue;\n            if (q.size() == max_states)\n              \
    \  return {KeyDoorVerdict::state_limit, {}};\n            seen[id] = q.size();\n\
    \            q.push_back({y, k, z, d});\n        }\n    }\n    return {KeyDoorVerdict::impossible,\
    \ {}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KeyDoorGatherRoute.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KeyDoorGatherRoute.hpp
layout: document
title: "\u30E9\u30D9\u30EB\u96C6\u5408\u306E\u53CE\u96C6\u72B6\u614B\u3068\u9032\u5165\
  \u6761\u4EF6\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
---

壁付き迷路に英小文字 a～f の鍵と対応する A～F の扉がある。始点から、存在する種類の鍵をすべて回収する最短経路を求める。

## API

`key_door_gather_route(field,start,max_states=300000)`（名前空間 `eez::daily::board`）

床 `.`、壁 `#`。同じ種類の鍵は一つ取ればよく、対応鍵のない扉は通れない。始点が鍵なら初めから取得。`KeyDoorPlan{verdict,commands}` は `solved,impossible,state_limit` を区別する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KeyDoorGatherRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=key_door_gather_route({".aAb"},{0,0});
    assert(p.verdict==KeyDoorVerdict::solved && p.commands=="RRR");
}
~~~
{% endraw %}

## 判定の根拠

現在位置と既に持つ鍵の 6 bit マスクで、今後通行できる床・扉が決まる。四方向の合法な移動を幅優先探索する。初めて全種類を得た時点での移動数が最短。

## 計算量と契約

訪問状態数 $S\le64HW$ に対し、$S\ge2$ で時間 $O(HW+S\log S)$、空間 $O(S)$（辞書で訪問済みを管理）。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
