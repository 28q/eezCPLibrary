---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CommonDivisorTreeTrip.hpp
    title: "\u9802\u70B9\u5024\u306E GCD \u304C1\u3088\u308A\u5927\u304D\u3044\u6728\
      \u30D1\u30B9\u306E\u6700\u5927\u9577"
  - icon: ':warning:'
    path: daily/algorithm/CyclicTwoHopTreeTour.hpp
    title: "\u6728\u306E\u5168\u9802\u70B9\u306E\u8DDD\u96E22\u4EE5\u4E0B\u306E\u5DE1\
      \u56DE\u9806\u5217"
  - icon: ':warning:'
    path: daily/algorithm/FixedAncestorPileGameAllRoots.hpp
    title: "\u5C71\u306E\u4EFB\u610F\u6B63\u500B\u6570\u3092 K \u7956\u5148\u3078\u79FB\
      \u3059\u30B2\u30FC\u30E0\u306E\u5168\u6839\u52DD\u6557"
  - icon: ':warning:'
    path: daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
    title: "\u8449\u8FFD\u52A0\u306E\u5404\u6642\u70B9\u3067\u6728\u304C\u4E8C\u91CD\
      \u5FC3\u3092\u6301\u3064\u305F\u3081\u306B\u5FC5\u8981\u306A\u6700\u5C11\u8FFD\
      \u52A0\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/GrowingTreeSubtreeCredits.hpp
    title: "\u6728\u306E\u8449\u8FFD\u52A0\u3068\u73FE\u6642\u70B9\u306E\u90E8\u5206\
      \u6728\u52A0\u7B97\u306E\u5168\u64CD\u4F5C\u5F8C\u306E\u9802\u70B9\u5024"
  - icon: ':warning:'
    path: daily/algorithm/LongCycleOrIndependentStations.hpp
    title: "\u221AN \u500B\u4EE5\u4E0A\u306E\u72EC\u7ACB\u96C6\u5408\u307E\u305F\u306F\
      \u9577\u3055\u221AN\u4EE5\u4E0A\u306E\u5358\u7D14\u9589\u8DEF\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/NoncrossingCircularTreePlacements.hpp
    title: "\u5186\u5468\u4E0A\u306B\u8FBA\u4EA4\u5DEE\u306A\u304F\u6728\u3092\u914D\
      \u7F6E\u3059\u308B\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RootShortcutEccentricityProfile.hpp
    title: "\u8FFD\u52A0\u8FBA\u9577\u3054\u3068\u306B\u6839\u306E\u96E2\u5FC3\u5EA6\
      \u3092\u6700\u5C0F\u5316\u3059\u308B\u6728\u3078\u306E\u4E00\u8FBA\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/TwiceTraversableTreeRewards.hpp
    title: "\u5404\u8FBA\u9AD8\u3005\u4E8C\u56DE\u306E\u6728\u6B69\u9053\u3067\u521D\
      \u56DE\u9802\u70B9\u5831\u916C\u2212\u8FBA\u8CBB\u7528\u306E\u6700\u5927\u5024"
  - icon: ':warning:'
    path: daily/algorithm/UniformSubtreeClearanceRounds.hpp
    title: "\u6B8B\u5B58\u9802\u70B9\u3092\u4E00\u69D8\u306B\u9078\u3093\u3067\u90E8\
      \u5206\u6728\u3092\u524A\u9664\u3059\u308B\u5168\u524A\u9664\u306E\u671F\u5F85\
      \u64CD\u4F5C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/RootShortcutEccentricityProfile.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootShortcutEccentricityProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/RootShortcutEccentricityProfile.hpp\"\
    \n\nnamespace eez::daily {\nstruct RootShortcutEccentricityProfile {\n    static\
    \ std::vector<int> profile(const std::vector<int>& p){\n        transport_detail::RootIndex\
    \ q(p);auto& t=q.tree;int n=t.n;\n        std::vector<int> radius(n,-1),ans(n);int\
    \ a=-1,b=-1,d=0,at=n;\n        for(int h=n;h-->0;){\n            while(at&&t.depth[t.order[at-1]]>h){int\
    \ v=t.order[--at];if(a<0){a=b=v;continue;}\n                int x=q.distance(a,v),y=q.distance(b,v);if(x>=y&&x>d){b=v;d=x;}else\
    \ if(y>d){a=v;d=y;}}\n            if(a>=0)radius[h]=d/2+d%2;\n        }\n    \
    \    for(int j=0;j<n;++j){int lo=-1,hi=n-1;while(hi-lo>1){int h=lo+(hi-lo)/2;\n\
    \            if(radius[h]<0||radius[h]<=h-(j+1))hi=h;else lo=h;}ans[j]=hi;}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwiceTraversableTreeRewards.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwiceTraversableTreeRewards.hpp.html\n\
    #line 4 \"daily/algorithm/TwiceTraversableTreeRewards.hpp\"\n\nnamespace eez::daily\
    \ {\nclass TwiceTraversableTreeRewards {\n    using I=std::int64_t;transport_detail::RootIndex\
    \ q;std::vector<I> closed,up,down;\npublic:\n    TwiceTraversableTreeRewards(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& fare,const std::vector<std::uint32_t>&\
    \ reward)\n        :q(p),closed(p.size()),up(p.size()),down(p.size()){\n     \
    \   transport_detail::check(fare.size()==p.size()&&reward.size()==p.size());const\
    \ auto& t=q.tree;\n        std::vector<I> side(reward.begin(),reward.end());\n\
    \        for(auto j=t.order.rbegin();j!=t.order.rend();++j){int v=*j;if(p[v]>=0)side[p[v]]+=std::max<I>(0,side[v]-2*I(fare[v]));}\n\
    \        closed[t.root]=side[t.root];for(int u:t.order)for(int v:t.child[u]){\n\
    \            I w=fare[v],other=closed[u]-std::max<I>(0,side[v]-2*w);\n       \
    \     closed[v]=side[v]+std::max<I>(0,other-2*w);\n            up[v]=up[u]+(std::min(other,2*w)-w);down[v]=down[u]+(std::min(side[v],2*w)-w);\n\
    \        }\n    }\n    I profit(int s,int t)const{transport_detail::check(s>=0&&t>=0&&s<q.tree.n&&t<q.tree.n);\n\
    \        int l=q.lca(s,t);return closed[s]+(up[s]-up[l])+(down[t]-down[l]);}\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongCycleOrIndependentStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongCycleOrIndependentStations.hpp.html\n\
    #line 5 \"daily/algorithm/LongCycleOrIndependentStations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LongCycleOrIndependentStations {\n    struct Result{bool cycle;std::vector<int>\
    \ vertices;};\n    static Result find(int n,const std::vector<std::pair<int,int>>&\
    \ edges){\n        using transport_detail::check;check(n>=5);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:edges){check(u>=0&&v>=0&&u<n&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& a:g){std::sort(a.begin(),a.end());check(std::adjacent_find(a.begin(),a.end())==a.end());}\n\
    \        std::vector<int> p(n,-1),d(n,-1),st{0},post;std::vector<std::size_t>\
    \ at(n);d[0]=0;\n        while(!st.empty()){int u=st.back();if(at[u]==g[u].size()){post.push_back(u);st.pop_back();continue;}\n\
    \            int v=g[u][at[u]++];if(d[v]>=0)continue;p[v]=u;d[v]=d[u]+1;st.push_back(v);}\n\
    \        check(post.size()==g.size());int k=1;while(1LL*k*k<n)++k;\n        for(int\
    \ v:post)for(int u:g[v])if(d[v]-d[u]>=k-1){std::vector<int>a{v};\n           \
    \ for(int w=v;w!=u;){w=p[w];a.push_back(w);}return {true,std::move(a)};}\n   \
    \     std::vector<bool> blocked(n);std::vector<int>a;\n        for(int v:post)if(!blocked[v]){a.push_back(v);if(int(a.size())==k)break;for(int\
    \ u:g[v])blocked[u]=true;}\n        return {false,std::move(a)};\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicTwoHopTreeTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTwoHopTreeTour.hpp.html\n\
    #line 4 \"daily/algorithm/CyclicTwoHopTreeTour.hpp\"\n#include <optional>\n\n\
    namespace eez::daily {\nstruct CyclicTwoHopTreeTour {\n    static std::optional<std::vector<int>>\
    \ tour(const std::vector<int>& p){\n        transport_detail::Tree t(p);if(t.n<=2)return\
    \ t.order;\n        std::vector<std::vector<int>> g(t.n);for(int v:t.order)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \        int end=-1;for(int v:t.order)if(g[v].size()>1){int deg=0;for(int u:g[v])deg+=g[u].size()>1;\n\
    \            if(deg>2)return std::nullopt;\n            if(deg<2)end=v;}\n   \
    \     std::vector<int>a,b;for(int prev=-1,v=end,i=0;v!=-1;++i){auto& x=(i%2?b:a);auto&\
    \ y=(i%2?a:b);\n            x.push_back(v);int next=-1;for(int u:g[v]){if(g[u].size()==1)y.push_back(u);else\
    \ if(u!=prev)next=u;}prev=v;v=next;}\n        a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FixedAncestorPileGameAllRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedAncestorPileGameAllRoots.hpp.html\n\
    #line 4 \"daily/algorithm/FixedAncestorPileGameAllRoots.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FixedAncestorPileGameAllRoots {\n    static std::vector<bool> first_wins(const\
    \ std::vector<int>& p,const std::vector<std::uint64_t>& piles,int k){\n      \
    \  transport_detail::Tree t(p);transport_detail::check(k>0&&p.size()==piles.size());\n\
    \        std::vector<bool> ans(t.n);if(k>=t.n)return ans;\n        std::size_t\
    \ m=2*std::size_t(k);using U=std::uint64_t;\n        std::vector<std::vector<U>>\
    \ down(t.n,std::vector<U>(m)),all(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ u=*it;down[u][0]^=piles[u];\n            for(int v:t.child[u])for(std::size_t\
    \ j=0;j<m;++j)down[u][(j+1)%m]^=down[v][j];}\n        all[t.root]=down[t.root];for(int\
    \ u:t.order){U x=0;for(std::size_t j=k;j<m;++j)x^=all[u][j];ans[u]=x!=0;\n   \
    \         for(int v:t.child[u]){all[v]=down[v];for(std::size_t j=0;j<m;++j)all[v][(j+1)%m]^=all[u][j]^down[v][(j+m-1)%m];}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CommonDivisorTreeTrip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonDivisorTreeTrip.hpp.html\n\
    #line 2 \"daily/math/PrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 10 \"daily/math/PrimeSieve.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrimeSieve {\n    std::vector<std::uint32_t>\
    \ least_, primes_;\n\npublic:\n    explicit PrimeSieve(std::uint32_t n) {\n  \
    \      if (n >= least_.max_size()) throw std::length_error(\"prime sieve too large\"\
    );\n        least_.resize(std::size_t(n) + 1);\n        if (n >= 1) least_[1]\
    \ = 1;\n        for (std::uint64_t i = 2; i <= n; ++i) {\n            const auto\
    \ x = static_cast<std::uint32_t>(i);\n            if (!least_[x]) {\n        \
    \        least_[x] = x;\n                primes_.push_back(x);\n            }\n\
    \            for (auto p : primes_) {\n                const std::uint64_t y =\
    \ i * p;\n                if (y > n) break;\n                least_[y] = p;\n\
    \                if (p == least_[x]) break;\n            }\n        }\n    }\n\
    \n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 5 \"daily/algorithm/CommonDivisorTreeTrip.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct CommonDivisorTreeTrip {\n    static int longest(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& a){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==a.size());for(auto\
    \ x:a)transport_detail::check(x>0);\n        PrimeSieve sieve(*std::max_element(a.begin(),a.end()));struct\
    \ State{std::uint32_t prime;int len;};\n        std::vector<std::vector<State>>\
    \ ends(t.n);int best=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ u=*it;for(auto f:sieve.factorize(a[u]))ends[u].push_back({f.first,1});\n   \
    \         if(!ends[u].empty())best=std::max(best,1);\n            for(int v:t.child[u]){std::size_t\
    \ i=0,j=0;while(i<ends[u].size()&&j<ends[v].size()){auto& x=ends[u][i];auto y=ends[v][j];\n\
    \                if(x.prime<y.prime)++i;else if(y.prime<x.prime)++j;else{best=std::max(best,x.len+y.len);x.len=std::max(x.len,y.len+1);++i;++j;}}}}\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NoncrossingCircularTreePlacements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingCircularTreePlacements.hpp.html\n\
    #line 4 \"daily/algorithm/NoncrossingCircularTreePlacements.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct NoncrossingCircularTreePlacements {\n    static std::uint32_t\
    \ count(const std::vector<int>& p,std::uint32_t mod){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(mod>0);std::uint64_t ans=std::uint32_t(t.n)%mod;\n\
    \        for(int v:t.order){std::size_t d=t.child[v].size()+(p[v]>=0);for(std::size_t\
    \ j=2;j<=d;++j)ans=ans*j%mod;}\n        return static_cast<std::uint32_t>(ans);\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformSubtreeClearanceRounds.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSubtreeClearanceRounds.hpp.html\n\
    #line 4 \"daily/algorithm/UniformSubtreeClearanceRounds.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UniformSubtreeClearanceRounds {\n    static long double expected(const\
    \ std::vector<int>& p){transport_detail::Tree t(p);long double a=0,c=0;\n    \
    \    for(int d:t.depth){long double y=1/(1.L+d)-c,z=a+y;c=(z-a)-y;a=z;}return\
    \ a;}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp.html\n\
    #line 4 \"daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct GrowingTreeDoubleCentroidDeficit {\n    static std::vector<int>\
    \ extra(const std::vector<int>& p){\n        transport_detail::RootIndex q(p);int\
    \ n=q.tree.n;transport_detail::check(p[0]==-1);\n        std::vector<int> bit(p.size()+1),out(n);int\
    \ center=0,largest=0;\n        auto put=[&](int v){for(std::size_t j=std::size_t(q.po.first[v])+1;j<bit.size();j+=j&-j)++bit[j];};\n\
    \        auto pref=[&](std::size_t j){int sum=0;for(;j;j-=j&-j)sum+=bit[j];return\
    \ sum;};\n        auto size=[&](int v){return pref(q.po.past[v])-pref(q.po.first[v]);};\n\
    \        put(0);out[0]=1;\n        for(int v=1;v<n;++v){transport_detail::check(p[v]>=0&&p[v]<v);put(v);int\
    \ count=v+1,next,side;\n            if(q.po.contains(center,v)){next=q.jump(v,q.tree.depth[v]-q.tree.depth[center]-1);side=size(next);}\n\
    \            else {next=p[center];side=count-size(center);}\n            largest=std::max(largest,side);if(side>count/2){center=next;largest=count-side;}out[v]=count-2*largest;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GrowingTreeSubtreeCredits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeSubtreeCredits.hpp.html\n\
    #line 4 \"daily/algorithm/GrowingTreeSubtreeCredits.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct GrowingTreeSubtreeCredits {\n    struct Event{int vertex;bool birth;std::int32_t\
    \ delta;\n        static Event leaf(int v){return {v,true,0};}\n        static\
    \ Event add(int v,std::int32_t x){return {v,false,x};}};\n    static std::vector<std::int64_t>\
    \ balances(const std::vector<Event>& e){\n        int q=transport_detail::size(e.size());std::vector<int>\
    \ p{-1};\n        for(auto x:e){transport_detail::check(x.vertex>=0&&std::size_t(x.vertex)<p.size());if(x.birth)p.push_back(x.vertex);}\n\
    \        transport_detail::Tree t(p);transport_detail::Preorder po(t);\n     \
    \   std::vector<std::int64_t> bit(p.size()+1),ans(p.size());int v=t.n;\n     \
    \   auto add=[&](int a,std::int64_t x){for(std::size_t j=std::size_t(a)+1;j<bit.size();j+=j&-j)bit[j]+=x;};\n\
    \        auto get=[&](int a){std::int64_t z=0;for(std::size_t j=std::size_t(po.first[a])+1;j;j-=j&-j)z+=bit[j];return\
    \ z;};\n        for(int j=q;j-->0;){auto x=e[j];if(x.birth){--v;ans[v]=get(v);}else{\n\
    \            add(po.first[x.vertex],x.delta);add(po.past[x.vertex],-std::int64_t(x.delta));}}\n\
    \        ans[0]=get(0);return ans;\n    }\n};\n} // namespace eez::daily\n#line\
    \ 11 \"tests/sequence_transport/batch2_41.cpp\"\n#include <iostream>\n#include\
    \ <random>\n#line 14 \"tests/sequence_transport/batch2_41.cpp\"\n#include <set>\n\
    #include <map>\n#include <numeric>\n#line 18 \"tests/sequence_transport/batch2_41.cpp\"\
    \nusing namespace std;using namespace eez::daily;\nint checks=0;void ck(bool x){++checks;assert(x);}mt19937\
    \ mt(38927);int R(int n){return int(mt()%n);}\nstruct Tree {int n;vector<int>p;vector<vector<int>>d,g;\n\
    \    explicit Tree(int k):n(k),p(k,-1),d(k,vector<int>(k,99)),g(k){\n        for(int\
    \ i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i][p[i]]=d[p[i]][i]=1;}}\n\
    \        for(int h=0;h<n;h++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][h]+d[h][j]);}\n\
    \    vector<int> root(int s)const{vector<int>r(n,-1),q{s};for(size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if(u!=r[q[i]]){r[u]=q[i];q.push_back(u);}return r;}\n};\nvoid distance_tests(){\n\
    \    for(int it=0;it<400;it++){Tree t(1+R(9));int n=t.n,s=R(n);auto p=t.root(s);\n\
    \        auto a=RootShortcutEccentricityProfile::profile(p);for(int x=1;x<=n;x++){int\
    \ want=99;\n            for(int u=0;u<n;u++)for(int v=0;v<n;v++){int far=0;for(int\
    \ z=0;z<n;z++)far=max(far,min({t.d[s][z],t.d[s][u]+x+t.d[v][z],t.d[s][v]+x+t.d[u][z]}));want=min(want,far);}\n\
    \            ck(a[x-1]==want);}\n        vector<uint32_t> labels(n);for(auto&v:labels)v=1+R(100);int\
    \ longest=0;\n        for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned g=0;for(int\
    \ z=0;z<n;z++)if(t.d[u][z]+t.d[z][v]==t.d[u][v])g=gcd(g,labels[z]);if(g>1)longest=max(longest,1+t.d[u][v]);}\n\
    \        ck(CommonDivisorTreeTrip::longest(p,labels)==longest);\n        auto\
    \ extra=GrowingTreeDoubleCentroidDeficit::extra(t.p);for(int k=1;k<=n;k++){int\
    \ want=k;for(int v=1;v<k;v++){int size=0;for(int u=0;u<k;u++){int w=u;while(w>=0&&w!=v)w=t.p[w];size+=w==v;}want=min(want,abs(k-2*size));}ck(extra[k-1]==want);}\n\
    \    }\n}\nvoid profit(){\n    for(int it=0;it<210;it++){Tree t(1+R(7));int n=t.n;vector<uint32_t>a(n),w(n);for(int\
    \ v=0;v<n;v++){a[v]=R(11);w[v]=R(10);}\n        TwiceTraversableTreeRewards q(t.p,w,a);\n\
    \        for(int s=0;s<n;s++){vector<int>best(n,-10000),uses(n);auto dfs=[&](auto&&self,int\
    \ v,int seen,int val)->void{best[v]=max(best[v],val);\n            for(int u:t.g[v]){int\
    \ k=max(u,v);if(uses[k]==2)continue;++uses[k];self(self,u,seen|(1<<u),val-int(w[k])+((seen>>u&1)?0:int(a[u])));--uses[k];}};\n\
    \            dfs(dfs,s,1<<s,int(a[s]));for(int v=0;v<n;v++)ck(q.profit(s,v)==best[v]);}\n\
    \    }\n}\nvoid certificates(){\n    for(int it=0;it<410;it++){Tree t(5+R(12));int\
    \ n=t.n;vector<pair<int,int>>e;vector<vector<bool>>adj(n,vector<bool>(n));\n \
    \       for(int i=1;i<n;i++)for(int j=0;j<i;j++)if(t.p[i]==j||R(4)==0){e.emplace_back(i,j);adj[i][j]=adj[j][i]=true;}\n\
    \        auto z=LongCycleOrIndependentStations::find(n,e);int k=1;while(k*k<n)++k;int\
    \ m=int(z.vertices.size());\n        ck(int(set<int>(z.vertices.begin(),z.vertices.end()).size())==m);ck(z.cycle?m>=k:m==k);\n\
    \        for(int i=0;i<m;i++){if(z.cycle)ck(adj[z.vertices[i]][z.vertices[(i+1)%m]]);else\
    \ for(int j=0;j<i;j++)ck(!adj[z.vertices[i]][z.vertices[j]]);}\n    }\n}\nvoid\
    \ tours(){\n    for(int it=0;it<150;it++){Tree t(1+R(8));int n=t.n;vector<int>p(n);iota(p.begin(),p.end(),0);bool\
    \ ok=false;int count=0;\n        do{bool good=true;for(int i=0;i<n;i++)good&=t.d[p[i]][p[(i+1)%n]]<=2;ok|=good;\n\
    \            bool safe=true;for(int u=1;u<n;u++)for(int v=u+1;v<n;v++){int f=t.p[u],h=t.p[v];if(f==v||h==u||h==f)continue;int\
    \ lo=min(p[u],p[f]),hi=max(p[u],p[f]);bool a=lo<p[v]&&p[v]<hi,b=lo<p[h]&&p[h]<hi;if(a!=b)safe=false;}count+=safe;\n\
    \        }while(next_permutation(p.begin(),p.end()));\n        auto z=CyclicTwoHopTreeTour::tour(t.p);ck(bool(z)==ok);if(z){ck(int(set<int>(z->begin(),z->end()).size())==n);for(int\
    \ i=0;i<n;i++)ck(t.d[(*z)[i]][(*z)[(i+1)%n]]<=2);}\n        unsigned mod=1+R(12000);ck(NoncrossingCircularTreePlacements::count(t.p,mod)==unsigned(count)%mod);\n\
    \    }\n}\nvoid game(){\n    for(int it=0;it<140;it++){Tree t(1+R(6));int n=t.n,k=1+R(n+1);vector<uint64_t>a(n);for(int\
    \ q=R(6);q--;)++a[R(n)];\n        auto z=FixedAncestorPileGameAllRoots::first_wins(t.p,a,k);\n\
    \        for(int s=0;s<n;s++){auto p=t.root(s);map<vector<uint64_t>,bool>memo;\n\
    \            auto play=[&](auto&&self,vector<uint64_t> state)->bool{if(auto j=memo.find(state);j!=memo.end())return\
    \ j->second;\n                bool best=false;for(int v=0;v<n&&!best;v++){int\
    \ w=v;for(int h=0;h<k&&w>=0;h++)w=p[w];if(w<0)continue;for(uint64_t j=1;j<=state[v];j++){auto\
    \ b=state;b[v]-=j;b[w]+=j;if(!self(self,b)){best=true;break;}}}\n            \
    \    return memo.emplace(std::move(state),best).first->second;};ck(z[s]==play(play,a));}}\n\
    }\nvoid clear_and_grow(){\n    for(int it=0;it<210;it++){Tree t(1+R(8));int s=R(t.n);vector<long\
    \ double> ex(1<<t.n);\n        for(int mask=1;mask<(1<<t.n);mask++){for(int v=0;v<t.n;v++)if(mask>>v&1){int\
    \ b=mask;for(int u=0;u<t.n;u++)if(t.d[s][v]+t.d[v][u]==t.d[s][u])b&=~(1<<u);ex[mask]+=1+ex[b];}ex[mask]/=popcount(unsigned(mask));}\n\
    \        ck(abs(UniformSubtreeClearanceRounds::expected(t.root(s))-ex.back())<1e-11L);}\n\
    \    for(int it=0;it<750;it++){using G=GrowingTreeSubtreeCredits;vector<G::Event>events;vector<int>p{-1};vector<int64_t>a{0};\n\
    \        for(int q=R(60);q--;){int v=R(int(p.size()));if(R(3)==0){events.push_back(G::Event::leaf(v));p.push_back(v);a.push_back(0);}else{int\
    \ w=R(41)-20;events.push_back(G::Event::add(v,w));for(int j=0;j<int(p.size());j++){int\
    \ u=j;while(u>=0&&u!=v)u=p[u];if(u==v)a[j]+=w;}}}\n        ck(G::balances(events)==a);}\n\
    }\nint main(){distance_tests();profit();certificates();tours();game();clear_and_grow();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/RootShortcutEccentricityProfile.hpp\"\n#include\
    \ \"daily/algorithm/TwiceTraversableTreeRewards.hpp\"\n#include \"daily/algorithm/LongCycleOrIndependentStations.hpp\"\
    \n#include \"daily/algorithm/CyclicTwoHopTreeTour.hpp\"\n#include \"daily/algorithm/FixedAncestorPileGameAllRoots.hpp\"\
    \n#include \"daily/algorithm/CommonDivisorTreeTrip.hpp\"\n#include \"daily/algorithm/NoncrossingCircularTreePlacements.hpp\"\
    \n#include \"daily/algorithm/UniformSubtreeClearanceRounds.hpp\"\n#include \"\
    daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\"\n#include \"daily/algorithm/GrowingTreeSubtreeCredits.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <cassert>\n#include <set>\n\
    #include <map>\n#include <numeric>\n#include <bit>\nusing namespace std;using\
    \ namespace eez::daily;\nint checks=0;void ck(bool x){++checks;assert(x);}mt19937\
    \ mt(38927);int R(int n){return int(mt()%n);}\nstruct Tree {int n;vector<int>p;vector<vector<int>>d,g;\n\
    \    explicit Tree(int k):n(k),p(k,-1),d(k,vector<int>(k,99)),g(k){\n        for(int\
    \ i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i][p[i]]=d[p[i]][i]=1;}}\n\
    \        for(int h=0;h<n;h++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][h]+d[h][j]);}\n\
    \    vector<int> root(int s)const{vector<int>r(n,-1),q{s};for(size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if(u!=r[q[i]]){r[u]=q[i];q.push_back(u);}return r;}\n};\nvoid distance_tests(){\n\
    \    for(int it=0;it<400;it++){Tree t(1+R(9));int n=t.n,s=R(n);auto p=t.root(s);\n\
    \        auto a=RootShortcutEccentricityProfile::profile(p);for(int x=1;x<=n;x++){int\
    \ want=99;\n            for(int u=0;u<n;u++)for(int v=0;v<n;v++){int far=0;for(int\
    \ z=0;z<n;z++)far=max(far,min({t.d[s][z],t.d[s][u]+x+t.d[v][z],t.d[s][v]+x+t.d[u][z]}));want=min(want,far);}\n\
    \            ck(a[x-1]==want);}\n        vector<uint32_t> labels(n);for(auto&v:labels)v=1+R(100);int\
    \ longest=0;\n        for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned g=0;for(int\
    \ z=0;z<n;z++)if(t.d[u][z]+t.d[z][v]==t.d[u][v])g=gcd(g,labels[z]);if(g>1)longest=max(longest,1+t.d[u][v]);}\n\
    \        ck(CommonDivisorTreeTrip::longest(p,labels)==longest);\n        auto\
    \ extra=GrowingTreeDoubleCentroidDeficit::extra(t.p);for(int k=1;k<=n;k++){int\
    \ want=k;for(int v=1;v<k;v++){int size=0;for(int u=0;u<k;u++){int w=u;while(w>=0&&w!=v)w=t.p[w];size+=w==v;}want=min(want,abs(k-2*size));}ck(extra[k-1]==want);}\n\
    \    }\n}\nvoid profit(){\n    for(int it=0;it<210;it++){Tree t(1+R(7));int n=t.n;vector<uint32_t>a(n),w(n);for(int\
    \ v=0;v<n;v++){a[v]=R(11);w[v]=R(10);}\n        TwiceTraversableTreeRewards q(t.p,w,a);\n\
    \        for(int s=0;s<n;s++){vector<int>best(n,-10000),uses(n);auto dfs=[&](auto&&self,int\
    \ v,int seen,int val)->void{best[v]=max(best[v],val);\n            for(int u:t.g[v]){int\
    \ k=max(u,v);if(uses[k]==2)continue;++uses[k];self(self,u,seen|(1<<u),val-int(w[k])+((seen>>u&1)?0:int(a[u])));--uses[k];}};\n\
    \            dfs(dfs,s,1<<s,int(a[s]));for(int v=0;v<n;v++)ck(q.profit(s,v)==best[v]);}\n\
    \    }\n}\nvoid certificates(){\n    for(int it=0;it<410;it++){Tree t(5+R(12));int\
    \ n=t.n;vector<pair<int,int>>e;vector<vector<bool>>adj(n,vector<bool>(n));\n \
    \       for(int i=1;i<n;i++)for(int j=0;j<i;j++)if(t.p[i]==j||R(4)==0){e.emplace_back(i,j);adj[i][j]=adj[j][i]=true;}\n\
    \        auto z=LongCycleOrIndependentStations::find(n,e);int k=1;while(k*k<n)++k;int\
    \ m=int(z.vertices.size());\n        ck(int(set<int>(z.vertices.begin(),z.vertices.end()).size())==m);ck(z.cycle?m>=k:m==k);\n\
    \        for(int i=0;i<m;i++){if(z.cycle)ck(adj[z.vertices[i]][z.vertices[(i+1)%m]]);else\
    \ for(int j=0;j<i;j++)ck(!adj[z.vertices[i]][z.vertices[j]]);}\n    }\n}\nvoid\
    \ tours(){\n    for(int it=0;it<150;it++){Tree t(1+R(8));int n=t.n;vector<int>p(n);iota(p.begin(),p.end(),0);bool\
    \ ok=false;int count=0;\n        do{bool good=true;for(int i=0;i<n;i++)good&=t.d[p[i]][p[(i+1)%n]]<=2;ok|=good;\n\
    \            bool safe=true;for(int u=1;u<n;u++)for(int v=u+1;v<n;v++){int f=t.p[u],h=t.p[v];if(f==v||h==u||h==f)continue;int\
    \ lo=min(p[u],p[f]),hi=max(p[u],p[f]);bool a=lo<p[v]&&p[v]<hi,b=lo<p[h]&&p[h]<hi;if(a!=b)safe=false;}count+=safe;\n\
    \        }while(next_permutation(p.begin(),p.end()));\n        auto z=CyclicTwoHopTreeTour::tour(t.p);ck(bool(z)==ok);if(z){ck(int(set<int>(z->begin(),z->end()).size())==n);for(int\
    \ i=0;i<n;i++)ck(t.d[(*z)[i]][(*z)[(i+1)%n]]<=2);}\n        unsigned mod=1+R(12000);ck(NoncrossingCircularTreePlacements::count(t.p,mod)==unsigned(count)%mod);\n\
    \    }\n}\nvoid game(){\n    for(int it=0;it<140;it++){Tree t(1+R(6));int n=t.n,k=1+R(n+1);vector<uint64_t>a(n);for(int\
    \ q=R(6);q--;)++a[R(n)];\n        auto z=FixedAncestorPileGameAllRoots::first_wins(t.p,a,k);\n\
    \        for(int s=0;s<n;s++){auto p=t.root(s);map<vector<uint64_t>,bool>memo;\n\
    \            auto play=[&](auto&&self,vector<uint64_t> state)->bool{if(auto j=memo.find(state);j!=memo.end())return\
    \ j->second;\n                bool best=false;for(int v=0;v<n&&!best;v++){int\
    \ w=v;for(int h=0;h<k&&w>=0;h++)w=p[w];if(w<0)continue;for(uint64_t j=1;j<=state[v];j++){auto\
    \ b=state;b[v]-=j;b[w]+=j;if(!self(self,b)){best=true;break;}}}\n            \
    \    return memo.emplace(std::move(state),best).first->second;};ck(z[s]==play(play,a));}}\n\
    }\nvoid clear_and_grow(){\n    for(int it=0;it<210;it++){Tree t(1+R(8));int s=R(t.n);vector<long\
    \ double> ex(1<<t.n);\n        for(int mask=1;mask<(1<<t.n);mask++){for(int v=0;v<t.n;v++)if(mask>>v&1){int\
    \ b=mask;for(int u=0;u<t.n;u++)if(t.d[s][v]+t.d[v][u]==t.d[s][u])b&=~(1<<u);ex[mask]+=1+ex[b];}ex[mask]/=popcount(unsigned(mask));}\n\
    \        ck(abs(UniformSubtreeClearanceRounds::expected(t.root(s))-ex.back())<1e-11L);}\n\
    \    for(int it=0;it<750;it++){using G=GrowingTreeSubtreeCredits;vector<G::Event>events;vector<int>p{-1};vector<int64_t>a{0};\n\
    \        for(int q=R(60);q--;){int v=R(int(p.size()));if(R(3)==0){events.push_back(G::Event::leaf(v));p.push_back(v);a.push_back(0);}else{int\
    \ w=R(41)-20;events.push_back(G::Event::add(v,w));for(int j=0;j<int(p.size());j++){int\
    \ u=j;while(u>=0&&u!=v)u=p[u];if(u==v)a[j]+=w;}}}\n        ck(G::balances(events)==a);}\n\
    }\nint main(){distance_tests();profit();certificates();tours();game();clear_and_grow();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/RootShortcutEccentricityProfile.hpp
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/TwiceTraversableTreeRewards.hpp
  - daily/algorithm/LongCycleOrIndependentStations.hpp
  - daily/algorithm/CyclicTwoHopTreeTour.hpp
  - daily/algorithm/FixedAncestorPileGameAllRoots.hpp
  - daily/algorithm/CommonDivisorTreeTrip.hpp
  - daily/math/PrimeSieve.hpp
  - daily/algorithm/NoncrossingCircularTreePlacements.hpp
  - daily/algorithm/UniformSubtreeClearanceRounds.hpp
  - daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
  - daily/algorithm/GrowingTreeSubtreeCredits.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_41.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_41.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_41.cpp
- /library/tests/sequence_transport/batch2_41.cpp.html
title: tests/sequence_transport/batch2_41.cpp
---
