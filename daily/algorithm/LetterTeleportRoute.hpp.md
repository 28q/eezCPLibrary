---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_01_samples.cpp
    title: tests/sequence_grid2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LetterTeleportRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LetterTeleportRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LetterTeleportRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LetterTeleportRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LetterTeleportRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int letter_teleport_route(const Bits& g,Cell\
    \ start,Cell goal){\n    auto [h,w]=detail::shape(g);std::array<std::vector<int>,26>\
    \ group;\n    auto at=[&](Cell p){if(p.r<0||p.r>=h||p.c<0||p.c>=w||g[p.r][p.c]=='#')throw\
    \ std::invalid_argument(\"endpoint\");return p.r*w+p.c;};\n    int s=at(start),t=at(goal);\n\
    \    for(int r=0;r<h;++r)for(int c=0;c<w;++c){\n        char ch=g[r][c];if(ch>='a'&&ch<='z')group[ch-'a'].push_back(r*w+c);\n\
    \        else if(ch!='#'&&ch!='.')throw std::invalid_argument(\"invalid floor\"\
    );\n    }\n    std::vector<int> dist(h*w,-1),q(1,s);dist[s]=0;\n    for(std::size_t\
    \ i=0;i<q.size();++i){\n        int v=q[i],r=v/w,c=v%w;if(v==t)break;\n      \
    \  auto relax=[&](int u){if(dist[u]<0){dist[u]=dist[v]+1;q.push_back(u);}};\n\
    \        for(int d=0;d<4;++d){int a=r+detail::dr[d],b=c+detail::dc[d];if(a>=0&&a<h&&b>=0&&b<w&&g[a][b]!='#')relax(a*w+b);}\n\
    \        char ch=g[r][c];if(ch>='a'&&ch<='z'){auto& k=group[ch-'a'];for(int u:k)relax(u);k.clear();}\n\
    \    }\n    return dist[t];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LetterTeleportRoute.hpp
  requiredBy:
  - tests/sequence_grid2_01_samples.cpp
  - tests/sequence_grid2_01.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LetterTeleportRoute.hpp
layout: document
title: "\u540C\u3058\u6587\u5B57\u306E\u5E8A\u3078\u306E\u8EE2\u79FB\u3092\u4F7F\u3046\
  \u6700\u77ED\u6B69\u6570"
---

壁のない隣接マスへ歩くか、同じ小文字の任意の床に転移する操作を各1手として、指定始点から終点までの最少手数を求める。

## API

`letter_teleport_route(g,start,goal)`。盤面は床 `.`、壁 `#`、英小文字。始点・終点は壁以外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LetterTeleportRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(letter_teleport_route({".a#a."},{0,0},{0,4})==3);
}
~~~
{% endraw %}

## 正当性

小文字の床は文字ごとにコスト1の完全グラフを作る。BFSでその文字を最初に取り出した床は、その文字の中で距離最小。他の床から同じ完全グラフを再展開しても距離は改善しない。

## 計算量・制約

時間・領域 $O(HW)$。縦横正、セル数は $2^{31}-2$ 以下。
