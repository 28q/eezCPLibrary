---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDominoFace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDominoFace.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformDominoFace.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDominoFace.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ minimum_uniform_domino_rotations(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ bones){\n    if(bones.empty())return 0;\n    std::optional<std::size_t> best;\n\
    \    for(auto label:{bones.front().first,bones.front().second}){\n        std::size_t\
    \ top=0,bottom=0;bool ok=true;\n        for(auto [x,y]:bones){if(x!=label&&y!=label){ok=false;break;}top+=x!=label;bottom+=y!=label;}\n\
    \        const auto c=std::min(top,bottom);if(ok&&(!best||c<*best))best=c;\n \
    \   }return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDominoFace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDominoFace.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ minimum_uniform_domino_rotations(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ bones){\n    if(bones.empty())return 0;\n    std::optional<std::size_t> best;\n\
    \    for(auto label:{bones.front().first,bones.front().second}){\n        std::size_t\
    \ top=0,bottom=0;bool ok=true;\n        for(auto [x,y]:bones){if(x!=label&&y!=label){ok=false;break;}top+=x!=label;bottom+=y!=label;}\n\
    \        const auto c=std::min(top,bottom);if(ok&&(!best||c<*best))best=c;\n \
    \   }return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformDominoFace.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformDominoFace.hpp
layout: document
title: "\u5404\u30C9\u30DF\u30CE\u3092\u53CD\u8EE2\u3057\u3066\u7247\u5074\u306E\u8A18\
  \u53F7\u3092\u4E00\u8272\u306B\u3059\u308B"
---

上下に記号のあるドミノを複数並べる。1 手で任意の一枚を反転し、その上下の記号を入れ替えられる。片側は上でも下でもよい。 一色にする最少反転数を求める。

## API

`minimum_uniform_domino_rotations(bones)` に各枚のラベル対を渡す（任意の32ビット記号）。不可能なら `nullopt`、空なら 0。

~~~cpp
#include "daily/algorithm/UniformDominoFace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> v{ {3,1}, {1,4}, {1,2} };
    assert(minimum_uniform_domino_rotations(v)==1);
}
~~~

## 正当性と計算量

最終色はどの一枚にも含まれるので、先頭ドミノの二種類だけが候補。色とそろえる側を固定すると、その側にもともと色がなければ必ず反転が必要。いずれの面にもないドミノがあればこの候補は不可能。

枚数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
