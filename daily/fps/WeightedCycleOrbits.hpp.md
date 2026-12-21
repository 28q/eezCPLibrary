---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps/CountingSeries.hpp
    title: "\u90E8\u5206\u548C\u306E\u500B\u6570\u30FBEuler \u5909\u63DB\u30FBStirling\
      \ \u6570\u30FBBell \u6570\u3068\u6BCD\u95A2\u6570"
  - icon: ':x:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':x:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':x:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':x:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':x:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_cycle_orbits.cpp
    title: tests/daily_weighted_cycle_orbits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/
    - https://github.com/28q/eezCPLibrary/blob/main/docs/fps/WeightedCycleOrbits.md
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/fps/WeightedCycleOrbits.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://28q.github.io/eezCPLibrary/\n// Guide: https://github.com/28q/eezCPLibrary/blob/main/docs/fps/WeightedCycleOrbits.md\n\
    #pragma once\n#include \"CountingSeries.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\n\nstruct WeightedCycleOrbits {\n    Series necklaces, bracelets;\n    Series\
    \ primitive_necklaces, primitive_bracelets;\n};\n\n// a[w] colors of positive\
    \ weight w. Count nonempty words by total weight,\n// modulo rotations (necklaces),\
    \ or rotations and reversals (bracelets).\ninline WeightedCycleOrbits weighted_cycle_orbits(const\
    \ Series& a) {\n    const usize n=a.size();\n    if (!n) return {};\n    if (n>ntt998::max_size/2)\
    \ throw std::length_error(\"weighted cycle precision\");\n    counting_detail::check(a);\n\
    \    auto necklaces=cycle(a);\n    Series doubled(n); // one reflected pair must\
    \ use the same color: A(x^2), not A(x)^2.\n    for (usize i=1;i<=(n-1)/2;++i)\
    \ doubled[2*i]=a[i];\n    const mint half=mint(2).inv();\n    auto reflection=a+(a.mul(a,n)+doubled)*half;\n\
    \    // Reuse the length-n buffer for 1 - A(x^2).\n    doubled*=mint(-1);\n  \
    \  doubled[0]=1;\n    auto fixed=reflection.div(doubled,n);\n    auto bracelets=(necklaces+fixed)*half;\n\
    \    // Unique primitive root of each word, compatible with rotation and reversal.\n\
    \    // For either orbit relation: all[w] = sum_{k|w} primitive[w/k].\n    auto\
    \ pn=necklaces, pb=bracelets;\n    for (usize i=1;i<n;++i) {\n        for (usize\
    \ j=2*i;j<n;j+=i) { pn[j]-=pn[i]; pb[j]-=pb[i]; }\n    }\n    return {std::move(necklaces),std::move(bracelets),std::move(pn),std::move(pb)};\n\
    }\n\n} // namespace eez::daily::fps998\n"
  dependsOn:
  - daily/fps/CountingSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  isVerificationFile: false
  path: daily/fps/WeightedCycleOrbits.hpp
  requiredBy:
  - tests/daily_weighted_cycle_orbits.cpp
  timestamp: '2026-12-21 17:25:21+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/WeightedCycleOrbits.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u30CD\u30C3\u30AF\u30EC\u30B9\u30FB\u30D6\u30EC\u30B9\
  \u30EC\u30C3\u30C8\u306E\u6570\u3048\u4E0A\u3052"
---

## 問題

正の重さ $w$ ごとに、重さ $w$ のビーズの色数 $a_w$ が与えられる。同じ色は何回でも使える。全重さ $s$ の**空でない**輪の個数を、すべての $0\le s<N$ について求める。係数は $998244353$ で割った余り。

- ネックレス：回転で一致する輪を同じとみなす。
- ブレスレット：回転または裏返しで一致する輪を同じとみなす。
- 原始的な輪：より短い色列の $k\ge2$ 回の繰り返しでない輪。例えば、赤・赤は除くが、同じ重さでも赤・青は残す。

## API

`weighted_cycle_orbits(a)` に長さ $N$ の係数列を渡す。戻り値の次の 4 列はいずれも長さ $N$ で、添字はビーズ**個数**ではなく**全重さ**。

|列|同一視する操作|対象|
|---|---|---|
|`necklaces`|回転|すべて|
|`bracelets`|回転・裏返し|すべて|
|`primitive_necklaces`|回転|原始的な輪のみ|
|`primitive_bracelets`|回転・裏返し|原始的な輪のみ|

$N=0$ は空の結果。$a_0\ne0$ は `invalid_argument`、$N>2^{22}$ は `length_error`。空の輪は数えないので、どの列も定数項は $0$。

## 考え方と計算量

$A(x)=\sum_{w\ge1}a_w x^w$、$T=A(x^2)$ とする。鏡映で対になるビーズは**同じ色**なので、その一組は $A(x)^2$ でなく $T$ で数える。

ビーズ数が奇数の鏡映では中央に 1 個、偶数の 2 種類の鏡映では中央に 2 個または 0 個が固定される。鏡映の寄与を個数ごとに平均して足すと $R=(A+(A^2+T)/2)/(1-T)$。回転による個数列を $C=\mathrm{cycle}(A)$ とすると、Burnside の補題よりブレスレットの個数列は $(C+R)/2$。

どの輪も原始的な輪の繰り返しに一意に分解でき、裏返しても繰り返し回数は変わらない。各全重さの個数から、その真の約数に対応する原始的な輪を引いて原始数を得る。

時間 $O(N\log N)$、追加領域 $O(N)$。ビーズ数だけが固定された一様な色集合の単一クエリには [NecklaceBraceletCount](../math/NecklaceBraceletCount.md) も使える。

## 使用例

~~~cpp
#include "daily/fps/WeightedCycleOrbits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series a(5); a[1]=a[2]=1;
    auto r=weighted_cycle_orbits(a);
    assert(r.necklaces[4]==3); // 1111, 112, 22
    assert(r.primitive_bracelets[4]==1); // 112 だけ

    Series b(7); b[1]=2; // 全色の重さが 1
    auto s=weighted_cycle_orbits(b);
    assert(s.necklaces[6]==14 && s.bracelets[6]==13);
    assert(s.primitive_necklaces[6]==9 && s.primitive_bracelets[6]==8);
}
~~~
