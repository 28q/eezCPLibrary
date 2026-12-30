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
    \    return {best,times};\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_16.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,k,m,test=1;\n    if(key==\"cf1739d\" || key==\"cf1946c\" || key==\"cf1863e\"\
    )cin>>test;\n    auto root=[&](int N){vector<V>g(N);for(int j=1;j<N;++j){int x,y;cin>>x>>y;--x;--y;g[x].push_back(y);g[y].push_back(x);}\n\
    \        V q{0},p(N,-1);for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}\n\
    \        return p;};\n    for(int z=0;z<test;++z){\n        if(key==\"cf1499f\"\
    ){cin>>n>>k;auto p=root(n);cout<<bounded_diameter_road_cut_count(p,k,998244353);}\n\
    \        else if(key==\"cf274b\"){cin>>n;auto p=root(n);vector<int32_t>w(n);for(auto&v:w)cin>>v;cout<<root_connected_unit_clearing(p,w).moves();}\n\
    \        else if(key==\"cf429a\"){cin>>n;auto p=root(n);V a(n),b(n);for(auto&v:a)cin>>v;for(auto&v:b)cin>>v;auto\
    \ ops=alternating_depth_subtree_flips(p,a,b);\n            for(int r:ops){for(int\
    \ v=0;v<n;++v){int u=v,d=0;while(u>=0 && u!=r){u=p[u];++d;}if(u==r && d%2==0)a[v]^=1;}}assert(a==b);cout<<ops.size();}\n\
    \        else if(key==\"cf1739d\"){cin>>n>>k;V p(n,-1);for(int j=1;j<n;++j){cin>>p[j];--p[j];}auto\
    \ ans=root_reset_height_budget(p,k);assert(int(ans.reset.size())<=k);\n      \
    \      for(int v:ans.reset)p[v]=0;\n            V d(n);for(int v=1;v<n;++v)d[v]=d[p[v]]+1;\n\
    \            assert(*max_element(d.begin(),d.end())==ans.height);cout<<ans.height;}\n\
    \        else if(key==\"cf1946c\"){cin>>n>>k;auto p=root(n);auto ans=largest_smallest_cut_region(p,k);assert(int(ans.cut_child.size())==k);V\
    \ cut(n),sz(n);\n            for(int v:ans.cut_child){assert(!cut[v]);cut[v]=1;}\n\
    \            for(int v=0;v<n;++v){int u=v;while(p[u]>=0&&!cut[u])u=p[u];++sz[u];}for(int\
    \ x:sz)assert(!x || x>=ans.minimum_size);cout<<ans.minimum_size;}\n        else\
    \ if(key==\"cf911f\"){cin>>n;auto p=root(n);auto ans=maximum_leaf_removal_mileage(p);V\
    \ deg(n),gone(n);uint64_t gain=0;\n            for(int j=1;j<n;++j){++deg[j];++deg[p[j]];}assert(int(ans.moves.size())==n-1);\n\
    \            for(auto[u,v]:ans.moves){assert(!gone[u]&&!gone[v]&&deg[u]==1&&deg[v]==1&&u!=v);V\
    \ dist(n,-1);int x=0;\n                for(int j=u;j!=-1;j=p[j])dist[j]=x++;\n\
    \                int j=v,y=0;while(dist[j]<0){j=p[j];++y;}gain+=dist[j]+y;\n \
    \               gone[u]=1;if(p[u]>=0&&!gone[p[u]])--deg[p[u]];for(int z2=0;z2<n;++z2)if(!gone[z2]&&p[z2]==u)--deg[z2];}\n\
    \            assert(gain==ans.mileage);cout<<gain;}\n        else if(key==\"cf763a\"\
    ){cin>>n;auto p=root(n);V c(n);for(int&v:c)cin>>v;auto ans=one_hub_monochrome_branches(p,c);\n\
    \            if(ans.empty())cout<<\"NO\";else{for(int v=1;v<n;++v)if(c[v]!=c[p[v]])for(int\
    \ r:ans)assert(r==v||r==p[v]);cout<<\"YES\";}}\n        else if(key==\"abc148_f\"\
    ){int a,b;cin>>n>>a>>b;auto p=root(n);cout<<alternating_tree_tag_survival(p,a-1,b-1);}\n\
    \        else if(key==\"cf708c\"){cin>>n;auto p=root(n);for(int v:single_rewire_centroid_candidates(p))cout<<v<<\"\
    \ \";}\n        else if(key==\"cf1863e\"){uint32_t cycle;cin>>n>>m>>cycle;vector<uint32_t>h(n);for(auto&v:h)cin>>v;vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}\n\
    \            auto ans=cyclic_timetable_task_span(cycle,h,e);for(int i=0;i<n;++i)assert(ans.time[i]%cycle==h[i]);for(auto[a,b]:e)assert(ans.time[a]<=ans.time[b]);\n\
    \            auto [it,jt]=minmax_element(ans.time.begin(),ans.time.end());assert(*jt-*it==ans.span);cout<<ans.span;}\n\
    \        else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
  code: "#include \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\n#include \"\
    daily/algorithm/RootConnectedUnitClearing.hpp\"\n#include \"daily/algorithm/AlternatingDepthSubtreeFlips.hpp\"\
    \n#include \"daily/algorithm/RootResetHeightBudget.hpp\"\n#include \"daily/algorithm/LargestSmallestCutRegion.hpp\"\
    \n#include \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\n#include \"daily/algorithm/OneHubMonochromeBranches.hpp\"\
    \n#include \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\n#include \"daily/algorithm/SingleRewireCentroidCandidates.hpp\"\
    \n#include \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <string>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using P=pair<int,int>;\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    string key=argv[1];int n,k,m,test=1;\n    if(key==\"cf1739d\" || key==\"\
    cf1946c\" || key==\"cf1863e\")cin>>test;\n    auto root=[&](int N){vector<V>g(N);for(int\
    \ j=1;j<N;++j){int x,y;cin>>x>>y;--x;--y;g[x].push_back(y);g[y].push_back(x);}\n\
    \        V q{0},p(N,-1);for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}\n\
    \        return p;};\n    for(int z=0;z<test;++z){\n        if(key==\"cf1499f\"\
    ){cin>>n>>k;auto p=root(n);cout<<bounded_diameter_road_cut_count(p,k,998244353);}\n\
    \        else if(key==\"cf274b\"){cin>>n;auto p=root(n);vector<int32_t>w(n);for(auto&v:w)cin>>v;cout<<root_connected_unit_clearing(p,w).moves();}\n\
    \        else if(key==\"cf429a\"){cin>>n;auto p=root(n);V a(n),b(n);for(auto&v:a)cin>>v;for(auto&v:b)cin>>v;auto\
    \ ops=alternating_depth_subtree_flips(p,a,b);\n            for(int r:ops){for(int\
    \ v=0;v<n;++v){int u=v,d=0;while(u>=0 && u!=r){u=p[u];++d;}if(u==r && d%2==0)a[v]^=1;}}assert(a==b);cout<<ops.size();}\n\
    \        else if(key==\"cf1739d\"){cin>>n>>k;V p(n,-1);for(int j=1;j<n;++j){cin>>p[j];--p[j];}auto\
    \ ans=root_reset_height_budget(p,k);assert(int(ans.reset.size())<=k);\n      \
    \      for(int v:ans.reset)p[v]=0;\n            V d(n);for(int v=1;v<n;++v)d[v]=d[p[v]]+1;\n\
    \            assert(*max_element(d.begin(),d.end())==ans.height);cout<<ans.height;}\n\
    \        else if(key==\"cf1946c\"){cin>>n>>k;auto p=root(n);auto ans=largest_smallest_cut_region(p,k);assert(int(ans.cut_child.size())==k);V\
    \ cut(n),sz(n);\n            for(int v:ans.cut_child){assert(!cut[v]);cut[v]=1;}\n\
    \            for(int v=0;v<n;++v){int u=v;while(p[u]>=0&&!cut[u])u=p[u];++sz[u];}for(int\
    \ x:sz)assert(!x || x>=ans.minimum_size);cout<<ans.minimum_size;}\n        else\
    \ if(key==\"cf911f\"){cin>>n;auto p=root(n);auto ans=maximum_leaf_removal_mileage(p);V\
    \ deg(n),gone(n);uint64_t gain=0;\n            for(int j=1;j<n;++j){++deg[j];++deg[p[j]];}assert(int(ans.moves.size())==n-1);\n\
    \            for(auto[u,v]:ans.moves){assert(!gone[u]&&!gone[v]&&deg[u]==1&&deg[v]==1&&u!=v);V\
    \ dist(n,-1);int x=0;\n                for(int j=u;j!=-1;j=p[j])dist[j]=x++;\n\
    \                int j=v,y=0;while(dist[j]<0){j=p[j];++y;}gain+=dist[j]+y;\n \
    \               gone[u]=1;if(p[u]>=0&&!gone[p[u]])--deg[p[u]];for(int z2=0;z2<n;++z2)if(!gone[z2]&&p[z2]==u)--deg[z2];}\n\
    \            assert(gain==ans.mileage);cout<<gain;}\n        else if(key==\"cf763a\"\
    ){cin>>n;auto p=root(n);V c(n);for(int&v:c)cin>>v;auto ans=one_hub_monochrome_branches(p,c);\n\
    \            if(ans.empty())cout<<\"NO\";else{for(int v=1;v<n;++v)if(c[v]!=c[p[v]])for(int\
    \ r:ans)assert(r==v||r==p[v]);cout<<\"YES\";}}\n        else if(key==\"abc148_f\"\
    ){int a,b;cin>>n>>a>>b;auto p=root(n);cout<<alternating_tree_tag_survival(p,a-1,b-1);}\n\
    \        else if(key==\"cf708c\"){cin>>n;auto p=root(n);for(int v:single_rewire_centroid_candidates(p))cout<<v<<\"\
    \ \";}\n        else if(key==\"cf1863e\"){uint32_t cycle;cin>>n>>m>>cycle;vector<uint32_t>h(n);for(auto&v:h)cin>>v;vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}\n\
    \            auto ans=cyclic_timetable_task_span(cycle,h,e);for(int i=0;i<n;++i)assert(ans.time[i]%cycle==h[i]);for(auto[a,b]:e)assert(ans.time[a]<=ans.time[b]);\n\
    \            auto [it,jt]=minmax_element(ans.time.begin(),ans.time.end());assert(*jt-*it==ans.span);cout<<ans.span;}\n\
    \        else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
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
  path: tests/sequence_transport/official2_16.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_16.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_16.cpp
- /library/tests/sequence_transport/official2_16.cpp.html
title: tests/sequence_transport/official2_16.cpp
---
