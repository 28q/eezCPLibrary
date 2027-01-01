---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorKnightHole.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorKnightHole.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoColorKnightHole.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorKnightHole.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorKnightHole.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\ninline std::optional<int> two_color_knight_hole(const\
    \ Bits &a, const Bits &b, int cap = 10) {\n  if (cap < 0 || cap > 10) {\n    throw\
    \ std::invalid_argument(\"limit 0..10\");\n  }\n  using K = std::uint32_t;\n \
    \ auto encode = [](const Bits &g) {\n    if (detail::shape(g) != detail::Shape{5,\
    \ 5}) {\n      throw std::invalid_argument(\"5x5\");\n    }\n    int hole = -1;\n\
    \    K mask = 0;\n    for (int i = 0; i < 25; ++i) {\n      char x = g[i / 5][i\
    \ % 5];\n      if (x == '1') {\n        mask |= 1u << i;\n      } else if (x ==\
    \ ' ' && hole < 0) {\n        hole = i;\n      } else if (x != '0') {\n      \
    \  throw std::invalid_argument(\"pieces\");\n      }\n    }\n    if (hole < 0\
    \ || std::popcount(mask) != 12) {\n      throw std::invalid_argument(\"12+12+1\"\
    );\n    }\n    return (mask << 5) | K(hole);\n  };\n  auto search = [](K src,\
    \ int limit) {\n    std::unordered_map<K, int> d{{src, 0}};\n    std::vector<K>\
    \ q{src};\n    for (std::size_t i = 0; i < q.size(); ++i) {\n      K key = q[i],\
    \ mask = key >> 5;\n      int v = key & 31, dist = d.at(key);\n      if (dist\
    \ == limit) {\n        continue;\n      }\n      for (int r = 0; r < 5; ++r) {\n\
    \        for (int c = 0; c < 5; ++c) {\n          if (std::abs(r - v / 5) * std::abs(c\
    \ - v % 5) == 2) {\n            int t = r * 5 + c;\n            K m = mask;\n\
    \            if ((m >> t) & 1) {\n              m ^= (1u << v) | (1u << t);\n\
    \            }\n            K nk = (m << 5) | K(t);\n            if (d.emplace(nk,\
    \ dist + 1).second) {\n              q.push_back(nk);\n            }\n       \
    \   }\n        }\n      }\n    }\n    return d;\n  };\n  K x = encode(a), y =\
    \ encode(b);\n  auto l = search(x, cap / 2), r = search(y, (cap + 1) / 2);\n \
    \ int z = cap + 1;\n  for (auto [s, v] : l) {\n    auto j = r.find(s);\n    if\
    \ (j != r.end()) {\n      z = std::min(z, v + j->second);\n    }\n  }\n  if (z\
    \ > cap) {\n    return {};\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoColorKnightHole.hpp
  requiredBy:
  - tests/sequence_grid2_40_samples.cpp
  - tests/sequence_grid2_40.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoColorKnightHole.hpp
layout: document
title: "1 \u7A7A\u304D\u30BB\u30EB\u306E 5\xD75 \u683C\u5B50\u306B\u304A\u3051\u308B\
  \u4E8C\u5024\u30CA\u30A4\u30C8\u79FB\u52D5\u306E\u5236\u9650\u6DF1\u3055\u5230\u9054\
  \u6027"
---

5×5盤に二色のナイトを12個ずつと空き一マスを置く。空きへ通常のナイト跳躍を繰り返して指定の目標盤に移す最小手数を、上限十手以内で求める。

## API

`two_color_knight_hole(from,to,limit=10)`。各行は0,1,空白の5文字。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoColorKnightHole.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a; for(auto r:{"11111","01111","00 11","00001","00000"}) a.emplace_back(r);
    Bits b=a; std::swap(b[2][2],b[0][1]); assert(two_color_knight_hole(a,b)==1);
}
~~~
{% endraw %}

## 正当性

跳躍は可逆である。出発盤から床(L/2)、目標盤から天井(L/2)の半径でBFSし、共通状態に至る距離和を最小化する。長さL以下のどの解もこの分割に含まれる。

## 計算量・制約

上限 $0\le L\le10$、両方向で実際に発見した状態数 $S$ に対し期待時間・空間 $O(S)$。
