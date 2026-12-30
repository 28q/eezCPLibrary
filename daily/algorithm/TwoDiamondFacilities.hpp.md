---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_03.cpp
    title: tests/sequence_grid2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_03_samples.cpp
    title: tests/sequence_grid2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDiamondFacilities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDiamondFacilities.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoDiamondFacilities.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDiamondFacilities.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDiamondFacilities.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FacilityPair{int covered;Cell first,second;};\ninline std::optional<FacilityPair>\
    \ two_diamond_facilities(const Bits& g,int d){\n    if(d<0)throw std::invalid_argument(\"\
    negative radius\");\n    auto [h,w]=detail::shape(g);std::vector<Cell> p;\n  \
    \  for(int r=0;r<h;++r)for(int c=0;c<w;++c){if(g[r][c]=='.')p.push_back({r,c});else\
    \ if(g[r][c]!='#')throw std::invalid_argument(\"floor\");}\n    int n=static_cast<int>(p.size());if(n<2)return\
    \ std::nullopt;\n    std::size_t words=(p.size()+63)/64;\n    std::vector<std::vector<std::uint64_t>>\
    \ cover(n,std::vector<std::uint64_t>(words));\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)\n        if(std::int64_t(std::abs(p[i].r-p[j].r))+std::abs(p[i].c-p[j].c)<=d)cover[i][j/64]|=std::uint64_t(1)<<(j%64);\n\
    \    FacilityPair best{-1,p[0],p[1]};\n    for(int i=0;i<n;++i)for(int j=0;j<i;++j){int\
    \ cnt=0;\n        for(std::size_t k=0;k<words;++k)cnt+=std::popcount(cover[i][k]|cover[j][k]);\n\
    \        if(cnt>best.covered)best={cnt,p[j],p[i]};}\n    return best;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoDiamondFacilities.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDiamondFacilities.hpp
layout: document
title: "\u4E8C\u3064\u306E\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u7403\u306B\
  \u3088\u308B\u6709\u52B9\u30BB\u30EB\u306E\u6700\u5927\u88AB\u8986\u6570"
---

床と使用禁止セルの盤に、異なる床を二つ選んで設備を置く。いずれかからマンハッタン距離 D 以内の床の数を最大化する。障害物は距離の計算を遮らない。

## API

`two_diamond_facilities(g,d)`。床 `.`、使用禁止 `#`、$D\ge0$。床が2セル未満なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDiamondFacilities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=two_diamond_facilities({"..#.."},1);
    assert(p&&p->covered==4);
}
~~~
{% endraw %}

## 正当性

各配置候補に対し届く床の集合をビット列で作る。全ての異なる二位置を一度ずつ列挙し、二列のORの立ったビット数を取るため、重複を一度だけ数えた厳密な最適値になる。

## 計算量・制約

床数 $F$、64ビット語数 $B=\lceil F/64\rceil$ として時間 $O(HW+F^2 B)$、領域 $O(FB)$。施設数を入力として一般化した問題ではない。
