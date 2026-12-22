---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: fast/geometry/OrthogonalSegmentMatching.hpp
    title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u4EA4\u5DEE\u30B0\u30E9\
      \u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/orthogonal_rectangle_partition.cpp
    title: benchmarks/orthogonal_rectangle_partition.cpp
  - icon: ':warning:'
    path: tests/orthogonal_rectangle_partition.cpp
    title: tests/orthogonal_rectangle_partition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalRectanglePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalRectanglePartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/geometry/OrthogonalRectanglePartition.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalRectanglePartition.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalRectanglePartition.hpp\n\
    #pragma once\n#include \"OrthogonalSegmentMatching.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Minimum-cardinality rectangular partition of a simple hole-free\n//\
    \ orthogonal polygon. Coordinates are compared without subtraction.\nstruct OrthogonalRectanglePartition\
    \ {\n    using I64=std::int64_t;\n    struct Point {\n        I64 x,y;\n     \
    \   bool operator==(const Point&) const = default;\n        bool operator<(const\
    \ Point& a) const {return std::tie(x,y)<std::tie(a.x,a.y);}\n    };\n    struct\
    \ Rectangle { I64 l,b,r,t; bool operator==(const Rectangle&) const = default;\
    \ };\n    struct Options {\n        std::uint64_t max_direct_ray_pairs=16'384;\n\
    \        OrthogonalSegmentMatching::Options matching{};\n    };\n\nprivate:\n\
    \    using H=OrthogonalSegmentMatching::Horizontal;\n    using V=OrthogonalSegmentMatching::Vertical;\n\
    \    struct Segment { Point a,b; };\n    struct Ray { I64 start,y; bool positive;\
    \ };\n    using Event=std::tuple<I64,int,int>;\n\n    static int dir(Point a,Point\
    \ b) {\n        if(a==b || (a.x!=b.x && a.y!=b.y))throw std::invalid_argument(\"\
    non-orthogonal or zero polygon edge\");\n        if(a.x==b.x)return a.y<b.y?1:3;\n\
    \        return a.x<b.x?0:2;\n    }\n    static std::vector<Point> normalize(std::span<const\
    \ Point> p){\n        int n=int(p.size());std::vector<Point> out;out.reserve(p.size());\n\
    \        if(n<4)throw std::invalid_argument(\"too few orthogonal polygon vertices\"\
    );\n        for(int i=0;i<n;++i){\n            const int a=dir(p[(i+n-1)%n],p[i]),b=dir(p[i],p[(i+1)%n]);\n\
    \            if((a+2)%4==b)throw std::invalid_argument(\"orthogonal polygon backtracks\"\
    );\n            if(a!=b)out.push_back(p[i]);\n        }\n        n=int(out.size());\n\
    \        if(n<4)throw std::invalid_argument(\"degenerate orthogonal polygon\"\
    );\n        int k=int(std::min_element(out.begin(),out.end())-out.begin());\n\
    \        int turn=(dir(out[k],out[(k+1)%n])-dir(out[(k+n-1)%n],out[k])+4)%4;\n\
    \        if(turn==3)std::reverse(out.begin(),out.end());\n        else if(turn!=1)throw\
    \ std::invalid_argument(\"invalid extreme polygon vertex\");\n        return out;\n\
    \    }\n    static void validate_simple(const std::vector<Point>& p) {\n     \
    \   const int n=int(p.size());\n        std::vector<Event> events;events.reserve(2*p.size());\n\
    \        std::vector<std::tuple<I64,I64,I64>> horizontal,vertical;\n        for(int\
    \ i=0;i<n;++i){\n            Point a=p[i],b=p[(i+1)%n];\n            if(a.x==b.x){\n\
    \                const auto [lo,hi]=std::minmax(a.y,b.y);\n                vertical.emplace_back(a.x,lo,hi);events.emplace_back(a.x,1,i);\n\
    \            }else{\n                const auto [lo,hi]=std::minmax(a.x,b.x);\n\
    \                horizontal.emplace_back(a.y,lo,hi);\n                events.emplace_back(lo,0,i);events.emplace_back(hi,2,i);\n\
    \            }\n        }\n        auto check=[](auto& bands){\n            std::sort(bands.begin(),bands.end());\n\
    \            for(std::size_t i=1;i<bands.size();++i)\n                if(std::get<0>(bands[i-1])==std::get<0>(bands[i])\
    \ &&\n                   std::get<2>(bands[i-1])>=std::get<1>(bands[i]))\n   \
    \                 throw std::invalid_argument(\"orthogonal polygon has touching\
    \ collinear edges\");\n        };\n        check(horizontal);check(vertical);\n\
    \        std::sort(events.begin(),events.end());\n        std::set<std::pair<I64,int>>\
    \ active;\n        for(auto [x,type,i]:events){\n            if(type==0)active.emplace(p[i].y,i);\n\
    \            else if(type==2)active.erase({p[i].y,i});\n            else{\n  \
    \              const auto [lo,hi]=std::minmax(p[i].y,p[(i+1)%n].y);\n        \
    \        const int before=(i+n-1)%n,after=(i+1)%n;\n                for(auto it=active.lower_bound({lo,-1});it!=active.end()\
    \ && it->first<=hi;++it)\n                    if(it->second!=before && it->second!=after)\n\
    \                        throw std::invalid_argument(\"orthogonal polygon intersects\
    \ itself\");\n            }\n        }\n    }\n    static std::vector<I64> shoot(const\
    \ std::vector<V>& blockers,const std::vector<Ray>& rays,\n                   \
    \               std::uint64_t direct_limit){\n        std::vector<I64> out(rays.size());\n\
    \        if(rays.empty())return out;\n        if(blockers.size()<=direct_limit/rays.size()){\n\
    \            for(std::size_t i=0;i<rays.size();++i){\n                const auto\
    \ q=rays[i];std::optional<I64> best;\n                for(auto v:blockers)if(v.b<=q.y\
    \ && q.y<=v.t){\n                    if(q.positive && q.start<v.x && (!best ||\
    \ v.x<*best))best=v.x;\n                    if(!q.positive && q.start>v.x && (!best\
    \ || v.x>*best))best=v.x;\n                }\n                if(!best)throw std::logic_error(\"\
    inward ray did not hit the boundary\");\n                out[i]=*best;\n     \
    \       }\n            return out;\n        }\n        std::vector<Event> events;events.reserve(2*blockers.size()+rays.size());\n\
    \        for(int j=0;j<int(blockers.size());++j){\n            events.emplace_back(blockers[j].b,0,j);events.emplace_back(blockers[j].t,2,j);\n\
    \        }\n        for(int i=0;i<int(rays.size());++i)events.emplace_back(rays[i].y,1,i);\n\
    \        std::sort(events.begin(),events.end());\n        std::map<I64,int> active;\n\
    \        for(auto [y,type,i]:events){\n            if(type==0){++active[blockers[i].x];}\n\
    \            else if(type==2){\n                auto it=active.find(blockers[i].x);\n\
    \                if(--it->second==0)active.erase(it);\n            }else{\n  \
    \              const auto q=rays[i];\n                auto it=q.positive?active.upper_bound(q.start):active.lower_bound(q.start);\n\
    \                if(!q.positive && it!=active.begin())--it;\n                else\
    \ if(!q.positive || it==active.end())\n                    throw std::logic_error(\"\
    inward ray did not hit the boundary\");\n                out[i]=it->first;\n \
    \           }\n        }\n        return out;\n    }\n    static std::vector<Rectangle>\
    \ faces(const std::vector<Segment>& segments) {\n        std::vector<Point> pts;pts.reserve(2*segments.size());\n\
    \        for(auto e:segments){pts.push_back(e.a);pts.push_back(e.b);}\n      \
    \  std::sort(pts.begin(),pts.end());pts.erase(std::unique(pts.begin(),pts.end()),pts.end());\n\
    \        int n=int(pts.size());\n        std::vector<int> xs(n),ys(n);\n     \
    \   std::iota(xs.begin(),xs.end(),0);ys=xs;\n        std::sort(ys.begin(),ys.end(),[&](int\
    \ i,int j){\n            return std::tie(pts[i].y,pts[i].x)<std::tie(pts[j].y,pts[j].x);\n\
    \        });\n        std::vector<std::array<int,4>> adj(n,{-1,-1,-1,-1});\n \
    \       for(auto [a,b]:segments){\n            if(a==b || (a.x!=b.x && a.y!=b.y))throw\
    \ std::logic_error(\"invalid polygon cut\");\n            if(b<a)std::swap(a,b);\n\
    \            bool vertical=a.x==b.x;\n            const auto& order=vertical?xs:ys;\n\
    \            auto less=[&](Point p,Point q){return vertical?p<q:std::tie(p.y,p.x)<std::tie(q.y,q.x);};\n\
    \            auto first=std::lower_bound(order.begin(),order.end(),a,[&](int i,Point\
    \ q){return less(pts[i],q);});\n            auto last=std::upper_bound(order.begin(),order.end(),b,[&](Point\
    \ q,int i){return less(q,pts[i]);});\n            if(last-first<2 || !(pts[*first]==a)\
    \ || !(pts[*(last-1)]==b))\n                throw std::logic_error(\"polygon cut\
    \ endpoints absent from face graph\");\n            const int direction=vertical?1:0;\n\
    \            for(auto it=first+1;it!=last;++it){\n                int u=*(it-1),v=*it;\n\
    \                if((adj[u][direction]>=0 && adj[u][direction]!=v) ||\n      \
    \             (adj[v][direction+2]>=0 && adj[v][direction+2]!=u))\n          \
    \          throw std::logic_error(\"invalid adjacency in polygon partition\");\n\
    \                adj[u][direction]=v;adj[v][direction+2]=u;\n            }\n \
    \       }\n        int outside=0;\n        std::vector<std::array<bool,4>> visited(n);\n\
    \        std::vector<Rectangle> out;\n        for(int s=0;s<n;++s)for(int t=0;t<4;++t)if(adj[s][t]>=0\
    \ && !visited[s][t]){\n            int u=s,d=t;std::int64_t turns=0,corners=0;\n\
    \            Rectangle box{pts[s].x,pts[s].y,pts[s].x,pts[s].y};\n           \
    \ do{\n                if(visited[u][d])throw std::logic_error(\"polygon face\
    \ walk repeats a half-edge\");\n                visited[u][d]=true;\n        \
    \        const int v=adj[u][d];\n                auto [x,y]=pts[v];\n        \
    \        box.l=std::min(box.l,x);box.r=std::max(box.r,x);\n                box.b=std::min(box.b,y);box.t=std::max(box.t,y);\n\
    \                int next=(d+2)%4;do{next=(next+3)%4;}while(adj[v][next]<0);\n\
    \                int angle=(next-d+4)%4;\n                if(angle==2)throw std::logic_error(\"\
    dangling polygon cut\");\n                if(angle){++corners;turns+=angle==1?1:-1;}\n\
    \                u=v;d=next;\n            }while(u!=s || d!=t);\n            if(turns==-4)++outside;\n\
    \            else {\n                if(turns!=4 || corners!=4 || box.l==box.r\
    \ || box.b==box.t)\n                    throw std::logic_error(\"nonrectangular\
    \ interior face\");\n                out.push_back(box);\n            }\n    \
    \    }\n        if(outside!=1)throw std::logic_error(\"polygon partition does\
    \ not have one exterior face\");\n        std::sort(out.begin(),out.end(),[](Rectangle\
    \ a,Rectangle b){\n            return std::tie(a.l,a.b,a.r,a.t)<std::tie(b.l,b.b,b.r,b.t);\n\
    \        });\n        return out;\n    }\n\npublic:\n    static std::vector<Rectangle>\
    \ solve(std::span<const Point> polygon,Options opt) {\n        if(polygon.size()>=std::size_t(std::numeric_limits<int>::max()/8))\n\
    \            throw std::length_error(\"orthogonal polygon has too many vertices\"\
    );\n        const auto p=normalize(polygon);\n        validate_simple(p);\n  \
    \      const int n=int(p.size());\n        std::vector<Point> reflex;std::vector<Ray>\
    \ horizontal,vertical;\n        std::vector<V> ver,hor;\n        std::vector<Segment>\
    \ arranged;arranged.reserve(2*p.size());\n        for(int i=0;i<n;++i){\n    \
    \        const Point a=p[(i+n-1)%n],b=p[i],c=p[(i+1)%n];\n            arranged.push_back({b,c});\n\
    \            if(b.x==c.x)ver.push_back({b.x,std::min(b.y,c.y),std::max(b.y,c.y)});\n\
    \            else hor.push_back({b.y,std::min(b.x,c.x),std::max(b.x,c.x)});\n\
    \            if((dir(b,c)-dir(a,b)+4)%4==3){\n                reflex.push_back(b);\n\
    \                const Point h=a.y==b.y?a:c,v=a.x==b.x?a:c;\n                horizontal.push_back({b.x,b.y,h.x<b.x});\n\
    \                vertical.push_back({b.y,b.x,v.y<b.y});\n            }\n     \
    \   }\n        if(reflex.empty()){\n            auto [min_x,max_x]=std::minmax_element(p.begin(),p.end(),[](Point\
    \ a,Point b){return a.x<b.x;});\n            auto [min_y,max_y]=std::minmax_element(p.begin(),p.end(),[](Point\
    \ a,Point b){return a.y<b.y;});\n            return {{min_x->x,min_y->y,max_x->x,max_y->y}};\n\
    \        }\n        const auto x=shoot(ver,horizontal,opt.max_direct_ray_pairs),y=shoot(hor,vertical,opt.max_direct_ray_pairs);\n\
    \        std::map<Point,int> ids;\n        for(int i=0;i<int(reflex.size());++i)ids.emplace(reflex[i],i);\n\
    \        std::vector<H> cand_h;\n        std::vector<V> cand_v;\n        std::vector<std::pair<int,int>>\
    \ ends_h,ends_v;\n        for(int i=0;i<int(reflex.size());++i){\n           \
    \ Point a=reflex[i];\n            auto b=ids.find({x[i],a.y});\n            if(b!=ids.end()\
    \ && b->second>i && x[b->second]==a.x){\n                ends_h.emplace_back(i,b->second);\n\
    \                cand_h.push_back({std::min(a.x,x[i]),std::max(a.x,x[i]),a.y});\n\
    \            }\n            b=ids.find({a.x,y[i]});\n            if(b!=ids.end()\
    \ && b->second>i && y[b->second]==a.y){\n                ends_v.emplace_back(i,b->second);\n\
    \                cand_v.push_back({a.x,std::min(a.y,y[i]),std::max(a.y,y[i])});\n\
    \            }\n        }\n        auto cover=OrthogonalSegmentMatching::solve(cand_h,cand_v,opt.matching);\n\
    \        std::vector<bool> skip_h(cand_h.size()),skip_v(cand_v.size()),used(reflex.size());\n\
    \        for(int u:cover.horizontal_cover)skip_h[u]=true;\n        for(int v:cover.vertical_cover)skip_v[v]=true;\n\
    \        int chords=0;\n        auto use=[&](std::pair<int,int> e){\n        \
    \    auto [a,b]=e;\n            if(used[a] || used[b])throw std::logic_error(\"\
    chosen chords share an endpoint\");\n            used[a]=used[b]=true;++chords;arranged.push_back({reflex[a],reflex[b]});\n\
    \        };\n        for(std::size_t i=0;i<cand_h.size();++i)if(!skip_h[i])use(ends_h[i]);\n\
    \        for(std::size_t i=0;i<cand_v.size();++i)if(!skip_v[i]){use(ends_v[i]);ver.push_back(cand_v[i]);}\n\
    \        std::vector<Ray> rest;\n        for(std::size_t i=0;i<reflex.size();++i)if(!used[i])rest.push_back(horizontal[i]);\n\
    \        auto end=shoot(ver,rest,opt.max_direct_ray_pairs);\n        for(std::size_t\
    \ i=0;i<rest.size();++i)arranged.push_back({{rest[i].start,rest[i].y},{end[i],rest[i].y}});\n\
    \        auto out=faces(arranged);\n        if(out.size()!=reflex.size()+1-chords)throw\
    \ std::logic_error(\"incorrect number of rectangle faces\");\n        return out;\n\
    \    }\n    static std::vector<Rectangle> solve(std::span<const Point> polygon){\n\
    \        return solve(polygon,Options{});\n    }\n};\n} // namespace eez::fast\n"
  dependsOn:
  - fast/geometry/OrthogonalSegmentMatching.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: fast/geometry/OrthogonalRectanglePartition.hpp
  requiredBy:
  - benchmarks/orthogonal_rectangle_partition.cpp
  - tests/orthogonal_rectangle_partition.cpp
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/OrthogonalRectanglePartition.hpp
layout: document
title: "\u7A74\u306E\u306A\u3044\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u6700\u5C0F\u9577\
  \u65B9\u5F62\u5206\u5272"
---

## 問題

辺がすべて座標軸に平行な、穴のない単純多角形が与えられる。これを、内部が互いに重ならない軸平行長方形で分割し、**長方形の個数を最小化**する。分割線は元の頂点以外で辺や別の分割線に接してもよい。

重なりを許す被覆、分割線の総延長の最小化、穴を持つ多角形の分割とは別の問題。

## API

`S = eez::fast::OrthogonalRectanglePartition` とする。

- `S::solve(polygon)`：境界を巡回順に並べた `span<const Point>` を渡す。点は `Point{x,y}`（符号付き64ビット整数）。時計回り・反時計回りのどちらでもよく、同方向に並ぶ同一直線上の中間点は取り除く。最後に始点を繰り返さない。
- 結果は `vector<Rectangle>`。各 `Rectangle{l,b,r,t}` は幅・高さが正の閉長方形。内部は重ならず、和集合は元の多角形になる。個数は `result.size()`。
- 不正な境界（非軸平行、長さ0の辺、引き返し、自己交差・自己接触）は `std::invalid_argument`。頂点数が実装上限 `INT_MAX/8` 以上なら `std::length_error`。
- `S::solve(polygon, options)` では `Options::max_direct_ray_pairs` と `Options::matching` を調整できる。前者は直線探索を直接比較で行う際の積の上限、後者は [OrthogonalSegmentMatching](https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentMatching.hpp.html) の探索予算。予算の違いで最小個数は変わらないが、同数の別の分割を返す場合がある。

## 仕組み

内角270度の頂点を凹頂点とする。多角形内部を通って凹頂点同士を結ぶ水平・垂直の線分を集める。水平線分同士・垂直線分同士は内部で交わらないので、両方の向きの交差・端点接触だけを辺とする二部グラフを作れる。

最小頂点被覆の補集合を取り、互いに交わらない線分をできるだけ多く採用する。残った凹頂点からは、多角形の境界か既に採用した垂直線分まで、内向きの水平線分を引く。こうしてできた面の境界をたどり、長方形を出力する。

凹頂点数を $R$、互いに交わらない凹頂点間線分の最大個数を $D$ とすると、最小の分割数は $R+1-D$。[Liou・Tan・Lee の単純直交多角形の最小分割](https://ir.lib.nycu.edu.tw/server/api/core/bitstreams/fa99356d-1701-4965-ae44-4199238328c8/content)および [Ferrari・Sankar・Sklansky の独立集合への帰着](https://www.sciencedirect.com/science/article/pii/0734189X84901397)を参照。

## 計算量

頂点数 $N$ に対して、線分の発見・自己交差の検査・面の復元は各 $O(N\log N)$。交差グラフのマッチングを含めると時間 $O(N^{3/2}\log^2(N+1))$、領域 $O(N\log(N+1))$。これは既定の上限で辺の列挙を抑えた場合の上界。交差が少なければ、辺を列挙する方式により速く処理できる。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalRectanglePartition.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OrthogonalRectanglePartition;
    std::vector<S::Point> l_shape{ {0,0}, {4,0}, {4,2}, {2,2}, {2,4}, {0,4} };
    auto parts=S::solve(l_shape);
    assert(parts.size()==2);
}
~~~

## 実測

`benchmarks/orthogonal_rectangle_partition.cpp` で、直線探索を直接比較し、交差を全列挙する方式と比較した。境界の検査・面の復元は同じ実装を使う。GCC 14 `-O3 -mno-avx -mno-avx2`、全工程込み、交互5回の中央値。

| 多角形 | 直接比較＋交差列挙 | 自動選択 |
| --- | ---: | ---: |
| 204頂点・片側の切り欠き | 0.141 ms | 0.144 ms |
| 4,004頂点・片側の切り欠き | 10.1 ms | 3.87 ms |
| 12,004頂点・対向する切り欠き | 106 ms | 21.9 ms |
| 12,804頂点・四方の切り欠き | 221 ms | 34.8 ms |

204頂点で直線探索を掃引、マッチングを辺の列挙なしに固定すると0.176 ms。小さい入力では直接比較のほうが有利なことがある。
