---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/OutdegreeParityOrientation.hpp
    title: "\u51FA\u6B21\u6570\u306E\u5076\u5947\u3092\u6307\u5B9A\u3059\u308B\u8FBA\
      \u306E\u5411\u304D\u4ED8\u3051 (OutdegreeParityOrientation)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/OutdegreeParityOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nenum class EdgeOrientation\
    \ { Free, Forward, Backward };\nstruct ParityOrientationEdge { int u,v; EdgeOrientation\
    \ fixed=EdgeOrientation::Free; };\nstruct OutdegreeParityOrientation {\n    bool\
    \ feasible;\n    std::vector<bool> reversed;\n    // An entire free-edge component\
    \ with incompatible total parity.\n    std::vector<int> obstruction;\n};\n\ninline\
    \ OutdegreeParityOrientation orient_outdegree_parity(\n    std::span<const unsigned\
    \ char> desired,std::span<const ParityOrientationEdge> edges) {\n    using Id=std::size_t;\n\
    \    if(desired.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"parity orientation vertex count\");\n    const\
    \ int n=static_cast<int>(desired.size());\n    std::vector<unsigned char> need(desired.begin(),desired.end());\n\
    \    for(auto x:need) if(x>1) throw std::invalid_argument(\"nonbinary outdegree\
    \ parity\");\n    std::vector<std::vector<Id>> graph(n);\n    std::vector<bool>\
    \ reversed(edges.size());\n    for(Id id=0;id<edges.size();++id) {\n        const\
    \ auto [u,v,fixed]=edges[id];\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    parity orientation edge\");\n        switch(fixed) {\n            case EdgeOrientation::Free:\n\
    \                if(u!=v) {graph[u].push_back(id);graph[v].push_back(id);}\n \
    \               [[fallthrough]];\n            case EdgeOrientation::Forward:\n\
    \                need[u]^=1;break;\n            case EdgeOrientation::Backward:\n\
    \                reversed[id]=true;need[v]^=1;break;\n            default: throw\
    \ std::invalid_argument(\"invalid edge orientation flag\");\n        }\n    }\n\
    \    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> component;\n    auto other=[&](Id id,int v) {return edges[id].u==v?edges[id].v:edges[id].u;};\n\
    \    for(int root=0;root<n;++root) if(!seen[root]) {\n        component.assign(1,root);seen[root]=true;\n\
    \        for(Id i=0;i<component.size();++i) {\n            const int u=component[i];\n\
    \            for(Id id:graph[u]) {\n                const int v=other(id,u);\n\
    \                if(seen[v]) continue;\n                seen[v]=true;parent_edge[v]=id;component.push_back(v);\n\
    \            }\n        }\n        for(Id i=component.size();i-->1;) {\n     \
    \       const int u=component[i];\n            if(!need[u]) continue;\n      \
    \      const Id id=parent_edge[u];\n            reversed[id]=true;\n         \
    \   need[other(id,u)]^=1;\n        }\n        if(need[root]) return {false,{},std::move(component)};\n\
    \    }\n    return {true,std::move(reversed),{}};\n}\n\ninline OutdegreeParityOrientation\
    \ orient_even_outdegree(\n    int n,std::span<const ParityOrientationEdge> edges)\
    \ {\n    if(n<0) throw std::invalid_argument(\"negative parity orientation size\"\
    );\n    return orient_outdegree_parity(std::vector<unsigned char>(n),edges);\n\
    }\n}  // namespace eez::daily\n#line 2 \"tests/daily_outdegree_parity_orientation.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 5 \"tests/daily_outdegree_parity_orientation.cpp\"\
    \n#include <random>\n#line 7 \"tests/daily_outdegree_parity_orientation.cpp\"\n\
    using namespace eez::daily;\n\nstatic void validate(const OutdegreeParityOrientation&\
    \ x,\n    const std::vector<unsigned char>& want,const std::vector<ParityOrientationEdge>&\
    \ e) {\n    const auto n=want.size();\n    if(x.feasible) {\n        assert(x.reversed.size()==e.size()\
    \ && x.obstruction.empty());\n        std::vector<unsigned char> parity(n);\n\
    \        for(std::size_t i=0;i<e.size();++i) {\n            auto [u,v,f]=e[i];\n\
    \            assert(f==EdgeOrientation::Free || x.reversed[i]==(f==EdgeOrientation::Backward));\n\
    \            parity[x.reversed[i]?v:u]^=1;\n        }\n        assert(parity==want);\n\
    \    } else {\n        assert(!x.obstruction.empty() && x.reversed.empty());\n\
    \        std::vector<bool> inside(n);\n        unsigned parity=0;\n        for(int\
    \ v:x.obstruction) {assert(!inside.at(v));inside[v]=true;parity^=want[v];}\n \
    \       for(auto [u,v,f]:e) {\n            if(f==EdgeOrientation::Free) assert(inside[u]==inside[v]);\n\
    \            if(inside[f==EdgeOrientation::Backward?v:u]) parity^=1;\n       \
    \ }\n        assert(parity==1);\n        std::vector<int> q{x.obstruction.front()};\n\
    \        std::vector<bool> seen(n);seen[q[0]]=true;\n        for(std::size_t i=0;i<q.size();++i)\
    \ for(auto [u,v,f]:e) if(f==EdgeOrientation::Free) {\n            if(v==q[i])\
    \ std::swap(u,v);\n            if(u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}\n\
    \        }\n        assert(seen==inside);\n    }\n}\n\nint main() {\n    std::mt19937\
    \ rng(814256);\n    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};\n\
    \    for(int it=0;it<3900;++it) {\n        const int n=1+draw(9),m=draw(13);\n\
    \        std::vector<ParityOrientationEdge> e;\n        for(int i=0;i<m;++i) {\n\
    \            const int u=draw(n),v=draw(n),type=draw(4);\n            e.push_back({u,v,type<2?EdgeOrientation::Free:type==2?EdgeOrientation::Forward:EdgeOrientation::Backward});\n\
    \        }\n        std::vector<unsigned char> want(n);\n        if(it%2) for(auto&\
    \ b:want) b=draw(2);\n        else for(auto [u,v,f]:e)\n            want[f==EdgeOrientation::Backward\
    \ || (f==EdgeOrientation::Free && draw(2))?v:u]^=1;\n        bool exists=false;\n\
    \        for(unsigned s=0;s<(1U<<m) && !exists;++s) {\n            std::vector<unsigned\
    \ char> parity(n);\n            bool valid=true;\n            for(int i=0;i<m;++i)\
    \ {\n                const bool rev=s>>i&1U;auto [u,v,f]=e[i];\n             \
    \   if(f!=EdgeOrientation::Free && rev!=(f==EdgeOrientation::Backward)) {valid=false;break;}\n\
    \                parity[rev?v:u]^=1;\n            }\n            exists=valid\
    \ && parity==want;\n        }\n        const auto x=orient_outdegree_parity(want,e);\n\
    \        assert(x.feasible==exists);\n        validate(x,want,e);\n    }\n   \
    \ // Public samples of AtCoder AGC035 B (0-based conversion).\n    const std::vector<ParityOrientationEdge>\
    \ s1{ {0,1}, {1,2}, {2,3}, {3,0} };\n    const std::vector<ParityOrientationEdge>\
    \ s2{ {0,1}, {1,2}, {2,3}, {1,4}, {3,4} };\n    const auto a=orient_even_outdegree(4,s1),b=orient_even_outdegree(5,s2);\n\
    \    assert(a.feasible && !b.feasible);\n    validate(a,std::vector<unsigned char>(4),s1);\n\
    \    validate(b,std::vector<unsigned char>(5),s2);\n    std::vector<ParityOrientationEdge>\
    \ deep;\n    for(int i=0;i<180000;++i) deep.push_back({i,i+1});\n    const auto\
    \ chain=orient_even_outdegree(180001,deep);\n    assert(chain.feasible);\n   \
    \ validate(chain,std::vector<unsigned char>(180001),deep);\n}\n"
  code: "#include \"../daily/graph/OutdegreeParityOrientation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <random>\n#include <vector>\n\
    using namespace eez::daily;\n\nstatic void validate(const OutdegreeParityOrientation&\
    \ x,\n    const std::vector<unsigned char>& want,const std::vector<ParityOrientationEdge>&\
    \ e) {\n    const auto n=want.size();\n    if(x.feasible) {\n        assert(x.reversed.size()==e.size()\
    \ && x.obstruction.empty());\n        std::vector<unsigned char> parity(n);\n\
    \        for(std::size_t i=0;i<e.size();++i) {\n            auto [u,v,f]=e[i];\n\
    \            assert(f==EdgeOrientation::Free || x.reversed[i]==(f==EdgeOrientation::Backward));\n\
    \            parity[x.reversed[i]?v:u]^=1;\n        }\n        assert(parity==want);\n\
    \    } else {\n        assert(!x.obstruction.empty() && x.reversed.empty());\n\
    \        std::vector<bool> inside(n);\n        unsigned parity=0;\n        for(int\
    \ v:x.obstruction) {assert(!inside.at(v));inside[v]=true;parity^=want[v];}\n \
    \       for(auto [u,v,f]:e) {\n            if(f==EdgeOrientation::Free) assert(inside[u]==inside[v]);\n\
    \            if(inside[f==EdgeOrientation::Backward?v:u]) parity^=1;\n       \
    \ }\n        assert(parity==1);\n        std::vector<int> q{x.obstruction.front()};\n\
    \        std::vector<bool> seen(n);seen[q[0]]=true;\n        for(std::size_t i=0;i<q.size();++i)\
    \ for(auto [u,v,f]:e) if(f==EdgeOrientation::Free) {\n            if(v==q[i])\
    \ std::swap(u,v);\n            if(u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}\n\
    \        }\n        assert(seen==inside);\n    }\n}\n\nint main() {\n    std::mt19937\
    \ rng(814256);\n    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};\n\
    \    for(int it=0;it<3900;++it) {\n        const int n=1+draw(9),m=draw(13);\n\
    \        std::vector<ParityOrientationEdge> e;\n        for(int i=0;i<m;++i) {\n\
    \            const int u=draw(n),v=draw(n),type=draw(4);\n            e.push_back({u,v,type<2?EdgeOrientation::Free:type==2?EdgeOrientation::Forward:EdgeOrientation::Backward});\n\
    \        }\n        std::vector<unsigned char> want(n);\n        if(it%2) for(auto&\
    \ b:want) b=draw(2);\n        else for(auto [u,v,f]:e)\n            want[f==EdgeOrientation::Backward\
    \ || (f==EdgeOrientation::Free && draw(2))?v:u]^=1;\n        bool exists=false;\n\
    \        for(unsigned s=0;s<(1U<<m) && !exists;++s) {\n            std::vector<unsigned\
    \ char> parity(n);\n            bool valid=true;\n            for(int i=0;i<m;++i)\
    \ {\n                const bool rev=s>>i&1U;auto [u,v,f]=e[i];\n             \
    \   if(f!=EdgeOrientation::Free && rev!=(f==EdgeOrientation::Backward)) {valid=false;break;}\n\
    \                parity[rev?v:u]^=1;\n            }\n            exists=valid\
    \ && parity==want;\n        }\n        const auto x=orient_outdegree_parity(want,e);\n\
    \        assert(x.feasible==exists);\n        validate(x,want,e);\n    }\n   \
    \ // Public samples of AtCoder AGC035 B (0-based conversion).\n    const std::vector<ParityOrientationEdge>\
    \ s1{ {0,1}, {1,2}, {2,3}, {3,0} };\n    const std::vector<ParityOrientationEdge>\
    \ s2{ {0,1}, {1,2}, {2,3}, {1,4}, {3,4} };\n    const auto a=orient_even_outdegree(4,s1),b=orient_even_outdegree(5,s2);\n\
    \    assert(a.feasible && !b.feasible);\n    validate(a,std::vector<unsigned char>(4),s1);\n\
    \    validate(b,std::vector<unsigned char>(5),s2);\n    std::vector<ParityOrientationEdge>\
    \ deep;\n    for(int i=0;i<180000;++i) deep.push_back({i,i+1});\n    const auto\
    \ chain=orient_even_outdegree(180001,deep);\n    assert(chain.feasible);\n   \
    \ validate(chain,std::vector<unsigned char>(180001),deep);\n}\n"
  dependsOn:
  - daily/graph/OutdegreeParityOrientation.hpp
  isVerificationFile: false
  path: tests/daily_outdegree_parity_orientation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_outdegree_parity_orientation.cpp
layout: document
redirect_from:
- /library/tests/daily_outdegree_parity_orientation.cpp
- /library/tests/daily_outdegree_parity_orientation.cpp.html
title: tests/daily_outdegree_parity_orientation.cpp
---
