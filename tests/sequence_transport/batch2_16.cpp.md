---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingDepthSubtreeFlips.hpp
    title: "\u5076\u6570\u8DDD\u96E2\u306E\u5B50\u5B6B\u306E\u4E00\u62EC\u53CD\u8EE2\
      \u306B\u3088\u308B\u4E8C\u5024\u9802\u70B9\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTreeTagSurvival.hpp
    title: "\u4EA4\u4E92\u4E00\u6B69\u306E\u6728\u4E0A\u8FFD\u8DE1\u30B2\u30FC\u30E0\
      \u306E\u6700\u5927\u751F\u5B58\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/BoundedDiameterRoadCutCount.hpp
    title: "\u5404\u9023\u7D50\u6210\u5206\u306E\u76F4\u5F84\u304C D \u4EE5\u4E0B\u3068\
      \u306A\u308B\u6728\u306E\u8FBA\u524A\u9664\u96C6\u5408\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CyclicTimetableTaskSpan.hpp
    title: "DAG\u306E\u5148\u884C\u5236\u7D04\u3068\u5468\u671F\u6642\u523B\u5236\u7D04\
      \u4ED8\u304D\u6700\u5C0F\u5B9F\u884C\u671F\u9593"
  - icon: ':warning:'
    path: daily/algorithm/LargestSmallestCutRegion.hpp
    title: "K \u8FBA\u524A\u9664\u5F8C\u306E\u6700\u5C0F\u6728\u9023\u7D50\u6210\u5206\
      \u30B5\u30A4\u30BA\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MaximumLeafRemovalMileage.hpp
    title: "\u4E8C\u8449\u9593\u8DDD\u96E2\u3092\u52A0\u70B9\u3057\u3066\u4E00\u8449\
      \u3092\u524A\u9664\u3059\u308B\u6700\u5927\u5F97\u70B9\u624B\u9806"
  - icon: ':warning:'
    path: daily/algorithm/OneHubMonochromeBranches.hpp
    title: "\u5404\u6B8B\u5B58\u9023\u7D50\u6210\u5206\u304C\u5358\u8272\u3068\u306A\
      \u308B\u5358\u4E00\u9802\u70B9\u524A\u9664\u306E\u5168\u5019\u88DC"
  - icon: ':warning:'
    path: daily/algorithm/RootConnectedUnitClearing.hpp
    title: "\u6839\u3092\u542B\u3080\u9023\u7D50\u9802\u70B9\u96C6\u5408\u306E\u5358\
      \u4F4D\u52A0\u6E1B\u7B97\u306B\u3088\u308B\u5168\u96F6\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RootResetHeightBudget.hpp
    title: "\u89AA\u3092\u6839\u306B\u5909\u66F4\u3059\u308B\u56DE\u6570\u5236\u9650\
      \u4ED8\u304D\u6728\u306E\u9AD8\u3055\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SingleRewireCentroidCandidates.hpp
    title: "\u6728\u306E\u8FBA\u4E00\u7AEF\u4ED8\u3051\u66FF\u3048\u3067\u91CD\u5FC3\
      \u306B\u306A\u308C\u308B\u5168\u9802\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterRoadCutCount.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t bounded_diameter_road_cut_count(const\
    \ std::vector<int>& p,int diameter,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(diameter>=0 && mod);diameter=std::min(diameter,t.n-1);\n    std::vector<std::vector<U>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={1%mod};\n\
    \        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];int A=size(a.size()),B=size(b.size());\n\
    \            std::vector<U> next(std::max(A,std::min(diameter+1,B+1)));U sum=0;for(U\
    \ x:b)sum=(sum+x)%mod;\n            for(int i=0;i<A;++i){next[i]=(next[i]+a[i]*sum)%mod;\n\
    \                for(int j=0;j<B && j<diameter-i;++j){int h=std::max(i,j+1);next[h]=(next[h]+a[i]*b[j])%mod;}}\n\
    \            a.swap(next);std::vector<U>().swap(b);\n        }\n    }\n    U ans=0;for(U\
    \ x:dp[t.root])ans=(ans+x)%mod;return static_cast<std::uint32_t>(ans);\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/RootConnectedUnitClearing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootConnectedUnitClearing.hpp.html\n\
    #line 4 \"daily/algorithm/RootConnectedUnitClearing.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RootClearingBudget{std::uint64_t increments,decrements;std::uint64_t\
    \ moves()const{return increments+decrements;}};\ninline RootClearingBudget root_connected_unit_clearing(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& values){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==values.size());std::vector<std::int64_t>\
    \ plus(t.n),minus(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;for(int u:t.child[v]){\n        plus[v]=std::max(plus[v],plus[u]);minus[v]=std::max(minus[v],minus[u]);}\n\
    \        auto remain=std::int64_t(values[v])+(plus[v]-minus[v]);if(remain<0)plus[v]-=remain;else\
    \ minus[v]+=remain;\n    }\n    return {U(plus[t.root]),U(minus[t.root])};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingDepthSubtreeFlips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeFlips.hpp.html\n\
    #line 4 \"daily/algorithm/AlternatingDepthSubtreeFlips.hpp\"\n#include <array>\n\
    \nnamespace eez::daily {\ninline std::vector<int> alternating_depth_subtree_flips(const\
    \ std::vector<int>& p,const std::vector<int>& initial,const std::vector<int>&\
    \ target){\n    using namespace transport_detail;Tree t(p);check(p.size()==initial.size()\
    \ && p.size()==target.size());bits(initial);bits(target);\n    std::vector<std::array<int,2>>\
    \ changed(t.n);std::vector<int> ops;\n    for(int v:t.order){if(v!=t.root)changed[v]=changed[p[v]];int\
    \ k=t.depth[v]%2;\n        if((initial[v]^changed[v][k])!=target[v]){changed[v][k]^=1;ops.push_back(v);}}\n\
    \    return ops;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RootResetHeightBudget.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootResetHeightBudget.hpp.html\n\
    #line 4 \"daily/algorithm/RootResetHeightBudget.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RootResetPlan{int height;std::vector<int> reset;};\ninline RootResetPlan\
    \ root_reset_height_budget(const std::vector<int>& p,int k){\n    using namespace\
    \ transport_detail;Tree t(p);check(k>=0);if(t.n==1)return {0,{}};\n    auto cut=[&](int\
    \ cap){std::vector<int> h(t.n),reset;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(v==t.root)break;\n            if(p[v]!=t.root && h[v]==cap-1)reset.push_back(v);else\
    \ h[p[v]]=std::max(h[p[v]],h[v]+1);\n        }\n        return reset;\n    };\n\
    \    int l=1,h=t.n-1;while(l<h){int mid=l+(h-l)/2;if(size(cut(mid).size())<=k)h=mid;else\
    \ l=mid+1;}\n    return {l,cut(l)};\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/LargestSmallestCutRegion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestSmallestCutRegion.hpp.html\n\
    #line 4 \"daily/algorithm/LargestSmallestCutRegion.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SizedRoadRegionPlan{int minimum_size;std::vector<int> cut_child;};\n\
    inline SizedRoadRegionPlan largest_smallest_cut_region(const std::vector<int>&\
    \ p,int k){\n    using namespace transport_detail;Tree t(p);check(k>=0 && k<t.n);\n\
    \    auto parts=[&](int floor,std::vector<int>*cuts){std::vector<int> sz(t.n,1);int\
    \ total=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(sz[v]>=floor){++total;\n                if(cuts && v!=t.root && size(cuts->size())<k)cuts->push_back(v);}\n\
    \            else if(v!=t.root)sz[p[v]]+=sz[v];}\n        return total;\n    };\n\
    \    int l=1,h=t.n/(k+1);while(l<h){int d=h-l,mid=l+d/2+d%2;if(parts(mid,nullptr)>k)l=mid;else\
    \ h=mid-1;}\n    std::vector<int> cuts;parts(l,&cuts);return {l,cuts};\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLeafRemovalMileage.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily::transport_detail\
    \ {\nstruct TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct LeafMileagePlan{std::uint64_t mileage;std::vector<std::pair<int,int>>\
    \ moves;};\ninline LeafMileagePlan maximum_leaf_removal_mileage(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back();\n\
    \    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int\
    \ d=da.distance[b];\n    LeafMileagePlan plan{0,{}};\n    for(auto it=da.order.rbegin();it!=da.order.rend();++it){int\
    \ v=*it;\n        if(da.distance[v]!=d-db.distance[v]){bool to_a=da.distance[v]>=db.distance[v];plan.moves.emplace_back(v,to_a?a:b);plan.mileage+=to_a?da.distance[v]:db.distance[v];}\n\
    \    }\n    for(int v:da.order)if(v!=b && da.distance[v]==d-db.distance[v]){plan.moves.emplace_back(v,b);plan.mileage+=db.distance[v];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneHubMonochromeBranches.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneHubMonochromeBranches.hpp.html\n\
    #line 4 \"daily/algorithm/OneHubMonochromeBranches.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> one_hub_monochrome_branches(const std::vector<int>&\
    \ p,const std::vector<int>& color){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==color.size());std::vector<int> count(t.n),good;int bad=0;\n\
    \    for(int v:t.order)if(v!=t.root && color[v]!=color[p[v]]){++bad;++count[v];++count[p[v]];}\n\
    \    for(int v=0;v<t.n;++v)if(count[v]==bad)good.push_back(v);\n    return good;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTagSurvival.hpp.html\n\
    #line 4 \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int alternating_tree_tag_survival(const std::vector<int>& p,int runner,int\
    \ pursuer){\n    using namespace transport_detail;Tree t(p);check(runner!=pursuer);\n\
    \    auto u=tree_hops(t,p,runner),v=tree_hops(t,p,pursuer);int best=0;\n    for(int\
    \ i=0;i<t.n;++i)if(u.distance[i]<v.distance[i])best=std::max(best,v.distance[i]-1);\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleRewireCentroidCandidates.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRewireCentroidCandidates.hpp.html\n\
    #line 4 \"daily/algorithm/SingleRewireCentroidCandidates.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> single_rewire_centroid_candidates(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);int h=t.n/2;std::vector<int>\
    \ sz(t.n,1),down(t.n),up(t.n),can(t.n,1);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        for(int u:t.child[v]){sz[v]+=sz[u];down[v]=std::max(down[v],down[u]);}\n\
    \        if(sz[v]<=h)down[v]=sz[v];\n    }\n    for(int v:t.order){\n        if(t.n-sz[v]>h\
    \ && t.n-sz[v]-up[v]>h)can[v]=0;\n        int first=0,second=0,which=-1;\n   \
    \     for(int u:t.child[v]){if(sz[u]>h && sz[u]-down[u]>h)can[v]=0;\n        \
    \    if(down[u]>first){second=first;first=down[u];which=u;}else second=std::max(second,down[u]);}\n\
    \        for(int u:t.child[v])up[u]=t.n-sz[u]<=h?t.n-sz[u]:std::max(up[v],which==u?second:first);\n\
    \    }\n    return can;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTimetableTaskSpan.hpp.html\n\
    #line 5 \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CyclicTaskSchedule{std::uint64_t span;std::vector<std::uint64_t> time;};\n\
    inline CyclicTaskSchedule cyclic_timetable_task_span(std::uint32_t period,const\
    \ std::vector<std::uint32_t>& phase,const std::vector<std::pair<int,int>>& before){\n\
    \    using namespace transport_detail;int n=size(phase.size());check(period>0);for(auto\
    \ x:phase)check(x<period);\n    std::vector<std::vector<int>> out(n);std::vector<std::size_t>\
    \ indeg(n);\n    for(auto [a,b]:before){check(a>=0 && a<n && b>=0 && b<n);out[a].push_back(b);++indeg[b];}\n\
    \    std::vector<int> sources;for(int i=0;i<n;++i)if(!indeg[i])sources.push_back(i);\n\
    \    auto q=sources;for(std::size_t i=0;i<q.size();++i)for(int u:out[q[i]])if(--indeg[u]==0)q.push_back(u);\n\
    \    check(size(q.size())==n);if(!n)return {0,{}};\n    auto delay=[&](int a,int\
    \ b){return (U(phase[b])+period-phase[a])%period;};std::vector<U> duration(n);\n\
    \    for(auto it=q.rbegin();it!=q.rend();++it){int a=*it;for(int b:out[a])duration[a]=std::max(duration[a],delay(a,b)+duration[b]);}\n\
    \    std::sort(sources.begin(),sources.end(),[&](int a,int b){return phase[a]<phase[b];});U\
    \ finish=0;\n    for(int v:sources)finish=std::max(finish,phase[v]+duration[v]);\n\
    \    U best=std::numeric_limits<U>::max(),start=0;\n    for(std::size_t i=0;i<sources.size();){auto\
    \ h=phase[sources[i]];\n        if(finish-h<best){best=finish-h;start=h;}\n  \
    \      do{int v=sources[i++];finish=std::max(finish,U(phase[v])+period+duration[v]);}while(i<sources.size()\
    \ && phase[sources[i]]==h);\n    }\n    std::vector<U> times(n);for(int v:sources)times[v]=U(phase[v])+(phase[v]<start?period:0);\n\
    \    for(int a:q)for(int b:out[a])times[b]=std::max(times[b],times[a]+delay(a,b));\n\
    \    return {best,times};\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_16.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <random>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using P=pair<int,int>;using U=uint64_t;\nint main(){\n    mt19937\
    \ rng(8112755);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool\
    \ z){++checks;assert(z);};\n    for(int test=0;test<550;++test){\n        int\
    \ n=1+rd(8),r=rd(n),all=(1<<n)-1;vector<P> edges;V adj(n);\n        for(int v=1;v<n;++v){int\
    \ u=rd(v);edges.emplace_back(u,v);adj[u]|=1<<v;adj[v]|=1<<u;}\n        V p(n,-1),q{r},depth(n);\n\
    \        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u=0;u<n;++u)if((adj[v]>>u&1)&&u!=p[v]){p[u]=v;depth[u]=depth[v]+1;q.push_back(u);}}\n\
    \        auto flood=[&](int seed,int allowed,const V&g){int state=seed&allowed,old=-1;while(old!=state){old=state;for(int\
    \ v=0;v<n;++v)if(old>>v&1)state|=(g[v]&allowed);}return state;};\n        vector<V>d(n,V(n,n));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(auto[a,b]:edges)d[a][b]=d[b][a]=1;\n        for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        int cap=rd(n+1),K=rd(n);uint32_t mod=1+rd(1000);U cnt=0;int best_size=0,best_height=n;V\
    \ color(n),zero(n),initial(n),target(n),effect(n);\n        for(int i=0;i<n;++i){color[i]=rd(3);zero[i]=rd(3)-1;initial[i]=rd(2);target[i]=rd(2);\n\
    \            for(int v=0;v<n;++v)if(depth[v]>=depth[i] && d[v][i]==depth[v]-depth[i]\
    \ && !(d[v][i]%2))effect[i]|=1<<v;}\n        int need=0;for(int i=0;i<n;++i)need|=(initial[i]^target[i])<<i;\n\
    \        auto split=[&](const V& g){int diam=0,minsz=n,remaining=all;\n      \
    \      while(remaining){int z=flood(remaining&-remaining,remaining,g);remaining^=z;minsz=min(minsz,popcount(unsigned(z)));\n\
    \                for(int i=0;i<n;++i)if(z>>i&1)for(int j=0;j<i;++j)if(z>>j&1)diam=max(diam,d[i][j]);}\n\
    \            return P{diam,minsz};};\n        for(int mask=0;mask<(1<<(n-1));++mask){\n\
    \            V g=adj;for(int i=0;i<n-1;++i)if(mask>>i&1){auto[a,b]=edges[i];g[a]^=1<<b;g[b]^=1<<a;}\n\
    \            auto [diam,minsz]=split(g);if(diam<=cap)++cnt;if(popcount(unsigned(mask))==K)best_size=max(best_size,minsz);\n\
    \        }\n        ok(bounded_diameter_road_cut_count(p,cap,mod)==cnt%mod);auto\
    \ sizes=largest_smallest_cut_region(p,K);\n        ok(sizes.minimum_size==best_size);assert(int(sizes.cut_child.size())==K);V\
    \ checkg=adj;\n        for(int v:sizes.cut_child){assert(v!=r);int u=p[v];assert(checkg[u]>>v&1);checkg[u]^=1<<v;checkg[v]^=1<<u;}assert(split(checkg).second==best_size);\n\
    \        auto height=[&](const V& par){int h=0;for(int v=0;v<n;++v){int x=v,z=0;while(par[x]!=-1){x=par[x];++z;}h=max(h,z);}return\
    \ h;};\n        int flips_best=n+1;\n        for(int mask=0;mask<=all;++mask){\n\
    \            int changes=0;for(int v=0;v<n;++v)if(mask>>v&1)changes^=effect[v];\n\
    \            if(changes==need)flips_best=min(flips_best,popcount(unsigned(mask)));\n\
    \            if((mask>>r&1)||popcount(unsigned(mask))>K)continue;\n          \
    \  V pp=p;for(int v=0;v<n;++v)if(mask>>v&1)pp[v]=r;best_height=min(best_height,height(pp));\n\
    \        }\n        auto h=root_reset_height_budget(p,K);ok(h.height==best_height);assert(int(h.reset.size())<=K);\n\
    \        V pp=p;for(int v:h.reset){assert(v!=r);pp[v]=r;}assert(height(pp)==best_height);\n\
    \        auto flips=alternating_depth_subtree_flips(p,initial,target);ok(int(flips.size())==flips_best);int\
    \ change=0;\n        for(int v:flips)change^=effect[v];\n        assert(change==need);\n\
    \        V hubs,cent(n);for(int v=0;v<n;++v){bool good=true;int rem=all^(1<<v);while(rem){\n\
    \            int z=flood(rem&-rem,rem,adj);rem^=z;int col=color[countr_zero(unsigned(z))];for(int\
    \ i=0;i<n;++i)if((z>>i&1) && color[i]!=col)good=false;}\n            if(good)hubs.push_back(v);}\n\
    \        ok(one_hub_monochrome_branches(p,color)==hubs);\n        auto collect=[&](const\
    \ V& gg){for(int v=0;v<n;++v){int left=all^(1<<v);bool good=true;while(left){int\
    \ z=flood(left&-left,left,gg);left^=z;if(popcount(unsigned(z))>n/2)good=false;}cent[v]|=good;}};\n\
    \        collect(adj);for(auto [a,b]:edges){V g=adj;g[a]^=1<<b;g[b]^=1<<a;int\
    \ left=flood(1<<a,all,g);\n            for(int u=0;u<n;++u)if(left>>u&1)for(int\
    \ v=0;v<n;++v)if(!(left>>v&1)){\n                g[u]|=1<<v;g[v]|=1<<u;collect(g);g[u]^=1<<v;g[v]^=1<<u;}}\n\
    \        ok(single_rewire_centroid_candidates(p)==cent);\n        V score(1<<n);for(int\
    \ mask=1;mask<=all;++mask)if(popcount(unsigned(mask))>1 && flood(mask&-mask,mask,adj)==mask){\n\
    \            V leaves;for(int u=0;u<n;++u)if((mask>>u&1) && popcount(unsigned(mask&adj[u]))==1)leaves.push_back(u);\n\
    \            for(int u:leaves)for(int v:leaves)if(u!=v)score[mask]=max(score[mask],d[u][v]+score[mask^(1<<u)]);\n\
    \        }\n        auto mileage=maximum_leaf_removal_mileage(p);ok(mileage.mileage==U(score[all]));int\
    \ mask=all,sum=0;\n        for(auto [v,u]:mileage.moves){assert(u!=v && (mask>>u&1)\
    \ && (mask>>v&1));assert(popcount(unsigned(mask&adj[u]))==1 && popcount(unsigned(mask&adj[v]))==1);sum+=d[u][v];mask^=1<<v;}\n\
    \        assert(popcount(unsigned(mask))==1 && sum==score[all]);\n        if(n>1){int\
    \ a=rd(n),b=(a+1+rd(n-1))%n,rounds=0;vector<V>prev(n,V(n,1));\n            for(int\
    \ k=1;k<=n;++k){vector<V> cur(n,V(n));\n                for(int i=0;i<n;++i){for(int\
    \ j=0;j<n;++j)if(i!=j)for(int x=0;x<n;++x)if((adj[i]>>x&1)&&x!=j){\n         \
    \       bool valid=true;if(k>1)for(int y=0;y<n;++y)if(adj[j]>>y&1)if(y==x || !prev[x][y])valid=false;\n\
    \                cur[i][j]|=valid;\n            }}\n                prev=cur;if(cur[a][b])rounds=k;\n\
    \            }\n            ok(alternating_tree_tag_survival(p,a,b)==rounds);\n\
    \        }\n        if(n<=4 && test<240){V masks;for(int z=1;z<=all;++z)if((z>>r&1)\
    \ && flood(1<<r,z,adj)==z)masks.push_back(z);\n            map<V,int> distance;vector<V>\
    \ queue(1,V(n));distance[queue[0]]=0;\n            for(size_t it=0;it<queue.size()\
    \ && !distance.contains(zero);++it){V current=queue[it];int dist=distance[current];for(int\
    \ z:masks)for(int delta:{-1,1}){\n                auto next=current;for(int i=0;i<n;++i)if(z>>i&1)next[i]+=delta;\n\
    \                if(!distance.contains(next)){distance[next]=dist+1;queue.push_back(next);}\n\
    \            }}\n            auto z=root_connected_unit_clearing(p,zero);ok(z.moves()==U(distance[zero]));\n\
    \        }\n        int period=1+rd(6);vector<uint32_t> phase(n);for(auto&v:phase)v=rd(period);\n\
    \        V order(n),req(n);iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rng);vector<P>\
    \ prereq;\n        for(int j=1;j<n;++j)for(int i=0;i<j;++i)if(rd(4)==0){int a=order[i],b=order[j];req[b]|=1<<a;prereq.emplace_back(a,b);}\n\
    \        int best=1000;\n        for(int start=0;start<period;++start){int done=0,first=-1;\n\
    \            for(int t=start;done!=all;++t){int old=-1;while(old!=done){old=done;for(int\
    \ v=0;v<n;++v)if(phase[v]==uint32_t(t%period) && !(req[v]&~done))done|=1<<v;}\n\
    \                if(first<0 && done)first=t;\n                if(done==all)best=min(best,t-first);}\n\
    \        }\n        auto schedule=cyclic_timetable_task_span(period,phase,prereq);ok(schedule.span==U(best));\n\
    \        auto [mi,ma]=minmax_element(schedule.time.begin(),schedule.time.end());assert(*ma-*mi==schedule.span);\n\
    \        for(int i=0;i<n;++i)assert(schedule.time[i]%period==phase[i]);\n    \
    \    for(auto[a,b]:prereq)assert(schedule.time[a]<=schedule.time[b]);\n    }\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\n#include \"\
    daily/algorithm/RootConnectedUnitClearing.hpp\"\n#include \"daily/algorithm/AlternatingDepthSubtreeFlips.hpp\"\
    \n#include \"daily/algorithm/RootResetHeightBudget.hpp\"\n#include \"daily/algorithm/LargestSmallestCutRegion.hpp\"\
    \n#include \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\n#include \"daily/algorithm/OneHubMonochromeBranches.hpp\"\
    \n#include \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\n#include \"daily/algorithm/SingleRewireCentroidCandidates.hpp\"\
    \n#include \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(){\n    mt19937 rng(8112755);auto\
    \ rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};\n\
    \    for(int test=0;test<550;++test){\n        int n=1+rd(8),r=rd(n),all=(1<<n)-1;vector<P>\
    \ edges;V adj(n);\n        for(int v=1;v<n;++v){int u=rd(v);edges.emplace_back(u,v);adj[u]|=1<<v;adj[v]|=1<<u;}\n\
    \        V p(n,-1),q{r},depth(n);\n        for(size_t i=0;i<q.size();++i){int\
    \ v=q[i];for(int u=0;u<n;++u)if((adj[v]>>u&1)&&u!=p[v]){p[u]=v;depth[u]=depth[v]+1;q.push_back(u);}}\n\
    \        auto flood=[&](int seed,int allowed,const V&g){int state=seed&allowed,old=-1;while(old!=state){old=state;for(int\
    \ v=0;v<n;++v)if(old>>v&1)state|=(g[v]&allowed);}return state;};\n        vector<V>d(n,V(n,n));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(auto[a,b]:edges)d[a][b]=d[b][a]=1;\n        for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        int cap=rd(n+1),K=rd(n);uint32_t mod=1+rd(1000);U cnt=0;int best_size=0,best_height=n;V\
    \ color(n),zero(n),initial(n),target(n),effect(n);\n        for(int i=0;i<n;++i){color[i]=rd(3);zero[i]=rd(3)-1;initial[i]=rd(2);target[i]=rd(2);\n\
    \            for(int v=0;v<n;++v)if(depth[v]>=depth[i] && d[v][i]==depth[v]-depth[i]\
    \ && !(d[v][i]%2))effect[i]|=1<<v;}\n        int need=0;for(int i=0;i<n;++i)need|=(initial[i]^target[i])<<i;\n\
    \        auto split=[&](const V& g){int diam=0,minsz=n,remaining=all;\n      \
    \      while(remaining){int z=flood(remaining&-remaining,remaining,g);remaining^=z;minsz=min(minsz,popcount(unsigned(z)));\n\
    \                for(int i=0;i<n;++i)if(z>>i&1)for(int j=0;j<i;++j)if(z>>j&1)diam=max(diam,d[i][j]);}\n\
    \            return P{diam,minsz};};\n        for(int mask=0;mask<(1<<(n-1));++mask){\n\
    \            V g=adj;for(int i=0;i<n-1;++i)if(mask>>i&1){auto[a,b]=edges[i];g[a]^=1<<b;g[b]^=1<<a;}\n\
    \            auto [diam,minsz]=split(g);if(diam<=cap)++cnt;if(popcount(unsigned(mask))==K)best_size=max(best_size,minsz);\n\
    \        }\n        ok(bounded_diameter_road_cut_count(p,cap,mod)==cnt%mod);auto\
    \ sizes=largest_smallest_cut_region(p,K);\n        ok(sizes.minimum_size==best_size);assert(int(sizes.cut_child.size())==K);V\
    \ checkg=adj;\n        for(int v:sizes.cut_child){assert(v!=r);int u=p[v];assert(checkg[u]>>v&1);checkg[u]^=1<<v;checkg[v]^=1<<u;}assert(split(checkg).second==best_size);\n\
    \        auto height=[&](const V& par){int h=0;for(int v=0;v<n;++v){int x=v,z=0;while(par[x]!=-1){x=par[x];++z;}h=max(h,z);}return\
    \ h;};\n        int flips_best=n+1;\n        for(int mask=0;mask<=all;++mask){\n\
    \            int changes=0;for(int v=0;v<n;++v)if(mask>>v&1)changes^=effect[v];\n\
    \            if(changes==need)flips_best=min(flips_best,popcount(unsigned(mask)));\n\
    \            if((mask>>r&1)||popcount(unsigned(mask))>K)continue;\n          \
    \  V pp=p;for(int v=0;v<n;++v)if(mask>>v&1)pp[v]=r;best_height=min(best_height,height(pp));\n\
    \        }\n        auto h=root_reset_height_budget(p,K);ok(h.height==best_height);assert(int(h.reset.size())<=K);\n\
    \        V pp=p;for(int v:h.reset){assert(v!=r);pp[v]=r;}assert(height(pp)==best_height);\n\
    \        auto flips=alternating_depth_subtree_flips(p,initial,target);ok(int(flips.size())==flips_best);int\
    \ change=0;\n        for(int v:flips)change^=effect[v];\n        assert(change==need);\n\
    \        V hubs,cent(n);for(int v=0;v<n;++v){bool good=true;int rem=all^(1<<v);while(rem){\n\
    \            int z=flood(rem&-rem,rem,adj);rem^=z;int col=color[countr_zero(unsigned(z))];for(int\
    \ i=0;i<n;++i)if((z>>i&1) && color[i]!=col)good=false;}\n            if(good)hubs.push_back(v);}\n\
    \        ok(one_hub_monochrome_branches(p,color)==hubs);\n        auto collect=[&](const\
    \ V& gg){for(int v=0;v<n;++v){int left=all^(1<<v);bool good=true;while(left){int\
    \ z=flood(left&-left,left,gg);left^=z;if(popcount(unsigned(z))>n/2)good=false;}cent[v]|=good;}};\n\
    \        collect(adj);for(auto [a,b]:edges){V g=adj;g[a]^=1<<b;g[b]^=1<<a;int\
    \ left=flood(1<<a,all,g);\n            for(int u=0;u<n;++u)if(left>>u&1)for(int\
    \ v=0;v<n;++v)if(!(left>>v&1)){\n                g[u]|=1<<v;g[v]|=1<<u;collect(g);g[u]^=1<<v;g[v]^=1<<u;}}\n\
    \        ok(single_rewire_centroid_candidates(p)==cent);\n        V score(1<<n);for(int\
    \ mask=1;mask<=all;++mask)if(popcount(unsigned(mask))>1 && flood(mask&-mask,mask,adj)==mask){\n\
    \            V leaves;for(int u=0;u<n;++u)if((mask>>u&1) && popcount(unsigned(mask&adj[u]))==1)leaves.push_back(u);\n\
    \            for(int u:leaves)for(int v:leaves)if(u!=v)score[mask]=max(score[mask],d[u][v]+score[mask^(1<<u)]);\n\
    \        }\n        auto mileage=maximum_leaf_removal_mileage(p);ok(mileage.mileage==U(score[all]));int\
    \ mask=all,sum=0;\n        for(auto [v,u]:mileage.moves){assert(u!=v && (mask>>u&1)\
    \ && (mask>>v&1));assert(popcount(unsigned(mask&adj[u]))==1 && popcount(unsigned(mask&adj[v]))==1);sum+=d[u][v];mask^=1<<v;}\n\
    \        assert(popcount(unsigned(mask))==1 && sum==score[all]);\n        if(n>1){int\
    \ a=rd(n),b=(a+1+rd(n-1))%n,rounds=0;vector<V>prev(n,V(n,1));\n            for(int\
    \ k=1;k<=n;++k){vector<V> cur(n,V(n));\n                for(int i=0;i<n;++i){for(int\
    \ j=0;j<n;++j)if(i!=j)for(int x=0;x<n;++x)if((adj[i]>>x&1)&&x!=j){\n         \
    \       bool valid=true;if(k>1)for(int y=0;y<n;++y)if(adj[j]>>y&1)if(y==x || !prev[x][y])valid=false;\n\
    \                cur[i][j]|=valid;\n            }}\n                prev=cur;if(cur[a][b])rounds=k;\n\
    \            }\n            ok(alternating_tree_tag_survival(p,a,b)==rounds);\n\
    \        }\n        if(n<=4 && test<240){V masks;for(int z=1;z<=all;++z)if((z>>r&1)\
    \ && flood(1<<r,z,adj)==z)masks.push_back(z);\n            map<V,int> distance;vector<V>\
    \ queue(1,V(n));distance[queue[0]]=0;\n            for(size_t it=0;it<queue.size()\
    \ && !distance.contains(zero);++it){V current=queue[it];int dist=distance[current];for(int\
    \ z:masks)for(int delta:{-1,1}){\n                auto next=current;for(int i=0;i<n;++i)if(z>>i&1)next[i]+=delta;\n\
    \                if(!distance.contains(next)){distance[next]=dist+1;queue.push_back(next);}\n\
    \            }}\n            auto z=root_connected_unit_clearing(p,zero);ok(z.moves()==U(distance[zero]));\n\
    \        }\n        int period=1+rd(6);vector<uint32_t> phase(n);for(auto&v:phase)v=rd(period);\n\
    \        V order(n),req(n);iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rng);vector<P>\
    \ prereq;\n        for(int j=1;j<n;++j)for(int i=0;i<j;++i)if(rd(4)==0){int a=order[i],b=order[j];req[b]|=1<<a;prereq.emplace_back(a,b);}\n\
    \        int best=1000;\n        for(int start=0;start<period;++start){int done=0,first=-1;\n\
    \            for(int t=start;done!=all;++t){int old=-1;while(old!=done){old=done;for(int\
    \ v=0;v<n;++v)if(phase[v]==uint32_t(t%period) && !(req[v]&~done))done|=1<<v;}\n\
    \                if(first<0 && done)first=t;\n                if(done==all)best=min(best,t-first);}\n\
    \        }\n        auto schedule=cyclic_timetable_task_span(period,phase,prereq);ok(schedule.span==U(best));\n\
    \        auto [mi,ma]=minmax_element(schedule.time.begin(),schedule.time.end());assert(*ma-*mi==schedule.span);\n\
    \        for(int i=0;i<n;++i)assert(schedule.time[i]%period==phase[i]);\n    \
    \    for(auto[a,b]:prereq)assert(schedule.time[a]<=schedule.time[b]);\n    }\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BoundedDiameterRoadCutCount.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/RootConnectedUnitClearing.hpp
  - daily/algorithm/AlternatingDepthSubtreeFlips.hpp
  - daily/algorithm/RootResetHeightBudget.hpp
  - daily/algorithm/LargestSmallestCutRegion.hpp
  - daily/algorithm/MaximumLeafRemovalMileage.hpp
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/OneHubMonochromeBranches.hpp
  - daily/algorithm/AlternatingTreeTagSurvival.hpp
  - daily/algorithm/SingleRewireCentroidCandidates.hpp
  - daily/algorithm/CyclicTimetableTaskSpan.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_16.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_16.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_16.cpp
- /library/tests/sequence_transport/batch2_16.cpp.html
title: tests/sequence_transport/batch2_16.cpp
---
