---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':warning:'
    path: daily/graph/WeightedDAGPathCover.hpp
    title: "\u672C\u6570\u3092\u6307\u5B9A\u3067\u304D\u308B DAG \u306E\u6700\u5C0F\
      \u8CBB\u7528\u30D1\u30B9\u88AB\u8986 (WeightedDAGPathCover)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/WeightedDAGPathCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/WeightedDAGPathCover.hpp.html\n\
    #line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MinCostFlow {\n    using\
    \ Int = long long;\n    using Id = std::size_t;\n    static constexpr Int lo=std::numeric_limits<Int>::min(),\
    \ hi=std::numeric_limits<Int>::max();\n    struct Arc { int to; Int cap,cost;\
    \ };\n    std::vector<std::vector<Id>> adj_;\n    std::vector<Arc> arc_;\n\n \
    \   void check(int v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    min-cost flow vertex\");\n    }\n    static Int add(Int a,Int b) {\n        if\
    \ ((b>0 && a>hi-b) || (b<0 && a<lo-b))\n            throw std::overflow_error(\"\
    min-cost flow addition overflow\");\n        return a+b;\n    }\n    static Int\
    \ subtract(Int a,Int b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n \
    \           throw std::overflow_error(\"min-cost flow difference overflow\");\n\
    \        return a-b;\n    }\n    // Evaluate a+b-c without rejecting cancellable\
    \ intermediate overflow.\n    static Int reweight(Int a,Int b,Int c) {\n     \
    \   if ((a<0)==(b<0) && (a<0)==(c<0))\n            return add(subtract(a,c),b);\n\
    \        return subtract(add(a,b),c);\n    }\n    static Int product(Int d,Int\
    \ n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"min-cost flow\
    \ product overflow\");\n        return d*n;\n    }\n\npublic:\n    struct Edge\
    \ { int from,to; Int capacity,flow,cost; };\n    struct Point { Int flow,cost;\
    \ };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits the repeated\
    \ closing vertex\n    bool unique; // false if the graph is cyclic\n    bool acyclic()\
    \ const { return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/WeightedDAGPathCover.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/graph/WeightedDAGPathCover.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/graph/WeightedDAGPathCover.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CostedDAGArc { int from,to; std::int64_t cost; };\nstruct DAGPathEndpointCost\
    \ { std::int64_t start,finish; };\nstruct CostedDAGPath { std::vector<int> vertices;std::vector<std::size_t>\
    \ edges; };\nstruct CostedDAGPathCover { std::int64_t cost;std::vector<CostedDAGPath>\
    \ paths; };\n\nclass WeightedDAGPathCover {\n    using I=std::int64_t;\n    using\
    \ Id=std::size_t;\n    int n_;\n    I baseline_=0;\n    std::vector<CostedDAGArc>\
    \ arcs_;\n\n    MinCostFlow network() const {\n        const int s=2*n_,t=s+1;\n\
    \        MinCostFlow flow(t+1);\n        for(int v=0;v<n_;++v) {\n           \
    \ flow.add_edge(s,v,1,0);flow.add_edge(n_+v,t,1,0);\n        }\n        for(auto\
    \ e:arcs_) flow.add_edge(e.from,n_+e.to,1,e.cost);\n        return flow;\n   \
    \ }\n\npublic:\n    WeightedDAGPathCover(int n,std::span<const CostedDAGArc> arcs,\n\
    \                         std::span<const DAGPathEndpointCost> endpoints={})\n\
    \        :n_(n),arcs_(arcs.begin(),arcs.end()) {\n        if(n<0) throw std::invalid_argument(\"\
    negative weighted DAG cover size\");\n        if(n>(std::numeric_limits<int>::max()-2)/2)\
    \ throw std::length_error(\"weighted DAG cover size\");\n        if(!endpoints.empty()\
    \ && endpoints.size()!=static_cast<Id>(n))\n            throw std::invalid_argument(\"\
    wrong DAG path endpoint cost count\");\n        constexpr I limit=std::numeric_limits<I>::max()/16;\n\
    \        I abs_sum=0;\n        auto bound=[&](I x) {\n            if(x< -limit\
    \ || x>limit) throw std::overflow_error(\"DAG cover cost magnitude\");\n     \
    \       const I a=x<0?-x:x;\n            if(a>limit-abs_sum) throw std::overflow_error(\"\
    DAG cover absolute cost sum\");\n            abs_sum+=a;\n        };\n       \
    \ for(auto [s,t]:endpoints) {bound(s);bound(t);baseline_+=s+t;}\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(auto& [u,v,w]:arcs_) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n) throw std::out_of_range(\"weighted DAG cover endpoint\");\n       \
    \     bound(w);g[u].push_back(v);\n            // Joining two paths removes a\
    \ finish charge and a start charge.\n            if(!endpoints.empty()) w-=endpoints[u].finish+endpoints[v].start;\n\
    \        }\n        if(!topological_sort(g).acyclic()) throw std::invalid_argument(\"\
    weighted path cover requires a DAG\");\n    }\n\n    std::vector<std::optional<I>>\
    \ cost_by_path_count() const {\n        auto flow=network();\n        const auto\
    \ slope=flow.slope(2*n_,2*n_+1,n_);\n        std::vector<std::optional<I>> answer(static_cast<Id>(n_)+1);\n\
    \        answer[n_]=baseline_;\n        for(Id j=1;j<slope.size();++j) {\n   \
    \         const auto a=slope[j-1],b=slope[j];\n            const auto marginal=(b.cost-a.cost)/(b.flow-a.flow);\n\
    \            for(long long f=a.flow+1;f<=b.flow;++f)\n                answer[n_-f]=baseline_+a.cost+marginal*(f-a.flow);\n\
    \        }\n        return answer;\n    }\n\n    // With an unspecified count,\
    \ minimize the path count first, then cost.\n    std::optional<CostedDAGPathCover>\
    \ solve(std::optional<int> count=std::nullopt) const {\n        if(count && (*count<0\
    \ || *count>n_)) throw std::out_of_range(\"DAG cover path count\");\n        auto\
    \ flow=network();\n        const int limit=count?n_-*count:n_;\n        const\
    \ auto opt=flow.flow(2*n_,2*n_+1,limit);\n        if(count && opt.flow!=limit)\
    \ return std::nullopt;\n        std::vector<int> next(n_,-1);\n        std::vector<Id>\
    \ next_edge(n_,arcs_.size());\n        std::vector<bool> incoming(n_);\n     \
    \   for(Id i=0;i<arcs_.size();++i) if(flow.edge(static_cast<Id>(2*n_)+i).flow)\
    \ {\n            const auto [u,v,w]=arcs_[i];(void)w;\n            next[u]=v;next_edge[u]=i;incoming[v]=true;\n\
    \        }\n        CostedDAGPathCover out{baseline_+opt.cost,{}};\n        for(int\
    \ s=0;s<n_;++s) if(!incoming[s]) {\n            CostedDAGPath path;\n        \
    \    for(int u=s;u>=0;u=next[u]) {\n                path.vertices.push_back(u);\n\
    \                if(next[u]>=0) path.edges.push_back(next_edge[u]);\n        \
    \    }\n            out.paths.push_back(std::move(path));\n        }\n       \
    \ return out;\n    }\n};\n}  // namespace eez::daily\n#line 3 \"tests/daily_weighted_dag_path_cover.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 7 \"tests/daily_weighted_dag_path_cover.cpp\"\
    \n#include <numeric>\n#line 9 \"tests/daily_weighted_dag_path_cover.cpp\"\n#include\
    \ <random>\n#line 12 \"tests/daily_weighted_dag_path_cover.cpp\"\nusing namespace\
    \ eez::daily;\nusing I=std::int64_t;\n\nint main() {\n    std::mt19937 gen(773239);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<3300;++it)\
    \ {\n        const int n=r(9);\n        std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<CostedDAGArc> e;\n        if(n>=2) for(int m=r(14);m>0;--m)\
    \ {\n            int a=r(n),b=r(n-1);\n            if(b>=a) ++b;\n           \
    \ if(a>b) std::swap(a,b);\n            e.push_back({order[a],order[b],r(43)-21});\n\
    \        }\n        std::vector<DAGPathEndpointCost> end(n);\n        for(auto&\
    \ x:end) x={r(31)-15,r(31)-15};\n        std::vector<std::optional<I>> best(n+1);\n\
    \        for(unsigned s=0;s<(1U<<e.size());++s) {\n            unsigned starts=0,finishes=0;\n\
    \            I val=0;\n            bool valid=true;\n            for(std::size_t\
    \ j=0;j<e.size();++j) if(s>>j&1U) {\n                auto [u,v,c]=e[j];\n    \
    \            if((starts>>v&1U)||(finishes>>u&1U)) {valid=false;break;}\n     \
    \           starts|=1U<<v;finishes|=1U<<u;val+=c;\n            }\n           \
    \ if(!valid) continue;\n            for(int v=0;v<n;++v) {\n                if(!(starts>>v&1U))\
    \ val+=end[v].start;\n                if(!(finishes>>v&1U)) val+=end[v].finish;\n\
    \            }\n            auto& at=best[n-std::popcount(s)];\n            if(!at\
    \ || val<*at) at=val;\n        }\n        const WeightedDAGPathCover idx(n,e,end);\n\
    \        assert(idx.cost_by_path_count()==best);\n        auto replay=[&](const\
    \ CostedDAGPathCover& cover,int k) {\n            assert(cover.paths.size()==static_cast<std::size_t>(k));\n\
    \            unsigned seen=0;\n            I cost=0;\n            for(const auto&\
    \ path:cover.paths) {\n                assert(path.edges.size()+1==path.vertices.size());\n\
    \                for(int v:path.vertices) {assert(!(seen>>v&1U));seen|=1U<<v;}\n\
    \                cost+=end[path.vertices.front()].start+end[path.vertices.back()].finish;\n\
    \                for(std::size_t i=0;i<path.edges.size();++i) {\n            \
    \        auto [u,v,w]=e.at(path.edges[i]);\n                    assert(u==path.vertices[i]\
    \ && v==path.vertices[i+1]);cost+=w;\n                }\n            }\n     \
    \       assert(seen==(1U<<n)-1 && cover.cost==cost && cost==best[k]);\n      \
    \  };\n        int minimum=-1;\n        for(int k=0;k<=n;++k) {\n            auto\
    \ x=idx.solve(k);\n            assert(bool(x)==bool(best[k]));\n            if(!x)\
    \ continue;\n            if(minimum<0) minimum=k;\n            replay(*x,k);\n\
    \        }\n        assert(minimum>=0);\n        replay(*idx.solve(),minimum);\n\
    \    }\n    constexpr I large=std::numeric_limits<I>::max()/16;\n    const std::vector<CostedDAGArc>\
    \ edge{ {0,1,-large} };\n    const WeightedDAGPathCover x(2,edge);\n    assert(x.solve(1)->cost==-large\
    \ && x.solve(2)->cost==0);\n    const std::vector<CostedDAGArc> cycle{ {0,1,0},\
    \ {1,0,0} };\n    try { (void)WeightedDAGPathCover(2,cycle);assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/graph/WeightedDAGPathCover.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <utility>\n#include\
    \ <vector>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\nint main() {\n\
    \    std::mt19937 gen(773239);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<3300;++it) {\n        const int n=r(9);\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<CostedDAGArc> e;\n        if(n>=2) for(int m=r(14);m>0;--m)\
    \ {\n            int a=r(n),b=r(n-1);\n            if(b>=a) ++b;\n           \
    \ if(a>b) std::swap(a,b);\n            e.push_back({order[a],order[b],r(43)-21});\n\
    \        }\n        std::vector<DAGPathEndpointCost> end(n);\n        for(auto&\
    \ x:end) x={r(31)-15,r(31)-15};\n        std::vector<std::optional<I>> best(n+1);\n\
    \        for(unsigned s=0;s<(1U<<e.size());++s) {\n            unsigned starts=0,finishes=0;\n\
    \            I val=0;\n            bool valid=true;\n            for(std::size_t\
    \ j=0;j<e.size();++j) if(s>>j&1U) {\n                auto [u,v,c]=e[j];\n    \
    \            if((starts>>v&1U)||(finishes>>u&1U)) {valid=false;break;}\n     \
    \           starts|=1U<<v;finishes|=1U<<u;val+=c;\n            }\n           \
    \ if(!valid) continue;\n            for(int v=0;v<n;++v) {\n                if(!(starts>>v&1U))\
    \ val+=end[v].start;\n                if(!(finishes>>v&1U)) val+=end[v].finish;\n\
    \            }\n            auto& at=best[n-std::popcount(s)];\n            if(!at\
    \ || val<*at) at=val;\n        }\n        const WeightedDAGPathCover idx(n,e,end);\n\
    \        assert(idx.cost_by_path_count()==best);\n        auto replay=[&](const\
    \ CostedDAGPathCover& cover,int k) {\n            assert(cover.paths.size()==static_cast<std::size_t>(k));\n\
    \            unsigned seen=0;\n            I cost=0;\n            for(const auto&\
    \ path:cover.paths) {\n                assert(path.edges.size()+1==path.vertices.size());\n\
    \                for(int v:path.vertices) {assert(!(seen>>v&1U));seen|=1U<<v;}\n\
    \                cost+=end[path.vertices.front()].start+end[path.vertices.back()].finish;\n\
    \                for(std::size_t i=0;i<path.edges.size();++i) {\n            \
    \        auto [u,v,w]=e.at(path.edges[i]);\n                    assert(u==path.vertices[i]\
    \ && v==path.vertices[i+1]);cost+=w;\n                }\n            }\n     \
    \       assert(seen==(1U<<n)-1 && cover.cost==cost && cost==best[k]);\n      \
    \  };\n        int minimum=-1;\n        for(int k=0;k<=n;++k) {\n            auto\
    \ x=idx.solve(k);\n            assert(bool(x)==bool(best[k]));\n            if(!x)\
    \ continue;\n            if(minimum<0) minimum=k;\n            replay(*x,k);\n\
    \        }\n        assert(minimum>=0);\n        replay(*idx.solve(),minimum);\n\
    \    }\n    constexpr I large=std::numeric_limits<I>::max()/16;\n    const std::vector<CostedDAGArc>\
    \ edge{ {0,1,-large} };\n    const WeightedDAGPathCover x(2,edge);\n    assert(x.solve(1)->cost==-large\
    \ && x.solve(2)->cost==0);\n    const std::vector<CostedDAGArc> cycle{ {0,1,0},\
    \ {1,0,0} };\n    try { (void)WeightedDAGPathCover(2,cycle);assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/graph/WeightedDAGPathCover.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/daily_weighted_dag_path_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_dag_path_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_dag_path_cover.cpp
- /library/tests/daily_weighted_dag_path_cover.cpp.html
title: tests/daily_weighted_dag_path_cover.cpp
---
