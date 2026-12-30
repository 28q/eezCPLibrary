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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlimeFrontierGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlimeFrontierGrowth.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SlimeFrontierGrowth.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SlimeFrontierGrowth.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlimeFrontierGrowth.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\nstruct SlimeGrowth{std::uint64_t volume;std::vector<Cell>\
    \ order;};\ninline SlimeGrowth slime_frontier_growth(const std::vector<std::vector<std::uint64_t>>&\
    \ a,Cell start,std::uint64_t x){\n    auto [h,w]=detail::shape(a);if(!x||start.r<0||start.r>=h||start.c<0||start.c>=w)throw\
    \ std::invalid_argument(\"seed or factor\");\n    for(const auto& row:a)for(auto\
    \ v:row)if(!v)throw std::invalid_argument(\"zero volume\");\n    using Item=std::pair<std::uint64_t,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ pq;\n    std::vector<char> seen(h*w);seen[start.r*w+start.c]=1;\n    auto expose=[&](int\
    \ r,int c){for(int d=0;d<4;++d){int i=r+detail::dr[d],j=c+detail::dc[d];\n   \
    \     if(i>=0&&i<h&&j>=0&&j<w&&!seen[i*w+j]){seen[i*w+j]=1;pq.emplace(a[i][j],i*w+j);}}};\n\
    \    SlimeGrowth out{a[start.r][start.c],{}};expose(start.r,start.c);\n    while(!pq.empty()){auto\
    \ [v,k]=pq.top();if(v>(out.volume-1)/x)break;pq.pop();\n        if(v>std::numeric_limits<std::uint64_t>::max()-out.volume)throw\
    \ std::overflow_error(\"volume\");\n        out.volume+=v;out.order.push_back({k/w,k%w});expose(k/w,k%w);}\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlimeFrontierGrowth.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlimeFrontierGrowth.hpp
layout: document
title: "\u7DCF\u91CD\u307F\u306B\u5BFE\u3059\u308B\u6BD4\u7387\u5236\u7D04\u4ED8\u304D\
  \u96A3\u63A5\u30BB\u30EB\u8FFD\u52A0\u306E\u6700\u5927\u6210\u5206\u91CD\u307F"
---

正の体積を持つ盤で始点を一つ支配する。辺で領域に接するセルの体積 v が現在の総体積 S に対して $Xv<S$ のときだけ吸収できる。達成できる最大総体積を求める。

## API

`slime_frontier_growth(a,start,x)` 。非空の uint64_t 正整数盤、$X>0$。始点は出力順に含めない。達成体積が uint64_t を超える場合は `overflow_error`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlimeFrontierGrowth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=slime_frontier_growth({{9,2,4,14}},{0,0},2);
    assert(p.volume==15 && p.order.size()==2);
}
~~~
{% endraw %}

## 正当性

吸収で体積は増えるだけで他の候補が消えない。現在の最小境界セルさえ吸収できなければ手詰まり、できれば先に吸収しても将来の可能性を失わない。厳密な積比較は $(S-1)/X$ と比較してあふれを避ける。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。等号では吸収できない。
