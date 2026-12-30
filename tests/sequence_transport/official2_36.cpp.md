---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CommonForestRoadAugmentations.hpp
    title: "\u4E8C\u68EE\u6797\u306E\u4E21\u65B9\u3092\u975E\u5DE1\u56DE\u306B\u4FDD\
      \u3064\u6700\u5927\u5171\u901A\u8FBA\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/DailyLeafDistanceReattachments.hpp
    title: "\u8FBA\u4E00\u7AEF\u306E\u4ED8\u3051\u66FF\u3048\u5217\u3067\u6307\u5B9A\
      \u8449\u9593\u8DDD\u96E2\u3092\u5B9F\u73FE\u3059\u308B\u6728\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/JumpAndSlideDepthItinerary.hpp
    title: "\u4F4D\u7F6E\u5225\u306E\u8DF3\u8E8D\u5E45\u3068\u7740\u5730\u5F8C\u5F37\
      \u5236\u9077\u79FB\u306E\u6700\u77ED\u5230\u9054\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MaximumRouteLabelMultiplicity.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u6B69\u9053\u306E\u540C\u4E00\u9802\u70B9\
      \u30E9\u30D9\u30EB\u6700\u5927\u51FA\u73FE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NearestCompatibleUpstreamStations.hpp
    title: "\u9802\u70B9\u578B\u306E\u4E92\u63DB\u8868\u306B\u3088\u308B\u5404\u9802\
      \u70B9\u306E\u6700\u8FD1\u508D\u53B3\u5BC6\u7956\u5148"
  - icon: ':warning:'
    path: daily/algorithm/OneWayTravelClassObservations.hpp
    title: "\u6839\u4ED8\u304D\u6728\u306E\u7D4C\u8DEF\u3054\u3068\u306E\u4E8C\u7A2E\
      \u4EBA\u6570\u5DEE\u3068\u7247\u65B9\u5411\u7A2E\u5225\u5909\u66F4\u306E\u6574\
      \u5408\u6027"
  - icon: ':warning:'
    path: daily/algorithm/ThreeEdgeJourneyStationScore.hpp
    title: "\u9577\u30553\u306E\u5358\u7D14\u8DEF\u306E\u6700\u5927\u9802\u70B9\u91CD\
      \u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/TreePathsWithOneInspectionStop.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u3092\u3061\u3087\u3046\u3069\u4E00\u3064\u542B\
      \u3080\u6728\u306E\u9802\u70B9\u5BFE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoPassTreePaintingTour.hpp
    title: "\u4E8C\u70B9\u306E\u540C\u6642\u79FB\u52D5\u306B\u3088\u308B\u5148\u884C\
      \u8A2A\u554F\u5236\u7D04\u4ED8\u304D\u6728\u5168\u9802\u70B9\u5DE1\u56DE"
  - icon: ':warning:'
    path: daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
    title: "\u6240\u5C5E\u96C6\u5408\u3054\u3068\u306E\u91CD\u307F0\u9023\u7D50\u6027\
      \u5224\u5B9A\u3068\u7E2E\u7D04\u30B0\u30E9\u30D5\u306E\u5168\u5BFE\u6700\u77ED\
      \u8DEF"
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
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CommonForestRoadAugmentations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/CommonForestRoadAugmentations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/CommonForestRoadAugmentations.hpp\"\
    \n\nnamespace eez::daily {\nstruct CommonForestRoadAugmentations {\n    using\
    \ Edge=std::pair<int,int>;\n    static std::vector<Edge> maximum(int n,const std::vector<Edge>&\
    \ first,const std::vector<Edge>& second) {\n        using namespace transport_detail;check(n>=1);UnionFind\
    \ a(n),b(n);\n        auto init=[&](UnionFind& f,const auto& e){for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);check(f.merge(u,v));}};\n\
    \        init(a,first);init(b,second);std::vector<Edge> added;\n        auto link=[&](int\
    \ u,int v){a.merge(u,v);b.merge(u,v);added.emplace_back(u,v);};\n        for(int\
    \ v=1;v<n;++v)if(!a.same(0,v)&&!b.same(0,v))link(0,v);\n        std::vector<int>x,y;for(int\
    \ v=0;v<n;++v){if(a.leader(v)==v&&!a.same(v,0))x.push_back(v);if(b.leader(v)==v&&!b.same(v,0))y.push_back(v);}\n\
    \        for(std::size_t i=0;i<std::min(x.size(),y.size());++i)link(x[i],y[i]);\n\
    \        return added;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/JumpAndSlideDepthItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/JumpAndSlideDepthItinerary.hpp.html\n\
    #line 4 \"daily/algorithm/JumpAndSlideDepthItinerary.hpp\"\n#include <set>\n#include\
    \ <optional>\n\nnamespace eez::daily {\nstruct JumpAndSlideDepthItinerary {\n\
    \    static std::optional<std::vector<int>> shortest(const std::vector<int>& up,const\
    \ std::vector<int>& slip) {\n        using namespace transport_detail;check(up.size()==slip.size()&&!up.empty());int\
    \ n=size(up.size())-1;\n        std::set<int> unseen;for(int i=0;i<=n;++i){check(0<=up[i]&&up[i]<=i&&0<=slip[i]&&slip[i]<=n-i);unseen.insert(i);}check(slip[0]==0);\n\
    \        std::vector<int> from(n+1,-1),landing(n+1),q{n};from[n]=n;\n        for(std::size_t\
    \ i=0;i<q.size()&&from[0]<0;++i){int v=q[i];auto it=unseen.lower_bound(v-up[v]);\n\
    \            while(it!=unseen.end()&&*it<=v){int j=*it;it=unseen.erase(it);int\
    \ u=j+slip[j];if(from[u]<0){from[u]=v;landing[u]=j;q.push_back(u);}}}\n      \
    \  if(from[0]<0)return std::nullopt;\n        std::vector<int> path;for(int v=0;v!=n;v=from[v])path.push_back(landing[v]);\n\
    \        std::reverse(path.begin(),path.end());return path;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DailyLeafDistanceReattachments.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyLeafDistanceReattachments.hpp.html\n\
    #line 5 \"daily/algorithm/DailyLeafDistanceReattachments.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DailyLeafDistanceReattachments {\n    struct Day {int leaf,before,after;};struct\
    \ Plan {std::vector<std::pair<int,int>> edges;std::vector<Day> days;};\n    static\
    \ Plan build(int n,const std::vector<int>& distances) {\n        using namespace\
    \ transport_detail;check(n>=3);Plan p;for(int i=1;i<n;++i)p.edges.emplace_back(i-1,i);\n\
    \        int attached=n-2;for(int d:distances){check(d>=2&&d<n);if(attached==d-1)p.days.push_back({-1,-1,-1});\n\
    \            else {p.days.push_back({n-1,attached,d-1});attached=d-1;}}\n    \
    \    return p;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoPassTreePaintingTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPassTreePaintingTour.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily::transport_detail\
    \ {\nstruct TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/TwoPassTreePaintingTour.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoPassTreePaintingTour {\n    static std::int64_t minimum(const std::vector<int>&\
    \ parent,int a,int b) {\n        using namespace transport_detail;Tree t(parent);check(b>=0&&b<t.n);auto\
    \ d=tree_hops(t,parent,a).distance;\n        int h=d[b]/2+d[b]%2,c=b;for(int j=0;j<h;++j){int\
    \ next=parent[c];\n            if(next<0||d[next]>=d[c]){next=-1;for(int u:t.child[c])if(d[u]<d[c]){next=u;break;}}\n\
    \            c=next;}\n        auto e=tree_hops(t,parent,c).distance;return 2LL*(t.n-1)+h-*std::max_element(e.begin(),e.end());\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeEdgeJourneyStationScore.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeEdgeJourneyStationScore.hpp.html\n\
    #line 4 \"daily/algorithm/ThreeEdgeJourneyStationScore.hpp\"\n#include <array>\n\
    #line 7 \"daily/algorithm/ThreeEdgeJourneyStationScore.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ThreeEdgeJourneyStationScore {\n    struct Result {std::int64_t score;std::array<int,4>\
    \ stops;};\n    static std::optional<Result> best(const std::vector<std::int32_t>&\
    \ weight,const std::vector<std::pair<int,int>>& roads) {\n        using namespace\
    \ transport_detail;int n=size(weight.size());std::vector<std::array<int,3>> adj(n,{-1,-1,-1});\n\
    \        auto keep=[&](int u,int v){auto& top=adj[u];if(std::find(top.begin(),top.end(),v)!=top.end())return;\n\
    \            for(int& x:top)if(x<0||weight[v]>weight[x]){std::swap(x,v);if(v<0)break;}};\n\
    \        for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);keep(a,b);keep(b,a);}\n\
    \        std::optional<Result> r;for(auto [b,c]:roads)for(int a:adj[b])if(a>=0&&a!=c)\n\
    \            for(int d:adj[c])if(d>=0&&d!=a&&d!=b){std::int64_t sum=std::int64_t(weight[a])+weight[b]+weight[c]+weight[d];\n\
    \                if(!r||sum>r->score)r=Result{sum,{a,b,c,d}};}\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreePathsWithOneInspectionStop.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathsWithOneInspectionStop.hpp.html\n\
    #line 5 \"daily/algorithm/TreePathsWithOneInspectionStop.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TreePathsWithOneInspectionStop {\n    static std::uint64_t count(const\
    \ std::vector<int>& p,const std::vector<int>& mark) {\n        using namespace\
    \ transport_detail;Tree t(p);check(p.size()==mark.size());bits(mark);std::vector<std::array<U,2>>\
    \ f(t.n);U answer=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;f[v][mark[v]]=1;for(int u:t.child[v]){\n            auto [a,b]=f[u];answer+=f[v][0]*b+f[v][1]*a;\n\
    \            if(mark[v])f[v][1]+=a;else{f[v][0]+=a;f[v][1]+=b;}}}\n        return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NearestCompatibleUpstreamStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestCompatibleUpstreamStations.hpp.html\n\
    #line 5 \"daily/algorithm/NearestCompatibleUpstreamStations.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct NearestCompatibleUpstreamStations {\n    static std::vector<int>\
    \ find(const std::vector<int>& p,const std::vector<int>& type,const std::vector<std::vector<int>>&\
    \ allowed) {\n        using namespace transport_detail;Tree t(p);int c=size(allowed.size());check(type.size()==p.size());\n\
    \        for(const auto& row:allowed){check(size(row.size())==c);bits(row);}for(int\
    \ x:type)check(0<=x&&x<c);\n        std::vector<int> active(c,-1),result(t.n,-1),old(t.n);\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto\
    \ [v,exit]=stack.back();stack.pop_back();int k=type[v];\n            if(exit){active[k]=old[v];continue;}int\
    \ best=-1;\n            for(int j=0;j<c;++j)if(allowed[k][j]&&active[j]>=0&&(best<0||t.depth[active[j]]>t.depth[best]))best=active[j];\n\
    \            result[v]=best;old[v]=active[k];active[k]=v;stack.emplace_back(v,true);for(int\
    \ u:t.child[v])stack.emplace_back(u,false);}\n        return result;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MaximumRouteLabelMultiplicity.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumRouteLabelMultiplicity.hpp.html\n\
    #line 6 \"daily/algorithm/MaximumRouteLabelMultiplicity.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MaximumRouteLabelMultiplicity {\n    static std::optional<int> value(const\
    \ std::vector<int>& label,const std::vector<std::pair<int,int>>& arc) {\n    \
    \    using namespace transport_detail;int n=size(label.size());size(arc.size());std::vector<std::vector<int>>\
    \ out(n);std::vector<int> deg(n);\n        for(auto [u,v]:arc){check(u>=0&&u<n&&v>=0&&v<n);out[u].push_back(v);++deg[v];}\n\
    \        std::vector<int> order;for(int v=0;v<n;++v)if(!deg[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int u:out[order[i]])if(!--deg[u])order.push_back(u);\n\
    \        if(size(order.size())!=n)return std::nullopt;\n        auto colors=label;std::sort(colors.begin(),colors.end());colors.erase(std::unique(colors.begin(),colors.end()),colors.end());\n\
    \        int best=0;for(int c:colors){std::vector<int>d(n);for(int v:order){d[v]+=label[v]==c;best=std::max(best,d[v]);for(int\
    \ u:out[v])d[u]=std::max(d[u],d[v]);}}\n        return best;\n    }\n};\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/OneWayTravelClassObservations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTravelClassObservations.hpp.html\n\
    #line 5 \"daily/algorithm/OneWayTravelClassObservations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OneWayTravelClassObservations {\n    static std::optional<std::vector<std::uint64_t>>\
    \ reconcile(const std::vector<int>& p,const std::vector<std::uint32_t>& home,const\
    \ std::vector<std::int64_t>& diff) {\n        using namespace transport_detail;Tree\
    \ t(p);check(home.size()==p.size()&&diff.size()==p.size());std::vector<U> total(home.begin(),home.end()),good(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;U demand=0;for(int\
    \ u:t.child[v]){total[v]+=total[u];demand+=good[u];}\n            auto s=static_cast<std::int64_t>(total[v]),h=diff[v];if(h\
    \ < -s||h>s)return std::nullopt;\n            U twice=h<0?total[v]-static_cast<U>(-h):total[v]+static_cast<U>(h);\n\
    \            if(twice%2||twice/2<demand)return std::nullopt;\n            good[v]=twice/2;}\n\
    \        return good;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp.html\n\
    #line 6 \"daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ZeroFareInterchangeZoneMatrix {\n    struct Road {int u,v;std::uint32_t\
    \ fare;};\n    using Matrix=std::vector<std::vector<std::int64_t>>;\n    static\
    \ std::optional<Matrix> build(const std::vector<int>& zone,int k,const std::vector<Road>&\
    \ e) {\n        using namespace transport_detail;int n=size(zone.size());check(k>0&&k<=n);UnionFind\
    \ f(n);for(int z:zone)check(0<=z&&z<k);\n        for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(!w)f.merge(u,v);}\n\
    \        std::vector<int> rep(k,-1);bool ok=true;for(int v=0;v<n;++v){int& r=rep[zone[v]];if(r<0)r=v;else\
    \ if(!f.same(r,v))ok=false;}\n        check(std::find(rep.begin(),rep.end(),-1)==rep.end());if(!ok)return\
    \ std::nullopt;\n        Matrix d(k,std::vector<std::int64_t>(k,-1));for(int i=0;i<k;++i)d[i][i]=0;\n\
    \        for(auto [u,v,w]:e){int a=zone[u],b=zone[v];if(d[a][b]<0||w<d[a][b])d[a][b]=d[b][a]=w;}\n\
    \        for(int t=0;t<k;++t)for(int i=0;i<k;++i)if(d[i][t]>=0)for(int j=0;j<k;++j)if(d[t][j]>=0){\n\
    \            U x=static_cast<U>(d[i][t])+static_cast<U>(d[t][j]);if(x<=static_cast<U>(std::numeric_limits<std::int64_t>::max())&&(d[i][j]<0||x<static_cast<U>(d[i][j])))d[i][j]=static_cast<std::int64_t>(x);}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_36.cpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;using E=pair<int,int>;int I(){int v;cin>>v;return\
    \ v;}\nvector<E> roads(int m,int base){vector<E>e(m);for(auto&[a,b]:e){a=I()-base;b=I()-base;}return\
    \ e;}\nvector<int> tree(int n,int base){vector<vector<int>>g(n);for(auto [u,v]:roads(n-1,base)){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return\
    \ p;}\nint main(int argc,char** argv){if(argc!=2)return 2;string id=argv[1];int\
    \ n=I();\nif(id==\"cf1559d2\"){int m1=I(),m2=I();auto a=roads(m1,1),b=roads(m2,1);auto\
    \ e=CommonForestRoadAugmentations::maximum(n,a,b);cout<<e.size()<<'\\n';for(auto\
    \ [u,v]:e)cout<<u+1<<' '<<v+1<<'\\n';}\nelse if(id==\"cf1602d\"){vector<int>a(n+1),b(n+1);for(int\
    \ i=1;i<=n;++i)a[i]=I();for(int i=1;i<=n;++i)b[i]=I();auto z=JumpAndSlideDepthItinerary::shortest(a,b);if(!z)cout<<-1;else\
    \ {cout<<z->size()<<'\\n';for(int x:*z)cout<<x<<' ';}}\nelse if(id==\"cf1899f\"\
    ){while(n--){int v=I(),q=I();vector<int>d(q);for(int& x:d)x=I();auto z=DailyLeafDistanceReattachments::build(v,d);for(auto\
    \ [a,b]:z.edges)cout<<a+1<<' '<<b+1<<'\\n';for(auto [u,a,b]:z.days)if(u<0)cout<<\"\
    -1 -1 -1\\n\";else cout<<u+1<<' '<<a+1<<' '<<b+1<<'\\n';}}\nelse if(id==\"cf1975d\"\
    ){while(n--){int v=I(),a=I()-1,b=I()-1;auto p=tree(v,1);cout<<TwoPassTreePaintingTour::minimum(p,a,b)<<'\\\
    n';}}\nelse if(id==\"cf400d\"){int m=I(),k=I();vector<int>z;for(int i=0;i<k;++i){int\
    \ c=I();while(c--)z.push_back(i);}vector<ZeroFareInterchangeZoneMatrix::Road>e(m);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto\
    \ r=ZeroFareInterchangeZoneMatrix::build(z,k,e);if(!r)cout<<\"No\";else{cout<<\"\
    Yes\\n\";for(auto&row:*r){for(auto w:row)cout<<w<<' ';cout<<'\\n';}}}\nelse if(id==\"\
    lc2242\"){int m=I();vector<int32_t>w(n);for(auto&x:w)x=I();auto e=roads(m,0);auto\
    \ z=ThreeEdgeJourneyStationScore::best(w,e);cout<<(z?z->score:-1);}\nelse if(id==\"\
    lc2867\"){vector<int>prime(n+1,1);prime[0]=prime[1]=0;for(int i=2;i<=n/i;++i)if(prime[i])for(int\
    \ j=i*i;j<=n;j+=i)prime[j]=0;prime.erase(prime.begin());auto p=tree(n,1);cout<<TreePathsWithOneInspectionStop::count(p,prime);}\n\
    else if(id==\"lc1766\"){vector<int>type(n);for(int&x:type)x=I();vector<vector<int>>ok(51,vector<int>(51));for(int\
    \ a=1;a<=50;++a)for(int b=1;b<=50;++b)ok[a][b]=gcd(a,b)==1;auto p=tree(n,0);for(int\
    \ v:NearestCompatibleUpstreamStations::find(p,type,ok))cout<<v<<' ';}\nelse if(id==\"\
    cf919d\"){int m=I();string s;cin>>s;vector<int>label(s.begin(),s.end());auto e=roads(m,1);cout<<MaximumRouteLabelMultiplicity::value(label,e).value_or(-1);}\n\
    else if(id==\"cf1388c\"){while(n--){int v=I();I();vector<uint32_t>home(v);vector<int64_t>h(v);for(auto&x:home)cin>>x;for(auto&x:h)cin>>x;auto\
    \ p=tree(v,1);cout<<(OneWayTravelClassObservations::reconcile(p,home,h)?\"YES\"\
    :\"NO\")<<'\\n';}}\nelse return 3;\n}\n"
  code: '#include "daily/algorithm/CommonForestRoadAugmentations.hpp"

    #include "daily/algorithm/JumpAndSlideDepthItinerary.hpp"

    #include "daily/algorithm/DailyLeafDistanceReattachments.hpp"

    #include "daily/algorithm/TwoPassTreePaintingTour.hpp"

    #include "daily/algorithm/ThreeEdgeJourneyStationScore.hpp"

    #include "daily/algorithm/TreePathsWithOneInspectionStop.hpp"

    #include "daily/algorithm/NearestCompatibleUpstreamStations.hpp"

    #include "daily/algorithm/MaximumRouteLabelMultiplicity.hpp"

    #include "daily/algorithm/OneWayTravelClassObservations.hpp"

    #include "daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp"

    #include <iostream>

    #include <numeric>

    #include <string>

    using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int
    v;cin>>v;return v;}

    vector<E> roads(int m,int base){vector<E>e(m);for(auto&[a,b]:e){a=I()-base;b=I()-base;}return
    e;}

    vector<int> tree(int n,int base){vector<vector<int>>g(n);for(auto [u,v]:roads(n-1,base)){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t
    i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return
    p;}

    int main(int argc,char** argv){if(argc!=2)return 2;string id=argv[1];int n=I();

    if(id=="cf1559d2"){int m1=I(),m2=I();auto a=roads(m1,1),b=roads(m2,1);auto e=CommonForestRoadAugmentations::maximum(n,a,b);cout<<e.size()<<''\n'';for(auto
    [u,v]:e)cout<<u+1<<'' ''<<v+1<<''\n'';}

    else if(id=="cf1602d"){vector<int>a(n+1),b(n+1);for(int i=1;i<=n;++i)a[i]=I();for(int
    i=1;i<=n;++i)b[i]=I();auto z=JumpAndSlideDepthItinerary::shortest(a,b);if(!z)cout<<-1;else
    {cout<<z->size()<<''\n'';for(int x:*z)cout<<x<<'' '';}}

    else if(id=="cf1899f"){while(n--){int v=I(),q=I();vector<int>d(q);for(int& x:d)x=I();auto
    z=DailyLeafDistanceReattachments::build(v,d);for(auto [a,b]:z.edges)cout<<a+1<<''
    ''<<b+1<<''\n'';for(auto [u,a,b]:z.days)if(u<0)cout<<"-1 -1 -1\n";else cout<<u+1<<''
    ''<<a+1<<'' ''<<b+1<<''\n'';}}

    else if(id=="cf1975d"){while(n--){int v=I(),a=I()-1,b=I()-1;auto p=tree(v,1);cout<<TwoPassTreePaintingTour::minimum(p,a,b)<<''\n'';}}

    else if(id=="cf400d"){int m=I(),k=I();vector<int>z;for(int i=0;i<k;++i){int c=I();while(c--)z.push_back(i);}vector<ZeroFareInterchangeZoneMatrix::Road>e(m);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto
    r=ZeroFareInterchangeZoneMatrix::build(z,k,e);if(!r)cout<<"No";else{cout<<"Yes\n";for(auto&row:*r){for(auto
    w:row)cout<<w<<'' '';cout<<''\n'';}}}

    else if(id=="lc2242"){int m=I();vector<int32_t>w(n);for(auto&x:w)x=I();auto e=roads(m,0);auto
    z=ThreeEdgeJourneyStationScore::best(w,e);cout<<(z?z->score:-1);}

    else if(id=="lc2867"){vector<int>prime(n+1,1);prime[0]=prime[1]=0;for(int i=2;i<=n/i;++i)if(prime[i])for(int
    j=i*i;j<=n;j+=i)prime[j]=0;prime.erase(prime.begin());auto p=tree(n,1);cout<<TreePathsWithOneInspectionStop::count(p,prime);}

    else if(id=="lc1766"){vector<int>type(n);for(int&x:type)x=I();vector<vector<int>>ok(51,vector<int>(51));for(int
    a=1;a<=50;++a)for(int b=1;b<=50;++b)ok[a][b]=gcd(a,b)==1;auto p=tree(n,0);for(int
    v:NearestCompatibleUpstreamStations::find(p,type,ok))cout<<v<<'' '';}

    else if(id=="cf919d"){int m=I();string s;cin>>s;vector<int>label(s.begin(),s.end());auto
    e=roads(m,1);cout<<MaximumRouteLabelMultiplicity::value(label,e).value_or(-1);}

    else if(id=="cf1388c"){while(n--){int v=I();I();vector<uint32_t>home(v);vector<int64_t>h(v);for(auto&x:home)cin>>x;for(auto&x:h)cin>>x;auto
    p=tree(v,1);cout<<(OneWayTravelClassObservations::reconcile(p,home,h)?"YES":"NO")<<''\n'';}}

    else return 3;

    }

    '
  dependsOn:
  - daily/algorithm/CommonForestRoadAugmentations.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/JumpAndSlideDepthItinerary.hpp
  - daily/algorithm/DailyLeafDistanceReattachments.hpp
  - daily/algorithm/TwoPassTreePaintingTour.hpp
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/ThreeEdgeJourneyStationScore.hpp
  - daily/algorithm/TreePathsWithOneInspectionStop.hpp
  - daily/algorithm/NearestCompatibleUpstreamStations.hpp
  - daily/algorithm/MaximumRouteLabelMultiplicity.hpp
  - daily/algorithm/OneWayTravelClassObservations.hpp
  - daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_36.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_36.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_36.cpp
- /library/tests/sequence_transport/official2_36.cpp.html
title: tests/sequence_transport/official2_36.cpp
---
