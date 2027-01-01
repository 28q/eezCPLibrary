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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WatcherShadowRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WatcherShadowRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WatcherShadowRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WatcherShadowRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WatcherShadowRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\ninline int watcher_shadow_route(const Bits& g){\n\
    \    auto [h,w]=detail::shape(g);if(!h||!w)throw std::invalid_argument(\"empty\"\
    );\n    std::vector<char> bad(h*w);\n    int s=-1,t=-1;\n    constexpr char arrows[]=\"\
    ^>v<\";\n    for(int r=0;r<h;++r)for(int c=0;c<w;++c){\n        char ch=g[r][c];int\
    \ p=r*w+c;\n        if(ch=='S'||ch=='G'){\n            int& dst=ch=='S'?s:t;if(dst!=-1)throw\
    \ std::invalid_argument(\"duplicate endpoint\");dst=p;\n        }else if(ch=='#'||std::string_view(arrows).find(ch)!=std::string_view::npos)bad[p]=1;\n\
    \        else if(ch!='.')throw std::invalid_argument(\"invalid tile\");\n    }\n\
    \    if(s<0||t<0)throw std::invalid_argument(\"missing endpoints\");\n    for(int\
    \ d=0;d<4;++d){\n        int lines=d%2?h:w,len=d%2?w:h;\n        for(int a=0;a<lines;++a){\n\
    \            bool seen=false;\n            for(int k=0;k<len;++k){\n         \
    \       int b=(d==0||d==3)?len-1-k:k,r=d%2?a:b,c=d%2?b:a;char ch=g[r][c];\n  \
    \              if(ch=='#'||std::string_view(arrows).find(ch)!=std::string_view::npos)seen=ch==arrows[d];\n\
    \                else if(seen)bad[r*w+c]=1;\n            }\n        }\n    }\n\
    \    if(bad[s]||bad[t])return -1;\n    std::vector<int> dist(h*w,-1),q(1,s);dist[s]=0;\n\
    \    for(std::size_t j=0;j<q.size();++j){\n        int v=q[j];if(v==t)break;\n\
    \        for(int d=0;d<4;++d){\n            int r=v/w+detail::dr[d],c=v%w+detail::dc[d];\n\
    \            if(r<0||r>=h||c<0||c>=w)continue;\n            int u=r*w+c;if(!bad[u]&&dist[u]<0){dist[u]=dist[v]+1;q.push_back(u);}\n\
    \        }\n    }\n    return dist[t];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WatcherShadowRoute.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  - tests/sequence_grid2_01_samples.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WatcherShadowRoute.hpp
layout: document
title: "\u969C\u5BB3\u7269\u3067\u906E\u3089\u308C\u308B\u65B9\u5411\u4ED8\u304D\u76F4\
  \u7DDA\u3092\u907F\u3051\u308B\u683C\u5B50\u6700\u77ED\u8DEF"
---

壁・四方向を向く監視者・出発点・目標がある格子に対し、遮られない視線上のセルには立ち入らずに歩く最少歩数を求める。

## API

`watcher_shadow_route(g)`。床 `.`、壁 `#`、監視者 `^v<>`、`S` と `G` は各1個。壁と全監視者が視線を遮る。始点・終点も監視対象。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WatcherShadowRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(watcher_shadow_route({"S.G","###",">.."})==2);
    assert(watcher_shadow_route({"S>G"})==-1);
}
~~~
{% endraw %}

## 正当性

各走査線で最後に見た障害物が走査方向を向く監視者なら次の障害物まで視線上。4方向の和集合を除けば、残った四近傍の単位辺に対するBFSが求める距離を与える。

## 計算量・制約

時間・領域 $O(HW)$。縦横正、セル数は $2^{31}-2$ 以下。
