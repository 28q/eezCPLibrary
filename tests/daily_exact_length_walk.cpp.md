---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/ExactLengthWalk.hpp
    title: "\u3061\u3087\u3046\u3069\u6307\u5B9A\u672C\u6570\u306E\u8FBA\u3092\u901A\
      \u308B\u6700\u5C0F\u8CBB\u7528\u306E\u6B69\u9053 (ExactLengthWalk)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/ExactLengthWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactLengthWalk.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ExactWalkArc { int from,to; std::int64_t\
    \ cost; };\nstruct ExactLengthWalk { std::int64_t cost;std::vector<int> vertices;std::vector<std::size_t>\
    \ edges; };\n\nclass ExactLengthWalkIndex {\n    using Id=std::size_t;\n    using\
    \ I=std::int64_t;\n    using U=std::uint64_t;\n    struct Cell { I cost=0;Id choice=0;bool\
    \ reached=false; };\n    struct Layer {unsigned bit;std::vector<int> predecessor;};\n\
    \    int n_;\n    U maximum_;\n    std::vector<std::vector<Cell>> powers_;\n\n\
    \    Id at(int u,int v) const {return static_cast<Id>(u)*n_+v;}\n    void check(int\
    \ v) const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"exact walk vertex\"\
    );\n    }\n\n    std::optional<I> find(int source,int target,U steps,std::vector<Layer>*\
    \ history) const {\n        check(source);check(target);\n        if(steps>maximum_)\
    \ throw std::out_of_range(\"exact walk exceeds prepared length\");\n        std::vector<std::optional<I>>\
    \ dist(n_),next(n_);\n        dist[source]=0;\n        for(unsigned bit=0;steps;++bit,steps>>=1)\
    \ if(steps&1U) {\n            for(auto& d:next) d.reset();\n            if(history)\
    \ history->push_back({bit,std::vector<int>(n_,-1)});\n            for(int u=0;u<n_;++u)\
    \ if(dist[u]) for(int v=0;v<n_;++v) {\n                const auto& cell=powers_[bit][at(u,v)];\n\
    \                if(!cell.reached) continue;\n                const I cost=*dist[u]+cell.cost;\n\
    \                if(!next[v] || cost<*next[v]) {\n                    next[v]=cost;\n\
    \                    if(history) history->back().predecessor[v]=u;\n         \
    \       }\n            }\n            dist.swap(next);\n        }\n        return\
    \ dist[target];\n    }\n\npublic:\n    ExactLengthWalkIndex(int n,std::span<const\
    \ ExactWalkArc> arcs,U max_length,Id max_cells=2000000)\n        :n_(n),maximum_(max_length)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative exact walk size\"\
    );\n        const Id levels=std::bit_width(max_length),width=n;\n        if(levels\
    \ && width && width>max_cells/levels/width)\n            throw std::length_error(\"\
    exact walk matrix budget\");\n        powers_.reserve(levels);\n        if(levels)\
    \ powers_.emplace_back(width*width);\n        for(Id i=0;i<arcs.size();++i) {\n\
    \            auto [u,v,w]=arcs[i];check(u);check(v);\n            const U magnitude=w<0?U(-(w+1))+1:U(w);\n\
    \            if(maximum_ && magnitude>U(std::numeric_limits<I>::max())/maximum_)\n\
    \                throw std::overflow_error(\"exact walk numeric bound\");\n  \
    \          if(!levels) continue;\n            auto& cell=powers_[0][at(u,v)];\n\
    \            if(!cell.reached || w<cell.cost) cell={w,i,true};\n        }\n  \
    \      for(Id bit=1;bit<levels;++bit) {\n            const auto& half=powers_.back();\n\
    \            std::vector<Cell> full(width*width);\n            for(int u=0;u<n_;++u)\
    \ for(int mid=0;mid<n_;++mid) {\n                const auto& a=half[at(u,mid)];\n\
    \                if(!a.reached) continue;\n                for(int v=0;v<n_;++v)\
    \ {\n                    const auto& b=half[at(mid,v)];\n                    if(!b.reached)\
    \ continue;\n                    const I cost=a.cost+b.cost;\n               \
    \     auto& c=full[at(u,v)];\n                    if(!c.reached || cost<c.cost)\
    \ c={cost,static_cast<Id>(mid),true};\n                }\n            }\n    \
    \        powers_.push_back(std::move(full));\n        }\n    }\n\n    std::optional<I>\
    \ cost(int source,int target,U length) const {\n        return find(source,target,length,nullptr);\n\
    \    }\n\n    std::optional<ExactLengthWalk> walk(int source,int target,U length,Id\
    \ output_limit=1000000) const {\n        std::vector<Layer> history;\n       \
    \ const auto best=find(source,target,length,&history);\n        if(!best) return\
    \ std::nullopt;\n        ExactLengthWalk out{*best,{source},{}};\n        if(length>output_limit\
    \ || length>=out.vertices.max_size())\n            throw std::length_error(\"\
    exact walk output budget\");\n        out.vertices.reserve(static_cast<Id>(length)+1);\n\
    \        out.edges.reserve(static_cast<Id>(length));\n        struct Segment {int\
    \ from,to;unsigned bit;};\n        std::vector<Segment> stack;\n        for(auto\
    \ it=history.rbegin();it!=history.rend();++it) {\n            const int from=it->predecessor[target];\n\
    \            stack.push_back({from,target,it->bit});target=from;\n        }\n\
    \        while(!stack.empty()) {\n            const auto [from,to,bit]=stack.back();stack.pop_back();\n\
    \            const Id choice=powers_[bit][at(from,to)].choice;\n            if(!bit)\
    \ {out.edges.push_back(choice);out.vertices.push_back(to);}\n            else\
    \ {\n                const int mid=static_cast<int>(choice);\n               \
    \ stack.push_back({mid,to,bit-1});\n                stack.push_back({from,mid,bit-1});\n\
    \            }\n        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_exact_length_walk.cpp\"\n#include <cassert>\n#line 7 \"\
    tests/daily_exact_length_walk.cpp\"\n#include <random>\n#line 10 \"tests/daily_exact_length_walk.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 gen(82934);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(gen()%n);};\n    for(int it=0;it<2600;++it) {\n        const\
    \ int n=1+r(8),m=r(27),k=r(19),s=r(n);\n        std::vector<ExactWalkArc> g;\n\
    \        for(int j=0;j<m;++j) g.push_back({r(n),r(n),r(41)-20});\n        const\
    \ ExactLengthWalkIndex index(n,g,k);\n        std::vector<std::optional<I>> dist(n);\n\
    \        dist[s]=0;\n        for(int steps=0;steps<=k;++steps) {\n           \
    \ for(int v=0;v<n;++v) {\n                assert(index.cost(s,v,steps)==dist[v]);\n\
    \                const auto w=index.walk(s,v,steps);\n                assert(bool(w)==bool(dist[v]));\n\
    \                if(!w) continue;\n                assert(w->vertices.front()==s\
    \ && w->vertices.back()==v);\n                assert(w->edges.size()==static_cast<std::size_t>(steps)\
    \ && w->vertices.size()==w->edges.size()+1);\n                I cost=0;\n    \
    \            for(std::size_t i=0;i<w->edges.size();++i) {\n                  \
    \  const auto [from,to,c]=g.at(w->edges[i]);cost+=c;\n                    assert(from==w->vertices[i]\
    \ && to==w->vertices[i+1]);\n                }\n                assert(w->cost==cost\
    \ && cost==dist[v]);\n            }\n            std::vector<std::optional<I>>\
    \ next(n);\n            for(auto [u,v,w]:g) if(dist[u]) {\n                const\
    \ I d=*dist[u]+w;\n                if(!next[v] || d<*next[v]) next[v]=d;\n   \
    \         }\n            dist.swap(next);\n        }\n    }\n    // CSES Graph\
    \ Paths II public sample (zero-based conversion).\n    const std::vector<ExactWalkArc>\
    \ sample{ {0,1,5}, {1,2,4}, {2,0,1}, {2,1,2} };\n    assert(ExactLengthWalkIndex(3,sample,8).cost(0,2,8)==27);\n\
    \    constexpr U large=std::numeric_limits<U>::max();\n    const std::vector<ExactWalkArc>\
    \ zero{ {0,0,0}, {0,1,0} };\n    const ExactLengthWalkIndex long_walk(2,zero,large);\n\
    \    assert(long_walk.cost(0,1,large)==0);\n    assert(!long_walk.cost(1,0,large));\n\
    \    try { (void)long_walk.walk(0,1,large);assert(false); }\n    catch(const std::length_error&)\
    \ {}\n    constexpr I hi=std::numeric_limits<I>::max();\n    const std::vector<ExactWalkArc>\
    \ extremes{ {0,1,hi}, {1,0,-hi} };\n    const ExactLengthWalkIndex one(2,extremes,1);\n\
    \    assert(one.cost(0,1,1)==hi && one.cost(1,0,1)==-hi);\n    try { (void)ExactLengthWalkIndex(2,extremes,2);assert(false);\
    \ }\n    catch(const std::overflow_error&) {}\n    try { (void)ExactLengthWalkIndex(3,{},10,35);assert(false);\
    \ }\n    catch(const std::length_error&) {}\n}\n"
  code: "#include \"../daily/graph/ExactLengthWalk.hpp\"\n#include <cassert>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main() {\n    std::mt19937\
    \ gen(82934);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<2600;++it) {\n        const int n=1+r(8),m=r(27),k=r(19),s=r(n);\n\
    \        std::vector<ExactWalkArc> g;\n        for(int j=0;j<m;++j) g.push_back({r(n),r(n),r(41)-20});\n\
    \        const ExactLengthWalkIndex index(n,g,k);\n        std::vector<std::optional<I>>\
    \ dist(n);\n        dist[s]=0;\n        for(int steps=0;steps<=k;++steps) {\n\
    \            for(int v=0;v<n;++v) {\n                assert(index.cost(s,v,steps)==dist[v]);\n\
    \                const auto w=index.walk(s,v,steps);\n                assert(bool(w)==bool(dist[v]));\n\
    \                if(!w) continue;\n                assert(w->vertices.front()==s\
    \ && w->vertices.back()==v);\n                assert(w->edges.size()==static_cast<std::size_t>(steps)\
    \ && w->vertices.size()==w->edges.size()+1);\n                I cost=0;\n    \
    \            for(std::size_t i=0;i<w->edges.size();++i) {\n                  \
    \  const auto [from,to,c]=g.at(w->edges[i]);cost+=c;\n                    assert(from==w->vertices[i]\
    \ && to==w->vertices[i+1]);\n                }\n                assert(w->cost==cost\
    \ && cost==dist[v]);\n            }\n            std::vector<std::optional<I>>\
    \ next(n);\n            for(auto [u,v,w]:g) if(dist[u]) {\n                const\
    \ I d=*dist[u]+w;\n                if(!next[v] || d<*next[v]) next[v]=d;\n   \
    \         }\n            dist.swap(next);\n        }\n    }\n    // CSES Graph\
    \ Paths II public sample (zero-based conversion).\n    const std::vector<ExactWalkArc>\
    \ sample{ {0,1,5}, {1,2,4}, {2,0,1}, {2,1,2} };\n    assert(ExactLengthWalkIndex(3,sample,8).cost(0,2,8)==27);\n\
    \    constexpr U large=std::numeric_limits<U>::max();\n    const std::vector<ExactWalkArc>\
    \ zero{ {0,0,0}, {0,1,0} };\n    const ExactLengthWalkIndex long_walk(2,zero,large);\n\
    \    assert(long_walk.cost(0,1,large)==0);\n    assert(!long_walk.cost(1,0,large));\n\
    \    try { (void)long_walk.walk(0,1,large);assert(false); }\n    catch(const std::length_error&)\
    \ {}\n    constexpr I hi=std::numeric_limits<I>::max();\n    const std::vector<ExactWalkArc>\
    \ extremes{ {0,1,hi}, {1,0,-hi} };\n    const ExactLengthWalkIndex one(2,extremes,1);\n\
    \    assert(one.cost(0,1,1)==hi && one.cost(1,0,1)==-hi);\n    try { (void)ExactLengthWalkIndex(2,extremes,2);assert(false);\
    \ }\n    catch(const std::overflow_error&) {}\n    try { (void)ExactLengthWalkIndex(3,{},10,35);assert(false);\
    \ }\n    catch(const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/graph/ExactLengthWalk.hpp
  isVerificationFile: false
  path: tests/daily_exact_length_walk.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_length_walk.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_length_walk.cpp
- /library/tests/daily_exact_length_walk.cpp.html
title: tests/daily_exact_length_walk.cpp
---
