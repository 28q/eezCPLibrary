---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorCreaseFolding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorCreaseFolding.hpp
  bundledCode: "#line 2 \"daily/algorithm/MirrorCreaseFolding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorCreaseFolding.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MirrorFlapFold{int left,right;bool from_left;int\
    \ width;};\n// Fold away a left or right flap no longer than half. All superposed\
    \ symbols must match.\ninline std::optional<std::vector<MirrorFlapFold>> mirror_crease_folding(\n\
    \        std::span<const int> p,std::span<const int> q,int limit=300){\n    if(q.size()>p.size()\
    \ || (q.empty() && !p.empty()))return std::nullopt;\n    if(limit<0 || p.size()>std::size_t(std::min(limit,1000)))throw\
    \ std::length_error(\"fold DP limit\");\n    const int n=int(p.size()),m=int(q.size()),w=n+1;std::vector<int>\
    \ rad(w);\n    for(int c=1;c<n;++c)while(c-rad[c]>0 && c+rad[c]<n && p[c-1-rad[c]]==p[c+rad[c]])++rad[c];\n\
    \    std::vector<int> parent(w*w,-1);std::queue<int> queue;parent[n]=n;queue.push(n);\n\
    \    while(!queue.empty()){\n        const auto v=queue.front();queue.pop();const\
    \ int l=v/w,r=v%w;\n        if(r-l==m && std::equal(q.begin(),q.end(),p.begin()+l)){\n\
    \            std::vector<MirrorFlapFold> out;int at=v;\n            while(parent[at]!=at){const\
    \ auto old=parent[at];const int a=old/w,b=old%w;\n                if(at/w!=a)out.push_back({a,b,true,at/w-a});\n\
    \                else out.push_back({a,b,false,b-at%w});\n                at=old;}\n\
    \            std::reverse(out.begin(),out.end());return out;\n        }\n    \
    \    for(int k=1;2*k<=r-l && r-l-k>=m;++k){\n            for(int dir=0;dir<2;++dir){\n\
    \                const int c=dir?r-k:l+k;if(rad[c]<k)continue;\n             \
    \   const int to=dir?l*w+c:c*w+r;if(parent[to]<0){parent[to]=v;queue.push(to);}\n\
    \            }\n        }\n    }return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorCreaseFolding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorCreaseFolding.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MirrorFlapFold{int left,right;bool from_left;int\
    \ width;};\n// Fold away a left or right flap no longer than half. All superposed\
    \ symbols must match.\ninline std::optional<std::vector<MirrorFlapFold>> mirror_crease_folding(\n\
    \        std::span<const int> p,std::span<const int> q,int limit=300){\n    if(q.size()>p.size()\
    \ || (q.empty() && !p.empty()))return std::nullopt;\n    if(limit<0 || p.size()>std::size_t(std::min(limit,1000)))throw\
    \ std::length_error(\"fold DP limit\");\n    const int n=int(p.size()),m=int(q.size()),w=n+1;std::vector<int>\
    \ rad(w);\n    for(int c=1;c<n;++c)while(c-rad[c]>0 && c+rad[c]<n && p[c-1-rad[c]]==p[c+rad[c]])++rad[c];\n\
    \    std::vector<int> parent(w*w,-1);std::queue<int> queue;parent[n]=n;queue.push(n);\n\
    \    while(!queue.empty()){\n        const auto v=queue.front();queue.pop();const\
    \ int l=v/w,r=v%w;\n        if(r-l==m && std::equal(q.begin(),q.end(),p.begin()+l)){\n\
    \            std::vector<MirrorFlapFold> out;int at=v;\n            while(parent[at]!=at){const\
    \ auto old=parent[at];const int a=old/w,b=old%w;\n                if(at/w!=a)out.push_back({a,b,true,at/w-a});\n\
    \                else out.push_back({a,b,false,b-at%w});\n                at=old;}\n\
    \            std::reverse(out.begin(),out.end());return out;\n        }\n    \
    \    for(int k=1;2*k<=r-l && r-l-k>=m;++k){\n            for(int dir=0;dir<2;++dir){\n\
    \                const int c=dir?r-k:l+k;if(rad[c]<k)continue;\n             \
    \   const int to=dir?l*w+c:c*w+r;if(parent[to]<0){parent[to]=v;queue.push(to);}\n\
    \            }\n        }\n    }return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MirrorCreaseFolding.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MirrorCreaseFolding.hpp
layout: document
title: "\u7AEF\u533A\u9593\u306E\u9006\u9806\u304C\u96A3\u63A5\u533A\u9593\u306B\u4E00\
  \u81F4\u3059\u308B\u5834\u5408\u306E\u524A\u9664\u306B\u3088\u308B\u5217\u5909\u63DB"
---

列の左端または右端の区間を選ぶ。その区間の逆順が隣接する残存区間と一致する場合に限り、選択区間を削除できる。現在列を目標列にする最小削除回数を求める。 最少回の折り方（元区間、側、幅）。

## API

`eez::daily::mirror_crease_folding(p,q,limit)`

折る幅は正、残す側を超える長さは不可。既定 N≤300、最大 1000、超過は std::length_error。不能は std::nullopt。

**計算量：** $O(N^3)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirrorCreaseFolding.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,2,1},q{2,1};
    auto a=mirror_crease_folding(p,q);
    assert(a && a->size()==1 && a->front().from_left);
}
~~~

## 成立する理由

見える値が一致する折りしか許さないので、状態は元の帯のうちまだ見えている一区間で決まる。各折り目で等しい鏡像の半径を前計算すれば幅の可否は定数時間。初期区間から幅の許される両端折りを幅優先でたどれば、最初に Q と一致した区間までの手数が最小。
