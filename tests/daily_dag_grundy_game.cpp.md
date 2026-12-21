---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DAGGrundyGame.hpp
    title: "DAG \u4E0A\u306E Grundy \u6570\u3068\u5FC5\u52DD\u624B (DAGGrundyGame)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DAGGrundyGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGGrundyGame.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DAGGrundyGame.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#line\
    \ 10 \"daily/graph/DAGGrundyGame.hpp\"\n\nnamespace eez::daily {\nstruct GrundyTransition\
    \ { int to; std::size_t edge; };\nstruct GrundyWinningMove { std::size_t token;\
    \ int from,to; std::size_t edge; };\n\nclass DAGGrundyGame {\n    using Id=std::size_t;\n\
    \    std::vector<unsigned> value_;\n    std::vector<std::vector<GrundyTransition>>\
    \ lower_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<Id>(v)>=value_.size())\
    \ throw std::out_of_range(\"Grundy position\");\n    }\n\npublic:\n    DAGGrundyGame(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if(n<0) throw std::invalid_argument(\"\
    negative Grundy graph size\");\n        value_.resize(n);lower_.resize(n);\n \
    \       std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<Id>>\
    \ outgoing(n);\n        for(Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i];check(u);check(v);\n\
    \            g[u].push_back(v);outgoing[u].push_back(i);\n        }\n        const\
    \ auto topo=topological_sort(g);\n        if(!topo.acyclic()) throw std::invalid_argument(\"\
    Grundy game requires a DAG\");\n        std::vector<int> stamp(n,-1);\n      \
    \  std::vector<GrundyTransition> witness(n);\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            for(Id e:outgoing[u]) {\n     \
    \           const int v=edges[e].second;\n                const unsigned d=value_[v];\n\
    \                if(stamp[d]!=u) {stamp[d]=u;witness[d]={v,e};}\n            }\n\
    \            unsigned d=0;\n            while(stamp[d]==u) {lower_[u].push_back(witness[d]);++d;}\n\
    \            value_[u]=d;\n        }\n    }\n\n    unsigned grundy(int v) const\
    \ {check(v);return value_[v];}\n    const std::vector<unsigned>& values() const\
    \ {return value_;}\n\n    // Every strictly lower nimber is reachable in one move\
    \ by the mex property.\n    std::optional<GrundyTransition> reducing_move(int\
    \ v,unsigned target) const {\n        if(target>=grundy(v)) return std::nullopt;\n\
    \        return lower_[v][target];\n    }\n\n    unsigned nim_sum(std::span<const\
    \ int> tokens) const {\n        unsigned result=0;\n        for(int v:tokens)\
    \ result^=grundy(v);\n        return result;\n    }\n\n    std::optional<GrundyWinningMove>\
    \ winning_move(std::span<const int> tokens) const {\n        const unsigned sum=nim_sum(tokens);\n\
    \        if(!sum) return std::nullopt;\n        for(Id i=0;i<tokens.size();++i)\
    \ {\n            const int u=tokens[i];\n            const unsigned target=value_[u]^sum;\n\
    \            if(target<value_[u]) {\n                const auto [v,e]=lower_[u][target];\n\
    \                return GrundyWinningMove{i,u,v,e};\n            }\n        }\n\
    \        throw std::logic_error(\"nonzero nim sum has no reduction\");\n    }\n\
    };\n}  // namespace eez::daily\n#line 3 \"tests/daily_dag_grundy_game.cpp\"\n\
    #include <cassert>\n#line 5 \"tests/daily_dag_grundy_game.cpp\"\n#include <numeric>\n\
    #include <random>\n#include <set>\n#line 11 \"tests/daily_dag_grundy_game.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(603611);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<2700;++it)\
    \ {\n        const int n=1+r(12);\n        std::vector<int> order(n);\n      \
    \  std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<std::pair<int,int>> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(r(4)==0) {\n \
    \           const auto u=order[i],v=order[j];\n            edges.emplace_back(u,v);g[u].push_back(v);\n\
    \            if(r(3)==0) edges.emplace_back(u,v);\n        }\n        const DAGGrundyGame\
    \ dag(n,edges);\n        std::vector<int> gnum(n,-1);\n        auto mex=[&](auto\
    \ self,int u)->int {\n            if(gnum[u]>=0) return gnum[u];\n           \
    \ std::set<int> seen;\n            for(int v:g[u]) seen.insert(self(self,v));\n\
    \            int ans=0;\n            while(seen.contains(ans)) ++ans;\n      \
    \      return gnum[u]=ans;\n        };\n        for(int v=0;v<n;++v) {\n     \
    \       assert(dag.grundy(v)==static_cast<unsigned>(mex(mex,v)));\n          \
    \  for(unsigned x=0;x<dag.grundy(v);++x) {\n                const auto move=dag.reducing_move(v,x);\n\
    \                assert(move && dag.grundy(move->to)==x);\n                assert((edges.at(move->edge)==std::pair{v,move->to}));\n\
    \            }\n            assert(!dag.reducing_move(v,dag.grundy(v)));\n   \
    \     }\n        for(int k=0;k<=3;++k) {\n            int capacity=1;\n      \
    \      for(int z=0;z<k;++z) capacity*=n;\n            std::vector<signed char>\
    \ memo(capacity,-1);\n            auto product=[&](auto self,std::vector<int>&\
    \ positions)->bool {\n                int id=0;\n                for(int u:positions)\
    \ id=id*n+u;\n                if(memo[id]>=0) return memo[id]!=0;\n          \
    \      for(int& u:positions) {\n                    const int old=u;\n       \
    \             for(int v:g[old]) {\n                        u=v;\n            \
    \            const bool win=!self(self,positions);\n                        u=old;\n\
    \                        if(win) {memo[id]=1;return true;}\n                 \
    \   }\n                }\n                memo[id]=0;return false;\n         \
    \   };\n            for(int q=0;q<8;++q) {\n                std::vector<int> tokens(k);\n\
    \                for(int& u:tokens) u=r(n);\n                const bool actual=product(product,tokens);\n\
    \                const auto result=dag.winning_move(tokens);\n               \
    \ assert(actual==(dag.nim_sum(tokens)!=0) && actual==bool(result));\n        \
    \        if(result) {\n                    auto [token,u,v,e]=*result;\n     \
    \               assert(tokens.at(token)==u && (edges.at(e)==std::pair{u,v}));\n\
    \                    tokens[token]=v;\n                    assert(!product(product,tokens));\n\
    \                }\n            }\n        }\n    }\n    const std::vector<std::pair<int,int>>\
    \ loop{ {0,0} },cycle{ {0,1}, {1,2}, {2,0} };\n    try { (void)DAGGrundyGame(1,loop);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    try { (void)DAGGrundyGame(3,cycle);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    constexpr int n=180000;\n\
    \    std::vector<std::pair<int,int>> chain;\n    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n\
    \    const DAGGrundyGame game(n,chain);\n    assert(game.grundy(0)==1U && game.grundy(n-1)==0U);\n\
    \    assert(game.winning_move(std::vector<int>{0,n-1})->edge==0);\n    std::vector<std::pair<int,int>>\
    \ staircase;\n    for(int i=1;i<270;++i) for(int j=0;j<i;++j) staircase.emplace_back(i,j);\n\
    \    assert(DAGGrundyGame(270,staircase).grundy(269)==269U);\n}\n"
  code: "#include \"../daily/graph/DAGGrundyGame.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\n#include <stdexcept>\n#include <utility>\n#include <vector>\nusing namespace\
    \ eez::daily;\n\nint main() {\n    std::mt19937 gen(603611);\n    auto r=[&](unsigned\
    \ n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<2700;++it) {\n \
    \       const int n=1+r(12);\n        std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),gen);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<std::vector<int>> g(n);\n        for(int i=0;i<n;++i)\
    \ for(int j=i+1;j<n;++j) if(r(4)==0) {\n            const auto u=order[i],v=order[j];\n\
    \            edges.emplace_back(u,v);g[u].push_back(v);\n            if(r(3)==0)\
    \ edges.emplace_back(u,v);\n        }\n        const DAGGrundyGame dag(n,edges);\n\
    \        std::vector<int> gnum(n,-1);\n        auto mex=[&](auto self,int u)->int\
    \ {\n            if(gnum[u]>=0) return gnum[u];\n            std::set<int> seen;\n\
    \            for(int v:g[u]) seen.insert(self(self,v));\n            int ans=0;\n\
    \            while(seen.contains(ans)) ++ans;\n            return gnum[u]=ans;\n\
    \        };\n        for(int v=0;v<n;++v) {\n            assert(dag.grundy(v)==static_cast<unsigned>(mex(mex,v)));\n\
    \            for(unsigned x=0;x<dag.grundy(v);++x) {\n                const auto\
    \ move=dag.reducing_move(v,x);\n                assert(move && dag.grundy(move->to)==x);\n\
    \                assert((edges.at(move->edge)==std::pair{v,move->to}));\n    \
    \        }\n            assert(!dag.reducing_move(v,dag.grundy(v)));\n       \
    \ }\n        for(int k=0;k<=3;++k) {\n            int capacity=1;\n          \
    \  for(int z=0;z<k;++z) capacity*=n;\n            std::vector<signed char> memo(capacity,-1);\n\
    \            auto product=[&](auto self,std::vector<int>& positions)->bool {\n\
    \                int id=0;\n                for(int u:positions) id=id*n+u;\n\
    \                if(memo[id]>=0) return memo[id]!=0;\n                for(int&\
    \ u:positions) {\n                    const int old=u;\n                    for(int\
    \ v:g[old]) {\n                        u=v;\n                        const bool\
    \ win=!self(self,positions);\n                        u=old;\n               \
    \         if(win) {memo[id]=1;return true;}\n                    }\n         \
    \       }\n                memo[id]=0;return false;\n            };\n        \
    \    for(int q=0;q<8;++q) {\n                std::vector<int> tokens(k);\n   \
    \             for(int& u:tokens) u=r(n);\n                const bool actual=product(product,tokens);\n\
    \                const auto result=dag.winning_move(tokens);\n               \
    \ assert(actual==(dag.nim_sum(tokens)!=0) && actual==bool(result));\n        \
    \        if(result) {\n                    auto [token,u,v,e]=*result;\n     \
    \               assert(tokens.at(token)==u && (edges.at(e)==std::pair{u,v}));\n\
    \                    tokens[token]=v;\n                    assert(!product(product,tokens));\n\
    \                }\n            }\n        }\n    }\n    const std::vector<std::pair<int,int>>\
    \ loop{ {0,0} },cycle{ {0,1}, {1,2}, {2,0} };\n    try { (void)DAGGrundyGame(1,loop);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    try { (void)DAGGrundyGame(3,cycle);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    constexpr int n=180000;\n\
    \    std::vector<std::pair<int,int>> chain;\n    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n\
    \    const DAGGrundyGame game(n,chain);\n    assert(game.grundy(0)==1U && game.grundy(n-1)==0U);\n\
    \    assert(game.winning_move(std::vector<int>{0,n-1})->edge==0);\n    std::vector<std::pair<int,int>>\
    \ staircase;\n    for(int i=1;i<270;++i) for(int j=0;j<i;++j) staircase.emplace_back(i,j);\n\
    \    assert(DAGGrundyGame(270,staircase).grundy(269)==269U);\n}\n"
  dependsOn:
  - daily/graph/DAGGrundyGame.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/daily_dag_grundy_game.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dag_grundy_game.cpp
layout: document
redirect_from:
- /library/tests/daily_dag_grundy_game.cpp
- /library/tests/daily_dag_grundy_game.cpp.html
title: tests/daily_dag_grundy_game.cpp
---
