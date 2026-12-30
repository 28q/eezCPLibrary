---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicInversionCount.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u5168\u8EE2\u5012\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletRangeSum.hpp
    title: "\u30AD\u30FC\u3068\u91CD\u307F\u3092\u5206\u96E2\u3057\u305F Wavelet Matrix\
      \ \u533A\u9593\u548C"
  - icon: ':warning:'
    path: fast/data-structure/SparseInversionEditIndex.hpp
    title: "\u5C11\u6570\u4F4D\u7F6E\u306E\u4EEE\u7F6E\u63DB\u306B\u3088\u308B\u533A\
      \u9593\u91CD\u307F\u4ED8\u304D\u8EE2\u5012\u6570\u306E\u5DEE\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    return score_after(swap);\n    }\n};\n\n} // namespace eez::fast\n#line 2\
    \ \"daily/data-structure/DynamicInversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#line 9 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// T is an additive abelian group with identity T{}.\ntemplate<class T>\n\
    class RegisteredFenwick2D {\npublic:\n    using Coord = long long;\n    using\
    \ Point = std::pair<Coord,Coord>;\n\nprivate:\n    struct Node {\n        std::vector<Coord>\
    \ ys;\n        std::vector<T> tree;\n    };\n    std::vector<Point> points;\n\
    \    std::vector<Coord> xs;\n    std::vector<Node> nodes;\n\n    static std::size_t\
    \ lowbit(std::size_t i) { return i & (0-i); }\n\npublic:\n    explicit RegisteredFenwick2D(std::span<const\
    \ Point> registered) {\n        points.assign(registered.begin(),registered.end());\n\
    \        std::sort(points.begin(),points.end());\n        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/data-structure/DynamicInversionCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Key,class Less = std::less<Key>>\n\
    class DynamicInversionCount {\n    using S=std::size_t;\n    using I=long long;\n\
    \    using Table=RegisteredFenwick2D<I>;\n    std::vector<Key> keys_;\n    std::vector<I>\
    \ current_;\n    std::vector<std::vector<I>> allowed_;\n    std::optional<Table>\
    \ table_;\n    I total_=0;\n    [[no_unique_address]] Less less_;\n\n    I rank(const\
    \ Key& x) const {\n        return static_cast<I>(std::lower_bound(keys_.begin(),keys_.end(),x,less_)-keys_.begin());\n\
    \    }\n    void index(S i) const { if(i>=current_.size())throw std::out_of_range(\"\
    DynamicInversionCount index\"); }\n    // Earlier keys strictly greater, and later\
    \ keys strictly less.\n    I contribution(S i,I key) const {\n        const auto\
    \ x=static_cast<I>(i), n=static_cast<I>(current_.size()), k=static_cast<I>(keys_.size());\n\
    \        return (table_->prefix(x,k)-table_->prefix(x,key+1))\n              +(table_->prefix(n,key)-table_->prefix(x+1,key));\n\
    \    }\n\npublic:\n    using Candidate=std::pair<S,Key>;\n    DynamicInversionCount(const\
    \ std::vector<Key>& initial,const std::vector<Candidate>& candidates,\n      \
    \                    Less less={})\n        : keys_(initial), current_(initial.size()),\
    \ allowed_(initial.size()), less_(std::move(less)) {\n        if (initial.size()>static_cast<S>(std::numeric_limits<int>::max())\
    \ ||\n            candidates.size()>static_cast<S>(std::numeric_limits<int>::max())-initial.size())\n\
    \            throw std::length_error(\"DynamicInversionCount size\");\n      \
    \  for(const auto& [i,key]:candidates){index(i);keys_.push_back(key);}\n     \
    \   std::stable_sort(keys_.begin(),keys_.end(),less_);\n        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const\
    \ Key& a,const Key& b){\n            return !less_(a,b)&&!less_(b,a);\n      \
    \  }),keys_.end());\n        for(S i=0;i<initial.size();++i) allowed_[i].push_back(current_[i]=rank(initial[i]));\n\
    \        for(const auto& [i,key]:candidates)allowed_[i].push_back(rank(key));\n\
    \        std::vector<typename Table::Point> points;\n        points.reserve(initial.size()+candidates.size());\n\
    \        for(S i=0;i<allowed_.size();++i){\n            auto& row=allowed_[i];\n\
    \            std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \            for(auto x:row)points.emplace_back(static_cast<I>(i),x);\n      \
    \  }\n        table_.emplace(points);\n        for(S i=0;i<current_.size();++i){\n\
    \            total_+=contribution(i,current_[i]);\n            table_->add(static_cast<I>(i),current_[i],1);\n\
    \        }\n    }\n    S size() const { return current_.size(); }\n    std::int64_t\
    \ count() const { return total_; }\n    std::int64_t incident(S i) const { index(i);return\
    \ contribution(i,current_[i]); }\n    typename std::vector<Key>::const_reference\
    \ get(S i) const { index(i);return keys_[current_[i]]; }\n    bool set(S i,const\
    \ Key& value) {\n        index(i);\n        const auto k=rank(value);\n      \
    \  if (static_cast<S>(k)==keys_.size() || less_(value,keys_[k]) ||\n         \
    \   !std::binary_search(allowed_[i].begin(),allowed_[i].end(),k)) return false;\n\
    \        const I old=current_[i],x=static_cast<I>(i);\n        if(old==k)return\
    \ true;\n        total_-=contribution(i,old);\n        table_->add(x,old,-1);\n\
    \        total_+=contribution(i,k);\n        table_->add(x,k,1);\n        current_[i]=k;\n\
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"benchmarks/sparse_inversion_edits.cpp\"\
    \n#include <chrono>\n#line 7 \"benchmarks/sparse_inversion_edits.cpp\"\n#include\
    \ <iomanip>\n#include <iostream>\n#line 10 \"benchmarks/sparse_inversion_edits.cpp\"\
    \n#include <random>\n#line 13 \"benchmarks/sparse_inversion_edits.cpp\"\n#include\
    \ <string_view>\n#line 15 \"benchmarks/sparse_inversion_edits.cpp\"\n\nusing namespace\
    \ eez::fast;\n\nnamespace {\nusing Index=SparseInversionEditIndex;\nusing Record=WeightedInversionRecord;\n\
    using Edit=SparseInversionEdit;\nusing I=std::int64_t;\nusing Wide=Index::Wide;\n\
    using Clock=std::chrono::steady_clock;\nstruct Report {double build,queries,total;std::vector<Wide>\
    \ answers;};\n\nconst auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};\n\
    double median(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}\n\
    \ntemplate<class Data>\nReport indexed(const Data& data,const std::vector<std::vector<Edit>>&\
    \ q) {\n    const auto begin=Clock::now();\n    const Index index(data);\n   \
    \ const auto built=Clock::now();\n    std::vector<Wide> answer;\n    for (const\
    \ auto& edits:q) answer.push_back(index.score_after(edits));\n    const auto done=Clock::now();\n\
    \    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\nReport registered_rollback(const std::vector<I>& data,const std::vector<std::vector<Edit>>&\
    \ q) {\n    const auto begin=Clock::now();\n    std::vector<eez::daily::DynamicInversionCount<I>::Candidate>\
    \ candidates;\n    for (const auto& edits:q) for (const auto e:edits) candidates.emplace_back(e.index,e.replacement.value);\n\
    \    eez::daily::DynamicInversionCount d(data,candidates);\n    const auto built=Clock::now();\n\
    \    std::vector<Wide> answer;\n    for (const auto& edits:q) {\n        for (const\
    \ auto e:edits)\n            if (!d.set(e.index,e.replacement.value)) throw std::runtime_error(\"\
    registration error\");\n        answer.push_back(d.count());\n        for (const\
    \ auto e:edits)\n            if (!d.set(e.index,data[e.index])) throw std::runtime_error(\"\
    restore error\");\n    }\n    const auto done=Clock::now();\n    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\nWide rebuild_score(std::span<const Record> a) {\n    std::vector<std::size_t>\
    \ order(a.size()),rank(a.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](std::size_t u,std::size_t v){return\
    \ a[u].value<a[v].value;});\n    std::size_t kinds=0;\n    for (std::size_t i=0;i<order.size();++i)\
    \ {\n        if (!i||a[order[i]].value!=a[order[i-1]].value) ++kinds;\n      \
    \  rank[order[i]]=kinds-1;\n    }\n    eez::daily::FenwickTree<I> d(kinds);\n\
    \    Wide count=0;\n    for (auto i=a.size();i--;) {\n        count+=Wide(a[i].weight)*d.prefix_sum(rank[i]);\n\
    \        d.add(rank[i],a[i].weight);\n    }\n    return count;\n}\n\nReport rebuilt(const\
    \ std::vector<Record>& data,const std::vector<std::vector<Edit>>& q) {\n    const\
    \ auto begin=Clock::now();\n    std::vector<Record> changed=data;\n    const auto\
    \ built=Clock::now();\n    std::vector<Wide> answer;\n    for (const auto& edits:q)\
    \ {\n        for (const auto e:edits) changed[e.index]=e.replacement;\n      \
    \  answer.push_back(rebuild_score(changed));\n        for (const auto e:edits)\
    \ changed[e.index]=data[e.index];\n    }\n    const auto done=Clock::now();\n\
    \    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\ntemplate<class F,class G>\nvoid compare(std::string_view name,std::size_t\
    \ n,std::size_t q,std::size_t k,F a,G b) {\n    std::vector<double> fast,slow,fast_build,slow_build,fast_ask,slow_ask;\n\
    \    for (int repetition=0;repetition<3;++repetition) {\n        Report x,y;\n\
    \        if (repetition%2) {x=a();y=b();}\n        else {y=b();x=a();}\n     \
    \   if (x.answers!=y.answers) throw std::runtime_error(\"inversion edit benchmark\
    \ disagrees\");\n        fast.push_back(x.total);slow.push_back(y.total);\n  \
    \      fast_build.push_back(x.build);slow_build.push_back(y.build);\n        fast_ask.push_back(x.queries);slow_ask.push_back(y.queries);\n\
    \    }\n    std::cout<<name<<\" N=\"<<n<<\" Q=\"<<q<<\" K=\"<<k<<std::fixed<<std::setprecision(2)\n\
    \             <<\" indexed=\"<<median(fast)<<\"ms (build=\"<<median(fast_build)<<\"\
    \ ask=\"<<median(fast_ask)\n             <<\") baseline=\"<<median(slow)<<\"ms\
    \ (build=\"<<median(slow_build)<<\" ask=\"<<median(slow_ask)\n             <<\"\
    )\\n\";\n}\n\nvoid unweighted() {\n    constexpr std::size_t n=110000,q=12000,k=7;\n\
    \    std::mt19937_64 rng(222318);\n    std::vector<I> a(n);\n    for (auto& x:a)\
    \ x=static_cast<I>(rng()%1000000)-500000;\n    std::vector<std::vector<Edit>>\
    \ edits(q);\n    for (auto& list:edits) for (std::size_t j=0;j<k;++j)\n      \
    \  list.push_back({rng()%n,{static_cast<I>(rng()%1000000)-500000,1}});\n    compare(\"\
    registered unweighted rollback\",n,q,k,\n        [&]{return indexed(a,edits);},[&]{return\
    \ registered_rollback(a,edits);});\n}\n\nvoid weighted(std::string_view title,std::size_t\
    \ n,std::size_t q,std::size_t k,bool dense) {\n    std::mt19937_64 rng(222321);\n\
    \    const auto record=[&] {\n        return Record{static_cast<I>(rng()%1000000)-500000,static_cast<std::int32_t>(rng()%20001)-10000};\n\
    \    };\n    std::vector<Record> a(n);\n    for (auto& x:a) x=record();\n    std::vector<std::vector<Edit>>\
    \ edits(q);\n    for (auto& list:edits) for (std::size_t j=0;j<k;++j)\n      \
    \  list.push_back({dense?j:rng()%n,record()});\n    compare(title,n,q,k,[&]{return\
    \ indexed(a,edits);},[&]{return rebuilt(a,edits);});\n}\n\n} // namespace\n\n\
    int main() {\n    unweighted();\n    weighted(\"weighted sparse\",20000,550,12,false);\n\
    \    weighted(\"weighted dense\",42000,6,42000,true);\n}\n"
  code: "#include \"../fast/data-structure/SparseInversionEditIndex.hpp\"\n#include\
    \ \"../daily/data-structure/DynamicInversionCount.hpp\"\n#include <algorithm>\n\
    #include <chrono>\n#include <cstddef>\n#include <cstdint>\n#include <iomanip>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <span>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nusing namespace\
    \ eez::fast;\n\nnamespace {\nusing Index=SparseInversionEditIndex;\nusing Record=WeightedInversionRecord;\n\
    using Edit=SparseInversionEdit;\nusing I=std::int64_t;\nusing Wide=Index::Wide;\n\
    using Clock=std::chrono::steady_clock;\nstruct Report {double build,queries,total;std::vector<Wide>\
    \ answers;};\n\nconst auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};\n\
    double median(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}\n\
    \ntemplate<class Data>\nReport indexed(const Data& data,const std::vector<std::vector<Edit>>&\
    \ q) {\n    const auto begin=Clock::now();\n    const Index index(data);\n   \
    \ const auto built=Clock::now();\n    std::vector<Wide> answer;\n    for (const\
    \ auto& edits:q) answer.push_back(index.score_after(edits));\n    const auto done=Clock::now();\n\
    \    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\nReport registered_rollback(const std::vector<I>& data,const std::vector<std::vector<Edit>>&\
    \ q) {\n    const auto begin=Clock::now();\n    std::vector<eez::daily::DynamicInversionCount<I>::Candidate>\
    \ candidates;\n    for (const auto& edits:q) for (const auto e:edits) candidates.emplace_back(e.index,e.replacement.value);\n\
    \    eez::daily::DynamicInversionCount d(data,candidates);\n    const auto built=Clock::now();\n\
    \    std::vector<Wide> answer;\n    for (const auto& edits:q) {\n        for (const\
    \ auto e:edits)\n            if (!d.set(e.index,e.replacement.value)) throw std::runtime_error(\"\
    registration error\");\n        answer.push_back(d.count());\n        for (const\
    \ auto e:edits)\n            if (!d.set(e.index,data[e.index])) throw std::runtime_error(\"\
    restore error\");\n    }\n    const auto done=Clock::now();\n    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\nWide rebuild_score(std::span<const Record> a) {\n    std::vector<std::size_t>\
    \ order(a.size()),rank(a.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](std::size_t u,std::size_t v){return\
    \ a[u].value<a[v].value;});\n    std::size_t kinds=0;\n    for (std::size_t i=0;i<order.size();++i)\
    \ {\n        if (!i||a[order[i]].value!=a[order[i-1]].value) ++kinds;\n      \
    \  rank[order[i]]=kinds-1;\n    }\n    eez::daily::FenwickTree<I> d(kinds);\n\
    \    Wide count=0;\n    for (auto i=a.size();i--;) {\n        count+=Wide(a[i].weight)*d.prefix_sum(rank[i]);\n\
    \        d.add(rank[i],a[i].weight);\n    }\n    return count;\n}\n\nReport rebuilt(const\
    \ std::vector<Record>& data,const std::vector<std::vector<Edit>>& q) {\n    const\
    \ auto begin=Clock::now();\n    std::vector<Record> changed=data;\n    const auto\
    \ built=Clock::now();\n    std::vector<Wide> answer;\n    for (const auto& edits:q)\
    \ {\n        for (const auto e:edits) changed[e.index]=e.replacement;\n      \
    \  answer.push_back(rebuild_score(changed));\n        for (const auto e:edits)\
    \ changed[e.index]=data[e.index];\n    }\n    const auto done=Clock::now();\n\
    \    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};\n\
    }\n\ntemplate<class F,class G>\nvoid compare(std::string_view name,std::size_t\
    \ n,std::size_t q,std::size_t k,F a,G b) {\n    std::vector<double> fast,slow,fast_build,slow_build,fast_ask,slow_ask;\n\
    \    for (int repetition=0;repetition<3;++repetition) {\n        Report x,y;\n\
    \        if (repetition%2) {x=a();y=b();}\n        else {y=b();x=a();}\n     \
    \   if (x.answers!=y.answers) throw std::runtime_error(\"inversion edit benchmark\
    \ disagrees\");\n        fast.push_back(x.total);slow.push_back(y.total);\n  \
    \      fast_build.push_back(x.build);slow_build.push_back(y.build);\n        fast_ask.push_back(x.queries);slow_ask.push_back(y.queries);\n\
    \    }\n    std::cout<<name<<\" N=\"<<n<<\" Q=\"<<q<<\" K=\"<<k<<std::fixed<<std::setprecision(2)\n\
    \             <<\" indexed=\"<<median(fast)<<\"ms (build=\"<<median(fast_build)<<\"\
    \ ask=\"<<median(fast_ask)\n             <<\") baseline=\"<<median(slow)<<\"ms\
    \ (build=\"<<median(slow_build)<<\" ask=\"<<median(slow_ask)\n             <<\"\
    )\\n\";\n}\n\nvoid unweighted() {\n    constexpr std::size_t n=110000,q=12000,k=7;\n\
    \    std::mt19937_64 rng(222318);\n    std::vector<I> a(n);\n    for (auto& x:a)\
    \ x=static_cast<I>(rng()%1000000)-500000;\n    std::vector<std::vector<Edit>>\
    \ edits(q);\n    for (auto& list:edits) for (std::size_t j=0;j<k;++j)\n      \
    \  list.push_back({rng()%n,{static_cast<I>(rng()%1000000)-500000,1}});\n    compare(\"\
    registered unweighted rollback\",n,q,k,\n        [&]{return indexed(a,edits);},[&]{return\
    \ registered_rollback(a,edits);});\n}\n\nvoid weighted(std::string_view title,std::size_t\
    \ n,std::size_t q,std::size_t k,bool dense) {\n    std::mt19937_64 rng(222321);\n\
    \    const auto record=[&] {\n        return Record{static_cast<I>(rng()%1000000)-500000,static_cast<std::int32_t>(rng()%20001)-10000};\n\
    \    };\n    std::vector<Record> a(n);\n    for (auto& x:a) x=record();\n    std::vector<std::vector<Edit>>\
    \ edits(q);\n    for (auto& list:edits) for (std::size_t j=0;j<k;++j)\n      \
    \  list.push_back({dense?j:rng()%n,record()});\n    compare(title,n,q,k,[&]{return\
    \ indexed(a,edits);},[&]{return rebuilt(a,edits);});\n}\n\n} // namespace\n\n\
    int main() {\n    unweighted();\n    weighted(\"weighted sparse\",20000,550,12,false);\n\
    \    weighted(\"weighted dense\",42000,6,42000,true);\n}\n"
  dependsOn:
  - fast/data-structure/SparseInversionEditIndex.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/WaveletRangeSum.hpp
  - daily/data-structure/DynamicInversionCount.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: benchmarks/sparse_inversion_edits.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:58:09+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/sparse_inversion_edits.cpp
layout: document
redirect_from:
- /library/benchmarks/sparse_inversion_edits.cpp
- /library/benchmarks/sparse_inversion_edits.cpp.html
title: benchmarks/sparse_inversion_edits.cpp
---
