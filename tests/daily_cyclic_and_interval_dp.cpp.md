---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/dp/CircularCapacityPartition.hpp
    title: "\u5BB9\u91CF\u5236\u7D04\u4ED8\u304D\u306E\u5186\u74B0\u5217\u306E\u6700\
      \u5C11\u533A\u9593\u5206\u5272"
  - icon: ':warning:'
    path: daily/dp/MinDistinctWeightPartition.hpp
    title: "\u7570\u306A\u308B\u7A2E\u985E\u306E\u91CD\u307F\u548C\u3092\u6700\u5C0F\
      \u306B\u3059\u308B\u533A\u9593\u5206\u5272"
  - icon: ':warning:'
    path: daily/optimization/IntervalPointQuotaCover.hpp
    title: "\u533A\u9593\u3054\u3068\u306E\u6700\u4F4E\u70B9\u6570\u3092\u6E80\u305F\
      \u3059\u6700\u5C0F\u6574\u6570\u70B9\u96C6\u5408"
  - icon: ':warning:'
    path: daily/optimization/MaximumSubarrayModulo.hpp
    title: "\u90E8\u5206\u914D\u5217\u548C\u306E\u5270\u4F59\u306E\u6700\u5927\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/CircularCapacityPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/CircularCapacityPartition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass CircularCapacityPartition\
    \ {\n    std::size_t n_;\n    bool possible_=true;\n    std::vector<std::vector<std::size_t>>\
    \ jump_;\n    void check(std::size_t start)const{\n        if(start>=n_)throw\
    \ std::out_of_range(\"circular partition start\");\n    }\npublic:\n    CircularCapacityPartition(std::span<const\
    \ std::uint64_t> a,std::uint64_t capacity):n_(a.size()){\n        if(n_>(std::numeric_limits<std::size_t>::max()-1)/2)\n\
    \            throw std::length_error(\"circular partition size\");\n        for(auto\
    \ x:a)if(x>capacity){possible_=false;return;}\n        if(!n_)return;\n      \
    \  const auto end=2*n_;\n        jump_.emplace_back(end+1,end);\n        std::uint64_t\
    \ weight=0;\n        std::size_t r=0;\n        for(std::size_t l=0;l<end;++l){\n\
    \            const auto bound=l+std::min(n_,end-l);\n            while(r<bound\
    \ && a[r%n_]<=capacity-weight)weight+=a[r++%n_];\n            jump_[0][l]=r;\n\
    \            weight-=a[l%n_];\n        }\n        const auto levels=std::size_t(std::bit_width(n_));\n\
    \        for(std::size_t b=1;b<levels;++b){\n            std::vector<std::size_t>\
    \ row(end+1);\n            for(std::size_t j=0;j<=end;++j)row[j]=jump_[b-1][jump_[b-1][j]];\n\
    \            jump_.push_back(std::move(row));\n        }\n    }\n    std::optional<std::size_t>\
    \ minimum_parts(std::size_t start) const {\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        auto at=start;\n        const auto end=start+n_;\n  \
    \      std::size_t count=0;\n        for(auto b=jump_.size();b--;)if(jump_[b][at]<end){\n\
    \            at=jump_[b][at];count+=std::size_t{1}<<b;\n        }\n        return\
    \ count+1;\n    }\n    std::optional<std::pair<std::size_t,std::size_t>> best_start()\
    \ const {\n        if(!n_ || !possible_)return std::nullopt;\n        std::pair<std::size_t,std::size_t>\
    \ ans{*minimum_parts(0),0};\n        for(std::size_t i=1;i<n_;++i)ans=std::min(ans,std::pair{*minimum_parts(i),i});\n\
    \        return ans; // (part count, start)\n    }\n    std::optional<std::vector<std::size_t>>\
    \ lengths(std::size_t start) const{\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        std::vector<std::size_t> ans;\n        const auto end=start+n_;\n\
    \        for(auto curr=start;curr<end;){\n            const auto after=std::min(end,jump_[0][curr]);\n\
    \            ans.push_back(after-curr);curr=after;\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/dp/MinDistinctWeightPartition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/MinDistinctWeightPartition.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace\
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
    }\n\n} // namespace eez::daily\n#line 13 \"daily/dp/MinDistinctWeightPartition.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DistinctWeightPartitionResult {\n    std::int64_t\
    \ cost;\n    std::vector<std::size_t> cuts;\n};\n\ninline std::optional<DistinctWeightPartitionResult>\
    \ min_distinct_weight_partition(\n    std::span<const std::size_t> category,std::span<const\
    \ std::int64_t> weight,\n    std::size_t groups,std::size_t min_length=1,\n  \
    \  std::size_t max_length=std::numeric_limits<std::size_t>::max()) {\n    using\
    \ I=std::int64_t;\n    const auto n=category.size();\n    if (!min_length || min_length>max_length)\
    \ throw std::invalid_argument(\"distinct partition length\");\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"distinct partition length\");\n    for (auto\
    \ c:category) if(c>=weight.size()) throw std::out_of_range(\"partition category\"\
    );\n    for (auto w:weight) if(w<-1'000'000'000 || w>1'000'000'000)\n        throw\
    \ std::out_of_range(\"partition category weight\");\n    if(!groups)return n?std::nullopt:std::optional<DistinctWeightPartitionResult>{{0,{0}}};\n\
    \    if(groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n    std::vector<std::size_t> previous(n),last(weight.size(),0);\n\
    \    for(std::size_t i=0;i<n;++i){\n        auto c=category[i];previous[i]=last[c];last[c]=i+1;\n\
    \    }\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n    const auto\
    \ min=[](const Best& a,const Best& b)->Best{\n        return a&&b?Best{std::min(*a,*b)}:a?a:b;\n\
    \    };\n    const auto apply=[](I add,Best a){if(a)a->first+=add;return a;};\n\
    \    const auto combine=[](I a,I b){return a+b;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> pred(groups,std::vector<std::size_t>(n+1));\n\
    \    old[0]=0;\n    for(std::size_t t=0;t<groups;++t){\n        LazySegmentTree<Best,I,decltype(min),decltype(apply),decltype(combine)>\n\
    \            tree(n,std::nullopt,min,apply,combine);\n        for(std::size_t\
    \ i=0;i<n;++i){\n            const auto w=weight[category[i]];\n            tree.apply(previous[i],i,w);\n\
    \            if(old[i])tree.set(i,std::pair{*old[i]+w,i});\n            next[i+1]=std::nullopt;\n\
    \            const auto r=i+1;\n            if(r<min_length)continue;\n      \
    \      const auto candidate=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if(candidate){next[r]=candidate->first;pred[t][r]=candidate->second;}\n\
    \        }\n        old.swap(next);next[0]=std::nullopt;\n    }\n    if(!old.back())return\
    \ std::nullopt;\n    DistinctWeightPartitionResult ans{*old.back(),{n}};\n   \
    \ for(auto r=n,t=groups;t--;){\n        r=pred[t][r];ans.cuts.push_back(r);\n\
    \    }\n    std::reverse(ans.cuts.begin(),ans.cuts.end());\n    return ans;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/IntervalPointQuotaCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/IntervalPointQuotaCover.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 6 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n#include <cassert>\n#line\
    \ 14 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct IntervalPointQuota { std::int64_t left,right;std::uint64_t minimum;\
    \ };\nstruct IntervalPointCover {\n    std::uint64_t count;\n    std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ ranges;\n};\n\ninline std::optional<IntervalPointCover> interval_point_quota_cover(std::span<const\
    \ IntervalPointQuota> quotas) {\n    using I=std::int64_t;using U=std::uint64_t;\n\
    \    std::vector<IntervalPointQuota> tasks;\n    std::vector<I> positions;\n \
    \   for(auto x:quotas){\n        if(x.left>x.right)throw std::invalid_argument(\"\
    reversed point quota interval\");\n        if(x.minimum>U(x.right)-U(x.left))return\
    \ std::nullopt;\n        if(x.minimum){\n            tasks.push_back(x);positions.push_back(x.left);positions.push_back(x.right);\n\
    \        }\n    }\n    if(tasks.empty())return IntervalPointCover{0,{}};\n   \
    \ std::sort(tasks.begin(),tasks.end(),[](auto x,auto y){return x.right<y.right;});\n\
    \    std::sort(positions.begin(),positions.end());\n    positions.erase(std::unique(positions.begin(),positions.end()),positions.end());\n\
    \    const auto n=positions.size()-1;\n    FenwickTree<U> selected(n);\n    std::vector<U>\
    \ amounts(n);\n    std::vector<std::size_t> previous(n+1);\n    for(std::size_t\
    \ i=0;i<=n;++i)previous[i]=i;\n    const auto find=[&](std::size_t p){\n     \
    \   while(previous[p]!=p){previous[p]=previous[previous[p]];p=previous[p];}\n\
    \        return p;\n    };\n    IntervalPointCover ans{0,{}};\n    for(auto x:tasks){\n\
    \        auto l=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.left)-positions.begin());\n\
    \        auto r=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.right)-positions.begin());\n\
    \        const auto present=selected.sum(l,r);\n        if(present>=x.minimum)continue;\n\
    \        auto need=x.minimum-present;\n        for(auto p=find(r);need;p=find(p)){\n\
    \            assert(p>l);\n            const auto j=p-1;\n            const auto\
    \ length=U(positions[j+1])-U(positions[j]);\n            const auto take=std::min(need,length-amounts[j]);\n\
    \            need-=take;amounts[j]+=take;ans.count+=take;\n            selected.add(j,take);\n\
    \            if(amounts[j]==length)previous[p]=find(p-1);\n        }\n    }\n\
    \    for(std::size_t i=0;i<n;++i)if(amounts[i]){\n        const auto left=std::bit_cast<I>(U(positions[i+1])-amounts[i]),right=positions[i+1];\n\
    \        if(!ans.ranges.empty()&&ans.ranges.back().second==left)ans.ranges.back().second=right;\n\
    \        else ans.ranges.emplace_back(left,right);\n    }\n    return ans;\n}\n\
    \n} // namespace eez::daily\n#line 2 \"daily/optimization/MaximumSubarrayModulo.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSubarrayModulo.hpp.html\n\
    #line 5 \"daily/optimization/MaximumSubarrayModulo.hpp\"\n#include <map>\n#line\
    \ 9 \"daily/optimization/MaximumSubarrayModulo.hpp\"\n#include <tuple>\n\nnamespace\
    \ eez::daily {\n\nstruct MaximumModuloSubarray {\n    std::uint64_t residue;\n\
    \    std::size_t left,right;\n};\n\ninline std::optional<MaximumModuloSubarray>\
    \ maximum_subarray_modulo(\n    std::span<const std::int64_t> a,std::uint64_t\
    \ modulus) {\n    using U=std::uint64_t;\n    if(!modulus)throw std::invalid_argument(\"\
    zero subarray modulus\");\n    std::map<U,std::size_t> prefix{{0,0}};\n    U p=0;\n\
    \    std::optional<MaximumModuloSubarray> best;\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        const auto value=a[i];\n        U x=value<0?(U{0}-U(value))%modulus:U(value)%modulus;\n\
    \        if(value<0 && x)x=modulus-x;\n        p=x>=modulus-p?x-(modulus-p):x+p;\n\
    \        const auto offer=[&](U residue,std::size_t l){\n            MaximumModuloSubarray\
    \ c{residue,l,i+1};\n            if(!best || residue>best->residue ||\n      \
    \          (residue==best->residue && std::tie(c.left,c.right)<std::tie(best->left,best->right)))\n\
    \                best=c;\n        };\n        offer(p,0);\n        const auto\
    \ it=prefix.upper_bound(p);\n        if(it!=prefix.end())offer(modulus-(it->first-p),it->second);\n\
    \        prefix.try_emplace(p,i+1);\n    }\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n#line 11 \"tests/daily_cyclic_and_interval_dp.cpp\"\n#include <random>\n\
    #line 15 \"tests/daily_cyclic_and_interval_dp.cpp\"\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main() {\n    std::mt19937\
    \ rng(5903969);\n    for(int z=0;z<1450;++z){\n        const unsigned n=rng()%13,k=rng()%14,L=1+rng()%9,R=L+rng()%10;\n\
    \        std::vector<std::size_t> a(n);\n        std::vector<I>w(6);\n       \
    \ for(auto& x:a)x=rng()%w.size();\n        for(auto& x:w)x=I(rng()%21)-10;\n \
    \       std::optional<I> best;\n        if(!k&&!n)best=0;\n        if(n&&k)for(unsigned\
    \ mask=0;mask<(1U<<(n-1));++mask){\n            if(unsigned(std::popcount(mask))!=k-1)continue;\n\
    \            unsigned used=0,l=0;I sum=0;\n            bool ok=true;\n       \
    \     for(unsigned i=0;i<n;++i){\n                if(!(used&(1U<<a[i])))sum+=w[a[i]];\n\
    \                used|=1U<<a[i];\n                if(i+1==n || (mask&(1U<<i))){\n\
    \                    if(i-l+1<L||i-l+1>R){ok=false;break;}\n                 \
    \   l=i+1;used=0;\n                }\n            }\n            if(ok&&(!best||sum<*best))best=sum;\n\
    \        }\n        const auto ans=min_distinct_weight_partition(a,w,k,L,R);\n\
    \        assert(bool(ans)==bool(best));\n        if(!ans)continue;\n        assert(ans->cost==best&&ans->cuts.size()==k+1&&ans->cuts.front()==0&&ans->cuts.back()==n);\n\
    \        I score=0;\n        for(unsigned i=0;i<k;++i){\n            const auto\
    \ l=ans->cuts[i],r=ans->cuts[i+1];\n            assert(l<r&&L<=r-l&&r-l<=R);\n\
    \            unsigned used=0;\n            for(auto j=l;j<r;++j){if(!(used&(1U<<a[j])))score+=w[a[j]];used|=1U<<a[j];}\n\
    \        }\n        assert(score==best);\n    }\n    for(int z=0;z<1550;++z){\n\
    \        const I lo=-5,hi=5;\n        std::vector<IntervalPointQuota> q;\n   \
    \     for(unsigned i=0,m=rng()%10;i<m;++i){\n            const auto a=lo+I(rng()%11),b=lo+I(rng()%11);\n\
    \            q.push_back({std::min(a,b),std::max(a,b),rng()%11});\n        }\n\
    \        std::optional<U> want;\n        for(unsigned m=0;m<(1U<<(hi-lo));++m){\n\
    \            bool ok=true;\n            for(auto x:q){\n                U sum=0;\n\
    \                for(auto i=x.left;i<x.right;++i)sum+=(m>>(i-lo))&1;\n       \
    \         if(sum<x.minimum){ok=false;break;}\n            }\n            const\
    \ U c=std::popcount(m);\n            if(ok&&(!want||c<*want))want=c;\n       \
    \ }\n        const auto got=interval_point_quota_cover(q);\n        assert(bool(got)==bool(want));\n\
    \        if(!got)continue;\n        assert(got->count==*want);\n        I prev=lo;\n\
    \        U total=0;\n        for(auto [a,b]:got->ranges){assert(prev<=a&&a<b&&b<=hi);prev=b;total+=U(b-a);}\n\
    \        assert(total==*want);\n        for(auto x:q){\n            U present=0;\n\
    \            for(auto [a,b]:got->ranges)if(std::min(x.right,b)>std::max(x.left,a))\n\
    \                present+=U(std::min(x.right,b)-std::max(x.left,a));\n       \
    \     assert(present>=x.minimum);\n        }\n    }\n    for(int z=0;z<1300;++z){\n\
    \        const unsigned n=rng()%17;\n        const U cap=rng()%29;\n        std::vector<U>\
    \ a(n);\n        for(auto& x:a)x=rng()%19;\n        CircularCapacityPartition\
    \ idx(a,cap);\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(unsigned s=0;s<n;++s){\n            const auto inf=n+1;\n       \
    \     std::vector<unsigned> dp(n+1,inf);\n            dp[0]=0;\n            for(unsigned\
    \ i=0;i<n;++i)if(dp[i]!=inf){\n                U sum=0;\n                for(unsigned\
    \ j=i;j<n;++j){\n                    sum+=a[(s+j)%n];\n                    if(sum>cap)break;\n\
    \                    dp[j+1]=std::min(dp[j+1],dp[i]+1);\n                }\n \
    \           }\n            const auto count=idx.minimum_parts(s);\n          \
    \  const auto lengths=idx.lengths(s);\n            assert(bool(count)==(dp.back()!=inf)&&bool(lengths)==bool(count));\n\
    \            if(!count)continue;\n            assert(*count==dp.back()&&lengths->size()==*count);\n\
    \            auto x=std::pair<std::size_t,std::size_t>{*count,s};\n          \
    \  if(!best||x<*best)best=x;\n            unsigned p=0;\n            for(auto\
    \ len:*lengths){\n                U sum=0;\n                assert(len&&len<=n-p);\n\
    \                for(auto j=0U;j<len;++j)sum+=a[(s+p++)%n];\n                assert(sum<=cap);\n\
    \            }\n            assert(p==n);\n        }\n        assert(idx.best_start()==best);\n\
    \    }\n    for(int z=0;z<2500;++z){\n        const unsigned n=rng()%48;\n   \
    \     const I modulus=I(rng()%150)+1;\n        std::vector<I> a(n);\n        for(auto&\
    \ x:a)x=I(rng()%400)-200;\n        std::optional<std::tuple<I,unsigned,unsigned>>\
    \ want;\n        for(unsigned l=0;l<n;++l){\n            I sum=0;\n          \
    \  for(unsigned r=l+1;r<=n;++r){\n                sum+=a[r-1];I v=sum%modulus;if(v<0)v+=modulus;\n\
    \                const auto candidate=std::tuple{-v,l,r};\n                if(!want||candidate<*want)want=candidate;\n\
    \            }\n        }\n        const auto got=maximum_subarray_modulo(a,modulus);\n\
    \        assert(bool(got)==bool(want));\n        if(got)assert((std::tuple{-I(got->residue),got->left,got->right}==*want));\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const IntervalPointQuota\
    \ full[]{{lo,hi,max}};\n    const auto f=interval_point_quota_cover(full);\n \
    \   assert(f&&f->count==max&&f->ranges.size()==1);\n    assert((f->ranges.front()==std::pair{lo,hi}));\n\
    \    const IntervalPointQuota near[]{{lo,lo+1,1},{lo,hi,2},{hi-1,hi,1}};\n   \
    \ const auto g=interval_point_quota_cover(near);\n    assert(g&&g->count==2&&g->ranges.size()==2&&g->ranges.front().first==lo&&g->ranges.back().second==hi);\n\
    \    const U huge[]{max,max,0,1};\n    CircularCapacityPartition c(huge,max);\n\
    \    assert(c.minimum_parts(0)==3 && c.minimum_parts(3)==3);\n    const I extreme[]{lo,hi,lo,hi};\n\
    \    const auto mod=maximum_subarray_modulo(extreme,max);\n    assert(mod && mod->residue==max-1\
    \ && mod->left==0 && mod->right==2);\n    const std::vector<U> all(200000,1);\n\
    \    CircularCapacityPartition many(all,97);\n    assert(many.minimum_parts(170002)==2062);\n\
    }\n"
  code: "#include \"../daily/dp/CircularCapacityPartition.hpp\"\n#include \"../daily/dp/MinDistinctWeightPartition.hpp\"\
    \n#include \"../daily/optimization/IntervalPointQuotaCover.hpp\"\n#include \"\
    ../daily/optimization/MaximumSubarrayModulo.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <tuple>\n#include <utility>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\n\
    int main() {\n    std::mt19937 rng(5903969);\n    for(int z=0;z<1450;++z){\n \
    \       const unsigned n=rng()%13,k=rng()%14,L=1+rng()%9,R=L+rng()%10;\n     \
    \   std::vector<std::size_t> a(n);\n        std::vector<I>w(6);\n        for(auto&\
    \ x:a)x=rng()%w.size();\n        for(auto& x:w)x=I(rng()%21)-10;\n        std::optional<I>\
    \ best;\n        if(!k&&!n)best=0;\n        if(n&&k)for(unsigned mask=0;mask<(1U<<(n-1));++mask){\n\
    \            if(unsigned(std::popcount(mask))!=k-1)continue;\n            unsigned\
    \ used=0,l=0;I sum=0;\n            bool ok=true;\n            for(unsigned i=0;i<n;++i){\n\
    \                if(!(used&(1U<<a[i])))sum+=w[a[i]];\n                used|=1U<<a[i];\n\
    \                if(i+1==n || (mask&(1U<<i))){\n                    if(i-l+1<L||i-l+1>R){ok=false;break;}\n\
    \                    l=i+1;used=0;\n                }\n            }\n       \
    \     if(ok&&(!best||sum<*best))best=sum;\n        }\n        const auto ans=min_distinct_weight_partition(a,w,k,L,R);\n\
    \        assert(bool(ans)==bool(best));\n        if(!ans)continue;\n        assert(ans->cost==best&&ans->cuts.size()==k+1&&ans->cuts.front()==0&&ans->cuts.back()==n);\n\
    \        I score=0;\n        for(unsigned i=0;i<k;++i){\n            const auto\
    \ l=ans->cuts[i],r=ans->cuts[i+1];\n            assert(l<r&&L<=r-l&&r-l<=R);\n\
    \            unsigned used=0;\n            for(auto j=l;j<r;++j){if(!(used&(1U<<a[j])))score+=w[a[j]];used|=1U<<a[j];}\n\
    \        }\n        assert(score==best);\n    }\n    for(int z=0;z<1550;++z){\n\
    \        const I lo=-5,hi=5;\n        std::vector<IntervalPointQuota> q;\n   \
    \     for(unsigned i=0,m=rng()%10;i<m;++i){\n            const auto a=lo+I(rng()%11),b=lo+I(rng()%11);\n\
    \            q.push_back({std::min(a,b),std::max(a,b),rng()%11});\n        }\n\
    \        std::optional<U> want;\n        for(unsigned m=0;m<(1U<<(hi-lo));++m){\n\
    \            bool ok=true;\n            for(auto x:q){\n                U sum=0;\n\
    \                for(auto i=x.left;i<x.right;++i)sum+=(m>>(i-lo))&1;\n       \
    \         if(sum<x.minimum){ok=false;break;}\n            }\n            const\
    \ U c=std::popcount(m);\n            if(ok&&(!want||c<*want))want=c;\n       \
    \ }\n        const auto got=interval_point_quota_cover(q);\n        assert(bool(got)==bool(want));\n\
    \        if(!got)continue;\n        assert(got->count==*want);\n        I prev=lo;\n\
    \        U total=0;\n        for(auto [a,b]:got->ranges){assert(prev<=a&&a<b&&b<=hi);prev=b;total+=U(b-a);}\n\
    \        assert(total==*want);\n        for(auto x:q){\n            U present=0;\n\
    \            for(auto [a,b]:got->ranges)if(std::min(x.right,b)>std::max(x.left,a))\n\
    \                present+=U(std::min(x.right,b)-std::max(x.left,a));\n       \
    \     assert(present>=x.minimum);\n        }\n    }\n    for(int z=0;z<1300;++z){\n\
    \        const unsigned n=rng()%17;\n        const U cap=rng()%29;\n        std::vector<U>\
    \ a(n);\n        for(auto& x:a)x=rng()%19;\n        CircularCapacityPartition\
    \ idx(a,cap);\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(unsigned s=0;s<n;++s){\n            const auto inf=n+1;\n       \
    \     std::vector<unsigned> dp(n+1,inf);\n            dp[0]=0;\n            for(unsigned\
    \ i=0;i<n;++i)if(dp[i]!=inf){\n                U sum=0;\n                for(unsigned\
    \ j=i;j<n;++j){\n                    sum+=a[(s+j)%n];\n                    if(sum>cap)break;\n\
    \                    dp[j+1]=std::min(dp[j+1],dp[i]+1);\n                }\n \
    \           }\n            const auto count=idx.minimum_parts(s);\n          \
    \  const auto lengths=idx.lengths(s);\n            assert(bool(count)==(dp.back()!=inf)&&bool(lengths)==bool(count));\n\
    \            if(!count)continue;\n            assert(*count==dp.back()&&lengths->size()==*count);\n\
    \            auto x=std::pair<std::size_t,std::size_t>{*count,s};\n          \
    \  if(!best||x<*best)best=x;\n            unsigned p=0;\n            for(auto\
    \ len:*lengths){\n                U sum=0;\n                assert(len&&len<=n-p);\n\
    \                for(auto j=0U;j<len;++j)sum+=a[(s+p++)%n];\n                assert(sum<=cap);\n\
    \            }\n            assert(p==n);\n        }\n        assert(idx.best_start()==best);\n\
    \    }\n    for(int z=0;z<2500;++z){\n        const unsigned n=rng()%48;\n   \
    \     const I modulus=I(rng()%150)+1;\n        std::vector<I> a(n);\n        for(auto&\
    \ x:a)x=I(rng()%400)-200;\n        std::optional<std::tuple<I,unsigned,unsigned>>\
    \ want;\n        for(unsigned l=0;l<n;++l){\n            I sum=0;\n          \
    \  for(unsigned r=l+1;r<=n;++r){\n                sum+=a[r-1];I v=sum%modulus;if(v<0)v+=modulus;\n\
    \                const auto candidate=std::tuple{-v,l,r};\n                if(!want||candidate<*want)want=candidate;\n\
    \            }\n        }\n        const auto got=maximum_subarray_modulo(a,modulus);\n\
    \        assert(bool(got)==bool(want));\n        if(got)assert((std::tuple{-I(got->residue),got->left,got->right}==*want));\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const IntervalPointQuota\
    \ full[]{{lo,hi,max}};\n    const auto f=interval_point_quota_cover(full);\n \
    \   assert(f&&f->count==max&&f->ranges.size()==1);\n    assert((f->ranges.front()==std::pair{lo,hi}));\n\
    \    const IntervalPointQuota near[]{{lo,lo+1,1},{lo,hi,2},{hi-1,hi,1}};\n   \
    \ const auto g=interval_point_quota_cover(near);\n    assert(g&&g->count==2&&g->ranges.size()==2&&g->ranges.front().first==lo&&g->ranges.back().second==hi);\n\
    \    const U huge[]{max,max,0,1};\n    CircularCapacityPartition c(huge,max);\n\
    \    assert(c.minimum_parts(0)==3 && c.minimum_parts(3)==3);\n    const I extreme[]{lo,hi,lo,hi};\n\
    \    const auto mod=maximum_subarray_modulo(extreme,max);\n    assert(mod && mod->residue==max-1\
    \ && mod->left==0 && mod->right==2);\n    const std::vector<U> all(200000,1);\n\
    \    CircularCapacityPartition many(all,97);\n    assert(many.minimum_parts(170002)==2062);\n\
    }\n"
  dependsOn:
  - daily/dp/CircularCapacityPartition.hpp
  - daily/dp/MinDistinctWeightPartition.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/optimization/IntervalPointQuotaCover.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/optimization/MaximumSubarrayModulo.hpp
  isVerificationFile: false
  path: tests/daily_cyclic_and_interval_dp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_cyclic_and_interval_dp.cpp
layout: document
redirect_from:
- /library/tests/daily_cyclic_and_interval_dp.cpp
- /library/tests/daily_cyclic_and_interval_dp.cpp.html
title: tests/daily_cyclic_and_interval_dp.cpp
---
