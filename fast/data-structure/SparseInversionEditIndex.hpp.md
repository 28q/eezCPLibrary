---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletRangeSum.hpp
    title: "\u30AD\u30FC\u3068\u91CD\u307F\u3092\u5206\u96E2\u3057\u305F Wavelet Matrix\
      \ \u533A\u9593\u548C"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_inversion_edits.cpp
    title: benchmarks/sparse_inversion_edits.cpp
  - icon: ':warning:'
    path: tests/fast_sparse_inversion_edit_index.cpp
    title: tests/fast_sparse_inversion_edit_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/SparseInversionEditIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SparseInversionEditIndex.hpp
  bundledCode: "#line 2 \"fast/data-structure/SparseInversionEditIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/SparseInversionEditIndex.hpp.html\n\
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
    \ eez::daily\n#line 2 \"daily/data-structure/WaveletRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/data-structure/WaveletRangeSum.hpp\"\n#include\
    \ <functional>\n#line 10 \"daily/data-structure/WaveletRangeSum.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class Key, class Weight, class Less = std::less<Key>>\n\
    class WaveletRangeSum {\n    using S = std::size_t;\n    struct Layer { std::vector<S>\
    \ zero; std::vector<Weight> zero_weight; };\n    struct Item { S id; Weight weight;\
    \ };\n    std::vector<Key> keys_;\n    std::vector<Layer> levels_;\n    std::vector<Weight>\
    \ prefix_, tail_;\n    [[no_unique_address]] Less less_;\n\n    S key_rank(const\
    \ Key& key) const {\n        return static_cast<S>(std::lower_bound(keys_.begin(),\
    \ keys_.end(), key, less_) - keys_.begin());\n    }\n    Weight less_than(S l,\
    \ S r, S rank) const {\n        if (!rank) return Weight{};\n        if (rank\
    \ == keys_.size()) return prefix_[r] - prefix_[l];\n        Weight out{};\n  \
    \      for (S b = levels_.size(); b-- > 0;) {\n            const auto& a = levels_[b];\n\
    \            if ((rank >> b) & 1) {\n                out += a.zero_weight[r] -\
    \ a.zero_weight[l];\n                const S zeros = a.zero.back();\n        \
    \        l = zeros + (l - a.zero[l]); r = zeros + (r - a.zero[r]);\n         \
    \   } else { l = a.zero[l]; r = a.zero[r]; }\n        }\n        return out;\n\
    \    }\n    void check(S l, S r) const {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"WaveletRangeSum index range\");\n    }\n\npublic:\n    WaveletRangeSum(const\
    \ std::vector<Key>& keys, const std::vector<Weight>& weights, Less less = {})\n\
    \        : keys_(keys), less_(std::move(less)) {\n        if (keys.size() != weights.size())\
    \ throw std::invalid_argument(\"WaveletRangeSum lengths\");\n        if (weights.size()\
    \ >= prefix_.max_size()) throw std::length_error(\"WaveletRangeSum length\");\n\
    \        std::sort(keys_.begin(), keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(),\
    \ keys_.end(), [&](const Key& a,const Key& b){\n            return !less_(a,b)\
    \ && !less_(b,a);\n        }), keys_.end());\n        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));\n\
    \        std::vector<Item> a;\n        a.reserve(keys.size());\n        prefix_.resize(keys.size()+1);\n\
    \        for (S i = 0; i < keys.size(); ++i) {\n            a.push_back({key_rank(keys[i]),\
    \ weights[i]});\n            prefix_[i+1] = prefix_[i]; prefix_[i+1] += weights[i];\n\
    \        }\n        std::vector<Item> ordered;\n        ordered.reserve(a.size());\n\
    \        for (S b = levels_.size(); b-- > 0;) {\n            auto& level = levels_[b];\n\
    \            level.zero.resize(a.size()+1);\n            level.zero_weight.resize(a.size()+1);\n\
    \            auto is_zero = [b](const Item& i) { return ((i.id >> b) & 1) == 0;\
    \ };\n            for (S i = 0; i < a.size(); ++i) {\n                const bool\
    \ z = is_zero(a[i]);\n                level.zero[i+1] = level.zero[i] + z;\n \
    \               level.zero_weight[i+1] = level.zero_weight[i];\n             \
    \   if (z) level.zero_weight[i+1] += a[i].weight;\n            }\n           \
    \ for (auto& x : a) if (is_zero(x)) ordered.push_back(std::move(x));\n       \
    \     for (auto& x : a) if (!is_zero(x)) ordered.push_back(std::move(x));\n  \
    \          a.swap(ordered);\n            ordered.clear();\n        }\n       \
    \ tail_.resize(a.size()+1);\n        for (S i = 0; i < a.size(); ++i) { tail_[i+1]\
    \ = tail_[i]; tail_[i+1] += a[i].weight; }\n    }\n    S size() const { return\
    \ prefix_.size()-1; }\n    Weight less_sum(S l, S r, const Key& high) const {\n\
    \        check(l,r);\n        return less_than(l,r,key_rank(high));\n    }\n \
    \   Weight box_sum(S l, S r, const Key& low, const Key& high) const {\n      \
    \  check(l,r);\n        if (less_(high,low)) throw std::out_of_range(\"WaveletRangeSum\
    \ key range\");\n        return less_than(l,r,key_rank(high)) - less_than(l,r,key_rank(low));\n\
    \    }\n    Weight smallest_sum(S l, S r, S k) const {\n        check(l,r);\n\
    \        if (k > r-l) throw std::out_of_range(\"WaveletRangeSum rank\");\n   \
    \     Weight out{};\n        for (S b = levels_.size(); b-- > 0 && k;) {\n   \
    \         const auto& a = levels_[b];\n            const S cnt = a.zero[r] - a.zero[l];\n\
    \            if (k <= cnt) { l = a.zero[l]; r = a.zero[r]; }\n            else\
    \ {\n                k -= cnt;\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            }\n        }\n     \
    \   out += tail_[l+k] - tail_[l];\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 6 \"fast/data-structure/SparseInversionEditIndex.hpp\"\n#include\
    \ <array>\n#line 8 \"fast/data-structure/SparseInversionEditIndex.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#line 16 \"fast/data-structure/SparseInversionEditIndex.hpp\"\n\nnamespace\
    \ eez::fast {\n\nstruct WeightedInversionRecord {\n    std::int64_t value;\n \
    \   std::int32_t weight=1;\n    friend bool operator==(const WeightedInversionRecord&,const\
    \ WeightedInversionRecord&)=default;\n};\nstruct SparseInversionEdit {\n    std::size_t\
    \ index;\n    WeightedInversionRecord replacement;\n};\n\nclass SparseInversionEditIndex\
    \ {\npublic:\n    using Record=WeightedInversionRecord;\n    using Edit=SparseInversionEdit;\n\
    \    using Wide=__int128_t;\n\nprivate:\n    using S=std::size_t;\n    using Key=std::int64_t;\n\
    \    using Mass=std::int64_t;\n    std::vector<Record> original_;\n    std::vector<Mass>\
    \ prefix_;\n    std::optional<eez::daily::WaveletRangeSum<Key,Mass>> sums_;\n\
    \    Wide total_=0;\n\n    static void check_size(S n) {\n        if (n>static_cast<S>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sparse inversion index size\");\n    }\n\
    \    void check(S l,S r) const {\n        if (l>r||r>size()) throw std::out_of_range(\"\
    sparse inversion range\");\n    }\n    Mass greater(S l,S r,Key x) const {\n \
    \       if (x==std::numeric_limits<Key>::max()||l==r) return 0;\n        return\
    \ prefix_[r]-prefix_[l]-sums_->less_sum(l,r,x+1);\n    }\n    Wide incident(S\
    \ l,S r,S i,Record a) const {\n        if (!a.weight) return 0;\n        return\
    \ Wide(a.weight)*(greater(l,i,a.value)+sums_->less_sum(i+1,r,a.value));\n    }\n\
    \    Wide single(S l,S r,Edit edit) const {\n        const auto old=original_[edit.index];\n\
    \        if (old==edit.replacement) return 0;\n        return incident(l,r,edit.index,edit.replacement)-incident(l,r,edit.index,old);\n\
    \    }\n    static Wide pair_score(Record a,Record b) {\n        return a.value>b.value?Wide(a.weight)*b.weight:0;\n\
    \    }\n    Wide mutual(Edit a,Edit b) const {\n        if (a.index>b.index) std::swap(a,b);\n\
    \        const auto x=original_[a.index],y=original_[b.index];\n        return\
    \ pair_score(x,y)+pair_score(a.replacement,b.replacement)\n             - pair_score(x,b.replacement)-pair_score(a.replacement,y);\n\
    \    }\n\n    Wide mutual_many(std::span<const Edit> changes) const {\n      \
    \  std::vector<Key> keys;\n        if (changes.size()>keys.max_size()/2) throw\
    \ std::length_error(\"sparse inversion edit key table\");\n        keys.reserve(2*changes.size());\n\
    \        for (auto [i,replacement]:changes) {\n            keys.push_back(original_[i].value);keys.push_back(replacement.value);\n\
    \        }\n        std::sort(keys.begin(),keys.end());\n        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \        const auto code=[&](Key x) {\n            return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());\n\
    \        };\n        eez::daily::FenwickTree<Mass> diff(keys.size());\n      \
    \  Mass active=0;\n        Wide answer=0;\n        // A single prefix tree stores\
    \ old mass minus replacement mass.\n        for (const auto [i,b]:changes) {\n\
    \            const auto a=original_[i];\n            const auto u=code(a.value),v=code(b.value);\n\
    \            answer+=Wide(a.weight)*(active-diff.prefix_sum(u+1))\n          \
    \        - Wide(b.weight)*(active-diff.prefix_sum(v+1));\n            diff.add(u,Mass(a.weight));\n\
    \            diff.add(v,-Mass(b.weight));\n            active+=Mass(a.weight)-Mass(b.weight);\n\
    \        }\n        return answer;\n    }\n\n    void build() {\n        std::vector<Key>\
    \ keys;\n        std::vector<Mass> weights;\n        keys.reserve(size());weights.reserve(size());\n\
    \        prefix_.resize(size()+1);\n        for (S i=0;i<size();++i) {\n     \
    \       keys.push_back(original_[i].value);weights.push_back(original_[i].weight);\n\
    \            prefix_[i+1]=prefix_[i]+weights.back();\n        }\n        sums_.emplace(keys,weights);\n\
    \        for (S i=0;i<size();++i)\n            total_+=Wide(original_[i].weight)*greater(0,i,original_[i].value);\n\
    \    }\n\npublic:\n    explicit SparseInversionEditIndex(std::span<const Record>\
    \ records) {\n        check_size(records.size());\n        original_.assign(records.begin(),records.end());\n\
    \        build();\n    }\n    explicit SparseInversionEditIndex(std::span<const\
    \ Key> values) {\n        check_size(values.size());\n        original_.reserve(values.size());\n\
    \        for (Key x:values) original_.push_back({x,1});\n        build();\n  \
    \  }\n\n    S size() const { return original_.size(); }\n    Record get(S i) const\
    \ { return original_.at(i); }\n    Wide score() const { return total_; }\n\n \
    \   // All edits refer to the unchanged original. At a repeated position,\n  \
    \  // only the last listed replacement matters.\n    Wide delta(S l,S r,std::span<const\
    \ Edit> edits) const {\n        check(l,r);\n        for (const auto& e:edits)\n\
    \            if (e.index<l||e.index>=r) throw std::out_of_range(\"sparse inversion\
    \ edit outside range\");\n        if (edits.empty()) return 0;\n        if (edits.size()==1)\
    \ return single(l,r,edits[0]);\n        if (edits.size()==2) {\n            if\
    \ (edits[0].index==edits[1].index) return single(l,r,edits[1]);\n            return\
    \ single(l,r,edits[0])+single(l,r,edits[1])+mutual(edits[0],edits[1]);\n     \
    \   }\n        std::vector<S> order(edits.size());\n        std::iota(order.begin(),order.end(),S{0});\n\
    \        std::sort(order.begin(),order.end(),[&](S a,S b) {\n            return\
    \ edits[a].index==edits[b].index?a<b:edits[a].index<edits[b].index;\n        });\n\
    \        std::vector<Edit> changes;\n        changes.reserve(std::min(edits.size(),r-l));\n\
    \        Wide result=0;\n        for (S i=0;i<order.size();) {\n            auto\
    \ j=i+1;\n            while (j<order.size()&&edits[order[i]].index==edits[order[j]].index)\
    \ ++j;\n            const auto e=edits[order[j-1]];\n            if (e.replacement!=original_[e.index])\
    \ {\n                changes.push_back(e);\n                result+=single(l,r,e);\n\
    \            }\n            i=j;\n        }\n        if (changes.size()==2) return\
    \ result+mutual(changes[0],changes[1]);\n        if (changes.size()>2) return\
    \ result+mutual_many(changes);\n        return result;\n    }\n\n    Wide score_after(std::span<const\
    \ Edit> edits) const { return total_+delta(0,size(),edits); }\n\n    Wide swap_after(S\
    \ i,S j) const {\n        const auto a=get(i),b=get(j);\n        if (i==j||a==b)\
    \ return total_;\n        const std::array<Edit,2> swap{{{i,b},{j,a}}};\n    \
    \    return score_after(swap);\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SparseInversionEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/SparseInversionEditIndex.hpp.html\n\
    #include \"../../daily/data-structure/FenwickTree.hpp\"\n#include \"../../daily/data-structure/WaveletRangeSum.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\nstruct WeightedInversionRecord {\n    std::int64_t value;\n    std::int32_t\
    \ weight=1;\n    friend bool operator==(const WeightedInversionRecord&,const WeightedInversionRecord&)=default;\n\
    };\nstruct SparseInversionEdit {\n    std::size_t index;\n    WeightedInversionRecord\
    \ replacement;\n};\n\nclass SparseInversionEditIndex {\npublic:\n    using Record=WeightedInversionRecord;\n\
    \    using Edit=SparseInversionEdit;\n    using Wide=__int128_t;\n\nprivate:\n\
    \    using S=std::size_t;\n    using Key=std::int64_t;\n    using Mass=std::int64_t;\n\
    \    std::vector<Record> original_;\n    std::vector<Mass> prefix_;\n    std::optional<eez::daily::WaveletRangeSum<Key,Mass>>\
    \ sums_;\n    Wide total_=0;\n\n    static void check_size(S n) {\n        if\
    \ (n>static_cast<S>(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    sparse inversion index size\");\n    }\n    void check(S l,S r) const {\n    \
    \    if (l>r||r>size()) throw std::out_of_range(\"sparse inversion range\");\n\
    \    }\n    Mass greater(S l,S r,Key x) const {\n        if (x==std::numeric_limits<Key>::max()||l==r)\
    \ return 0;\n        return prefix_[r]-prefix_[l]-sums_->less_sum(l,r,x+1);\n\
    \    }\n    Wide incident(S l,S r,S i,Record a) const {\n        if (!a.weight)\
    \ return 0;\n        return Wide(a.weight)*(greater(l,i,a.value)+sums_->less_sum(i+1,r,a.value));\n\
    \    }\n    Wide single(S l,S r,Edit edit) const {\n        const auto old=original_[edit.index];\n\
    \        if (old==edit.replacement) return 0;\n        return incident(l,r,edit.index,edit.replacement)-incident(l,r,edit.index,old);\n\
    \    }\n    static Wide pair_score(Record a,Record b) {\n        return a.value>b.value?Wide(a.weight)*b.weight:0;\n\
    \    }\n    Wide mutual(Edit a,Edit b) const {\n        if (a.index>b.index) std::swap(a,b);\n\
    \        const auto x=original_[a.index],y=original_[b.index];\n        return\
    \ pair_score(x,y)+pair_score(a.replacement,b.replacement)\n             - pair_score(x,b.replacement)-pair_score(a.replacement,y);\n\
    \    }\n\n    Wide mutual_many(std::span<const Edit> changes) const {\n      \
    \  std::vector<Key> keys;\n        if (changes.size()>keys.max_size()/2) throw\
    \ std::length_error(\"sparse inversion edit key table\");\n        keys.reserve(2*changes.size());\n\
    \        for (auto [i,replacement]:changes) {\n            keys.push_back(original_[i].value);keys.push_back(replacement.value);\n\
    \        }\n        std::sort(keys.begin(),keys.end());\n        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \        const auto code=[&](Key x) {\n            return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());\n\
    \        };\n        eez::daily::FenwickTree<Mass> diff(keys.size());\n      \
    \  Mass active=0;\n        Wide answer=0;\n        // A single prefix tree stores\
    \ old mass minus replacement mass.\n        for (const auto [i,b]:changes) {\n\
    \            const auto a=original_[i];\n            const auto u=code(a.value),v=code(b.value);\n\
    \            answer+=Wide(a.weight)*(active-diff.prefix_sum(u+1))\n          \
    \        - Wide(b.weight)*(active-diff.prefix_sum(v+1));\n            diff.add(u,Mass(a.weight));\n\
    \            diff.add(v,-Mass(b.weight));\n            active+=Mass(a.weight)-Mass(b.weight);\n\
    \        }\n        return answer;\n    }\n\n    void build() {\n        std::vector<Key>\
    \ keys;\n        std::vector<Mass> weights;\n        keys.reserve(size());weights.reserve(size());\n\
    \        prefix_.resize(size()+1);\n        for (S i=0;i<size();++i) {\n     \
    \       keys.push_back(original_[i].value);weights.push_back(original_[i].weight);\n\
    \            prefix_[i+1]=prefix_[i]+weights.back();\n        }\n        sums_.emplace(keys,weights);\n\
    \        for (S i=0;i<size();++i)\n            total_+=Wide(original_[i].weight)*greater(0,i,original_[i].value);\n\
    \    }\n\npublic:\n    explicit SparseInversionEditIndex(std::span<const Record>\
    \ records) {\n        check_size(records.size());\n        original_.assign(records.begin(),records.end());\n\
    \        build();\n    }\n    explicit SparseInversionEditIndex(std::span<const\
    \ Key> values) {\n        check_size(values.size());\n        original_.reserve(values.size());\n\
    \        for (Key x:values) original_.push_back({x,1});\n        build();\n  \
    \  }\n\n    S size() const { return original_.size(); }\n    Record get(S i) const\
    \ { return original_.at(i); }\n    Wide score() const { return total_; }\n\n \
    \   // All edits refer to the unchanged original. At a repeated position,\n  \
    \  // only the last listed replacement matters.\n    Wide delta(S l,S r,std::span<const\
    \ Edit> edits) const {\n        check(l,r);\n        for (const auto& e:edits)\n\
    \            if (e.index<l||e.index>=r) throw std::out_of_range(\"sparse inversion\
    \ edit outside range\");\n        if (edits.empty()) return 0;\n        if (edits.size()==1)\
    \ return single(l,r,edits[0]);\n        if (edits.size()==2) {\n            if\
    \ (edits[0].index==edits[1].index) return single(l,r,edits[1]);\n            return\
    \ single(l,r,edits[0])+single(l,r,edits[1])+mutual(edits[0],edits[1]);\n     \
    \   }\n        std::vector<S> order(edits.size());\n        std::iota(order.begin(),order.end(),S{0});\n\
    \        std::sort(order.begin(),order.end(),[&](S a,S b) {\n            return\
    \ edits[a].index==edits[b].index?a<b:edits[a].index<edits[b].index;\n        });\n\
    \        std::vector<Edit> changes;\n        changes.reserve(std::min(edits.size(),r-l));\n\
    \        Wide result=0;\n        for (S i=0;i<order.size();) {\n            auto\
    \ j=i+1;\n            while (j<order.size()&&edits[order[i]].index==edits[order[j]].index)\
    \ ++j;\n            const auto e=edits[order[j-1]];\n            if (e.replacement!=original_[e.index])\
    \ {\n                changes.push_back(e);\n                result+=single(l,r,e);\n\
    \            }\n            i=j;\n        }\n        if (changes.size()==2) return\
    \ result+mutual(changes[0],changes[1]);\n        if (changes.size()>2) return\
    \ result+mutual_many(changes);\n        return result;\n    }\n\n    Wide score_after(std::span<const\
    \ Edit> edits) const { return total_+delta(0,size(),edits); }\n\n    Wide swap_after(S\
    \ i,S j) const {\n        const auto a=get(i),b=get(j);\n        if (i==j||a==b)\
    \ return total_;\n        const std::array<Edit,2> swap{{{i,b},{j,a}}};\n    \
    \    return score_after(swap);\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/WaveletRangeSum.hpp
  isVerificationFile: false
  path: fast/data-structure/SparseInversionEditIndex.hpp
  requiredBy:
  - tests/fast_sparse_inversion_edit_index.cpp
  - benchmarks/sparse_inversion_edits.cpp
  timestamp: '2026-12-22 14:58:09+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/SparseInversionEditIndex.hpp
layout: document
title: "\u5C11\u6570\u4F4D\u7F6E\u306E\u4EEE\u7F6E\u63DB\u306B\u3088\u308B\u533A\u9593\
  \u91CD\u307F\u4ED8\u304D\u8EE2\u5012\u6570\u306E\u5DEE\u5206"
---

## 問題

位置 $i$ に値 $a_i$ と重み $w_i$ を持つ列が与えられる。
各問い合わせで少数の要素を**仮に**置き換え、
区間 $[l,r)$ における重み付き転倒スコアの変化を求める。
スコアは、$l\le i<j<r$ かつ $a_i>a_j$ を満たす組の $w_iw_j$ の総和。
重みがすべて 1 なら通常の転倒数となる。

問い合わせはそれぞれ元の列から始まり、置き換えは次の問い合わせに残らない。
置換後の値を前処理の時点で登録する必要はない。

## API

`#include "fast/data-structure/SparseInversionEditIndex.hpp"`、名前空間は `eez::fast`。

- `SparseInversionEditIndex(records)`：`WeightedInversionRecord{value,weight}` の列、
  または `int64_t` の値の列。値だけなら重みをすべて 1 にする。
  値は符号付き 64 ビット、重みは符号付き 32 ビット。
- `score()`：元の列全体のスコア。
- `delta(l,r, edits)`：区間 $[l,r)$ の「置換後 − 置換前」。
  各指定は `SparseInversionEdit{index,replacement}`。同じ位置が複数回あれば最後だけを使う。
  編集位置はすべて $[l,r)$ 内に置く。区間の元のスコア自体は返さない。
- `score_after(edits)`：仮置換後の列全体のスコア。
- `swap_after(i,j)`：値と重みを組ごと交換した場合の全体スコア。同一位置は元のスコアを返す。
  `size()`、`get(i)` は元の列を参照する。

答えは符号付き 128 ビット整数。等しい値は転倒に含めない。負の重みやスコアも扱う。
空区間に対する編集なしの変化は 0。範囲外の位置・区間や区間の外への編集は `out_of_range`、
列長が `INT_MAX` を超える場合は `length_error`。元の列はコピーする。
この上限と重みの型の下では、旧・新の重み和の差も符号付き 64 ビットに収まり、
組の積を足し引きする途中でも符号付き 128 ビットを超えない。

~~~cpp
#include "fast/data-structure/SparseInversionEditIndex.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::fast;
    const std::int64_t a[]{3,1,2,0};
    const SparseInversionEditIndex index(a);
    const SparseInversionEdit edit[]{ {1,{-2,1}} };
    assert(index.score()==5 && index.score_after(edit)==4);
    assert(index.delta(1,4,edit)==-1);
    assert(index.swap_after(0,3)==0 && index.score()==5);

    const WeightedInversionRecord b[]{ {3,2}, {1,-1} };
    const SparseInversionEditIndex weighted(b);
    const SparseInversionEdit change[]{ {1,{1,3}} };
    assert(weighted.score()==-2 && weighted.score_after(change)==6);
}
~~~

## 仕組み

一つの位置を置き換える差分は、左にあるより大きな値の重みの和と、
右にあるより小さな値の重みの和から求める。元の列に対するこの照会に Wavelet Matrix を使う。

複数の置換では、両端がともに編集された組だけを補正する。
両端が旧・両端が新の寄与を足し、「片方だけ新」の 2 通りを引けばよい。
編集位置を左から走査し、旧値に旧重み、新値に負の新重みを加える Fenwick tree で
この補正をまとめて計算する。

## 計算量

列長 $N$、置換指定数 $K$ とする（同じ位置への指定も含む）。
小さい入力では対数項を少なくとも定数とする。

- 構築 $O(N\log N)$、領域 $O(N\log N)$。
- 差分と置換後スコアは $O(K(\log N+\log K))$、追加領域 $O(K)$。
- 1 組の交換は $O(\log N)$。`score()` は $O(1)$。

列を実際に更新しながら転倒数を管理する場合は、値を事前登録する
[DynamicInversionCount](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html)
も使える。これは仮置換を扱う別の API。

## 実測

`benchmarks/sparse_inversion_edits.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）、前処理を含む。重みなしの比較先は実際の
`DynamicInversionCount` に置換候補を登録し、照会のたびに更新して元に戻す。
重み付きの比較先は圧縮と Fenwick tree で全転倒スコアを毎回作り直す。

| 列長・照会数・1 件の指定数 | 本実装 | 比較先 |
| --- | ---: | ---: |
| 110,000・12,000・7、重みなし | 344 | 2,895 |
| 20,000・550・12、重み付き | 26.9 | 1,394 |
| 42,000・6・42,000、全要素を置換 | 592 | 47.8 |

全体に近い数を書き換える場合は、差分ではなく全体を再計算する方が速い場合がある。

検索例：仮の交換、転倒数の差分、重み付き転倒数、weighted sparse inversion edits。
