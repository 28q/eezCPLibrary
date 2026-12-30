---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ExactCountStationLampEdgeFlips.hpp
    title: "\u8FBA\u306E\u4E21\u7AEF\u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u3067 1 \u306E\
      \u500B\u6570\u3092 K \u306B\u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/ExactStepTreeStopWitness.hpp
    title: "\u6728\u306E\u5404\u30AF\u30A8\u30EA\u59CB\u70B9\u304B\u3089\u8DDD\u96E2\
      \ K \u306E\u9802\u70B9\u306E\u53D6\u5F97"
  - icon: ':warning:'
    path: daily/algorithm/FairFrontRequeueSurvival.hpp
    title: "\u5148\u982D\u306E\u4E00\u69D8\u78BA\u7387\u524A\u9664\u30FB\u672B\u5C3E\
      \u79FB\u52D5\u3067\u6700\u5F8C\u306B\u6B8B\u308B\u521D\u671F\u4F4D\u7F6E\u306E\
      \u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/LargestOtherTownTripExpense.hpp
    title: "\u6839\u4ED8\u304D\u6728\u306E\u5404\u9802\u70B9\u306B\u5BFE\u3059\u308B\
      \u8DDD\u96E2\uFF0B\u4ED6\u9802\u70B9\u5024\u306E\u6700\u5927\u5024"
  - icon: ':warning:'
    path: daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
    title: "\u4E8C\u9023\u7D50\u6210\u5206\u3092\u4E00\u8FBA\u3067\u63A5\u7D9A\u3059\
      \u308B\u6307\u5B9A\u9802\u70B9\u5BFE\u8DDD\u96E2\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimumFrustrationDeliveryOrder.hpp
    title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u524D\u5F8C\u5236\u7D04\u9055\u53CD\
      \u306E\u91CD\u307F\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B\u9806\u4F4D\u4ED8\
      \u3051"
  - icon: ':warning:'
    path: daily/algorithm/NeighborBroadcastLabelHistory.hpp
    title: "\u4E00\u70B9\u306E\u30E9\u30D9\u30EB\u3092\u96A3\u63A5\u5168\u9802\u70B9\
      \u306B\u30B3\u30D4\u30FC\u3059\u308B\u53CD\u5FA9\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/NoncollinearThreeStopTreeTrips.hpp
    title: "\u6728\u306E\u4E09\u9802\u70B9\u306E\u3044\u305A\u308C\u3082\u4ED6\u4E8C\
      \u9802\u70B9\u9593\u306E\u7D4C\u8DEF\u306E\u5185\u90E8\u306B\u306A\u3044\u7D44\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrderedTrainCouplingYard.hpp
    title: "\u9023\u7D50\u5217\u306E\u672B\u5C3E\u30FB\u5148\u982D\u9023\u7D50\u3068\
      \u96A3\u63A5\u7B87\u6240\u5206\u5272\u30FB\u6240\u5C5E\u5217\u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/ProportionalTeamMergeWinCounts.hpp
    title: "\u30B5\u30A4\u30BA\u6BD4\u4F8B\u306E\u52DD\u7387\u306E\u6210\u5206\u4F75\
      \u5408\u306B\u304A\u3051\u308B\u5404\u8981\u7D20\u306E\u671F\u5F85\u52DD\u6570"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/tree/LinkCutPathFold.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\
      \u306E\u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ExactCountStationLampEdgeFlips.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCountStationLampEdgeFlips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactCountStationLampEdgeFlips.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ exact_count_station_lamp_edge_flips(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int k){\n    using namespace transport_detail;check(n>=0 && k>=0 && k<=n);int\
    \ m=size(edges.size());std::vector<std::vector<std::pair<int,int>>> g(n);\n  \
    \  for(int i=0;i<m;++i){auto[a,b]=edges[i];check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \    if(k%2)return std::nullopt;\n    std::vector<int> p(n,-1),edge(n,-1),ops;std::vector<char>\
    \ flip(n);\n    for(int s=0;s<n;++s)if(p[s]<0){std::vector<int> q{s};p[s]=s;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(auto[u,j]:g[q[i]])if(p[u]<0){p[u]=q[i];edge[u]=j;q.push_back(u);}\n\
    \        int take=std::min(k,2*(size(q.size())/2));k-=take;for(int i=0;i<take;++i)flip[q[i]]=1;\n\
    \        for(auto it=q.rbegin();it!=q.rend();++it)if(*it!=s && flip[*it]){ops.push_back(edge[*it]);flip[p[*it]]^=1;}}\n\
    \    if(k)return std::nullopt;\n    return ops;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FairFrontRequeueSurvival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FairFrontRequeueSurvival.hpp.html\n\
    #line 4 \"daily/algorithm/FairFrontRequeueSurvival.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> fair_front_requeue_survival(int n){\n \
    \   using namespace transport_detail;check(n>=1);constexpr U mod=998244353,half=(mod+1)/2;\n\
    \    auto inv=[](U z){U a=1;for(U e=mod-2;e;e/=2,z=z*z%mod)if(e%2)a=a*z%mod;return\
    \ a;};\n    std::vector<std::uint32_t> old{1};U pow=2;\n    for(int m=1;m<n;++m){pow=2*pow%mod;if(pow==1)throw\
    \ std::domain_error(\"singular queue probability\");U sum=0,coef=1;\n        for(auto\
    \ q:old){sum=(sum+coef*q)%mod;coef=2*coef%mod;}\n        std::vector<std::uint32_t>\
    \ cur(old.size()+1);cur[0]=static_cast<std::uint32_t>(sum*inv((pow+mod-1)%mod)%mod);\n\
    \        for(std::size_t i=1;i<cur.size();++i)cur[i]=static_cast<std::uint32_t>((U(cur[i-1])+old[i-1])*half%mod);\n\
    \        old.swap(cur);}\n    return old;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalTeamMergeWinCounts.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> proportional_team_merge_win_counts(int\
    \ n,const std::vector<std::pair<int,int>>& matches){\n    using namespace transport_detail;constexpr\
    \ U mod=998244353;check(n>=0 && U(n)<mod);UnionFind uf(n);std::vector<U> inv(static_cast<std::size_t>(n)+1);if(n)inv[1]=1;for(int\
    \ j=2;j<=n;++j)inv[j]=(mod-mod/U(j))*inv[mod%j]%mod;\n    std::vector<int> node(n),weight(n,1),parent(n,-1);std::iota(node.begin(),node.end(),0);std::vector<U>\
    \ value(n);\n    for(auto[a,b]:matches){check(a>=0 && a<n && b>=0 && b<n);int\
    \ x=uf.leader(a),y=uf.leader(b);check(x!=y);int left=node[x],right=node[y],size_new=weight[left]+weight[right],z=size(weight.size());\n\
    \        parent[left]=parent[right]=z;value[left]=U(weight[left])*inv[size_new]%mod;value[right]=U(weight[right])*inv[size_new]%mod;\n\
    \        uf.merge(x,y);node[uf.leader(x)]=z;parent.push_back(-1);weight.push_back(size_new);value.push_back(0);}\n\
    \    for(std::size_t i=value.size();i-->0;)if(parent[i]>=0)value[i]=(value[i]+value[parent[i]])%mod;\n\
    \    return std::vector<std::uint32_t>(value.begin(),value.begin()+n);\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/NoncollinearThreeStopTreeTrips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncollinearThreeStopTreeTrips.hpp.html\n\
    #line 4 \"daily/algorithm/NoncollinearThreeStopTreeTrips.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t noncollinear_three_stop_tree_trips(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);std::vector<U> sub(t.n,1);for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)sub[p[*it]]+=sub[*it];\n\
    \    U ans=0;for(int v:t.order){U seen=U(t.n)-sub[v],pairs=0;for(int u:t.child[v]){U\
    \ s=sub[u];\n            if(pairs>(std::numeric_limits<U>::max()-ans)/s)throw\
    \ std::overflow_error(\"three-stop count\");\n            ans+=pairs*s;pairs+=seen*s;seen+=s;}}return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp.html\n\
    #line 5 \"daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct LongestNetworkLink{int length,left,right;};\ninline LongestNetworkLink\
    \ longest_link_between_disjoint_networks(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int s,int t){\n    using namespace transport_detail;check(n>0 && s>=0\
    \ && s<n && t>=0 && t<n && s!=t);std::vector<std::vector<int>> g(n);\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n    std::vector<int>\
    \ depth(n,-1);auto far=[&](int start){std::vector<int> q{start};depth[start]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(depth[u]<0){depth[u]=depth[q[i]]+1;q.push_back(u);}return\
    \ q.back();};\n    int x=far(s);check(depth[t]<0);int y=far(t);check(std::find(depth.begin(),depth.end(),-1)==depth.end());return\
    \ {depth[x]+depth[y]+1,x,y};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStepTreeStopWitness.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily::transport_detail\
    \ {\nstruct TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\n#include <tuple>\n\
    #line 6 \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> exact_step_tree_stop_witness(const std::vector<int>&\
    \ p,const std::vector<std::pair<int,std::uint32_t>>& queries){\n    using namespace\
    \ transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back(),b=tree_hops(t,p,a).order.back(),q=size(queries.size());\n\
    \    std::vector<std::vector<int>> ask(t.n);for(int i=0;i<q;++i){int v=queries[i].first;check(v>=0\
    \ && v<t.n);ask[v].push_back(i);}std::vector<int> ans(q,-1);\n    for(int start:{a,b}){std::vector<int>\
    \ path;std::vector<std::tuple<int,int,bool>> st{{start,-1,false}};\n        while(!st.empty()){auto[v,prev,exit]=st.back();st.pop_back();if(exit){path.pop_back();continue;}path.push_back(v);\n\
    \            for(int i:ask[v])if(queries[i].second<path.size())ans[i]=path[path.size()-1-queries[i].second];\n\
    \            st.emplace_back(v,prev,true);if(p[v]>=0 && p[v]!=prev)st.emplace_back(p[v],v,false);for(int\
    \ u:t.child[v])if(u!=prev)st.emplace_back(u,v,false);}}\n    return ans;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedTrainCouplingYard.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTrainCouplingYard.hpp.html\n\
    #line 2 \"daily/tree/LinkCutPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #line 11 \"daily/tree/LinkCutPathFold.hpp\"\n\nnamespace eez::daily {\n\n// The\
    \ represented graph is an undirected forest. Op combines the left word\n// with\
    \ the right word and is associative with the supplied identity.\ntemplate<class\
    \ T,class Op>\nclass LinkCutPathFold {\n    struct Node {\n        T value,forward,backward;\n\
    \        int child[2]{},parent = 0,size = 1;\n        bool reversed = false;\n\
    \    };\n    Op op;\n    std::vector<Node> node;\n    std::vector<int> stack;\n\
    \n    int id(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= node.size()-1)\n            throw std::out_of_range(\"link-cut vertex\");\n\
    \        return v+1;\n    }\n    bool aux_root(int x) const {\n        const int\
    \ p = node[x].parent;\n        return !p || (node[p].child[0] != x && node[p].child[1]\
    \ != x);\n    }\n    void pull(int x) {\n        auto& v = node[x];\n        const\
    \ auto& l = node[v.child[0]];\n        const auto& r = node[v.child[1]];\n   \
    \     v.size = 1+l.size+r.size;\n        v.forward = op(op(l.forward,v.value),r.forward);\n\
    \        v.backward = op(op(r.backward,v.value),l.backward);\n    }\n    void\
    \ flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n       \
    \ std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/OrderedTrainCouplingYard.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass OrderedTrainCouplingYard{\n\
    \    std::vector<int> prev_,next_;LinkCutPathFold<int,std::plus<int>> forest_;\n\
    \    static std::size_t count(int n){transport_detail::check(n>=0);return static_cast<std::size_t>(n);}\n\
    \    void check_car(int v) const{transport_detail::check(v>=0 && static_cast<std::size_t>(v)<prev_.size());}\n\
    public:\n    explicit OrderedTrainCouplingYard(int n):prev_(count(n),-1),next_(count(n),-1),forest_(std::vector<int>(count(n)),0,std::plus<int>{}){}\n\
    \    bool couple(int tail,int head){check_car(tail);check_car(head);if(next_[tail]>=0\
    \ || prev_[head]>=0 || !forest_.link(tail,head))return false;next_[tail]=head;prev_[head]=tail;return\
    \ true;}\n    bool uncouple(int front,int back){check_car(front);check_car(back);if(next_[front]!=back\
    \ || !forest_.cut(front,back))return false;next_[front]=prev_[back]=-1;return\
    \ true;}\n    std::vector<int> train(int v) const{check_car(v);while(prev_[v]>=0)v=prev_[v];std::vector<int>\
    \ out;for(;v>=0;v=next_[v])out.push_back(v);return out;}\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MinimumFrustrationDeliveryOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrustrationDeliveryOrder.hpp.html\n\
    #line 5 \"daily/algorithm/MinimumFrustrationDeliveryOrder.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t,std::vector<int>> minimum_frustration_delivery_order(const\
    \ std::vector<int>& wanted,const std::vector<std::uint32_t>& cost){\n    using\
    \ namespace transport_detail;int n=size(wanted.size());check(wanted.size()==cost.size());std::vector<int>\
    \ degree(n),order;for(int u:wanted){check(u>=0 && u<n);++degree[u];}\n    for(int\
    \ v=0;v<n;++v)if(!degree[v])order.push_back(v);\n    for(std::size_t i=0;i<order.size();++i)if(--degree[wanted[order[i]]]==0)order.push_back(wanted[order[i]]);\n\
    \    U ans=0;for(int s=0;s<n;++s)if(degree[s]){int cheap=s,v=s;do{degree[v]=0;if(cost[v]<cost[cheap])cheap=v;v=wanted[v];}while(v!=s);\n\
    \        if(wanted[cheap]!=cheap)ans+=cost[cheap];\n        v=wanted[cheap];do{order.push_back(v);v=wanted[v];}while(v!=wanted[cheap]);}\n\
    \    return {ans,std::move(order)};\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/LargestOtherTownTripExpense.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestOtherTownTripExpense.hpp.html\n\
    #line 6 \"daily/algorithm/LargestOtherTownTripExpense.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::optional<std::pair<std::uint64_t,int>>> largest_other_town_trip_expense(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<std::uint32_t>&\
    \ fee){\n    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && p.size()==fee.size());using Val=std::pair<U,int>;\n    std::vector<Val> down(t.n);std::vector<std::optional<Val>>\
    \ up(t.n),out(t.n);\n    auto append=[](Val x,U d){x.first+=d;return x;};\n  \
    \  for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;down[v]={fee[v],v};for(int\
    \ u:t.child[v])down[v]=std::max(down[v],append(down[u],length[u]));}\n    for(int\
    \ v:t.order){std::optional<Val> first,second;int source=-1;\n        auto offer=[&](Val\
    \ x,int id){if(!first || x>*first){second=first;first=x;source=id;}else if(!second\
    \ || x>*second)second=x;};\n        if(up[v])offer(*up[v],-1);\n        for(int\
    \ u:t.child[v])offer(append(down[u],length[u]),u);\n        out[v]=first;offer({fee[v],v},-1);\n\
    \        for(int u:t.child[v])up[u]=append(source==u?*second:*first,length[u]);}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborBroadcastLabelHistory.hpp.html\n\
    #line 4 \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\n#include <cmath>\n\
    #line 6 \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NeighborLabelHistory{std::vector<std::int64_t> transmitted,final;};\n\
    inline NeighborLabelHistory neighbor_broadcast_label_history(const std::vector<std::int64_t>&\
    \ initial,const std::vector<std::pair<int,int>>& roads,const std::vector<int>&\
    \ sources){\n    using namespace transport_detail;int n=size(initial.size()),m=size(roads.size()),q=size(sources.size());\n\
    \    std::vector<std::vector<int>> g(n),heavy_neighbors(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);if(a!=b){g[a].push_back(b);g[b].push_back(a);}}\n   \
    \ auto threshold=static_cast<std::size_t>(std::ceil(std::sqrt(2.0*m+1)));for(auto&\
    \ row:g){std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());}\n\
    \    for(int v=0;v<n;++v)for(int u:g[v])if(g[u].size()>=threshold)heavy_neighbors[v].push_back(u);\n\
    \    using Stamp=std::pair<int,std::int64_t>;std::vector<Stamp> own(n),sent(n,{-2,0});for(int\
    \ v=0;v<n;++v)own[v]={-1,initial[v]};\n    auto get=[&](int v){auto z=own[v];for(int\
    \ u:heavy_neighbors[v])if(sent[u].first>z.first)z=sent[u];return z.second;};\n\
    \    NeighborLabelHistory ans;for(int i=0;i<q;++i){int v=sources[i];check(v>=0\
    \ && v<n);auto a=get(v);ans.transmitted.push_back(a);\n        if(g[v].size()>=threshold)sent[v]={i,a};else\
    \ for(int u:g[v])own[u]={i,a};}\n    for(int v=0;v<n;++v)ans.final.push_back(get(v));\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_24.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#line 14 \"tests/sequence_transport/batch2_24.cpp\"\
    \n#include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using M=vector<V>;using P=pair<int,int>;using U=uint64_t;\nint\
    \ main(){int checks=0;auto ck=[&](bool test){assert(test);++checks;};mt19937 gen(387913);auto\
    \ R=[&](int n){return int(gen()%n);};\n    for(int t=0;t<260;++t){int n=1+R(8),m=R(10);vector<P>e;for(int\
    \ i=0;i<m;++i)e.emplace_back(R(n),R(n));\n        V attainable(n+1);for(int mask=0;mask<(1<<m);++mask){V\
    \ on(n);for(int j=0;j<m;++j)if(mask>>j&1){on[e[j].first]^=1;on[e[j].second]^=1;}attainable[accumulate(on.begin(),on.end(),0)]=1;}\n\
    \        for(int k=0;k<=n;++k){auto r=exact_count_station_lamp_edge_flips(n,e,k);ck(bool(r)==bool(attainable[k]));if(r){V\
    \ on(n),used(m);for(int j:*r){ck(j>=0 && j<m && !used[j]++);on[e[j].first]^=1;on[e[j].second]^=1;}ck(accumulate(on.begin(),on.end(),0)==k);}}\n\
    \        vector<int64_t> init(n),sent;for(auto& v:init)v=R(25)-12;auto final=init;V\
    \ ops;for(int i=0;i<18;++i){int x=R(n);ops.push_back(x);auto z=final[x];sent.push_back(z);\n\
    \            for(auto[a,b]:e){if(a==x)final[b]=z;if(b==x)final[a]=z;}}auto history=neighbor_broadcast_label_history(init,e,ops);ck(history.final==final\
    \ && history.transmitted==sent);}\n    const U mod=998244353;auto power=[&](U\
    \ a,U e){U r=1;while(e){if(e%2)r=r*a%mod;a=a*a%mod;e/=2;}return r;};vector<U>\
    \ old{1};\n    for(int n=1;n<=35;++n){vector<U> ans(n);if(n==1)ans[0]=1;else for(int\
    \ gone=0;gone<n;++gone){\n            U probability=power(2,n-1-gone)*power((power(2,n)+mod-1)%mod,mod-2)%mod;\n\
    \            for(int pos=0;pos<n-1;++pos){int original=(gone+1+pos)%n;ans[original]=(ans[original]+probability*old[pos])%mod;}}\n\
    \        auto actual=fair_front_requeue_survival(n);ck(equal(ans.begin(),ans.end(),actual.begin()));old=ans;}\n\
    \    for(int z=0;z<350;++z){int n=1+R(12),m=R(n);M groups;for(int i=0;i<n;++i)groups.push_back({i});vector<P>\
    \ matches;vector<uint32_t> expected(n);\n        while(m--){int a=R(int(groups.size())),b=R(int(groups.size())-1);b+=b>=a;matches.emplace_back(groups[a][R(int(groups[a].size()))],groups[b][R(int(groups[b].size()))]);\n\
    \            U inv=power(groups[a].size()+groups[b].size(),mod-2);for(int k:{a,b})for(int\
    \ v:groups[k])expected[v]=uint32_t((expected[v]+groups[k].size()*inv)%mod);\n\
    \            groups[a].insert(groups[a].end(),groups[b].begin(),groups[b].end());groups.erase(groups.begin()+b);}\n\
    \        ck(proportional_team_merge_win_counts(n,matches)==expected);}\n    for(int\
    \ r=0;r<310;++r){int n=1+R(10);M d(n,V(n,999)),weight=d;V p(n,-1);vector<uint32_t>len(n),fee(n);for(int\
    \ i=0;i<n;++i){d[i][i]=weight[i][i]=0;fee[i]=R(18);\n            if(i){p[i]=R(i);len[i]=R(8);d[i][p[i]]=d[p[i]][i]=1;weight[i][p[i]]=weight[p[i]][i]=int(len[i]);}}\n\
    \        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b){d[a][b]=min(d[a][b],d[a][h]+d[h][b]);weight[a][b]=min(weight[a][b],weight[a][h]+weight[h][b]);}\n\
    \        int triples=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c){int\
    \ x=d[a][b],y=d[a][c],z=d[b][c];triples+=x+y!=z && x+z!=y && y+z!=x;}\n      \
    \  ck(noncollinear_three_stop_tree_trips(p)==U(triples));auto expense=largest_other_town_trip_expense(p,len,fee);vector<pair<int,uint32_t>>\
    \ queries;\n        for(int a=0;a<n;++a){int best=-1;for(int b=0;b<n;++b)if(b!=a)best=max(best,weight[a][b]+int(fee[b]));\n\
    \            ck(bool(expense[a])==(best>=0));if(expense[a]){auto[f,to]=*expense[a];ck(to!=a\
    \ && f==U(best) && f==weight[a][to]+U(fee[to]));}\n            for(int k=0;k<=n;++k)queries.emplace_back(a,k);}\n\
    \        auto target=exact_step_tree_stop_witness(p,queries);for(size_t j=0;j<queries.size();++j){auto[a,k]=queries[j];int\
    \ v=target[j];\n            ck(v<0?find(d[a].begin(),d[a].end(),int(k))==d[a].end():v<n\
    \ && d[a][v]==int(k));}}\n    for(int t=0;t<200;++t){int left=1+R(5),right=1+R(5),n=left+right;vector<P>\
    \ e;for(int i=1;i<left;++i)e.emplace_back(i,R(i));for(int i=1;i<right;++i)e.emplace_back(left+i,left+R(i));\n\
    \        for(int j=0;j<6;++j){if(R(2))e.emplace_back(R(left),R(left));else e.emplace_back(left+R(right),left+R(right));}\n\
    \        auto test=[&](int x,int y){M g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}g[x].push_back(y);g[y].push_back(x);V\
    \ d(n,-1),q{0};d[0]=0;\n            for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}\n\
    \            return d.back();};int best=0;for(int a=0;a<left;++a)for(int b=left;b<n;++b)best=max(best,test(a,b));\n\
    \        auto r=longest_link_between_disjoint_networks(n,e,0,n-1);ck(r.length==best\
    \ && test(r.left,r.right)==best);}\n    for(int t=0;t<220;++t){int n=1+R(8);M\
    \ trains;for(int i=0;i<n;++i)trains.push_back({i});OrderedTrainCouplingYard yard(n);\n\
    \        auto which=[&](int v){for(int j=0;j<int(trains.size());++j)if(find(trains[j].begin(),trains[j].end(),v)!=trains[j].end())return\
    \ j;return -1;};\n        for(int i=0;i<36;++i){int a=R(n),b=R(n),x=which(a),y=which(b);if(R(2)){bool\
    \ ok=x!=y && trains[x].back()==a && trains[y].front()==b;ck(yard.couple(a,b)==ok);\n\
    \                if(ok){trains[x].insert(trains[x].end(),trains[y].begin(),trains[y].end());trains.erase(trains.begin()+y);}}\n\
    \            else{auto it=find(trains[x].begin(),trains[x].end(),a);bool ok=x==y\
    \ && next(it)!=trains[x].end() && *next(it)==b;ck(yard.uncouple(a,b)==ok);\n \
    \               if(ok){V rest(next(it),trains[x].end());trains[x].erase(next(it),trains[x].end());trains.push_back(rest);}}\n\
    \            int v=R(n);ck(yard.train(v)==trains[which(v)]);}}\n    for(int r=0;r<190;++r){int\
    \ n=1+R(8);V want(n),order(n);vector<uint32_t> cost(n);iota(order.begin(),order.end(),0);for(int\
    \ i=0;i<n;++i){want[i]=R(n);cost[i]=R(20);}\n        auto score=[&](const V& plan){V\
    \ seen(n);int sum=0;for(int v:plan){if(seen[want[v]])sum+=cost[v];seen[v]=1;}return\
    \ sum;};\n        int best=999;do{best=min(best,score(order));}while(next_permutation(order.begin(),order.end()));auto\
    \ [total,seq]=minimum_frustration_delivery_order(want,cost);\n        ck(total==U(best)\
    \ && score(seq)==best);sort(seq.begin(),seq.end());ck(seq==order);}\n    std::cout<<checks<<\"\
    \ comparisons\\n\";\n}\n"
  code: "#include \"daily/algorithm/ExactCountStationLampEdgeFlips.hpp\"\n#include\
    \ \"daily/algorithm/FairFrontRequeueSurvival.hpp\"\n#include \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\
    \n#include \"daily/algorithm/NoncollinearThreeStopTreeTrips.hpp\"\n#include \"\
    daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\"\n#include \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\
    \n#include \"daily/algorithm/OrderedTrainCouplingYard.hpp\"\n#include \"daily/algorithm/MinimumFrustrationDeliveryOrder.hpp\"\
    \n#include \"daily/algorithm/LargestOtherTownTripExpense.hpp\"\n#include \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ M=vector<V>;using P=pair<int,int>;using U=uint64_t;\nint main(){int checks=0;auto\
    \ ck=[&](bool test){assert(test);++checks;};mt19937 gen(387913);auto R=[&](int\
    \ n){return int(gen()%n);};\n    for(int t=0;t<260;++t){int n=1+R(8),m=R(10);vector<P>e;for(int\
    \ i=0;i<m;++i)e.emplace_back(R(n),R(n));\n        V attainable(n+1);for(int mask=0;mask<(1<<m);++mask){V\
    \ on(n);for(int j=0;j<m;++j)if(mask>>j&1){on[e[j].first]^=1;on[e[j].second]^=1;}attainable[accumulate(on.begin(),on.end(),0)]=1;}\n\
    \        for(int k=0;k<=n;++k){auto r=exact_count_station_lamp_edge_flips(n,e,k);ck(bool(r)==bool(attainable[k]));if(r){V\
    \ on(n),used(m);for(int j:*r){ck(j>=0 && j<m && !used[j]++);on[e[j].first]^=1;on[e[j].second]^=1;}ck(accumulate(on.begin(),on.end(),0)==k);}}\n\
    \        vector<int64_t> init(n),sent;for(auto& v:init)v=R(25)-12;auto final=init;V\
    \ ops;for(int i=0;i<18;++i){int x=R(n);ops.push_back(x);auto z=final[x];sent.push_back(z);\n\
    \            for(auto[a,b]:e){if(a==x)final[b]=z;if(b==x)final[a]=z;}}auto history=neighbor_broadcast_label_history(init,e,ops);ck(history.final==final\
    \ && history.transmitted==sent);}\n    const U mod=998244353;auto power=[&](U\
    \ a,U e){U r=1;while(e){if(e%2)r=r*a%mod;a=a*a%mod;e/=2;}return r;};vector<U>\
    \ old{1};\n    for(int n=1;n<=35;++n){vector<U> ans(n);if(n==1)ans[0]=1;else for(int\
    \ gone=0;gone<n;++gone){\n            U probability=power(2,n-1-gone)*power((power(2,n)+mod-1)%mod,mod-2)%mod;\n\
    \            for(int pos=0;pos<n-1;++pos){int original=(gone+1+pos)%n;ans[original]=(ans[original]+probability*old[pos])%mod;}}\n\
    \        auto actual=fair_front_requeue_survival(n);ck(equal(ans.begin(),ans.end(),actual.begin()));old=ans;}\n\
    \    for(int z=0;z<350;++z){int n=1+R(12),m=R(n);M groups;for(int i=0;i<n;++i)groups.push_back({i});vector<P>\
    \ matches;vector<uint32_t> expected(n);\n        while(m--){int a=R(int(groups.size())),b=R(int(groups.size())-1);b+=b>=a;matches.emplace_back(groups[a][R(int(groups[a].size()))],groups[b][R(int(groups[b].size()))]);\n\
    \            U inv=power(groups[a].size()+groups[b].size(),mod-2);for(int k:{a,b})for(int\
    \ v:groups[k])expected[v]=uint32_t((expected[v]+groups[k].size()*inv)%mod);\n\
    \            groups[a].insert(groups[a].end(),groups[b].begin(),groups[b].end());groups.erase(groups.begin()+b);}\n\
    \        ck(proportional_team_merge_win_counts(n,matches)==expected);}\n    for(int\
    \ r=0;r<310;++r){int n=1+R(10);M d(n,V(n,999)),weight=d;V p(n,-1);vector<uint32_t>len(n),fee(n);for(int\
    \ i=0;i<n;++i){d[i][i]=weight[i][i]=0;fee[i]=R(18);\n            if(i){p[i]=R(i);len[i]=R(8);d[i][p[i]]=d[p[i]][i]=1;weight[i][p[i]]=weight[p[i]][i]=int(len[i]);}}\n\
    \        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b){d[a][b]=min(d[a][b],d[a][h]+d[h][b]);weight[a][b]=min(weight[a][b],weight[a][h]+weight[h][b]);}\n\
    \        int triples=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c){int\
    \ x=d[a][b],y=d[a][c],z=d[b][c];triples+=x+y!=z && x+z!=y && y+z!=x;}\n      \
    \  ck(noncollinear_three_stop_tree_trips(p)==U(triples));auto expense=largest_other_town_trip_expense(p,len,fee);vector<pair<int,uint32_t>>\
    \ queries;\n        for(int a=0;a<n;++a){int best=-1;for(int b=0;b<n;++b)if(b!=a)best=max(best,weight[a][b]+int(fee[b]));\n\
    \            ck(bool(expense[a])==(best>=0));if(expense[a]){auto[f,to]=*expense[a];ck(to!=a\
    \ && f==U(best) && f==weight[a][to]+U(fee[to]));}\n            for(int k=0;k<=n;++k)queries.emplace_back(a,k);}\n\
    \        auto target=exact_step_tree_stop_witness(p,queries);for(size_t j=0;j<queries.size();++j){auto[a,k]=queries[j];int\
    \ v=target[j];\n            ck(v<0?find(d[a].begin(),d[a].end(),int(k))==d[a].end():v<n\
    \ && d[a][v]==int(k));}}\n    for(int t=0;t<200;++t){int left=1+R(5),right=1+R(5),n=left+right;vector<P>\
    \ e;for(int i=1;i<left;++i)e.emplace_back(i,R(i));for(int i=1;i<right;++i)e.emplace_back(left+i,left+R(i));\n\
    \        for(int j=0;j<6;++j){if(R(2))e.emplace_back(R(left),R(left));else e.emplace_back(left+R(right),left+R(right));}\n\
    \        auto test=[&](int x,int y){M g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}g[x].push_back(y);g[y].push_back(x);V\
    \ d(n,-1),q{0};d[0]=0;\n            for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}\n\
    \            return d.back();};int best=0;for(int a=0;a<left;++a)for(int b=left;b<n;++b)best=max(best,test(a,b));\n\
    \        auto r=longest_link_between_disjoint_networks(n,e,0,n-1);ck(r.length==best\
    \ && test(r.left,r.right)==best);}\n    for(int t=0;t<220;++t){int n=1+R(8);M\
    \ trains;for(int i=0;i<n;++i)trains.push_back({i});OrderedTrainCouplingYard yard(n);\n\
    \        auto which=[&](int v){for(int j=0;j<int(trains.size());++j)if(find(trains[j].begin(),trains[j].end(),v)!=trains[j].end())return\
    \ j;return -1;};\n        for(int i=0;i<36;++i){int a=R(n),b=R(n),x=which(a),y=which(b);if(R(2)){bool\
    \ ok=x!=y && trains[x].back()==a && trains[y].front()==b;ck(yard.couple(a,b)==ok);\n\
    \                if(ok){trains[x].insert(trains[x].end(),trains[y].begin(),trains[y].end());trains.erase(trains.begin()+y);}}\n\
    \            else{auto it=find(trains[x].begin(),trains[x].end(),a);bool ok=x==y\
    \ && next(it)!=trains[x].end() && *next(it)==b;ck(yard.uncouple(a,b)==ok);\n \
    \               if(ok){V rest(next(it),trains[x].end());trains[x].erase(next(it),trains[x].end());trains.push_back(rest);}}\n\
    \            int v=R(n);ck(yard.train(v)==trains[which(v)]);}}\n    for(int r=0;r<190;++r){int\
    \ n=1+R(8);V want(n),order(n);vector<uint32_t> cost(n);iota(order.begin(),order.end(),0);for(int\
    \ i=0;i<n;++i){want[i]=R(n);cost[i]=R(20);}\n        auto score=[&](const V& plan){V\
    \ seen(n);int sum=0;for(int v:plan){if(seen[want[v]])sum+=cost[v];seen[v]=1;}return\
    \ sum;};\n        int best=999;do{best=min(best,score(order));}while(next_permutation(order.begin(),order.end()));auto\
    \ [total,seq]=minimum_frustration_delivery_order(want,cost);\n        ck(total==U(best)\
    \ && score(seq)==best);sort(seq.begin(),seq.end());ck(seq==order);}\n    std::cout<<checks<<\"\
    \ comparisons\\n\";\n}"
  dependsOn:
  - daily/algorithm/ExactCountStationLampEdgeFlips.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/FairFrontRequeueSurvival.hpp
  - daily/algorithm/ProportionalTeamMergeWinCounts.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/NoncollinearThreeStopTreeTrips.hpp
  - daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
  - daily/algorithm/ExactStepTreeStopWitness.hpp
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/OrderedTrainCouplingYard.hpp
  - daily/tree/LinkCutPathFold.hpp
  - daily/algorithm/MinimumFrustrationDeliveryOrder.hpp
  - daily/algorithm/LargestOtherTownTripExpense.hpp
  - daily/algorithm/NeighborBroadcastLabelHistory.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_24.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_24.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_24.cpp
- /library/tests/sequence_transport/batch2_24.cpp.html
title: tests/sequence_transport/batch2_24.cpp
---
