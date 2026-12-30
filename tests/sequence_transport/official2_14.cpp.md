---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTreeTerritoryRace.hpp
    title: "\u6728\u4E0A\u3067\u96A3\u63A5\u672A\u9078\u629E\u70B9\u3092\u4EA4\u4E92\
      \u306B\u53D6\u308B\u4E8C\u8005\u306E\u5360\u6709\u6570\u3068\u52DD\u6557"
  - icon: ':warning:'
    path: daily/algorithm/BipartiteTeamGroupPairCount.hpp
    title: "\u30B0\u30EB\u30FC\u30D7\u306E\u4E8C\u3064\u3092\u9078\u3093\u3060\u8A98\
      \u5C0E\u90E8\u5206\u30B0\u30E9\u30D5\u306E\u4E8C\u90E8\u6027\u3092\u6E80\u305F\
      \u3059\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/BoundedWeightDownchainPartition.hpp
    title: "\u9802\u70B9\u6570\u30FB\u91CD\u307F\u548C\u306B\u4E0A\u9650\u304C\u3042\
      \u308B\u6839\u4ED8\u304D\u6728\u306E\u4E0B\u5411\u304D\u30D1\u30B9\u5206\u89E3"
  - icon: ':warning:'
    path: daily/algorithm/EqualXorTreeCutBudget.hpp
    title: "\u5207\u65AD\u672C\u6570\u4E0A\u9650\u4ED8\u304D\u6728\u5206\u5272\u3067\
      \u6210\u5206 XOR \u3092\u3059\u3079\u3066\u4E00\u81F4\u3055\u305B\u308B\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/FirstReturnColorTreePaths.hpp
    title: "\u540C\u5024\u7AEF\u70B9\u30E9\u30D9\u30EB\u304C\u5185\u90E8\u3067\u73FE\
      \u308C\u306A\u3044\u6728\u306E\u5358\u7D14\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MarkedRoadTupleItineraries.hpp
    title: "\u6307\u5B9A\u8FBA\u3092\u5C11\u306A\u304F\u3068\u3082\u4E00\u5EA6\u901A\
      \u308B K \u9802\u70B9\u306E\u5217\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeTreeFloodFlips.hpp
    title: "\u540C\u5024\u9023\u7D50\u6210\u5206\u306E\u4E8C\u5024\u53CD\u8EE2\u306B\
      \u3088\u308B\u6728\u5168\u4F53\u540C\u5024\u5316\u306E\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ObstaclePipelineLevelPlan.hpp
    title: "\u7981\u6B62\u4F4D\u7F6E\u3068\u4E8C\u5024\u9AD8\u3055\u9077\u79FB\u306E\
      \u8CBB\u7528\u4ED8\u304D\u6700\u5C0F\u8CBB\u7528\u5217"
  - icon: ':warning:'
    path: daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
    title: "\u9802\u70B9\u91CD\u307F\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\
      \u306E\u5DEE\u304C D \u4EE5\u4E0B\u306E\u6728\u306E\u9023\u7D50\u90E8\u5206\u96C6\
      \u5408\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoHopSubwayDistanceTotal.hpp
    title: "\u6728\u306E\u8DDD\u96E22\u306E\u5168\u9802\u70B9\u5BFE\u306B\u8FBA\u3092\
      \u8FFD\u52A0\u3057\u305F\u5168\u9802\u70B9\u5BFE\u8DDD\u96E2\u548C"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/FirstReturnColorTreePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstReturnColorTreePaths.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstReturnColorTreePaths.hpp\"\
    \n#include <map>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ first_return_color_tree_paths(const std::vector<int>& parent,const std::vector<int>&\
    \ color) {\n    using namespace transport_detail;\n    Tree t(parent); check(color.size()==parent.size());\n\
    \    std::vector<std::map<int,U>> m(t.n);\n    U ans=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it;\n        for(int w:t.child[v]) {\n            auto found=m[w].find(color[v]);\n\
    \            if(found!=m[w].end()){ ans+=found->second; m[w].erase(found); }\n\
    \            if(m[v].size()<m[w].size()) m[v].swap(m[w]);\n            for(auto\
    \ [c,k]:m[w]){ auto& x=m[v][c]; ans+=x*k; x+=k; }\n            m[w].clear();\n\
    \        }\n        m[v][color[v]]=1;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MarkedRoadTupleItineraries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRoadTupleItineraries.hpp.html\n\
    #line 4 \"daily/algorithm/MarkedRoadTupleItineraries.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t marked_road_tuple_itineraries(const std::vector<int>&\
    \ p,const std::vector<int>& marked,std::uint64_t k,std::uint32_t mod) {\n    using\
    \ namespace transport_detail;\n    Tree t(p); check(p.size()==marked.size() &&\
    \ mod); bits(marked);check(!marked[t.root]);\n    if(k<=1)return 0;\n    std::vector<int>\
    \ root(t.n),cnt(t.n);\n    for(int v:t.order){root[v]=(v==t.root || marked[v])?v:root[p[v]];\
    \ ++cnt[root[v]];}\n    auto pw=[&](U x) {U a=1%mod; x%=mod;for(U e=k;e;e/=2){if(e%2)a=a*x%mod;\
    \ x=x*x%mod;}return a;};\n    U ans=pw(t.n);\n    for(int s:cnt) if(s) ans=(ans+mod-pw(s))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedWeightDownchainPartition.hpp.html\n\
    #line 4 \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\n#include <optional>\n\
    #line 6 \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<int>>> bounded_weight_downchain_partition(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& w,int len,std::uint64_t\
    \ cap) {\n    using namespace transport_detail;\n    Tree t(p);check(w.size()==p.size()\
    \ && len>0);\n    for(auto x:w)check(x>0);\n    std::vector<int> reach(t.n),next(t.n,-1);std::vector<U>\
    \ before(t.n);\n    std::vector<std::pair<int,U>> stack{{t.root,0}};\n    while(!stack.empty()){\n\
    \        auto [v,s]=stack.back();stack.pop_back();\n        if(w[v]>cap)return\
    \ std::nullopt;\n        int d=t.depth[v];before[d]=s;U total=s+w[v],low=total>cap?total-cap:0;\n\
    \        int first=int(std::lower_bound(before.begin(),before.begin()+d+1,low)-before.begin());\n\
    \        reach[v]=std::max(first,d-len+1);\n        for(int u:t.child[v])stack.emplace_back(u,total);\n\
    \    }\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int\
    \ v=*it,choose=-1;\n        for(int u:t.child[v])if(reach[u]<=t.depth[v] && (choose<0\
    \ || reach[u]<reach[choose]))choose=u;\n        if(choose>=0){next[v]=choose;reach[v]=reach[choose];}\n\
    \    }\n    std::vector<std::vector<int>> paths;\n    for(int v:t.order)if(v==t.root\
    \ || next[p[v]]!=v){\n        paths.emplace_back();for(int u=v;u!=-1;u=next[u])paths.back().push_back(u);\n\
    \    }\n    return paths;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EqualXorTreeCutBudget.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorTreeCutBudget.hpp.html\n\
    #line 4 \"daily/algorithm/EqualXorTreeCutBudget.hpp\"\n\nnamespace eez::daily\
    \ {\ninline bool equal_xor_tree_cut_budget(const std::vector<int>& p,std::vector<std::uint64_t>\
    \ value,int k){\n    using namespace transport_detail;\n    Tree t(p);check(value.size()==p.size());\n\
    \    if(t.n<2 || k<2)return false;\n    U x=0;for(U z:value)x^=z;\n    if(!x)return\
    \ true;\n    if(k<3)return false;\n    int count=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;if(v==t.root)break;\n        if(value[v]==x){if(++count==2)return\
    \ true;}\n        else value[p[v]]^=value[v];\n    }\n    return false;\n}\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/MonochromeTreeFloodFlips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeTreeFloodFlips.hpp.html\n\
    #line 4 \"daily/algorithm/MonochromeTreeFloodFlips.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int monochrome_tree_flood_flips(const std::vector<int>& p,const std::vector<int>&\
    \ color) {\n    using namespace transport_detail;\n    Tree t(p);check(p.size()==color.size());bits(color);\n\
    \    std::vector<int> down(t.n);int diameter=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;\n        for(int u:t.child[v]){int z=down[u]+(color[u]!=color[v]);diameter=std::max(diameter,down[v]+z);down[v]=std::max(down[v],z);}\n\
    \    }\n    return diameter/2+diameter%2;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ObstaclePipelineLevelPlan.hpp.html\n\
    #line 4 \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\n#include <array>\n\
    #line 6 \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\n#include <string_view>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> obstacle_pipeline_level_cost(std::string_view\
    \ blocked,std::uint32_t a,std::uint32_t b){\n    using namespace transport_detail;\n\
    \    // An attainable overflowing candidate must not suppress a smaller finite\
    \ path.\n    struct Cost{bool reachable=false,overflow=false;U v=0;};\n    std::array<Cost,2>\
    \ dp{};dp[0]={true,false,b};\n    for(char x:blocked){\n        check(x=='0' ||\
    \ x=='1');std::array<Cost,2> nd{};\n        for(int i=0;i<2;++i)for(int j=0;j<2;++j){\n\
    \            if(!dp[i].reachable || (x=='1' && (i!=1 || j!=1)))continue;\n   \
    \         U inc=U(a)*(1+(i!=j))+U(b)*(1+j);\n            Cost y=dp[i];if(!y.overflow){if(inc>std::numeric_limits<U>::max()-y.v)y.overflow=true;else\
    \ y.v+=inc;}\n            if(!nd[j].reachable || (nd[j].overflow && !y.overflow)\
    \ || (!y.overflow && y.v<nd[j].v))nd[j]=y;\n        }\n        dp=nd;\n    }\n\
    \    if(!dp[0].reachable)return std::nullopt;\n    if(dp[0].overflow)throw std::overflow_error(\"\
    pipeline cost\");\n    return dp[0].v;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp.html\n\
    #line 5 \"daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t span_bounded_connected_tree_crews(const std::vector<int>&\
    \ p,const std::vector<std::int32_t>& h,std::uint32_t d,std::uint32_t mod){\n \
    \   using namespace transport_detail;\n    Tree t(p);check(h.size()==p.size()\
    \ && mod);\n    std::vector<std::vector<int>> a=t.child;\n    for(int v:t.order)if(v!=t.root)a[v].push_back(p[v]);\n\
    \    std::vector<U> ways(t.n);std::vector<std::pair<int,int>> q;U ans=0;\n   \
    \ for(int r=0;r<t.n;++r){\n        q.clear();q.emplace_back(r,-1);ways[r]=1%mod;\n\
    \        for(std::size_t i=0;i<q.size();++i){\n            auto [v,from]=q[i];\n\
    \            for(int u:a[v])if(u!=from && (h[u]>h[r] || (h[u]==h[r] && u>r)) &&\
    \ std::int64_t(h[u])-h[r]<=d){\n                q.emplace_back(u,v);ways[u]=1%mod;\n\
    \            }\n        }\n        for(auto it=q.rbegin();it!=q.rend();++it){auto\
    \ [v,from]=*it;if(from!=-1)ways[from]=ways[from]*(1+ways[v])%mod;}\n        ans=(ans+ways[r])%mod;\n\
    \    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TwoHopSubwayDistanceTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopSubwayDistanceTotal.hpp.html\n\
    #line 4 \"daily/algorithm/TwoHopSubwayDistanceTotal.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_hop_subway_distance_total(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;\n    Tree t(p);std::vector<U> sz(t.n,1);U\
    \ ans=0,odd_vertices=0,carry=0;\n    auto half_add=[&](U x){ans=add(ans,x/2);carry+=x%2;if(carry==2){ans=add(ans,1);carry=0;}};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int v=*it;odd_vertices+=t.depth[v]%2;\n\
    \        if(v!=t.root){half_add(sz[v]*(t.n-sz[v]));sz[p[v]]+=sz[v];}\n    }\n\
    \    half_add(odd_vertices*(t.n-odd_vertices));return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/AlternatingTreeTerritoryRace.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTerritoryRace.hpp.html\n\
    #line 4 \"daily/algorithm/AlternatingTreeTerritoryRace.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AlternatingTreeTerritories{int first_size,second_size;bool first_wins()const{return\
    \ first_size>second_size;}};\ninline AlternatingTreeTerritories alternating_tree_territory_race(const\
    \ std::vector<int>& p,int first,int second){\n    using namespace transport_detail;\n\
    \    Tree t(p);check(0<=first && first<t.n && 0<=second && second<t.n && first!=second);\n\
    \    auto dist=[&](int src){\n        std::vector<int> q{src},d(t.n,-1);d[src]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i){int v=q[i];\n            auto push=[&](int\
    \ u){if(u!=-1 && d[u]<0){d[u]=d[v]+1;q.push_back(u);}};\n            push(p[v]);for(int\
    \ u:t.child[v])push(u);\n        }\n        return d;\n    };\n    auto d=dist(first),e=dist(second);int\
    \ a=0;\n    for(int v=0;v<t.n;++v)a+=(d[v]<=e[v]);\n    return {a,t.n-a};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTeamGroupPairCount.hpp.html\n\
    #line 4 \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\n#include <tuple>\n\
    #line 6 \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t bipartite_team_group_pair_count(int groups,const std::vector<int>&\
    \ g,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;\n\
    \    int n=size(g.size());check(groups>=0);for(int x:g)check(0<=x && x<groups);\n\
    \    std::vector<std::vector<int>> inner(n);\n    for(auto [u,v]:edges){check(0<=u\
    \ && u<n && 0<=v && v<n);if(g[u]==g[v]){inner[u].push_back(v);inner[v].push_back(u);}}\n\
    \    std::vector<int> comp(n,-1),col(n),bad(groups);\n    for(int r=0;r<n;++r)if(comp[r]<0){\n\
    \        std::vector<int> q{r};comp[r]=r;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];for(int u:inner[v]){\n            if(comp[u]<0){comp[u]=r;col[u]=col[v]^1;q.push_back(u);}else\
    \ if(col[u]==col[v])bad[g[r]]=1;\n        }}\n    }\n    U good=0;for(int b:bad)good+=!b;U\
    \ ans=good?good*(good-1)/2:0;\n    using E=std::tuple<int,int,int,int,int>;\n\
    \    std::vector<E> sorted;\n    for(auto [u,v]:edges)if(g[u]!=g[v] && !bad[g[u]]\
    \ && !bad[g[v]]){\n        if(g[u]>g[v])std::swap(u,v);\n        sorted.emplace_back(g[u],g[v],comp[u],comp[v],1^col[u]^col[v]);\n\
    \    }\n    std::sort(sorted.begin(),sorted.end());\n    std::vector<std::vector<std::pair<int,int>>>\
    \ links(n);std::vector<int> stamp(n,-1);\n    for(std::size_t i=0;i<sorted.size();){\n\
    \        auto [a,b,c0,c1,k]=sorted[i];(void)c0;(void)c1;(void)k;\n        std::vector<int>\
    \ touched;\n        do{auto [aa,bb,u,v,rel]=sorted[i++];(void)aa;(void)bb;\n \
    \           if(links[u].empty())touched.push_back(u);\n            if(links[v].empty())touched.push_back(v);\n\
    \            links[u].emplace_back(v,rel);links[v].emplace_back(u,rel);\n    \
    \    }while(i<sorted.size() && std::get<0>(sorted[i])==a && std::get<1>(sorted[i])==b);\n\
    \        bool ok=true;\n        for(int r:touched)if(stamp[r]<0){\n          \
    \  std::vector<int> q{r};stamp[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int\
    \ v=q[j];for(auto [u,w]:links[v]){\n                int want=stamp[v]^w;if(stamp[u]<0){stamp[u]=want;q.push_back(u);}else\
    \ if(stamp[u]!=want)ok=false;\n            }}\n        }\n        if(!ok)--ans;\n\
    \        for(int v:touched){links[v].clear();stamp[v]=-1;}\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_14.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,m,k,test=1;\n    if(key==\"cf1923e\" || key==\"cf1592c\" || key==\"cf1207c\"\
    )cin>>test;\n    auto root=[&](int N,bool flagged,V&f){vector<vector<P>> g(N);int\
    \ u,v,c=0;\n        for(int j=1;j<N;++j){cin>>u>>v;--u;--v;if(flagged)cin>>c;g[u].emplace_back(v,c);g[v].emplace_back(u,c);}\n\
    \        V p(N,-1),q{0};f.assign(N,0);\n        for(size_t i=0;i<q.size();++i){int\
    \ a=q[i];for(auto[b,w]:g[a])if(b!=p[a]){p[b]=a;f[b]=w;q.push_back(b);}}\n    \
    \    return p;};\n    for(int z=0;z<test;++z){V f;\n        if(key==\"cf1923e\"\
    \ || key==\"cf734e\"){cin>>n;V c(n);for(int&x:c)cin>>x;auto p=root(n,false,f);\n\
    \            if(key==\"cf1923e\")cout<<first_return_color_tree_paths(p,c);else\
    \ cout<<monochrome_tree_flood_flips(p,c);}\n        else if(key==\"cf1139c\"){uint64_t\
    \ steps;cin>>n>>steps;auto p=root(n,true,f);cout<<marked_road_tuple_itineraries(p,f,steps,1000000007);}\n\
    \        else if(key==\"cf1059e\"){uint64_t cap;cin>>n>>k>>cap;vector<uint32_t>w(n);for(auto&x:w)cin>>x;V\
    \ p(n,-1);\n            for(int v=1;v<n;++v){cin>>p[v];--p[v];}auto r=bounded_weight_downchain_partition(p,w,k,cap);cout<<(r?int(r->size()):-1);}\n\
    \        else if(key==\"cf1592c\"){cin>>n>>k;vector<uint64_t>a(n);for(auto&x:a)cin>>x;auto\
    \ p=root(n,false,f);cout<<(equal_xor_tree_cut_budget(p,a,k)?\"YES\":\"NO\");}\n\
    \        else if(key==\"cf1207c\"){uint32_t a,b;string s;cin>>n>>a>>b>>s;cout<<*obstacle_pipeline_level_cost(s,a,b);}\n\
    \        else if(key==\"cf486d\"){uint32_t d;cin>>d>>n;vector<int32_t>h(n);for(auto&x:h)cin>>x;auto\
    \ p=root(n,false,f);cout<<span_bounded_connected_tree_crews(p,h,d,1000000007);}\n\
    \        else if(key==\"cf1060e\"){cin>>n;cout<<two_hop_subway_distance_total(root(n,false,f));}\n\
    \        else if(key==\"abc067_d\"){cin>>n;auto p=root(n,false,f);cout<<(alternating_tree_territory_race(p,0,n-1).first_wins()?\"\
    Fennec\":\"Snuke\");}\n        else if(key==\"cf1444c\"){cin>>n>>m>>k;V g(n);for(int&v:g){cin>>v;--v;}vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<bipartite_team_group_pair_count(k,g,e);}\n\
    \        else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
  code: "#include \"daily/algorithm/FirstReturnColorTreePaths.hpp\"\n#include \"daily/algorithm/MarkedRoadTupleItineraries.hpp\"\
    \n#include \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\n#include \"\
    daily/algorithm/EqualXorTreeCutBudget.hpp\"\n#include \"daily/algorithm/MonochromeTreeFloodFlips.hpp\"\
    \n#include \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\n#include \"daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\"\
    \n#include \"daily/algorithm/TwoHopSubwayDistanceTotal.hpp\"\n#include \"daily/algorithm/AlternatingTreeTerritoryRace.hpp\"\
    \n#include \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <string>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using P=pair<int,int>;\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    string key=argv[1];int n,m,k,test=1;\n    if(key==\"cf1923e\" || key==\"\
    cf1592c\" || key==\"cf1207c\")cin>>test;\n    auto root=[&](int N,bool flagged,V&f){vector<vector<P>>\
    \ g(N);int u,v,c=0;\n        for(int j=1;j<N;++j){cin>>u>>v;--u;--v;if(flagged)cin>>c;g[u].emplace_back(v,c);g[v].emplace_back(u,c);}\n\
    \        V p(N,-1),q{0};f.assign(N,0);\n        for(size_t i=0;i<q.size();++i){int\
    \ a=q[i];for(auto[b,w]:g[a])if(b!=p[a]){p[b]=a;f[b]=w;q.push_back(b);}}\n    \
    \    return p;};\n    for(int z=0;z<test;++z){V f;\n        if(key==\"cf1923e\"\
    \ || key==\"cf734e\"){cin>>n;V c(n);for(int&x:c)cin>>x;auto p=root(n,false,f);\n\
    \            if(key==\"cf1923e\")cout<<first_return_color_tree_paths(p,c);else\
    \ cout<<monochrome_tree_flood_flips(p,c);}\n        else if(key==\"cf1139c\"){uint64_t\
    \ steps;cin>>n>>steps;auto p=root(n,true,f);cout<<marked_road_tuple_itineraries(p,f,steps,1000000007);}\n\
    \        else if(key==\"cf1059e\"){uint64_t cap;cin>>n>>k>>cap;vector<uint32_t>w(n);for(auto&x:w)cin>>x;V\
    \ p(n,-1);\n            for(int v=1;v<n;++v){cin>>p[v];--p[v];}auto r=bounded_weight_downchain_partition(p,w,k,cap);cout<<(r?int(r->size()):-1);}\n\
    \        else if(key==\"cf1592c\"){cin>>n>>k;vector<uint64_t>a(n);for(auto&x:a)cin>>x;auto\
    \ p=root(n,false,f);cout<<(equal_xor_tree_cut_budget(p,a,k)?\"YES\":\"NO\");}\n\
    \        else if(key==\"cf1207c\"){uint32_t a,b;string s;cin>>n>>a>>b>>s;cout<<*obstacle_pipeline_level_cost(s,a,b);}\n\
    \        else if(key==\"cf486d\"){uint32_t d;cin>>d>>n;vector<int32_t>h(n);for(auto&x:h)cin>>x;auto\
    \ p=root(n,false,f);cout<<span_bounded_connected_tree_crews(p,h,d,1000000007);}\n\
    \        else if(key==\"cf1060e\"){cin>>n;cout<<two_hop_subway_distance_total(root(n,false,f));}\n\
    \        else if(key==\"abc067_d\"){cin>>n;auto p=root(n,false,f);cout<<(alternating_tree_territory_race(p,0,n-1).first_wins()?\"\
    Fennec\":\"Snuke\");}\n        else if(key==\"cf1444c\"){cin>>n>>m>>k;V g(n);for(int&v:g){cin>>v;--v;}vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<bipartite_team_group_pair_count(k,g,e);}\n\
    \        else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
  dependsOn:
  - daily/algorithm/FirstReturnColorTreePaths.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/MarkedRoadTupleItineraries.hpp
  - daily/algorithm/BoundedWeightDownchainPartition.hpp
  - daily/algorithm/EqualXorTreeCutBudget.hpp
  - daily/algorithm/MonochromeTreeFloodFlips.hpp
  - daily/algorithm/ObstaclePipelineLevelPlan.hpp
  - daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
  - daily/algorithm/TwoHopSubwayDistanceTotal.hpp
  - daily/algorithm/AlternatingTreeTerritoryRace.hpp
  - daily/algorithm/BipartiteTeamGroupPairCount.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_14.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_14.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_14.cpp
- /library/tests/sequence_transport/official2_14.cpp.html
title: tests/sequence_transport/official2_14.cpp
---
