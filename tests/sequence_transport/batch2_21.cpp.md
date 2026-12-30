---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AffineDescendantJumpToLeaf.hpp
    title: "\u5B50\u5B6B\u3078\u306E\u79FB\u52D5\u8CBB\u7528\u304C\u4E8C\u9802\u70B9\
      \u4FC2\u6570\u306E\u7A4D\u3068\u306A\u308B\u8449\u3078\u306E\u6700\u5C0F\u8CBB\
      \u7528"
  - icon: ':warning:'
    path: daily/algorithm/DepthCappedSubtreeGrants.hpp
    title: "\u9802\u70B9\u306E\u6DF1\u3055\u4E0A\u9650\u4ED8\u304D\u90E8\u5206\u6728\
      \u52A0\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/DescendantUpwardBudgetCoverage.hpp
    title: "\u5404\u5B50\u5B6B\u306E\u4E0A\u6607\u8DDD\u96E2\u4E0A\u9650\u5185\u306E\
      \u7956\u5148\u306B\u5BFE\u3059\u308B\u500B\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/HomecomingFirstVisitPrizes.hpp
    title: "\u5E30\u7740\u671F\u9650\u5185\u306E\u6B69\u9053\u3067\u521D\u8A2A\u554F\
      \u9802\u70B9\u3060\u3051\u306E\u5229\u5F97\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimaxRouteMissingRoadNumber.hpp
    title: "\u6728\u306E\u8FBA\u3078\u306E\u9806\u5217\u5272\u5F53\u3067\u5168\u5358\
      \u7D14\u8DEF MEX \u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MutuallyMeetingTreePathCover.hpp
    title: "\u6728\u306E\u5168\u8FBA\u3092\u4E92\u3044\u306B\u4EA4\u5DEE\u3059\u308B\
      \u5358\u7D14\u8DEF\u306B\u5206\u89E3\u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PreorderBandNearestLeaf.hpp
    title: "DFS\u756A\u53F7\u533A\u9593\u5185\u306E\u8449\u3078\u306E\u6728\u6700\u77ED\
      \u8DDD\u96E2\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/StackedReturnTicketPostcodeTour.hpp
    title: "\u30B9\u30BF\u30C3\u30AF\u9006\u9806\u306E\u5E30\u9084\u5236\u7D04\u4E0B\
      \u3067\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u521D\u8A2A\u554F\u756A\u53F7\
      \u5217"
  - icon: ':warning:'
    path: daily/algorithm/ToggleDetourDfsRootCounts.hpp
    title: "\u975E\u6728\u8FBA\u306E\u53CD\u8EE2\u66F4\u65B0\u306B\u5BFE\u3059\u308B\
      \u6307\u5B9ADFS\u6728\u306E\u6709\u52B9\u6839\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/WhiteComponentExpansionScore.hpp
    title: "\u6728\u306E\u96A3\u63A5\u9802\u70B9\u8FFD\u52A0\u6642\u306E\u672A\u9078\
      \u629E\u9023\u7D50\u6210\u5206\u30B5\u30A4\u30BA\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/HomecomingFirstVisitPrizes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomecomingFirstVisitPrizes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/HomecomingFirstVisitPrizes.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <tuple>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct HomecomingRoad{int a,b;std::uint32_t time;};\n\
    struct HomecomingTour{std::uint64_t score;std::vector<int> walk;};\ninline HomecomingTour\
    \ homecoming_first_visit_prizes(const std::vector<std::uint32_t>& prize,const\
    \ std::vector<HomecomingRoad>& roads,int depot,std::uint32_t budget){\n    using\
    \ namespace transport_detail;int n=size(prize.size());check(depot>=0 && depot<n);using\
    \ P=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<P>> g(n);for(auto[a,b,t]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n && t>0);g[a].emplace_back(b,t);g[b].emplace_back(a,t);}\n\
    \    std::vector<U> back(n,std::numeric_limits<U>::max());using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n    back[depot]=0;q.emplace(0,depot);while(!q.empty()){auto[d,v]=q.top();q.pop();if(d!=back[v])continue;\n\
    \        for(auto[u,t]:g[v])if(d+t<back[u]){back[u]=d+t;q.emplace(d+t,u);}}\n\
    \    struct Frame{int v;std::uint32_t rem;std::size_t next;};std::vector<Frame>\
    \ st{{depot,budget,0}};\n    std::vector<U> visits(n);visits[depot]=1;U score=prize[depot];HomecomingTour\
    \ ans{score,{depot}};\n    while(!st.empty()){auto& f=st.back();if(f.next==0 &&\
    \ f.v==depot && score>ans.score){ans.score=score;ans.walk.clear();for(const auto&\
    \ z:st)ans.walk.push_back(z.v);}\n        if(f.next==g[f.v].size()){int v=f.v;st.pop_back();if(--visits[v]==0)score-=prize[v];continue;}\n\
    \        auto[u,w]=g[f.v][f.next++];if(w>f.rem || back[u]>f.rem-w)continue;\n\
    \        auto rem=f.rem-w;if(visits[u]++==0)score+=prize[u];st.push_back({u,rem,0});\n\
    \    }return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DepthCappedSubtreeGrants.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DepthCappedSubtreeGrants.hpp.html\n\
    #line 5 \"daily/algorithm/DepthCappedSubtreeGrants.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DepthGrant{int source;std::uint32_t limit;std::int32_t amount;};\n\
    inline std::vector<std::int64_t> depth_capped_subtree_grants(const std::vector<int>&\
    \ p,const std::vector<DepthGrant>& grants){\n    using namespace transport_detail;Tree\
    \ t(p);size(grants.size());using I=std::int64_t;\n    std::vector<std::vector<std::pair<std::size_t,I>>>\
    \ by(t.n);\n    for(auto[v,h,x]:grants){check(v>=0 && v<t.n);auto until=std::min<U>(t.n,U(t.depth[v])+h+1);by[v].emplace_back(static_cast<std::size_t>(until),x);}\n\
    \    std::vector<I> cancel(static_cast<std::size_t>(t.n)+1),ans(t.n);\n    std::vector<std::tuple<int,I,bool>>\
    \ st{{t.root,0,false}};\n    while(!st.empty()){auto[v,base,out]=st.back();st.pop_back();if(out){for(auto[d,x]:by[v])cancel[d]+=x;continue;}\n\
    \        I cur=base+cancel[t.depth[v]];for(auto[d,x]:by[v]){cur+=x;cancel[d]-=x;}\n\
    \        ans[v]=cur;st.emplace_back(v,0,true);for(int u:t.child[v])st.emplace_back(u,cur,false);\n\
    \    }return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DescendantUpwardBudgetCoverage.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendantUpwardBudgetCoverage.hpp.html\n\
    #line 5 \"daily/algorithm/DescendantUpwardBudgetCoverage.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> descendant_upward_budget_coverage(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& length,const std::vector<std::uint64_t>&\
    \ budget){\n    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && p.size()==budget.size());\n    std::vector<int> path,ans(t.n);std::vector<U>\
    \ dist(t.n),on_path;for(int v:t.order)if(v!=t.root)dist[v]=dist[p[v]]+length[v];\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();if(out){on_path.pop_back();path.pop_back();continue;}\n\
    \        if(!path.empty()){U threshold=dist[v]>budget[v]?dist[v]-budget[v]:0;auto\
    \ it=std::lower_bound(on_path.begin(),on_path.end(),threshold);\n            if(it!=on_path.end()){int\
    \ top=path[static_cast<std::size_t>(it-on_path.begin())];++ans[p[v]];if(p[top]>=0)--ans[p[top]];}}\n\
    \        path.push_back(v);on_path.push_back(dist[v]);st.emplace_back(v,true);for(int\
    \ u:t.child[v])st.emplace_back(u,false);}\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)ans[p[*it]]+=ans[*it];\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimaxRouteMissingRoadNumber.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimaxRouteMissingRoadNumber.hpp.html\n\
    #line 5 \"daily/algorithm/MinimaxRouteMissingRoadNumber.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<int,std::vector<int>> minimax_route_missing_road_number(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);std::vector<int>\
    \ label(t.n,-1);int next=0;\n    for(int v=0;v<t.n;++v)if(t.child[v].size()+(p[v]>=0)>=3){\n\
    \        if(p[v]>=0)label[v]=next++;\n        for(int u:t.child[v]){if(next==3)break;label[u]=next++;}\n\
    \        break;\n    }\n    const int worst=next==3?2:t.n-1;for(int v=0;v<t.n;++v)if(v!=t.root\
    \ && label[v]==-1)label[v]=next++;\n    return {worst,std::move(label)};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MutuallyMeetingTreePathCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyMeetingTreePathCover.hpp.html\n\
    #line 4 \"daily/algorithm/MutuallyMeetingTreePathCover.hpp\"\n#include <optional>\n\
    #line 6 \"daily/algorithm/MutuallyMeetingTreePathCover.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::pair<int,int>>> mutually_meeting_tree_path_cover(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);std::vector<int>\
    \ leaves;int hub=-1;\n    for(int v=0;v<t.n;++v){auto deg=t.child[v].size()+(p[v]>=0);if(deg==1)leaves.push_back(v);\n\
    \        if(deg>=3){if(hub>=0)return std::nullopt;hub=v;}}\n    std::vector<std::pair<int,int>>\
    \ result;\n    if(hub<0){if(!leaves.empty())result.emplace_back(leaves[0],leaves[1]);}\n\
    \    else for(int v:leaves)result.emplace_back(hub,v);\n    return result;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/WhiteComponentExpansionScore.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteComponentExpansionScore.hpp.html\n\
    #line 5 \"daily/algorithm/WhiteComponentExpansionScore.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,int> white_component_expansion_score(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);using\
    \ I=std::int64_t;std::vector<int> part(t.n,1);std::vector<I> score(t.n);\n   \
    \ score[t.root]=t.n;for(int d:t.depth)score[t.root]+=d;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)part[p[*it]]+=part[*it];\n\
    \    int best=t.root;for(int v:t.order){if(p[v]>=0)score[v]=score[p[v]]+t.n-2*I(part[v]);if(score[v]>score[best])best=v;}\n\
    \    return {score[best],best};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AffineDescendantJumpToLeaf.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 6 \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::pair<std::vector<std::int64_t>,std::vector<int>> affine_descendant_jump_to_leaf(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& a,const std::vector<std::int32_t>&\
    \ b){\n    using namespace transport_detail;Tree t(p);Preorder e(t);check(a.size()==p.size()\
    \ && b.size()==p.size());using I=std::int64_t;\n    U ma=0,mb=0;auto magnitude=[](I\
    \ v){return U(v<0?-v:v);};for(int v=0;v<t.n;++v){ma=std::max(ma,magnitude(a[v]));mb=std::max(mb,magnitude(b[v]));}\n\
    \    if(ma*mb>U(std::numeric_limits<I>::max())/U(t.n))throw std::overflow_error(\"\
    affine fare bound\");\n    auto x=a;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    std::size_t base=1;while(base<p.size())base*=2;std::vector<std::size_t> root(2*base);\n\
    \    struct Node{int line;std::size_t left=0,right=0;};std::vector<Node> hull{{-1,0,0}};\n\
    \    std::vector<I> cost(t.n);std::vector<int> next(t.n,-1);\n    auto value=[&](int\
    \ line,std::int32_t at){return std::pair<I,int>{I(b[line])*at+cost[line],line};};\n\
    \    auto put=[&](auto&& self,std::size_t node,std::size_t lo,std::size_t hi,int\
    \ id)->std::size_t{\n        if(node==0){hull.push_back({id,0,0});return hull.size()-1;}auto\
    \ mid=lo+(hi-lo)/2;\n        int cur=hull[node].line;if(value(id,x[mid])<value(cur,x[mid])){std::swap(id,cur);hull[node].line=cur;}\n\
    \        if(hi-lo>1){if(value(id,x[lo])<value(cur,x[lo]))hull[node].left=self(self,hull[node].left,lo,mid,id);\n\
    \            else if(value(id,x[hi-1])<value(cur,x[hi-1]))hull[node].right=self(self,hull[node].right,mid,hi,id);}\n\
    \        return node;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto at=std::size_t(std::lower_bound(x.begin(),x.end(),a[v])-x.begin());\n\
    \        std::optional<std::pair<I,int>> best;auto probe=[&](std::size_t node){std::size_t\
    \ lo=0,hi=x.size();\n            while(node){auto val=value(hull[node].line,a[v]);if(!best\
    \ || val<*best)best=val;if(hi-lo==1)break;\n                auto mid=lo+(hi-lo)/2;if(at<mid){hi=mid;node=hull[node].left;}else{lo=mid;node=hull[node].right;}}};\n\
    \        for(std::size_t l=base+e.first[v]+1,r=base+e.past[v];l<r;l/=2,r/=2){if(l%2)probe(root[l++]);if(r%2)probe(root[--r]);}\n\
    \        if(best){cost[v]=best->first;next[v]=best->second;}\n        for(auto\
    \ i=base+e.first[v];i;i/=2)root[i]=put(put,root[i],0,x.size(),v);\n    }\n   \
    \ return {std::move(cost),std::move(next)};\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/PreorderBandNearestLeaf.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PreorderBandNearestLeaf.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\
    \n\nnamespace eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t\
    \ leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 5 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n\nnamespace eez::daily {\n\n// compose(newer, older) applies older first, then\
    \ newer.\ntemplate<class S, class F, class Op, class Mapping, class Compose>\n\
    class LazySegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    [[no_unique_address]] Mapping map_;\n\
    \    [[no_unique_address]] Compose compose_;\n    std::vector<S> tree_;\n    std::vector<std::optional<F>>\
    \ lazy_;\n\n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]);\
    \ }\n    void cover(I k, const F& f) {\n        tree_[k] = map_(f, tree_[k]);\n\
    \        if (k < base_) {\n            if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n\
    \            else lazy_[k] = f;\n        }\n    }\n    void push(I k) {\n    \
    \    if (!lazy_[k]) return;\n        cover(2 * k, *lazy_[k]);\n        cover(2\
    \ * k + 1, *lazy_[k]);\n        lazy_[k].reset();\n    }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"lazy segment\
    \ tree range\");\n    }\n    void edit(I k, I a, I b, I l, I r, const F& f) {\n\
    \        if (r <= a || b <= l) return;\n        if (l <= a && b <= r) { cover(k,\
    \ f); return; }\n        push(k);\n        const I m = a + (b - a) / 2;\n    \
    \    edit(2 * k, a, m, l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n  \
    \      pull(k);\n    }\n    S query(I k, I a, I b, I l, I r) {\n        if (r\
    \ <= a || b <= l) return identity_;\n        if (l <= a && b <= r) return tree_[k];\n\
    \        push(k);\n        const I m = a + (b - a) / 2;\n        S left = query(2\
    \ * k, a, m, l, r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n\
    \    }\n    I leaf(I i) {\n        for (I k = 1, a = 0, b = base_; k < base_;)\
    \ {\n            push(k);\n            const I m = a + (b - a) / 2;\n        \
    \    if (i < m) { k *= 2; b = m; }\n            else { k = 2 * k + 1; a = m; }\n\
    \        }\n        return base_ + i;\n    }\n    template<bool Forward, class\
    \ Pred>\n    std::optional<I> search(I k, I a, I b, I cut, S& acc, const Pred&\
    \ ok) {\n        if constexpr (Forward) { if (b <= cut || a >= n_) return std::nullopt;\
    \ }\n        else { if (a >= cut) return std::nullopt; }\n        if ((Forward\
    \ && cut <= a && b <= n_) || (!Forward && b <= cut)) {\n            S next = Forward\
    \ ? op_(acc, tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc\
    \ = std::move(next); return std::nullopt; }\n            if (b - a == 1) return\
    \ Forward ? a : b;\n        }\n        push(k);\n        const I m = a + (b -\
    \ a) / 2;\n        if constexpr (Forward) {\n            if (auto z = search<true>(2\
    \ * k, a, m, cut, acc, ok)) return z;\n            return search<true>(2 * k +\
    \ 1, m, b, cut, acc, ok);\n        } else {\n            if (auto z = search<false>(2\
    \ * k + 1, m, b, cut, acc, ok)) return z;\n            return search<false>(2\
    \ * k, a, m, cut, acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I\
    \ n, S identity, Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 7 \"daily/algorithm/PreorderBandNearestLeaf.hpp\"\
    \n\nnamespace eez::daily {\nstruct PreorderLeafQuery{int station,first,past;};\n\
    inline std::vector<std::optional<std::pair<std::int64_t,int>>> preorder_band_nearest_leaf(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<PreorderLeafQuery>&\
    \ queries){\n    using namespace transport_detail;Tree t(p);Preorder e(t);check(p.size()==length.size());int\
    \ count=size(queries.size());using I=std::int64_t;using S=std::pair<I,int>;S none{std::numeric_limits<I>::max(),-1};\n\
    \    std::vector<I> depth(t.n);std::vector<S> leaves(t.n,none);for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+length[v];if(t.child[v].empty())leaves[e.first[v]]={depth[v],v};}\n\
    \    auto op=[](S a,S b){return std::min(a,b);};auto map=[](I z,S a){if(a.second>=0)a.first+=z;return\
    \ a;};std::plus<I> compose;\n    LazySegmentTree<S,I,decltype(op),decltype(map),decltype(compose)>\
    \ seg(std::move(leaves),none,op,map,compose);\n    std::vector<std::vector<int>>\
    \ ask(t.n);for(int i=0;i<count;++i){auto[v,l,r]=queries[i];check(v>=0 && v<t.n\
    \ && l>=0 && l<=r && r<=t.n);ask[v].push_back(i);}\n    std::vector<std::optional<S>>\
    \ ans(count);\n    auto move=[&](int v,I d){seg.apply(0,e.first[v],d);seg.apply(e.first[v],e.past[v],-d);seg.apply(e.past[v],t.n,d);};\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();\n\
    \        if(out){if(p[v]>=0)move(v,-I(length[v]));continue;}if(p[v]>=0)move(v,length[v]);\n\
    \        for(int i:ask[v]){auto z=seg.fold(queries[i].first,queries[i].past);if(z.second>=0)ans[i]=z;}\n\
    \        st.emplace_back(v,true);for(int u:t.child[v])st.emplace_back(u,false);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ToggleDetourDfsRootCounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleDetourDfsRootCounts.hpp.html\n\
    #line 6 \"daily/algorithm/ToggleDetourDfsRootCounts.hpp\"\n#include <set>\n#include\
    \ <iterator>\n\nnamespace eez::daily {\ninline std::vector<int> toggle_detour_dfs_root_counts(const\
    \ std::vector<int>& p,const std::vector<std::pair<int,int>>& toggles){\n    using\
    \ namespace transport_detail;Tree t(p);Preorder e(t);size(toggles.size());using\
    \ S=std::pair<int,int>;\n    auto op=[](S a,S b){if(a.second==0)return b;if(b.second==0)return\
    \ a;if(a.first!=b.first)return std::min(a,b);return S{a.first,a.second+b.second};};\n\
    \    auto map=[](int d,S a){if(a.second)a.first+=d;return a;};std::plus<int> compose;\n\
    \    LazySegmentTree<S,int,decltype(op),decltype(map),decltype(compose)> seg(std::vector<S>(t.n,{0,1}),{0,0},op,map,compose);\n\
    \    std::set<std::pair<int,int>> active;std::vector<int> counts;\n    for(auto\
    \ [a,b]:toggles){check(a>=0 && a<t.n && b>=0 && b<t.n && a!=b && p[a]!=b && p[b]!=a);\n\
    \        if(e.first[a]>e.first[b])std::swap(a,b);\n        auto [it,added]=active.emplace(a,b);if(!added)active.erase(it);int\
    \ delta=added?1:-1;\n        if(!e.contains(a,b)){seg.apply(0,e.first[a],delta);seg.apply(e.past[a],e.first[b],delta);seg.apply(e.past[b],t.n,delta);}\n\
    \        else{const auto& children=t.child[a];auto pos=std::upper_bound(children.begin(),children.end(),e.first[b],[&](int\
    \ i,int c){return i<e.first[c];});\n            int child=*std::prev(pos);seg.apply(e.first[child],e.first[b],delta);seg.apply(e.past[b],e.past[child],delta);}\n\
    \        auto [level,count]=seg.all_fold();counts.push_back(level==0?count:0);}\n\
    \    return counts;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedReturnTicketPostcodeTour.hpp.html\n\
    #line 4 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\n#include <numeric>\n\
    #line 6 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\n#include <string>\n\
    #line 8 \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PostcodeFlightTour{std::vector<int> order,from;};\ninline std::optional<PostcodeFlightTour>\
    \ stacked_return_ticket_postcode_tour(const std::vector<std::string>& code,const\
    \ std::vector<std::pair<int,int>>& roads){\n    using namespace transport_detail;int\
    \ n=size(code.size());std::vector<std::vector<int>> g(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n    if(n==0)return\
    \ PostcodeFlightTour{};\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return code[a]<code[b];});\n    for(int i=0;i<n;++i)check(!code[i].empty()\
    \ && code[i].size()==code[0].size() && (i==0 || code[order[i]]!=code[order[i-1]]));\n\
    \    int start=order[0];std::vector<int> stack{start},used(n),depth(n,-1);used[start]=1;depth[start]=0;PostcodeFlightTour\
    \ ans{{start},{-1}};\n    for(int cnt=1;cnt<n;++cnt){bool found=false;\n     \
    \   for(int v:order)if(!used[v]){int last=-1;for(int x:g[v])last=std::max(last,depth[x]);if(last<0)continue;\n\
    \            std::vector<int> seen(n),q;for(int i=0;i<=last;++i){seen[stack[i]]=1;q.push_back(stack[i]);}\n\
    \            for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(!used[u]\
    \ && !seen[u]){seen[u]=1;q.push_back(u);}\n            if(q.size()!=static_cast<std::size_t>(n-cnt+last+1))continue;\n\
    \            while(static_cast<int>(stack.size())>last+1){depth[stack.back()]=-1;stack.pop_back();}\n\
    \            ans.from.push_back(stack.back());ans.order.push_back(v);used[v]=1;depth[v]=static_cast<int>(stack.size());stack.push_back(v);found=true;break;\n\
    \        }\n        if(!found)return std::nullopt;\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n#line 12 \"tests/sequence_transport/batch2_21.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#line 16 \"tests/sequence_transport/batch2_21.cpp\"\
    \nusing namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ M=vector<V>;using U=uint64_t;using I=int64_t;\nint main(){int checks=0;auto\
    \ ck=[&](bool v){assert(v);++checks;};mt19937 rng(817673);auto R=[&](int n){return\
    \ int(rng()%n);};\n    for(int it=0;it<190;++it){int n=1+R(7);V p(n,-1);M adj(n);vector<P>\
    \ edges;for(int i=1;i<n;++i){p[i]=R(i);edges.emplace_back(p[i],i);adj[p[i]].push_back(i);adj[i].push_back(p[i]);}\n\
    \        auto paths=[&](int a,int b){V prev(n,-1),q{a};prev[a]=a;for(size_t i=0;i<q.size();++i)for(int\
    \ u:adj[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}\n            V path{b};while(path.back()!=a)path.push_back(prev[path.back()]);reverse(path.begin(),path.end());return\
    \ path;};\n        auto isdesc=[&](int v,int u){while(u>=0 && u!=v)u=p[u];return\
    \ u==v;};\n        vector<uint32_t>w(n);vector<U>limit(n);vector<int32_t>a(n),b(n);for(int\
    \ i=0;i<n;++i){w[i]=R(7);limit[i]=R(14);a[i]=R(21)-10;b[i]=R(21)-10;}\n      \
    \  auto weighted=[&](const V& path){I total=0;for(size_t j=1;j<path.size();++j){int\
    \ x=path[j],y=path[j-1];total+=w[p[x]==y?x:y];}return total;};\n        int cnt=R(9);vector<DepthGrant>\
    \ gs;vector<I> sum(n,0);for(int j=0;j<cnt;++j){int v=R(n),dep=R(9),val=R(17)-8;gs.push_back({v,uint32_t(dep),val});\n\
    \            for(int u=0;u<n;++u)if(isdesc(v,u) && int(paths(v,u).size())-1<=dep)sum[u]+=val;}\n\
    \        ck(depth_capped_subtree_grants(p,gs)==sum);V up(n);for(int v=0;v<n;++v)for(int\
    \ u=0;u<n;++u)if(u!=v && isdesc(v,u) && U(weighted(paths(v,u)))<=limit[u])++up[v];\n\
    \        ck(descendant_upward_budget_coverage(p,w,limit)==up);\n        auto [fare,next]=affine_descendant_jump_to_leaf(p,a,b);vector<I>\
    \ naive(n,0);for(int v=n-1;v>=0;--v){I best=numeric_limits<I>::max();\n      \
    \      for(int u=0;u<n;++u)if(u!=v && isdesc(v,u))best=min(best,I(a[v])*b[u]+naive[u]);\n\
    \            if(best!=numeric_limits<I>::max()){naive[v]=best;ck(next[v]!=v &&\
    \ isdesc(v,next[v]) && naive[v]==I(a[v])*b[next[v]]+naive[next[v]]);}else ck(next[v]==-1);}\n\
    \        ck(fare==naive);\n        V order;auto preorder=[&](auto&& self,int v)->void{order.push_back(v);V\
    \ child;for(int u=0;u<n;++u)if(p[u]==v)child.push_back(u);for(int u:child)self(self,u);};preorder(preorder,0);\n\
    \        vector<PreorderLeafQuery> qs;vector<optional<pair<I,int>>> expected;for(int\
    \ q=0;q<16;++q){int v=R(n),l=R(n+1),r=R(n+1);if(l>r)swap(l,r);qs.push_back({v,l,r});optional<pair<I,int>>\
    \ best;\n            for(int i=l;i<r;++i){int u=order[i];if(find(p.begin(),p.end(),u)==p.end()){pair<I,int>\
    \ val{weighted(paths(v,u)),u};if(!best || val<*best)best=val;}}expected.push_back(best);}\n\
    \        ck(preorder_band_nearest_leaf(p,w,qs)==expected);\n        V label(n-1);iota(label.begin(),label.end(),0);auto\
    \ mex=[&](V const& labs){int worst=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u){int\
    \ code=0;auto path=paths(v,u);for(size_t z=1;z<path.size();++z){int y=path[z],x=path[z-1];code|=1<<labs[(p[y]==x?y:x)-1];}\n\
    \                    worst=max(worst,int(countr_one(unsigned(code))));}\n    \
    \        return worst;};\n        int best=n;do{best=min(best,mex(label));}while(next_permutation(label.begin(),label.end()));auto\
    \ [score,labs]=minimax_route_missing_road_number(p);labs.erase(labs.begin());ck(best==score\
    \ && best==mex(labs));sort(labs.begin(),labs.end());ck(labs==label);\n       \
    \ vector<P> toggles,possible;for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(p[u]!=v\
    \ && p[v]!=u)possible.emplace_back(u,v);\n        set<P> active;V good;for(int\
    \ j=0;j<15 && !possible.empty();++j){auto e=possible[R(int(possible.size()))];toggles.push_back(e);if(!active.erase(e))active.insert(e);\n\
    \            int roots=0;for(int s=0;s<n;++s){bool valid=true;for(auto[x,y]:active){auto\
    \ ax=paths(s,x),ay=paths(s,y);\n                    if(find(ax.begin(),ax.end(),y)==ax.end()\
    \ && find(ay.begin(),ay.end(),x)==ay.end())valid=false;}roots+=valid;}good.push_back(roots);}\n\
    \        ck(toggle_detour_dfs_root_counts(p,toggles)==good);\n        auto cover=mutually_meeting_tree_path_cover(p);vector<pair<int,int>>\
    \ pieces;for(int x=0;x<n;++x)for(int y=x+1;y<n;++y){int vm=0,em=0;auto path=paths(x,y);for(int\
    \ u:path)vm|=1<<u;\n            for(size_t i=1;i<path.size();++i){int v=path[i],u=path[i-1];em|=1<<((p[v]==u?v:u)-1);}pieces.emplace_back(em,vm);}\n\
    \        int all=(1<<(n-1))-1;auto search=[&](auto&& self,int used,V touched)->bool{if(used==all)return\
    \ true;int first=(all^used)&-(all^used);\n            for(auto[e,v]:pieces)if((e&first)\
    \ && !(e&used) && all_of(touched.begin(),touched.end(),[&](int s){return (s&v)!=0;})){\n\
    \                auto more=touched;more.push_back(v);if(self(self,used|e,more))return\
    \ true;}\n            return false;};ck(bool(cover)==search(search,0,{}));\n \
    \       if(cover){int used=0;V vs;for(auto[a0,b0]:*cover){int em=0,vm=0;auto path=paths(a0,b0);for(int\
    \ u:path)vm|=1<<u;\n                for(size_t h=1;h<path.size();++h){int u=path[h],v=path[h-1];em|=1<<((p[u]==v?u:v)-1);}ck(em\
    \ && !(used&em));for(int v:vs)ck(vm&v);used|=em;vs.push_back(vm);}ck(used==all);}\n\
    \        // Enumerate every legal opening sequence, measuring the real remaining\
    \ white component each step.\n        auto open=[&](auto&& self,int done)->int{if(done==(1<<n)-1)return\
    \ 0;int value=0;for(int v=0;v<n;++v)if(!(done>>v&1) && (!done || any_of(adj[v].begin(),adj[v].end(),[&](int\
    \ u){return done>>u&1;}))){\n                    V q{v};int seen=done|(1<<v);for(size_t\
    \ j=0;j<q.size();++j)for(int u:adj[q[j]])if(!(seen>>u&1)){q.push_back(u);seen|=1<<u;}\n\
    \                    value=max(value,int(q.size())+self(self,done|(1<<v)));}\n\
    \            return value;};\n        auto maxscore=white_component_expansion_score(p);ck(maxscore.first==open(open,0));ck(maxscore.first==n+open(open,1<<maxscore.second));\n\
    \    }\n    for(int t=0;t<240;++t){int n=1+R(6),budget=R(11),depot=R(n);vector<uint32_t>\
    \ prize(n);for(auto& x:prize)x=R(13);\n        vector<HomecomingRoad> road;M costs(n,V(n,999));for(int\
    \ a=0;a<n;++a)for(int b=0;b<a;++b)if(R(3)){int w=1+R(5);road.push_back({a,b,uint32_t(w)});costs[a][b]=costs[b][a]=w;}\n\
    \        vector<M> dp(budget+1,M(n,V(1<<n)));dp[0][depot][1<<depot]=1;int best=0;for(int\
    \ h=0;h<=budget;++h)for(int a=0;a<n;++a)for(int mask=0;mask<(1<<n);++mask)if(dp[h][a][mask]){\n\
    \            int sum=0;for(int i=0;i<n;++i)if(mask>>i&1)sum+=prize[i];if(a==depot)best=max(best,sum);\n\
    \            for(int b=0;b<n;++b)if(h+costs[a][b]<=budget)dp[h+costs[a][b]][b][mask|1<<b]=1;}\n\
    \        auto r=homecoming_first_visit_prizes(prize,road,depot,budget);int time=0,sum=0;V\
    \ seen(n);for(size_t i=0;i<r.walk.size();++i){int u=r.walk[i];if(!seen[u]++)sum+=prize[u];if(i)time+=costs[r.walk[i-1]][u];}\n\
    \        ck(r.score==U(best) && sum==best && time<=budget && r.walk.front()==depot\
    \ && r.walk.back()==depot);\n        vector<string> code(n);V ix(n);iota(ix.begin(),ix.end(),0);shuffle(ix.begin(),ix.end(),rng);for(int\
    \ i=0;i<n;++i)code[i]=to_string(10+ix[i]);vector<P> e;for(auto[a,b,w]:road)e.emplace_back(a,b);\n\
    \        optional<string> optimum;auto tour=[&](auto&& self,int mask,V st,string\
    \ zip)->void{if(mask==(1<<n)-1){if(!optimum || zip<*optimum)optimum=zip;return;}\n\
    \            if(st.empty())return;\n            for(int v=0;v<n;++v)if(!(mask>>v&1)\
    \ && costs[st.back()][v]<999){auto more=st;more.push_back(v);self(self,mask|(1<<v),more,zip+code[v]);}\n\
    \            st.pop_back();self(self,mask,st,zip);};\n        for(int v=0;v<n;++v)tour(tour,1<<v,{v},code[v]);\n\
    \        auto z=stacked_return_ticket_postcode_tour(code,e);ck(bool(z)==bool(optimum));if(z){string\
    \ zip;V st;for(size_t i=0;i<z->order.size();++i){int v=z->order[i],u=z->from[i];zip+=code[v];if(i){while(!st.empty()\
    \ && st.back()!=u)st.pop_back();ck(!st.empty() && costs[u][v]<999);}st.push_back(v);}ck(zip==*optimum);}\n\
    \    }\n    std::cout<<checks<<\" comparisons\\n\";\n}\n"
  code: "#include \"daily/algorithm/HomecomingFirstVisitPrizes.hpp\"\n#include \"\
    daily/algorithm/DepthCappedSubtreeGrants.hpp\"\n#include \"daily/algorithm/DescendantUpwardBudgetCoverage.hpp\"\
    \n#include \"daily/algorithm/MinimaxRouteMissingRoadNumber.hpp\"\n#include \"\
    daily/algorithm/MutuallyMeetingTreePathCover.hpp\"\n#include \"daily/algorithm/WhiteComponentExpansionScore.hpp\"\
    \n#include \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\n#include \"daily/algorithm/PreorderBandNearestLeaf.hpp\"\
    \n#include \"daily/algorithm/ToggleDetourDfsRootCounts.hpp\"\n#include \"daily/algorithm/StackedReturnTicketPostcodeTour.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using M=vector<V>;using U=uint64_t;using I=int64_t;\nint main(){int\
    \ checks=0;auto ck=[&](bool v){assert(v);++checks;};mt19937 rng(817673);auto R=[&](int\
    \ n){return int(rng()%n);};\n    for(int it=0;it<190;++it){int n=1+R(7);V p(n,-1);M\
    \ adj(n);vector<P> edges;for(int i=1;i<n;++i){p[i]=R(i);edges.emplace_back(p[i],i);adj[p[i]].push_back(i);adj[i].push_back(p[i]);}\n\
    \        auto paths=[&](int a,int b){V prev(n,-1),q{a};prev[a]=a;for(size_t i=0;i<q.size();++i)for(int\
    \ u:adj[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}\n            V path{b};while(path.back()!=a)path.push_back(prev[path.back()]);reverse(path.begin(),path.end());return\
    \ path;};\n        auto isdesc=[&](int v,int u){while(u>=0 && u!=v)u=p[u];return\
    \ u==v;};\n        vector<uint32_t>w(n);vector<U>limit(n);vector<int32_t>a(n),b(n);for(int\
    \ i=0;i<n;++i){w[i]=R(7);limit[i]=R(14);a[i]=R(21)-10;b[i]=R(21)-10;}\n      \
    \  auto weighted=[&](const V& path){I total=0;for(size_t j=1;j<path.size();++j){int\
    \ x=path[j],y=path[j-1];total+=w[p[x]==y?x:y];}return total;};\n        int cnt=R(9);vector<DepthGrant>\
    \ gs;vector<I> sum(n,0);for(int j=0;j<cnt;++j){int v=R(n),dep=R(9),val=R(17)-8;gs.push_back({v,uint32_t(dep),val});\n\
    \            for(int u=0;u<n;++u)if(isdesc(v,u) && int(paths(v,u).size())-1<=dep)sum[u]+=val;}\n\
    \        ck(depth_capped_subtree_grants(p,gs)==sum);V up(n);for(int v=0;v<n;++v)for(int\
    \ u=0;u<n;++u)if(u!=v && isdesc(v,u) && U(weighted(paths(v,u)))<=limit[u])++up[v];\n\
    \        ck(descendant_upward_budget_coverage(p,w,limit)==up);\n        auto [fare,next]=affine_descendant_jump_to_leaf(p,a,b);vector<I>\
    \ naive(n,0);for(int v=n-1;v>=0;--v){I best=numeric_limits<I>::max();\n      \
    \      for(int u=0;u<n;++u)if(u!=v && isdesc(v,u))best=min(best,I(a[v])*b[u]+naive[u]);\n\
    \            if(best!=numeric_limits<I>::max()){naive[v]=best;ck(next[v]!=v &&\
    \ isdesc(v,next[v]) && naive[v]==I(a[v])*b[next[v]]+naive[next[v]]);}else ck(next[v]==-1);}\n\
    \        ck(fare==naive);\n        V order;auto preorder=[&](auto&& self,int v)->void{order.push_back(v);V\
    \ child;for(int u=0;u<n;++u)if(p[u]==v)child.push_back(u);for(int u:child)self(self,u);};preorder(preorder,0);\n\
    \        vector<PreorderLeafQuery> qs;vector<optional<pair<I,int>>> expected;for(int\
    \ q=0;q<16;++q){int v=R(n),l=R(n+1),r=R(n+1);if(l>r)swap(l,r);qs.push_back({v,l,r});optional<pair<I,int>>\
    \ best;\n            for(int i=l;i<r;++i){int u=order[i];if(find(p.begin(),p.end(),u)==p.end()){pair<I,int>\
    \ val{weighted(paths(v,u)),u};if(!best || val<*best)best=val;}}expected.push_back(best);}\n\
    \        ck(preorder_band_nearest_leaf(p,w,qs)==expected);\n        V label(n-1);iota(label.begin(),label.end(),0);auto\
    \ mex=[&](V const& labs){int worst=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u){int\
    \ code=0;auto path=paths(v,u);for(size_t z=1;z<path.size();++z){int y=path[z],x=path[z-1];code|=1<<labs[(p[y]==x?y:x)-1];}\n\
    \                    worst=max(worst,int(countr_one(unsigned(code))));}\n    \
    \        return worst;};\n        int best=n;do{best=min(best,mex(label));}while(next_permutation(label.begin(),label.end()));auto\
    \ [score,labs]=minimax_route_missing_road_number(p);labs.erase(labs.begin());ck(best==score\
    \ && best==mex(labs));sort(labs.begin(),labs.end());ck(labs==label);\n       \
    \ vector<P> toggles,possible;for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(p[u]!=v\
    \ && p[v]!=u)possible.emplace_back(u,v);\n        set<P> active;V good;for(int\
    \ j=0;j<15 && !possible.empty();++j){auto e=possible[R(int(possible.size()))];toggles.push_back(e);if(!active.erase(e))active.insert(e);\n\
    \            int roots=0;for(int s=0;s<n;++s){bool valid=true;for(auto[x,y]:active){auto\
    \ ax=paths(s,x),ay=paths(s,y);\n                    if(find(ax.begin(),ax.end(),y)==ax.end()\
    \ && find(ay.begin(),ay.end(),x)==ay.end())valid=false;}roots+=valid;}good.push_back(roots);}\n\
    \        ck(toggle_detour_dfs_root_counts(p,toggles)==good);\n        auto cover=mutually_meeting_tree_path_cover(p);vector<pair<int,int>>\
    \ pieces;for(int x=0;x<n;++x)for(int y=x+1;y<n;++y){int vm=0,em=0;auto path=paths(x,y);for(int\
    \ u:path)vm|=1<<u;\n            for(size_t i=1;i<path.size();++i){int v=path[i],u=path[i-1];em|=1<<((p[v]==u?v:u)-1);}pieces.emplace_back(em,vm);}\n\
    \        int all=(1<<(n-1))-1;auto search=[&](auto&& self,int used,V touched)->bool{if(used==all)return\
    \ true;int first=(all^used)&-(all^used);\n            for(auto[e,v]:pieces)if((e&first)\
    \ && !(e&used) && all_of(touched.begin(),touched.end(),[&](int s){return (s&v)!=0;})){\n\
    \                auto more=touched;more.push_back(v);if(self(self,used|e,more))return\
    \ true;}\n            return false;};ck(bool(cover)==search(search,0,{}));\n \
    \       if(cover){int used=0;V vs;for(auto[a0,b0]:*cover){int em=0,vm=0;auto path=paths(a0,b0);for(int\
    \ u:path)vm|=1<<u;\n                for(size_t h=1;h<path.size();++h){int u=path[h],v=path[h-1];em|=1<<((p[u]==v?u:v)-1);}ck(em\
    \ && !(used&em));for(int v:vs)ck(vm&v);used|=em;vs.push_back(vm);}ck(used==all);}\n\
    \        // Enumerate every legal opening sequence, measuring the real remaining\
    \ white component each step.\n        auto open=[&](auto&& self,int done)->int{if(done==(1<<n)-1)return\
    \ 0;int value=0;for(int v=0;v<n;++v)if(!(done>>v&1) && (!done || any_of(adj[v].begin(),adj[v].end(),[&](int\
    \ u){return done>>u&1;}))){\n                    V q{v};int seen=done|(1<<v);for(size_t\
    \ j=0;j<q.size();++j)for(int u:adj[q[j]])if(!(seen>>u&1)){q.push_back(u);seen|=1<<u;}\n\
    \                    value=max(value,int(q.size())+self(self,done|(1<<v)));}\n\
    \            return value;};\n        auto maxscore=white_component_expansion_score(p);ck(maxscore.first==open(open,0));ck(maxscore.first==n+open(open,1<<maxscore.second));\n\
    \    }\n    for(int t=0;t<240;++t){int n=1+R(6),budget=R(11),depot=R(n);vector<uint32_t>\
    \ prize(n);for(auto& x:prize)x=R(13);\n        vector<HomecomingRoad> road;M costs(n,V(n,999));for(int\
    \ a=0;a<n;++a)for(int b=0;b<a;++b)if(R(3)){int w=1+R(5);road.push_back({a,b,uint32_t(w)});costs[a][b]=costs[b][a]=w;}\n\
    \        vector<M> dp(budget+1,M(n,V(1<<n)));dp[0][depot][1<<depot]=1;int best=0;for(int\
    \ h=0;h<=budget;++h)for(int a=0;a<n;++a)for(int mask=0;mask<(1<<n);++mask)if(dp[h][a][mask]){\n\
    \            int sum=0;for(int i=0;i<n;++i)if(mask>>i&1)sum+=prize[i];if(a==depot)best=max(best,sum);\n\
    \            for(int b=0;b<n;++b)if(h+costs[a][b]<=budget)dp[h+costs[a][b]][b][mask|1<<b]=1;}\n\
    \        auto r=homecoming_first_visit_prizes(prize,road,depot,budget);int time=0,sum=0;V\
    \ seen(n);for(size_t i=0;i<r.walk.size();++i){int u=r.walk[i];if(!seen[u]++)sum+=prize[u];if(i)time+=costs[r.walk[i-1]][u];}\n\
    \        ck(r.score==U(best) && sum==best && time<=budget && r.walk.front()==depot\
    \ && r.walk.back()==depot);\n        vector<string> code(n);V ix(n);iota(ix.begin(),ix.end(),0);shuffle(ix.begin(),ix.end(),rng);for(int\
    \ i=0;i<n;++i)code[i]=to_string(10+ix[i]);vector<P> e;for(auto[a,b,w]:road)e.emplace_back(a,b);\n\
    \        optional<string> optimum;auto tour=[&](auto&& self,int mask,V st,string\
    \ zip)->void{if(mask==(1<<n)-1){if(!optimum || zip<*optimum)optimum=zip;return;}\n\
    \            if(st.empty())return;\n            for(int v=0;v<n;++v)if(!(mask>>v&1)\
    \ && costs[st.back()][v]<999){auto more=st;more.push_back(v);self(self,mask|(1<<v),more,zip+code[v]);}\n\
    \            st.pop_back();self(self,mask,st,zip);};\n        for(int v=0;v<n;++v)tour(tour,1<<v,{v},code[v]);\n\
    \        auto z=stacked_return_ticket_postcode_tour(code,e);ck(bool(z)==bool(optimum));if(z){string\
    \ zip;V st;for(size_t i=0;i<z->order.size();++i){int v=z->order[i],u=z->from[i];zip+=code[v];if(i){while(!st.empty()\
    \ && st.back()!=u)st.pop_back();ck(!st.empty() && costs[u][v]<999);}st.push_back(v);}ck(zip==*optimum);}\n\
    \    }\n    std::cout<<checks<<\" comparisons\\n\";\n}"
  dependsOn:
  - daily/algorithm/HomecomingFirstVisitPrizes.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/DepthCappedSubtreeGrants.hpp
  - daily/algorithm/DescendantUpwardBudgetCoverage.hpp
  - daily/algorithm/MinimaxRouteMissingRoadNumber.hpp
  - daily/algorithm/MutuallyMeetingTreePathCover.hpp
  - daily/algorithm/WhiteComponentExpansionScore.hpp
  - daily/algorithm/AffineDescendantJumpToLeaf.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/PreorderBandNearestLeaf.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/ToggleDetourDfsRootCounts.hpp
  - daily/algorithm/StackedReturnTicketPostcodeTour.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_21.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_21.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_21.cpp
- /library/tests/sequence_transport/batch2_21.cpp.html
title: tests/sequence_transport/batch2_21.cpp
---
