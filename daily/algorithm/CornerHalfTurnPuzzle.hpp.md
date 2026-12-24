---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerHalfTurnPuzzle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerHalfTurnPuzzle.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerHalfTurnPuzzle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CornerHalfTurnPuzzle.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nenum\
    \ class HalfTurnVerdict { solved, no_path_within_bound, state_limit };\nstruct\
    \ HalfTurnPlan {\n    HalfTurnVerdict verdict;\n    std::vector<Cell> corners;\n\
    };\n// Rotate one of the four (H-1)x(W-1) corner submatrices by 180 degrees. Involutive\
    \ moves.\ninline HalfTurnPlan corner_half_turn_puzzle(const Matrix &p, const Matrix\
    \ &q, int bound = 20,\n                                            std::size_t\
    \ max_states = 400000) {\n    if (bound < 0 || bound > 30)\n        throw std::invalid_argument(\"\
    bound outside [0,30]\");\n    auto [h, w] = detail::shape(p);\n    if (detail::shape(q)\
    \ != detail::Shape{h, w})\n        return {HalfTurnVerdict::no_path_within_bound,\
    \ {}};\n    if (p == q)\n        return {HalfTurnVerdict::solved, {}};\n    if\
    \ (!bound || h < 2 || w < 2)\n        return {HalfTurnVerdict::no_path_within_bound,\
    \ {}};\n    using State = std::vector<std::int32_t>;\n    using Ref = std::size_t;\n\
    \    auto flat = [](const Matrix &m) {\n        State v;\n        for (auto const\
    \ &r : m)\n            v.insert(v.end(), r.begin(), r.end());\n        return\
    \ v;\n    };\n    auto turn = [&](State z, int d) {\n        int top = d / 2,\
    \ l = d % 2;\n        for (int i = 0; i < h - 1; ++i)\n            for (int j\
    \ = 0; j < w - 1; ++j) {\n                int a = (top + i) * w + l + j, b = (top\
    \ + h - 2 - i) * w + l + w - 2 - j;\n                if (a < b)\n            \
    \        std::swap(z[a], z[b]);\n            }\n        return z;\n    };\n  \
    \  struct Node {\n        State s;\n        Ref parent;\n        int d, level;\n\
    \    };\n    using Side = std::pair<std::vector<Node>, std::map<State, Ref>>;\n\
    \    std::size_t count = 0;\n    auto side = [&](const Matrix &m, int depth) ->\
    \ std::optional<Side> {\n        if (count == max_states)\n            return\
    \ {};\n        Side a;\n        auto start = flat(m);\n        a.first.push_back({start,\
    \ 0, -1, 0});\n        a.second.emplace(std::move(start), 0);\n        ++count;\n\
    \        for (Ref i = 0; i < a.first.size(); ++i) {\n            int lev = a.first[i].level;\n\
    \            if (lev == depth)\n                break;\n            for (int d\
    \ = 0; d < 4; ++d) {\n                if (d == a.first[i].d)\n               \
    \     continue;\n                auto n = turn(a.first[i].s, d);\n           \
    \     if (a.second.contains(n))\n                    continue;\n             \
    \   if (count == max_states)\n                    return {};\n               \
    \ a.second.emplace(n, a.first.size());\n                a.first.push_back({std::move(n),\
    \ i, d, lev + 1});\n                ++count;\n            }\n        }\n     \
    \   return a;\n    };\n    auto left = side(p, bound / 2);\n    if (!left)\n \
    \       return {HalfTurnVerdict::state_limit, {}};\n    auto right = side(q, bound\
    \ - bound / 2);\n    if (!right)\n        return {HalfTurnVerdict::state_limit,\
    \ {}};\n    int best = bound + 1;\n    Ref li = 0, ri = 0;\n    for (Ref i = 0;\
    \ i < left->first.size(); ++i) {\n        auto it = right->second.find(left->first[i].s);\n\
    \        if (it == right->second.end())\n            continue;\n        int c\
    \ = left->first[i].level + right->first[it->second].level;\n        if (c < best)\
    \ {\n            best = c;\n            li = i;\n            ri = it->second;\n\
    \        }\n    }\n    if (best > bound)\n        return {HalfTurnVerdict::no_path_within_bound,\
    \ {}};\n    auto path = [](const Side &a, Ref k) {\n        std::vector<Cell>\
    \ v;\n        while (a.first[k].d >= 0) {\n            auto d = a.first[k].d;\n\
    \            v.push_back({d / 2, d % 2});\n            k = a.first[k].parent;\n\
    \        }\n        return v;\n    };\n    auto a = path(*left, li), b = path(*right,\
    \ ri);\n    std::reverse(a.begin(), a.end());\n    a.insert(a.end(), b.begin(),\
    \ b.end());\n    return {HalfTurnVerdict::solved, std::move(a)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerHalfTurnPuzzle.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerHalfTurnPuzzle.hpp
layout: document
title: "\u56DB\u9685\u306E\u90E8\u5206\u9577\u65B9\u5F62\u3092\u534A\u56DE\u8EE2\u3059\
  \u308B"
---

高さ $H$・幅 $W$ の整数盤面に対し、四隅から一つ選び、その隅に接する $(H-1)\times(W-1)$ の長方形を半回転する。上限以下の最短列で目標にできるかを求める。

## API

`corner_half_turn_puzzle(p,q,bound=20,max_states=400000)`（名前空間 `eez::daily::board`）

`HalfTurnPlan{verdict,corners}` の座標は部分長方形左上（各軸 $0$ または $1$）。`solved` は最短、`no_path_within_bound` は指定手数以内に解なし、`state_limit` は探索を完了できなかった。上限は $0$～$30$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerHalfTurnPuzzle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=corner_half_turn_puzzle({{1,2,3},{4,5,6}},{{2,1,3},{4,5,6}},1);
    assert(p.verdict==HalfTurnVerdict::solved && p.corners.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

半回転は自分自身が逆操作。始点から手数上限の半分まで、目標から残り半分まで幅優先探索し、両側に現れた盤面で距離和を最小化する。上限以内のどの解も途中で二探索範囲の共通点を通る。

## 計算量と契約

両側の訪問状態総数を $S\ge2$ として、盤面ベクトルの辞書比較を含む時間 $O(SHW\log S)$、空間 $O(SHW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
