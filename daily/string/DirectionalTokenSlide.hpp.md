---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_directional_token_slide.cpp
    title: tests/daily_directional_token_slide.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DirectionalTokenSlide.hpp
  bundledCode: "#line 2 \"daily/string/DirectionalTokenSlide.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// A token walks from 'from' to 'to', one cell at a time, in the current\
    \ board.\nstruct DirectionalTokenSlideRun {\n    std::size_t from, to;\n};\nstruct\
    \ DirectionalTokenSlidePlan {\n    std::uint64_t moves;\n    std::vector<DirectionalTokenSlideRun>\
    \ runs;\n};\n\nnamespace directional_token_slide_detail {\ntemplate<class OnMove>\n\
    inline std::optional<std::uint64_t> scan(std::string_view p, std::string_view\
    \ q, OnMove on_move) {\n    if (p.size() != q.size()) return std::nullopt;\n \
    \   const std::size_t n = p.size();\n    std::uint64_t moves = 0;\n    bool overflow\
    \ = false;\n    std::size_t i = 0, j = 0;\n    for (;;) {\n        while (i <\
    \ n && p[i] == '_') ++i;\n        while (j < n && q[j] == '_') ++j;\n        if\
    \ (i == n || j == n) {\n            if (i != j) return std::nullopt;\n       \
    \     if (overflow) throw std::overflow_error(\"directional token slide count\"\
    );\n            return moves;\n        }\n        const char t = p[i];\n     \
    \   if ((t != 'L' && t != 'R') || t != q[j]) return std::nullopt;\n        if\
    \ ((t == 'L' && j > i) || (t == 'R' && j < i)) return std::nullopt;\n        if\
    \ (i != j) {\n            const std::size_t d = i < j ? j - i : i - j;\n     \
    \       if (d > std::numeric_limits<std::uint64_t>::max() - moves) overflow =\
    \ true;\n            else moves += static_cast<std::uint64_t>(d);\n          \
    \  on_move(DirectionalTokenSlideRun{i, j});\n        }\n        ++i;\n       \
    \ ++j;\n    }\n}\n} // namespace directional_token_slide_detail\n\n// Exactly\
    \ the two unit moves \"_L\" -> \"L_\" and \"R_\" -> \"_R\" are allowed.\ninline\
    \ std::optional<std::uint64_t> directional_token_slide_distance(\n    std::string_view\
    \ source, std::string_view target) {\n    return directional_token_slide_detail::scan(source,\
    \ target, [](DirectionalTokenSlideRun) {});\n}\n\ninline std::optional<DirectionalTokenSlidePlan>\
    \ directional_token_slide_plan(\n    std::string_view source, std::string_view\
    \ target) {\n    DirectionalTokenSlidePlan plan{};\n    std::vector<DirectionalTokenSlideRun>\
    \ right;\n    const auto distance = directional_token_slide_detail::scan(source,\
    \ target, [&](auto run) {\n        (run.from > run.to ? plan.runs : right).push_back(run);\n\
    \    });\n    if (!distance) return std::nullopt;\n    plan.moves = *distance;\n\
    \    // Left movers first, left to right. Right movers next, right to left.\n\
    \    plan.runs.insert(plan.runs.end(), right.rbegin(), right.rend());\n    return\
    \ plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DirectionalTokenSlide.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// A token walks from 'from' to 'to', one cell at a time, in the current\
    \ board.\nstruct DirectionalTokenSlideRun {\n    std::size_t from, to;\n};\nstruct\
    \ DirectionalTokenSlidePlan {\n    std::uint64_t moves;\n    std::vector<DirectionalTokenSlideRun>\
    \ runs;\n};\n\nnamespace directional_token_slide_detail {\ntemplate<class OnMove>\n\
    inline std::optional<std::uint64_t> scan(std::string_view p, std::string_view\
    \ q, OnMove on_move) {\n    if (p.size() != q.size()) return std::nullopt;\n \
    \   const std::size_t n = p.size();\n    std::uint64_t moves = 0;\n    bool overflow\
    \ = false;\n    std::size_t i = 0, j = 0;\n    for (;;) {\n        while (i <\
    \ n && p[i] == '_') ++i;\n        while (j < n && q[j] == '_') ++j;\n        if\
    \ (i == n || j == n) {\n            if (i != j) return std::nullopt;\n       \
    \     if (overflow) throw std::overflow_error(\"directional token slide count\"\
    );\n            return moves;\n        }\n        const char t = p[i];\n     \
    \   if ((t != 'L' && t != 'R') || t != q[j]) return std::nullopt;\n        if\
    \ ((t == 'L' && j > i) || (t == 'R' && j < i)) return std::nullopt;\n        if\
    \ (i != j) {\n            const std::size_t d = i < j ? j - i : i - j;\n     \
    \       if (d > std::numeric_limits<std::uint64_t>::max() - moves) overflow =\
    \ true;\n            else moves += static_cast<std::uint64_t>(d);\n          \
    \  on_move(DirectionalTokenSlideRun{i, j});\n        }\n        ++i;\n       \
    \ ++j;\n    }\n}\n} // namespace directional_token_slide_detail\n\n// Exactly\
    \ the two unit moves \"_L\" -> \"L_\" and \"R_\" -> \"_R\" are allowed.\ninline\
    \ std::optional<std::uint64_t> directional_token_slide_distance(\n    std::string_view\
    \ source, std::string_view target) {\n    return directional_token_slide_detail::scan(source,\
    \ target, [](DirectionalTokenSlideRun) {});\n}\n\ninline std::optional<DirectionalTokenSlidePlan>\
    \ directional_token_slide_plan(\n    std::string_view source, std::string_view\
    \ target) {\n    DirectionalTokenSlidePlan plan{};\n    std::vector<DirectionalTokenSlideRun>\
    \ right;\n    const auto distance = directional_token_slide_detail::scan(source,\
    \ target, [&](auto run) {\n        (run.from > run.to ? plan.runs : right).push_back(run);\n\
    \    });\n    if (!distance) return std::nullopt;\n    plan.moves = *distance;\n\
    \    // Left movers first, left to right. Right movers next, right to left.\n\
    \    plan.runs.insert(plan.runs.end(), right.rbegin(), right.rend());\n    return\
    \ plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DirectionalTokenSlide.hpp
  requiredBy:
  - tests/daily_directional_token_slide.cpp
  timestamp: '2026-12-24 00:28:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DirectionalTokenSlide.hpp
layout: document
title: "L \u306E\u5DE6\u79FB\u52D5\u30FBR \u306E\u53F3\u79FB\u52D5\u306B\u3088\u308B\
  \u7A7A\u6B04\u4ED8\u304D\u6587\u5B57\u5217\u306E\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
---

## 問題

文字 `L`、`R`、空欄 `_` からなる等長の一次元列 $P,Q$ が与えられる。1回の操作では、`L` は左隣の `_`、`R` は右隣の `_` とだけ交換できる。文字の飛び越しや、`L` と `R` の交換は不可。$P$ を $Q$ にできるか、可能なら最小操作回数を求める。


例えば `_L__R__R_` から `L______RR` へは、左駒を 1 マス、右端の駒を 1 マス、残りの右駒を 3 マス動かす。答えは **5 手**。

## API

- `directional_token_slide_distance(P, Q)`：最小手数を `optional<uint64_t>` で返す。手順を保存しない。
- `directional_token_slide_plan(P, Q)`：`moves`（最小手数）と `runs`（その順番で実行できる圧縮手順）を返す。各 `{from, to}` は、現在の 0-indexed 盤面で `from` にいる駒を `to` まで 1 マスずつ動かす指示。一度に飛び越す操作ではない。

どちらも入力は `string_view`。長さの不一致・規定外の文字・変換不能の場合は `nullopt`。空盤面同士や同じ有効な盤面同士は 0 手。到達できても手数が `uint64_t` に収まらなければ `overflow_error`。

~~~cpp
#include "daily/string/DirectionalTokenSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p = directional_token_slide_plan("_L__R__R_", "L______RR");
    assert(p && p->moves == 5 && p->runs.size() == 3);
    assert(p->runs[0].from == 1 && p->runs[0].to == 0);
    assert(!directional_token_slide_distance("L_", "_L")); // L は右に動けない
}
~~~

## 判定と手順の根拠

駒同士は追い越せないので、左から $i$ 番目の駒は移動後も $i$ 番目である。対応する駒の種類が等しく、元の位置 $s_i$、目標の位置 $t_i$ が次を満たすことが必要になる。

- `L` なら $t_i\le s_i$。
- `R` なら $s_i\le t_i$。

これは十分でもある。まず `L` を左から順に目標位置まで動かす。前方の `L` は既に自分の目標位置におり、前方の `R` はその目標位置よりも右にはいない。どちらも今の駒の目標位置より左側にあるため、通路は空いている。次に `R` を右から順に動かせば、前方の駒はすべて自分の目標位置にいる。

各駒の進む向きは固定なので、成功するどの手順でも手数は $\sum_i \lvert s_i-t_i\rvert$。移動する各駒につき 1 区間の指示でこの手数を達成する。

## 計算量

盤面長 $N$ に対し両 API とも時間 $O(N)$。手数のみの追加領域は $O(1)$。圧縮手順は最大 $N$ 件で、構築時の領域は $O(N)$。手順全体を 1 手ずつ展開するときだけ手数に比例する時間がかかる。
