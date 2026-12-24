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
  - icon: ':warning:'
    path: daily/string/PalindromeAdjacentSwaps.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u306B\u3088\u308B\u56DE\u6587\u306E\u6700\u5C0F\
      \u69CB\u7BC9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#line 8 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <limits>\n#line 10 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#line 16 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n\n\
    namespace eez::daily {\n\nstruct PalindromeAdjacentSwaps {\n    std::uint64_t\
    \ swaps;\n    std::vector<std::size_t> source_indices;\n};\n\nnamespace palindrome_swaps_detail\
    \ {\ntemplate<class Get>\nstd::optional<PalindromeAdjacentSwaps> solve(std::size_t\
    \ n,Get get) {\n    using U=std::uint64_t;\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if (n>1) {\n        const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n        if (a>std::numeric_limits<U>::max()/b)\n\
    \            throw std::length_error(\"possible adjacent swap count exceeds uint64\"\
    );\n    }\n    std::vector<std::size_t> mate(n),ids(n);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto a,auto b) {\n        const auto\
    \ x=get(a),y=get(b);\n        return x==y?a<b:x<y;\n    });\n    bool has_center=false;\n\
    \    for (std::size_t l=0;l<n;) {\n        auto r=l+1;\n        while (r<n &&\
    \ get(ids[l])==get(ids[r])) ++r;\n        if ((r-l)%2) {\n            if (has_center)\
    \ return std::nullopt;\n            has_center=true;\n        }\n        for (auto\
    \ k=l;k<r;++k) mate[ids[k]]=ids[r-1-(k-l)];\n        l=r;\n    }\n    std::size_t\
    \ left=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (i<mate[i]) {\n   \
    \         ids[left]=i;\n            ids[n-1-left]=mate[i];\n            ++left;\n\
    \        } else if (i==mate[i]) ids[n/2]=i;\n    }\n    return PalindromeAdjacentSwaps{inversion_count(ids),std::move(ids)};\n\
    }\n} // namespace palindrome_swaps_detail\n\ninline std::optional<PalindromeAdjacentSwaps>\
    \ palindrome_adjacent_swaps(std::string_view s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t\
    \ i) {\n        return static_cast<unsigned char>(s[i]);\n    });\n}\ntemplate<std::integral\
    \ T,std::size_t E>\nstd::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::span<T,E>\
    \ s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i)\
    \ { return s[i]; });\n}\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #line 4 \"daily/string/AdjacentSwapStringDistance.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/string/AdjacentSwapStringDistance.hpp\"\n#include <map>\n#line 14\
    \ \"daily/string/AdjacentSwapStringDistance.hpp\"\n#include <type_traits>\n#line\
    \ 17 \"daily/string/AdjacentSwapStringDistance.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct AdjacentSwapStringDistance {\n    std::uint64_t swaps;\n    // For each\
    \ target position, the matched original source index.\n    std::vector<std::size_t>\
    \ source_indices;\n};\n\nnamespace adjacent_swap_string_detail {\nstruct Positions\
    \ { std::vector<std::size_t> indices; std::size_t used = 0; };\n\ntemplate<class\
    \ Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t n, Lookup\
    \ lookup) {\n    using U = std::uint64_t;\n    constexpr auto max = std::numeric_limits<U>::max();\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits <= 64);\n    if (n\
    \ > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2 ? (n - 1) / 2 : n -\
    \ 1;\n        if (a > max / b) throw std::length_error(\"possible adjacent swap\
    \ count exceeds uint64_t\");\n    }\n    std::vector<std::size_t> order;\n   \
    \ order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        auto*\
    \ p = lookup(i);\n        if (!p || p->used == p->indices.size()) return std::nullopt;\n\
    \        order.push_back(p->indices[p->used++]);\n    }\n    return AdjacentSwapStringDistance{inversion_count(order),\
    \ std::move(order)};\n}\n} // namespace adjacent_swap_string_detail\n\ninline\
    \ std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::string_view\
    \ from,\n                                                                    \
    \     std::string_view to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::array<adjacent_swap_string_detail::Positions, 256> positions;\n    for\
    \ (std::size_t i = 0; i < from.size(); ++i)\n        positions[static_cast<unsigned\
    \ char>(from[i])].indices.push_back(i);\n    return adjacent_swap_string_detail::solve(from.size(),\
    \ [&](std::size_t i) {\n        return &positions[static_cast<unsigned char>(to[i])];\n\
    \    });\n}\n\ntemplate<std::integral A, std::integral B, std::size_t E, std::size_t\
    \ F>\n    requires std::same_as<std::remove_cv_t<A>, std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::span<A, E> from,\n                             \
    \                                     std::span<B, F> to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions>\
    \ positions;\n    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 15 \"\
    daily/algorithm/FixedStrideSwapPlan.hpp\"\n\nnamespace eez::daily {\n\n// A move\
    \ exchanges i and i+stride. Nonzero blocked[i] closes that edge.\n// A run (from,to)\
    \ bubbles the element at from left to to inside one chain.\nclass FixedStrideSwapPlan\
    \ {\npublic:\n    struct Run { std::size_t from, to; };\n    std::uint64_t count()\
    \ const { return count_; }\n    std::size_t stride() const { return stride_; }\n\
    \    const std::vector<Run>& runs() const { return runs_; }\n    template<class\
    \ Emit> void for_each_swap(Emit emit) const {\n        for (const auto [from,to]\
    \ : runs_)\n            for (std::size_t i=from; i>to; i-=stride_) emit(i-stride_,i);\n\
    \    }\n    template<class Seq> requires std::integral<typename Seq::value_type>\n\
    \    static std::optional<FixedStrideSwapPlan> build(const Seq& p, const Seq&\
    \ q, std::size_t k,\n                                                    std::span<const\
    \ unsigned char> blocked = {}) {\n        if (p.size() != q.size()) return std::nullopt;\n\
    \        const std::size_t n = p.size(), possible = k && k<n ? n-k : 0;\n    \
    \    if (!blocked.empty() && blocked.size()!=possible)\n            throw std::invalid_argument(\"\
    stride-swap mask length\");\n        FixedStrideSwapPlan ans; ans.stride_ = k;\n\
    \        if (!possible) {\n            for (std::size_t i=0; i<n; ++i) if (p[i]!=q[i])\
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
    \ eez::daily\n#line 3 \"tests/daily_palindrome_swap_composition.cpp\"\n#include\
    \ <cassert>\n#line 5 \"tests/daily_palindrome_swap_composition.cpp\"\n#include\
    \ <iostream>\n#line 8 \"tests/daily_palindrome_swap_composition.cpp\"\n#include\
    \ <string>\n#line 10 \"tests/daily_palindrome_swap_composition.cpp\"\n#include\
    \ <queue>\nusing namespace eez::daily;\nusing S=std::size_t;\nint main(){\n  \
    \  std::uint64_t pairs=0,ok=0,swaps=0;std::array<long long,4> values{std::numeric_limits<long\
    \ long>::min(),12345678901234567LL,0,std::numeric_limits<long long>::max()};\n\
    \    for(auto [c,nmax]:std::array<std::pair<int,int>,3>{std::pair{2,11},std::pair{3,8},std::pair{4,7}}){\n\
    \        for(int n=0,count=1;n<=nmax;n++,count*=c){\n            std::vector<std::vector<int>>\
    \ words(S(count),std::vector<int>(S(n),0));\n            std::queue<int>b;std::vector<int>d(S(count),-1);\n\
    \            for(int i=0;i<count;i++){\n                auto& w=words[S(i)];int\
    \ v=i;for(auto& x:w){x=v%c;v/=c;}\n                if(std::equal(w.begin(),w.end(),w.rbegin())){b.push(i);d[S(i)]=0;}\n\
    \            }\n            // All palindrome goals seed one undirected BFS, so\
    \ unreachable multiplicities need no bespoke logic.\n            while(!b.empty()){\n\
    \                auto i=b.front();b.pop();auto& w=words[S(i)];int pow=1;\n   \
    \             for(int k=1;k<n;k++,pow*=c){\n                    int z=i+(w[S(k-1)]-w[S(k)])*(c-1)*pow;\n\
    \                    if(d[S(z)]<0){d[S(z)]=d[S(i)]+1;b.push(z);}\n           \
    \     }\n            }\n            for(int s=0;s<count;s++){\n              \
    \  ++pairs;std::vector<long long> a;for(int x:words[S(s)])a.push_back(values[S(x)]);\n\
    \                auto p=palindrome_adjacent_swaps(std::span(a));assert(bool(p)==(d[S(s)]>=0));if(!p)continue;\n\
    \                ++ok;assert(p->swaps==std::uint64_t(d[S(s)]));\n            \
    \    std::vector<S> ids(a.size());std::iota(ids.begin(),ids.end(),S{0});\n   \
    \             auto h=FixedStrideSwapPlan::build(ids,p->source_indices,1);\n  \
    \              assert(h && h->count()==p->swaps && h->runs().size()<=a.size());\n\
    \                h->for_each_swap([&](S i,S j){assert(j==i+1&&j<a.size());std::swap(a[i],a[j]);std::swap(ids[i],ids[j]);++swaps;});\n\
    \                assert(std::equal(a.begin(),a.end(),a.rbegin())&&ids==p->source_indices);\n\
    \            }\n        }\n    }\n    // The existing palindrome helper accepts\
    \ ordered integer labels. General comparable values\n    // need only equality-preserving\
    \ coordinate compression; physical-ID replay still uses raw values.\n    const\
    \ std::vector<std::string> tokens{\"warm\",\"cool\",\"warm\",\"mild\",\"mild\"\
    };\n    std::vector<std::string> keys=tokens;std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    std::vector<S> compressed;for(const auto& t:tokens)compressed.push_back(S(std::lower_bound(keys.begin(),keys.end(),t)-keys.begin()));\n\
    \    auto cp=palindrome_adjacent_swaps(std::span(compressed));assert(cp);\n  \
    \  auto re=tokens;std::vector<S> ii(tokens.size());std::iota(ii.begin(),ii.end(),S{0});\n\
    \    auto cm=FixedStrideSwapPlan::build(ii,cp->source_indices,1);assert(cm &&\
    \ cm->count()==cp->swaps);cm->for_each_swap([&](S i,S j){std::swap(re[i],re[j]);});assert(std::equal(re.begin(),re.end(),re.rbegin()));\n\
    \    for(const std::string s:{\"aabb\",\"letelt\"})assert(palindrome_adjacent_swaps(s)->swaps==2);\n\
    \    const std::string big=std::string(200000,'a')+std::string(200000,'b');auto\
    \ z=palindrome_adjacent_swaps(big);\n    assert(z && z->swaps==20000000000ULL);std::vector<S>\
    \ ids(big.size());std::iota(ids.begin(),ids.end(),S{0});\n    auto compact=FixedStrideSwapPlan::build(ids,z->source_indices,1);assert(compact\
    \ && compact->count()==z->swaps);\n    std::cout<<pairs<<\" words vs multi-goal\
    \ BFS, \"<<ok<<\" compact plans replayed using \"<<swaps<<\" physical adjacent\
    \ swaps, large \"<<compact->runs().size()<<\" runs for \"<<compact->count()<<\"\
    \ swaps; labels & official samples passed\\n\";\n}\n"
  code: "#include \"daily/string/PalindromeAdjacentSwaps.hpp\"\n#include \"daily/algorithm/FixedStrideSwapPlan.hpp\"\
    \n#include <cassert>\n#include <array>\n#include <iostream>\n#include <limits>\n\
    #include <numeric>\n#include <string>\n#include <vector>\n#include <queue>\nusing\
    \ namespace eez::daily;\nusing S=std::size_t;\nint main(){\n    std::uint64_t\
    \ pairs=0,ok=0,swaps=0;std::array<long long,4> values{std::numeric_limits<long\
    \ long>::min(),12345678901234567LL,0,std::numeric_limits<long long>::max()};\n\
    \    for(auto [c,nmax]:std::array<std::pair<int,int>,3>{std::pair{2,11},std::pair{3,8},std::pair{4,7}}){\n\
    \        for(int n=0,count=1;n<=nmax;n++,count*=c){\n            std::vector<std::vector<int>>\
    \ words(S(count),std::vector<int>(S(n),0));\n            std::queue<int>b;std::vector<int>d(S(count),-1);\n\
    \            for(int i=0;i<count;i++){\n                auto& w=words[S(i)];int\
    \ v=i;for(auto& x:w){x=v%c;v/=c;}\n                if(std::equal(w.begin(),w.end(),w.rbegin())){b.push(i);d[S(i)]=0;}\n\
    \            }\n            // All palindrome goals seed one undirected BFS, so\
    \ unreachable multiplicities need no bespoke logic.\n            while(!b.empty()){\n\
    \                auto i=b.front();b.pop();auto& w=words[S(i)];int pow=1;\n   \
    \             for(int k=1;k<n;k++,pow*=c){\n                    int z=i+(w[S(k-1)]-w[S(k)])*(c-1)*pow;\n\
    \                    if(d[S(z)]<0){d[S(z)]=d[S(i)]+1;b.push(z);}\n           \
    \     }\n            }\n            for(int s=0;s<count;s++){\n              \
    \  ++pairs;std::vector<long long> a;for(int x:words[S(s)])a.push_back(values[S(x)]);\n\
    \                auto p=palindrome_adjacent_swaps(std::span(a));assert(bool(p)==(d[S(s)]>=0));if(!p)continue;\n\
    \                ++ok;assert(p->swaps==std::uint64_t(d[S(s)]));\n            \
    \    std::vector<S> ids(a.size());std::iota(ids.begin(),ids.end(),S{0});\n   \
    \             auto h=FixedStrideSwapPlan::build(ids,p->source_indices,1);\n  \
    \              assert(h && h->count()==p->swaps && h->runs().size()<=a.size());\n\
    \                h->for_each_swap([&](S i,S j){assert(j==i+1&&j<a.size());std::swap(a[i],a[j]);std::swap(ids[i],ids[j]);++swaps;});\n\
    \                assert(std::equal(a.begin(),a.end(),a.rbegin())&&ids==p->source_indices);\n\
    \            }\n        }\n    }\n    // The existing palindrome helper accepts\
    \ ordered integer labels. General comparable values\n    // need only equality-preserving\
    \ coordinate compression; physical-ID replay still uses raw values.\n    const\
    \ std::vector<std::string> tokens{\"warm\",\"cool\",\"warm\",\"mild\",\"mild\"\
    };\n    std::vector<std::string> keys=tokens;std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    std::vector<S> compressed;for(const auto& t:tokens)compressed.push_back(S(std::lower_bound(keys.begin(),keys.end(),t)-keys.begin()));\n\
    \    auto cp=palindrome_adjacent_swaps(std::span(compressed));assert(cp);\n  \
    \  auto re=tokens;std::vector<S> ii(tokens.size());std::iota(ii.begin(),ii.end(),S{0});\n\
    \    auto cm=FixedStrideSwapPlan::build(ii,cp->source_indices,1);assert(cm &&\
    \ cm->count()==cp->swaps);cm->for_each_swap([&](S i,S j){std::swap(re[i],re[j]);});assert(std::equal(re.begin(),re.end(),re.rbegin()));\n\
    \    for(const std::string s:{\"aabb\",\"letelt\"})assert(palindrome_adjacent_swaps(s)->swaps==2);\n\
    \    const std::string big=std::string(200000,'a')+std::string(200000,'b');auto\
    \ z=palindrome_adjacent_swaps(big);\n    assert(z && z->swaps==20000000000ULL);std::vector<S>\
    \ ids(big.size());std::iota(ids.begin(),ids.end(),S{0});\n    auto compact=FixedStrideSwapPlan::build(ids,z->source_indices,1);assert(compact\
    \ && compact->count()==z->swaps);\n    std::cout<<pairs<<\" words vs multi-goal\
    \ BFS, \"<<ok<<\" compact plans replayed using \"<<swaps<<\" physical adjacent\
    \ swaps, large \"<<compact->runs().size()<<\" runs for \"<<compact->count()<<\"\
    \ swaps; labels & official samples passed\\n\";\n}\n"
  dependsOn:
  - daily/string/PalindromeAdjacentSwaps.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/algorithm/FixedStrideSwapPlan.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/AdjacentSwapStringDistance.hpp
  isVerificationFile: false
  path: tests/daily_palindrome_swap_composition.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_palindrome_swap_composition.cpp
layout: document
redirect_from:
- /library/tests/daily_palindrome_swap_composition.cpp
- /library/tests/daily_palindrome_swap_composition.cpp.html
title: tests/daily_palindrome_swap_composition.cpp
---
