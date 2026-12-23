---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/FixedStrideSwapPlan.hpp
    title: "\u8DDD\u96E2 k \u306E\u4EA4\u63DB\u306B\u3088\u308B\u5217\u306E\u5909\u5F62\
      \uFF08\u6700\u5C0F\u56DE\u6570\u30FB\u5727\u7E2E\u624B\u9806\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/InversionOnlyAdjacentSwaps.hpp
    title: "\u9006\u8EE2\u3057\u305F\u96A3\u63A5\u5BFE\u3060\u3051\u3092\u4EA4\u63DB\
      \u3059\u308B\u5217\u5909\u63DB\uFF08\u6700\u77ED\u624B\u9806\u30FB\u53CD\u8A3C\
      \uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/string/AdjacentSwapStringDistance.hpp
    title: "\u91CD\u8907\u8981\u7D20\u304C\u3042\u308B\u5217\u306E\u96A3\u63A5\u4EA4\
      \u63DB\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/InversionOnlyAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionOnlyAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #line 4 \"daily/algorithm/InversionCount.hpp\"\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#line 8 \"daily/algorithm/InversionCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct InversionProfile {\n    std::uint64_t total = 0;\n  \
    \  std::vector<std::size_t> greater_before, smaller_after;\n};\nnamespace inversion_detail\
    \ {\ntemplate<bool profile, class Seq, class Less>\nInversionProfile solve(const\
    \ Seq& a, Less less) {\n    const std::size_t n = a.size();\n    std::vector<std::size_t>\
    \ id(n), tmp(n);\n    std::iota(id.begin(), id.end(), std::size_t{0});\n    InversionProfile\
    \ out;\n    if constexpr (profile) { out.greater_before.resize(n); out.smaller_after.resize(n);\
    \ }\n    auto sort = [&](auto&& self, std::size_t l, std::size_t r) -> void {\n\
    \        if (r-l < 2) return;\n        auto m = l+(r-l)/2;\n        self(self,l,m);\
    \ self(self,m,r);\n        auto i=l, j=m;\n        for (auto k=l; k<r; ++k) {\n\
    \            if (j<r && (i==m || less(a[id[j]],a[id[i]]))) {\n               \
    \ out.total += m-i;\n                if constexpr (profile) out.greater_before[id[j]]\
    \ += m-i;\n                tmp[k] = id[j++];\n            } else {\n         \
    \       if constexpr (profile) out.smaller_after[id[i]] += j-m;\n            \
    \    tmp[k] = id[i++];\n            }\n        }\n        for (auto k=l; k<r;\
    \ ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return out;\n}\n} // namespace\
    \ inversion_detail\n\ntemplate<class Seq, class Less = std::less<>>\nstd::uint64_t\
    \ inversion_count(const Seq& a, Less less = {}) {\n    return inversion_detail::solve<false>(a,less).total;\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nInversionProfile inversion_profile(const\
    \ Seq& a, Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n\
    }\n\n} // namespace eez::daily\n#line 4 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <array>\n#include <concepts>\n#line 8 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#line\
    \ 13 \"daily/string/AdjacentSwapStringDistance.hpp\"\n#include <string_view>\n\
    #include <type_traits>\n#line 17 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct AdjacentSwapStringDistance {\n    std::uint64_t\
    \ swaps;\n    // For each target position, the matched original source index.\n\
    \    std::vector<std::size_t> source_indices;\n};\n\nnamespace adjacent_swap_string_detail\
    \ {\nstruct Positions { std::vector<std::size_t> indices; std::size_t used = 0;\
    \ };\n\ntemplate<class Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t\
    \ n, Lookup lookup) {\n    using U = std::uint64_t;\n    constexpr auto max =\
    \ std::numeric_limits<U>::max();\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (n > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2\
    \ ? (n - 1) / 2 : n - 1;\n        if (a > max / b) throw std::length_error(\"\
    possible adjacent swap count exceeds uint64_t\");\n    }\n    std::vector<std::size_t>\
    \ order;\n    order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n \
    \       auto* p = lookup(i);\n        if (!p || p->used == p->indices.size())\
    \ return std::nullopt;\n        order.push_back(p->indices[p->used++]);\n    }\n\
    \    return AdjacentSwapStringDistance{inversion_count(order), std::move(order)};\n\
    }\n} // namespace adjacent_swap_string_detail\n\ninline std::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::string_view from,\n                            \
    \                                             std::string_view to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::array<adjacent_swap_string_detail::Positions,\
    \ 256> positions;\n    for (std::size_t i = 0; i < from.size(); ++i)\n       \
    \ positions[static_cast<unsigned char>(from[i])].indices.push_back(i);\n    return\
    \ adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i) {\n     \
    \   return &positions[static_cast<unsigned char>(to[i])];\n    });\n}\n\ntemplate<std::integral\
    \ A, std::integral B, std::size_t E, std::size_t F>\n    requires std::same_as<std::remove_cv_t<A>,\
    \ std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::span<A,\
    \ E> from,\n                                                                 \
    \ std::span<B, F> to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions> positions;\n\
    \    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 5 \"\
    daily/algorithm/FixedStrideSwapPlan.hpp\"\n#include <algorithm>\n#line 15 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\
    \n\nnamespace eez::daily {\n\n// A move exchanges i and i+stride. Nonzero blocked[i]\
    \ closes that edge.\n// A run (from,to) bubbles the element at from left to to\
    \ inside one chain.\nclass FixedStrideSwapPlan {\npublic:\n    struct Run { std::size_t\
    \ from, to; };\n    std::uint64_t count() const { return count_; }\n    std::size_t\
    \ stride() const { return stride_; }\n    const std::vector<Run>& runs() const\
    \ { return runs_; }\n    template<class Emit> void for_each_swap(Emit emit) const\
    \ {\n        for (const auto [from,to] : runs_)\n            for (std::size_t\
    \ i=from; i>to; i-=stride_) emit(i-stride_,i);\n    }\n    template<class Seq>\
    \ requires std::integral<typename Seq::value_type>\n    static std::optional<FixedStrideSwapPlan>\
    \ build(const Seq& p, const Seq& q, std::size_t k,\n                         \
    \                           std::span<const unsigned char> blocked = {}) {\n \
    \       if (p.size() != q.size()) return std::nullopt;\n        const std::size_t\
    \ n = p.size(), possible = k && k<n ? n-k : 0;\n        if (!blocked.empty() &&\
    \ blocked.size()!=possible)\n            throw std::invalid_argument(\"stride-swap\
    \ mask length\");\n        FixedStrideSwapPlan ans; ans.stride_ = k;\n       \
    \ if (!possible) {\n            for (std::size_t i=0; i<n; ++i) if (p[i]!=q[i])\
    \ return std::nullopt;\n            return ans;\n        }\n        using T =\
    \ typename Seq::value_type;\n        using Value = std::conditional_t<std::same_as<T,bool>,unsigned\
    \ char,T>;\n        std::vector<Value> a,b;\n        for (std::size_t r=0; r<k;\
    \ ++r) {\n            for (std::size_t start=r;;) {\n                std::size_t\
    \ end=start;\n                bool same = p[end]==q[end];\n                while\
    \ (k<n-end && (blocked.empty() || !blocked[end])) {\n                    end+=k;\
    \ same = same && p[end]==q[end];\n                }\n                if (!same)\
    \ {\n                    const std::size_t len = (end-start)/k+1;\n          \
    \          if (len==1) return std::nullopt;\n                    if (len==2) {\n\
    \                        if (p[start]!=q[end] || p[end]!=q[start]) return std::nullopt;\n\
    \                        ans.record(end,start,1);\n                    } else\
    \ {\n                        a.clear(); b.clear();\n                        for\
    \ (std::size_t j=0; j<len; ++j) {\n                            a.push_back(p[start+j*k]);\
    \ b.push_back(q[start+j*k]);\n                        }\n                    \
    \    auto m = adjacent_swap_distance(std::span(a),std::span(b));\n           \
    \             if (!m) return std::nullopt;\n                        FenwickTree<std::size_t>\
    \ taken(len);\n                        for (std::size_t j=0; j<len; ++j) {\n \
    \                           const auto i=m->source_indices[j];\n             \
    \               const auto rank=i-taken.prefix_sum(i);\n                     \
    \       if (rank) ans.record(start+(j+rank)*k,start+j*k,rank);\n             \
    \               taken.add(i,1);\n                        }\n                 \
    \   }\n                }\n                if (k>=n-end) break;\n             \
    \   start=end+k;\n            }\n        }\n        return ans;\n    }\nprivate:\n\
    \    FixedStrideSwapPlan() = default;\n    std::vector<Run> runs_;\n    std::size_t\
    \ stride_ = 0;\n    std::uint64_t count_ = 0;\n    void record(std::size_t from,std::size_t\
    \ to,std::size_t distance) {\n        if (distance>std::numeric_limits<std::uint64_t>::max()-count_)\n\
    \            throw std::overflow_error(\"stride-swap distance too large\");\n\
    \        runs_.push_back({from,to}); count_ += distance;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 13 \"daily/algorithm/InversionOnlyAdjacentSwaps.hpp\"\n\n\
    namespace eez::daily {\n\nenum class InversionSwapStatus { reachable, different_length,\
    \ incompatible_stable_class, blocked_crossing };\n\nstruct InversionSwapCrossing\
    \ {\n    std::size_t source_left, source_right;\n    std::size_t target_of_left,\
    \ target_of_right;\n};\n\nstruct InversionOnlySwapResult {\n    InversionSwapStatus\
    \ status;\n    std::optional<FixedStrideSwapPlan> plan; // stride 1, fewest unit\
    \ operations\n    std::optional<std::size_t> mismatch_target; // first unmatched\
    \ target occurrence\n    std::optional<InversionSwapCrossing> crossing;\n};\n\n\
    // Swap adjacent (x,y) only if less(y,x). The target must match by value\n// equality,\
    \ not just by comparator-equivalence.\ntemplate<class Seq,class Compare=std::less<>>\n\
    InversionOnlySwapResult inversion_only_adjacent_swaps(const Seq& p,const Seq&\
    \ q,Compare less={}) {\n    using S=std::size_t;\n    using Status=InversionSwapStatus;\n\
    \    const S n=p.size();\n    if(n!=q.size())return {Status::different_length,{},{},{}};\n\
    \    std::map<typename Seq::value_type,std::vector<S>,Compare> source(less);\n\
    \    for(S i=n;i>0;--i)source[p[i-1]].push_back(i-1);\n    std::vector<S> order(n),target(n),identity(n);\n\
    \    for(S i=0;i<n;++i){\n        auto it=source.find(q[i]);\n        if(it==source.end()\
    \ || it->second.empty() || !(p[it->second.back()]==q[i]))\n            return\
    \ {Status::incompatible_stable_class,{},i,{}};\n        const S j=it->second.back();it->second.pop_back();order[i]=j;target[j]=i;\n\
    \    }\n    std::iota(identity.begin(),identity.end(),S{0});\n    auto plan=FixedStrideSwapPlan::build(identity,order,1);\n\
    \    if(!plan)throw std::logic_error(\"invalid occurrence matching\");\n    if(plan->count()!=0)\
    \ {\n        const auto a=inversion_count(p,less), b=inversion_count(q,less);\n\
    \        if(a<b || a-b!=plan->count()) {\n            // Of already-scanned source\
    \ positions whose token finishes to the\n            // RIGHT of this one, find\
    \ the minimum by key. It must be strictly\n            // greater than this key,\
    \ or that forced crossing is forbidden.\n            std::vector<S> best(n+1,n);\n\
    \            auto min_id=[&](S x,S y){return x==n?y:y==n?x:less(p[y],p[x])?y:x;};\n\
    \            for(S i=0;i<n;++i) {\n                const S r=n-target[i]; S j=n;\n\
    \                for(S k=r-1;k;k&=k-1)j=min_id(j,best[k]);\n                if(j<n\
    \ && !less(p[i],p[j]))\n                    return {Status::blocked_crossing,{},{},InversionSwapCrossing{j,i,target[j],target[i]}};\n\
    \                for(S k=r;;){\n                    best[k]=min_id(best[k],i);\n\
    \                    const S step=k&(S{0}-k);if(step>n-k)break;k+=step;\n    \
    \            }\n            }\n            throw std::logic_error(\"inconsistent\
    \ comparison or equality\");\n        }\n    }\n    return {Status::reachable,std::move(plan),{},{}};\n\
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_inversion_only_adjacent_swaps.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <iostream>\n#line 8 \"tests/daily_inversion_only_adjacent_swaps.cpp\"\
    \n#include <queue>\n#include <random>\n\nusing A=std::vector<int>;using S=std::size_t;\n\
    using eez::daily::InversionSwapStatus;\nusing eez::daily::inversion_only_adjacent_swaps;\n\
    static S checks=0,certificates=0,replays=0;\nstatic std::vector<A> words(int n,const\
    \ A& alphabet) {\n    std::vector<A> w(1);for(int j=0;j<n;++j){std::vector<A>\
    \ next;\n        for(auto p:w){for(int x:alphabet){p.push_back(x);next.push_back(p);p.pop_back();}}\n\
    \        w.swap(next);\n    }return w;\n}\ntemplate<class Less> static std::map<A,int>\
    \ bfs(const A& p,Less less) {\n    std::map<A,int>d{{p,0}};std::queue<A>que;que.push(p);\n\
    \    while(!que.empty()){\n        auto a=que.front();que.pop();auto steps=d.at(a);\n\
    \        for(S i=1;i<a.size();++i)if(less(a[i],a[i-1])){\n            std::swap(a[i],a[i-1]);if(d.emplace(a,steps+1).second)que.push(a);std::swap(a[i],a[i-1]);\n\
    \        }\n    }return d;\n}\ntemplate<class Less> static void check(const A&\
    \ p,const A& q,Less less,int expect) {\n    ++checks;auto h=inversion_only_adjacent_swaps(p,q,less);\n\
    \    assert(bool(h.plan)==(expect>=0) && (h.status==InversionSwapStatus::reachable)==bool(h.plan));\n\
    \    if(h.plan){\n        ++replays;assert(!h.crossing && !h.mismatch_target &&\
    \ h.plan->stride()==1);\n        assert(h.plan->count()==static_cast<std::uint64_t>(expect));A\
    \ x=p;S used=0;\n        h.plan->for_each_swap([&](S i,S j){\n            assert(i+1==j\
    \ && less(x.at(j),x.at(i)));std::swap(x[i],x[j]);++used;\n        });\n      \
    \  assert(x==q && used==h.plan->count() && h.plan->runs().size()<=p.size());return;\n\
    \    }\n    auto a=p,b=q;std::stable_sort(a.begin(),a.end(),less);std::stable_sort(b.begin(),b.end(),less);\n\
    \    if(a!=b){assert(h.status==InversionSwapStatus::incompatible_stable_class\
    \ && h.mismatch_target);return;}\n    ++certificates;assert(h.status==InversionSwapStatus::blocked_crossing\
    \ && h.crossing && !h.mismatch_target);\n    const auto [u,v,tu,tv]=*h.crossing;assert(u<v\
    \ && tu>tv && p.at(u)==q.at(tu) && p.at(v)==q.at(tv));\n    assert(!less(p[v],p[u]));\n\
    \    auto occurrence=[&](const A& x,S j){int rank=0;for(S i=0;i<j;++i){\n    \
    \        if(!less(x[j],x[i]) && !less(x[i],x[j]))++rank;\n        }return rank;};\n\
    \    assert(occurrence(p,u)==occurrence(q,tu) && occurrence(p,v)==occurrence(q,tv));\n\
    }\nint main(){\n    auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};\n\
    \    auto all=[&](auto less){\n        for(int n=0;n<=5;++n){const auto states=words(n,{-1,1,2});\n\
    \            for(const A& p:states){auto d=bfs(p,less);for(const A& q:states)check(p,q,less,d.contains(q)?d.at(q):-1);}}\n\
    \    };\n    all(std::less<>{});all(std::greater<>{});all(abs_less);\n    std::mt19937\
    \ gen(131077);\n    for(int t=0;t<650;++t){A p(5+gen()%4);for(auto& x:p)x=int(gen()%7)-3;\n\
    \        auto run=[&](auto less){auto d=bfs(p,less);int m=30;\n            for(const\
    \ auto& [q,v]:d){check(p,q,less,v);if(!--m)break;}\n            auto q=p;std::shuffle(q.begin(),q.end(),gen);check(p,q,less,d.contains(q)?d.at(q):-1);};\n\
    \        if(t%2)run(abs_less);else run(std::less<>{});\n    }\n    auto bad=inversion_only_adjacent_swaps(A{1,2,3,1},A{1,1,3,2});assert(bad.crossing);\n\
    \    assert(inversion_only_adjacent_swaps(A{1},A{}).status==InversionSwapStatus::different_length);\n\
    \    assert(inversion_only_adjacent_swaps(A{-1,1,2},A{1,-1,2},abs_less).mismatch_target==0);\n\
    \    assert(inversion_only_adjacent_swaps(A{2,-1,1},A{-1,1,2},abs_less).plan->count()==2);\n\
    \    constexpr int n=200000;A p(n),q(n);std::iota(q.begin(),q.end(),0);\n    std::reverse_copy(q.begin(),q.end(),p.begin());auto\
    \ h=inversion_only_adjacent_swaps(p,q);\n    assert(h.plan && h.plan->count()==std::uint64_t(n)*(n-1)/2\
    \ && h.plan->runs().size()==n-1);\n    auto z=inversion_only_adjacent_swaps(q,p);assert(z.crossing);\n\
    \    std::cout<<checks<<\" independent directed BFS pairs, \"<<replays<<\" shortest\
    \ legal replays, \"\n             <<certificates<<\" independently checked crossing\
    \ certificates\\n\";\n}\n"
  code: "#include \"../daily/algorithm/InversionOnlyAdjacentSwaps.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cmath>\n#include <iostream>\n#include\
    \ <map>\n#include <numeric>\n#include <queue>\n#include <random>\n\nusing A=std::vector<int>;using\
    \ S=std::size_t;\nusing eez::daily::InversionSwapStatus;\nusing eez::daily::inversion_only_adjacent_swaps;\n\
    static S checks=0,certificates=0,replays=0;\nstatic std::vector<A> words(int n,const\
    \ A& alphabet) {\n    std::vector<A> w(1);for(int j=0;j<n;++j){std::vector<A>\
    \ next;\n        for(auto p:w){for(int x:alphabet){p.push_back(x);next.push_back(p);p.pop_back();}}\n\
    \        w.swap(next);\n    }return w;\n}\ntemplate<class Less> static std::map<A,int>\
    \ bfs(const A& p,Less less) {\n    std::map<A,int>d{{p,0}};std::queue<A>que;que.push(p);\n\
    \    while(!que.empty()){\n        auto a=que.front();que.pop();auto steps=d.at(a);\n\
    \        for(S i=1;i<a.size();++i)if(less(a[i],a[i-1])){\n            std::swap(a[i],a[i-1]);if(d.emplace(a,steps+1).second)que.push(a);std::swap(a[i],a[i-1]);\n\
    \        }\n    }return d;\n}\ntemplate<class Less> static void check(const A&\
    \ p,const A& q,Less less,int expect) {\n    ++checks;auto h=inversion_only_adjacent_swaps(p,q,less);\n\
    \    assert(bool(h.plan)==(expect>=0) && (h.status==InversionSwapStatus::reachable)==bool(h.plan));\n\
    \    if(h.plan){\n        ++replays;assert(!h.crossing && !h.mismatch_target &&\
    \ h.plan->stride()==1);\n        assert(h.plan->count()==static_cast<std::uint64_t>(expect));A\
    \ x=p;S used=0;\n        h.plan->for_each_swap([&](S i,S j){\n            assert(i+1==j\
    \ && less(x.at(j),x.at(i)));std::swap(x[i],x[j]);++used;\n        });\n      \
    \  assert(x==q && used==h.plan->count() && h.plan->runs().size()<=p.size());return;\n\
    \    }\n    auto a=p,b=q;std::stable_sort(a.begin(),a.end(),less);std::stable_sort(b.begin(),b.end(),less);\n\
    \    if(a!=b){assert(h.status==InversionSwapStatus::incompatible_stable_class\
    \ && h.mismatch_target);return;}\n    ++certificates;assert(h.status==InversionSwapStatus::blocked_crossing\
    \ && h.crossing && !h.mismatch_target);\n    const auto [u,v,tu,tv]=*h.crossing;assert(u<v\
    \ && tu>tv && p.at(u)==q.at(tu) && p.at(v)==q.at(tv));\n    assert(!less(p[v],p[u]));\n\
    \    auto occurrence=[&](const A& x,S j){int rank=0;for(S i=0;i<j;++i){\n    \
    \        if(!less(x[j],x[i]) && !less(x[i],x[j]))++rank;\n        }return rank;};\n\
    \    assert(occurrence(p,u)==occurrence(q,tu) && occurrence(p,v)==occurrence(q,tv));\n\
    }\nint main(){\n    auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};\n\
    \    auto all=[&](auto less){\n        for(int n=0;n<=5;++n){const auto states=words(n,{-1,1,2});\n\
    \            for(const A& p:states){auto d=bfs(p,less);for(const A& q:states)check(p,q,less,d.contains(q)?d.at(q):-1);}}\n\
    \    };\n    all(std::less<>{});all(std::greater<>{});all(abs_less);\n    std::mt19937\
    \ gen(131077);\n    for(int t=0;t<650;++t){A p(5+gen()%4);for(auto& x:p)x=int(gen()%7)-3;\n\
    \        auto run=[&](auto less){auto d=bfs(p,less);int m=30;\n            for(const\
    \ auto& [q,v]:d){check(p,q,less,v);if(!--m)break;}\n            auto q=p;std::shuffle(q.begin(),q.end(),gen);check(p,q,less,d.contains(q)?d.at(q):-1);};\n\
    \        if(t%2)run(abs_less);else run(std::less<>{});\n    }\n    auto bad=inversion_only_adjacent_swaps(A{1,2,3,1},A{1,1,3,2});assert(bad.crossing);\n\
    \    assert(inversion_only_adjacent_swaps(A{1},A{}).status==InversionSwapStatus::different_length);\n\
    \    assert(inversion_only_adjacent_swaps(A{-1,1,2},A{1,-1,2},abs_less).mismatch_target==0);\n\
    \    assert(inversion_only_adjacent_swaps(A{2,-1,1},A{-1,1,2},abs_less).plan->count()==2);\n\
    \    constexpr int n=200000;A p(n),q(n);std::iota(q.begin(),q.end(),0);\n    std::reverse_copy(q.begin(),q.end(),p.begin());auto\
    \ h=inversion_only_adjacent_swaps(p,q);\n    assert(h.plan && h.plan->count()==std::uint64_t(n)*(n-1)/2\
    \ && h.plan->runs().size()==n-1);\n    auto z=inversion_only_adjacent_swaps(q,p);assert(z.crossing);\n\
    \    std::cout<<checks<<\" independent directed BFS pairs, \"<<replays<<\" shortest\
    \ legal replays, \"\n             <<certificates<<\" independently checked crossing\
    \ certificates\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/InversionOnlyAdjacentSwaps.hpp
  - daily/algorithm/FixedStrideSwapPlan.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_inversion_only_adjacent_swaps.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_inversion_only_adjacent_swaps.cpp
layout: document
redirect_from:
- /library/tests/daily_inversion_only_adjacent_swaps.cpp
- /library/tests/daily_inversion_only_adjacent_swaps.cpp.html
title: tests/daily_inversion_only_adjacent_swaps.cpp
---
