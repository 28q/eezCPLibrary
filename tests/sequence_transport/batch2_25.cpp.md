---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BestArrivalBeforeWindowClose.hpp
    title: "\u9589\u5E97\u307E\u3067\u306B\u7A93\u53E3\u3092\u5229\u7528\u3067\u304D\
      \u308B\u6700\u5C11\u5F85\u3061\u306E\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/BestNoWorseGiftRedistribution.hpp
    title: "\u8AB0\u3082\u5143\u3088\u308A\u60AA\u304F\u306A\u3089\u306A\u3044\u914D\
      \u308A\u76F4\u3057\u3067\u5404\u4EBA\u304C\u5F97\u3046\u308B\u6700\u9AD8\u54C1"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
    title: "\u9023\u7D9A\u3059\u308B\u6307\u5B9A\u99C5\u6570\u306E\u4E0A\u9650\u3092\
      \u5B88\u3063\u3066\u7740\u3051\u308B\u7D42\u7AEF\u99C5"
  - icon: ':warning:'
    path: daily/algorithm/EditableDownwardAndDepotRoads.hpp
    title: "\u4E0B\u308A\u9053\u8DEF\u3068\u5404\u99C5\u304B\u3089\u306E\u76F4\u884C\
      \u5E30\u9084\u8DEF\u306E\u904B\u8CC3\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/ExpectedRandomPreorderStationTime.hpp
    title: "\u5B50\u306E\u8A2A\u554F\u9806\u3092\u7B49\u78BA\u7387\u306B\u3057\u305F\
      \u6DF1\u3055\u512A\u5148\u5DE1\u56DE\u306E\u671F\u5F85\u5230\u7740\u9806"
  - icon: ':warning:'
    path: daily/algorithm/LargestRootRankByLeafPermutation.hpp
    title: "\u5404\u5206\u5C90\u3067\u6700\u5927\u307E\u305F\u306F\u6700\u5C0F\u3092\
      \u53D6\u308B\u6728\u306E\u6839\u5024\u3092\u6700\u5927\u306B\u3059\u308B\u8449\
      \u9806\u4F4D"
  - icon: ':warning:'
    path: daily/algorithm/MostIncreasingTourStops.hpp
    title: "\u4E00\u672C\u9053\u306E\u9014\u4E2D\u3092\u98DB\u3070\u3057\u3066\u6607\
      \u9806\u306B\u7ACB\u3061\u5BC4\u308B\u6700\u5927\u99C5\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
    title: "\u9996\u90FD\u767A\u306E\u3069\u3053\u3078\u306E\u65C5\u3067\u3082\u672A\
      \u6539\u4FEE\u9053\u8DEF\u3092\u4E00\u672C\u307E\u3067\u306B\u3059\u308B\u6574\
      \u5099\u6848\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TiedInterviewServerPossibilities.hpp
    title: "\u540C\u6642\u306B\u7A7A\u304F\u7A93\u53E3\u306E\u9078\u629E\u304B\u3089\
      \u6B21\u4EBA\u3092\u62C5\u5F53\u53EF\u80FD\u306A\u5168\u54E1\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoTreeChainAntichainStations.hpp
    title: "\u4E00\u65B9\u306E\u8DEF\u7DDA\u56F3\u3067\u6839\u9053\u30FB\u4ED6\u65B9\
      \u3067\u5225\u679D\u3068\u306A\u308B\u6700\u5927\u99C5\u96C6\u5408"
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
  bundledCode: "#line 2 \"daily/algorithm/BestArrivalBeforeWindowClose.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestArrivalBeforeWindowClose.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BestArrivalBeforeWindowClose.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct WindowArrivalChoice{std::uint64_t\
    \ wait,arrival,start;};\ninline std::optional<WindowArrivalChoice> best_arrival_before_window_close(std::uint64_t\
    \ open,std::uint64_t close,std::uint64_t service,const std::vector<std::uint64_t>&\
    \ arrivals){\n    using namespace transport_detail;check(open<=close && service>0\
    \ && std::is_sorted(arrivals.begin(),arrivals.end()));\n    if(service>close-open)return\
    \ std::nullopt;\n    U latest=close-service,free=open,lo=0;std::optional<WindowArrivalChoice>\
    \ best;\n    auto gap=[&](U left,U right){right=std::min(right,latest);if(left>right\
    \ || free>latest)return;\n        U x=std::clamp(free,left,right),start=std::max(free,x);WindowArrivalChoice\
    \ now{start-x,x,start};\n        if(!best || now.wait<best->wait || (now.wait==best->wait\
    \ && x<best->arrival))best=now;};\n    for(std::size_t i=0;i<arrivals.size();){U\
    \ t=arrivals[i];if(t>lo)gap(lo,t-1);if(t>latest)return best;\n        do{U start=std::max(free,t);if(start>latest)return\
    \ best;free=start+service;++i;}while(i<arrivals.size() && arrivals[i]==t);\n \
    \       lo=t;}\n    gap(lo,latest);return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp.html\n\
    #line 4 \"daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::vector<int> consecutive_mark_limited_leaf_arrivals(const\
    \ std::vector<int>& p,const std::vector<int>& marked,std::uint32_t limit){\n \
    \   using namespace transport_detail;Tree t(p);check(marked.size()==p.size());bits(marked);std::vector<int>\
    \ result;\n    std::vector<std::pair<int,std::uint32_t>> st{{t.root,0}};while(!st.empty()){auto[v,last]=st.back();st.pop_back();auto\
    \ now=marked[v]?last+1:0;if(now>limit)continue;\n        if(t.child[v].empty())result.push_back(v);\n\
    \        for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)st.emplace_back(*it,now);}\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MostIncreasingTourStops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostIncreasingTourStops.hpp.html\n\
    #line 4 \"daily/algorithm/MostIncreasingTourStops.hpp\"\n#include <tuple>\n\n\
    namespace eez::daily {\ninline std::vector<int> most_increasing_tour_stops(const\
    \ std::vector<int>& p,const std::vector<std::int64_t>& value){\n    using namespace\
    \ transport_detail;Tree t(p);check(value.size()==p.size());int best=0,source=0,last=0;std::vector<std::vector<int>>\
    \ g(t.n);\n    for(int v=0;v<t.n;++v)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \    for(int s=0;s<t.n;++s){std::vector<std::int64_t> tails;using Frame=std::tuple<int,int,bool,int,std::int64_t>;std::vector<Frame>\
    \ st{{s,-1,false,0,0}};\n        while(!st.empty()){auto[v,par,exit,i,old]=st.back();st.pop_back();if(exit){if(i<0)tails.pop_back();else\
    \ tails[i]=old;continue;}\n            auto it=std::lower_bound(tails.begin(),tails.end(),value[v]);if(it==tails.end()){tails.push_back(value[v]);st.emplace_back(v,par,true,-1,0);}\n\
    \            else{st.emplace_back(v,par,true,static_cast<int>(it-tails.begin()),*it);*it=value[v];}\n\
    \            if(size(tails.size())>best){best=size(tails.size());source=s;last=v;}\n\
    \            for(int u:g[v])if(u!=par)st.emplace_back(u,v,false,0,0);}}\n    std::vector<int>\
    \ prev(t.n,-1),q{source},path;prev[source]=source;for(std::size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}\n    for(int v=last;;v=prev[v]){path.push_back(v);if(v==source)break;}std::reverse(path.begin(),path.end());std::vector<int>\
    \ tails,from(t.n,-1);\n    for(int v:path){auto it=std::lower_bound(tails.begin(),tails.end(),value[v],[&](int\
    \ u,std::int64_t x){return value[u]<x;});if(it!=tails.begin())from[v]=*(it-1);\n\
    \        if(it==tails.end())tails.push_back(v);else *it=v;}\n    std::vector<int>\
    \ result;for(int v=tails.back();v>=0;v=from[v])result.push_back(v);std::reverse(result.begin(),result.end());return\
    \ result;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTreeChainAntichainStations.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\n#include\
    \ <set>\n#line 6 \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> two_tree_chain_antichain_stations(const\
    \ std::vector<int>& chain,const std::vector<int>& apart){\n    using namespace\
    \ transport_detail;check(chain.size()==apart.size());Tree a(chain),b(apart);Preorder\
    \ e(b);std::set<int> minimal;int best=0,tip=a.root;\n    using F=std::tuple<int,bool,bool,int>;std::vector<F>\
    \ st{{a.root,false,false,-1}};\n    while(!st.empty()){auto[v,exit,inserted,replaced]=st.back();st.pop_back();\n\
    \        if(exit){if(inserted)minimal.erase(e.first[v]);if(replaced>=0)minimal.insert(replaced);continue;}\n\
    \        auto it=minimal.lower_bound(e.first[v]);if(it==minimal.end() || *it>=e.past[v]){\n\
    \            if(it!=minimal.begin()){int z=*std::prev(it);if(e.contains(e.at[z],v)){replaced=z;minimal.erase(z);}}\n\
    \            minimal.insert(e.first[v]);inserted=true;}\n        if(size(minimal.size())>best){best=size(minimal.size());tip=v;}\n\
    \        st.emplace_back(v,true,inserted,replaced);for(int u:a.child[v])st.emplace_back(u,false,false,-1);}\n\
    \    std::vector<int> path;for(int v=tip;v>=0;v=chain[v])path.push_back(e.first[v]);std::sort(path.begin(),path.end());std::vector<int>\
    \ out;\n    for(std::size_t i=0;i<path.size();++i){int v=e.at[path[i]];if(i+1==path.size()\
    \ || path[i+1]>=e.past[v])out.push_back(v);}return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/EditableDownwardAndDepotRoads.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableDownwardAndDepotRoads.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/EditableDownwardAndDepotRoads.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass EditableDownwardAndDepotRoads{\n\
    \    using I=std::int64_t;struct S{I depth,key;};struct Min{S operator()(S a,S\
    \ b) const{return {std::min(a.depth,b.depth),std::min(a.key,b.key)};}};\n    static\
    \ constexpr I inf=std::numeric_limits<I>::max();\n    struct Add{S operator()(I\
    \ d,S a) const{if(a.depth!=inf)a.depth+=d;if(a.key!=inf)a.key+=d;return a;}};\n\
    \    using Seg=LazySegmentTree<S,I,Min,Add,std::plus<I>>;transport_detail::Tree\
    \ tree_;transport_detail::Preorder order_;std::vector<std::uint32_t> down_,back_;Seg\
    \ seg_;\n    void check_node(int v) const{transport_detail::check(v>=0 && v<tree_.n);}\n\
    \    static Seg make(const transport_detail::Tree& t,const transport_detail::Preorder&\
    \ e,const std::vector<int>& p,const std::vector<std::uint32_t>& w,const std::vector<std::uint32_t>&\
    \ b){\n        transport_detail::check(p.size()==w.size() && p.size()==b.size());std::vector<I>\
    \ depth(p.size());std::vector<S> init(p.size());\n        for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+w[v];init[e.first[v]]={depth[v],depth[v]+(p[v]<0?0:b[v])};}return\
    \ Seg(std::move(init),{inf,inf},Min{},Add{},std::plus<I>{});}\npublic:\n    EditableDownwardAndDepotRoads(const\
    \ std::vector<int>& p,std::vector<std::uint32_t> down,std::vector<std::uint32_t>\
    \ back):tree_(p),order_(tree_),down_(std::move(down)),back_(std::move(back)),seg_(make(tree_,order_,p,down_,back_)){}\n\
    \    void set_down(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);seg_.apply(order_.first[v],order_.past[v],I(fee)-down_[v]);down_[v]=fee;}\n\
    \    void set_back(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);I\
    \ depth=seg_.get(order_.first[v]).depth;seg_.set(order_.first[v],{depth,depth+fee});back_[v]=fee;}\n\
    \    std::uint64_t fare(int s,int t){check_node(s);check_node(t);I x=seg_.get(order_.first[s]).depth,y=seg_.get(order_.first[t]).depth;\n\
    \        if(order_.contains(s,t))return static_cast<std::uint64_t>(y-x);\n   \
    \     return static_cast<std::uint64_t>(seg_.fold(order_.first[s],order_.past[s]).key-x)+static_cast<std::uint64_t>(y);}\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp.html\n\
    #line 4 \"daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> one_unrepaired_road_capital_plans(const\
    \ std::vector<int>& p,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(mod>0);std::vector<U> down(t.n,1%mod),up(t.n);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;for(int u:t.child[v])down[v]=down[v]*(1+down[u])%mod;}\n    std::vector<std::uint32_t>\
    \ ans(t.n);for(int v:t.order){const auto& children=t.child[v];std::vector<U> prefix(children.size()+1);prefix[0]=(up[v]+1)%mod;\n\
    \        for(std::size_t i=0;i<children.size();++i)prefix[i+1]=prefix[i]*(1+down[children[i]])%mod;\n\
    \        ans[v]=static_cast<std::uint32_t>(prefix.back());U tail=1%mod;\n    \
    \    for(std::size_t i=children.size();i-->0;){int u=children[i];up[u]=prefix[i]*tail%mod;tail=tail*(1+down[u])%mod;}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TiedInterviewServerPossibilities.hpp.html\n\
    #line 5 \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\n#include <queue>\n\
    #line 7 \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct InterviewServerSet{std::uint64_t start;std::vector<int>\
    \ servers;};\ninline InterviewServerSet tied_interview_server_possibilities(const\
    \ std::vector<std::uint32_t>& duration,int k){\n    using namespace transport_detail;int\
    \ n=size(duration.size());check(k>0 && k<=n);for(auto d:duration)check(d>0);\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ q;for(int i=0;i<k;++i)q.emplace(duration[i],i);\n    std::vector<std::vector<int>>\
    \ ties;int next=k;U end=0;std::vector<bool> can(k);\n    for(;;){auto t=q.top().first;std::vector<int>\
    \ group;while(!q.empty() && q.top().first==t){group.push_back(q.top().second);q.pop();}\n\
    \        if(group.size()>static_cast<std::size_t>(n-next)){end=t;for(int i:group)can[i]=true;break;}\n\
    \        for(int i:group)q.emplace(t+duration[next++],i);\n        if(group.size()>1)ties.push_back(std::move(group));}\n\
    \    for(auto it=ties.rbegin();it!=ties.rend();++it)if(std::any_of(it->begin(),it->end(),[&](int\
    \ v){return can[v];}))for(int v:*it)can[v]=true;\n    std::vector<int> possible;for(int\
    \ i=0;i<k;++i)if(can[i])possible.push_back(i);return {end,std::move(possible)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BestNoWorseGiftRedistribution.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestNoWorseGiftRedistribution.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/algorithm/BestNoWorseGiftRedistribution.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> best_no_worse_gift_redistribution(const\
    \ std::vector<std::vector<int>>& preference){\n    using namespace transport_detail;int\
    \ n=size(preference.size());std::vector<std::vector<int>> ok(n);std::vector<int>\
    \ seen(n,-1);\n    for(int i=0;i<n;++i){check(preference[i].size()==preference.size());bool\
    \ permit=true;for(int x:preference[i]){check(x>=0 && x<n && seen[x]!=i);seen[x]=i;\n\
    \            if(permit)ok[i].push_back(x);\n            if(x==i)permit=false;}}\n\
    \    auto comp=scc_ids(ok).id;std::vector<int> best(n);\n    for(int i=0;i<n;++i)for(int\
    \ j:ok[i])if(comp[i]==comp[j]){best[i]=j;break;}\n    return best;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ExpectedRandomPreorderStationTime.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedRandomPreorderStationTime.hpp.html\n\
    #line 4 \"daily/algorithm/ExpectedRandomPreorderStationTime.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::int64_t> expected_random_preorder_station_time(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);std::vector<int>\
    \ size1(t.n,1);for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)size1[p[*it]]+=size1[*it];\n\
    \    std::vector<std::int64_t> twice(t.n);twice[t.root]=2;for(int v:t.order)if(p[v]>=0)twice[v]=twice[p[v]]+1+size1[p[v]]-size1[v];return\
    \ twice;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LargestRootRankByLeafPermutation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRootRankByLeafPermutation.hpp.html\n\
    #line 5 \"daily/algorithm/LargestRootRankByLeafPermutation.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::pair<int,std::vector<int>> largest_root_rank_by_leaf_permutation(const\
    \ std::vector<int>& p,const std::vector<int>& is_max){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==is_max.size());bits(is_max);std::vector<int> need(t.n),child(t.n,-1),rank(t.n);int\
    \ leaves=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){need[v]=1;++leaves;continue;}\n\
    \        if(is_max[v]){int c=t.child[v][0];for(int u:t.child[v])if(need[u]<need[c])c=u;child[v]=c;need[v]=need[c];}\n\
    \        else for(int u:t.child[v])need[v]+=need[u];}\n    int high=leaves,low=1;std::vector<int>\
    \ st{t.root};while(!st.empty()){int v=st.back();st.pop_back();if(t.child[v].empty())rank[v]=high--;\n\
    \        else if(is_max[v])st.push_back(child[v]);else for(int u:t.child[v])st.push_back(u);}\n\
    \    for(int v=0;v<t.n;++v)if(t.child[v].empty() && !rank[v])rank[v]=low++;\n\
    \    return {leaves-need[t.root]+1,std::move(rank)};\n}\n} // namespace eez::daily\n\
    #line 12 \"tests/sequence_transport/batch2_25.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\n#line 17 \"tests/sequence_transport/batch2_25.cpp\"\
    \nusing namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using\
    \ U=uint64_t;using I=int64_t;\nint main(){int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937\
    \ gen(174276);auto R=[&](int n){return int(gen()%n);};\n    for(int q=0;q<800;++q){U\
    \ s=R(10),d=1+R(5),end=s+R(15);vector<U> arrivals(R(9));for(auto& x:arrivals)x=R(22);sort(arrivals.begin(),arrivals.end());\n\
    \        optional<tuple<U,U,U>> expected;for(U t=0;t<=end;++t){U f=s;for(auto\
    \ x:arrivals)if(x<=t)f=max(f,x)+d;U at=max(t,f);\n            if(at+d<=end){tuple\
    \ v{at-t,t,at};if(!expected || v<*expected)expected=v;}}\n        auto z=best_arrival_before_window_close(s,end,d,arrivals);ck(bool(z)==bool(expected));if(z)ck(tuple{z->wait,z->arrival,z->start}==*expected);}\n\
    \    for(int t=0;t<195;++t){int n=1+R(8);V p(n,-1),other(n,-1),mark(n),ops(n);vector<I>\
    \ val(n);M g(n),ch(n);for(int v=0;v<n;++v){\n            mark[v]=R(2);ops[v]=R(2);val[v]=R(13)-6;if(v){other[v]=R(v);p[v]=R(v);g[v].push_back(p[v]);g[p[v]].push_back(v);ch[p[v]].push_back(v);}}\n\
    \        int limit=R(6);auto z=consecutive_mark_limited_leaf_arrivals(p,mark,limit);V\
    \ possible;for(int v=0;v<n;++v)if(ch[v].empty()){\n            int longest=0,last=0;for(int\
    \ u=v;u>=0;u=p[u]){last=mark[u]?last+1:0;longest=max(last,longest);}if(longest<=limit)possible.push_back(v);}\n\
    \        sort(z.begin(),z.end());ck(z==possible);\n        auto path=[&](int s,int\
    \ t){V prev(n,-1),q{s};prev[s]=s;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}V\
    \ result{t};while(result.back()!=s)result.push_back(prev[result.back()]);reverse(result.begin(),result.end());return\
    \ result;};\n        int bestlen=0;for(int s=0;s<n;++s)for(int e=0;e<n;++e){auto\
    \ cand=path(s,e);int len=int(cand.size());for(int mask=1;mask<(1<<len);++mask){\n\
    \                    I last=numeric_limits<I>::min();bool ok=true;for(int j=0;j<len;++j)if(mask>>j&1){if(val[cand[j]]<=last)ok=false;last=val[cand[j]];}if(ok)bestlen=max(bestlen,popcount(unsigned(mask)));}}\n\
    \        auto lis=most_increasing_tour_stops(p,val);ck(int(lis.size())==bestlen);auto\
    \ route=path(lis.front(),lis.back());size_t h=0;for(int x:route)if(h<lis.size()\
    \ && lis[h]==x)++h;ck(h==lis.size());for(size_t j=1;j<lis.size();++j)ck(val[lis[j-1]]<val[lis[j]]);\n\
    \        auto anc=[&](const V& pr,int a,int b){while(b>=0 && b!=a)b=pr[b];return\
    \ b==a;};auto chainanti=[&](int mask){for(int a=0;a<n;++a)if(mask>>a&1)for(int\
    \ b=a+1;b<n;++b)if(mask>>b&1){\n                    if(!anc(p,a,b) && !anc(p,b,a))return\
    \ false;\n                    if(anc(other,a,b) || anc(other,b,a))return false;}\n\
    \            return true;};\n        int width=0;for(int mask=0;mask<(1<<n);++mask)if(chainanti(mask))width=max(width,popcount(unsigned(mask)));auto\
    \ both=two_tree_chain_antichain_stations(p,other);int used=0;for(int x:both)used|=1<<x;\n\
    \        ck(width==int(both.size()) && width==popcount(unsigned(used)) && chainanti(used));\n\
    \        const uint32_t mod=1+R(17);auto caps=one_unrepaired_road_capital_plans(p,mod);for(int\
    \ s=0;s<n;++s){int count=0;for(int mask=0;mask<(1<<(n-1));++mask){\n         \
    \       bool ok=true;for(int e=0;e<n && ok;++e){int bad=0;auto way=path(s,e);for(size_t\
    \ j=1;j<way.size();++j){int u=way[j],v=way[j-1];bad+=mask>>((p[u]==v?u:v)-1)&1;}if(bad>1)ok=false;}count+=ok;}\n\
    \            ck(caps[s]==U(count)%mod);}\n        // Enumerate all independent\
    \ local child permutations, then compute the real preorder.\n        V sums(n);int\
    \ ways=0;auto visit=[&](auto&& self,int j)->void{if(j==n){int clock=0;auto dfs=[&](auto&&\
    \ f,int v)->void{sums[v]+=++clock;for(int u:ch[v])f(f,u);};dfs(dfs,0);++ways;return;}\n\
    \            do{self(self,j+1);}while(next_permutation(ch[j].begin(),ch[j].end()));};visit(visit,0);auto\
    \ twice=expected_random_preorder_station_time(p);for(int v=0;v<n;++v)ck(twice[v]*ways==2*sums[v]);\n\
    \        V leaves;for(int v=0;v<n;++v)if(ch[v].empty())leaves.push_back(v);V rank(leaves.size());iota(rank.begin(),rank.end(),1);\n\
    \        auto eval=[&](V a){for(int v=n-1;v>=0;--v)if(!ch[v].empty()){a[v]=a[ch[v][0]];for(int\
    \ u:ch[v])a[v]=ops[v]?max(a[v],a[u]):min(a[v],a[u]);}return a[0];};\n        int\
    \ best=0;do{V a(n);for(size_t j=0;j<leaves.size();++j)a[leaves[j]]=rank[j];best=max(best,eval(a));}while(next_permutation(rank.begin(),rank.end()));auto\
    \ res=largest_root_rank_by_leaf_permutation(p,ops);\n        V actual;for(int\
    \ v:leaves)actual.push_back(res.second[v]);sort(actual.begin(),actual.end());ck(res.first==best\
    \ && eval(res.second)==best && actual==rank);}\n    for(int r=0;r<180;++r){int\
    \ n=2+R(8);V p(n,-1);vector<uint32_t>down(n),back(n);for(int i=1;i<n;++i){p[i]=R(i);down[i]=R(12);back[i]=R(13);}EditableDownwardAndDepotRoads\
    \ idx(p,down,back);\n        for(int q=0;q<8;++q){int v=1+R(n-1);if(R(2)){down[v]=R(30);idx.set_down(v,down[v]);}else{back[v]=R(30);idx.set_back(v,back[v]);}\n\
    \            M d(n,V(n,99999));for(int i=0;i<n;++i)d[i][i]=0;for(int i=1;i<n;++i){d[p[i]][i]=int(down[i]);d[i][0]=int(back[i]);}\n\
    \            for(int k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][k]+d[k][b]);\n\
    \            for(int a=0;a<n;++a)for(int b=0;b<n;++b)ck(idx.fare(a,b)==U(d[a][b]));}}\n\
    \    for(int r=0;r<260;++r){int n=1+R(8),k=1+R(n);vector<uint32_t> d(n);for(auto&\
    \ x:d)x=1+R(5);set<V> states{V(d.begin(),d.begin()+k)};\n        for(int i=k;i<n;++i){set<V>\
    \ more;for(const auto& times:states){int earliest=*min_element(times.begin(),times.end());for(int\
    \ j=0;j<k;++j)if(times[j]==earliest){auto next=times;next[j]+=d[i];more.insert(next);}}states=std::move(more);}\n\
    \        int time=*min_element(states.begin()->begin(),states.begin()->end());V\
    \ possible;for(int j=0;j<k;++j)if(any_of(states.begin(),states.end(),[&](const\
    \ V& x){return x[j]==time;}))possible.push_back(j);\n        auto v=tied_interview_server_possibilities(d,k);ck(v.start==U(time)\
    \ && v.servers==possible);}\n    for(int r=0;r<170;++r){int n=1+R(7);V gifts(n);iota(gifts.begin(),gifts.end(),0);M\
    \ pref(n,gifts),position(n,V(n));for(int i=0;i<n;++i){shuffle(pref[i].begin(),pref[i].end(),gen);for(int\
    \ j=0;j<n;++j)position[i][pref[i][j]]=j;}\n        V best(n,n);do{bool ok=true;for(int\
    \ i=0;i<n;++i)if(position[i][gifts[i]]>position[i][i])ok=false;if(ok)for(int i=0;i<n;++i)best[i]=min(best[i],position[i][gifts[i]]);\n\
    \        }while(next_permutation(gifts.begin(),gifts.end()));auto ans=best_no_worse_gift_redistribution(pref);for(int\
    \ i=0;i<n;++i)ck(position[i][ans[i]]==best[i]);}\n    cout<<checks<<\" comparisons\\\
    n\";\n}\n"
  code: "#include \"daily/algorithm/BestArrivalBeforeWindowClose.hpp\"\n#include \"\
    daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\"\n#include \"daily/algorithm/MostIncreasingTourStops.hpp\"\
    \n#include \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\n#include \"\
    daily/algorithm/EditableDownwardAndDepotRoads.hpp\"\n#include \"daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\"\
    \n#include \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\n#include\
    \ \"daily/algorithm/BestNoWorseGiftRedistribution.hpp\"\n#include \"daily/algorithm/ExpectedRandomPreorderStationTime.hpp\"\
    \n#include \"daily/algorithm/LargestRootRankByLeafPermutation.hpp\"\n#include\
    \ <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using M=vector<V>;using U=uint64_t;using I=int64_t;\nint main(){int\
    \ checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(174276);auto R=[&](int\
    \ n){return int(gen()%n);};\n    for(int q=0;q<800;++q){U s=R(10),d=1+R(5),end=s+R(15);vector<U>\
    \ arrivals(R(9));for(auto& x:arrivals)x=R(22);sort(arrivals.begin(),arrivals.end());\n\
    \        optional<tuple<U,U,U>> expected;for(U t=0;t<=end;++t){U f=s;for(auto\
    \ x:arrivals)if(x<=t)f=max(f,x)+d;U at=max(t,f);\n            if(at+d<=end){tuple\
    \ v{at-t,t,at};if(!expected || v<*expected)expected=v;}}\n        auto z=best_arrival_before_window_close(s,end,d,arrivals);ck(bool(z)==bool(expected));if(z)ck(tuple{z->wait,z->arrival,z->start}==*expected);}\n\
    \    for(int t=0;t<195;++t){int n=1+R(8);V p(n,-1),other(n,-1),mark(n),ops(n);vector<I>\
    \ val(n);M g(n),ch(n);for(int v=0;v<n;++v){\n            mark[v]=R(2);ops[v]=R(2);val[v]=R(13)-6;if(v){other[v]=R(v);p[v]=R(v);g[v].push_back(p[v]);g[p[v]].push_back(v);ch[p[v]].push_back(v);}}\n\
    \        int limit=R(6);auto z=consecutive_mark_limited_leaf_arrivals(p,mark,limit);V\
    \ possible;for(int v=0;v<n;++v)if(ch[v].empty()){\n            int longest=0,last=0;for(int\
    \ u=v;u>=0;u=p[u]){last=mark[u]?last+1:0;longest=max(last,longest);}if(longest<=limit)possible.push_back(v);}\n\
    \        sort(z.begin(),z.end());ck(z==possible);\n        auto path=[&](int s,int\
    \ t){V prev(n,-1),q{s};prev[s]=s;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}V\
    \ result{t};while(result.back()!=s)result.push_back(prev[result.back()]);reverse(result.begin(),result.end());return\
    \ result;};\n        int bestlen=0;for(int s=0;s<n;++s)for(int e=0;e<n;++e){auto\
    \ cand=path(s,e);int len=int(cand.size());for(int mask=1;mask<(1<<len);++mask){\n\
    \                    I last=numeric_limits<I>::min();bool ok=true;for(int j=0;j<len;++j)if(mask>>j&1){if(val[cand[j]]<=last)ok=false;last=val[cand[j]];}if(ok)bestlen=max(bestlen,popcount(unsigned(mask)));}}\n\
    \        auto lis=most_increasing_tour_stops(p,val);ck(int(lis.size())==bestlen);auto\
    \ route=path(lis.front(),lis.back());size_t h=0;for(int x:route)if(h<lis.size()\
    \ && lis[h]==x)++h;ck(h==lis.size());for(size_t j=1;j<lis.size();++j)ck(val[lis[j-1]]<val[lis[j]]);\n\
    \        auto anc=[&](const V& pr,int a,int b){while(b>=0 && b!=a)b=pr[b];return\
    \ b==a;};auto chainanti=[&](int mask){for(int a=0;a<n;++a)if(mask>>a&1)for(int\
    \ b=a+1;b<n;++b)if(mask>>b&1){\n                    if(!anc(p,a,b) && !anc(p,b,a))return\
    \ false;\n                    if(anc(other,a,b) || anc(other,b,a))return false;}\n\
    \            return true;};\n        int width=0;for(int mask=0;mask<(1<<n);++mask)if(chainanti(mask))width=max(width,popcount(unsigned(mask)));auto\
    \ both=two_tree_chain_antichain_stations(p,other);int used=0;for(int x:both)used|=1<<x;\n\
    \        ck(width==int(both.size()) && width==popcount(unsigned(used)) && chainanti(used));\n\
    \        const uint32_t mod=1+R(17);auto caps=one_unrepaired_road_capital_plans(p,mod);for(int\
    \ s=0;s<n;++s){int count=0;for(int mask=0;mask<(1<<(n-1));++mask){\n         \
    \       bool ok=true;for(int e=0;e<n && ok;++e){int bad=0;auto way=path(s,e);for(size_t\
    \ j=1;j<way.size();++j){int u=way[j],v=way[j-1];bad+=mask>>((p[u]==v?u:v)-1)&1;}if(bad>1)ok=false;}count+=ok;}\n\
    \            ck(caps[s]==U(count)%mod);}\n        // Enumerate all independent\
    \ local child permutations, then compute the real preorder.\n        V sums(n);int\
    \ ways=0;auto visit=[&](auto&& self,int j)->void{if(j==n){int clock=0;auto dfs=[&](auto&&\
    \ f,int v)->void{sums[v]+=++clock;for(int u:ch[v])f(f,u);};dfs(dfs,0);++ways;return;}\n\
    \            do{self(self,j+1);}while(next_permutation(ch[j].begin(),ch[j].end()));};visit(visit,0);auto\
    \ twice=expected_random_preorder_station_time(p);for(int v=0;v<n;++v)ck(twice[v]*ways==2*sums[v]);\n\
    \        V leaves;for(int v=0;v<n;++v)if(ch[v].empty())leaves.push_back(v);V rank(leaves.size());iota(rank.begin(),rank.end(),1);\n\
    \        auto eval=[&](V a){for(int v=n-1;v>=0;--v)if(!ch[v].empty()){a[v]=a[ch[v][0]];for(int\
    \ u:ch[v])a[v]=ops[v]?max(a[v],a[u]):min(a[v],a[u]);}return a[0];};\n        int\
    \ best=0;do{V a(n);for(size_t j=0;j<leaves.size();++j)a[leaves[j]]=rank[j];best=max(best,eval(a));}while(next_permutation(rank.begin(),rank.end()));auto\
    \ res=largest_root_rank_by_leaf_permutation(p,ops);\n        V actual;for(int\
    \ v:leaves)actual.push_back(res.second[v]);sort(actual.begin(),actual.end());ck(res.first==best\
    \ && eval(res.second)==best && actual==rank);}\n    for(int r=0;r<180;++r){int\
    \ n=2+R(8);V p(n,-1);vector<uint32_t>down(n),back(n);for(int i=1;i<n;++i){p[i]=R(i);down[i]=R(12);back[i]=R(13);}EditableDownwardAndDepotRoads\
    \ idx(p,down,back);\n        for(int q=0;q<8;++q){int v=1+R(n-1);if(R(2)){down[v]=R(30);idx.set_down(v,down[v]);}else{back[v]=R(30);idx.set_back(v,back[v]);}\n\
    \            M d(n,V(n,99999));for(int i=0;i<n;++i)d[i][i]=0;for(int i=1;i<n;++i){d[p[i]][i]=int(down[i]);d[i][0]=int(back[i]);}\n\
    \            for(int k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][k]+d[k][b]);\n\
    \            for(int a=0;a<n;++a)for(int b=0;b<n;++b)ck(idx.fare(a,b)==U(d[a][b]));}}\n\
    \    for(int r=0;r<260;++r){int n=1+R(8),k=1+R(n);vector<uint32_t> d(n);for(auto&\
    \ x:d)x=1+R(5);set<V> states{V(d.begin(),d.begin()+k)};\n        for(int i=k;i<n;++i){set<V>\
    \ more;for(const auto& times:states){int earliest=*min_element(times.begin(),times.end());for(int\
    \ j=0;j<k;++j)if(times[j]==earliest){auto next=times;next[j]+=d[i];more.insert(next);}}states=std::move(more);}\n\
    \        int time=*min_element(states.begin()->begin(),states.begin()->end());V\
    \ possible;for(int j=0;j<k;++j)if(any_of(states.begin(),states.end(),[&](const\
    \ V& x){return x[j]==time;}))possible.push_back(j);\n        auto v=tied_interview_server_possibilities(d,k);ck(v.start==U(time)\
    \ && v.servers==possible);}\n    for(int r=0;r<170;++r){int n=1+R(7);V gifts(n);iota(gifts.begin(),gifts.end(),0);M\
    \ pref(n,gifts),position(n,V(n));for(int i=0;i<n;++i){shuffle(pref[i].begin(),pref[i].end(),gen);for(int\
    \ j=0;j<n;++j)position[i][pref[i][j]]=j;}\n        V best(n,n);do{bool ok=true;for(int\
    \ i=0;i<n;++i)if(position[i][gifts[i]]>position[i][i])ok=false;if(ok)for(int i=0;i<n;++i)best[i]=min(best[i],position[i][gifts[i]]);\n\
    \        }while(next_permutation(gifts.begin(),gifts.end()));auto ans=best_no_worse_gift_redistribution(pref);for(int\
    \ i=0;i<n;++i)ck(position[i][ans[i]]==best[i]);}\n    cout<<checks<<\" comparisons\\\
    n\";\n}"
  dependsOn:
  - daily/algorithm/BestArrivalBeforeWindowClose.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
  - daily/algorithm/MostIncreasingTourStops.hpp
  - daily/algorithm/TwoTreeChainAntichainStations.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/EditableDownwardAndDepotRoads.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
  - daily/algorithm/TiedInterviewServerPossibilities.hpp
  - daily/algorithm/BestNoWorseGiftRedistribution.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/algorithm/ExpectedRandomPreorderStationTime.hpp
  - daily/algorithm/LargestRootRankByLeafPermutation.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_25.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_25.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_25.cpp
- /library/tests/sequence_transport/batch2_25.cpp.html
title: tests/sequence_transport/batch2_25.cpp
---
