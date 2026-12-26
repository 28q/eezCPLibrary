---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowLinePopulation.hpp
    title: "\u77E2\u5370\u306B\u5F93\u3063\u3066\u52D5\u304F\u5168\u54E1\u306E\u6709\
      \u9650\u6642\u523B\u306E\u4EBA\u53E3\u5206\u5E03"
  - icon: ':warning:'
    path: daily/algorithm/BreedCompatibleLineRelay.hpp
    title: "\u7A2E\u985E\u3054\u3068\u306E\u4F1D\u9054\u5236\u9650\u306E\u4E0B\u3067\
      \u4E00\u5217\u306E\u53D7\u53D6\u4EBA\u3078\u6700\u5C11\u6642\u9593\u3067\u4F1D\
      \u8A00\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ContestedPasturePlacement.hpp
    title: "\u7AF6\u5408\u3059\u308B\u56FA\u5B9A\u62E0\u70B9\u3088\u308A\u8FD1\u304F\
      \u306A\u308B\u3088\u3046\u65B0\u62E0\u70B9\u3092\u7F6E\u3044\u3066\u7372\u5F97\
      \u91CF\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DirectoryBaseTypingCost.hpp
    title: "\u5168\u30D5\u30A1\u30A4\u30EB\u3078\u306E\u76F8\u5BFE\u30D1\u30B9\u5165\
      \u529B\u304C\u6700\u3082\u77ED\u3044\u958B\u59CB\u30C7\u30A3\u30EC\u30AF\u30C8\
      \u30EA\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/FirstCircularRelayTimes.hpp
    title: "\u74B0\u72B6\u306B\u6E21\u3059\u54C1\u7269\u3092\u5404\u90FD\u5E02\u304C\
      \u521D\u3081\u3066\u53D7\u3051\u53D6\u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/FreeEndpointRequiredCityTour.hpp
    title: "\u59CB\u7D42\u70B9\u3092\u81EA\u7531\u306B\u9078\u3073\u6307\u5B9A\u90FD\
      \u5E02\u3092\u3059\u3079\u3066\u901A\u308B\u6700\u77ED\u306E\u8A2A\u554F\u5217"
  - icon: ':warning:'
    path: daily/algorithm/MinimumTraversalPotionRoute.hpp
    title: "\u6700\u5C11\u56DE\u6570\u3067\u6728\u5168\u4F53\u3092\u8E0F\u7834\u3057\
      \u5404\u56DE\u9650\u5B9A\u306E\u85AC\u3092\u6700\u591A\u56DE\u53CE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OppositeParityJumpDistance.hpp
    title: "\u5404\u5730\u70B9\u304B\u3089\u6307\u5B9A\u5E45\u305A\u3064\u5DE6\u53F3\
      \u306B\u8DF3\u3073\u7570\u306A\u308B\u5076\u5947\u307E\u3067\u6700\u77ED\u4F55\
      \u624B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/TwoNewBarnLinks.hpp
    title: "\u756A\u53F7\u5DEE\u4E8C\u4E57\u306E\u9053\u8DEF\u3092\u4E8C\u672C\u307E\
      \u3067\u65B0\u8A2D\u3057\u3066\u4E8C\u3064\u306E\u8FB2\u5834\u3092\u7D50\u3076"
  - icon: ':warning:'
    path: daily/algorithm/WeightedBarnExitMeetings.hpp
    title: "\u534A\u5206\u306E\u91CD\u91CF\u304C\u51FA\u53E3\u306B\u7740\u304F\u307E\
      \u3067\u306B\u8D77\u304D\u308B\u884C\u304D\u9055\u3044\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
  bundledCode: "#line 2 \"daily/algorithm/FirstCircularRelayTimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCircularRelayTimes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstCircularRelayTimes.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint64_t> first_circular_relay_times(std::span<const\
    \ std::uint64_t>delivery,std::span<const std::uint64_t>forward){\n    using namespace\
    \ transport_detail;check(delivery.size()==forward.size());std::vector<U>d(delivery.begin(),delivery.end());\n\
    \    for(int pass=0;pass<2;++pass)for(std::size_t i=0;i<d.size();++i){auto j=i+1==d.size()?0:i+1;\n\
    \        if(d[i]<=std::numeric_limits<U>::max()-forward[i])d[j]=std::min(d[j],d[i]+forward[i]);}\n\
    \    return d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FreeEndpointRequiredCityTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeEndpointRequiredCityTour.hpp.html\n\
    #line 4 \"daily/algorithm/FreeEndpointRequiredCityTour.hpp\"\n#include <bit>\n\
    #include <queue>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::int64_t,std::vector<int>>> required_city_tour(int\
    \ n,std::span<const std::pair<int,int>>roads,std::span<const int>required){\n\
    \    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<int>r;std::vector<bool>seen(n);for(int u:required){check(u>=0&&u<n);if(!seen[u]){seen[u]=true;r.push_back(u);}}\n\
    \    using A=std::pair<std::int64_t,std::vector<int>>;int k=size(r.size());if(!k)return\
    \ A{};if(k>20)throw std::length_error(\"required-city tour supports 20 terminals\"\
    );\n    std::vector<std::vector<int>>ds(k,std::vector<int>(k));for(int i=0;i<k;++i){std::vector<int>d(n,-1);std::queue<int>q;q.push(r[i]);d[r[i]]=0;\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n\
    \        for(int j=0;j<k;++j){if(d[r[j]]<0)return {};ds[i][j]=d[r[j]];}}\n   \
    \ unsigned all=(1u<<k)-1;constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>dp((std::size_t(all)+1)*k,hi);\n\
    \    auto at=[&](unsigned m,int i)->std::int64_t&{return dp[std::size_t(m)*k+i];};\n\
    \    for(int i=0;i<k;++i)at(1u<<i,i)=0;\n    for(unsigned m=1;m<=all;++m)for(unsigned\
    \ p=m;p;p&=p-1){int i=std::countr_zero(p);if(at(m,i)==hi)continue;\n        for(unsigned\
    \ v=all^m;v;v&=v-1){int j=std::countr_zero(v);auto&x=at(m|(1u<<j),j);x=std::min(x,at(m,i)+ds[i][j]);}}\n\
    \    int last=0;for(int i=1;i<k;++i)if(at(all,i)<at(all,last))last=i;\n    A ans{at(all,last),{}};unsigned\
    \ m=all;while(m){ans.second.push_back(r[last]);auto cost=at(m,last);m^=1u<<last;\n\
    \        for(unsigned b=m;b;b&=b-1){int j=std::countr_zero(b);if(at(m,j)+ds[j][last]==cost){last=j;break;}}}\n\
    \    std::reverse(ans.second.begin(),ans.second.end());return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/TwoNewBarnLinks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNewBarnLinks.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/TwoNewBarnLinks.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t two_new_barn_links(int n,std::span<const\
    \ std::pair<int,int>>roads,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);UnionFind\
    \ uf(n);for(auto [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);uf.merge(u,v);}\n  \
    \  std::vector<int> id(n);for(int i=0;i<n;++i)id[i]=uf.leader(i);\n    auto costs=[&](int\
    \ root){std::vector<U>result(n,std::numeric_limits<U>::max());int last=-1;\n \
    \       for(int i=0;i<n;++i){if(id[i]==root)last=i;if(last>=0){U d=U(i-last);result[id[i]]=std::min(result[id[i]],d*d);}}\n\
    \        last=-1;for(int i=n-1;i>=0;--i){if(id[i]==root)last=i;if(last>=0){U d=U(last-i);result[id[i]]=std::min(result[id[i]],d*d);}}\n\
    \        return result;};\n    auto a=costs(id[s]),b=costs(id[t]);U ans=std::numeric_limits<U>::max();for(int\
    \ i=0;i<n;++i)if(id[i]==i)ans=std::min(ans,a[i]+b[i]);return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ContestedPasturePlacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestedPasturePlacement.hpp.html\n\
    #line 4 \"daily/algorithm/ContestedPasturePlacement.hpp\"\n#include <functional>\n\
    #line 6 \"daily/algorithm/ContestedPasturePlacement.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t contested_pasture_placement(std::vector<std::pair<std::int32_t,std::uint32_t>>\
    \ patches,\n                                                 std::vector<std::int32_t>\
    \ rivals, std::size_t k) {\n    using transport_detail::U; using transport_detail::add;\n\
    \    std::sort(patches.begin(),patches.end()); std::sort(rivals.begin(),rivals.end());\n\
    \    rivals.erase(std::unique(rivals.begin(),rivals.end()),rivals.end());\n  \
    \  if(!k) return 0;\n    std::vector<U> gain; std::size_t p=0; U group=0;\n  \
    \  if(rivals.empty()){for(auto [x,w]:patches){(void)x;group=add(group,w);}return\
    \ group;}\n    while(p<patches.size()&&patches[p].first<rivals.front()) group=add(group,patches[p++].second);\n\
    \    gain.push_back(group);\n    for(std::size_t j=0;j+1<rivals.size();++j){\n\
    \        while(p<patches.size()&&patches[p].first==rivals[j]) ++p;\n        std::size_t\
    \ start=p; U best=0,sum=0,total=0;\n        while(p<patches.size()&&patches[p].first<rivals[j+1]){\n\
    \            sum=add(sum,patches[p].second);total=add(total,patches[p].second);\n\
    \            while(2*(std::int64_t(patches[p].first)-patches[start].first)>=std::int64_t(rivals[j+1])-rivals[j])\n\
    \                sum-=patches[start++].second;\n            best=std::max(best,sum);++p;\n\
    \        }\n        gain.push_back(best);gain.push_back(total-best);\n    }\n\
    \    group=0; while(p<patches.size()){if(patches[p].first!=rivals.back()) group=add(group,patches[p].second);++p;}\n\
    \    gain.push_back(group);std::sort(gain.begin(),gain.end(),std::greater<U>{});U\
    \ ans=0;\n    for(std::size_t i=0;i<std::min(k,gain.size());++i) ans=add(ans,gain[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedBarnExitMeetings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedBarnExitMeetings.hpp.html\n\
    #line 5 \"daily/algorithm/WeightedBarnExitMeetings.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BarnWalker {std::uint32_t position,weight;int direction;};\nstruct\
    \ BarnMeetingResult {std::uint32_t time;std::uint64_t meetings;};\ninline BarnMeetingResult\
    \ weighted_barn_exit_meetings(std::uint32_t length,std::vector<BarnWalker> cows)\
    \ {\n    using namespace transport_detail;\n    std::sort(cows.begin(),cows.end(),[](auto\
    \ a,auto b){return a.position<b.position;});\n    std::vector<std::pair<std::uint32_t,int>>\
    \ event; U total=0;std::vector<std::uint32_t> right;\n    for(std::size_t i=0;i<cows.size();++i){auto\
    \ [x,w,d]=cows[i];check(w>0&&x>0&&x<length&&(d==1||d==-1)&&(!i||cows[i-1].position!=x));\n\
    \        event.emplace_back(d<0?x:length-x,d);total=add(total,w);if(d>0)right.push_back(x);}\n\
    \    std::sort(event.begin(),event.end());std::size_t a=0,b=cows.size();U gone=0;std::uint32_t\
    \ t=0;\n    for(auto [when,d]:event){gone=add(gone,d<0?cows[a++].weight:cows[--b].weight);\n\
    \        if(gone>=total/2+total%2){t=when;break;}}\n    U pairs=0;for(auto [x,w,d]:cows){(void)w;if(d>0)continue;\n\
    \        U radius=U(t)*2;auto lo=std::lower_bound(right.begin(),right.end(),x>radius?U(x)-radius:0);\n\
    \        pairs=add(pairs,static_cast<U>(std::lower_bound(right.begin(),right.end(),x)-lo));}\n\
    \    return {t,pairs};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BreedCompatibleLineRelay.hpp.html\n\
    #line 4 \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\n#include <deque>\n#line\
    \ 7 \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> breed_compatible_line_relay(const std::vector<int>&\
    \ breed,\n    const std::vector<std::vector<int>>& allowed,std::size_t max_states=5000000){\n\
    \    using namespace transport_detail;int n=size(breed.size()),k=size(allowed.size());check(n>0&&k>0);\n\
    \    for(auto& row:allowed){check(size(row.size())==k);bits(row);}for(int b:breed)check(b>=0&&b<k);\n\
    \    if(n==1)return 0;\n    if(static_cast<std::size_t>(n)>max_states/static_cast<std::size_t>(k))throw\
    \ std::length_error(\"relay states\");\n    auto idx=[n](int b,int p){return static_cast<std::size_t>(b)*n+p;};\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(static_cast<std::size_t>(n)*k,inf);\n\
    \    std::deque<std::pair<std::size_t,U>> q;auto relax=[&](int b,int p,U x,bool\
    \ free){\n        auto s=idx(b,p);if(x>=d[s])return;d[s]=x;if(free)q.emplace_front(s,x);else\
    \ q.emplace_back(s,x);};\n    relax(breed[0],0,0,true);\n    while(!q.empty()){auto\
    \ [s,x]=q.front();q.pop_front();if(x!=d[s])continue;\n        int b=static_cast<int>(s/n),p=static_cast<int>(s%n);\n\
    \        if(p==n-1&&allowed[b][breed[p]])return x;\n        if(p)relax(b,p-1,x+1,false);\n\
    \        if(p+1<n)relax(b,p+1,x+1,false);\n        if(allowed[b][breed[p]])relax(breed[p],p,x,true);}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DirectoryBaseTypingCost.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectoryBaseTypingCost.hpp.html\n\
    #line 4 \"daily/algorithm/DirectoryBaseTypingCost.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DirectoryTypingResult {std::uint64_t cost;int directory;};\ninline\
    \ DirectoryTypingResult directory_base_typing_cost(const std::vector<int>& parent,\n\
    \    const std::vector<std::uint32_t>& name_length,std::uint32_t up=3){\n    using\
    \ namespace transport_detail;check(parent.size()==name_length.size());Tree t(parent);\n\
    \    if(t.n==1)return {0,t.root};\n    std::vector<U>cnt(t.n),total(t.n);auto\
    \ mul=[](U x,U y){\n        if(y&&x>std::numeric_limits<U>::max()/y)throw std::overflow_error(\"\
    directory cost\");\n        return x*y;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())cnt[v]=1;\n        for(int w:t.child[v]){cnt[v]+=cnt[w];U\
    \ down=U(name_length[w])+!t.child[w].empty();\n            total[v]=add(total[v],add(total[w],mul(down,cnt[w])));}}\n\
    \    DirectoryTypingResult best{total[t.root],t.root};\n    for(int v:t.order)if(!t.child[v].empty()){\n\
    \        if(v!=t.root)total[v]=add(total[parent[v]]-mul(cnt[v],U(name_length[v])+1),mul(cnt[t.root]-cnt[v],up));\n\
    \        if(total[v]<best.cost||(total[v]==best.cost&&v<best.directory))best={total[v],v};}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OppositeParityJumpDistance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeParityJumpDistance.hpp.html\n\
    #line 5 \"daily/algorithm/OppositeParityJumpDistance.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> opposite_parity_jump_distance(const std::vector<std::uint32_t>&\
    \ a){\n    using namespace transport_detail;int n=size(a.size());std::vector<std::vector<int>>rev(n);\n\
    \    for(int i=0;i<n;++i){U dx=a[i];if(dx<=U(i))rev[i-static_cast<int>(dx)].push_back(i);\n\
    \        if(dx&&dx<U(n-i))rev[i+static_cast<int>(dx)].push_back(i);}\n    std::vector<int>\
    \ result(n,-1);\n    for(unsigned p:{0u,1u}){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int i=0;i<n;++i)if((a[i]&1u)==p){d[i]=0;q.push(i);}\n        while(!q.empty()){int\
    \ v=q.front();q.pop();for(int w:rev[v])if(d[w]<0){d[w]=d[v]+1;q.push(w);}}\n \
    \       for(int i=0;i<n;++i)if((a[i]&1u)!=p)result[i]=d[i];}\n    return result;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumTraversalPotionRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTraversalPotionRoute.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumTraversalPotionRoute.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PotionRouteResult {int traversals,collected;};\ninline PotionRouteResult\
    \ minimum_traversal_potion_route(const std::vector<int>& parent,const std::vector<int>&\
    \ spawn){\n    using namespace transport_detail;Tree tree(parent);int leaves=0;\n\
    \    for(auto& c:tree.child) leaves+=c.empty();\n    check(spawn.size()>=static_cast<std::size_t>(leaves));\n\
    \    for(int v:spawn)check(v>=0&&v<tree.n);\n    std::vector<int>freq(tree.n),free(tree.n);for(int\
    \ i=0;i<leaves;++i)++freq[spawn[i]];\n    for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int\
    \ v=*it;\n        free[v]=tree.child[v].empty();for(int w:tree.child[v])free[v]+=free[w];free[v]-=std::min(free[v],freq[v]);}\n\
    \    return {leaves,leaves-free[tree.root]};\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ArrowLinePopulation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowLinePopulation.hpp.html\n\
    #line 4 \"daily/algorithm/ArrowLinePopulation.hpp\"\n#include <string_view>\n\n\
    namespace eez::daily {\nstruct ArrowPopulationResult{std::vector<std::uint64_t>\
    \ at;std::uint64_t left_out=0,right_out=0;};\ninline ArrowPopulationResult arrow_line_population(std::string_view\
    \ directions,const std::vector<std::uint64_t>& population,std::uint64_t k){\n\
    \    using namespace transport_detail;check(directions.size()==population.size());int\
    \ n=size(population.size());\n    ArrowPopulationResult a{std::vector<U>(n),0,0};\n\
    \    for(int l=0;l<n;){int r=l;char dir=directions[l];check(dir=='L'||dir=='R');\n\
    \        while(r+1<n&&directions[r+1]==dir)++r;\n        for(int i=l;i<=r;++i){int\
    \ dest=-1;bool right=dir=='R';U steps=right?U(r-i):U(i-l);\n            if(k<=steps)dest=right?i+static_cast<int>(k):i-static_cast<int>(k);\n\
    \            else if(right&&r+1<n)dest=r+static_cast<int>((k-steps)&1);\n    \
    \        else if(!right&&l>0)dest=l-static_cast<int>((k-steps)&1);\n         \
    \   if(dest>=0)a.at[dest]=add(a.at[dest],population[i]);\n            else if(right)a.right_out=add(a.right_out,population[i]);else\
    \ a.left_out=add(a.left_out,population[i]);}\n        l=r+1;\n    }\n    return\
    \ a;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_08.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <numeric>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(){mt19937 rnd(2708);auto rr=[&](int n){return int(rnd()%n);};int\
    \ checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;\n  \
    \  for(int rep=0;rep<620;++rep){int n=1+rr(8);vector<U> stock(n),travel(n);\n\
    \        for(int i=0;i<n;++i){stock[i]=rr(20);travel[i]=rr(7);}auto times=first_circular_relay_times(stock,travel);\n\
    \        for(int i=0;i<n;++i){U best=stock[i];for(int j=0;j<n;++j){U sum=stock[j];for(int\
    \ z=j;z!=i;z=(z+1)%n)sum+=travel[z];best=min(best,sum);}ok(times[i]==best);}\n\
    \        vector<P>e;vector<V>g(n),ds(n,V(n,inf));for(int i=0;i<n;++i){ds[i][i]=0;for(int\
    \ j=0;j<i;++j)if(!rr(4)){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);ds[i][j]=ds[j][i]=1;}}\n\
    \        for(int v=0;v<n;++v)for(int l=0;l<n;++l)for(int h=0;h<n;++h)ds[l][h]=min(ds[l][h],ds[l][v]+ds[v][h]);\n\
    \        V r;int mask=0;for(int v=0;v<n;++v)if(rr(2)){r.push_back(v);mask|=1<<v;}if(!r.empty())r.push_back(r[0]);\n\
    \        vector<V>d(n,V(1<<n,-1));queue<P> q;for(int v=0;v<n;++v){int m=mask&(1<<v);d[v][m]=0;q.emplace(v,m);}\n\
    \        int want=-1;while(!q.empty()){auto [v,m]=q.front();q.pop();if(m==mask){want=d[v][m];break;}for(int\
    \ w:g[v]){int b=m|((1<<w)&mask);if(d[w][b]<0){d[w][b]=d[v][m]+1;q.emplace(w,b);}}}\n\
    \        auto route=required_city_tour(n,e,r);ok(bool(route)==(want>=0));if(route){ok(route->first==want);int\
    \ got=0,sum=0,prev=-1;for(int v:route->second){ok(!(got>>v&1));got|=1<<v;if(prev>=0)sum+=ds[prev][v];prev=v;}ok(got==mask&&sum==want);}\n\
    \        int src=rr(n),dst=rr(n);V d0(n,inf);for(int i=0;i<n;++i)if(ds[src][i]<inf)d0[i]=0;\n\
    \        for(int pass=0;pass<2;++pass){V fresh=d0;for(int u=0;u<n;++u)for(int\
    \ v=0;v<n;++v)for(int w=0;w<n;++w)if(ds[v][w]<inf)fresh[w]=min(fresh[w],d0[u]+(u-v)*(u-v));d0=fresh;}ok(two_new_barn_links(n,e,src,dst)==U(d0[dst]));\n\
    \        vector<pair<int32_t,uint32_t>>patch;V rv;for(int j=0;j<n;++j)patch.emplace_back(rr(8)-4,rr(8));for(int\
    \ j=0;j<3;++j)if(rr(2))rv.push_back(rr(8)-4);int nc=rr(3);int best=0;\n      \
    \  for(int p=-10;p<=10;++p)for(int z=-10;z<=10;++z){int val=0;for(auto[x,w]:patch){int\
    \ old=100;\n            for(int v:rv)old=min(old,abs(2*(v-x)));\n            int\
    \ own=100;if(nc)own=abs(p-2*x);if(nc>1)own=min(own,abs(z-2*x));if(own<old)val+=w;}best=max(best,val);}\n\
    \        ok(contested_pasture_placement(patch,rv,nc)==U(best));\n        int L=n+2;vector<BarnWalker>cows;V\
    \ weight,dir,pos;int mass=0;for(int i=1;i<L;++i)if(rr(3)){\n            int w=1+rr(4),dir0=rr(2)?1:-1;cows.push_back({unsigned(i),unsigned(w),dir0});weight.push_back(w);dir.push_back(dir0);pos.push_back(2*i);mass+=w;}\n\
    \        int pairs=0,gone=0,t=0;while(gone*2<mass){++t;for(int i=0;i<int(pos.size());++i)if(dir[i]){\n\
    \                pos[i]+=dir[i];if(pos[i]==0||pos[i]==2*L){gone+=weight[i];dir[i]=0;}}\n\
    \            for(int i=0;i<int(pos.size());++i)for(int j=0;j<i;++j)if(dir[i]&&dir[j]&&pos[i]==pos[j]){swap(dir[i],dir[j]);++pairs;}}\n\
    \        auto bm=weighted_barn_exit_meetings(L,cows);ok(bm.time*2==unsigned(t)&&bm.meetings==U(pairs));\n\
    \        int k=1+rr(4);V b(n);vector<V>a(k,V(k));for(auto&row:a)for(int&x:row)x=rr(2);for(int&x:b)x=rr(k);vector<V>cost(n,V(n,inf));\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i==j||a[b[i]][b[j]])cost[i][j]=abs(i-j);\n\
    \        for(int j=0;j<n;++j)for(int i=0;i<n;++i)for(int h=0;h<n;++h)cost[i][h]=min(cost[i][h],cost[i][j]+cost[j][h]);\n\
    \        auto relay=breed_compatible_line_relay(b,a);ok((cost[0][n-1]==inf&&!relay)||(relay&&*relay==U(cost[0][n-1])));\n\
    \        V parent(n,-1),leaf(n,1);vector<uint32_t> len(n);for(int i=0;i<n;++i){len[i]=rr(8);if(i){parent[i]=rr(i);leaf[parent[i]]=0;}}\n\
    \        int up=rr(5),bestCost=inf,bestId=-1;for(int i=0;i<n;++i)if(!leaf[i]||n==1){int\
    \ sum=0;\n            for(int j=0;j<n;++j)if(leaf[j]&&n>1){V ancestor(n);for(int\
    \ u=i;u>=0;u=parent[u])ancestor[u]=1;\n                int f=j;while(!ancestor[f]){sum+=int(len[f])+!leaf[f];f=parent[f];}for(int\
    \ v=i;v!=f;v=parent[v])sum+=up;}\n            if(sum<bestCost){bestCost=sum;bestId=i;}}\n\
    \        auto dr=directory_base_typing_cost(parent,len,up);ok(dr.cost==U(bestCost)&&dr.directory==bestId);\n\
    \        vector<uint32_t> steps(n);for(auto&v:steps)v=rr(n+2);auto opposite=opposite_parity_jump_distance(steps);\n\
    \        for(int i=0;i<n;++i){V depth(n,-1),todo{i};depth[i]=0;int found=-1;for(size_t\
    \ j=0;j<todo.size();++j){int v=todo[j];\n                if((steps[v]^steps[i])&1u){found=depth[v];break;}for(int\
    \ w:{v+int(steps[v]),v-int(steps[v])})if(w>=0&&w<n&&depth[w]<0){depth[w]=depth[v]+1;todo.push_back(w);}}\n\
    \            ok(opposite[i]==found);}\n        V sp(n),lv;for(int i=0;i<n;++i){sp[i]=rr(n);if(leaf[i])lv.push_back(i);}int\
    \ maxGet=0;\n        do{int count=0;for(size_t i=0;i<lv.size();++i){int v=lv[i];while(v>=0&&v!=sp[i])v=parent[v];count+=v>=0;}maxGet=max(maxGet,count);}while(next_permutation(lv.begin(),lv.end()));\n\
    \        auto pr=minimum_traversal_potion_route(parent,sp);ok(pr.traversals==int(lv.size())&&pr.collected==maxGet);\n\
    \        string arrows(n,'R');for(char&c:arrows)if(rr(2))c='L';int limit=rr(20);vector<U>pop=stock;U\
    \ left=0,right=0;\n        for(int p=0;p<limit;++p){vector<U>nxt(n);for(int i=0;i<n;++i){int\
    \ j=i+(arrows[i]=='L'?-1:1);if(j<0)left+=pop[i];else if(j>=n)right+=pop[i];else\
    \ nxt[j]+=pop[i];}pop=nxt;}\n        auto ar=arrow_line_population(arrows,stock,limit);ok(ar.at==pop&&ar.left_out==left&&ar.right_out==right);\n\
    \    }\n    auto ar=arrow_line_population(\"RLLR\",{2,3,4,5},~U(0));ok(ar.left_out==0&&ar.right_out==5&&ar.at==vector<U>({3,6,0,0}));\n\
    \    auto f=first_circular_relay_times(vector<U>{~U(0),~U(0)-1},vector<U>{10,0});ok(f==vector<U>({~U(0)-1,~U(0)-1}));\n\
    \    ok(contested_pasture_placement({{INT32_MIN,7},{INT32_MAX,6}},{0},2)==13);\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/FirstCircularRelayTimes.hpp\"\n#include \"daily/algorithm/FreeEndpointRequiredCityTour.hpp\"\
    \n#include \"daily/algorithm/TwoNewBarnLinks.hpp\"\n#include \"daily/algorithm/ContestedPasturePlacement.hpp\"\
    \n#include \"daily/algorithm/WeightedBarnExitMeetings.hpp\"\n#include \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\
    \n#include \"daily/algorithm/DirectoryBaseTypingCost.hpp\"\n#include \"daily/algorithm/OppositeParityJumpDistance.hpp\"\
    \n#include \"daily/algorithm/MinimumTraversalPotionRoute.hpp\"\n#include \"daily/algorithm/ArrowLinePopulation.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <numeric>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(){mt19937 rnd(2708);auto rr=[&](int n){return int(rnd()%n);};int\
    \ checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;\n  \
    \  for(int rep=0;rep<620;++rep){int n=1+rr(8);vector<U> stock(n),travel(n);\n\
    \        for(int i=0;i<n;++i){stock[i]=rr(20);travel[i]=rr(7);}auto times=first_circular_relay_times(stock,travel);\n\
    \        for(int i=0;i<n;++i){U best=stock[i];for(int j=0;j<n;++j){U sum=stock[j];for(int\
    \ z=j;z!=i;z=(z+1)%n)sum+=travel[z];best=min(best,sum);}ok(times[i]==best);}\n\
    \        vector<P>e;vector<V>g(n),ds(n,V(n,inf));for(int i=0;i<n;++i){ds[i][i]=0;for(int\
    \ j=0;j<i;++j)if(!rr(4)){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);ds[i][j]=ds[j][i]=1;}}\n\
    \        for(int v=0;v<n;++v)for(int l=0;l<n;++l)for(int h=0;h<n;++h)ds[l][h]=min(ds[l][h],ds[l][v]+ds[v][h]);\n\
    \        V r;int mask=0;for(int v=0;v<n;++v)if(rr(2)){r.push_back(v);mask|=1<<v;}if(!r.empty())r.push_back(r[0]);\n\
    \        vector<V>d(n,V(1<<n,-1));queue<P> q;for(int v=0;v<n;++v){int m=mask&(1<<v);d[v][m]=0;q.emplace(v,m);}\n\
    \        int want=-1;while(!q.empty()){auto [v,m]=q.front();q.pop();if(m==mask){want=d[v][m];break;}for(int\
    \ w:g[v]){int b=m|((1<<w)&mask);if(d[w][b]<0){d[w][b]=d[v][m]+1;q.emplace(w,b);}}}\n\
    \        auto route=required_city_tour(n,e,r);ok(bool(route)==(want>=0));if(route){ok(route->first==want);int\
    \ got=0,sum=0,prev=-1;for(int v:route->second){ok(!(got>>v&1));got|=1<<v;if(prev>=0)sum+=ds[prev][v];prev=v;}ok(got==mask&&sum==want);}\n\
    \        int src=rr(n),dst=rr(n);V d0(n,inf);for(int i=0;i<n;++i)if(ds[src][i]<inf)d0[i]=0;\n\
    \        for(int pass=0;pass<2;++pass){V fresh=d0;for(int u=0;u<n;++u)for(int\
    \ v=0;v<n;++v)for(int w=0;w<n;++w)if(ds[v][w]<inf)fresh[w]=min(fresh[w],d0[u]+(u-v)*(u-v));d0=fresh;}ok(two_new_barn_links(n,e,src,dst)==U(d0[dst]));\n\
    \        vector<pair<int32_t,uint32_t>>patch;V rv;for(int j=0;j<n;++j)patch.emplace_back(rr(8)-4,rr(8));for(int\
    \ j=0;j<3;++j)if(rr(2))rv.push_back(rr(8)-4);int nc=rr(3);int best=0;\n      \
    \  for(int p=-10;p<=10;++p)for(int z=-10;z<=10;++z){int val=0;for(auto[x,w]:patch){int\
    \ old=100;\n            for(int v:rv)old=min(old,abs(2*(v-x)));\n            int\
    \ own=100;if(nc)own=abs(p-2*x);if(nc>1)own=min(own,abs(z-2*x));if(own<old)val+=w;}best=max(best,val);}\n\
    \        ok(contested_pasture_placement(patch,rv,nc)==U(best));\n        int L=n+2;vector<BarnWalker>cows;V\
    \ weight,dir,pos;int mass=0;for(int i=1;i<L;++i)if(rr(3)){\n            int w=1+rr(4),dir0=rr(2)?1:-1;cows.push_back({unsigned(i),unsigned(w),dir0});weight.push_back(w);dir.push_back(dir0);pos.push_back(2*i);mass+=w;}\n\
    \        int pairs=0,gone=0,t=0;while(gone*2<mass){++t;for(int i=0;i<int(pos.size());++i)if(dir[i]){\n\
    \                pos[i]+=dir[i];if(pos[i]==0||pos[i]==2*L){gone+=weight[i];dir[i]=0;}}\n\
    \            for(int i=0;i<int(pos.size());++i)for(int j=0;j<i;++j)if(dir[i]&&dir[j]&&pos[i]==pos[j]){swap(dir[i],dir[j]);++pairs;}}\n\
    \        auto bm=weighted_barn_exit_meetings(L,cows);ok(bm.time*2==unsigned(t)&&bm.meetings==U(pairs));\n\
    \        int k=1+rr(4);V b(n);vector<V>a(k,V(k));for(auto&row:a)for(int&x:row)x=rr(2);for(int&x:b)x=rr(k);vector<V>cost(n,V(n,inf));\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i==j||a[b[i]][b[j]])cost[i][j]=abs(i-j);\n\
    \        for(int j=0;j<n;++j)for(int i=0;i<n;++i)for(int h=0;h<n;++h)cost[i][h]=min(cost[i][h],cost[i][j]+cost[j][h]);\n\
    \        auto relay=breed_compatible_line_relay(b,a);ok((cost[0][n-1]==inf&&!relay)||(relay&&*relay==U(cost[0][n-1])));\n\
    \        V parent(n,-1),leaf(n,1);vector<uint32_t> len(n);for(int i=0;i<n;++i){len[i]=rr(8);if(i){parent[i]=rr(i);leaf[parent[i]]=0;}}\n\
    \        int up=rr(5),bestCost=inf,bestId=-1;for(int i=0;i<n;++i)if(!leaf[i]||n==1){int\
    \ sum=0;\n            for(int j=0;j<n;++j)if(leaf[j]&&n>1){V ancestor(n);for(int\
    \ u=i;u>=0;u=parent[u])ancestor[u]=1;\n                int f=j;while(!ancestor[f]){sum+=int(len[f])+!leaf[f];f=parent[f];}for(int\
    \ v=i;v!=f;v=parent[v])sum+=up;}\n            if(sum<bestCost){bestCost=sum;bestId=i;}}\n\
    \        auto dr=directory_base_typing_cost(parent,len,up);ok(dr.cost==U(bestCost)&&dr.directory==bestId);\n\
    \        vector<uint32_t> steps(n);for(auto&v:steps)v=rr(n+2);auto opposite=opposite_parity_jump_distance(steps);\n\
    \        for(int i=0;i<n;++i){V depth(n,-1),todo{i};depth[i]=0;int found=-1;for(size_t\
    \ j=0;j<todo.size();++j){int v=todo[j];\n                if((steps[v]^steps[i])&1u){found=depth[v];break;}for(int\
    \ w:{v+int(steps[v]),v-int(steps[v])})if(w>=0&&w<n&&depth[w]<0){depth[w]=depth[v]+1;todo.push_back(w);}}\n\
    \            ok(opposite[i]==found);}\n        V sp(n),lv;for(int i=0;i<n;++i){sp[i]=rr(n);if(leaf[i])lv.push_back(i);}int\
    \ maxGet=0;\n        do{int count=0;for(size_t i=0;i<lv.size();++i){int v=lv[i];while(v>=0&&v!=sp[i])v=parent[v];count+=v>=0;}maxGet=max(maxGet,count);}while(next_permutation(lv.begin(),lv.end()));\n\
    \        auto pr=minimum_traversal_potion_route(parent,sp);ok(pr.traversals==int(lv.size())&&pr.collected==maxGet);\n\
    \        string arrows(n,'R');for(char&c:arrows)if(rr(2))c='L';int limit=rr(20);vector<U>pop=stock;U\
    \ left=0,right=0;\n        for(int p=0;p<limit;++p){vector<U>nxt(n);for(int i=0;i<n;++i){int\
    \ j=i+(arrows[i]=='L'?-1:1);if(j<0)left+=pop[i];else if(j>=n)right+=pop[i];else\
    \ nxt[j]+=pop[i];}pop=nxt;}\n        auto ar=arrow_line_population(arrows,stock,limit);ok(ar.at==pop&&ar.left_out==left&&ar.right_out==right);\n\
    \    }\n    auto ar=arrow_line_population(\"RLLR\",{2,3,4,5},~U(0));ok(ar.left_out==0&&ar.right_out==5&&ar.at==vector<U>({3,6,0,0}));\n\
    \    auto f=first_circular_relay_times(vector<U>{~U(0),~U(0)-1},vector<U>{10,0});ok(f==vector<U>({~U(0)-1,~U(0)-1}));\n\
    \    ok(contested_pasture_placement({{INT32_MIN,7},{INT32_MAX,6}},{0},2)==13);\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FirstCircularRelayTimes.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/FreeEndpointRequiredCityTour.hpp
  - daily/algorithm/TwoNewBarnLinks.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/ContestedPasturePlacement.hpp
  - daily/algorithm/WeightedBarnExitMeetings.hpp
  - daily/algorithm/BreedCompatibleLineRelay.hpp
  - daily/algorithm/DirectoryBaseTypingCost.hpp
  - daily/algorithm/OppositeParityJumpDistance.hpp
  - daily/algorithm/MinimumTraversalPotionRoute.hpp
  - daily/algorithm/ArrowLinePopulation.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_08.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_08.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_08.cpp
- /library/tests/sequence_transport/batch2_08.cpp.html
title: tests/sequence_transport/batch2_08.cpp
---
