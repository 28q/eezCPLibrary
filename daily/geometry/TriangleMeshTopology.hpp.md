---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_mesh_and_incidence.cpp
    title: tests/daily_mesh_and_incidence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/TriangleMeshTopology.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleMeshTopology.hpp
  bundledCode: "#line 2 \"daily/geometry/TriangleMeshTopology.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleMeshTopology.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TriangleMeshTopology {\n\
    \    static constexpr std::size_t none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Edge {std::size_t first,second,face0,face1;};\n    std::vector<Edge>\
    \ edges;\n    std::vector<std::array<std::size_t,3>> face_neighbors;\n    std::vector<std::vector<std::size_t>>\
    \ boundary_loops;\n};\n\n// Connectivity of a consistently oriented triangular\
    \ 2-manifold (coordinates not used).\ninline TriangleMeshTopology triangle_mesh_topology(\n\
    \    std::size_t vertices,std::span<const std::array<std::size_t,3>> faces) {\n\
    \    using Id=std::size_t;\n    constexpr Id none=TriangleMeshTopology::none;\n\
    \    if(faces.size()>none/3)throw std::length_error(\"triangle mesh too large\"\
    );\n    const Id corners=3*faces.size();\n    struct Side{Id u,v,f,k;};\n    std::vector<Side>\
    \ sides;\n    sides.reserve(corners);\n    std::vector<std::array<Id,3>> sorted_faces;\n\
    \    sorted_faces.reserve(faces.size());\n    for(Id i=0;i<faces.size();++i){\n\
    \        auto p=faces[i];\n        std::sort(p.begin(),p.end());\n        if(p[2]>=vertices||p[0]==p[1]||p[1]==p[2])throw\
    \ std::invalid_argument(\"invalid triangle\");\n        sorted_faces.push_back(p);\n\
    \        for(Id k=0;k<3;++k){\n            const auto u=faces[i][k],v=faces[i][(k+1)%3];\n\
    \            sides.push_back({std::min(u,v),std::max(u,v),i,k});\n        }\n\
    \    }\n    std::sort(sorted_faces.begin(),sorted_faces.end());\n    if(std::adjacent_find(sorted_faces.begin(),sorted_faces.end())!=sorted_faces.end())\n\
    \        throw std::invalid_argument(\"duplicate triangle\");\n    std::sort(sides.begin(),sides.end(),[](auto\
    \ a,auto b){\n        return std::tie(a.u,a.v,a.f,a.k)<std::tie(b.u,b.v,b.f,b.k);\n\
    \    });\n    std::vector<Id> parent(corners),rank(corners);\n    std::iota(parent.begin(),parent.end(),Id(0));\n\
    \    const auto find=[&](Id x){\n        while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}\n\
    \        return x;\n    };\n    const auto join=[&](Id a,Id b){\n        a=find(a);b=find(b);\n\
    \        if(a==b)return;\n        if(rank[a]<rank[b])std::swap(a,b);\n       \
    \ parent[b]=a;\n        if(rank[a]==rank[b])++rank[a];\n    };\n    TriangleMeshTopology\
    \ out;\n    out.face_neighbors.assign(faces.size(),{none,none,none});\n    std::vector<Id>\
    \ next(vertices,none);\n    for(Id i=0;i<sides.size();){\n        Id j=i+1;\n\
    \        while(j<sides.size()&&sides[j].u==sides[i].u&&sides[j].v==sides[i].v)++j;\n\
    \        auto a=sides[i];\n        if(j-i>2)throw std::invalid_argument(\"nonmanifold\
    \ edge\");\n        if(j-i==2){\n            auto b=sides[i+1];\n            if(faces[a.f][a.k]==faces[b.f][b.k])throw\
    \ std::invalid_argument(\"inconsistent face orientation\");\n            out.edges.push_back({a.u,a.v,a.f,b.f});\n\
    \            out.face_neighbors[a.f][a.k]=b.f;out.face_neighbors[b.f][b.k]=a.f;\n\
    \            join(3*a.f+a.k,3*b.f+(b.k+1)%3);\n            join(3*a.f+(a.k+1)%3,3*b.f+b.k);\n\
    \        }else{\n            auto v=faces[a.f][a.k],w=faces[a.f][(a.k+1)%3];\n\
    \            if(next[v]!=none)throw std::invalid_argument(\"nonmanifold boundary\
    \ vertex\");\n            next[v]=w;\n            out.edges.push_back({a.u,a.v,a.f,none});\n\
    \        }\n        i=j;\n    }\n    std::vector<Id> first(vertices,none);\n \
    \   for(Id f=0;f<faces.size();++f)for(Id k=0;k<3;++k){\n        auto v=faces[f][k],\
    \ component=find(3*f+k);\n        if(first[v]==none)first[v]=component;\n    \
    \    else if(first[v]!=component)throw std::invalid_argument(\"disconnected vertex\
    \ fan\");\n    }\n    for(Id i=0;i<vertices;++i)if(next[i]!=none){\n        auto&\
    \ ring=out.boundary_loops.emplace_back();\n        auto j=i;\n        do{\n  \
    \          auto k=next[j];\n            if(k==none)throw std::invalid_argument(\"\
    open mesh boundary\");\n            ring.push_back(j);\n            next[j]=none;\n\
    \            j=k;\n        }while(j!=i);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleMeshTopology.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/TriangleMeshTopology.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TriangleMeshTopology {\n\
    \    static constexpr std::size_t none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Edge {std::size_t first,second,face0,face1;};\n    std::vector<Edge>\
    \ edges;\n    std::vector<std::array<std::size_t,3>> face_neighbors;\n    std::vector<std::vector<std::size_t>>\
    \ boundary_loops;\n};\n\n// Connectivity of a consistently oriented triangular\
    \ 2-manifold (coordinates not used).\ninline TriangleMeshTopology triangle_mesh_topology(\n\
    \    std::size_t vertices,std::span<const std::array<std::size_t,3>> faces) {\n\
    \    using Id=std::size_t;\n    constexpr Id none=TriangleMeshTopology::none;\n\
    \    if(faces.size()>none/3)throw std::length_error(\"triangle mesh too large\"\
    );\n    const Id corners=3*faces.size();\n    struct Side{Id u,v,f,k;};\n    std::vector<Side>\
    \ sides;\n    sides.reserve(corners);\n    std::vector<std::array<Id,3>> sorted_faces;\n\
    \    sorted_faces.reserve(faces.size());\n    for(Id i=0;i<faces.size();++i){\n\
    \        auto p=faces[i];\n        std::sort(p.begin(),p.end());\n        if(p[2]>=vertices||p[0]==p[1]||p[1]==p[2])throw\
    \ std::invalid_argument(\"invalid triangle\");\n        sorted_faces.push_back(p);\n\
    \        for(Id k=0;k<3;++k){\n            const auto u=faces[i][k],v=faces[i][(k+1)%3];\n\
    \            sides.push_back({std::min(u,v),std::max(u,v),i,k});\n        }\n\
    \    }\n    std::sort(sorted_faces.begin(),sorted_faces.end());\n    if(std::adjacent_find(sorted_faces.begin(),sorted_faces.end())!=sorted_faces.end())\n\
    \        throw std::invalid_argument(\"duplicate triangle\");\n    std::sort(sides.begin(),sides.end(),[](auto\
    \ a,auto b){\n        return std::tie(a.u,a.v,a.f,a.k)<std::tie(b.u,b.v,b.f,b.k);\n\
    \    });\n    std::vector<Id> parent(corners),rank(corners);\n    std::iota(parent.begin(),parent.end(),Id(0));\n\
    \    const auto find=[&](Id x){\n        while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}\n\
    \        return x;\n    };\n    const auto join=[&](Id a,Id b){\n        a=find(a);b=find(b);\n\
    \        if(a==b)return;\n        if(rank[a]<rank[b])std::swap(a,b);\n       \
    \ parent[b]=a;\n        if(rank[a]==rank[b])++rank[a];\n    };\n    TriangleMeshTopology\
    \ out;\n    out.face_neighbors.assign(faces.size(),{none,none,none});\n    std::vector<Id>\
    \ next(vertices,none);\n    for(Id i=0;i<sides.size();){\n        Id j=i+1;\n\
    \        while(j<sides.size()&&sides[j].u==sides[i].u&&sides[j].v==sides[i].v)++j;\n\
    \        auto a=sides[i];\n        if(j-i>2)throw std::invalid_argument(\"nonmanifold\
    \ edge\");\n        if(j-i==2){\n            auto b=sides[i+1];\n            if(faces[a.f][a.k]==faces[b.f][b.k])throw\
    \ std::invalid_argument(\"inconsistent face orientation\");\n            out.edges.push_back({a.u,a.v,a.f,b.f});\n\
    \            out.face_neighbors[a.f][a.k]=b.f;out.face_neighbors[b.f][b.k]=a.f;\n\
    \            join(3*a.f+a.k,3*b.f+(b.k+1)%3);\n            join(3*a.f+(a.k+1)%3,3*b.f+b.k);\n\
    \        }else{\n            auto v=faces[a.f][a.k],w=faces[a.f][(a.k+1)%3];\n\
    \            if(next[v]!=none)throw std::invalid_argument(\"nonmanifold boundary\
    \ vertex\");\n            next[v]=w;\n            out.edges.push_back({a.u,a.v,a.f,none});\n\
    \        }\n        i=j;\n    }\n    std::vector<Id> first(vertices,none);\n \
    \   for(Id f=0;f<faces.size();++f)for(Id k=0;k<3;++k){\n        auto v=faces[f][k],\
    \ component=find(3*f+k);\n        if(first[v]==none)first[v]=component;\n    \
    \    else if(first[v]!=component)throw std::invalid_argument(\"disconnected vertex\
    \ fan\");\n    }\n    for(Id i=0;i<vertices;++i)if(next[i]!=none){\n        auto&\
    \ ring=out.boundary_loops.emplace_back();\n        auto j=i;\n        do{\n  \
    \          auto k=next[j];\n            if(k==none)throw std::invalid_argument(\"\
    open mesh boundary\");\n            ring.push_back(j);\n            next[j]=none;\n\
    \            j=k;\n        }while(j!=i);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/TriangleMeshTopology.hpp
  requiredBy:
  - tests/daily_mesh_and_incidence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/TriangleMeshTopology.hpp
layout: document
title: "\u4E09\u89D2\u5F62\u30E1\u30C3\u30B7\u30E5\u306E\u8FBA\u30FB\u9762\u96A3\u63A5\
  \u3068\u5883\u754C\u8F2A\u90ED"
---

頂点番号で指定した三角形面の列に対して、辺の接続面、各面の隣接面、境界の向き付き頂点列を求める。

## API

- `triangle_mesh_topology(vertices, faces)`：`faces[f]` は $[0,V)$ の頂点番号を巡回順に並べた配列。面番号も0始まり。座標は使わない。
- `edges` は無向辺とその接続面。`first < second` で、列は端点の辞書順。境界なら `face1 == TriangleMeshTopology::none`。
- `face_neighbors[f][k]` は辺 `faces[f][k] -> faces[f][(k+1)%3]` の相手側の面。境界では `none`。
- `boundary_loops` は面の向きに従った境界周回。末尾に始点を繰り返さない。

同じ面・同じ面内の重複頂点・不正な番号・共有辺の向きの矛盾・非多様体の辺や頂点では `std::invalid_argument`。
たとえば2個の面が頂点1個だけを共有していて、共有頂点のまわりで面がつながらない場合も非多様体として扱う。
非連結成分や未使用頂点は許す。座標上の重なりや自己交差は検査しない。
頂点数 $V$、面数 $F$ に対し時間 $O(V+F\log F)$、領域 $O(V+F)$。

面数 $1$ 以下では時間・領域とも $O(V)$（頂点もなければ定数）。

## 適用例

「与えられた三角形分割の双対グラフと、外周や穴を構成する頂点列を取り出す」。
