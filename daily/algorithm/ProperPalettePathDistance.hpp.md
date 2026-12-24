---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProperPalettePathDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperPalettePathDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProperPalettePathDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperPalettePathDistance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Point +/-1 modulo palette, while forbidding equal adjacent colors at all\
    \ times.\n// Exact within the original contest bounds, keeping every sum within\
    \ int64.\ninline std::optional<std::int64_t> proper_palette_path_distance(\n \
    \       std::span<const int> p,std::span<const int> q,int palette){\n    if(p.size()!=q.size()\
    \ || palette<2)return std::nullopt;\n    const auto n=p.size();if(n>200000 ||\
    \ palette>1000000)throw std::length_error(\"proper path bounds\");\n    auto legal=[&](auto\
    \ a){for(std::size_t i=0;i<a.size();++i){\n        if(a[i]<0 || a[i]>=palette\
    \ || (i && a[i]==a[i-1]))return false;}\n        return true;};\n    if(!legal(p)||!legal(q))return\
    \ std::nullopt;\n    if(!n)return 0;\n    if(palette==2 && n>1)return std::equal(p.begin(),p.end(),q.begin())?std::optional<std::int64_t>{0}:std::nullopt;\n\
    \    std::int64_t a=p[0],b=q[0];std::vector<std::int64_t> diff{a-b};diff.reserve(n);\n\
    \    for(std::size_t i=1;i<n;++i){\n        a+=(p[i]-p[i-1]+palette)%palette;b+=(q[i]-q[i-1]+palette)%palette;diff.push_back(a-b);\n\
    \    }\n    std::nth_element(diff.begin(),diff.begin()+n/2,diff.end());const auto\
    \ med=diff[n/2];\n    const auto t=med/palette-(med%palette<0);\n    auto score=[&](std::int64_t\
    \ shift){std::int64_t count=0;for(auto x:diff){x-=shift;count+=x<0?-x:x;}return\
    \ count;};\n    return std::min(score(t*palette),score((t+1)*palette));\n}\n}\
    \  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperPalettePathDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProperPalettePathDistance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Point +/-1 modulo palette, while forbidding equal adjacent colors at all\
    \ times.\n// Exact within the original contest bounds, keeping every sum within\
    \ int64.\ninline std::optional<std::int64_t> proper_palette_path_distance(\n \
    \       std::span<const int> p,std::span<const int> q,int palette){\n    if(p.size()!=q.size()\
    \ || palette<2)return std::nullopt;\n    const auto n=p.size();if(n>200000 ||\
    \ palette>1000000)throw std::length_error(\"proper path bounds\");\n    auto legal=[&](auto\
    \ a){for(std::size_t i=0;i<a.size();++i){\n        if(a[i]<0 || a[i]>=palette\
    \ || (i && a[i]==a[i-1]))return false;}\n        return true;};\n    if(!legal(p)||!legal(q))return\
    \ std::nullopt;\n    if(!n)return 0;\n    if(palette==2 && n>1)return std::equal(p.begin(),p.end(),q.begin())?std::optional<std::int64_t>{0}:std::nullopt;\n\
    \    std::int64_t a=p[0],b=q[0];std::vector<std::int64_t> diff{a-b};diff.reserve(n);\n\
    \    for(std::size_t i=1;i<n;++i){\n        a+=(p[i]-p[i-1]+palette)%palette;b+=(q[i]-q[i-1]+palette)%palette;diff.push_back(a-b);\n\
    \    }\n    std::nth_element(diff.begin(),diff.begin()+n/2,diff.end());const auto\
    \ med=diff[n/2];\n    const auto t=med/palette-(med%palette<0);\n    auto score=[&](std::int64_t\
    \ shift){std::int64_t count=0;for(auto x:diff){x-=shift;count+=x<0?-x:x;}return\
    \ count;};\n    return std::min(score(t*palette),score((t+1)*palette));\n}\n}\
    \  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProperPalettePathDistance.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProperPalettePathDistance.hpp
layout: document
title: "\u96A3\u63A5\u8272\u3092\u4E00\u81F4\u3055\u305B\u305A\u5186\u5F62\u8272\u9806\
  \u3092\u4E00\u6BB5\u305A\u3064\u52D5\u304B\u3059"
---

隣同士の色を異なるまま保ち、一点の色を環状の色順で一段だけ進退して指定列へ変える。 最小操作回数または到達不能。

## API

`eez::daily::proper_palette_path_distance(p,q,palette)`

色数 M≥2、値域 [0,M)。N≤200000、M≤1000000 の範囲（超過は `std::length_error`）。入力の隣接同色や不能は `std::nullopt`。

**計算量：** 中央値選択の平均 $O(N)$ 時間、$O(N)$ 空間（std::nth_element）。

## 使用例

~~~cpp
#include "daily/algorithm/ProperPalettePathDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1},q{1,2};
    assert(proper_palette_path_distance(p,q,3)==2);
    assert(!proper_palette_path_distance(p,std::vector<int>{1,0},2));
}
~~~

## 成立する理由

各列を、隣接差が 1 以上 $M-1$ 以下になるよう整数直線へ持ち上げる。一点の合法な変更は対応する座標の ±1。目標側は全体に $tM$ を足した全てが候補。$M>2$ では、二つの道の座標別の最小値まで一方ずつ下げて戻せる。下げたい点を隣が妨げるならその隣も下げる必要がある。隣接差の下限と上限は異なり、同じ辺が両方向を妨げることはないため、道上の依存列は必ず止まる。よって各持ち上げ間の座標差の絶対値和が達成可能。両列の差の中央値の上下にある $M$ の倍数だけ試す。$M=2$ で長さ 2 以上では全点が凍結する。

関連問題：[AtCoder ARC182 D](https://atcoder.jp/contests/arc182/tasks/arc182_d)。
