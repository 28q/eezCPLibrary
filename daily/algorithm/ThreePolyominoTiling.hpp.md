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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePolyominoTiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePolyominoTiling.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePolyominoTiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePolyominoTiling.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\nstruct PolyominoPlacement {\n    int quarter_turns, dr, dc;\n}; // rotate\
    \ within the original 4x4, then translate\n// Three 4x4 bitmaps; tile exactly\
    \ the target cells without overlap. Rotation allowed, reflection forbidden.\n\
    inline std::optional<std::array<PolyominoPlacement, 3>>\nthree_polyomino_tiling(const\
    \ std::array<Bits, 3> &pieces, const Bits &target) {\n    auto mask = [](const\
    \ Bits &a) {\n        if (detail::bits(a) != detail::Shape{4, 4})\n          \
    \  throw std::invalid_argument(\"polyomino grid not 4x4\");\n        unsigned\
    \ m = 0;\n        for (int i = 0; i < 16; ++i)\n            if (a[i / 4][i % 4]\
    \ == '1')\n                m |= 1U << i;\n        return m;\n    };\n    unsigned\
    \ goal = mask(target);\n    using Opt = std::pair<unsigned, PolyominoPlacement>;\n\
    \    std::array<std::vector<Opt>, 3> opts;\n    int cells = 0;\n    for (int z\
    \ = 0; z < 3; ++z) {\n        unsigned v = mask(pieces[z]);\n        cells +=\
    \ std::popcount(v);\n        if (!v) {\n            opts[z].push_back({0, {0,\
    \ 0, 0}});\n            continue;\n        }\n        std::vector<unsigned> seen;\n\
    \        for (int t = 0; t < 4; ++t) {\n            for (int dr = -3; dr <= 3;\
    \ ++dr)\n                for (int dc = -3; dc <= 3; ++dc) {\n                \
    \    bool ok = true;\n                    unsigned placed = 0;\n             \
    \       for (int k = 0; k < 16; ++k)\n                        if ((v >> k) & 1)\
    \ {\n                            int r = k / 4 + dr, c = k % 4 + dc;\n       \
    \                     if (r < 0 || r > 3 || c < 0 || c > 3) {\n              \
    \                  ok = false;\n                                break;\n     \
    \                       }\n                            placed |= 1U << (4 * r\
    \ + c);\n                        }\n                    if (ok && (placed & ~goal)\
    \ == 0 &&\n                        std::find(seen.begin(), seen.end(), placed)\
    \ == seen.end()) {\n                        seen.push_back(placed);\n        \
    \                opts[z].push_back({placed, {t, dr, dc}});\n                 \
    \   }\n                }\n            unsigned n = 0;\n            for (int k\
    \ = 0; k < 16; ++k)\n                if ((v >> k) & 1)\n                    n\
    \ |= 1U << (4 * (k % 4) + 3 - k / 4);\n            v = n;\n        }\n    }\n\
    \    if (cells != std::popcount(goal))\n        return {};\n    std::map<unsigned,\
    \ PolyominoPlacement> last;\n    for (auto v : opts[2])\n        last.insert(v);\n\
    \    for (auto a : opts[0])\n        for (auto b : opts[1])\n            if (!(a.first\
    \ & b.first)) {\n                auto it = last.find(goal ^ (a.first | b.first));\n\
    \                if (it != last.end())\n                    return std::array<PolyominoPlacement,\
    \ 3>{a.second, b.second, it->second};\n            }\n    return {};\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreePolyominoTiling.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreePolyominoTiling.hpp
layout: document
title: "\u4E09\u679A\u306E\u30DD\u30EA\u30AA\u30DF\u30CE\u3092\u56DE\u3057\u3066 4\xD7\
  4 \u306E\u76EE\u6A19\u306B\u6577\u304F"
---

$4\times4$ で表した三枚のポリオミノに対し、個別の九十度回転と平行移動だけで、指定したセル群をちょうど一度ずつ埋める配置を求める。反転不可。

## API

`three_polyomino_tiling(pieces,target)`（名前空間 `eez::daily::board`）

`array<Bits,3>` と目標の `Bits`。`optional<array<PolyominoPlacement,3>>` の `{quarter_turns,dr,dc}` は元の 4×4 座標で時計回りに回した後に加えるずれ。空ピースも可。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreePolyominoTiling.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    eez::daily::board::Bits unit={"1000","0000","0000","0000"};
    auto p=three_polyomino_tiling({unit,unit,unit},{"1110","0000","0000","0000"});
    assert(p.has_value());
}
~~~
{% endraw %}

## 判定の根拠

各向きの塗りセルがすべて盤内かつ目標内に収まる平行移動を列挙する。一枚目と二枚目の配置が交差しなければ、三枚目が埋めるべき残りの 16 bit マスクは一意。三枚目の配置辞書を引いて完全被覆を確かめる。

## 計算量と契約

固定 4×4。異なる合法配置数を $A,B,C$ とすると、候補列挙後は $C\ge2$ で時間 $O((AB+C)\log C)$、空間 $O(A+B+C)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
