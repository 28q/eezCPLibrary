---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/OfflineDynamicRangeKth.hpp
    title: "\u70B9\u4EE3\u5165\u3092\u542B\u3080\u30AA\u30D5\u30E9\u30A4\u30F3\u533A\
      \u9593\u7B2Ck\u8981\u7D20"
  - icon: ':warning:'
    path: daily/data-structure/OfflineRangeMex.hpp
    title: "\u9759\u7684\u533A\u9593\u306E MEX\uFF08\u6700\u5C0F\u306E\u6B20\u3051\
      \u305F\u975E\u8CA0\u6574\u6570\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/PersistentRankedMultiset.hpp
    title: "\u904E\u53BB\u7248\u304B\u3089\u5206\u5C90\u3059\u308B\u9806\u4F4D\u4ED8\
      \u304D\u591A\u91CD\u96C6\u5408"
  - icon: ':warning:'
    path: daily/data-structure/ProgressionFenwick.hpp
    title: "\u7B49\u5DEE\u6570\u5217\u306E\u533A\u9593\u52A0\u7B97\u3068\u533A\u9593\
      \u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SparseAffineRangeSum.hpp
    title: "\u5DE8\u5927\u306A\u914D\u5217\u3078\u306E\u533A\u9593\u30A2\u30D5\u30A3\
      \u30F3\u5199\u50CF\u3068\u533A\u9593\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicRangeKth.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <span>\n#line\
    \ 11 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include <type_traits>\n\
    #line 13 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include <variant>\n\
    #line 15 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct RangeKthQuery {std::size_t l,r,k;};\ntemplate<class T> struct RangeKthSet\
    \ {std::size_t position;T key;};\ntemplate<class T> using RangeKthOperation=std::variant<RangeKthSet<T>,RangeKthQuery>;\n\
    \ntemplate<class T,class Less=std::less<T>>\nstd::vector<T> offline_dynamic_range_kth(const\
    \ std::vector<T>& initial,\n        std::span<const RangeKthOperation<std::type_identity_t<T>>>\
    \ operations, Less less={}) {\n    using S=std::size_t;\n    using I=std::int64_t;\n\
    \    struct Event {S left,right,k,id;int delta;}; // delta != 0: position, key,\
    \ _, _\n    if(initial.size()>static_cast<S>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"offline_dynamic_range_kth size\");\n    std::vector<T>\
    \ keys=initial;\n    for(const auto& q:operations)if(auto p=std::get_if<RangeKthSet<T>>(&q))keys.push_back(p->key);\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ T& a,const T& b){\n        return !less(a,b)&&!less(b,a);\n    }),keys.end());\n\
    \    auto rank=[&](const T& key){return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),key,less)-keys.begin());};\n\
    \    std::vector<S> current(initial.size()),answers;\n    std::vector<Event> events;\n\
    \    for(S i=0;i<initial.size();++i){current[i]=rank(initial[i]);events.push_back({i,current[i],0,0,1});}\n\
    \    for(const auto& q:operations){\n        if(auto p=std::get_if<RangeKthSet<T>>(&q)){\n\
    \            if(p->position>=initial.size())throw std::out_of_range(\"offline_dynamic_range_kth\
    \ point\");\n            S v=rank(p->key),old=current[p->position];\n        \
    \    if(old!=v){\n                events.push_back({p->position,old,0,0,-1});\n\
    \                events.push_back({p->position,v,0,0,1});\n                current[p->position]=v;\n\
    \            }\n        }else{\n            const auto [l,r,k]=std::get<RangeKthQuery>(q);\n\
    \            if(l>=r||r>initial.size()||k>=r-l)throw std::out_of_range(\"offline_dynamic_range_kth\
    \ query\");\n            events.push_back({l,r,k,answers.size(),0});answers.push_back(0);\n\
    \        }\n    }\n    if(answers.empty())return {};\n    FenwickTree<I> bit(initial.size());\n\
    \    auto go=[&](auto&& self,S l,S r,std::vector<Event> a,S query_count)->void{\n\
    \        if(!query_count)return;\n        if(r-l==1){\n            for(auto e:a)if(!e.delta)answers[e.id]=l;\n\
    \            return;\n        }\n        S m=l+(r-l)/2, count_left=0;\n      \
    \  std::vector<Event> low,high;\n        for(auto e:a){\n            if(e.delta){\n\
    \                if(e.right<m){bit.add(e.left,e.delta);low.push_back(e);}\n  \
    \              else high.push_back(e);\n            }else{\n                S\
    \ count=static_cast<S>(bit.sum(e.left,e.right));\n                if(e.k<count){low.push_back(e);++count_left;}\n\
    \                else{e.k-=count;high.push_back(e);}\n            }\n        }\n\
    \        for(auto e:low)if(e.delta)bit.add(e.left,-e.delta);\n        std::vector<Event>().swap(a);\n\
    \        self(self,l,m,std::move(low),count_left);\n        self(self,m,r,std::move(high),query_count-count_left);\n\
    \    };\n    go(go,0,keys.size(),std::move(events),answers.size());\n    std::vector<T>\
    \ result;result.reserve(answers.size());\n    for(auto i:answers)result.push_back(keys[i]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/OfflineRangeMex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMex.hpp.html\n\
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
    } // namespace eez::daily\n#line 5 \"daily/data-structure/OfflineRangeMex.hpp\"\
    \n#include <concepts>\n#line 9 \"daily/data-structure/OfflineRangeMex.hpp\"\n\
    #include <numeric>\n#line 14 \"daily/data-structure/OfflineRangeMex.hpp\"\n\n\
    namespace eez::daily {\n\ntemplate<std::integral T>\nstd::vector<std::size_t>\
    \ offline_range_mex(const std::vector<T>& a,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ queries) {\n    using S=std::size_t;\n    if(a.size()==std::numeric_limits<S>::max())throw\
    \ std::length_error(\"offline_range_mex size\");\n    std::vector<S> order(queries.size()),answer(queries.size());\n\
    \    std::iota(order.begin(),order.end(),S(0));\n    for(const auto& [l,r]:queries)if(l>r||r>a.size())throw\
    \ std::out_of_range(\"offline_range_mex range\");\n    std::sort(order.begin(),order.end(),[&](S\
    \ u,S v){return queries[u].second<queries[v].second;});\n    auto op=[](S a,S\
    \ b){return std::min(a,b);};\n    SegmentTree tree(std::vector<S>(a.size()+1),std::numeric_limits<S>::max(),op);\n\
    \    S right=0;\n    for(S q:order){\n        auto [l,r]=queries[q];\n       \
    \ while(right<r){\n            const auto x=a[right++];\n            if constexpr(std::signed_integral<T>)\
    \ if(x<0)continue;\n            const auto u=static_cast<std::uintmax_t>(x);\n\
    \            if(u<=a.size())tree.set(static_cast<S>(u),right);\n        }\n  \
    \      answer[q]=tree.max_right(0,[&](S last){return last>l;});\n    }\n    return\
    \ answer;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/PersistentRankedMultiset.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRankedMultiset.hpp.html\n\
    #line 8 \"daily/data-structure/PersistentRankedMultiset.hpp\"\n#include <optional>\n\
    #line 12 \"daily/data-structure/PersistentRankedMultiset.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key,class Less=std::less<Key>>\nclass PersistentRankedMultiset\
    \ {\n    using S=std::size_t;\n    using I=std::uint32_t;\n    using U=std::uint64_t;\n\
    \    struct Node{U count=0;I left=0,right=0;};\n    std::vector<Key> keys_;\n\
    \    std::vector<Node> nodes_{Node{}};\n    std::vector<I> roots_{0};\n    [[no_unique_address]]\
    \ Less less_;\n\n    S rank(const Key& key)const{return static_cast<S>(std::lower_bound(keys_.begin(),keys_.end(),key,less_)-keys_.begin());}\n\
    \    bool registered(S i,const Key& key)const{return i<keys_.size()&&!less_(key,keys_[i]);}\n\
    \    I save(Node a){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentRankedMultiset nodes\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I update(I p,S l,S r,S i,U amount,bool\
    \ less){\n        Node a=nodes_[p];a.count=less?a.count-amount:a.count+amount;\n\
    \        if(!a.count)return 0;\n        if(r-l>1){\n            S m=l+(r-l)/2;\n\
    \            if(i<m)a.left=update(a.left,l,m,i,amount,less);\n            else\
    \ a.right=update(a.right,m,r,i,amount,less);\n        }\n        return save(a);\n\
    \    }\n    U before(I p,S l,S r,S end)const{\n        if(!p||end<=l)return 0;\n\
    \        if(r<=end)return nodes_[p].count;\n        S m=l+(r-l)/2;\n        return\
    \ before(nodes_[p].left,l,m,end)+before(nodes_[p].right,m,r,end);\n    }\n   \
    \ U point(I p,S i)const{\n        for(S l=0,r=keys_.size();p&&r-l>1;){\n     \
    \       S m=l+(r-l)/2;\n            if(i<m){p=nodes_[p].left;r=m;}else{p=nodes_[p].right;l=m;}\n\
    \        }\n        return nodes_[p].count;\n    }\n\npublic:\n    using Version=S;\n\
    \    explicit PersistentRankedMultiset(std::vector<Key> keys,Less less={})\n \
    \       :keys_(std::move(keys)),less_(std::move(less)){\n        std::sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key&a,const\
    \ Key&b){\n            return !less_(a,b)&&!less_(b,a);\n        }),keys_.end());\n\
    \    }\n    S versions()const{return roots_.size();}\n    U size(Version v)const{return\
    \ nodes_[roots_.at(v)].count;}\n    Version insert(Version v,const Key&key,U amount=1){\n\
    \        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key))throw\
    \ std::invalid_argument(\"PersistentRankedMultiset key\");\n        if(amount>std::numeric_limits<U>::max()-nodes_[p].count)\n\
    \            throw std::overflow_error(\"PersistentRankedMultiset multiplicities\"\
    );\n        if(amount)p=update(p,0,keys_.size(),i,amount,false);\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    std::optional<Version> erase(Version v,const Key&key,U\
    \ amount=1){\n        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key)||point(p,i)<amount)return\
    \ std::nullopt;\n        if(amount)p=update(p,0,keys_.size(),i,amount,true);\n\
    \        roots_.push_back(p);return roots_.size()-1;\n    }\n    U order_of_key(Version\
    \ v,const Key&key)const{return before(roots_.at(v),0,keys_.size(),rank(key));}\n\
    \    U count(Version v,const Key&key)const{\n        I p=roots_.at(v);auto i=rank(key);\n\
    \        return registered(i,key)?point(p,i):0;\n    }\n    std::optional<Key>\
    \ kth(Version v,U k)const{\n        I p=roots_.at(v);\n        if(k>=nodes_[p].count)return\
    \ std::nullopt;\n        S l=0,r=keys_.size();\n        while(r-l>1){\n      \
    \      S m=l+(r-l)/2;auto x=nodes_[p].left;U c=nodes_[x].count;\n            if(k<c){p=x;r=m;}else{k-=c;p=nodes_[p].right;l=m;}\n\
    \        }\n        return keys_[l];\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/ProgressionFenwick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ProgressionFenwick.hpp.html\n\
    #line 6 \"daily/data-structure/ProgressionFenwick.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// T is a commutative ring; T(i) represents i times the multiplicative\
    \ identity.\ntemplate<class T>\nclass ProgressionFenwick {\n    using S=std::size_t;\n\
    \    FenwickTree<T> quadratic_,linear_,constant_;\n    static T choose2(S x){\n\
    \        if(!x)return T{};\n        return x%2 ? T(x)*T((x-1)/2) : T(x/2)*T(x-1);\n\
    \    }\n    void endpoint(S i,const T& a,const T& b,const T& c){\n        if(i==size())return;\n\
    \        quadratic_.add(i,a);linear_.add(i,b);constant_.add(i,c);\n    }\n\npublic:\n\
    \    explicit ProgressionFenwick(S n):quadratic_(n),linear_(n),constant_(n){}\n\
    \    S size() const{return quadratic_.size();}\n    void add(S l,S r,const T&\
    \ first,const T& step){\n        if(l>r||r>size())throw std::out_of_range(\"ProgressionFenwick\
    \ range\");\n        if(l==r)return;\n        const T b=first-step*T(l);\n   \
    \     endpoint(l,step,b,T{}-(step*choose2(l)+b*T(l)));\n        if(r<size())endpoint(r,T{}-step,T{}-b,step*choose2(r)+b*T(r));\n\
    \    }\n    T prefix_sum(S r) const{\n        return quadratic_.prefix_sum(r)*choose2(r)+linear_.prefix_sum(r)*T(r)+constant_.prefix_sum(r);\n\
    \    }\n    T sum(S l,S r) const{\n        if(l>r||r>size())throw std::out_of_range(\"\
    ProgressionFenwick range\");\n        return prefix_sum(r)-prefix_sum(l);\n  \
    \  }\n    T get(S i) const{\n        if(i>=size())throw std::out_of_range(\"ProgressionFenwick\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/SparseAffineRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html\n\
    #line 10 \"daily/data-structure/SparseAffineRangeSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// The implicit array starts with a single uniform value.\ntemplate<class\
    \ T>\nclass SparseAffineRangeSum {\n    using I=std::uint32_t;\n    using U=std::uint64_t;\n\
    \    struct Affine {T a,b;};\n    using Tag=std::optional<Affine>;\n    struct\
    \ Node {T sum,fill;Tag lazy;I left=0,right=0;};\n    U n_;\n    T initial_;\n\
    \    std::vector<Node> nodes_;\n\n    static Affine compose(const Affine& newer,const\
    \ Affine& older){\n        return {newer.a*older.a,newer.a*older.b+newer.b};\n\
    \    }\n    static Tag join(const Tag& newer,const Tag& older){\n        return\
    \ newer&&older ? Tag(compose(*newer,*older)) : (newer?newer:older);\n    }\n \
    \   static T map(const Affine& f,const T& v,U len){return f.a*v+f.b*T(len);}\n\
    \    static T point(const Affine& f,const T& v){return f.a*v+f.b;}\n    I make(U\
    \ len,const T& fill){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"SparseAffineRangeSum nodes\");\n        nodes_.push_back({fill*T(len),fill,std::nullopt});return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    void cover(I p,U len,const Affine&\
    \ f){\n        auto& a=nodes_[p];\n        a.sum=map(f,a.sum,len);\n        if(a.left||a.right)a.lazy=join(Tag(f),a.lazy);\n\
    \        else a.fill=point(f,a.fill);\n    }\n    void push(I p,U left,U right){\n\
    \        auto& a=nodes_[p];\n        if(!a.lazy)return;\n        const auto f=*a.lazy;\n\
    \        if(a.left)cover(a.left,left,f);\n        if(a.right)cover(a.right,right,f);\n\
    \        a.fill=point(f,a.fill);a.lazy.reset();\n    }\n    I update(I p,U l,U\
    \ r,U a,U b,const Affine& f,const T& fill){\n        if(r<=a||b<=l)return p;\n\
    \        if(!p)p=make(r-l,fill);\n        if(a<=l&&r<=b){cover(p,r-l,f);return\
    \ p;}\n        const U m=l+(r-l)/2;\n        push(p,m-l,r-m);\n        T child_fill=nodes_[p].fill;\n\
    \        I x=update(nodes_[p].left,l,m,a,b,f,child_fill);\n        I y=update(nodes_[p].right,m,r,a,b,f,child_fill);\n\
    \        auto& q=nodes_[p];q.left=x;q.right=y;\n        q.sum=(x?nodes_[x].sum:child_fill*T(m-l))+(y?nodes_[y].sum:child_fill*T(r-m));\n\
    \        return p;\n    }\n    T read(I p,U l,U r,U a,U b,const Tag& carry,const\
    \ T& fill) const {\n        if(r<=a||b<=l)return T{};\n        if(!p||(!nodes_[p].left&&!nodes_[p].right)){\n\
    \            const auto& x=p?nodes_[p].fill:fill;\n            return (carry?point(*carry,x):x)*T((r<b?r:b)-(l>a?l:a));\n\
    \        }\n        const auto& x=nodes_[p];\n        if(a<=l&&r<=b)return carry?map(*carry,x.sum,r-l):x.sum;\n\
    \        auto c=join(carry,x.lazy);\n        U m=l+(r-l)/2;\n        return read(x.left,l,m,a,b,c,x.fill)+read(x.right,m,r,a,b,c,x.fill);\n\
    \    }\n    void check(U l,U r)const{if(l>r||r>n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ range\");}\n    I root_=0;\n\npublic:\n    explicit SparseAffineRangeSum(U n,T\
    \ initial=T{}):n_(n),initial_(std::move(initial)){\n        nodes_.push_back({T{},initial_,std::nullopt});\n\
    \    }\n    U size()const{return n_;}\n    std::size_t allocated_nodes()const{return\
    \ nodes_.size()-1;}\n    void apply(U l,U r,const T& a,const T& b){\n        check(l,r);if(l<r)root_=update(root_,0,n_,l,r,{a,b},initial_);\n\
    \    }\n    T sum(U l,U r)const{\n        check(l,r);\n        return l==r?T{}:read(root_,0,n_,l,r,std::nullopt,initial_);\n\
    \    }\n    T get(U i)const{\n        if(i>=n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 8 \"tests/daily_temporal_rank_ranges.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_temporal_rank_ranges.cpp\"\n#include\
    \ <map>\n#line 12 \"tests/daily_temporal_rank_ranges.cpp\"\n#include <random>\n\
    #include <set>\n#include <string>\n#line 16 \"tests/daily_temporal_rank_ranges.cpp\"\
    \nusing namespace eez::daily;\nstd::mt19937 rng(9584321);\nint rnd(int n){return\
    \ static_cast<int>(rng()%static_cast<unsigned>(n));}\nvoid mex(){\n    for(int\
    \ run=0;run<620;++run){\n        int n=rnd(160);std::vector<long long>a(n);\n\
    \        int kinds=1+rnd(160);for(auto& x:a)x=rnd(kinds)-rnd(5);\n        if(n)a[rnd(n)]=std::numeric_limits<long\
    \ long>::max();\n        if(n>1)a[rnd(n)]=std::numeric_limits<long long>::min();\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> q;\n        std::vector<std::size_t>want;\n\
    \        for(int i=0;i<150;++i){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            std::set<long long> t(a.begin()+l,a.begin()+r);\n            long\
    \ long x=0;while(t.contains(x))++x;\n            want.push_back(static_cast<std::size_t>(x));q.emplace_back(l,r);\n\
    \        }\n        assert(offline_range_mex(a,q)==want);\n    }\n    std::vector<unsigned\
    \ long long>a{~0ULL,3,0,2,1};\n    assert(offline_range_mex(a,std::vector<std::pair<std::size_t,std::size_t>>{{0,5},{1,1},{4,5}})==\n\
    \           (std::vector<std::size_t>{4,0,0}));\n}\nvoid timeline(){\n    for(int\
    \ it=0;it<550;++it){\n        int n=1+rnd(95);std::vector<std::string> start(n);\n\
    \        for(auto& x:start)x=std::to_string(rnd(71)-35);\n        auto now=start;auto\
    \ less=[it](auto const& a,auto const& b){return it%2?a>b:a<b;};\n        std::vector<RangeKthOperation<std::string>>\
    \ ops;\n        std::vector<std::string> want;\n        for(int j=0;j<200;++j){\n\
    \            if(rnd(2)){\n                auto p=static_cast<std::size_t>(rnd(n));\n\
    \                auto x=std::to_string(rnd(141)-70);\n                ops.emplace_back(RangeKthSet<std::string>{p,x});now[p]=x;\n\
    \            }else{\n                int l=rnd(n),r=l+1+rnd(n-l),k=rnd(r-l);\n\
    \                ops.emplace_back(RangeKthQuery{static_cast<std::size_t>(l),static_cast<std::size_t>(r),static_cast<std::size_t>(k)});\n\
    \                std::vector<std::string> seq(now.begin()+l,now.begin()+r);\n\
    \                std::sort(seq.begin(),seq.end(),less);want.push_back(seq[k]);\n\
    \            }\n        }\n        assert(offline_dynamic_range_kth(start,ops,less)==want);\n\
    \    }\n    std::vector<int> a;std::vector<RangeKthOperation<int>> ops;\n    assert(offline_dynamic_range_kth(a,ops).empty());\n\
    }\ntemplate<class T> void progression(){\n    for(int it=0;it<300;++it){\n   \
    \     int n=rnd(105);std::vector<T> a(n);ProgressionFenwick<T> f(n);\n       \
    \ for(int j=0;j<220;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            if(rnd(3)){\n                int u=rnd(900)-450,v=rnd(61)-30;\n \
    \               f.add(l,r,T(u),T(v));for(int i=l;i<r;++i)a[i]+=T(u+v*(i-l));\n\
    \            }\n            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,T{}));\n\
    \            if(n){int i=rnd(n);assert(f.get(i)==a[i]);}\n        }\n    }\n}\n\
    void sparse(){\n    using M=ModInt<998244353>;using U=std::uint64_t;\n    constexpr\
    \ auto nmax=std::numeric_limits<U>::max();\n    SparseAffineRangeSum<M> huge(nmax,2);\n\
    \    huge.apply(1,nmax-1,3,4);\n    assert(huge.sum(0,nmax)==M(nmax-2)*10+4);\n\
    \    huge.apply(nmax-7,nmax,0,9);\n    assert(huge.sum(nmax-8,nmax)==73&&huge.get(nmax-1)==9);\n\
    \    huge.apply(0,nmax,2,1);\n    assert(huge.sum(nmax-8,nmax)==154);\n    for(int\
    \ run=0;run<510;++run){\n        int n=rnd(200),x=rnd(155)-75;std::vector<M>a(n,M(x));SparseAffineRangeSum<M>\
    \ f(n,M(x));\n        for(int j=0;j<280;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            if(rnd(2)){\n                M b=rnd(7),c=rnd(301)-150;\n       \
    \         f.apply(l,r,b,c);\n                for(int i=l;i<r;++i)a[i]=b*a[i]+c;\n\
    \            }\n            auto old=f.allocated_nodes();\n            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,M{}));\n\
    \            assert(f.sum(0,n)==std::accumulate(a.begin(),a.end(),M{}));\n   \
    \         assert(f.allocated_nodes()==old);\n        }\n    }\n}\nvoid ranked(){\n\
    \    for(int run=0;run<420;++run){\n        int n=1+rnd(45);std::vector<std::string>\
    \ keys;for(int i=0;i<n;++i)keys.push_back(std::to_string(i));\n        auto less=[run](const\
    \ auto& a,const auto& b){return run%2?a>b:a<b;};\n        PersistentRankedMultiset\
    \ mul(keys,less);\n        using Map=std::map<std::string,std::uint64_t,decltype(less)>;\n\
    \        std::vector<Map> versions{Map(less)};\n        for(int j=0;j<180;++j){\n\
    \            auto i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));\n\
    \            auto k=keys[rnd(n)];auto amount=static_cast<std::uint64_t>(rnd(7));auto\
    \ copy=versions[i];\n            if(rnd(2)){\n                assert(mul.insert(i,k,amount)==versions.size());\n\
    \                copy[k]+=amount;versions.push_back(std::move(copy));\n      \
    \      }else{\n                auto p=mul.erase(i,k,amount);\n               \
    \ if(copy[k]<amount)assert(!p);\n                else{assert(p==versions.size());copy[k]-=amount;versions.push_back(std::move(copy));}\n\
    \            }\n            i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));\n\
    \            const auto& s=versions[i];std::vector<std::string>a;\n          \
    \  for(const auto& [key,w]:s)for(std::uint64_t x=0;x<w;++x)a.push_back(key);\n\
    \            auto pos=static_cast<std::size_t>(rnd(static_cast<int>(a.size()+1)));\n\
    \            assert(mul.size(i)==a.size());\n            assert(mul.kth(i,pos)==(pos==a.size()?std::optional<std::string>{}:a[pos]));\n\
    \            auto lower=std::lower_bound(a.begin(),a.end(),k,less),upper=std::upper_bound(a.begin(),a.end(),k,less);\n\
    \            assert(mul.order_of_key(i,k)==static_cast<std::uint64_t>(lower-a.begin()));\n\
    \            assert(mul.count(i,k)==static_cast<std::uint64_t>(upper-lower));\n\
    \        }\n    }\n    PersistentRankedMultiset t(std::vector<int>{-1,0,2});\n\
    \    auto mx=std::numeric_limits<std::uint64_t>::max();\n    auto v=t.insert(0,2,mx);\n\
    \    assert(t.kth(v,mx-1)==2);\n    bool threw=false;try{(void)t.insert(v,0);}catch(const\
    \ std::overflow_error&){threw=true;}\n    assert(threw&&!t.erase(v,0));auto empty=t.erase(v,2,mx);\n\
    \    assert(empty&&t.size(*empty)==0&&t.size(v)==mx);\n}\nint main(){mex();timeline();progression<long\
    \ long>();progression<ModInt<8>>();sparse();ranked();}\n"
  code: "#include \"../daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include\
    \ \"../daily/data-structure/OfflineRangeMex.hpp\"\n#include \"../daily/data-structure/PersistentRankedMultiset.hpp\"\
    \n#include \"../daily/data-structure/ProgressionFenwick.hpp\"\n#include \"../daily/data-structure/SparseAffineRangeSum.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\n#include <string>\n#include <vector>\nusing namespace eez::daily;\nstd::mt19937\
    \ rng(9584321);\nint rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}\n\
    void mex(){\n    for(int run=0;run<620;++run){\n        int n=rnd(160);std::vector<long\
    \ long>a(n);\n        int kinds=1+rnd(160);for(auto& x:a)x=rnd(kinds)-rnd(5);\n\
    \        if(n)a[rnd(n)]=std::numeric_limits<long long>::max();\n        if(n>1)a[rnd(n)]=std::numeric_limits<long\
    \ long>::min();\n        std::vector<std::pair<std::size_t,std::size_t>> q;\n\
    \        std::vector<std::size_t>want;\n        for(int i=0;i<150;++i){\n    \
    \        int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            std::set<long\
    \ long> t(a.begin()+l,a.begin()+r);\n            long long x=0;while(t.contains(x))++x;\n\
    \            want.push_back(static_cast<std::size_t>(x));q.emplace_back(l,r);\n\
    \        }\n        assert(offline_range_mex(a,q)==want);\n    }\n    std::vector<unsigned\
    \ long long>a{~0ULL,3,0,2,1};\n    assert(offline_range_mex(a,std::vector<std::pair<std::size_t,std::size_t>>{{0,5},{1,1},{4,5}})==\n\
    \           (std::vector<std::size_t>{4,0,0}));\n}\nvoid timeline(){\n    for(int\
    \ it=0;it<550;++it){\n        int n=1+rnd(95);std::vector<std::string> start(n);\n\
    \        for(auto& x:start)x=std::to_string(rnd(71)-35);\n        auto now=start;auto\
    \ less=[it](auto const& a,auto const& b){return it%2?a>b:a<b;};\n        std::vector<RangeKthOperation<std::string>>\
    \ ops;\n        std::vector<std::string> want;\n        for(int j=0;j<200;++j){\n\
    \            if(rnd(2)){\n                auto p=static_cast<std::size_t>(rnd(n));\n\
    \                auto x=std::to_string(rnd(141)-70);\n                ops.emplace_back(RangeKthSet<std::string>{p,x});now[p]=x;\n\
    \            }else{\n                int l=rnd(n),r=l+1+rnd(n-l),k=rnd(r-l);\n\
    \                ops.emplace_back(RangeKthQuery{static_cast<std::size_t>(l),static_cast<std::size_t>(r),static_cast<std::size_t>(k)});\n\
    \                std::vector<std::string> seq(now.begin()+l,now.begin()+r);\n\
    \                std::sort(seq.begin(),seq.end(),less);want.push_back(seq[k]);\n\
    \            }\n        }\n        assert(offline_dynamic_range_kth(start,ops,less)==want);\n\
    \    }\n    std::vector<int> a;std::vector<RangeKthOperation<int>> ops;\n    assert(offline_dynamic_range_kth(a,ops).empty());\n\
    }\ntemplate<class T> void progression(){\n    for(int it=0;it<300;++it){\n   \
    \     int n=rnd(105);std::vector<T> a(n);ProgressionFenwick<T> f(n);\n       \
    \ for(int j=0;j<220;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            if(rnd(3)){\n                int u=rnd(900)-450,v=rnd(61)-30;\n \
    \               f.add(l,r,T(u),T(v));for(int i=l;i<r;++i)a[i]+=T(u+v*(i-l));\n\
    \            }\n            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,T{}));\n\
    \            if(n){int i=rnd(n);assert(f.get(i)==a[i]);}\n        }\n    }\n}\n\
    void sparse(){\n    using M=ModInt<998244353>;using U=std::uint64_t;\n    constexpr\
    \ auto nmax=std::numeric_limits<U>::max();\n    SparseAffineRangeSum<M> huge(nmax,2);\n\
    \    huge.apply(1,nmax-1,3,4);\n    assert(huge.sum(0,nmax)==M(nmax-2)*10+4);\n\
    \    huge.apply(nmax-7,nmax,0,9);\n    assert(huge.sum(nmax-8,nmax)==73&&huge.get(nmax-1)==9);\n\
    \    huge.apply(0,nmax,2,1);\n    assert(huge.sum(nmax-8,nmax)==154);\n    for(int\
    \ run=0;run<510;++run){\n        int n=rnd(200),x=rnd(155)-75;std::vector<M>a(n,M(x));SparseAffineRangeSum<M>\
    \ f(n,M(x));\n        for(int j=0;j<280;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            if(rnd(2)){\n                M b=rnd(7),c=rnd(301)-150;\n       \
    \         f.apply(l,r,b,c);\n                for(int i=l;i<r;++i)a[i]=b*a[i]+c;\n\
    \            }\n            auto old=f.allocated_nodes();\n            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,M{}));\n\
    \            assert(f.sum(0,n)==std::accumulate(a.begin(),a.end(),M{}));\n   \
    \         assert(f.allocated_nodes()==old);\n        }\n    }\n}\nvoid ranked(){\n\
    \    for(int run=0;run<420;++run){\n        int n=1+rnd(45);std::vector<std::string>\
    \ keys;for(int i=0;i<n;++i)keys.push_back(std::to_string(i));\n        auto less=[run](const\
    \ auto& a,const auto& b){return run%2?a>b:a<b;};\n        PersistentRankedMultiset\
    \ mul(keys,less);\n        using Map=std::map<std::string,std::uint64_t,decltype(less)>;\n\
    \        std::vector<Map> versions{Map(less)};\n        for(int j=0;j<180;++j){\n\
    \            auto i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));\n\
    \            auto k=keys[rnd(n)];auto amount=static_cast<std::uint64_t>(rnd(7));auto\
    \ copy=versions[i];\n            if(rnd(2)){\n                assert(mul.insert(i,k,amount)==versions.size());\n\
    \                copy[k]+=amount;versions.push_back(std::move(copy));\n      \
    \      }else{\n                auto p=mul.erase(i,k,amount);\n               \
    \ if(copy[k]<amount)assert(!p);\n                else{assert(p==versions.size());copy[k]-=amount;versions.push_back(std::move(copy));}\n\
    \            }\n            i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));\n\
    \            const auto& s=versions[i];std::vector<std::string>a;\n          \
    \  for(const auto& [key,w]:s)for(std::uint64_t x=0;x<w;++x)a.push_back(key);\n\
    \            auto pos=static_cast<std::size_t>(rnd(static_cast<int>(a.size()+1)));\n\
    \            assert(mul.size(i)==a.size());\n            assert(mul.kth(i,pos)==(pos==a.size()?std::optional<std::string>{}:a[pos]));\n\
    \            auto lower=std::lower_bound(a.begin(),a.end(),k,less),upper=std::upper_bound(a.begin(),a.end(),k,less);\n\
    \            assert(mul.order_of_key(i,k)==static_cast<std::uint64_t>(lower-a.begin()));\n\
    \            assert(mul.count(i,k)==static_cast<std::uint64_t>(upper-lower));\n\
    \        }\n    }\n    PersistentRankedMultiset t(std::vector<int>{-1,0,2});\n\
    \    auto mx=std::numeric_limits<std::uint64_t>::max();\n    auto v=t.insert(0,2,mx);\n\
    \    assert(t.kth(v,mx-1)==2);\n    bool threw=false;try{(void)t.insert(v,0);}catch(const\
    \ std::overflow_error&){threw=true;}\n    assert(threw&&!t.erase(v,0));auto empty=t.erase(v,2,mx);\n\
    \    assert(empty&&t.size(*empty)==0&&t.size(v)==mx);\n}\nint main(){mex();timeline();progression<long\
    \ long>();progression<ModInt<8>>();sparse();ranked();}\n"
  dependsOn:
  - daily/data-structure/OfflineDynamicRangeKth.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/OfflineRangeMex.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/data-structure/PersistentRankedMultiset.hpp
  - daily/data-structure/ProgressionFenwick.hpp
  - daily/data-structure/SparseAffineRangeSum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_temporal_rank_ranges.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_temporal_rank_ranges.cpp
layout: document
redirect_from:
- /library/tests/daily_temporal_rank_ranges.cpp
- /library/tests/daily_temporal_rank_ranges.cpp.html
title: tests/daily_temporal_rank_ranges.cpp
---
