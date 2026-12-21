---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SternBrocotPath.hpp
  bundledCode: "#line 2 \"daily/math/SternBrocotPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct SternBrocotFraction {\n\
    \    std::uint64_t numerator,denominator;\n    friend bool operator==(const SternBrocotFraction&,const\
    \ SternBrocotFraction&)=default;\n};\nstruct SternBrocotRun {\n    bool right;\n\
    \    std::uint64_t count;\n    friend bool operator==(const SternBrocotRun&,const\
    \ SternBrocotRun&)=default;\n};\n\ninline std::vector<SternBrocotRun> stern_brocot_encode(std::uint64_t\
    \ a,std::uint64_t b) {\n    if(!a||!b)throw std::invalid_argument(\"Stern-Brocot\
    \ needs positive numerator and denominator\");\n    std::vector<SternBrocotRun>\
    \ path;\n    while(a!=b){\n        if(a>b){const auto t=(a-1)/b;path.push_back({true,t});a-=t*b;}\n\
    \        else {const auto t=(b-1)/a;path.push_back({false,t});b-=t*a;}\n    }\n\
    \    return path;\n}\n\nnamespace stern_brocot_detail {\ninline void validate(std::span<const\
    \ SternBrocotRun> path) {\n    for(std::size_t i=0;i<path.size();++i)\n      \
    \  if(!path[i].count||(i&&path[i-1].right==path[i].right))\n            throw\
    \ std::invalid_argument(\"noncanonical Stern-Brocot path\");\n}\ninline std::uint64_t\
    \ mul_add(std::uint64_t into,std::uint64_t src,std::uint64_t count) {\n    if(src&&count>(std::numeric_limits<std::uint64_t>::max()-into)/src)\n\
    \        throw std::overflow_error(\"Stern-Brocot fraction exceeds uint64_t\"\
    );\n    return into+src*count;\n}\n}\n\ninline std::pair<SternBrocotFraction,SternBrocotFraction>\
    \ stern_brocot_bounds(\n    std::span<const SternBrocotRun> path) {\n    stern_brocot_detail::validate(path);\n\
    \    SternBrocotFraction low{0,1},high{1,0};\n    for(const auto [right,k]:path){\n\
    \        auto& into=right?low:high;\n        const auto src=right?high:low;\n\
    \        into.numerator=stern_brocot_detail::mul_add(into.numerator,src.numerator,k);\n\
    \        into.denominator=stern_brocot_detail::mul_add(into.denominator,src.denominator,k);\n\
    \    }\n    return {low,high};\n}\ninline SternBrocotFraction stern_brocot_decode(std::span<const\
    \ SternBrocotRun> path) {\n    const auto [low,high]=stern_brocot_bounds(path);\n\
    \    return {stern_brocot_detail::mul_add(low.numerator,high.numerator,1),\n \
    \           stern_brocot_detail::mul_add(low.denominator,high.denominator,1)};\n\
    }\ninline std::vector<SternBrocotRun> stern_brocot_common_prefix(\n    std::span<const\
    \ SternBrocotRun> a,std::span<const SternBrocotRun> b) {\n    stern_brocot_detail::validate(a);stern_brocot_detail::validate(b);\n\
    \    std::vector<SternBrocotRun> out;\n    for(std::size_t i=0;i<std::min(a.size(),b.size())&&a[i].right==b[i].right;++i){\n\
    \        out.push_back({a[i].right,std::min(a[i].count,b[i].count)});\n      \
    \  if(a[i].count!=b[i].count)break;\n    }\n    return out;\n}\ninline std::optional<std::vector<SternBrocotRun>>\
    \ stern_brocot_ancestor_path(\n    std::span<const SternBrocotRun> path,std::uint64_t\
    \ depth) {\n    stern_brocot_detail::validate(path);\n    std::vector<SternBrocotRun>\
    \ out;\n    for(const auto [right,k]:path){\n        if(!depth)break;\n      \
    \  const auto used=std::min(depth,k);\n        out.push_back({right,used});\n\
    \        depth-=used;\n    }\n    if(depth)return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SternBrocotPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct SternBrocotFraction {\n    std::uint64_t\
    \ numerator,denominator;\n    friend bool operator==(const SternBrocotFraction&,const\
    \ SternBrocotFraction&)=default;\n};\nstruct SternBrocotRun {\n    bool right;\n\
    \    std::uint64_t count;\n    friend bool operator==(const SternBrocotRun&,const\
    \ SternBrocotRun&)=default;\n};\n\ninline std::vector<SternBrocotRun> stern_brocot_encode(std::uint64_t\
    \ a,std::uint64_t b) {\n    if(!a||!b)throw std::invalid_argument(\"Stern-Brocot\
    \ needs positive numerator and denominator\");\n    std::vector<SternBrocotRun>\
    \ path;\n    while(a!=b){\n        if(a>b){const auto t=(a-1)/b;path.push_back({true,t});a-=t*b;}\n\
    \        else {const auto t=(b-1)/a;path.push_back({false,t});b-=t*a;}\n    }\n\
    \    return path;\n}\n\nnamespace stern_brocot_detail {\ninline void validate(std::span<const\
    \ SternBrocotRun> path) {\n    for(std::size_t i=0;i<path.size();++i)\n      \
    \  if(!path[i].count||(i&&path[i-1].right==path[i].right))\n            throw\
    \ std::invalid_argument(\"noncanonical Stern-Brocot path\");\n}\ninline std::uint64_t\
    \ mul_add(std::uint64_t into,std::uint64_t src,std::uint64_t count) {\n    if(src&&count>(std::numeric_limits<std::uint64_t>::max()-into)/src)\n\
    \        throw std::overflow_error(\"Stern-Brocot fraction exceeds uint64_t\"\
    );\n    return into+src*count;\n}\n}\n\ninline std::pair<SternBrocotFraction,SternBrocotFraction>\
    \ stern_brocot_bounds(\n    std::span<const SternBrocotRun> path) {\n    stern_brocot_detail::validate(path);\n\
    \    SternBrocotFraction low{0,1},high{1,0};\n    for(const auto [right,k]:path){\n\
    \        auto& into=right?low:high;\n        const auto src=right?high:low;\n\
    \        into.numerator=stern_brocot_detail::mul_add(into.numerator,src.numerator,k);\n\
    \        into.denominator=stern_brocot_detail::mul_add(into.denominator,src.denominator,k);\n\
    \    }\n    return {low,high};\n}\ninline SternBrocotFraction stern_brocot_decode(std::span<const\
    \ SternBrocotRun> path) {\n    const auto [low,high]=stern_brocot_bounds(path);\n\
    \    return {stern_brocot_detail::mul_add(low.numerator,high.numerator,1),\n \
    \           stern_brocot_detail::mul_add(low.denominator,high.denominator,1)};\n\
    }\ninline std::vector<SternBrocotRun> stern_brocot_common_prefix(\n    std::span<const\
    \ SternBrocotRun> a,std::span<const SternBrocotRun> b) {\n    stern_brocot_detail::validate(a);stern_brocot_detail::validate(b);\n\
    \    std::vector<SternBrocotRun> out;\n    for(std::size_t i=0;i<std::min(a.size(),b.size())&&a[i].right==b[i].right;++i){\n\
    \        out.push_back({a[i].right,std::min(a[i].count,b[i].count)});\n      \
    \  if(a[i].count!=b[i].count)break;\n    }\n    return out;\n}\ninline std::optional<std::vector<SternBrocotRun>>\
    \ stern_brocot_ancestor_path(\n    std::span<const SternBrocotRun> path,std::uint64_t\
    \ depth) {\n    stern_brocot_detail::validate(path);\n    std::vector<SternBrocotRun>\
    \ out;\n    for(const auto [right,k]:path){\n        if(!depth)break;\n      \
    \  const auto used=std::min(depth,k);\n        out.push_back({right,used});\n\
    \        depth-=used;\n    }\n    if(depth)return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SternBrocotPath.hpp
  requiredBy:
  - tests/daily_polynomial_and_count_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
documentation_of: daily/math/SternBrocotPath.hpp
layout: document
title: "Stern\u2013Brocot \u6728\u306E\u5727\u7E2E\u30D1\u30B9"
---

正の有理数に対して、Stern–Brocot 木の根 $1/1$ からのパスを連長圧縮し、逆変換・共通祖先・子孫範囲を求める。

## API

- `stern_brocot_encode(a,b)`：正の分数を `{right,count}` の列へ変換する。既約でない分数も許す。分子・分母が0なら `std::invalid_argument`。分数1のパスは空。
- `stern_brocot_decode(path)`：既約分数に戻す。`stern_brocot_bounds(path)`：部分木の開区間の両端（下端・上端の順）。対象ノード自身はその内側に含まれる。$0$ は $0/1$、無限大は $1/0$。
- `stern_brocot_common_prefix(a,b)`：最小共通祖先へのパス。`stern_brocot_ancestor_path(path,depth)`：圧縮後の組数でなく元の1歩ずつを数え、根を深さ0とする指定深さの祖先。存在しなければ `std::nullopt`。
- 分子・分母・連続移動数は符号なし64ビット。パスを渡すときは連続移動数が正で、隣の組の方向が交互であること（違反は `std::invalid_argument`）。`decode` と `bounds` は復元する分子・分母が収まらなければ `std::overflow_error`。共通接頭辞と祖先の切り出しは座標を復元せず、パスだけを返す。

## 計算量

正の分数の符号化は $U=\min(a,b)>1$ で $O(\log U)$ 回の除算。片方が1なら定数回。パスを受け取る処理は入力された圧縮列の長さに対して線形。

~~~cpp
#include "daily/math/SternBrocotPath.hpp"
#include <cassert>
int main() {
    auto p=eez::daily::stern_brocot_encode(5,3);
    const auto a=eez::daily::stern_brocot_decode(p);
    assert(a.numerator==5 && a.denominator==3);
}
~~~
