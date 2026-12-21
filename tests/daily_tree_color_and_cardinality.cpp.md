---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/NearestTreeColor.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u8272\u3078\u306E\u6700\u8FD1\u508D (NearestTreeColor)"
  - icon: ':warning:'
    path: daily/tree/TreeCardinalityCut.hpp
    title: "\u68EE\u4E0A\u306E\u500B\u6570\u5236\u7D04\u4ED8\u304D\u4E8C\u5206\u5272\
      \ (TreeCardinalityCut)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/NearestTreeColor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestTreeColor.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/tree/NearestTreeColor.hpp\"\
    \n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#line 14 \"daily/tree/NearestTreeColor.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct NearestTreeColorMatch { int vertex,distance; };\n\ntemplate<std::totally_ordered\
    \ Color=int>\nclass NearestTreeColor {\n    struct Record { Color color; int distance,vertex;\
    \ };\n    CentroidDecomposition centroid_;\n    std::vector<std::vector<Record>>\
    \ records_;\n\n    static int checked_size(std::size_t n) {\n        if(n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"nearest tree color size\");\n        return\
    \ static_cast<int>(n);\n    }\n    void check(int v) const {\n        if(v<0 ||\
    \ static_cast<std::size_t>(v)>=records_.size())\n            throw std::out_of_range(\"\
    nearest tree color vertex\");\n    }\n\npublic:\n    NearestTreeColor(std::span<const\
    \ Color> colors,std::span<const std::pair<int,int>> edges)\n        :centroid_(checked_size(colors.size()),edges,true),records_(colors.size())\
    \ {\n        for(int v=0;v<static_cast<int>(colors.size());++v)\n            for(int\
    \ c=v;c>=0;c=centroid_.parent[c])\n                records_[c].push_back({colors[v],centroid_.dist[v][centroid_.level[c]],v});\n\
    \        for(auto& row:records_) {\n            std::sort(row.begin(),row.end(),[](const\
    \ Record& a,const Record& b) {\n                if(a.color!=b.color) return a.color<b.color;\n\
    \                return std::pair{a.distance,a.vertex}<std::pair{b.distance,b.vertex};\n\
    \            });\n            std::size_t out=0;\n            for(std::size_t\
    \ i=0;i<row.size();) {\n                std::size_t end=i+1;\n               \
    \ while(end<row.size() && row[end].color==row[i].color) ++end;\n             \
    \   const std::size_t keep_end=std::min(end,i+2);\n                for(;i<keep_end;++i,++out)\
    \ if(i!=out) row[out]=std::move(row[i]);\n                i=end;\n           \
    \ }\n            row.erase(row.begin()+out,row.end());\n        }\n    }\n\n \
    \   std::optional<NearestTreeColorMatch> nearest(int v,const Color& color,\n \
    \                                               std::optional<int> excluded=std::nullopt)\
    \ const {\n        check(v);\n        if(excluded) check(*excluded);\n       \
    \ std::pair<std::int64_t,int> best{std::numeric_limits<std::int64_t>::max(),-1};\n\
    \        for(int c=v;c>=0;c=centroid_.parent[c]) {\n            const auto& row=records_[c];\n\
    \            auto it=std::lower_bound(row.begin(),row.end(),color,\n         \
    \                           [](const Record& a,const Color& b){return a.color<b;});\n\
    \            if(it!=row.end() && it->color==color && excluded && it->vertex==*excluded)\
    \ ++it;\n            if(it==row.end() || it->color!=color) continue;\n       \
    \     const std::int64_t d=std::int64_t(it->distance)+centroid_.dist[v][centroid_.level[c]];\n\
    \            best=std::min(best,std::pair{d,it->vertex});\n        }\n       \
    \ if(best.second<0) return std::nullopt;\n        return NearestTreeColorMatch{best.second,static_cast<int>(best.first)};\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreeCardinalityCut.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeCardinalityCut.hpp.html\n\
    #line 4 \"daily/tree/TreeCardinalityCut.hpp\"\n#include <array>\n#line 13 \"daily/tree/TreeCardinalityCut.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeCutEdge { int u,v; std::int64_t weight;\
    \ };\nenum class TreeCutObjective { Minimize, Maximize };\nstruct TreeCardinalityCut\
    \ {\n    std::int64_t weight;\n    std::vector<int> selected;\n    std::vector<std::size_t>\
    \ crossing_edges;\n};\n\ninline TreeCardinalityCut tree_cardinality_cut(int n,std::span<const\
    \ TreeCutEdge> edges,\n    int count,TreeCutObjective objective=TreeCutObjective::Minimize)\
    \ {\n    using I=std::int64_t;\n    using Id=std::size_t;\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    if(n<0 || n==std::numeric_limits<int>::max() || count<0 || count>n)\n   \
    \     throw std::invalid_argument(\"invalid cardinality cut size\");\n    const\
    \ bool invert=count>n-count;\n    const Id cap=static_cast<Id>(invert?n-count:count),missing=edges.size();\n\
    \    const int root=n;\n    std::vector<std::vector<Id>> g(n);\n    I magnitude=0;\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cardinality\
    \ cut edge\");\n        if(w< -max) throw std::overflow_error(\"cardinality cut\
    \ weight magnitude\");\n        const I a=w<0?-w:w;\n        if(a>max-magnitude)\
    \ throw std::overflow_error(\"cardinality cut weight magnitude\");\n        magnitude+=a;\n\
    \        g[u].push_back(i);g[v].push_back(i);\n    }\n    std::vector<std::vector<int>>\
    \ children(n+1);\n    std::vector<Id> incoming(n,missing);\n    std::vector<bool>\
    \ seen(n);\n    std::vector<int> order{root};\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        children[root].push_back(s);seen[s]=true;\n        const Id start=order.size();order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(Id id:g[u]) if(id!=incoming[u]) {\n                const auto\
    \ [a,b,w]=edges[id];(void)w;\n                const int v=a==u?b:a;\n        \
    \        if(seen[v]) throw std::invalid_argument(\"cardinality cut requires a\
    \ forest\");\n                seen[v]=true;incoming[v]=id;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n    struct Choice {Id child_count;int child_color;};\n\
    \    using State=std::array<std::optional<I>,2>;\n    std::vector<std::vector<State>>\
    \ dp(n+1);\n    std::vector<std::vector<std::array<Choice,2>>> choices(n);\n \
    \   for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        auto& current=dp[u];\n        current.resize(u!=root && cap>0?2:1);\n\
    \        current[0][0]=0;\n        if(current.size()==2) current[1][1]=0;\n  \
    \      for(int v:children[u]) {\n            const I w=incoming[v]==missing?0:edges[incoming[v]].weight;\n\
    \            const auto& child=dp[v];\n            const Id width=std::min(cap+1,current.size()+child.size()-1);\n\
    \            std::vector<State> next(width);\n            choices[v].resize(width);\n\
    \            for(Id a=0;a<current.size();++a) for(Id b=0;b<child.size() && a+b<width;++b)\n\
    \                for(int color=0;color<2;++color) if(current[a][color])\n    \
    \                for(int vc=0;vc<2;++vc) if(child[b][vc]) {\n                \
    \        const I candidate=*current[a][color]+*child[b][vc]+(color==vc?0:w);\n\
    \                        auto& value=next[a+b][color];\n                     \
    \   if(!value || (objective==TreeCutObjective::Minimize?candidate<*value:candidate>*value))\
    \ {\n                            value=candidate; choices[v][a+b][color]={b,vc};\n\
    \                        }\n                    }\n            current.swap(next);\n\
    \        }\n    }\n    std::vector<Id> size(n+1);size[root]=cap;\n    std::vector<int>\
    \ color(n+1);\n    for(int u:order) {\n        Id s=size[u];\n        for(auto\
    \ it=children[u].rbegin();it!=children[u].rend();++it) {\n            const int\
    \ v=*it;\n            const auto [a,b]=choices[v][s][color[u]];\n            size[v]=a;color[v]=b;s-=a;\n\
    \        }\n    }\n    TreeCardinalityCut out{*dp[root][cap][0],{},{}};\n    for(int\
    \ v=0;v<n;++v) if(bool(color[v])!=invert) out.selected.push_back(v);\n    for(Id\
    \ i=0;i<edges.size();++i) if(color[edges[i].u]!=color[edges[i].v]) out.crossing_edges.push_back(i);\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 4 \"tests/daily_tree_color_and_cardinality.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 9 \"tests/daily_tree_color_and_cardinality.cpp\"\
    \n#include <random>\n#include <string>\n#line 13 \"tests/daily_tree_color_and_cardinality.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(526313);\n\
    \    auto draw=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int\
    \ it=0;it<1800;++it) {\n        const int n=draw(13);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<TreeCutEdge> weighted;\n        std::vector<std::vector<int>>\
    \ g(n);\n        std::vector<int> colors(n);\n        for(int i=0;i<n;++i) {\n\
    \            colors[i]=draw(8)-3;\n            if(i && draw(5)) {\n          \
    \      const int p=draw(i);\n                edges.emplace_back(i,p);\n      \
    \          weighted.push_back({i,p,draw(29)-14});\n                g[i].push_back(p);g[p].push_back(i);\n\
    \            }\n        }\n        NearestTreeColor<> nearest(colors,edges);\n\
    \        for(int u=0;u<n;++u) {\n            std::vector<int> dist(n,-1),q{u};\n\
    \            dist[u]=0;\n            for(std::size_t i=0;i<q.size();++i) for(int\
    \ v:g[q[i]]) if(dist[v]<0) {\n                dist[v]=dist[q[i]]+1;q.push_back(v);\n\
    \            }\n            for(int c=-4;c<6;++c) for(int excluded=-1;excluded<n;++excluded)\
    \ {\n                std::optional<std::pair<int,int>> best;\n               \
    \ for(int v=0;v<n;++v) if(v!=excluded && dist[v]>=0 && colors[v]==c) {\n     \
    \               const auto opt=std::pair{dist[v],v};\n                    if(!best\
    \ || opt<*best) best=opt;\n                }\n                auto got=nearest.nearest(u,c,excluded>=0?std::optional<int>{excluded}:std::nullopt);\n\
    \                assert(bool(got)==bool(best));\n                if(got) assert(got->vertex==best->second\
    \ && got->distance==best->first);\n            }\n        }\n        const int\
    \ count=draw(n+1);\n        const auto cost=[&](unsigned mask) {\n           \
    \ std::int64_t total=0;\n            for(auto [u,v,w]:weighted) if((mask>>u&1U)!=(mask>>v&1U))\
    \ total+=w;\n            return total;\n        };\n        std::int64_t lo=1000,hi=-1000;\n\
    \        for(unsigned mask=0;mask<(1U<<n);++mask) if(std::popcount(mask)==count)\
    \ {\n            lo=std::min(lo,cost(mask));hi=std::max(hi,cost(mask));\n    \
    \    }\n        for(auto obj:{TreeCutObjective::Minimize,TreeCutObjective::Maximize})\
    \ {\n            const auto x=tree_cardinality_cut(n,weighted,count,obj);\n  \
    \          unsigned mask=0;\n            for(int v:x.selected) { assert(!(mask>>v&1U));mask|=1U<<v;\
    \ }\n            assert(std::popcount(mask)==count && cost(mask)==x.weight &&\
    \ x.weight==(obj==TreeCutObjective::Minimize?lo:hi));\n            std::vector<std::size_t>\
    \ crossing;\n            for(std::size_t i=0;i<weighted.size();++i) {\n      \
    \          auto [u,v,w]=weighted[i];(void)w;\n                if((mask>>u&1U)!=(mask>>v&1U))\
    \ crossing.push_back(i);\n            }\n            assert(crossing==x.crossing_edges);\n\
    \        }\n    }\n    const std::vector<std::string> color_names{\"blue\",\"\
    red\",\"red\",\"blue\"};\n    const std::vector<std::pair<int,int>> path{ {0,1},\
    \ {1,2}, {2,3} };\n    const NearestTreeColor<std::string> named(color_names,path);\n\
    \    assert(named.nearest(0,\"red\",1)->vertex==2);\n    constexpr auto large=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<TreeCutEdge> extreme{ {0,1,-large} };\n    assert(tree_cardinality_cut(2,extreme,1).weight==-large);\n\
    \    assert(tree_cardinality_cut(2,extreme,0).crossing_edges.empty());\n    std::vector<std::pair<int,int>>\
    \ deep;\n    std::vector<int> all(120000);\n    for(int v=1;v<static_cast<int>(all.size());++v)\
    \ deep.emplace_back(v-1,v);\n    all.back()=1;\n    const NearestTreeColor<> chain(all,deep);\n\
    \    assert(chain.nearest(0,1)->distance==119999);\n    assert(!chain.nearest(0,1,119999));\n\
    }\n"
  code: "#include \"../daily/tree/NearestTreeColor.hpp\"\n#include \"../daily/tree/TreeCardinalityCut.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <string>\n\
    #include <utility>\n#include <vector>\nusing namespace eez::daily;\n\nint main()\
    \ {\n    std::mt19937 gen(526313);\n    auto draw=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<1800;++it) {\n        const int n=draw(13);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<TreeCutEdge> weighted;\n        std::vector<std::vector<int>>\
    \ g(n);\n        std::vector<int> colors(n);\n        for(int i=0;i<n;++i) {\n\
    \            colors[i]=draw(8)-3;\n            if(i && draw(5)) {\n          \
    \      const int p=draw(i);\n                edges.emplace_back(i,p);\n      \
    \          weighted.push_back({i,p,draw(29)-14});\n                g[i].push_back(p);g[p].push_back(i);\n\
    \            }\n        }\n        NearestTreeColor<> nearest(colors,edges);\n\
    \        for(int u=0;u<n;++u) {\n            std::vector<int> dist(n,-1),q{u};\n\
    \            dist[u]=0;\n            for(std::size_t i=0;i<q.size();++i) for(int\
    \ v:g[q[i]]) if(dist[v]<0) {\n                dist[v]=dist[q[i]]+1;q.push_back(v);\n\
    \            }\n            for(int c=-4;c<6;++c) for(int excluded=-1;excluded<n;++excluded)\
    \ {\n                std::optional<std::pair<int,int>> best;\n               \
    \ for(int v=0;v<n;++v) if(v!=excluded && dist[v]>=0 && colors[v]==c) {\n     \
    \               const auto opt=std::pair{dist[v],v};\n                    if(!best\
    \ || opt<*best) best=opt;\n                }\n                auto got=nearest.nearest(u,c,excluded>=0?std::optional<int>{excluded}:std::nullopt);\n\
    \                assert(bool(got)==bool(best));\n                if(got) assert(got->vertex==best->second\
    \ && got->distance==best->first);\n            }\n        }\n        const int\
    \ count=draw(n+1);\n        const auto cost=[&](unsigned mask) {\n           \
    \ std::int64_t total=0;\n            for(auto [u,v,w]:weighted) if((mask>>u&1U)!=(mask>>v&1U))\
    \ total+=w;\n            return total;\n        };\n        std::int64_t lo=1000,hi=-1000;\n\
    \        for(unsigned mask=0;mask<(1U<<n);++mask) if(std::popcount(mask)==count)\
    \ {\n            lo=std::min(lo,cost(mask));hi=std::max(hi,cost(mask));\n    \
    \    }\n        for(auto obj:{TreeCutObjective::Minimize,TreeCutObjective::Maximize})\
    \ {\n            const auto x=tree_cardinality_cut(n,weighted,count,obj);\n  \
    \          unsigned mask=0;\n            for(int v:x.selected) { assert(!(mask>>v&1U));mask|=1U<<v;\
    \ }\n            assert(std::popcount(mask)==count && cost(mask)==x.weight &&\
    \ x.weight==(obj==TreeCutObjective::Minimize?lo:hi));\n            std::vector<std::size_t>\
    \ crossing;\n            for(std::size_t i=0;i<weighted.size();++i) {\n      \
    \          auto [u,v,w]=weighted[i];(void)w;\n                if((mask>>u&1U)!=(mask>>v&1U))\
    \ crossing.push_back(i);\n            }\n            assert(crossing==x.crossing_edges);\n\
    \        }\n    }\n    const std::vector<std::string> color_names{\"blue\",\"\
    red\",\"red\",\"blue\"};\n    const std::vector<std::pair<int,int>> path{ {0,1},\
    \ {1,2}, {2,3} };\n    const NearestTreeColor<std::string> named(color_names,path);\n\
    \    assert(named.nearest(0,\"red\",1)->vertex==2);\n    constexpr auto large=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<TreeCutEdge> extreme{ {0,1,-large} };\n    assert(tree_cardinality_cut(2,extreme,1).weight==-large);\n\
    \    assert(tree_cardinality_cut(2,extreme,0).crossing_edges.empty());\n    std::vector<std::pair<int,int>>\
    \ deep;\n    std::vector<int> all(120000);\n    for(int v=1;v<static_cast<int>(all.size());++v)\
    \ deep.emplace_back(v-1,v);\n    all.back()=1;\n    const NearestTreeColor<> chain(all,deep);\n\
    \    assert(chain.nearest(0,1)->distance==119999);\n    assert(!chain.nearest(0,1,119999));\n\
    }\n"
  dependsOn:
  - daily/tree/NearestTreeColor.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/tree/TreeCardinalityCut.hpp
  isVerificationFile: false
  path: tests/daily_tree_color_and_cardinality.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_color_and_cardinality.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_color_and_cardinality.cpp
- /library/tests/daily_tree_color_and_cardinality.cpp.html
title: tests/daily_tree_color_and_cardinality.cpp
---
