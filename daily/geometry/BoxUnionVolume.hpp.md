---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/BoxUnionVolume.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\ninline std::uint64_t\
    \ box_union_volume(std::span<const AxisAlignedBox3> boxes){\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    struct Event{I x;bool enter;std::size_t box;};\n\
    \    std::vector<I> z;\n    std::vector<Event> ex,ey;\n    for(std::size_t i=0;i<boxes.size();++i){\n\
    \        auto b=boxes[i];\n        if(b.xl>b.xr||b.yl>b.yr||b.zl>b.zr)throw std::invalid_argument(\"\
    reversed box bounds\");\n        if(b.xl==b.xr||b.yl==b.yr||b.zl==b.zr)continue;\n\
    \        ex.push_back({b.xl,true,i});ex.push_back({b.xr,false,i});\n        ey.push_back({b.yl,true,i});ey.push_back({b.yr,false,i});\n\
    \        z.push_back(b.zl);z.push_back(b.zr);\n    }\n    if(ex.empty())return\
    \ 0;\n    const auto order=[](Event a,Event b){return std::tie(a.x,a.enter,a.box)<std::tie(b.x,b.enter,b.box);};\n\
    \    std::sort(ex.begin(),ex.end(),order);std::sort(ey.begin(),ey.end(),order);\n\
    \    std::sort(z.begin(),z.end());z.erase(std::unique(z.begin(),z.end()),z.end());\n\
    \    const auto n=z.size()-1;\n    if(n>std::vector<U>{}.max_size()/4)throw std::length_error(\"\
    box coordinates too large\");\n    struct Run{std::size_t l,r;};\n    std::vector<Run>\
    \ zs(boxes.size());\n    for(std::size_t i=0;i<boxes.size();++i){\n        zs[i]={static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zl)-z.begin()),\n\
    \               static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zr)-z.begin())};\n\
    \    }\n    std::vector<std::size_t> covers(4*n);\n    std::vector<U> width(4*n);\n\
    \    const auto mark=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,\n\
    \                        std::size_t ql,std::size_t qr,bool enter)->void{\n  \
    \      if(qr<=l||r<=ql)return;\n        if(ql<=l&&r<=qr){if(enter)++covers[v];else\
    \ --covers[v];}\n        else{\n            auto m=l+(r-l)/2;\n            self(self,2*v,l,m,ql,qr,enter);self(self,2*v+1,m,r,ql,qr,enter);\n\
    \        }\n        if(covers[v])width[v]=U(z[r])-U(z[l]);\n        else width[v]=r-l==1?0:width[2*v]+width[2*v+1];\n\
    \    };\n    const auto add_product=[](U& sum,U a,U b){\n        if(a&&b>(std::numeric_limits<U>::max()-sum)/a)\n\
    \            throw std::overflow_error(\"box union volume\");\n        sum+=a*b;\n\
    \    };\n    std::vector<bool> active(boxes.size());\n    const auto section=[&]{\n\
    \        std::fill(covers.begin(),covers.end(),0);\n        std::fill(width.begin(),width.end(),0);\n\
    \        U area=0;\n        I prev=ey.front().x;\n        for(auto e:ey)if(active[e.box]){\n\
    \            add_product(area,width[1],U(e.x)-U(prev));\n            auto [l,r]=zs[e.box];\n\
    \            mark(mark,1,0,n,l,r,e.enter);\n            prev=e.x;\n        }\n\
    \        return area;\n    };\n    U volume=0;\n    for(std::size_t i=0;i<ex.size();){\n\
    \        auto x=ex[i].x;\n        do{auto e=ex[i++];active[e.box]=e.enter;}while(i<ex.size()&&ex[i].x==x);\n\
    \        if(i<ex.size())add_product(volume,section(),U(ex[i].x)-U(x));\n    }\n\
    \    return volume;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\
    \ninline std::uint64_t box_union_volume(std::span<const AxisAlignedBox3> boxes){\n\
    \    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct Event{I x;bool\
    \ enter;std::size_t box;};\n    std::vector<I> z;\n    std::vector<Event> ex,ey;\n\
    \    for(std::size_t i=0;i<boxes.size();++i){\n        auto b=boxes[i];\n    \
    \    if(b.xl>b.xr||b.yl>b.yr||b.zl>b.zr)throw std::invalid_argument(\"reversed\
    \ box bounds\");\n        if(b.xl==b.xr||b.yl==b.yr||b.zl==b.zr)continue;\n  \
    \      ex.push_back({b.xl,true,i});ex.push_back({b.xr,false,i});\n        ey.push_back({b.yl,true,i});ey.push_back({b.yr,false,i});\n\
    \        z.push_back(b.zl);z.push_back(b.zr);\n    }\n    if(ex.empty())return\
    \ 0;\n    const auto order=[](Event a,Event b){return std::tie(a.x,a.enter,a.box)<std::tie(b.x,b.enter,b.box);};\n\
    \    std::sort(ex.begin(),ex.end(),order);std::sort(ey.begin(),ey.end(),order);\n\
    \    std::sort(z.begin(),z.end());z.erase(std::unique(z.begin(),z.end()),z.end());\n\
    \    const auto n=z.size()-1;\n    if(n>std::vector<U>{}.max_size()/4)throw std::length_error(\"\
    box coordinates too large\");\n    struct Run{std::size_t l,r;};\n    std::vector<Run>\
    \ zs(boxes.size());\n    for(std::size_t i=0;i<boxes.size();++i){\n        zs[i]={static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zl)-z.begin()),\n\
    \               static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zr)-z.begin())};\n\
    \    }\n    std::vector<std::size_t> covers(4*n);\n    std::vector<U> width(4*n);\n\
    \    const auto mark=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,\n\
    \                        std::size_t ql,std::size_t qr,bool enter)->void{\n  \
    \      if(qr<=l||r<=ql)return;\n        if(ql<=l&&r<=qr){if(enter)++covers[v];else\
    \ --covers[v];}\n        else{\n            auto m=l+(r-l)/2;\n            self(self,2*v,l,m,ql,qr,enter);self(self,2*v+1,m,r,ql,qr,enter);\n\
    \        }\n        if(covers[v])width[v]=U(z[r])-U(z[l]);\n        else width[v]=r-l==1?0:width[2*v]+width[2*v+1];\n\
    \    };\n    const auto add_product=[](U& sum,U a,U b){\n        if(a&&b>(std::numeric_limits<U>::max()-sum)/a)\n\
    \            throw std::overflow_error(\"box union volume\");\n        sum+=a*b;\n\
    \    };\n    std::vector<bool> active(boxes.size());\n    const auto section=[&]{\n\
    \        std::fill(covers.begin(),covers.end(),0);\n        std::fill(width.begin(),width.end(),0);\n\
    \        U area=0;\n        I prev=ey.front().x;\n        for(auto e:ey)if(active[e.box]){\n\
    \            add_product(area,width[1],U(e.x)-U(prev));\n            auto [l,r]=zs[e.box];\n\
    \            mark(mark,1,0,n,l,r,e.enter);\n            prev=e.x;\n        }\n\
    \        return area;\n    };\n    U volume=0;\n    for(std::size_t i=0;i<ex.size();){\n\
    \        auto x=ex[i].x;\n        do{auto e=ex[i++];active[e.box]=e.enter;}while(i<ex.size()&&ex[i].x==x);\n\
    \        if(i<ex.size())add_product(volume,section(),U(ex[i].x)-U(x));\n    }\n\
    \    return volume;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/BoxUnionVolume.hpp
  requiredBy:
  - tests/daily_curve_and_box.cpp
  timestamp: '2026-12-19 02:36:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/BoxUnionVolume.hpp
layout: document
title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\u5408\
  \u306E\u4F53\u7A4D"
---

軸平行な直方体の列に対して、重なりを一回だけ数えた和集合の体積を求める。

## API

- `box_union_volume(boxes)`：`AxisAlignedBox3{xl,xr,yl,yr,zl,zr}` を入力し、符号なし64ビットの体積を返す。
- 座標は符号付き64ビット全範囲。軸の区間を逆転させた入力は例外。長さ0の辺のある箱は無視する。体積が型の範囲を超えた場合も例外。

x方向のスラブごとに yz 断面の長方形和を計算する。箱数 $N$ に対し時間 $O(N^2\log(N+1))$、追加領域 $O(N)$。

## 適用例

「3Dの箱形領域の重複を取り除いて、実際に覆われる体積を求める」。
