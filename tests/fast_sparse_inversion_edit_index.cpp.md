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
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"tests/fast_sparse_inversion_edit_index.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/fast_sparse_inversion_edit_index.cpp\"\n\
    #include <iostream>\n#line 9 \"tests/fast_sparse_inversion_edit_index.cpp\"\n\
    #include <random>\n#line 13 \"tests/fast_sparse_inversion_edit_index.cpp\"\n\n\
    using namespace eez::fast;\n\nnamespace {\n\nusing Index=SparseInversionEditIndex;\n\
    using Record=WeightedInversionRecord;\nusing Edit=SparseInversionEdit;\nusing\
    \ Wide=Index::Wide;\nusing I=std::int64_t;\nusing W=std::int32_t;\n\nWide brute(const\
    \ std::vector<Record>& a,std::size_t l,std::size_t r) {\n    Wide value=0;\n \
    \   for (auto i=l;i<r;++i) for (auto j=i+1;j<r;++j)\n        if (a[i].value>a[j].value)\
    \ value+=Wide(a[i].weight)*a[j].weight;\n    return value;\n}\ntemplate<class\
    \ Error,class F>\nvoid throws(F f) {\n    try { f();assert(false); }\n    catch\
    \ (const Error&) {}\n}\nvoid controls() {\n    const Index empty(std::span<const\
    \ I>{});\n    assert(empty.size()==0&&empty.score()==0&&empty.score_after({})==0&&empty.delta(0,0,{})==0);\n\
    \    throws<std::out_of_range>([&]{(void)empty.swap_after(0,0);});\n    const\
    \ I values[]{3,1,2,0};\n    const Index ind(values);\n    assert(ind.score()==5&&ind.get(1)==(Record{1,1}));\n\
    \    assert(ind.swap_after(0,3)==0&&ind.swap_after(3,0)==0&&ind.swap_after(1,1)==5);\n\
    \    const Edit repeated[]{{1,{5,1}},{1,{-2,1}}};\n    assert(ind.score_after(repeated)==4&&ind.score()==5);\n\
    \    const Edit rewind[]{{1,{5,2}},{0,{3,1}},{1,{1,1}},{0,{3,1}}};\n    assert(ind.score_after(rewind)==5);\n\
    \    const Edit outside[]{{0,{0,1}}};\n    throws<std::out_of_range>([&]{(void)ind.delta(1,3,outside);});\n\
    \    throws<std::out_of_range>([&]{(void)ind.delta(3,2,{});});\n    throws<std::out_of_range>([&]{(void)ind.delta(0,5,{});});\n\
    \    throws<std::out_of_range>([&]{(void)ind.swap_after(0,8);});\n\n    const\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    const\
    \ W low=std::numeric_limits<W>::min(),high=std::numeric_limits<W>::max();\n  \
    \  std::vector<Record> a{{hi,low},{hi,high},{lo,low},{lo,high},{0,0},{lo,high}};\n\
    \    const Index weighted(a);\n    assert(weighted.score()==brute(a,0,a.size()));\n\
    \    const std::vector<Edit> x{{2,{hi,low}},{0,{lo,high}},{5,{hi,high}},{2,{hi,high}}};\n\
    \    auto b=a;\n    for (const auto& e:x) b[e.index]=e.replacement;\n    assert(weighted.score_after(x)==brute(b,0,b.size()));\n\
    \    const auto prev=weighted.get(0);\n    a.clear();\n    assert(weighted.get(0)==prev);\n\
    }\n\nstd::size_t wide() {\n    constexpr std::size_t n=167000,k=16;\n    const\
    \ auto weight=std::numeric_limits<W>::min();\n    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    std::vector<Record> a(n,Record{hi,weight});\n    std::fill(a.begin()+n/2,a.end(),Record{lo,weight});\n\
    \    const Index w(a);\n    const Wide product=Wide(weight)*weight;\n    const\
    \ Wide original=Wide(n/2)*(n-n/2)*product;\n    assert(w.score()==original&&w.score()>std::numeric_limits<I>::max());\n\
    \    assert(w.swap_after(0,n-1)==original-Wide(n-1)*product);\n    std::vector<Edit>\
    \ e;\n    for (std::size_t i=0;i<k;++i) e.push_back({i,{lo,weight}});\n    assert(w.score_after(e)==original-Wide(k)*(n-n/2)*product);\n\
    \    assert(w.delta(0,n/2+100,e)==-Wide(k)*100*product);\n    return 4;\n}\n\n\
    std::size_t compare_actual_dynamic() {\n    std::mt19937_64 rng(222311);\n   \
    \ std::size_t checks=0;\n    for (int t=0;t<110;++t) {\n        constexpr std::size_t\
    \ n=180;\n        std::vector<I> a(n);\n        for (auto& x:a) x=static_cast<I>(rng()%37)-18;\n\
    \        std::vector<eez::daily::DynamicInversionCount<I>::Candidate> candidates;\n\
    \        std::vector<std::vector<Edit>> queries;\n        for (int j=0;j<100;++j)\
    \ {\n            auto& q=queries.emplace_back();\n            for (std::size_t\
    \ i=0,m=rng()%12;i<m;++i) {\n                const auto at=rng()%n;\n        \
    \        const auto x=static_cast<I>(rng()%59)-29;\n                q.push_back({at,{x,1}});\n\
    \                candidates.emplace_back(at,x);\n            }\n        }\n  \
    \      const Index frozen(a);\n        eez::daily::DynamicInversionCount<I> live(a,candidates);\n\
    \        assert(frozen.score()==live.count());\n        for (const auto& q:queries)\
    \ {\n            for (auto e:q) {\n                const bool changed=live.set(e.index,e.replacement.value);\n\
    \                assert(changed);\n            }\n            assert(frozen.score_after(q)==live.count());\n\
    \            for (auto e:q) {\n                const bool restored=live.set(e.index,a[e.index]);\n\
    \                assert(restored);\n            }\n            assert(frozen.score()==live.count());\n\
    \            ++checks;\n        }\n    }\n    return checks;\n}\n\n} // namespace\n\
    \nint main() {\n    controls();\n    std::size_t checks=wide(),swaps=0;\n    std::mt19937_64\
    \ rng(222320);\n    const auto random_record=[&]() {\n        const I x=rng()%5==0?std::numeric_limits<I>::max():rng()%5==0?std::numeric_limits<I>::min():\n\
    \            static_cast<I>(rng()%23)-11;\n        const W w=rng()%5==0?std::numeric_limits<W>::min():rng()%5==0?std::numeric_limits<W>::max():\n\
    \            static_cast<W>(rng()%33)-16;\n        return Record{x,w};\n    };\n\
    \    for (int rep=0;rep<3400;++rep) {\n        const auto n=rng()%44;\n      \
    \  std::vector<Record> a(n);\n        for (auto& x:a) x=random_record();\n   \
    \     const Index ind(a);\n        const auto all=brute(a,0,n);\n        assert(ind.score()==all);\n\
    \        for (int j=0;j<39;++j) {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            std::vector<Edit> q;\n    \
    \        if (l<r) for (std::size_t i=0,m=(j%5?rng()%30:j%3);i<m;++i)\n       \
    \         q.push_back({l+rng()%(r-l),random_record()});\n            auto b=a;\n\
    \            for (const auto e:q) b[e.index]=e.replacement;\n            assert(ind.delta(l,r,q)==brute(b,l,r)-brute(a,l,r));\n\
    \            assert(ind.score_after(q)==brute(b,0,n));\n            ++checks;\n\
    \        }\n        if (n) for (int j=0;j<5;++j) {\n            auto b=a;\n  \
    \          const auto u=rng()%n,v=rng()%n;\n            std::swap(b[u],b[v]);\n\
    \            assert(ind.swap_after(u,v)==brute(b,0,n));\n            ++swaps;\n\
    \        }\n    }\n    const auto old_checks=compare_actual_dynamic();\n    std::cout<<checks<<\"\
    \ independent weighted sparse edits, \"<<swaps\n             <<\" swaps, \"<<old_checks<<\"\
    \ real DynamicInversionCount comparisons\\n\";\n}\n"
  code: "#include \"../fast/data-structure/SparseInversionEditIndex.hpp\"\n#include\
    \ \"../daily/data-structure/DynamicInversionCount.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nusing namespace eez::fast;\n\nnamespace {\n\nusing Index=SparseInversionEditIndex;\n\
    using Record=WeightedInversionRecord;\nusing Edit=SparseInversionEdit;\nusing\
    \ Wide=Index::Wide;\nusing I=std::int64_t;\nusing W=std::int32_t;\n\nWide brute(const\
    \ std::vector<Record>& a,std::size_t l,std::size_t r) {\n    Wide value=0;\n \
    \   for (auto i=l;i<r;++i) for (auto j=i+1;j<r;++j)\n        if (a[i].value>a[j].value)\
    \ value+=Wide(a[i].weight)*a[j].weight;\n    return value;\n}\ntemplate<class\
    \ Error,class F>\nvoid throws(F f) {\n    try { f();assert(false); }\n    catch\
    \ (const Error&) {}\n}\nvoid controls() {\n    const Index empty(std::span<const\
    \ I>{});\n    assert(empty.size()==0&&empty.score()==0&&empty.score_after({})==0&&empty.delta(0,0,{})==0);\n\
    \    throws<std::out_of_range>([&]{(void)empty.swap_after(0,0);});\n    const\
    \ I values[]{3,1,2,0};\n    const Index ind(values);\n    assert(ind.score()==5&&ind.get(1)==(Record{1,1}));\n\
    \    assert(ind.swap_after(0,3)==0&&ind.swap_after(3,0)==0&&ind.swap_after(1,1)==5);\n\
    \    const Edit repeated[]{{1,{5,1}},{1,{-2,1}}};\n    assert(ind.score_after(repeated)==4&&ind.score()==5);\n\
    \    const Edit rewind[]{{1,{5,2}},{0,{3,1}},{1,{1,1}},{0,{3,1}}};\n    assert(ind.score_after(rewind)==5);\n\
    \    const Edit outside[]{{0,{0,1}}};\n    throws<std::out_of_range>([&]{(void)ind.delta(1,3,outside);});\n\
    \    throws<std::out_of_range>([&]{(void)ind.delta(3,2,{});});\n    throws<std::out_of_range>([&]{(void)ind.delta(0,5,{});});\n\
    \    throws<std::out_of_range>([&]{(void)ind.swap_after(0,8);});\n\n    const\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    const\
    \ W low=std::numeric_limits<W>::min(),high=std::numeric_limits<W>::max();\n  \
    \  std::vector<Record> a{{hi,low},{hi,high},{lo,low},{lo,high},{0,0},{lo,high}};\n\
    \    const Index weighted(a);\n    assert(weighted.score()==brute(a,0,a.size()));\n\
    \    const std::vector<Edit> x{{2,{hi,low}},{0,{lo,high}},{5,{hi,high}},{2,{hi,high}}};\n\
    \    auto b=a;\n    for (const auto& e:x) b[e.index]=e.replacement;\n    assert(weighted.score_after(x)==brute(b,0,b.size()));\n\
    \    const auto prev=weighted.get(0);\n    a.clear();\n    assert(weighted.get(0)==prev);\n\
    }\n\nstd::size_t wide() {\n    constexpr std::size_t n=167000,k=16;\n    const\
    \ auto weight=std::numeric_limits<W>::min();\n    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    std::vector<Record> a(n,Record{hi,weight});\n    std::fill(a.begin()+n/2,a.end(),Record{lo,weight});\n\
    \    const Index w(a);\n    const Wide product=Wide(weight)*weight;\n    const\
    \ Wide original=Wide(n/2)*(n-n/2)*product;\n    assert(w.score()==original&&w.score()>std::numeric_limits<I>::max());\n\
    \    assert(w.swap_after(0,n-1)==original-Wide(n-1)*product);\n    std::vector<Edit>\
    \ e;\n    for (std::size_t i=0;i<k;++i) e.push_back({i,{lo,weight}});\n    assert(w.score_after(e)==original-Wide(k)*(n-n/2)*product);\n\
    \    assert(w.delta(0,n/2+100,e)==-Wide(k)*100*product);\n    return 4;\n}\n\n\
    std::size_t compare_actual_dynamic() {\n    std::mt19937_64 rng(222311);\n   \
    \ std::size_t checks=0;\n    for (int t=0;t<110;++t) {\n        constexpr std::size_t\
    \ n=180;\n        std::vector<I> a(n);\n        for (auto& x:a) x=static_cast<I>(rng()%37)-18;\n\
    \        std::vector<eez::daily::DynamicInversionCount<I>::Candidate> candidates;\n\
    \        std::vector<std::vector<Edit>> queries;\n        for (int j=0;j<100;++j)\
    \ {\n            auto& q=queries.emplace_back();\n            for (std::size_t\
    \ i=0,m=rng()%12;i<m;++i) {\n                const auto at=rng()%n;\n        \
    \        const auto x=static_cast<I>(rng()%59)-29;\n                q.push_back({at,{x,1}});\n\
    \                candidates.emplace_back(at,x);\n            }\n        }\n  \
    \      const Index frozen(a);\n        eez::daily::DynamicInversionCount<I> live(a,candidates);\n\
    \        assert(frozen.score()==live.count());\n        for (const auto& q:queries)\
    \ {\n            for (auto e:q) {\n                const bool changed=live.set(e.index,e.replacement.value);\n\
    \                assert(changed);\n            }\n            assert(frozen.score_after(q)==live.count());\n\
    \            for (auto e:q) {\n                const bool restored=live.set(e.index,a[e.index]);\n\
    \                assert(restored);\n            }\n            assert(frozen.score()==live.count());\n\
    \            ++checks;\n        }\n    }\n    return checks;\n}\n\n} // namespace\n\
    \nint main() {\n    controls();\n    std::size_t checks=wide(),swaps=0;\n    std::mt19937_64\
    \ rng(222320);\n    const auto random_record=[&]() {\n        const I x=rng()%5==0?std::numeric_limits<I>::max():rng()%5==0?std::numeric_limits<I>::min():\n\
    \            static_cast<I>(rng()%23)-11;\n        const W w=rng()%5==0?std::numeric_limits<W>::min():rng()%5==0?std::numeric_limits<W>::max():\n\
    \            static_cast<W>(rng()%33)-16;\n        return Record{x,w};\n    };\n\
    \    for (int rep=0;rep<3400;++rep) {\n        const auto n=rng()%44;\n      \
    \  std::vector<Record> a(n);\n        for (auto& x:a) x=random_record();\n   \
    \     const Index ind(a);\n        const auto all=brute(a,0,n);\n        assert(ind.score()==all);\n\
    \        for (int j=0;j<39;++j) {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            std::vector<Edit> q;\n    \
    \        if (l<r) for (std::size_t i=0,m=(j%5?rng()%30:j%3);i<m;++i)\n       \
    \         q.push_back({l+rng()%(r-l),random_record()});\n            auto b=a;\n\
    \            for (const auto e:q) b[e.index]=e.replacement;\n            assert(ind.delta(l,r,q)==brute(b,l,r)-brute(a,l,r));\n\
    \            assert(ind.score_after(q)==brute(b,0,n));\n            ++checks;\n\
    \        }\n        if (n) for (int j=0;j<5;++j) {\n            auto b=a;\n  \
    \          const auto u=rng()%n,v=rng()%n;\n            std::swap(b[u],b[v]);\n\
    \            assert(ind.swap_after(u,v)==brute(b,0,n));\n            ++swaps;\n\
    \        }\n    }\n    const auto old_checks=compare_actual_dynamic();\n    std::cout<<checks<<\"\
    \ independent weighted sparse edits, \"<<swaps\n             <<\" swaps, \"<<old_checks<<\"\
    \ real DynamicInversionCount comparisons\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/SparseInversionEditIndex.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/WaveletRangeSum.hpp
  - daily/data-structure/DynamicInversionCount.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: tests/fast_sparse_inversion_edit_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:58:09+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_sparse_inversion_edit_index.cpp
layout: document
redirect_from:
- /library/tests/fast_sparse_inversion_edit_index.cpp
- /library/tests/fast_sparse_inversion_edit_index.cpp.html
title: tests/fast_sparse_inversion_edit_index.cpp
---
