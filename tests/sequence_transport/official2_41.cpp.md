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
    \ 11 \"tests/sequence_transport/official2_41.cpp\"\n#include <iostream>\n#include\
    \ <string>\n#include <iomanip>\nusing namespace std;using namespace eez::daily;using\
    \ Edge=pair<int,int>;\nint I(){int x;cin>>x;return x;}\nvector<Edge> edges(int\
    \ m){vector<Edge>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}return e;}\nvector<int>\
    \ parents(int n,const vector<Edge>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t\
    \ i=0;i<q.size();i++)for(int x:g[q[i]])if(x!=p[q[i]]){p[x]=q[i];q.push_back(x);}return\
    \ p;}\nint main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int\
    \ n=I();\nif(id==\"cf1632e1\"){while(n--){int k=I();for(int x:RootShortcutEccentricityProfile::profile(parents(k,edges(k-1))))cout<<x<<'\
    \ ';cout<<'\\n';}}\nelse if(id==\"cf1000g\"){int q=I();vector<uint32_t>a(n),w(n),c(n-1);for(auto&x:a)cin>>x;vector<Edge>e(n-1);for(int\
    \ j=0;j<n-1;++j){e[j].first=I()-1;e[j].second=I()-1;cin>>c[j];}auto p=parents(n,e);for(int\
    \ j=0;j<n-1;++j){auto[u,v]=e[j];w[p[u]==v?u:v]=c[j];}TwiceTraversableTreeRewards\
    \ f(p,w,a);while(q--){int u=I()-1,v=I()-1;cout<<f.profit(u,v)<<'\\n';}}\nelse\
    \ if(id==\"cf1325f\"){auto a=LongCycleOrIndependentStations::find(n,edges(I()));cout<<(a.cycle?2:1)<<'\\\
    n';if(a.cycle)cout<<a.vertices.size()<<'\\n';for(int v:a.vertices)cout<<v+1<<'\
    \ ';}\nelse if(id==\"cf1819c\"){auto a=CyclicTwoHopTreeTour::tour(parents(n,edges(n-1)));if(!a)cout<<\"\
    No\";else{cout<<\"Yes\\n\";for(int v:*a)cout<<v+1<<' ';}}\nelse if(id==\"cf1498f\"\
    ){int k=I();auto p=parents(n,edges(n-1));vector<uint64_t>a(n);for(auto&x:a)cin>>x;for(bool\
    \ y:FixedAncestorPileGameAllRoots::first_wins(p,a,k))cout<<y<<' ';}\nelse if(id==\"\
    cf1101d\"){vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<CommonDivisorTreeTrip::longest(parents(n,edges(n-1)),a);}\n\
    else if(id==\"cf1172b\")cout<<NoncrossingCircularTreePlacements::count(parents(n,edges(n-1)),998244353);\n\
    else if(id==\"cf280c\")cout<<setprecision(20)<<UniformSubtreeClearanceRounds::expected(parents(n,edges(n-1)));\n\
    else if(id==\"cf1827d\"){while(n--){int k=I();vector<int>p(k,-1);for(int j=1;j<k;++j)p[j]=I()-1;auto\
    \ a=GrowingTreeDoubleCentroidDeficit::extra(p);for(int j=1;j<k;++j)cout<<a[j]<<'\
    \ ';cout<<'\\n';}}\nelse if(id==\"cf1891f\"){using G=GrowingTreeSubtreeCredits;while(n--){int\
    \ k=I();vector<G::Event>e;while(k--){int what=I(),v=I()-1;if(what==1)e.push_back(G::Event::leaf(v));else\
    \ e.push_back(G::Event::add(v,I()));}for(auto x:G::balances(e))cout<<x<<' ';cout<<'\\\
    n';}}\nelse return 3;\n}\n"
  code: '#include "daily/algorithm/RootShortcutEccentricityProfile.hpp"

    #include "daily/algorithm/TwiceTraversableTreeRewards.hpp"

    #include "daily/algorithm/LongCycleOrIndependentStations.hpp"

    #include "daily/algorithm/CyclicTwoHopTreeTour.hpp"

    #include "daily/algorithm/FixedAncestorPileGameAllRoots.hpp"

    #include "daily/algorithm/CommonDivisorTreeTrip.hpp"

    #include "daily/algorithm/NoncrossingCircularTreePlacements.hpp"

    #include "daily/algorithm/UniformSubtreeClearanceRounds.hpp"

    #include "daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp"

    #include "daily/algorithm/GrowingTreeSubtreeCredits.hpp"

    #include <iostream>

    #include <string>

    #include <iomanip>

    using namespace std;using namespace eez::daily;using Edge=pair<int,int>;

    int I(){int x;cin>>x;return x;}

    vector<Edge> edges(int m){vector<Edge>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}return
    e;}

    vector<int> parents(int n,const vector<Edge>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t
    i=0;i<q.size();i++)for(int x:g[q[i]])if(x!=p[q[i]]){p[x]=q[i];q.push_back(x);}return
    p;}

    int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();

    if(id=="cf1632e1"){while(n--){int k=I();for(int x:RootShortcutEccentricityProfile::profile(parents(k,edges(k-1))))cout<<x<<''
    '';cout<<''\n'';}}

    else if(id=="cf1000g"){int q=I();vector<uint32_t>a(n),w(n),c(n-1);for(auto&x:a)cin>>x;vector<Edge>e(n-1);for(int
    j=0;j<n-1;++j){e[j].first=I()-1;e[j].second=I()-1;cin>>c[j];}auto p=parents(n,e);for(int
    j=0;j<n-1;++j){auto[u,v]=e[j];w[p[u]==v?u:v]=c[j];}TwiceTraversableTreeRewards
    f(p,w,a);while(q--){int u=I()-1,v=I()-1;cout<<f.profit(u,v)<<''\n'';}}

    else if(id=="cf1325f"){auto a=LongCycleOrIndependentStations::find(n,edges(I()));cout<<(a.cycle?2:1)<<''\n'';if(a.cycle)cout<<a.vertices.size()<<''\n'';for(int
    v:a.vertices)cout<<v+1<<'' '';}

    else if(id=="cf1819c"){auto a=CyclicTwoHopTreeTour::tour(parents(n,edges(n-1)));if(!a)cout<<"No";else{cout<<"Yes\n";for(int
    v:*a)cout<<v+1<<'' '';}}

    else if(id=="cf1498f"){int k=I();auto p=parents(n,edges(n-1));vector<uint64_t>a(n);for(auto&x:a)cin>>x;for(bool
    y:FixedAncestorPileGameAllRoots::first_wins(p,a,k))cout<<y<<'' '';}

    else if(id=="cf1101d"){vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<CommonDivisorTreeTrip::longest(parents(n,edges(n-1)),a);}

    else if(id=="cf1172b")cout<<NoncrossingCircularTreePlacements::count(parents(n,edges(n-1)),998244353);

    else if(id=="cf280c")cout<<setprecision(20)<<UniformSubtreeClearanceRounds::expected(parents(n,edges(n-1)));

    else if(id=="cf1827d"){while(n--){int k=I();vector<int>p(k,-1);for(int j=1;j<k;++j)p[j]=I()-1;auto
    a=GrowingTreeDoubleCentroidDeficit::extra(p);for(int j=1;j<k;++j)cout<<a[j]<<''
    '';cout<<''\n'';}}

    else if(id=="cf1891f"){using G=GrowingTreeSubtreeCredits;while(n--){int k=I();vector<G::Event>e;while(k--){int
    what=I(),v=I()-1;if(what==1)e.push_back(G::Event::leaf(v));else e.push_back(G::Event::add(v,I()));}for(auto
    x:G::balances(e))cout<<x<<'' '';cout<<''\n'';}}

    else return 3;

    }

    '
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
  path: tests/sequence_transport/official2_41.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_41.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_41.cpp
- /library/tests/sequence_transport/official2_41.cpp.html
title: tests/sequence_transport/official2_41.cpp
---
