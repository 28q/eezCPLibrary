---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllRootedDepotSubtreeCentroids.hpp
    title: "\u5404\u90E8\u5206\u6728\u3092\u4E00\u70B9\u9664\u53BB\u3067\u534A\u5206\
      \u4EE5\u4E0B\u306B\u5206\u3051\u308B\u91CD\u5FC3"
  - icon: ':warning:'
    path: daily/algorithm/DisjointWholeDepotSubtrees.hpp
    title: "\u4E92\u3044\u306B\u7D20\u306A\u4E8C\u3064\u306E\u5B8C\u5168\u306A\u62C5\
      \u5F53\u90E8\u5206\u6728\u306E\u6700\u5927\u91CD\u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/MutuallyReachableDepotInstallations.hpp
    title: "\u76F8\u4E92\u5230\u9054\u3067\u304D\u308B\u99C5\u3092\u8986\u3046\u6700\
      \u5C0F\u8CBB\u7528\u306E\u62E0\u70B9\u914D\u7F6E\u3068\u5834\u5408\u306E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OneWayRingOrientationCost.hpp
    title: "\u5186\u74B0\u9053\u8DEF\u3092\u5F37\u9023\u7D50\u306B\u305D\u308D\u3048\
      \u308B\u6700\u5C11\u5411\u304D\u5909\u66F4\u8CBB"
  - icon: ':warning:'
    path: daily/algorithm/SharedRouteMaskShortestCycle.hpp
    title: "\u5229\u7528\u8DEF\u7DDA\u30DE\u30B9\u30AF\u304C\u5171\u6709\u3059\u308B\
      \u99C5\u7DB2\u306E\u6700\u77ED\u9589\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SingleCompanyConnectivityCounts.hpp
    title: "\u4E8C\u99C5\u9593\u3092\u4E00\u793E\u306E\u9053\u8DEF\u3060\u3051\u3067\
      \u7D50\u3079\u308B\u4F1A\u793E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleRootSuccessorRepairs.hpp
    title: "\u5404\u99C5\u306E\u5F8C\u7D9A\u3092\u6700\u5C11\u500B\u5909\u66F4\u3057\
      \u3066\u540C\u3058\u81EA\u30EB\u30FC\u30D7\u6839\u306B\u96C6\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StationRetirementDistanceTotals.hpp
    title: "\u99C5\u3092\u9806\u306B\u9589\u9396\u3057\u305F\u969B\u306E\u5168\u99C5\
      \u5BFE\u6700\u77ED\u8DDD\u96E2\u306E\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/SubtreeDepthStationPalindrome.hpp
    title: "\u90E8\u5206\u6728\u306E\u6307\u5B9A\u6DF1\u5EA6\u306B\u3042\u308B\u99C5\
      \u30E9\u30D9\u30EB\u3092\u56DE\u6587\u306B\u4E26\u3079\u3089\u308C\u308B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/TwoHopRootShortcutCoverage.hpp
    title: "\u5168\u99C5\u3092\u672C\u90E8\u304B\u3089\u4E8C\u8FBA\u4EE5\u5185\u306B\
      \u3059\u308B\u6700\u5C11\u8FFD\u52A0\u8DEF\u7DDA"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OneWayRingOrientationCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayRingOrientationCost.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneWayRingOrientationCost.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct OneWayRingOrientationCost\
    \ {\n    struct Road{int from,to;std::uint32_t cost;};struct Plan{std::uint64_t\
    \ cost=0;std::vector<int> reverse;};\n    static Plan minimum(int n,std::span<const\
    \ Road> roads){\n        using transport_detail::check;check(n>=3&&roads.size()==std::size_t(n));std::vector<std::array<int,2>>\
    \ adj(n);std::vector<int>deg(n);\n        for(int i=0;i<n;++i){auto e=roads[i];check(0<=e.from&&e.from<n&&0<=e.to&&e.to<n&&e.from!=e.to);for(int\
    \ x:{e.from,e.to}){check(deg[x]<2);adj[x][deg[x]++]=i;}}\n        for(int d:deg)check(d==2);\n\
    \        int u=0,prev=-1;Plan a,b;for(int i=0;i<n;++i){check(i==0||u!=0);int id=adj[u][0]==prev?adj[u][1]:adj[u][0];auto\
    \ e=roads[id];Plan& bad=e.from==u?b:a;\n            bad.cost+=e.cost;bad.reverse.push_back(id);u=e.from==u?e.to:e.from;prev=id;}\n\
    \        check(u==0);return a.cost<=b.cost?a:b;\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/StationRetirementDistanceTotals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationRetirementDistanceTotals.hpp.html\n\
    #line 4 \"daily/algorithm/StationRetirementDistanceTotals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StationRetirementDistanceTotals {\n    using U=std::uint64_t;\n  \
    \  static std::vector<U> totals(const std::vector<std::vector<std::uint32_t>>&cost,std::span<const\
    \ int> retire){\n        using namespace transport_detail;int n=size(cost.size());check(retire.size()==cost.size());auto\
    \ d=cost;\n        for(int i=0;i<n;++i)check(d[i].size()==cost.size()&&d[i][i]==0);\n\
    \        std::vector<int> live;std::vector<bool> seen(n);std::vector<U>a(n);\n\
    \        for(int k=n;k-->0;){int v=retire[k];check(0<=v&&v<n&&!seen[v]);seen[v]=true;live.push_back(v);\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j){U path=U(d[i][v])+d[v][j];if(path<d[i][j])d[i][j]=std::uint32_t(path);}\n\
    \            for(int i:live)for(int j:live)a[k]=add(a[k],d[i][j]);}\n        return\
    \ a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MutuallyReachableDepotInstallations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyReachableDepotInstallations.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 4 \"daily/graph/StronglyConnectedComponents.hpp\"\n#include <cstddef>\n\
    #include <utility>\n#line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\n\
    namespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/MutuallyReachableDepotInstallations.hpp\"\
    \n\nnamespace eez::daily {\nstruct MutuallyReachableDepotInstallations {\n   \
    \ using Arc=std::pair<int,int>;struct Result{int depots;std::uint64_t total;int\
    \ ways;};\n    static Result minimum(std::span<const std::uint32_t> cost,std::span<const\
    \ Arc> arcs,int mod=1000000007){\n        using namespace transport_detail;int\
    \ n=size(cost.size());check(mod>0);std::vector<std::vector<int>>g(n);\n      \
    \  for(auto[u,v]:arcs){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}auto c=scc_ids(g);std::vector<std::uint32_t>\
    \ price(c.count,UINT32_MAX);std::vector<int>cnt(c.count);\n        for(int i=0;i<n;++i){int\
    \ j=c.id[i];if(cost[i]<price[j]){cnt[j]=0;price[j]=cost[i];}if(cost[i]==price[j])++cnt[j];}\n\
    \        Result a{c.count,0,1%mod};for(int i=0;i<c.count;++i){a.total+=price[i];a.ways=int((std::int64_t(a.ways)*cnt[i])%mod);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCompanyConnectivityCounts.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\
    \n#include <cmath>\n#include <map>\n#line 8 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\
    \n\nnamespace eez::daily {\nstruct SingleCompanyConnectivityCounts {\n    using\
    \ Pair=std::pair<int,int>;struct Road{int a,b,company;};\n    static std::vector<int>\
    \ count(int n,std::span<const Road> roads,std::span<const Pair> query){\n    \
    \    using namespace transport_detail;check(n>=0);(void)size(roads.size());std::map<int,std::vector<Pair>>\
    \ groups;std::map<Pair,int> answers;\n        for(auto[u,v,c]:roads){check(0<=u&&u<n&&0<=v&&v<n);groups[c].emplace_back(u,v);}auto\
    \ key=[&](int u,int v){return Pair{std::min(u,v),std::max(u,v)};};\n        for(auto[u,v]:query){check(0<=u&&u<n&&0<=v&&v<n&&u!=v);answers.emplace(key(u,v),0);}\n\
    \        auto threshold=std::size_t(std::sqrt(double(roads.size())))+1;for(auto&[c,e]:groups){(void)c;std::vector<int>\
    \ vs;for(auto[u,v]:e){vs.push_back(u);vs.push_back(v);}\n            std::sort(vs.begin(),vs.end());vs.erase(std::unique(vs.begin(),vs.end()),vs.end());UnionFind\
    \ uf(size(vs.size()));\n            auto idx=[&](int u){auto it=std::lower_bound(vs.begin(),vs.end(),u);return\
    \ it!=vs.end()&&*it==u?int(it-vs.begin()):-1;};\n            for(auto[u,v]:e)uf.merge(idx(u),idx(v));\n\
    \            if(e.size()<=threshold){std::vector<std::vector<int>>members(vs.size());for(std::size_t\
    \ i=0;i<vs.size();++i)members[uf.leader(int(i))].push_back(vs[i]);\n         \
    \       for(auto&v:members)for(std::size_t i=0;i<v.size();++i)for(std::size_t\
    \ j=0;j<i;++j){auto it=answers.find({v[j],v[i]});if(it!=answers.end())++it->second;}}\n\
    \            else{for(auto&[p,a]:answers){int u=idx(p.first),v=idx(p.second);if(u>=0&&v>=0&&uf.same(u,v))++a;}}}\n\
    \        std::vector<int>r;for(auto[u,v]:query)r.push_back(answers.at(key(u,v)));\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SubtreeDepthStationPalindrome.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeDepthStationPalindrome.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/SubtreeDepthStationPalindrome.hpp\"\n#include\
    \ <bit>\n\nnamespace eez::daily {\nclass SubtreeDepthStationPalindrome {\n   \
    \ struct Level{std::vector<int> entry;std::vector<std::uint64_t> parity{0};};\n\
    \    std::vector<int> in_,out_;std::vector<Level> levels_;\npublic:\n    SubtreeDepthStationPalindrome(std::span<const\
    \ int> p,std::span<const int> label){\n        using namespace transport_detail;Tree\
    \ t(p);check(label.size()==p.size());Preorder po(t);in_=std::move(po.first);out_=std::move(po.past);\n\
    \        for(int v:po.at){check(0<=label[v]&&label[v]<64);auto d=std::size_t(t.depth[v]);if(d==levels_.size())levels_.emplace_back();auto&l=levels_[d];\n\
    \            l.entry.push_back(in_[v]);l.parity.push_back(l.parity.back()^(std::uint64_t(1)<<label[v]));}}\n\
    \    bool can(int u,int h)const{\n        transport_detail::check(0<=u&&std::size_t(u)<in_.size()&&h>=0);if(std::size_t(h)>=levels_.size())return\
    \ true;const auto&l=levels_[h];\n        auto at=[&](int x){return std::size_t(std::lower_bound(l.entry.begin(),l.entry.end(),x)-l.entry.begin());};\n\
    \        return std::popcount(l.parity[at(out_[u])]^l.parity[at(in_[u])])<=1;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AllRootedDepotSubtreeCentroids.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AllRootedDepotSubtreeCentroids.hpp.html\n\
    #line 5 \"daily/algorithm/AllRootedDepotSubtreeCentroids.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AllRootedDepotSubtreeCentroids {\n    static std::vector<int> centroids(std::span<const\
    \ int> p){\n        transport_detail::Tree t(p);std::vector<int>s(t.n,1),heavy(t.n,-1);for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v>=0){s[v]+=s[u];if(heavy[v]<0||s[heavy[v]]<s[u])heavy[v]=u;}}\n\
    \        std::vector<std::vector<int>> down{heavy};for(int j=1;j<int(std::bit_width(unsigned(t.n)));++j){std::vector<int>a(t.n,-1);const\
    \ auto&b=down.back();for(int v=0;v<t.n;++v)if(b[v]>=0)a[v]=b[b[v]];down.push_back(std::move(a));}\n\
    \        std::vector<int>a(t.n);for(int u=0;u<t.n;++u){int x=u;for(auto it=down.rbegin();it!=down.rend();++it){int\
    \ y=(*it)[x];if(y>=0&&s[y]>s[u]/2)x=y;}a[u]=x;}\n        return a;\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/SingleRootSuccessorRepairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRootSuccessorRepairs.hpp.html\n\
    #line 4 \"daily/algorithm/SingleRootSuccessorRepairs.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SingleRootSuccessorRepairs {\n    struct Plan{int root;std::vector<int>\
    \ next,changed;};\n    static Plan repair(std::span<const int> next){\n      \
    \  using namespace transport_detail;int n=size(next.size());check(n>0);Plan a{-1,{next.begin(),next.end()},{}};for(int\
    \ v:next)check(0<=v&&v<n);\n        std::vector<int> owner(n,-1),rep;for(int i=0;i<n;++i)if(owner[i]<0){int\
    \ v=i;while(owner[v]<0){owner[v]=i;v=next[v];}\n            if(owner[v]==i){rep.push_back(v);if(next[v]==v&&a.root<0)a.root=v;}}\n\
    \        if(a.root<0)a.root=rep.front();\n        for(int v:rep)if(a.next[v]!=a.root){a.next[v]=a.root;a.changed.push_back(v);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DisjointWholeDepotSubtrees.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointWholeDepotSubtrees.hpp.html\n\
    #line 4 \"daily/algorithm/DisjointWholeDepotSubtrees.hpp\"\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct DisjointWholeDepotSubtrees {\n    using I=std::int64_t;struct\
    \ Plan{I sum;int first,second;};\n    static std::optional<Plan> maximum(std::span<const\
    \ int> p,std::span<const std::int32_t> weight){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(p.size()==weight.size());std::vector<I>sum(weight.begin(),weight.end());std::vector<int>best(t.n);std::optional<Plan>ans;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,left=-1;for(int\
    \ c:t.child[v]){sum[v]+=sum[c];int u=best[c];\n                if(left>=0){I w=sum[left]+sum[u];if(!ans||w>ans->sum)ans=Plan{w,left,u};}if(left<0||sum[u]>sum[left])left=u;}\n\
    \            best[v]=left>=0&&sum[left]>sum[v]?left:v;}\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoHopRootShortcutCoverage.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopRootShortcutCoverage.hpp.html\n\
    #line 4 \"daily/algorithm/TwoHopRootShortcutCoverage.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoHopRootShortcutCoverage {\n    static std::vector<int> endpoints(std::span<const\
    \ int> p){\n        transport_detail::Tree t(p);std::vector<bool> covered(t.n);std::vector<int>a;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.depth[v]<=2||covered[v])continue;int\
    \ u=p[v];a.push_back(u);\n            covered[u]=covered[p[u]]=true;for(int w:t.child[u])covered[w]=true;}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SharedRouteMaskShortestCycle.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedRouteMaskShortestCycle.hpp.html\n\
    #line 7 \"daily/algorithm/SharedRouteMaskShortestCycle.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SharedRouteMaskShortestCycle {\n    static std::optional<int> length(std::span<const\
    \ std::uint64_t> masks){\n        std::array<int,64>cnt{};std::vector<std::uint64_t>a;for(auto\
    \ x:masks)if(x){for(auto bits=x;bits;bits&=bits-1)if(++cnt[std::countr_zero(bits)]>=3)return\
    \ 3;a.push_back(x);}\n        int n=int(a.size()),best=n+1;std::vector<std::vector<int>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(a[i]&a[j]){g[i].push_back(j);g[j].push_back(i);}\n\
    \        for(int s=0;s<n;++s){std::vector<int>d(n,-1),par(n,-1),q{s};d[s]=0;for(std::size_t\
    \ j=0;j<q.size();++j){int v=q[j];for(int u:g[v]){\n                    if(d[u]<0){d[u]=d[v]+1;par[u]=v;q.push_back(u);}else\
    \ if(par[v]!=u&&par[u]!=v)best=std::min(best,d[u]+d[v]+1);}}}\n        if(best>n)return\
    \ {};\n        return best;\n    }\n};\n} // namespace eez::daily\n#line 12 \"\
    tests/sequence_transport/batch2_34.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace std;using\
    \ namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;mt19937\
    \ rng(3401);int checks=0;int R(int n){return int(rng()%n);}void ck(bool b){assert(b);++checks;}\n\
    int reach(const G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return\
    \ seen;}\nvoid routes(){for(int t=0;t<1000;++t){int n=3+R(7);vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);vector<OneWayRingOrientationCost::Road>e;for(int\
    \ i=0;i<n;++i){int x=v[i],y=v[(i+1)%n];if(R(2))swap(x,y);e.push_back({x,y,unsigned(R(9))});}shuffle(e.begin(),e.end(),rng);\n\
    \        int best=INT32_MAX,all=(1<<n)-1;auto bill=[&](int mask){int cost=0;G\
    \ g(n);for(int i=0;i<n;++i){auto[x,y,w]=e[i];if(mask>>i&1){swap(x,y);cost+=w;}g[x].push_back(y);}for(int\
    \ i=0;i<n;++i)if(reach(g,i,all)!=all)return INT32_MAX;return cost;};for(int b=0;b<=all;++b)best=min(best,bill(b));\n\
    \        auto a=OneWayRingOrientationCost::minimum(n,e);int mask=0;for(int i:a.reverse)mask|=1<<i;ck(a.cost==unsigned(best)&&bill(mask)==best);}\n\
    \    for(int t=0;t<800;++t){int n=1+R(7);vector<vector<uint32_t>>w(n,vector<uint32_t>(n));for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)w[i][j]=i==j?0:1+R(29);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);auto\
    \ a=StationRetirementDistanceTotals::totals(w,p);\n        for(int k=0;k<n;++k){uint64_t\
    \ sum=0;for(int l=k;l<n;++l){vector<int>d(n,100000);d[p[l]]=0;for(int it=0;it<n;++it)for(int\
    \ i=k;i<n;++i)for(int j=k;j<n;++j)d[p[j]]=min(d[p[j]],d[p[i]]+int(w[p[i]][p[j]]));for(int\
    \ j=k;j<n;++j)sum+=d[p[j]];}ck(a[k]==sum);}}\n    for(int t=0;t<800;++t){int n=1+R(8),all=(1<<n)-1;G\
    \ g(n);vector<E>es;vector<uint32_t>w(n);for(int i=0;i<n;++i){w[i]=R(5);for(int\
    \ j=0;j<n;++j)if(R(4)==0){g[i].push_back(j);es.emplace_back(i,j);}}vector<int>r(n),c(n);for(int\
    \ i=0;i<n;++i)r[i]=reach(g,i,all);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if((r[i]>>j&1)&&(r[j]>>i&1))c[i]|=1<<j;\n\
    \        pair<int,int>best{INT32_MAX,0};int ways=0;for(int b=1;b<=all;++b){int\
    \ bits=0,money=0;for(int i=0;i<n;++i)if(b>>i&1){bits|=c[i];money+=w[i];}if(bits!=all)continue;pair\
    \ val{money,popcount(unsigned(b))};if(val<best){best=val;ways=0;}if(val==best)++ways;}\n\
    \        auto a=MutuallyReachableDepotInstallations::minimum(w,es,7);ck(a.total==unsigned(best.first)&&a.depots==best.second&&a.ways==ways%7);}\n\
    \    for(int t=0;t<1500;++t){int n=2+R(9),m=R(27);vector<SingleCompanyConnectivityCounts::Road>e;vector<G>g(6,G(n));for(int\
    \ i=0;i<m;++i){int u=R(n),v=R(n),c=R(6);e.push_back({u,v,c-3});g[c][u].push_back(v);g[c][v].push_back(u);}\n\
    \        vector<E>q;vector<int>a;for(int i=0;i<17;++i){int u=R(n),v=(u+1+R(n-1))%n;q.emplace_back(u,v);int\
    \ count=0;for(auto&h:g)count+=reach(h,u,(1<<n)-1)>>v&1;a.push_back(count);}ck(a==SingleCompanyConnectivityCounts::count(n,e,q));}\n\
    }\nbool single(const vector<int>&p){int n=int(p.size()),root=-1;for(int i=0;i<n;++i)if(p[i]==i){if(root>=0)return\
    \ false;root=i;}if(root<0)return false;for(int i=0;i<n;++i){int v=i;for(int j=0;j<n;++j)v=p[v];if(v!=root)return\
    \ false;}return true;}\nvoid repairs(){for(int t=0;t<400;++t){int n=1+R(5);vector<int>p(n),temp(n);for(int&i:p)i=R(n);int\
    \ best=n;auto dfs=[&](auto&&f,int i,int cost)->void{if(i==n){if(single(temp))best=min(best,cost);return;}for(int\
    \ j=0;j<n;++j)if(cost+(j!=p[i])<=best){temp[i]=j;f(f,i+1,cost+(j!=p[i]));}};dfs(dfs,0,0);auto\
    \ a=SingleRootSuccessorRepairs::repair(p);\n        vector<int>changes;for(int\
    \ i=0;i<n;++i)if(a.next[i]!=p[i])changes.push_back(i);auto sorted=a.changed;sort(sorted.begin(),sorted.end());ck(changes==sorted&&int(sorted.size())==best&&a.next[a.root]==a.root&&single(a.next));}\n\
    \    for(int t=0;t<1800;++t){int n=R(12);vector<uint64_t>w(n);for(auto&x:w){x=R(2)?1ULL<<R(16):R(256);}G\
    \ g(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(w[i]&w[j]){g[i].push_back(j);g[j].push_back(i);}int\
    \ best=n+1;\n        for(int i=0;i<n;++i)for(int j:g[i])if(i<j){vector<int>d(n,-1),q{i};d[i]=0;for(size_t\
    \ l=0;l<q.size();++l)for(int v:g[q[l]])if(!(q[l]==i&&v==j)&&d[v]<0){d[v]=d[q[l]]+1;q.push_back(v);}if(d[j]>=0)best=min(best,d[j]+1);}\n\
    \        ck(SharedRouteMaskShortestCycle::length(w).value_or(n+1)==best);}\n}\n\
    void trees(){for(int t=0;t<900;++t){int n=1+R(9),all=(1<<n)-1;G g(n);vector<int>p(n,-1),d(n),label(n),sub(n);vector<int32_t>w(n);\n\
    \        for(int i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i]=d[p[i]]+1;}for(int\
    \ i=0;i<n;++i){label[i]=R(2)?R(4):63;w[i]=R(35)-17;for(int j=i;j>=0;j=p[j])sub[j]|=1<<i;}\n\
    \        auto c=AllRootedDepotSubtreeCentroids::centroids(p);SubtreeDepthStationPalindrome\
    \ h(p,label);\n        for(int i=0;i<n;++i){int best=-1;for(int u=0;u<n;++u)if(sub[i]>>u&1){bool\
    \ ok=true;int rest=sub[i]^(1<<u);for(int j=0;j<n;++j)if(rest>>j&1)if(2*popcount(unsigned(reach(g,j,rest)))>popcount(unsigned(sub[i])))ok=false;if(ok&&(best<0||d[u]<d[best]))best=u;}ck(c[i]==best);\n\
    \            for(int dep=0;dep<=n;++dep){int freq[64]={};for(int j=0;j<n;++j)if((sub[i]>>j&1)&&d[j]==dep)++freq[label[j]];int\
    \ odd=0;for(int x:freq)odd+=x%2;ck(h.can(i,dep)==(odd<=1));}}\n        int best=INT32_MIN;for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(!(sub[i]&sub[j])){int value=0;for(int k=0;k<n;++k)if((sub[i]|sub[j])>>k&1)value+=w[k];best=max(best,value);}\n\
    \        auto a=DisjointWholeDepotSubtrees::maximum(p,w);ck(bool(a)==(best!=INT32_MIN));if(a){int\
    \ sum=0;for(int k=0;k<n;++k)if((sub[a->first]|sub[a->second])>>k&1)sum+=w[k];ck(sum==best&&a->sum==best&&!(sub[a->first]&sub[a->second]));}\n\
    \        auto list=TwoHopRootShortcutCoverage::endpoints(p);int base=1;for(int\
    \ u:g[0])base|=1<<u;auto good=[&](int mask){int have=base|mask,covered=have;for(int\
    \ i=0;i<n;++i)if(have>>i&1)for(int v:g[i])covered|=1<<v;return covered==all;};\n\
    \        int few=n,mask=0;for(int v:list)mask|=1<<v;for(int s=0;s<=all;++s)if(good(s))few=min(few,popcount(unsigned(s)));ck(int(list.size())==few&&good(mask));\n\
    \        if(n<=5){vector<E>extra;for(int u=0;u<n;++u)for(int v=0;v<u;++v)if(p[u]!=v)extra.emplace_back(u,v);int\
    \ arbitrary=n;for(int s=0;s<(1<<extra.size());++s){G a=g;for(size_t i=0;i<extra.size();++i)if(s>>i&1){auto[u,v]=extra[i];a[u].push_back(v);a[v].push_back(u);}int\
    \ seen=1;for(int u:a[0]){seen|=1<<u;for(int v:a[u])seen|=1<<v;}if(seen==all)arbitrary=min(arbitrary,popcount(unsigned(s)));}ck(few==arbitrary);}\n\
    \    }}\nint main(){routes();repairs();trees();cout<<checks<<\" independent oracle\
    \ comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/OneWayRingOrientationCost.hpp\"\n#include \"daily/algorithm/StationRetirementDistanceTotals.hpp\"\
    \n#include \"daily/algorithm/MutuallyReachableDepotInstallations.hpp\"\n#include\
    \ \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\n#include \"daily/algorithm/SubtreeDepthStationPalindrome.hpp\"\
    \n#include \"daily/algorithm/AllRootedDepotSubtreeCentroids.hpp\"\n#include \"\
    daily/algorithm/SingleRootSuccessorRepairs.hpp\"\n#include \"daily/algorithm/DisjointWholeDepotSubtrees.hpp\"\
    \n#include \"daily/algorithm/TwoHopRootShortcutCoverage.hpp\"\n#include \"daily/algorithm/SharedRouteMaskShortestCycle.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using G=vector<vector<int>>;mt19937 rng(3401);int checks=0;int\
    \ R(int n){return int(rng()%n);}void ck(bool b){assert(b);++checks;}\nint reach(const\
    \ G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return\
    \ seen;}\nvoid routes(){for(int t=0;t<1000;++t){int n=3+R(7);vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);vector<OneWayRingOrientationCost::Road>e;for(int\
    \ i=0;i<n;++i){int x=v[i],y=v[(i+1)%n];if(R(2))swap(x,y);e.push_back({x,y,unsigned(R(9))});}shuffle(e.begin(),e.end(),rng);\n\
    \        int best=INT32_MAX,all=(1<<n)-1;auto bill=[&](int mask){int cost=0;G\
    \ g(n);for(int i=0;i<n;++i){auto[x,y,w]=e[i];if(mask>>i&1){swap(x,y);cost+=w;}g[x].push_back(y);}for(int\
    \ i=0;i<n;++i)if(reach(g,i,all)!=all)return INT32_MAX;return cost;};for(int b=0;b<=all;++b)best=min(best,bill(b));\n\
    \        auto a=OneWayRingOrientationCost::minimum(n,e);int mask=0;for(int i:a.reverse)mask|=1<<i;ck(a.cost==unsigned(best)&&bill(mask)==best);}\n\
    \    for(int t=0;t<800;++t){int n=1+R(7);vector<vector<uint32_t>>w(n,vector<uint32_t>(n));for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)w[i][j]=i==j?0:1+R(29);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);auto\
    \ a=StationRetirementDistanceTotals::totals(w,p);\n        for(int k=0;k<n;++k){uint64_t\
    \ sum=0;for(int l=k;l<n;++l){vector<int>d(n,100000);d[p[l]]=0;for(int it=0;it<n;++it)for(int\
    \ i=k;i<n;++i)for(int j=k;j<n;++j)d[p[j]]=min(d[p[j]],d[p[i]]+int(w[p[i]][p[j]]));for(int\
    \ j=k;j<n;++j)sum+=d[p[j]];}ck(a[k]==sum);}}\n    for(int t=0;t<800;++t){int n=1+R(8),all=(1<<n)-1;G\
    \ g(n);vector<E>es;vector<uint32_t>w(n);for(int i=0;i<n;++i){w[i]=R(5);for(int\
    \ j=0;j<n;++j)if(R(4)==0){g[i].push_back(j);es.emplace_back(i,j);}}vector<int>r(n),c(n);for(int\
    \ i=0;i<n;++i)r[i]=reach(g,i,all);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if((r[i]>>j&1)&&(r[j]>>i&1))c[i]|=1<<j;\n\
    \        pair<int,int>best{INT32_MAX,0};int ways=0;for(int b=1;b<=all;++b){int\
    \ bits=0,money=0;for(int i=0;i<n;++i)if(b>>i&1){bits|=c[i];money+=w[i];}if(bits!=all)continue;pair\
    \ val{money,popcount(unsigned(b))};if(val<best){best=val;ways=0;}if(val==best)++ways;}\n\
    \        auto a=MutuallyReachableDepotInstallations::minimum(w,es,7);ck(a.total==unsigned(best.first)&&a.depots==best.second&&a.ways==ways%7);}\n\
    \    for(int t=0;t<1500;++t){int n=2+R(9),m=R(27);vector<SingleCompanyConnectivityCounts::Road>e;vector<G>g(6,G(n));for(int\
    \ i=0;i<m;++i){int u=R(n),v=R(n),c=R(6);e.push_back({u,v,c-3});g[c][u].push_back(v);g[c][v].push_back(u);}\n\
    \        vector<E>q;vector<int>a;for(int i=0;i<17;++i){int u=R(n),v=(u+1+R(n-1))%n;q.emplace_back(u,v);int\
    \ count=0;for(auto&h:g)count+=reach(h,u,(1<<n)-1)>>v&1;a.push_back(count);}ck(a==SingleCompanyConnectivityCounts::count(n,e,q));}\n\
    }\nbool single(const vector<int>&p){int n=int(p.size()),root=-1;for(int i=0;i<n;++i)if(p[i]==i){if(root>=0)return\
    \ false;root=i;}if(root<0)return false;for(int i=0;i<n;++i){int v=i;for(int j=0;j<n;++j)v=p[v];if(v!=root)return\
    \ false;}return true;}\nvoid repairs(){for(int t=0;t<400;++t){int n=1+R(5);vector<int>p(n),temp(n);for(int&i:p)i=R(n);int\
    \ best=n;auto dfs=[&](auto&&f,int i,int cost)->void{if(i==n){if(single(temp))best=min(best,cost);return;}for(int\
    \ j=0;j<n;++j)if(cost+(j!=p[i])<=best){temp[i]=j;f(f,i+1,cost+(j!=p[i]));}};dfs(dfs,0,0);auto\
    \ a=SingleRootSuccessorRepairs::repair(p);\n        vector<int>changes;for(int\
    \ i=0;i<n;++i)if(a.next[i]!=p[i])changes.push_back(i);auto sorted=a.changed;sort(sorted.begin(),sorted.end());ck(changes==sorted&&int(sorted.size())==best&&a.next[a.root]==a.root&&single(a.next));}\n\
    \    for(int t=0;t<1800;++t){int n=R(12);vector<uint64_t>w(n);for(auto&x:w){x=R(2)?1ULL<<R(16):R(256);}G\
    \ g(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(w[i]&w[j]){g[i].push_back(j);g[j].push_back(i);}int\
    \ best=n+1;\n        for(int i=0;i<n;++i)for(int j:g[i])if(i<j){vector<int>d(n,-1),q{i};d[i]=0;for(size_t\
    \ l=0;l<q.size();++l)for(int v:g[q[l]])if(!(q[l]==i&&v==j)&&d[v]<0){d[v]=d[q[l]]+1;q.push_back(v);}if(d[j]>=0)best=min(best,d[j]+1);}\n\
    \        ck(SharedRouteMaskShortestCycle::length(w).value_or(n+1)==best);}\n}\n\
    void trees(){for(int t=0;t<900;++t){int n=1+R(9),all=(1<<n)-1;G g(n);vector<int>p(n,-1),d(n),label(n),sub(n);vector<int32_t>w(n);\n\
    \        for(int i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i]=d[p[i]]+1;}for(int\
    \ i=0;i<n;++i){label[i]=R(2)?R(4):63;w[i]=R(35)-17;for(int j=i;j>=0;j=p[j])sub[j]|=1<<i;}\n\
    \        auto c=AllRootedDepotSubtreeCentroids::centroids(p);SubtreeDepthStationPalindrome\
    \ h(p,label);\n        for(int i=0;i<n;++i){int best=-1;for(int u=0;u<n;++u)if(sub[i]>>u&1){bool\
    \ ok=true;int rest=sub[i]^(1<<u);for(int j=0;j<n;++j)if(rest>>j&1)if(2*popcount(unsigned(reach(g,j,rest)))>popcount(unsigned(sub[i])))ok=false;if(ok&&(best<0||d[u]<d[best]))best=u;}ck(c[i]==best);\n\
    \            for(int dep=0;dep<=n;++dep){int freq[64]={};for(int j=0;j<n;++j)if((sub[i]>>j&1)&&d[j]==dep)++freq[label[j]];int\
    \ odd=0;for(int x:freq)odd+=x%2;ck(h.can(i,dep)==(odd<=1));}}\n        int best=INT32_MIN;for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(!(sub[i]&sub[j])){int value=0;for(int k=0;k<n;++k)if((sub[i]|sub[j])>>k&1)value+=w[k];best=max(best,value);}\n\
    \        auto a=DisjointWholeDepotSubtrees::maximum(p,w);ck(bool(a)==(best!=INT32_MIN));if(a){int\
    \ sum=0;for(int k=0;k<n;++k)if((sub[a->first]|sub[a->second])>>k&1)sum+=w[k];ck(sum==best&&a->sum==best&&!(sub[a->first]&sub[a->second]));}\n\
    \        auto list=TwoHopRootShortcutCoverage::endpoints(p);int base=1;for(int\
    \ u:g[0])base|=1<<u;auto good=[&](int mask){int have=base|mask,covered=have;for(int\
    \ i=0;i<n;++i)if(have>>i&1)for(int v:g[i])covered|=1<<v;return covered==all;};\n\
    \        int few=n,mask=0;for(int v:list)mask|=1<<v;for(int s=0;s<=all;++s)if(good(s))few=min(few,popcount(unsigned(s)));ck(int(list.size())==few&&good(mask));\n\
    \        if(n<=5){vector<E>extra;for(int u=0;u<n;++u)for(int v=0;v<u;++v)if(p[u]!=v)extra.emplace_back(u,v);int\
    \ arbitrary=n;for(int s=0;s<(1<<extra.size());++s){G a=g;for(size_t i=0;i<extra.size();++i)if(s>>i&1){auto[u,v]=extra[i];a[u].push_back(v);a[v].push_back(u);}int\
    \ seen=1;for(int u:a[0]){seen|=1<<u;for(int v:a[u])seen|=1<<v;}if(seen==all)arbitrary=min(arbitrary,popcount(unsigned(s)));}ck(few==arbitrary);}\n\
    \    }}\nint main(){routes();repairs();trees();cout<<checks<<\" independent oracle\
    \ comparisons\\n\";}"
  dependsOn:
  - daily/algorithm/OneWayRingOrientationCost.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/StationRetirementDistanceTotals.hpp
  - daily/algorithm/MutuallyReachableDepotInstallations.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/algorithm/SingleCompanyConnectivityCounts.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/SubtreeDepthStationPalindrome.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/AllRootedDepotSubtreeCentroids.hpp
  - daily/algorithm/SingleRootSuccessorRepairs.hpp
  - daily/algorithm/DisjointWholeDepotSubtrees.hpp
  - daily/algorithm/TwoHopRootShortcutCoverage.hpp
  - daily/algorithm/SharedRouteMaskShortestCycle.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_34.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_34.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_34.cpp
- /library/tests/sequence_transport/batch2_34.cpp.html
title: tests/sequence_transport/batch2_34.cpp
---
