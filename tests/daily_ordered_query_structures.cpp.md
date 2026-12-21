---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicPermutationCycles.hpp
    title: "\u51FA\u8FBA\u4EA4\u63DB\u3067\u304D\u308B\u7F6E\u63DB\u306E\u5DE1\u56DE"
  - icon: ':warning:'
    path: daily/data-structure/FractionalCascade.hpp
    title: "\u8907\u6570\u306E\u6574\u5217\u6E08\u307F\u5217\u3067\u540C\u3058\u5024\
      \u3092\u4E8C\u5206\u63A2\u7D22"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/MinMaxHeap.hpp
    title: "\u6700\u5C0F\u30FB\u6700\u5927\u3092\u53D6\u308A\u51FA\u305B\u308B\u4E21\
      \u7AEF\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletRangeSum.hpp
    title: "\u30AD\u30FC\u3068\u91CD\u307F\u3092\u5206\u96E2\u3057\u305F Wavelet Matrix\
      \ \u533A\u9593\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicPermutationCycles.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPermutationCycles.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPermutationCycles\
    \ {\n    static constexpr int nil = -1;\n    struct Node { std::uint64_t priority;\
    \ int left = nil, right = nil, parent = nil, size = 1; };\n    std::vector<Node>\
    \ nodes_;\n    int count_ = 0;\n    int len(int u) const { return u == nil ? 0\
    \ : nodes_[u].size; }\n    void root(int u) { if (u != nil) nodes_[u].parent =\
    \ nil; }\n    void pull(int u) {\n        auto& a = nodes_[u];\n        a.size\
    \ = 1 + len(a.left) + len(a.right);\n        if (a.left != nil) nodes_[a.left].parent\
    \ = u;\n        if (a.right != nil) nodes_[a.right].parent = u;\n    }\n    int\
    \ merge(int a,int b) {\n        if (a == nil || b == nil) { int u = a == nil ?\
    \ b : a; root(u); return u; }\n        if (nodes_[a].priority < nodes_[b].priority)\
    \ {\n            nodes_[a].right = merge(nodes_[a].right,b);\n            pull(a);\
    \ root(a); return a;\n        }\n        nodes_[b].left = merge(a,nodes_[b].left);\n\
    \        pull(b); root(b); return b;\n    }\n    std::pair<int,int> split(int\
    \ u,int k) {\n        if (u == nil) return {nil,nil};\n        int before = len(nodes_[u].left);\n\
    \        if (k <= before) {\n            auto [a,b] = split(nodes_[u].left,k);\n\
    \            nodes_[u].left = b; pull(u); root(u);\n            return {a,u};\n\
    \        }\n        auto [a,b] = split(nodes_[u].right,k-before-1);\n        nodes_[u].right\
    \ = a; pull(u); root(u);\n        return {u,b};\n    }\n    std::pair<int,int>\
    \ root_rank(int u) const {\n        int rank = len(nodes_[u].left);\n        while\
    \ (nodes_[u].parent != nil) {\n            const int p = nodes_[u].parent;\n \
    \           if (nodes_[p].right == u) rank += 1 + len(nodes_[p].left);\n     \
    \       u = p;\n        }\n        return {u,rank};\n    }\n    int rotate_after(int\
    \ tree,int rank) {\n        auto [left,right] = split(tree,rank+1);\n        return\
    \ merge(right,left);\n    }\n    int select(int u,int i) const {\n        while\
    \ (true) {\n            int l = nodes_[u].left, before = len(l);\n           \
    \ if (i == before) return u;\n            if (i < before) u = l;\n           \
    \ else { i -= before+1; u = nodes_[u].right; }\n        }\n    }\n    void vertex(int\
    \ x) const {\n        if (x < 0 || static_cast<std::size_t>(x) >= nodes_.size())\n\
    \            throw std::out_of_range(\"DynamicPermutationCycles vertex\");\n \
    \   }\n    static std::uint64_t mix(std::uint64_t x) {\n        x = (x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x = (x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n \
    \   }\n\npublic:\n    explicit DynamicPermutationCycles(const std::vector<int>&\
    \ permutation,\n                                      std::uint64_t seed = 0x1629a557baf0a63dULL)\
    \ {\n        if (permutation.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"DynamicPermutationCycles size\");\n   \
    \     std::vector<bool> seen(permutation.size());\n        for (int x : permutation)\
    \ {\n            if (x < 0 || static_cast<std::size_t>(x) >= seen.size() || seen[x])\n\
    \                throw std::invalid_argument(\"DynamicPermutationCycles invalid\
    \ permutation\");\n            seen[x] = true;\n        }\n        nodes_.reserve(permutation.size());\n\
    \        for (std::size_t i = 0; i < permutation.size(); ++i)\n            nodes_.push_back({mix(seed\
    \ += 0x9e3779b97f4a7c15ULL)});\n        seen.assign(seen.size(),false);\n    \
    \    for (int i = 0; i < static_cast<int>(permutation.size()); ++i) if (!seen[i])\
    \ {\n            ++count_;\n            int tree = nil, u = i;\n            do\
    \ {\n                seen[u] = true; tree = merge(tree,u); u = permutation[u];\n\
    \            } while (u != i);\n        }\n    }\n    int cycle_count() const\
    \ { return count_; }\n    int cycle_size(int u) const { vertex(u); return len(root_rank(u).first);\
    \ }\n    bool same_cycle(int u,int v) const { vertex(u); vertex(v); return root_rank(u).first\
    \ == root_rank(v).first; }\n    int successor(int u,std::uint64_t k = 1) const\
    \ {\n        vertex(u);\n        auto [t,r] = root_rank(u);\n        return select(t,static_cast<int>((std::uint64_t(r)\
    \ + k % std::uint64_t(len(t))) % std::uint64_t(len(t))));\n    }\n    void swap_successors(int\
    \ u,int v) {\n        vertex(u); vertex(v);\n        if (u == v) return;\n   \
    \     auto [a,i] = root_rank(u);\n        auto [b,j] = root_rank(v);\n       \
    \ a = rotate_after(a,i);\n        if (root_rank(v).first == a) {\n           \
    \ split(a,root_rank(v).second+1); ++count_;\n        } else {\n            merge(a,rotate_after(b,j));\
    \ --count_;\n        }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FractionalCascade.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FractionalCascade.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/data-structure/FractionalCascade.hpp\"\n\
    #include <functional>\n#line 9 \"daily/data-structure/FractionalCascade.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<class Key, class Less = std::less<Key>>\n\
    class FractionalCascade {\n    using S = std::size_t;\n    struct Entry { Key\
    \ key; S rank, down; };\n    std::vector<std::vector<Entry>> levels_;\n    std::vector<S>\
    \ sizes_;\n    [[no_unique_address]] Less less_;\n\n    bool before(const Key&\
    \ a, const Key& key, bool upper) const {\n        return upper ? !less_(key, a)\
    \ : less_(a, key);\n    }\n    std::vector<S> query(S l, S r, const Key& key,\
    \ bool upper) const {\n        if (l > r || r > levels_.size()) throw std::out_of_range(\"\
    FractionalCascade catalogs\");\n        std::vector<S> result;\n        if (l\
    \ == r) return result;\n        result.reserve(r - l);\n        const auto& start\
    \ = levels_[l];\n        S p = static_cast<S>(std::partition_point(start.begin(),\
    \ start.end(),\n            [&](const Entry& e) { return before(e.key, key, upper);\
    \ }) - start.begin());\n        for (S i = l; i < r; ++i) {\n            const\
    \ auto& here = levels_[i];\n            result.push_back(p == here.size() ? sizes_[i]\
    \ : here[p].rank);\n            if (i == r - 1) break;\n            const auto&\
    \ next = levels_[i+1];\n            p = p == here.size() ? next.size() : here[p].down;\n\
    \            // Every second entry of next is in here, so at most one is missed.\n\
    \            if (p && !before(next[p-1].key, key, upper)) --p;\n        }\n  \
    \      return result;\n    }\n\npublic:\n    explicit FractionalCascade(const\
    \ std::vector<std::vector<Key>>& catalogs, Less less = {})\n        : levels_(catalogs.size()),\
    \ sizes_(catalogs.size()), less_(std::move(less)) {\n        const std::vector<Entry>\
    \ empty;\n        for (S i = catalogs.size(); i-- > 0;) {\n            const auto&\
    \ own = catalogs[i];\n            if (!std::is_sorted(own.begin(), own.end(),\
    \ less_))\n                throw std::invalid_argument(\"FractionalCascade unsorted\
    \ catalogs\");\n            const auto& next = i + 1 == catalogs.size() ? empty\
    \ : levels_[i+1];\n            auto& a = levels_[i];\n            sizes_[i] =\
    \ own.size();\n            if (next.size()/2 > a.max_size() || own.size() > a.max_size()\
    \ - next.size()/2)\n                throw std::length_error(\"FractionalCascade\
    \ size\");\n            a.reserve(own.size() + next.size()/2);\n            S\
    \ j = 0, k = 0, rank = 0, down = 0;\n            while (j < own.size() || k <\
    \ next.size()/2) {\n                const bool use_own = j < own.size() &&\n \
    \                   (k == next.size()/2 || !less_(next[k*2+1].key, own[j]));\n\
    \                const auto& key = use_own ? own[j++] : next[k++*2+1].key;\n \
    \               while (rank < own.size() && less_(own[rank], key)) ++rank;\n \
    \               while (down < next.size() && less_(next[down].key, key)) ++down;\n\
    \                a.push_back({key, rank, down});\n            }\n        }\n \
    \   }\n    S catalogs() const { return levels_.size(); }\n    std::vector<S> lower_bounds(S\
    \ l, S r, const Key& key) const { return query(l,r,key,false); }\n    std::vector<S>\
    \ upper_bounds(S l, S r, const Key& key) const { return query(l,r,key,true); }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/MinMaxHeap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html\n\
    #include <bit>\n#line 7 \"daily/data-structure/MinMaxHeap.hpp\"\n#include <type_traits>\n\
    #line 10 \"daily/data-structure/MinMaxHeap.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T, class Less = std::less<T>>\nclass MinMaxHeap {\n    using S\
    \ = std::size_t;\n    std::vector<T> a_;\n    [[no_unique_address]] Less less_;\n\
    \n    static S parent(S i) { return (i-1)/2; }\n    static bool min_level(S i)\
    \ { return (std::bit_width(i+1)%2) != 0; }\n    bool better(S i,S j,bool min)\
    \ const { return min ? less_(a_[i],a_[j]) : less_(a_[j],a_[i]); }\n    void exchange(S\
    \ i,S j) {\n        // vector<bool>'s proxy references are not necessarily lvalues.\n\
    \        using std::swap;\n        if constexpr (std::is_same_v<T,bool>) {\n \
    \           T v = a_[i]; a_[i] = a_[j]; a_[j] = v;\n        } else swap(a_[i],a_[j]);\n\
    \    }\n    void rise(S i,bool min) {\n        while (i >= 3) {\n            S\
    \ p = parent(parent(i));\n            if (!better(i,p,min)) break;\n         \
    \   exchange(i,p); i = p;\n        }\n    }\n    void sink(S i,bool min) {\n \
    \       const S n = a_.size();\n        while (i < n/2) {\n            S j = i*2+1;\n\
    \            auto visit = [&](S v){ if (v<n && better(v,j,min)) j=v; };\n    \
    \        for (S c=i*2+1; c<n && c<=i*2+2; ++c) {\n                visit(c);\n\
    \                if (c < n/2) { visit(c*2+1); visit(c*2+2); }\n            }\n\
    \            if (!better(j,i,min)) return;\n            bool grand = parent(j)\
    \ != i;\n            exchange(j,i);\n            if (!grand) return;\n       \
    \     S p = parent(j);\n            if (better(j,p,!min)) exchange(j,p);\n   \
    \         i = j;\n        }\n    }\n    S max_index() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        if (a_.size() == 1)\
    \ return 0;\n        return a_.size() < 3 || !less_(a_[1],a_[2]) ? 1 : 2;\n  \
    \  }\n    T pop(S i) {\n        T out = std::move(a_[i]);\n        if (i == a_.size()-1)\
    \ { a_.pop_back(); return out; }\n        a_[i] = std::move(a_.back()); a_.pop_back();\
    \ sink(i,min_level(i));\n        return out;\n    }\n\npublic:\n    explicit MinMaxHeap(Less\
    \ less = {}) : less_(std::move(less)) {}\n    explicit MinMaxHeap(std::vector<T>\
    \ values, Less less = {})\n        : a_(std::move(values)), less_(std::move(less))\
    \ {\n        for (S i=a_.size()/2; i-- > 0;) sink(i,min_level(i));\n    }\n  \
    \  S size() const { return a_.size(); }\n    bool empty() const { return a_.empty();\
    \ }\n    typename std::vector<T>::const_reference min() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        return a_.front();\n\
    \    }\n    typename std::vector<T>::const_reference max() const { return a_[max_index()];\
    \ }\n    void push(T value) {\n        S i = a_.size();\n        a_.push_back(std::move(value));\n\
    \        if (!i) return;\n        bool min = min_level(i);\n        S p = parent(i);\n\
    \        if (better(i,p,!min)) { exchange(i,p); i=p; min=!min; }\n        rise(i,min);\n\
    \    }\n    T pop_min() {\n        if (a_.empty()) throw std::out_of_range(\"\
    MinMaxHeap empty\");\n        return pop(0);\n    }\n    T pop_max() { return\
    \ pop(max_index()); }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/WaveletRangeSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html\n\
    #line 10 \"daily/data-structure/WaveletRangeSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key, class Weight, class Less = std::less<Key>>\nclass WaveletRangeSum\
    \ {\n    using S = std::size_t;\n    struct Layer { std::vector<S> zero; std::vector<Weight>\
    \ zero_weight; };\n    struct Item { S id; Weight weight; };\n    std::vector<Key>\
    \ keys_;\n    std::vector<Layer> levels_;\n    std::vector<Weight> prefix_, tail_;\n\
    \    [[no_unique_address]] Less less_;\n\n    S key_rank(const Key& key) const\
    \ {\n        return static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(),\
    \ key, less_) - keys_.begin());\n    }\n    Weight less_than(S l, S r, S rank)\
    \ const {\n        if (!rank) return Weight{};\n        if (rank == keys_.size())\
    \ return prefix_[r] - prefix_[l];\n        Weight out{};\n        for (S b = levels_.size();\
    \ b-- > 0;) {\n            const auto& a = levels_[b];\n            if ((rank\
    \ >> b) & 1) {\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            } else { l = a.zero[l];\
    \ r = a.zero[r]; }\n        }\n        return out;\n    }\n    void check(S l,\
    \ S r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"WaveletRangeSum\
    \ index range\");\n    }\n\npublic:\n    WaveletRangeSum(const std::vector<Key>&\
    \ keys, const std::vector<Weight>& weights, Less less = {})\n        : keys_(keys),\
    \ less_(std::move(less)) {\n        if (keys.size() != weights.size()) throw std::invalid_argument(\"\
    WaveletRangeSum lengths\");\n        if (weights.size() >= prefix_.max_size())\
    \ throw std::length_error(\"WaveletRangeSum length\");\n        std::sort(keys_.begin(),\
    \ keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\
    \ [&](const Key& a,const Key& b){\n            return !less_(a,b) && !less_(b,a);\n\
    \        }), keys_.end());\n        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));\n\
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
    \ eez::daily\n#line 6 \"tests/daily_ordered_query_structures.cpp\"\n#include <cassert>\n\
    #line 9 \"tests/daily_ordered_query_structures.cpp\"\n#include <memory>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n#include <string>\n#line 15 \"\
    tests/daily_ordered_query_structures.cpp\"\nusing namespace eez::daily;\nstd::mt19937\
    \ rng(127128);\nint rnd(int x){return static_cast<int>(rng()%static_cast<unsigned>(x));}\n\
    void cascade() {\n    for (int it=0;it<600;++it) {\n        int n=rnd(23);\n \
    \       auto cmp=[it](int a,int b){return it%2 ? a>b : a<b;};\n        std::vector<std::vector<int>>\
    \ a(n);\n        for (auto& v : a) {\n            v.resize(rnd(35));\n       \
    \     for (auto& x:v)x=rnd(81)-40;\n            std::sort(v.begin(),v.end(),cmp);\n\
    \        }\n        FractionalCascade c(a,cmp);\n        for (int j=0;j<110;++j)\
    \ {\n            int l=rnd(n+1),r=rnd(n+1),x=rnd(120)-60;\n            if(l>r)std::swap(l,r);\n\
    \            auto lo=c.lower_bounds(l,r,x),hi=c.upper_bounds(l,r,x);\n       \
    \     for(int k=l;k<r;++k){\n                assert(lo[k-l]==static_cast<std::size_t>(std::lower_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));\n\
    \                assert(hi[k-l]==static_cast<std::size_t>(std::upper_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));\n\
    \            }\n        }\n    }\n}\nvoid weighted() {\n    for(int it=0;it<450;++it)\
    \ {\n        int n=rnd(90);\n        std::vector<std::string>a(n);\n        std::vector<long\
    \ long> w(n);\n        for(int i=0;i<n;++i){a[i]=std::to_string(rnd(33));w[i]=rnd(201)-100;}\n\
    \        auto cmp=[it](const std::string& a,const std::string& b){return it%2?a>b:a<b;};\n\
    \        WaveletRangeSum table(a,w,cmp);\n        for(int j=0;j<180;++j) {\n \
    \           int l=rnd(n+1),r=rnd(n+1);\n            if(l>r)std::swap(l,r);\n \
    \           int k=rnd(r-l+1);\n            std::string low=std::to_string(rnd(39)),high=std::to_string(rnd(39));\n\
    \            if(cmp(high,low))std::swap(low,high);\n            long long less=0,range=0,wanted=0;\n\
    \            std::vector<int> order;\n            for(int i=l;i<r;++i){\n    \
    \            order.push_back(i);\n                if(cmp(a[i],high)) {less+=w[i];if(!cmp(a[i],low))range+=w[i];}\n\
    \            }\n            std::stable_sort(order.begin(),order.end(),[&](int\
    \ i,int j){return cmp(a[i],a[j]);});\n            for(int i=0;i<k;++i)wanted+=w[order[i]];\n\
    \            assert(table.box_sum(l,r,low,high)==range && table.less_sum(l,r,high)==less);\n\
    \            assert(table.smallest_sum(l,r,k)==wanted);\n        }\n    }\n}\n\
    void permutation() {\n    for(int it=0;it<550;++it){\n        int n=1+rnd(100);\n\
    \        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);\n\
    \        DynamicPermutationCycles d(p,rng());\n        for(int j=0;j<300;++j){\n\
    \            int a=rnd(n),b=rnd(n);d.swap_successors(a,b);std::swap(p[a],p[b]);\n\
    \            std::vector<int> labels(n,-1);int cycles=0;\n            for(int\
    \ x=0;x<n;++x)if(labels[x]==-1){\n                int y=x;do{labels[y]=cycles;y=p[y];}while(y!=x);++cycles;\n\
    \            }\n            assert(d.cycle_count()==cycles && d.same_cycle(a,b)==(labels[a]==labels[b]));\n\
    \            int len=1;for(int x=p[a];x!=a;x=p[x])++len;\n            assert(d.cycle_size(a)==len);\n\
    \            auto k=std::numeric_limits<std::uint64_t>::max()-rng();\n       \
    \     int x=a;for(std::uint64_t i=0;i<k%static_cast<unsigned>(len);++i)x=p[x];\n\
    \            assert(d.successor(a)==p[a] && d.successor(a,k)==x);\n        }\n\
    \    }\n    std::vector<int> p(230000);std::iota(p.begin(),p.end(),0);\n    DynamicPermutationCycles\
    \ d(p);\n    for(int i=1;i<static_cast<int>(p.size());++i)d.swap_successors(0,i);\n\
    \    assert(d.cycle_count()==1 && d.cycle_size(0)==static_cast<int>(p.size()));\n\
    }\nvoid heaps() {\n    for(int it=0;it<400;++it){\n        std::vector<int> v(rnd(230));\n\
    \        for(auto& x:v)x=rnd(60)-30;\n        auto cmp=[it](int a,int b){return\
    \ it%2?a>b:a<b;};\n        MinMaxHeap h(v,cmp);std::multiset<int,decltype(cmp)>\
    \ oracle(v.begin(),v.end(),cmp);\n        for(int j=0;j<500;++j){\n          \
    \  int op=rnd(5);\n            if(oracle.empty()||op<3){int x=rnd(10000)-5000;h.push(x);oracle.insert(x);}\n\
    \            else if(op==3){assert(h.pop_min()==*oracle.begin());oracle.erase(oracle.begin());}\n\
    \            else{auto a=std::prev(oracle.end());assert(h.pop_max()==*a);oracle.erase(a);}\n\
    \            assert(h.size()==oracle.size());\n            if(!oracle.empty())assert(h.min()==*oracle.begin()&&h.max()==*oracle.rbegin());\n\
    \        }\n    }\n    MinMaxHeap<bool> bits(std::vector<bool>{true,false,true,true,false});\n\
    \    assert(bits.pop_min()==false&&bits.pop_max()==true&&bits.pop_min()==false);\n\
    \    auto cmp=[](const auto& a,const auto& b){return *a<*b;};\n    MinMaxHeap<std::unique_ptr<int>,decltype(cmp)>\
    \ ptrs(cmp);\n    ptrs.push(std::make_unique<int>(5));ptrs.push(std::make_unique<int>(2));ptrs.push(std::make_unique<int>(8));\n\
    \    assert(*ptrs.pop_max()==8 && *ptrs.pop_min()==2);\n}\nint main(){cascade();weighted();permutation();heaps();}\n"
  code: "#include \"../daily/data-structure/DynamicPermutationCycles.hpp\"\n#include\
    \ \"../daily/data-structure/FractionalCascade.hpp\"\n#include \"../daily/data-structure/MinMaxHeap.hpp\"\
    \n#include \"../daily/data-structure/WaveletRangeSum.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <functional>\n#include <limits>\n#include <memory>\n\
    #include <numeric>\n#include <random>\n#include <set>\n#include <string>\n#include\
    \ <vector>\nusing namespace eez::daily;\nstd::mt19937 rng(127128);\nint rnd(int\
    \ x){return static_cast<int>(rng()%static_cast<unsigned>(x));}\nvoid cascade()\
    \ {\n    for (int it=0;it<600;++it) {\n        int n=rnd(23);\n        auto cmp=[it](int\
    \ a,int b){return it%2 ? a>b : a<b;};\n        std::vector<std::vector<int>> a(n);\n\
    \        for (auto& v : a) {\n            v.resize(rnd(35));\n            for\
    \ (auto& x:v)x=rnd(81)-40;\n            std::sort(v.begin(),v.end(),cmp);\n  \
    \      }\n        FractionalCascade c(a,cmp);\n        for (int j=0;j<110;++j)\
    \ {\n            int l=rnd(n+1),r=rnd(n+1),x=rnd(120)-60;\n            if(l>r)std::swap(l,r);\n\
    \            auto lo=c.lower_bounds(l,r,x),hi=c.upper_bounds(l,r,x);\n       \
    \     for(int k=l;k<r;++k){\n                assert(lo[k-l]==static_cast<std::size_t>(std::lower_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));\n\
    \                assert(hi[k-l]==static_cast<std::size_t>(std::upper_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));\n\
    \            }\n        }\n    }\n}\nvoid weighted() {\n    for(int it=0;it<450;++it)\
    \ {\n        int n=rnd(90);\n        std::vector<std::string>a(n);\n        std::vector<long\
    \ long> w(n);\n        for(int i=0;i<n;++i){a[i]=std::to_string(rnd(33));w[i]=rnd(201)-100;}\n\
    \        auto cmp=[it](const std::string& a,const std::string& b){return it%2?a>b:a<b;};\n\
    \        WaveletRangeSum table(a,w,cmp);\n        for(int j=0;j<180;++j) {\n \
    \           int l=rnd(n+1),r=rnd(n+1);\n            if(l>r)std::swap(l,r);\n \
    \           int k=rnd(r-l+1);\n            std::string low=std::to_string(rnd(39)),high=std::to_string(rnd(39));\n\
    \            if(cmp(high,low))std::swap(low,high);\n            long long less=0,range=0,wanted=0;\n\
    \            std::vector<int> order;\n            for(int i=l;i<r;++i){\n    \
    \            order.push_back(i);\n                if(cmp(a[i],high)) {less+=w[i];if(!cmp(a[i],low))range+=w[i];}\n\
    \            }\n            std::stable_sort(order.begin(),order.end(),[&](int\
    \ i,int j){return cmp(a[i],a[j]);});\n            for(int i=0;i<k;++i)wanted+=w[order[i]];\n\
    \            assert(table.box_sum(l,r,low,high)==range && table.less_sum(l,r,high)==less);\n\
    \            assert(table.smallest_sum(l,r,k)==wanted);\n        }\n    }\n}\n\
    void permutation() {\n    for(int it=0;it<550;++it){\n        int n=1+rnd(100);\n\
    \        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);\n\
    \        DynamicPermutationCycles d(p,rng());\n        for(int j=0;j<300;++j){\n\
    \            int a=rnd(n),b=rnd(n);d.swap_successors(a,b);std::swap(p[a],p[b]);\n\
    \            std::vector<int> labels(n,-1);int cycles=0;\n            for(int\
    \ x=0;x<n;++x)if(labels[x]==-1){\n                int y=x;do{labels[y]=cycles;y=p[y];}while(y!=x);++cycles;\n\
    \            }\n            assert(d.cycle_count()==cycles && d.same_cycle(a,b)==(labels[a]==labels[b]));\n\
    \            int len=1;for(int x=p[a];x!=a;x=p[x])++len;\n            assert(d.cycle_size(a)==len);\n\
    \            auto k=std::numeric_limits<std::uint64_t>::max()-rng();\n       \
    \     int x=a;for(std::uint64_t i=0;i<k%static_cast<unsigned>(len);++i)x=p[x];\n\
    \            assert(d.successor(a)==p[a] && d.successor(a,k)==x);\n        }\n\
    \    }\n    std::vector<int> p(230000);std::iota(p.begin(),p.end(),0);\n    DynamicPermutationCycles\
    \ d(p);\n    for(int i=1;i<static_cast<int>(p.size());++i)d.swap_successors(0,i);\n\
    \    assert(d.cycle_count()==1 && d.cycle_size(0)==static_cast<int>(p.size()));\n\
    }\nvoid heaps() {\n    for(int it=0;it<400;++it){\n        std::vector<int> v(rnd(230));\n\
    \        for(auto& x:v)x=rnd(60)-30;\n        auto cmp=[it](int a,int b){return\
    \ it%2?a>b:a<b;};\n        MinMaxHeap h(v,cmp);std::multiset<int,decltype(cmp)>\
    \ oracle(v.begin(),v.end(),cmp);\n        for(int j=0;j<500;++j){\n          \
    \  int op=rnd(5);\n            if(oracle.empty()||op<3){int x=rnd(10000)-5000;h.push(x);oracle.insert(x);}\n\
    \            else if(op==3){assert(h.pop_min()==*oracle.begin());oracle.erase(oracle.begin());}\n\
    \            else{auto a=std::prev(oracle.end());assert(h.pop_max()==*a);oracle.erase(a);}\n\
    \            assert(h.size()==oracle.size());\n            if(!oracle.empty())assert(h.min()==*oracle.begin()&&h.max()==*oracle.rbegin());\n\
    \        }\n    }\n    MinMaxHeap<bool> bits(std::vector<bool>{true,false,true,true,false});\n\
    \    assert(bits.pop_min()==false&&bits.pop_max()==true&&bits.pop_min()==false);\n\
    \    auto cmp=[](const auto& a,const auto& b){return *a<*b;};\n    MinMaxHeap<std::unique_ptr<int>,decltype(cmp)>\
    \ ptrs(cmp);\n    ptrs.push(std::make_unique<int>(5));ptrs.push(std::make_unique<int>(2));ptrs.push(std::make_unique<int>(8));\n\
    \    assert(*ptrs.pop_max()==8 && *ptrs.pop_min()==2);\n}\nint main(){cascade();weighted();permutation();heaps();}\n"
  dependsOn:
  - daily/data-structure/DynamicPermutationCycles.hpp
  - daily/data-structure/FractionalCascade.hpp
  - daily/data-structure/MinMaxHeap.hpp
  - daily/data-structure/WaveletRangeSum.hpp
  isVerificationFile: false
  path: tests/daily_ordered_query_structures.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_ordered_query_structures.cpp
layout: document
redirect_from:
- /library/tests/daily_ordered_query_structures.cpp
- /library/tests/daily_ordered_query_structures.cpp.html
title: tests/daily_ordered_query_structures.cpp
---
