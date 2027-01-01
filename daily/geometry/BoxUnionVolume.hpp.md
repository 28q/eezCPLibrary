---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/CuboidFaceContacts.hpp
    title: "\u4F53\u7A4D\u306E\u91CD\u306A\u3089\u306A\u3044\u683C\u5B50\u76F4\u65B9\
      \u4F53\u306E\u63A5\u89E6\u76F8\u624B\u3068\u9762\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
    title: "K\u500B\u4EE5\u4E0A\u306E\u76F4\u65B9\u4F53\u3067\u8986\u308F\u308C\u305F\
      \u7A7A\u9593\u306E\u4F53\u7A4D\u3092\u5168K\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/geometry/BoxUnionSurfaceArea.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u8868\u9762\u7A4D"
  - icon: ':warning:'
    path: tests/daily_box_union_surface_area.cpp
    title: tests/daily_box_union_surface_area.cpp
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoxUnionVolume.hpp
  bundledCode: "#line 2 \"daily/geometry/BoxUnionVolume.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoxUnionVolume.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\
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
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  - tests/daily_box_union_surface_area.cpp
  - daily/geometry/BoxUnionSurfaceArea.hpp
  - daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
  - daily/algorithm/CuboidFaceContacts.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/BoxUnionVolume.hpp
layout: document
title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\u5408\
  \u306E\u4F53\u7A4D"
---

整数端点を持つ軸平行な直方体の列に対して、重なりを一度だけ数えた和集合の体積を求める。

## API

- `eez::daily::box_union_volume(boxes)`：`AxisAlignedBox3{xl,xr,yl,yr,zl,zr}` の列を受け取り、3軸の半開区間の直積の和集合の体積を `uint64_t` で厳密に返す。面・辺だけの接触は体積に影響しない。
- 座標は `int64_t` 全域。1軸でも端点の大小が逆なら `invalid_argument`。そうでなく長さ0の軸を含む箱は無視する。空の入力または全箱が無視されるなら体積0。
- 体積が `UINT64_MAX` を超えると `overflow_error`。座標差が `INT64_MAX` を超えても、結果が `uint64_t` に収まる場合は扱える。

x方向のスラブごとに yz 平面の長方形の和集合の面積を計算する。
全箱数を $N$、体積が正の箱数が $B\ge2$ なら、時間 $O((N+B^2)\log B)$、追加領域 $O(N)$。$B\le1$ なら時間 $O(N)$。空入力なら定数時間。

## 適用例

「3Dの箱形領域の重複を取り除いて、実際に覆われる体積を求める」。

## 使用例

~~~cpp
#include "daily/geometry/BoxUnionVolume.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const AxisAlignedBox3 boxes[]{ {0, 2, 0, 2, 0, 2}, {1, 3, 0, 2, 0, 2}};
    assert(box_union_volume(boxes) == 12);
}
~~~
