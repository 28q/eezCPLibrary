---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/graph/MinimumCycleBasis.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u91CD\u307F\u30B5\u30A4\
      \u30AF\u30EB\u57FA\u5E95 (MinimumCycleBasis)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/MinimumCycleBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCycleBasis.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/MinimumCycleBasis.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#line 8 \"daily/graph/MinimumCycleBasis.hpp\"\
    \n#include <functional>\n#line 10 \"daily/graph/MinimumCycleBasis.hpp\"\n#include\
    \ <queue>\n#include <span>\n#line 13 \"daily/graph/MinimumCycleBasis.hpp\"\n#include\
    \ <tuple>\n#line 16 \"daily/graph/MinimumCycleBasis.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CycleBasisEdge { int u,v; std::uint64_t weight; };\nstruct MinimumBasisCycle\
    \ {\n    std::uint64_t weight;\n    std::vector<int> vertices; // First vertex\
    \ is repeated at the end.\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<MinimumBasisCycle>\
    \ minimum_cycle_basis(\n    int n,std::span<const CycleBasisEdge> edges) {\n \
    \   using Id=std::size_t;\n    using U=std::uint64_t;\n    using Score=std::pair<U,int>;\n\
    \    if(n<0) throw std::invalid_argument(\"negative cycle basis size\");\n   \
    \ if(n>std::numeric_limits<int>::max()/2) throw std::length_error(\"cycle basis\
    \ doubled vertex count\");\n    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n\
    \    const Id missing=edges.size();\n    U total=0;\n    UnionFind forest(n);\n\
    \    std::vector<std::vector<Id>> adj(n);\n    std::vector<Id> cotree,coordinate(edges.size(),missing);\n\
    \    for(Id e=0;e<edges.size();++e) {\n        const auto [u,v,w]=edges[e];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cycle basis\
    \ endpoint\");\n        if(w>limit-total) throw std::overflow_error(\"cycle basis\
    \ edge weight sum\");\n        total+=w;\n        adj[u].push_back(e);\n     \
    \   if(u!=v) adj[v].push_back(e);\n        if(!forest.merge(u,v)) {coordinate[e]=cotree.size();cotree.push_back(e);}\n\
    \    }\n    const Id rank=cotree.size(),words=rank/64+Id(rank%64!=0);\n    if(!rank)\
    \ return {};\n    auto bit=[](Id x){return U{1}<<(x%64);};\n    auto active=[&](const\
    \ std::vector<U>& s,Id x){return (s[x/64]&bit(x))!=0;};\n    std::vector<std::vector<U>>\
    \ support(rank,std::vector<U>(words));\n    for(Id i=0;i<rank;++i) support[i][i/64]|=bit(i);\n\
    \    std::vector<MinimumBasisCycle> out;\n    out.reserve(rank);\n    const Score\
    \ inf{std::numeric_limits<U>::max(),0};\n    std::vector<Score> dist(2*n);\n \
    \   std::vector<int> predecessor(2*n);\n    std::vector<Id> previous_edge(2*n);\n\
    \    for(Id i=0;i<rank;++i) {\n        const auto& s=support[i];\n        std::vector<bool>\
    \ root(n);\n        for(Id j=0;j<rank;++j) if(active(s,j)) {\n            auto\
    \ [u,v,w]=edges[cotree[j]];(void)w;\n            root[u]=root[v]=true;\n     \
    \   }\n        Score best=inf;\n        MinimumBasisCycle cycle{};\n        //\
    \ An odd cycle contains a supported edge, so one of these roots lies on it.\n\
    \        for(int r=0;r<n;++r) if(root[r]) {\n            std::fill(dist.begin(),dist.end(),inf);\n\
    \            using Entry=std::tuple<U,int,int>;\n            std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>>\
    \ queue;\n            const int start=2*r,goal=start+1;\n            dist[start]={0,0};queue.emplace(0,0,start);\n\
    \            while(!queue.empty()) {\n                const auto [cost,steps,x]=queue.top();queue.pop();\n\
    \                const Score score{cost,steps};\n                if(score!=dist[x])\
    \ continue;\n                if(score>=best) break;\n                if(x==goal)\
    \ {\n                    best=score;cycle={cost,{},{}};\n                    for(int\
    \ y=goal;y!=start;y=predecessor[y]) {\n                        cycle.vertices.push_back(y/2);\n\
    \                        cycle.edges.push_back(previous_edge[y]);\n          \
    \          }\n                    cycle.vertices.push_back(r);\n             \
    \       std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n         \
    \           std::reverse(cycle.edges.begin(),cycle.edges.end());\n           \
    \         break;\n                }\n                const int u=x/2;\n      \
    \          for(Id e:adj[u]) {\n                    const auto [a,b,w]=edges[e];\n\
    \                    const bool toggle=coordinate[e]!=missing && active(s,coordinate[e]);\n\
    \                    const int y=2*(a==u?b:a)+((x&1)^int(toggle));\n         \
    \           const Score d{cost+w,steps+1}; // cost and w are each <= INT64_MAX.\n\
    \                    if(d.first<=total && d<dist[y] && d<best) {\n           \
    \             dist[y]=d;predecessor[y]=x;previous_edge[y]=e;\n               \
    \         queue.emplace(d.first,d.second,y);\n                    }\n        \
    \        }\n            }\n        }\n        if(best==inf) throw std::logic_error(\"\
    missing odd cycle for nonzero support\");\n        std::vector<U> signature(words);\n\
    \        for(Id e:cycle.edges) if(coordinate[e]!=missing) {\n            const\
    \ Id j=coordinate[e];\n            signature[j/64]^=bit(j);\n        }\n     \
    \   for(Id j=i+1;j<rank;++j) {\n            unsigned parity=0;\n            for(Id\
    \ k=0;k<words;++k) parity^=std::popcount(signature[k]&support[j][k])&1U;\n   \
    \         if(parity) for(Id k=0;k<words;++k) support[j][k]^=s[k];\n        }\n\
    \        out.push_back(std::move(cycle));\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n#line 3 \"tests/daily_minimum_cycle_basis.cpp\"\n#include <cassert>\n\
    #line 6 \"tests/daily_minimum_cycle_basis.cpp\"\n#include <random>\n#line 9 \"\
    tests/daily_minimum_cycle_basis.cpp\"\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 gen(358476);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(gen()%n);};\n    for(int it=0;it<2500;++it) {\n        const\
    \ int n=1+r(9),m=r(13);\n        std::vector<CycleBasisEdge> edges;\n        for(int\
    \ i=0;i<m;++i) edges.push_back({r(n),r(n),static_cast<U>(r(16))});\n        auto\
    \ insert=[](unsigned mask,std::vector<unsigned>& pivot) {\n            for(std::size_t\
    \ j=pivot.size();j-->0;) if(mask>>j&1U) {\n                if(!pivot[j]) {pivot[j]=mask;return\
    \ true;}\n                mask^=pivot[j];\n            }\n            return false;\n\
    \        };\n        std::vector<std::pair<U,unsigned>> even;\n        for(unsigned\
    \ s=1;s<(1U<<m);++s) {\n            unsigned odd=0;\n            U cost=0;\n \
    \           for(int j=0;j<m;++j) if(s>>j&1U) {\n                auto [u,v,w]=edges[j];odd^=(1U<<u)^(1U<<v);cost+=w;\n\
    \            }\n            if(!odd) even.emplace_back(cost,s);\n        }\n \
    \       std::sort(even.begin(),even.end());\n        std::vector<unsigned> pivot(m);\n\
    \        U optimum=0;\n        std::size_t rank=0;\n        for(auto [cost,s]:even)\
    \ if(insert(s,pivot)) {optimum+=cost;++rank;}\n        const auto result=minimum_cycle_basis(n,edges);\n\
    \        assert(result.size()==rank);\n        std::fill(pivot.begin(),pivot.end(),0);\n\
    \        U actual=0;\n        for(const auto& cycle:result) {\n            assert(cycle.edges.size()+1==cycle.vertices.size()\
    \ && cycle.vertices.front()==cycle.vertices.back());\n            unsigned mask=0,touched=0;\n\
    \            U weight=0;\n            for(std::size_t j=0;j<cycle.edges.size();++j)\
    \ {\n                const auto id=cycle.edges[j];\n                auto [u,v,w]=edges.at(id);\n\
    \                const int a=cycle.vertices[j],b=cycle.vertices[j+1];\n      \
    \          assert((u==a && v==b)||(u==b && v==a));\n                assert(!(mask>>id&1U)\
    \ && !(touched>>a&1U));\n                mask|=1U<<id;touched|=1U<<a;weight+=w;\n\
    \            }\n            assert(weight==cycle.weight && insert(mask,pivot));\n\
    \            actual+=weight;\n        }\n        assert(actual==optimum);\n  \
    \  }\n    std::vector<CycleBasisEdge> loops;\n    for(U i=0;i<95;++i) loops.push_back({0,0,i});\n\
    \    const auto all=minimum_cycle_basis(1,loops);\n    assert(all.size()==loops.size());\n\
    \    for(std::size_t i=0;i<loops.size();++i)\n        assert(all[i].weight==i\
    \ && all[i].edges==std::vector<std::size_t>{i});\n    const std::vector<CycleBasisEdge>\
    \ high{{0,0,static_cast<U>(std::numeric_limits<std::int64_t>::max())}};\n    assert(minimum_cycle_basis(1,high)[0].weight==high[0].weight);\n\
    }\n"
  code: "#include \"../daily/graph/MinimumCycleBasis.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <utility>\n#include <vector>\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 gen(358476);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(gen()%n);};\n    for(int it=0;it<2500;++it) {\n        const\
    \ int n=1+r(9),m=r(13);\n        std::vector<CycleBasisEdge> edges;\n        for(int\
    \ i=0;i<m;++i) edges.push_back({r(n),r(n),static_cast<U>(r(16))});\n        auto\
    \ insert=[](unsigned mask,std::vector<unsigned>& pivot) {\n            for(std::size_t\
    \ j=pivot.size();j-->0;) if(mask>>j&1U) {\n                if(!pivot[j]) {pivot[j]=mask;return\
    \ true;}\n                mask^=pivot[j];\n            }\n            return false;\n\
    \        };\n        std::vector<std::pair<U,unsigned>> even;\n        for(unsigned\
    \ s=1;s<(1U<<m);++s) {\n            unsigned odd=0;\n            U cost=0;\n \
    \           for(int j=0;j<m;++j) if(s>>j&1U) {\n                auto [u,v,w]=edges[j];odd^=(1U<<u)^(1U<<v);cost+=w;\n\
    \            }\n            if(!odd) even.emplace_back(cost,s);\n        }\n \
    \       std::sort(even.begin(),even.end());\n        std::vector<unsigned> pivot(m);\n\
    \        U optimum=0;\n        std::size_t rank=0;\n        for(auto [cost,s]:even)\
    \ if(insert(s,pivot)) {optimum+=cost;++rank;}\n        const auto result=minimum_cycle_basis(n,edges);\n\
    \        assert(result.size()==rank);\n        std::fill(pivot.begin(),pivot.end(),0);\n\
    \        U actual=0;\n        for(const auto& cycle:result) {\n            assert(cycle.edges.size()+1==cycle.vertices.size()\
    \ && cycle.vertices.front()==cycle.vertices.back());\n            unsigned mask=0,touched=0;\n\
    \            U weight=0;\n            for(std::size_t j=0;j<cycle.edges.size();++j)\
    \ {\n                const auto id=cycle.edges[j];\n                auto [u,v,w]=edges.at(id);\n\
    \                const int a=cycle.vertices[j],b=cycle.vertices[j+1];\n      \
    \          assert((u==a && v==b)||(u==b && v==a));\n                assert(!(mask>>id&1U)\
    \ && !(touched>>a&1U));\n                mask|=1U<<id;touched|=1U<<a;weight+=w;\n\
    \            }\n            assert(weight==cycle.weight && insert(mask,pivot));\n\
    \            actual+=weight;\n        }\n        assert(actual==optimum);\n  \
    \  }\n    std::vector<CycleBasisEdge> loops;\n    for(U i=0;i<95;++i) loops.push_back({0,0,i});\n\
    \    const auto all=minimum_cycle_basis(1,loops);\n    assert(all.size()==loops.size());\n\
    \    for(std::size_t i=0;i<loops.size();++i)\n        assert(all[i].weight==i\
    \ && all[i].edges==std::vector<std::size_t>{i});\n    const std::vector<CycleBasisEdge>\
    \ high{{0,0,static_cast<U>(std::numeric_limits<std::int64_t>::max())}};\n    assert(minimum_cycle_basis(1,high)[0].weight==high[0].weight);\n\
    }\n"
  dependsOn:
  - daily/graph/MinimumCycleBasis.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily_minimum_cycle_basis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_cycle_basis.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_cycle_basis.cpp
- /library/tests/daily_minimum_cycle_basis.cpp.html
title: tests/daily_minimum_cycle_basis.cpp
---
