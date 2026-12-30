---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MultiseedLineBroadcast.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiseedLineBroadcast.hpp
  bundledCode: "#line 2 \"daily/algorithm/MultiseedLineBroadcast.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MultiseedLineBroadcast.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct LineBroadcastRoot{std::size_t\
    \ index,left_cells,right_cells;bool left_first;};\nstruct LineBroadcastAnswer{std::size_t\
    \ rounds;std::vector<LineBroadcastRoot> seeds;};\n// In one round, each previously\
    \ active site may activate at most one neighbor.\n// No initial seeds can be removed;\
    \ holes in the target cannot be traversed.\ninline std::optional<LineBroadcastAnswer>\
    \ multiseed_line_broadcast(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw\
    \ std::length_error(\"sequence too long\");\n    struct Component{std::size_t\
    \ l,r;std::vector<std::size_t> seeds;};\n    std::vector<Component> comps;\n \
    \   for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1)||p[i]>q[i])return std::nullopt;\n        if(!q[i])continue;\n     \
    \   if(!i || !q[i-1])comps.push_back({i,i+1,{}});\n        comps.back().r=i+1;if(p[i])comps.back().seeds.push_back(i);\n\
    \    }\n    for(const auto& c:comps)if(c.seeds.empty())return std::nullopt;\n\
    \    auto feasible=[&](std::size_t T,std::vector<LineBroadcastRoot>* output){\n\
    \        const auto short_arm=T?T-1:0;\n        auto left=[&](int side){return\
    \ side==0?T:short_arm;};\n        auto right=[&](int side){return side==1?T:short_arm;};\n\
    \        for(const auto& c:comps){\n            const auto& s=c.seeds;const auto\
    \ z=s.size();\n            std::vector<std::array<int,2>> par;\n            if(output)par.resize(z);\n\
    \            std::array<bool,2> can{left(0)>=s[0]-c.l,left(1)>=s[0]-c.l};\n  \
    \          for(std::size_t j=1;j<z;++j){\n                std::array<bool,2> next{};\n\
    \                for(int side:{0,1})for(int old:{0,1}){\n                    if(can[old]\
    \ && right(old)+left(side)>=s[j]-s[j-1]-1){\n                        next[side]=true;if(output)par[j][side]=old;break;\n\
    \                    }\n                }\n                can=next;\n       \
    \     }\n            int last=-1;for(int a:{0,1})if(can[a] && right(a)>=c.r-1-s.back())last=a;\n\
    \            if(last<0)return false;\n            if(!output)continue;\n     \
    \       std::vector<int> side(z);side.back()=last;\n            for(std::size_t\
    \ j=z-1;j>0;--j)side[j-1]=par[j][side[j]];\n            const auto k=output->size();\n\
    \            for(std::size_t j=0;j<z;++j)output->push_back({s[j],0,0,side[j]==0});\n\
    \            (*output)[k].left_cells=s[0]-c.l;(*output)[k+z-1].right_cells=c.r-1-s.back();\n\
    \            for(std::size_t j=1;j<z;++j){\n                const auto gap=s[j]-s[j-1]-1,a=std::min(gap,right(side[j-1]));\n\
    \                (*output)[k+j-1].right_cells=a;(*output)[k+j].left_cells=gap-a;\n\
    \            }\n        }\n        return true;\n    };\n    std::size_t lo=0,hi=n;\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2;if(feasible(m,nullptr))hi=m;else lo=m+1;}\n\
    \    LineBroadcastAnswer a{lo,{}};(void)feasible(lo,&a.seeds);return a;\n}\n}\
    \  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiseedLineBroadcast.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MultiseedLineBroadcast.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct LineBroadcastRoot{std::size_t\
    \ index,left_cells,right_cells;bool left_first;};\nstruct LineBroadcastAnswer{std::size_t\
    \ rounds;std::vector<LineBroadcastRoot> seeds;};\n// In one round, each previously\
    \ active site may activate at most one neighbor.\n// No initial seeds can be removed;\
    \ holes in the target cannot be traversed.\ninline std::optional<LineBroadcastAnswer>\
    \ multiseed_line_broadcast(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw\
    \ std::length_error(\"sequence too long\");\n    struct Component{std::size_t\
    \ l,r;std::vector<std::size_t> seeds;};\n    std::vector<Component> comps;\n \
    \   for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1)||p[i]>q[i])return std::nullopt;\n        if(!q[i])continue;\n     \
    \   if(!i || !q[i-1])comps.push_back({i,i+1,{}});\n        comps.back().r=i+1;if(p[i])comps.back().seeds.push_back(i);\n\
    \    }\n    for(const auto& c:comps)if(c.seeds.empty())return std::nullopt;\n\
    \    auto feasible=[&](std::size_t T,std::vector<LineBroadcastRoot>* output){\n\
    \        const auto short_arm=T?T-1:0;\n        auto left=[&](int side){return\
    \ side==0?T:short_arm;};\n        auto right=[&](int side){return side==1?T:short_arm;};\n\
    \        for(const auto& c:comps){\n            const auto& s=c.seeds;const auto\
    \ z=s.size();\n            std::vector<std::array<int,2>> par;\n            if(output)par.resize(z);\n\
    \            std::array<bool,2> can{left(0)>=s[0]-c.l,left(1)>=s[0]-c.l};\n  \
    \          for(std::size_t j=1;j<z;++j){\n                std::array<bool,2> next{};\n\
    \                for(int side:{0,1})for(int old:{0,1}){\n                    if(can[old]\
    \ && right(old)+left(side)>=s[j]-s[j-1]-1){\n                        next[side]=true;if(output)par[j][side]=old;break;\n\
    \                    }\n                }\n                can=next;\n       \
    \     }\n            int last=-1;for(int a:{0,1})if(can[a] && right(a)>=c.r-1-s.back())last=a;\n\
    \            if(last<0)return false;\n            if(!output)continue;\n     \
    \       std::vector<int> side(z);side.back()=last;\n            for(std::size_t\
    \ j=z-1;j>0;--j)side[j-1]=par[j][side[j]];\n            const auto k=output->size();\n\
    \            for(std::size_t j=0;j<z;++j)output->push_back({s[j],0,0,side[j]==0});\n\
    \            (*output)[k].left_cells=s[0]-c.l;(*output)[k+z-1].right_cells=c.r-1-s.back();\n\
    \            for(std::size_t j=1;j<z;++j){\n                const auto gap=s[j]-s[j-1]-1,a=std::min(gap,right(side[j-1]));\n\
    \                (*output)[k+j-1].right_cells=a;(*output)[k+j].left_cells=gap-a;\n\
    \            }\n        }\n        return true;\n    };\n    std::size_t lo=0,hi=n;\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2;if(feasible(m,nullptr))hi=m;else lo=m+1;}\n\
    \    LineBroadcastAnswer a{lo,{}};(void)feasible(lo,&a.seeds);return a;\n}\n}\
    \  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MultiseedLineBroadcast.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MultiseedLineBroadcast.hpp
layout: document
title: "\u8907\u6570\u521D\u671F1\u304B\u3089\u96A3\u63A50\u3092\u540C\u6642\u306B\
  1\u306B\u3059\u308B\u6700\u5C0F\u64CD\u4F5C\u56DE\u6570"
---

初期二値列 P の1から開始する。各同時操作の開始時に値1である位置は、隣接する0を高々1点ずつ1へ変更できる。目標二値列 Q に一致する最小同時操作回数を求める。 最少ラウンドと、各種点からの両腕の広げ方。

## API

`eez::daily::multiseed_line_broadcast(p,q)`

P,Q は二値。元の 1 は消せず、目標 0 は通過できない。各種点について left_cells, right_cells と left_first を返す。先に選んだ方向は第1ラウンド、反対は第2ラウンドから毎回一セル伸ばす（長さ0の腕は動かさない）。不正・不能は `std::nullopt`。 N が INT_MAX/2 を超えると `std::length_error`。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MultiseedLineBroadcast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0,0,1},q(5,1);
    auto a=multiseed_line_broadcast(p,q);
    assert(a && a->rounds==2 && a->seeds.size()==2);
}
~~~

## 成立する理由

期限 $T$ で、ある起点が両側に伸ばすなら、一方は高々 $T$、もう一方は高々 $T-1$ セルまで。隣接起点間の空白は左右から埋めるしかなく、両腕の容量の和が空白長以上なら割当可能。区間端は片側だけで覆う。各起点が最初に通知する側を二状態の DP にし、期限の可否を二分探索する。目標の連結成分に起点が一つもなければ不能。
