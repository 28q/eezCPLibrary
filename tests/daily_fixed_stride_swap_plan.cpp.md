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
  bundledCode: "#line 2 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html\n\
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
    \ eez::daily\n#line 3 \"tests/daily_fixed_stride_swap_plan.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/daily_fixed_stride_swap_plan.cpp\"\n#include <iostream>\n#line\
    \ 9 \"tests/daily_fixed_stride_swap_plan.cpp\"\n#include <queue>\n#include <random>\n\
    #include <string>\n#line 13 \"tests/daily_fixed_stride_swap_plan.cpp\"\n\nusing\
    \ eez::daily::FixedStrideSwapPlan;\nusing A=std::vector<int>;\nusing Mask=std::vector<unsigned\
    \ char>;\nstatic std::size_t checks=0;\nstatic std::vector<A> words(int n,int\
    \ alphabet) {\n    std::vector<A> w(1);\n    for (int i=0;i<n;++i) {\n       \
    \ std::vector<A> next;\n        for(auto p:w) for(int a=0;a<alphabet;++a) {p.push_back(a);\
    \ next.push_back(p); p.pop_back();}\n        w=std::move(next);\n    }\n    return\
    \ w;\n}\nstatic std::map<A,int> bfs(const A& p,std::size_t k,const Mask& blocked)\
    \ {\n    std::map<A,int> d{{p,0}}; std::queue<A> que; que.push(p);\n    while(!que.empty())\
    \ {\n        A x=que.front();que.pop(); int t=d.at(x);\n        for(std::size_t\
    \ i=0;i<x.size();++i) if(k && k<x.size()-i && (blocked.empty() || !blocked[i]))\
    \ {\n            std::swap(x[i],x[i+k]); if(d.emplace(x,t+1).second) que.push(x);\n\
    \            std::swap(x[i],x[i+k]);\n        }\n    }\n    return d;\n}\nstatic\
    \ void check(A p,const A& q,std::size_t k,const Mask& blocked,int d) {\n    ++checks;\n\
    \    auto result=FixedStrideSwapPlan::build(p,q,k,blocked);\n    assert(bool(result)==(d>=0));\
    \ if(!result)return;\n    assert(result->count()==std::uint64_t(d) && result->stride()==k\
    \ && result->runs().size()<=p.size());\n    std::uint64_t compact=0;\n    for(auto\
    \ [from,to]:result->runs()) {\n        assert(k && from>to && from<p.size() &&\
    \ (from-to)%k==0); compact+=(from-to)/k;\n    }\n    assert(compact==result->count());\
    \ std::uint64_t count=0;\n    result->for_each_swap([&](std::size_t a,std::size_t\
    \ b) {\n        assert(b<p.size() && a<b && b-a==k && (blocked.empty() || !blocked.at(a)));\n\
    \        std::swap(p.at(a),p.at(b)); ++count;\n    });\n    assert(p==q && count==result->count());\n\
    }\nint main(){\n    for(int n=0;n<=5;++n) {\n        auto w=words(n,n<=4?3:2);\n\
    \        for(int k=0;k<=n+1;++k) {\n            int e=(k && k<n)?n-k:0;\n    \
    \        for(int bits=0;bits<(1<<e);++bits) {\n                Mask m(e); for(int\
    \ i=0;i<e;++i)m[i]=((bits>>i)&1)?255:0;\n                for(const auto& p:w)\
    \ {\n                    auto d=bfs(p,k,m);\n                    for(const auto&\
    \ q:w) check(p,q,k,m,d.contains(q)?d.at(q):-1);\n                }\n         \
    \   }\n        }\n    }\n    std::mt19937 gen(824820);\n    for(int t=0;t<600;++t){\n\
    \        int n=5+gen()%5,k=1+gen()%n; A p(n);\n        for(auto& x:p)x=int(gen()%4)-2;\n\
    \        Mask m(n-k);\n        if(t%2==0)m.clear(); else for(auto& x:m) x=(gen()%5==0);\n\
    \        auto d=bfs(p,k,m);\n        int budget=30;\n        for(const auto& [q,v]:d)\
    \ {check(p,q,k,m,v); if(!--budget)break;}\n        auto q=p; std::shuffle(q.begin(),q.end(),gen);\n\
    \        check(p,q,k,m,d.contains(q)?d.at(q):-1);\n    }\n    std::size_t big=std::numeric_limits<std::size_t>::max();\n\
    \    check({1,2},{1,2},big,{},0);check({1,2},{2,1},big,{},-1);\n    check({1},{},1,{},-1);\n\
    \    bool thrown=false;\n    try{(void)FixedStrideSwapPlan::build(A{1,2},A{1,2},1,Mask(2));}\n\
    \    catch(const std::invalid_argument&){thrown=true;} assert(thrown);\n    std::vector<bool>\
    \ p1{true,false,false},q1{false,false,true};\n    assert(FixedStrideSwapPlan::build(p1,q1,2)->count()==1);\n\
    \    std::string p2=\"abcb\",q2=\"cbab\";\n    assert(FixedStrideSwapPlan::build(p2,q2,2)->count()==1);\n\
    \    std::vector<std::uint64_t> wide{0,UINT64_MAX,UINT64_MAX-1};\n    auto rev=wide;\
    \ std::reverse(rev.begin(),rev.end());\n    assert(FixedStrideSwapPlan::build(wide,rev,1)->count()==3);\n\
    \    constexpr int L=100000; A p(2*L),q(2*L); std::iota(p.begin(),p.end(),0);\n\
    \    for(int i=0;i<L;++i) for(int r=0;r<2;++r)q[2*i+r]=p[2*(L-1-i)+r];\n    auto\
    \ large=FixedStrideSwapPlan::build(p,q,2);\n    assert(large && large->count()==std::uint64_t(L)*(L-1)\
    \ && large->runs().size()==2*(L-1));\n    std::cout<<\"BFS cases \"<<checks<<\"\
    , large plan \"<<large->runs().size()<<\" runs / \"<<large->count()<<\" swaps\\\
    n\";\n}\n"
  code: "#include \"../daily/algorithm/FixedStrideSwapPlan.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <string>\n#include <vector>\n\nusing eez::daily::FixedStrideSwapPlan;\nusing\
    \ A=std::vector<int>;\nusing Mask=std::vector<unsigned char>;\nstatic std::size_t\
    \ checks=0;\nstatic std::vector<A> words(int n,int alphabet) {\n    std::vector<A>\
    \ w(1);\n    for (int i=0;i<n;++i) {\n        std::vector<A> next;\n        for(auto\
    \ p:w) for(int a=0;a<alphabet;++a) {p.push_back(a); next.push_back(p); p.pop_back();}\n\
    \        w=std::move(next);\n    }\n    return w;\n}\nstatic std::map<A,int> bfs(const\
    \ A& p,std::size_t k,const Mask& blocked) {\n    std::map<A,int> d{{p,0}}; std::queue<A>\
    \ que; que.push(p);\n    while(!que.empty()) {\n        A x=que.front();que.pop();\
    \ int t=d.at(x);\n        for(std::size_t i=0;i<x.size();++i) if(k && k<x.size()-i\
    \ && (blocked.empty() || !blocked[i])) {\n            std::swap(x[i],x[i+k]);\
    \ if(d.emplace(x,t+1).second) que.push(x);\n            std::swap(x[i],x[i+k]);\n\
    \        }\n    }\n    return d;\n}\nstatic void check(A p,const A& q,std::size_t\
    \ k,const Mask& blocked,int d) {\n    ++checks;\n    auto result=FixedStrideSwapPlan::build(p,q,k,blocked);\n\
    \    assert(bool(result)==(d>=0)); if(!result)return;\n    assert(result->count()==std::uint64_t(d)\
    \ && result->stride()==k && result->runs().size()<=p.size());\n    std::uint64_t\
    \ compact=0;\n    for(auto [from,to]:result->runs()) {\n        assert(k && from>to\
    \ && from<p.size() && (from-to)%k==0); compact+=(from-to)/k;\n    }\n    assert(compact==result->count());\
    \ std::uint64_t count=0;\n    result->for_each_swap([&](std::size_t a,std::size_t\
    \ b) {\n        assert(b<p.size() && a<b && b-a==k && (blocked.empty() || !blocked.at(a)));\n\
    \        std::swap(p.at(a),p.at(b)); ++count;\n    });\n    assert(p==q && count==result->count());\n\
    }\nint main(){\n    for(int n=0;n<=5;++n) {\n        auto w=words(n,n<=4?3:2);\n\
    \        for(int k=0;k<=n+1;++k) {\n            int e=(k && k<n)?n-k:0;\n    \
    \        for(int bits=0;bits<(1<<e);++bits) {\n                Mask m(e); for(int\
    \ i=0;i<e;++i)m[i]=((bits>>i)&1)?255:0;\n                for(const auto& p:w)\
    \ {\n                    auto d=bfs(p,k,m);\n                    for(const auto&\
    \ q:w) check(p,q,k,m,d.contains(q)?d.at(q):-1);\n                }\n         \
    \   }\n        }\n    }\n    std::mt19937 gen(824820);\n    for(int t=0;t<600;++t){\n\
    \        int n=5+gen()%5,k=1+gen()%n; A p(n);\n        for(auto& x:p)x=int(gen()%4)-2;\n\
    \        Mask m(n-k);\n        if(t%2==0)m.clear(); else for(auto& x:m) x=(gen()%5==0);\n\
    \        auto d=bfs(p,k,m);\n        int budget=30;\n        for(const auto& [q,v]:d)\
    \ {check(p,q,k,m,v); if(!--budget)break;}\n        auto q=p; std::shuffle(q.begin(),q.end(),gen);\n\
    \        check(p,q,k,m,d.contains(q)?d.at(q):-1);\n    }\n    std::size_t big=std::numeric_limits<std::size_t>::max();\n\
    \    check({1,2},{1,2},big,{},0);check({1,2},{2,1},big,{},-1);\n    check({1},{},1,{},-1);\n\
    \    bool thrown=false;\n    try{(void)FixedStrideSwapPlan::build(A{1,2},A{1,2},1,Mask(2));}\n\
    \    catch(const std::invalid_argument&){thrown=true;} assert(thrown);\n    std::vector<bool>\
    \ p1{true,false,false},q1{false,false,true};\n    assert(FixedStrideSwapPlan::build(p1,q1,2)->count()==1);\n\
    \    std::string p2=\"abcb\",q2=\"cbab\";\n    assert(FixedStrideSwapPlan::build(p2,q2,2)->count()==1);\n\
    \    std::vector<std::uint64_t> wide{0,UINT64_MAX,UINT64_MAX-1};\n    auto rev=wide;\
    \ std::reverse(rev.begin(),rev.end());\n    assert(FixedStrideSwapPlan::build(wide,rev,1)->count()==3);\n\
    \    constexpr int L=100000; A p(2*L),q(2*L); std::iota(p.begin(),p.end(),0);\n\
    \    for(int i=0;i<L;++i) for(int r=0;r<2;++r)q[2*i+r]=p[2*(L-1-i)+r];\n    auto\
    \ large=FixedStrideSwapPlan::build(p,q,2);\n    assert(large && large->count()==std::uint64_t(L)*(L-1)\
    \ && large->runs().size()==2*(L-1));\n    std::cout<<\"BFS cases \"<<checks<<\"\
    , large plan \"<<large->runs().size()<<\" runs / \"<<large->count()<<\" swaps\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/FixedStrideSwapPlan.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_fixed_stride_swap_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:41:15+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fixed_stride_swap_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_fixed_stride_swap_plan.cpp
- /library/tests/daily_fixed_stride_swap_plan.cpp.html
title: tests/daily_fixed_stride_swap_plan.cpp
---
