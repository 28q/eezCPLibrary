---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/dp/GridIndependentSets.hpp
    title: "\u96A3\u63A5\u3057\u306A\u3044\u30B0\u30EA\u30C3\u30C9\u30BB\u30EB\u306E\
      \u9078\u3073\u65B9\u306E\u6570"
  - icon: ':warning:'
    path: daily/dp/MinSumOfSegmentMaxima.hpp
    title: "\u5404\u30D6\u30ED\u30C3\u30AF\u306E\u6700\u5927\u5024\u306E\u548C\u304C\
      \u6700\u5C0F\u3068\u306A\u308B\u533A\u9593\u5206\u5272"
  - icon: ':warning:'
    path: daily/optimization/IdenticalMachineMakespan.hpp
    title: "\u540C\u4E00\u6A5F\u68B0\u3078\u306E\u4ED5\u4E8B\u5272\u5F53\u306E\u6700\
      \u77ED\u5B8C\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/optimization/ParallelUnitJobSchedule.hpp
    title: "\u540C\u4E00\u306E\u4E26\u5217\u6A5F\u68B0\u3067\u7DE0\u5207\u5185\u306B\
      \u3067\u304D\u308B\u5358\u4F4D\u9577\u30B8\u30E7\u30D6\u306E\u6700\u5927\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/GridIndependentSets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/GridIndependentSets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// True cells may be selected. Counts all sets without\
    \ an orthogonal adjacency.\ntemplate<class Count>\nCount grid_independent_sets(const\
    \ std::vector<std::vector<bool>>& permitted,Count one) {\n    const auto h=permitted.size(),w=h?permitted.front().size():0;\n\
    \    for (const auto& row:permitted) if (row.size()!=w) throw std::invalid_argument(\"\
    ragged independent-set grid\");\n    if (!h || !w) return one;\n    const auto\
    \ width=std::min(h,w),height=std::max(h,w);\n    if (width>20) throw std::length_error(\"\
    independent-set grid is too wide\");\n    const auto size=std::size_t{1}<<width;\n\
    \    std::vector<Count> dp(size),z(size);\n    dp[0]=one;\n    std::vector<std::size_t>\
    \ row_masks;\n    for (std::size_t s=0;s<size;++s) if (!(s&(s<<1))) row_masks.push_back(s);\n\
    \    for (std::size_t i=0;i<height;++i) {\n        std::size_t allowed=0;\n  \
    \      for (std::size_t j=0;j<width;++j)\n            if (h>=w?permitted[i][j]:permitted[j][i])\
    \ allowed|=std::size_t{1}<<j;\n        z=dp;\n        for (std::size_t bit=1;bit<size;bit<<=1)\n\
    \            for (std::size_t s=0;s<size;++s)\n                if (s&bit) z[s]+=z[s^bit];\n\
    \        for (auto s:row_masks) dp[s]=((s&allowed)==s)?z[(size-1)^s]:Count{};\n\
    \    }\n    Count ans{};\n    for (auto s:row_masks) ans+=dp[s];\n    return ans;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/MinSumOfSegmentMaxima.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/SegmentTree.hpp\"\n#include <limits>\n\
    #line 7 \"daily/data-structure/SegmentTree.hpp\"\n#include <utility>\n#line 9\
    \ \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ segment_tree_detail {\ninline std::size_t leaves(std::size_t n) {\n    constexpr\
    \ auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max() / 2);\n\
    \    if (n > limit) throw std::length_error(\"segment tree size\");\n    return\
    \ std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S, class Op>\n\
    class SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\n    void pull(I\
    \ k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"segment\
    \ tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op op)\n\
    \        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// compose(newer, older) applies\
    \ older first, then newer.\ntemplate<class S, class F, class Op, class Mapping,\
    \ class Compose>\nclass LazySegmentTree {\n    using I = std::size_t;\n    I n_,\
    \ base_;\n    S identity_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<S>\
    \ tree_;\n    std::vector<std::optional<F>> lazy_;\n\n    void pull(I k) { tree_[k]\
    \ = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void cover(I k, const F& f) {\n\
    \        tree_[k] = map_(f, tree_[k]);\n        if (k < base_) {\n           \
    \ if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n            else lazy_[k]\
    \ = f;\n        }\n    }\n    void push(I k) {\n        if (!lazy_[k]) return;\n\
    \        cover(2 * k, *lazy_[k]);\n        cover(2 * k + 1, *lazy_[k]);\n    \
    \    lazy_[k].reset();\n    }\n    void check(I l, I r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"lazy segment tree range\");\n    }\n\
    \    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b\
    \ <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n    \
    \    push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a, m,\
    \ l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n        pull(k);\n    }\n\
    \    S query(I k, I a, I b, I l, I r) {\n        if (r <= a || b <= l) return\
    \ identity_;\n        if (l <= a && b <= r) return tree_[k];\n        push(k);\n\
    \        const I m = a + (b - a) / 2;\n        S left = query(2 * k, a, m, l,\
    \ r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n    }\n    I leaf(I\
    \ i) {\n        for (I k = 1, a = 0, b = base_; k < base_;) {\n            push(k);\n\
    \            const I m = a + (b - a) / 2;\n            if (i < m) { k *= 2; b\
    \ = m; }\n            else { k = 2 * k + 1; a = m; }\n        }\n        return\
    \ base_ + i;\n    }\n    template<bool Forward, class Pred>\n    std::optional<I>\
    \ search(I k, I a, I b, I cut, S& acc, const Pred& ok) {\n        if constexpr\
    \ (Forward) { if (b <= cut || a >= n_) return std::nullopt; }\n        else {\
    \ if (a >= cut) return std::nullopt; }\n        if ((Forward && cut <= a && b\
    \ <= n_) || (!Forward && b <= cut)) {\n            S next = Forward ? op_(acc,\
    \ tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc = std::move(next);\
    \ return std::nullopt; }\n            if (b - a == 1) return Forward ? a : b;\n\
    \        }\n        push(k);\n        const I m = a + (b - a) / 2;\n        if\
    \ constexpr (Forward) {\n            if (auto z = search<true>(2 * k, a, m, cut,\
    \ acc, ok)) return z;\n            return search<true>(2 * k + 1, m, b, cut, acc,\
    \ ok);\n        } else {\n            if (auto z = search<false>(2 * k + 1, m,\
    \ b, cut, acc, ok)) return z;\n            return search<false>(2 * k, a, m, cut,\
    \ acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I n, S identity,\
    \ Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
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
    }\n\n} // namespace eez::daily\n#line 6 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct SegmentMaximaPartition {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ cuts;\n};\n\ninline std::optional<SegmentMaximaPartition> min_sum_of_segment_maxima(\n\
    \    std::span<const std::int64_t> a,std::size_t groups,\n    std::size_t min_length=1,std::size_t\
    \ max_length=std::numeric_limits<std::size_t>::max()) {\n    using I=std::int64_t;\n\
    \    const auto n=a.size();\n    if (!min_length || min_length>max_length) throw\
    \ std::invalid_argument(\"segment maxima length bounds\");\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"segment maxima length\");\n    for (auto x:a)\
    \ if (x<-1'000'000'000 || x>1'000'000'000)\n        throw std::out_of_range(\"\
    segment maxima value\");\n    if (!groups) return n?std::nullopt:std::optional<SegmentMaximaPartition>{{0,{0}}};\n\
    \    if (groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    const auto op=[](const Best& x,const Best& y) -> Best {\n        if (!x)\
    \ return y;\n        if (!y) return x;\n        return std::min(*x,*y);\n    };\n\
    \    const auto map=[](I x,Best y) {\n        if (y) y->first+=x;\n        return\
    \ y;\n    };\n    const auto compose=[](I x,I y){return x+y;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> prev(groups,std::vector<std::size_t>(n+1,n));\n\
    \    old[0]=0;\n    for (std::size_t t=0;t<groups;++t) {\n        LazySegmentTree<Best,I,decltype(op),decltype(map),decltype(compose)>\
    \ tree(\n            n, std::nullopt,op,map,compose);\n        std::vector<std::pair<I,std::size_t>>\
    \ stack;\n        for (std::size_t i=0;i<n;++i) {\n            const auto x=a[i];\n\
    \            auto l=i;\n            while (!stack.empty() && stack.back().first<=x)\
    \ {\n                const auto [y,j]=stack.back();\n                stack.pop_back();\n\
    \                tree.apply(j,l,x-y);\n                l=j;\n            }\n \
    \           stack.emplace_back(x,l);\n            if (old[i]) tree.set(i,std::pair{*old[i]+x,i});\n\
    \            next[i+1]=std::nullopt;\n            const auto r=i+1;\n        \
    \    if (r<min_length) continue;\n            auto best=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if (best) {next[r]=best->first;prev[t][r]=best->second;}\n      \
    \  }\n        old.swap(next);\n        next[0]=std::nullopt;\n    }\n    if (!old[n])\
    \ return std::nullopt;\n    SegmentMaximaPartition result{*old[n],{n}};\n    for\
    \ (auto t=groups,r=n;t--;) {\n        r=prev[t][r];\n        result.cuts.push_back(r);\n\
    \    }\n    std::reverse(result.cuts.begin(),result.cuts.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/IdenticalMachineMakespan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/IdenticalMachineMakespan.hpp.html\n\
    #line 13 \"daily/optimization/IdenticalMachineMakespan.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct MachineMakespanResult {\n    std::uint64_t makespan;\n    std::vector<std::vector<std::size_t>>\
    \ jobs;\n};\n\ninline std::optional<MachineMakespanResult> identical_machine_makespan(\n\
    \    std::span<const std::uint64_t> duration,std::size_t machines) {\n    using\
    \ U=std::uint64_t;\n    const auto n=duration.size();\n    if (!n) return MachineMakespanResult{0,{}};\n\
    \    if (!machines) return std::nullopt;\n    machines=std::min(machines,n);\n\
    \    if (machines==n) {\n        MachineMakespanResult result{*std::max_element(duration.begin(),duration.end()),{}};\n\
    \        for (std::size_t i=0;i<n;++i) result.jobs.push_back({i});\n        return\
    \ result;\n    }\n    if (n>17) throw std::length_error(\"identical-machine subset\
    \ DP size\");\n    U total=0;\n    for(auto x:duration){\n        if(x>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"total task duration\");\n        total+=x;\n    }\n  \
    \  const auto size=std::size_t{1}<<n;\n    std::vector<U> load(size);\n    for\
    \ (std::size_t s=1;s<size;++s)\n        load[s]=load[s&(s-1)]+duration[std::countr_zero(s)];\n\
    \    std::vector<std::optional<U>> old(size),next(size);\n    std::vector<std::vector<std::size_t>>\
    \ choice(machines,std::vector<std::size_t>(size));\n    old[0]=0;\n    for (std::size_t\
    \ t=0;t<machines;++t) {\n        std::fill(next.begin(),next.end(),std::nullopt);\n\
    \        for (std::size_t s=1;s<size;++s) {\n            if (std::size_t(std::popcount(s))<=t)\
    \ continue;\n            const auto root=s&(std::size_t{0}-s),rest=s^root;\n \
    \           for (auto x=rest;;x=(x-1)&rest) {\n                if (old[rest^x])\
    \ {\n                    const auto cost=std::max(*old[rest^x],load[x|root]);\n\
    \                    if (!next[s] || cost<*next[s]) {next[s]=cost;choice[t][s]=x|root;}\n\
    \                }\n                if (!x) break;\n            }\n        }\n\
    \        old.swap(next);\n    }\n    MachineMakespanResult result{*old.back(),{}};\n\
    \    for (auto t=machines,s=size-1;t--;) {\n        const auto sub=choice[t][s];\n\
    \        s^=sub;\n        std::vector<std::size_t> group;\n        for (auto j=sub;j;j&=j-1)group.push_back(std::countr_zero(j));\n\
    \        result.jobs.push_back(std::move(group));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/ParallelUnitJobSchedule.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/ParallelUnitJobSchedule.hpp.html\n\
    #line 6 \"daily/optimization/ParallelUnitJobSchedule.hpp\"\n#include <functional>\n\
    #include <queue>\n#line 12 \"daily/optimization/ParallelUnitJobSchedule.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct ParallelUnitJob { std::int64_t release,deadline;\
    \ };\nstruct ScheduledUnitJob { std::size_t id,machine;std::int64_t start; };\n\
    \ninline std::vector<ScheduledUnitJob> parallel_unit_job_schedule(\n    std::span<const\
    \ ParallelUnitJob> jobs,std::size_t machines) {\n    using I=std::int64_t;\n \
    \   std::vector<std::size_t> tasks;\n    for (std::size_t i=0;i<jobs.size();++i)\
    \ {\n        if (jobs[i].release>jobs[i].deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        if (jobs[i].release<jobs[i].deadline) tasks.push_back(i);\n\
    \    }\n    if (!machines) return {};\n    std::sort(tasks.begin(),tasks.end(),[&](auto\
    \ l,auto r){return jobs[l].release<jobs[r].release;});\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> due;\n    I\
    \ now=tasks.empty()?0:jobs[tasks.front()].release;\n    std::vector<ScheduledUnitJob>\
    \ result;\n    for (std::size_t i=0;i<tasks.size() || !due.empty();) {\n     \
    \   if (due.empty()) now=std::max(now,jobs[tasks[i]].release);\n        while\
    \ (i<tasks.size() && jobs[tasks[i]].release<=now) {\n            const auto j=tasks[i++];\n\
    \            due.emplace(jobs[j].deadline,j);\n        }\n        while (!due.empty()\
    \ && due.top().first<=now) due.pop();\n        if (due.empty()) continue;\n  \
    \      for (std::size_t m=0;m<machines && !due.empty();++m) {\n            result.push_back({due.top().second,m,now});\n\
    \            due.pop();\n        }\n        ++now; // Every selected job has deadline>now.\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 7 \"tests/daily_profiles_and_bounded_partitions.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_profiles_and_bounded_partitions.cpp\"\
    \n#include <random>\n#include <set>\n#line 15 \"tests/daily_profiles_and_bounded_partitions.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 rng(72345667);\n    for (int z=0;z<1800;++z)\
    \ {\n        const unsigned n=rng()%13,k=rng()%14,L=1+rng()%14,R=L+rng()%14;\n\
    \        std::vector<I> a(n);\n        for (auto& x:a)x=I(rng()%25)-12;\n    \
    \    std::optional<I> want;\n        if (!n&&!k) want=0;\n        if (n&&k) for\
    \ (unsigned mask=0;mask<(1U<<(n-1));++mask) {\n            if (unsigned(std::popcount(mask))!=k-1)\
    \ continue;\n            I sum=0,max=std::numeric_limits<I>::min();\n        \
    \    bool valid=true;\n            unsigned start=0;\n            for(unsigned\
    \ i=0;i<n;++i) {\n                max=std::max(max,a[i]);\n                if\
    \ (i+1==n || (mask&(1U<<i))) {\n                    const auto len=i-start+1;\n\
    \                    if (len<L || R<len) {valid=false;break;}\n              \
    \      sum+=max;\n                    max=std::numeric_limits<I>::min();\n   \
    \                 start=i+1;\n                }\n            }\n            if(valid&&(!want||sum<*want))want=sum;\n\
    \        }\n        const auto got=min_sum_of_segment_maxima(a,k,L,R);\n     \
    \   assert(bool(got)==bool(want));\n        if (!got)continue;\n        assert(got->cost==want\
    \ && got->cuts.size()==k+1 && got->cuts.front()==0 && got->cuts.back()==n);\n\
    \        I cost=0;\n        for(unsigned i=0;i<k;++i) {\n            const auto\
    \ x=got->cuts[i],y=got->cuts[i+1];\n            assert(x<y && L<=y-x && y-x<=R);\n\
    \            cost+=*std::max_element(a.begin()+x,a.begin()+y);\n        }\n  \
    \      assert(cost==*want);\n    }\n    for(int z=0;z<1200;++z){\n        const\
    \ unsigned n=rng()%11,m=rng()%6;\n        std::vector<U> dur(n);\n        for(auto&\
    \ v:dur)v=rng()%20;\n        std::vector<U> load(m);\n        std::optional<U>\
    \ want;\n        const auto rec=[&](auto&& self,unsigned i,U upper)->void{\n \
    \           if(want&&upper>=*want)return;\n            if(i==n){want=upper;return;}\n\
    \            std::set<U> seen;\n            for(unsigned j=0;j<m;++j){\n     \
    \           if(!seen.insert(load[j]).second)continue;\n                load[j]+=dur[i];\n\
    \                self(self,i+1,std::max(upper,load[j]));\n                load[j]-=dur[i];\n\
    \            }\n        };\n        rec(rec,0,0);\n        const auto a=identical_machine_makespan(dur,m);\n\
    \        assert(bool(a)==bool(want));\n        if(!a)continue;\n        assert(a->makespan==want&&a->jobs.size()<=m);\n\
    \        std::vector<bool> seen(n);\n        U big=0;\n        for(auto& q:a->jobs){\n\
    \            U sum=0;\n            for(auto j:q){assert(j<n&&!seen[j]);seen[j]=true;sum+=dur[j];}\n\
    \            big=std::max(big,sum);\n        }\n        assert(big==want);\n \
    \       for(bool s:seen)assert(s);\n    }\n    for(int z=0;z<1100;++z){\n    \
    \    const unsigned h=rng()%5,w=rng()%5;\n        std::vector<std::vector<bool>>\
    \ a(h,std::vector<bool>(w));\n        for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)a[i][j]=rng()%4!=0;\n\
    \        U want=0;\n        for(unsigned b=0;b<(1U<<(h*w));++b){\n           \
    \ bool valid=true;\n            for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)if(b&(1U<<(i*w+j))){\n\
    \                if(!a[i][j] || (j+1<w && (b&(1U<<(i*w+j+1)))) ||\n          \
    \         (i+1<h && (b&(1U<<((i+1)*w+j)))))valid=false;\n            }\n     \
    \       want+=valid;\n        }\n        assert(grid_independent_sets(a,U(1))==want);\n\
    \    }\n    for(int z=0;z<1450;++z) {\n        const unsigned n=rng()%9,m=rng()%4;\n\
    \        std::vector<ParallelUnitJob> a;\n        for(unsigned i=0;i<n;++i){\n\
    \            const auto x=I(rng()%8)-4,y=I(rng()%8)-4;\n            a.push_back({std::min(x,y),std::max(x,y)});\n\
    \        }\n        std::vector<unsigned> occur(8);\n        unsigned best=0;\n\
    \        const auto rec=[&](auto&& self,unsigned i,unsigned done)->void{\n   \
    \         if(done+n-i<=best)return;\n            if(i==n){best=std::max(best,done);return;}\n\
    \            self(self,i+1,done);\n            for(I d=a[i].release;d<a[i].deadline;++d)if(occur[d+4]<m){\n\
    \                ++occur[d+4];self(self,i+1,done+1);--occur[d+4];\n          \
    \  }\n        };\n        rec(rec,0,0);\n        const auto plan=parallel_unit_job_schedule(a,m);\n\
    \        assert(plan.size()==best);\n        std::set<std::pair<I,std::size_t>>\
    \ used;\n        std::set<std::size_t> ids;\n        for(auto s:plan){\n     \
    \       assert(s.id<n && s.machine<m && ids.insert(s.id).second && used.emplace(s.start,s.machine).second);\n\
    \            assert(a[s.id].release<=s.start && s.start<a[s.id].deadline);\n \
    \       }\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const ParallelUnitJob edges[]{{lo,lo+1},{lo,lo+1},{hi-1,hi},{hi,hi}};\n \
    \   const auto plan=parallel_unit_job_schedule(edges,2);\n    assert(plan.size()==3&&plan.front().start==lo&&plan.back().start==hi-1);\n\
    \    const U wide[]{std::numeric_limits<U>::max(),std::numeric_limits<U>::max()};\n\
    \    assert(identical_machine_makespan(wide,2)->makespan==wide[0]);\n    const\
    \ std::vector<I> flat(100000,-1'000'000'000);\n    const auto large=min_sum_of_segment_maxima(flat,5,15000,25000);\n\
    \    assert(large && large->cost==-5'000'000'000LL);\n}\n"
  code: "#include \"../daily/dp/GridIndependentSets.hpp\"\n#include \"../daily/dp/MinSumOfSegmentMaxima.hpp\"\
    \n#include \"../daily/optimization/IdenticalMachineMakespan.hpp\"\n#include \"\
    ../daily/optimization/ParallelUnitJobSchedule.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <set>\n#include <utility>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\nint\
    \ main() {\n    std::mt19937 rng(72345667);\n    for (int z=0;z<1800;++z) {\n\
    \        const unsigned n=rng()%13,k=rng()%14,L=1+rng()%14,R=L+rng()%14;\n   \
    \     std::vector<I> a(n);\n        for (auto& x:a)x=I(rng()%25)-12;\n       \
    \ std::optional<I> want;\n        if (!n&&!k) want=0;\n        if (n&&k) for (unsigned\
    \ mask=0;mask<(1U<<(n-1));++mask) {\n            if (unsigned(std::popcount(mask))!=k-1)\
    \ continue;\n            I sum=0,max=std::numeric_limits<I>::min();\n        \
    \    bool valid=true;\n            unsigned start=0;\n            for(unsigned\
    \ i=0;i<n;++i) {\n                max=std::max(max,a[i]);\n                if\
    \ (i+1==n || (mask&(1U<<i))) {\n                    const auto len=i-start+1;\n\
    \                    if (len<L || R<len) {valid=false;break;}\n              \
    \      sum+=max;\n                    max=std::numeric_limits<I>::min();\n   \
    \                 start=i+1;\n                }\n            }\n            if(valid&&(!want||sum<*want))want=sum;\n\
    \        }\n        const auto got=min_sum_of_segment_maxima(a,k,L,R);\n     \
    \   assert(bool(got)==bool(want));\n        if (!got)continue;\n        assert(got->cost==want\
    \ && got->cuts.size()==k+1 && got->cuts.front()==0 && got->cuts.back()==n);\n\
    \        I cost=0;\n        for(unsigned i=0;i<k;++i) {\n            const auto\
    \ x=got->cuts[i],y=got->cuts[i+1];\n            assert(x<y && L<=y-x && y-x<=R);\n\
    \            cost+=*std::max_element(a.begin()+x,a.begin()+y);\n        }\n  \
    \      assert(cost==*want);\n    }\n    for(int z=0;z<1200;++z){\n        const\
    \ unsigned n=rng()%11,m=rng()%6;\n        std::vector<U> dur(n);\n        for(auto&\
    \ v:dur)v=rng()%20;\n        std::vector<U> load(m);\n        std::optional<U>\
    \ want;\n        const auto rec=[&](auto&& self,unsigned i,U upper)->void{\n \
    \           if(want&&upper>=*want)return;\n            if(i==n){want=upper;return;}\n\
    \            std::set<U> seen;\n            for(unsigned j=0;j<m;++j){\n     \
    \           if(!seen.insert(load[j]).second)continue;\n                load[j]+=dur[i];\n\
    \                self(self,i+1,std::max(upper,load[j]));\n                load[j]-=dur[i];\n\
    \            }\n        };\n        rec(rec,0,0);\n        const auto a=identical_machine_makespan(dur,m);\n\
    \        assert(bool(a)==bool(want));\n        if(!a)continue;\n        assert(a->makespan==want&&a->jobs.size()<=m);\n\
    \        std::vector<bool> seen(n);\n        U big=0;\n        for(auto& q:a->jobs){\n\
    \            U sum=0;\n            for(auto j:q){assert(j<n&&!seen[j]);seen[j]=true;sum+=dur[j];}\n\
    \            big=std::max(big,sum);\n        }\n        assert(big==want);\n \
    \       for(bool s:seen)assert(s);\n    }\n    for(int z=0;z<1100;++z){\n    \
    \    const unsigned h=rng()%5,w=rng()%5;\n        std::vector<std::vector<bool>>\
    \ a(h,std::vector<bool>(w));\n        for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)a[i][j]=rng()%4!=0;\n\
    \        U want=0;\n        for(unsigned b=0;b<(1U<<(h*w));++b){\n           \
    \ bool valid=true;\n            for(unsigned i=0;i<h;++i)for(unsigned j=0;j<w;++j)if(b&(1U<<(i*w+j))){\n\
    \                if(!a[i][j] || (j+1<w && (b&(1U<<(i*w+j+1)))) ||\n          \
    \         (i+1<h && (b&(1U<<((i+1)*w+j)))))valid=false;\n            }\n     \
    \       want+=valid;\n        }\n        assert(grid_independent_sets(a,U(1))==want);\n\
    \    }\n    for(int z=0;z<1450;++z) {\n        const unsigned n=rng()%9,m=rng()%4;\n\
    \        std::vector<ParallelUnitJob> a;\n        for(unsigned i=0;i<n;++i){\n\
    \            const auto x=I(rng()%8)-4,y=I(rng()%8)-4;\n            a.push_back({std::min(x,y),std::max(x,y)});\n\
    \        }\n        std::vector<unsigned> occur(8);\n        unsigned best=0;\n\
    \        const auto rec=[&](auto&& self,unsigned i,unsigned done)->void{\n   \
    \         if(done+n-i<=best)return;\n            if(i==n){best=std::max(best,done);return;}\n\
    \            self(self,i+1,done);\n            for(I d=a[i].release;d<a[i].deadline;++d)if(occur[d+4]<m){\n\
    \                ++occur[d+4];self(self,i+1,done+1);--occur[d+4];\n          \
    \  }\n        };\n        rec(rec,0,0);\n        const auto plan=parallel_unit_job_schedule(a,m);\n\
    \        assert(plan.size()==best);\n        std::set<std::pair<I,std::size_t>>\
    \ used;\n        std::set<std::size_t> ids;\n        for(auto s:plan){\n     \
    \       assert(s.id<n && s.machine<m && ids.insert(s.id).second && used.emplace(s.start,s.machine).second);\n\
    \            assert(a[s.id].release<=s.start && s.start<a[s.id].deadline);\n \
    \       }\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const ParallelUnitJob edges[]{{lo,lo+1},{lo,lo+1},{hi-1,hi},{hi,hi}};\n \
    \   const auto plan=parallel_unit_job_schedule(edges,2);\n    assert(plan.size()==3&&plan.front().start==lo&&plan.back().start==hi-1);\n\
    \    const U wide[]{std::numeric_limits<U>::max(),std::numeric_limits<U>::max()};\n\
    \    assert(identical_machine_makespan(wide,2)->makespan==wide[0]);\n    const\
    \ std::vector<I> flat(100000,-1'000'000'000);\n    const auto large=min_sum_of_segment_maxima(flat,5,15000,25000);\n\
    \    assert(large && large->cost==-5'000'000'000LL);\n}\n"
  dependsOn:
  - daily/dp/GridIndependentSets.hpp
  - daily/dp/MinSumOfSegmentMaxima.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/optimization/IdenticalMachineMakespan.hpp
  - daily/optimization/ParallelUnitJobSchedule.hpp
  isVerificationFile: false
  path: tests/daily_profiles_and_bounded_partitions.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_profiles_and_bounded_partitions.cpp
layout: document
redirect_from:
- /library/tests/daily_profiles_and_bounded_partitions.cpp
- /library/tests/daily_profiles_and_bounded_partitions.cpp.html
title: tests/daily_profiles_and_bounded_partitions.cpp
---
