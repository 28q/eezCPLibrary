---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DeletableIndexSet.hpp
    title: "\u524A\u9664\u3060\u3051\u306E\u96C6\u5408\u306E\u524D\u5F8C\u63A2\u7D22\
      \u3068\u7BC4\u56F2\u30B9\u30AD\u30C3\u30D7"
  - icon: ':warning:'
    path: daily/data-structure/DynamicBitVector.hpp
    title: "\u633F\u5165\u524A\u9664\u3064\u304D\u30D3\u30C3\u30C8\u5217\u306E rank\u30FB\
      select"
  - icon: ':warning:'
    path: daily/data-structure/IntervalOverlapIndex.hpp
    title: "\u5897\u6E1B\u3059\u308B\u533A\u9593\u306E\u4EA4\u5DEE\u3092ID\u4ED8\u304D\
      \u3067\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/MaxSubarrayTree.hpp
    title: "\u533A\u9593\u7B26\u53F7\u53CD\u8EE2\u30FB\u533A\u9593\u6700\u5927\uFF0F\
      \u6700\u5C0F\u9023\u7D9A\u90E8\u5206\u914D\u5217\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentLiChao.hpp
    title: "\u904E\u53BB\u306E\u7248\u304B\u3089\u5206\u5C90\u3067\u304D\u308B\u76F4\
      \u7DDA\u30FB\u7DDA\u5206\u6700\u5C0F\u5024"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DeletableIndexSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DeletableIndexSet.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DeletableIndexSet {\n   \
    \ using S=std::size_t;\n    std::vector<S> parent_,weight_,first_,last_;\n   \
    \ std::vector<bool> dead_;\n    S alive_;\n    S root(S i) {\n        S p=i;while(parent_[p]!=p)p=parent_[p];\n\
    \        while(i!=p){S next=parent_[i];parent_[i]=p;i=next;}\n        return p;\n\
    \    }\n    void join(S a,S b){\n        a=root(a);b=root(b);if(a==b)return;\n\
    \        if(weight_[a]<weight_[b]){S c=a;a=b;b=c;}\n        parent_[b]=a;weight_[a]+=weight_[b];\n\
    \        if(first_[b]<first_[a])first_[a]=first_[b];\n        if(last_[a]<last_[b])last_[a]=last_[b];\n\
    \    }\n\npublic:\n    explicit DeletableIndexSet(S n):parent_(n),weight_(n,1),first_(n),last_(n),dead_(n),alive_(n){\n\
    \        std::iota(parent_.begin(),parent_.end(),S(0));first_=last_=parent_;\n\
    \    }\n    S size() const{return dead_.size();}\n    S remaining() const{return\
    \ alive_;}\n    bool contains(S i) const{return i<size()&&!dead_[i];}\n    bool\
    \ erase(S i){\n        if(i>=size())throw std::out_of_range(\"DeletableIndexSet\
    \ point\");\n        if(dead_[i])return false;\n        dead_[i]=true;--alive_;\n\
    \        if(i&&dead_[i-1])join(i,i-1);\n        if(i+1<size()&&dead_[i+1])join(i,i+1);\n\
    \        return true;\n    }\n    // Least live index >= i, or size().\n    S\
    \ next(S i) {\n        if(i>size())throw std::out_of_range(\"DeletableIndexSet\
    \ boundary\");\n        return i<size()&&dead_[i] ? last_[root(i)]+1 : i;\n  \
    \  }\n    // Greatest live index < r, or nullopt.\n    std::optional<S> previous(S\
    \ r){\n        if(r>size())throw std::out_of_range(\"DeletableIndexSet boundary\"\
    );\n        if(!r)return std::nullopt;\n        --r;\n        if(dead_[r]){\n\
    \            r=first_[root(r)];\n            if(!r)return std::nullopt;\n    \
    \        --r;\n        }\n        return r;\n    }\n    template<class Visit>\n\
    \    S erase_each(S l,S r,Visit visit){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DeletableIndexSet range\");\n        S count=0;\n        for(S i=next(l);i<r;i=next(i)){erase(i);visit(i);++count;}\n\
    \        return count;\n    }\n    S erase_range(S l,S r){return erase_each(l,r,[](S){});}\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/DynamicBitVector.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitVector.hpp.html\n\
    #line 4 \"daily/data-structure/DynamicBitVector.hpp\"\n#include <cstdint>\n#line\
    \ 7 \"daily/data-structure/DynamicBitVector.hpp\"\n#include <utility>\n#line 9\
    \ \"daily/data-structure/DynamicBitVector.hpp\"\n\nnamespace eez::daily {\n\n\
    class DynamicBitVector {\n    using S=std::size_t;\n    struct Node {std::uint64_t\
    \ priority=0;S a=0,b=0,len=0,ones=0;bool bit=false,flip=false;};\n    std::vector<Node>\
    \ nodes_{Node{}};\n    std::vector<S> free_;\n    S root_=0;\n    std::uint64_t\
    \ seed_;\n\n    std::uint64_t priority(){\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n\
    \        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    S make(bool bit){\n        Node node{priority(),0,0,1,S(bit),bit,false};\n\
    \        if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}\n \
    \       S p=free_.back();free_.pop_back();nodes_[p]=node;return p;\n    }\n  \
    \  void invert(S p){\n        if(!p)return;\n        auto& n=nodes_[p];n.bit=!n.bit;n.flip=!n.flip;n.ones=n.len-n.ones;\n\
    \    }\n    void push(S p){auto& n=nodes_[p];if(n.flip){invert(n.a);invert(n.b);n.flip=false;}}\n\
    \    void pull(S p){auto& n=nodes_[p];n.len=1+nodes_[n.a].len+nodes_[n.b].len;n.ones=S(n.bit)+nodes_[n.a].ones+nodes_[n.b].ones;}\n\
    \    S merge(S a,S b){\n        if(!a||!b)return a?a:b;\n        if(nodes_[a].priority<nodes_[b].priority){\n\
    \            push(a);nodes_[a].b=merge(nodes_[a].b,b);pull(a);return a;\n    \
    \    }\n        push(b);nodes_[b].a=merge(a,nodes_[b].a);pull(b);return b;\n \
    \   }\n    std::pair<S,S> split(S p,S k){\n        if(!p)return {0,0};\n     \
    \   push(p);auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        if(k<=left){auto\
    \ [a,b]=split(n.a,k);n.a=b;pull(p);return {a,p};}\n        auto [a,b]=split(n.b,k-left-1);n.b=a;pull(p);return\
    \ {p,b};\n    }\n    S count(S p,bool effective_one) const{return effective_one?nodes_[p].ones:nodes_[p].len-nodes_[p].ones;}\n\
    \    S prefix(S p,S r,bool bit,bool inv) const{\n        if(!r)return 0;\n   \
    \     const auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        const bool\
    \ child_inv=inv!=n.flip;\n        if(r<=left)return prefix(n.a,r,bit,child_inv);\n\
    \        return count(n.a,bit!=child_inv)+((n.bit!=inv)==bit)+prefix(n.b,r-left-1,bit,child_inv);\n\
    \    }\n    S select(S p,S k,bool bit,bool inv) const {\n        const auto& n=nodes_[p];\n\
    \        const bool child_inv=inv!=n.flip;\n        const S good=count(n.a,bit!=child_inv);\n\
    \        if(k<good)return select(n.a,k,bit,child_inv);\n        k-=good;\n   \
    \     const bool own=(n.bit!=inv)==bit;\n        const S left=nodes_[n.a].len;\n\
    \        if(own&&!k)return left;\n        return left+1+select(n.b,k-own,bit,child_inv);\n\
    \    }\n\npublic:\n    explicit DynamicBitVector(std::uint64_t seed=0x85bbcb1206ac784fULL):seed_(seed){}\n\
    \    explicit DynamicBitVector(const std::vector<bool>& bits,std::uint64_t seed=0x85bbcb1206ac784fULL)\n\
    \        :DynamicBitVector(seed){\n        if(bits.size()>=nodes_.max_size())throw\
    \ std::length_error(\"DynamicBitVector size\");\n        nodes_.reserve(bits.size()+1);\n\
    \        for(bool x:bits)root_=merge(root_,make(x));\n    }\n    S size() const{return\
    \ nodes_[root_].len;}\n    S rank(S r,bool bit=true) const {\n        if(r>size())throw\
    \ std::out_of_range(\"DynamicBitVector rank\");\n        return prefix(root_,r,bit,false);\n\
    \    }\n    std::optional<S> select(S k,bool bit=true) const{\n        if(k>=count(root_,bit))return\
    \ std::nullopt;\n        return select(root_,k,bit,false);\n    }\n    bool get(S\
    \ i) const{\n        if(i>=size())throw std::out_of_range(\"DynamicBitVector point\"\
    );\n        return rank(i+1)!=rank(i);\n    }\n    void insert(S i,bool bit){\n\
    \        if(i>size())throw std::out_of_range(\"DynamicBitVector insert\");\n \
    \       S point=make(bit);\n        auto [a,b]=split(root_,i);\n        root_=merge(merge(a,point),b);\n\
    \    }\n    bool erase(S i){\n        if(i>=size())throw std::out_of_range(\"\
    DynamicBitVector erase\");\n        auto [a,b]=split(root_,i);auto [point,c]=split(b,1);\n\
    \        const auto bit=nodes_[point].bit;free_.push_back(point);root_=merge(a,c);return\
    \ bit;\n    }\n    void flip(S l,S r){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DynamicBitVector range\");\n        if(l==r)return;\n        auto [a,b]=split(root_,l);auto\
    \ [mid,c]=split(b,r-l);\n        invert(mid);root_=merge(merge(a,mid),c);\n  \
    \  }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/IntervalOverlapIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalOverlapIndex.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/data-structure/IntervalOverlapIndex.hpp\"\
    \n#include <limits>\n#include <map>\n#include <memory>\n#line 13 \"daily/data-structure/IntervalOverlapIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass IntervalOverlapIndex {\npublic:\n    using\
    \ Coord=std::int64_t;\n    using Id=std::size_t;\n    struct Interval{Coord begin,end;Id\
    \ id;};\n\nprivate:\n    using Key=std::pair<Coord,Id>;\n    struct Node;\n  \
    \  using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Interval data;\n\
    \        Coord far;\n        std::uint64_t priority;\n        Ptr left,right;\n\
    \        Node(Interval d,std::uint64_t p):data(d),far(d.end),priority(p){}\n \
    \       Key key() const{return {data.begin,data.id};}\n    };\n    Ptr root_;\n\
    \    std::map<Id,Coord> starts_;\n    std::uint64_t seed_;\n    Id next_=0;\n\n\
    \    std::uint64_t priority(){\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n\
    \        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static void pull(Node& p) {\n        p.far=p.data.end;\n\
    \        if(p.left)p.far=std::max(p.far,p.left->far);\n        if(p.right)p.far=std::max(p.far,p.right->far);\n\
    \    }\n    template<bool L> static void rotate(Ptr& p){\n        auto& edge=L?p->left:p->right;\n\
    \        auto q=std::move(edge);\n        auto& other=L?q->right:q->left;\n  \
    \      edge=std::move(other);pull(*p);other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    static void insert(Ptr& p,Ptr a){\n        if(!p){p=std::move(a);return;}\n\
    \        if(a->key()<p->key()){\n            insert(p->left,std::move(a));if(p->left->priority<p->priority)rotate<true>(p);\n\
    \        }else {\n            insert(p->right,std::move(a));if(p->right->priority<p->priority)rotate<false>(p);\n\
    \        }\n        pull(*p);\n    }\n    static Ptr merge(Ptr a,Ptr b){\n   \
    \     if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=merge(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=merge(std::move(a),std::move(b->left));pull(*b);return\
    \ b;\n    }\n    static void erase(Ptr& p,Key key){\n        if(key==p->key()){p=merge(std::move(p->left),std::move(p->right));return;}\n\
    \        if(key<p->key())erase(p->left,key);else erase(p->right,key);\n      \
    \  pull(*p);\n    }\n    static void report(const Ptr& p,Coord l,Coord r,std::size_t\
    \ limit,std::vector<Interval>& out){\n        if(!p||p->far<=l||out.size()==limit)return;\n\
    \        report(p->left,l,r,limit,out);\n        if(p->data.begin>=r||out.size()==limit)return;\n\
    \        if(p->data.end>l)out.push_back(p->data);\n        report(p->right,l,r,limit,out);\n\
    \    }\n\npublic:\n    explicit IntervalOverlapIndex(std::uint64_t seed=0x81cbb6bd556980b1ULL):seed_(seed){}\n\
    \    Id insert(Coord l,Coord r) {\n        if(l>=r)throw std::invalid_argument(\"\
    IntervalOverlapIndex empty interval\");\n        if(next_==std::numeric_limits<Id>::max())throw\
    \ std::length_error(\"IntervalOverlapIndex IDs\");\n        auto p=std::make_unique<Node>(Interval{l,r,next_},priority());\n\
    \        starts_.emplace(next_,l);insert(root_,std::move(p));return next_++;\n\
    \    }\n    bool erase(Id id){\n        auto p=starts_.find(id);if(p==starts_.end())return\
    \ false;\n        erase(root_,{p->second,id});starts_.erase(p);return true;\n\
    \    }\n    std::size_t size() const{return starts_.size();}\n    std::vector<Interval>\
    \ overlaps(Coord l,Coord r,std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ const{\n        if(l>r)throw std::invalid_argument(\"IntervalOverlapIndex reversed\
    \ query\");\n        std::vector<Interval> out;\n        if(l<r)report(root_,l,r,limit,out);\n\
    \        return out;\n    }\n    std::optional<Interval> first_overlap(Coord l,Coord\
    \ r) const{\n        auto a=overlaps(l,r,1);return a.empty()?std::nullopt:std::optional<Interval>(a.front());\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/MaxSubarrayTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/MaxSubarrayTree.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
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
    }\n\n} // namespace eez::daily\n#line 7 \"daily/data-structure/MaxSubarrayTree.hpp\"\
    \n#include <tuple>\n#line 10 \"daily/data-structure/MaxSubarrayTree.hpp\"\n\n\
    namespace eez::daily {\n\nclass MaxSubarrayTree {\n    using S=std::size_t;\n\
    \    using I=std::int64_t;\n\npublic:\n    struct Interval {I sum;S left,right;};\n\
    \nprivate:\n    struct Extrema {Interval pref,suf,sub;};\n    struct Data {S size=0;I\
    \ sum=0;Extrema max{},min{};};\n    static Interval shifted(Interval x,S p){x.left+=p;x.right+=p;return\
    \ x;}\n    static Interval choose(Interval a,Interval b,bool max) {\n        if(a.sum!=b.sum)return\
    \ (max ? a.sum>b.sum : a.sum<b.sum)?a:b;\n        return std::tie(a.left,a.right)<std::tie(b.left,b.right)?a:b;\n\
    \    }\n    static Extrema combine(const Data& a,const Data& b,Extrema x,Extrema\
    \ y,bool max){\n        return {choose(x.pref,{a.sum+y.pref.sum,0,a.size+y.pref.right},max),\n\
    \                choose(shifted(y.suf,a.size),{x.suf.sum+b.sum,x.suf.left,a.size+b.size},max),\n\
    \                choose(choose(x.sub,shifted(y.sub,a.size),max),\n           \
    \            {x.suf.sum+y.pref.sum,x.suf.left,a.size+y.pref.right},max)};\n  \
    \  }\n    struct Op {\n        Data operator()(Data a,Data b) const{\n       \
    \     if(!a.size)return b;\n            if(!b.size)return a;\n            return\
    \ {a.size+b.size,a.sum+b.sum,combine(a,b,a.max,b.max,true),combine(a,b,a.min,b.min,false)};\n\
    \        }\n    };\n    struct Map {\n        static Extrema negative(Extrema\
    \ z){z.pref.sum=-z.pref.sum;z.suf.sum=-z.suf.sum;z.sub.sum=-z.sub.sum;return z;}\n\
    \        Data operator()(bool f,Data a) const{\n            if(!a.size||!f)return\
    \ a;\n            return {a.size,-a.sum,negative(a.min),negative(a.max)};\n  \
    \      }\n    };\n    struct Compose {bool operator()(bool newer,bool older) const{return\
    \ newer!=older;}};\n    using Tree=LazySegmentTree<Data,bool,Op,Map,Compose>;\n\
    \    Tree tree_;\n    static Data make(I x){\n        const Interval v{x,0,1};const\
    \ Extrema e{v,v,v};\n        return {1,x,e,e};\n    }\n    static std::vector<Data>\
    \ initial(const std::vector<I>& a){\n        std::vector<Data> out;out.reserve(a.size());\n\
    \        for(I x:a)out.push_back(make(x));\n        return out;\n    }\n\npublic:\n\
    \    struct Result {I total;Interval maximum,minimum;};\n    explicit MaxSubarrayTree(const\
    \ std::vector<I>& a):tree_(initial(a),Data{},Op{},Map{},Compose{}){}\n    S size()\
    \ const{return tree_.size();}\n    void set(S i,I x){tree_.set(i,make(x));}\n\
    \    void negate(S l,S r){tree_.apply(l,r,true);}\n    std::optional<Result> fold(S\
    \ l,S r){\n        auto d=tree_.fold(l,r);\n        if(!d.size)return std::nullopt;\n\
    \        return Result{d.sum,shifted(d.max.sub,l),shifted(d.min.sub,l)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/PersistentLiChao.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html\n\
    #line 11 \"daily/data-structure/PersistentLiChao.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass PersistentLiChao {\npublic:\n    using I=std::int64_t;\n    using\
    \ Version=std::size_t;\n    struct Line {I a,b,id;};\n    struct Result{I value,id;};\n\
    \nprivate:\n    using S=std::size_t;\n    struct Node {S left=0,right=0;std::optional<Line>\
    \ line;};\n    std::vector<I> x_;\n    std::vector<Node> nodes_{Node{}};\n   \
    \ std::vector<S> roots_{0};\n    bool max_;\n\n    static Result eval(Line f,I\
    \ x) {\n        constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \        if((x>0&&(f.a<lo/x||f.a>hi/x))||\n           (x<0&&((f.a>0&&x<lo/f.a)||(f.a<0&&f.a<hi/x))))\n\
    \            throw std::overflow_error(\"PersistentLiChao product overflow\");\n\
    \        const I p=f.a*x;\n        if((f.b>0&&p>hi-f.b)||(f.b<0&&p<lo-f.b))\n\
    \            throw std::overflow_error(\"PersistentLiChao add overflow\");\n \
    \       return {p+f.b,f.id};\n    }\n    bool better(Result a,Result b) const\
    \ {\n        return a.value==b.value ? a.id<b.id : max_ ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,S i) const {return better(eval(a,x_[i]),eval(b,x_[i]));}\n\
    \    S save(Node a){nodes_.push_back(a);return nodes_.size()-1;}\n    S insert(S\
    \ p,S l,S r,Line f) {\n        Node a=nodes_[p];\n        if(!a.line){a.line=f;return\
    \ save(a);}\n        const S m=l+(r-l)/2;\n        if(better(f,*a.line,m))std::swap(f,*a.line);\n\
    \        if(r-l>1){\n            if(better(f,*a.line,l))a.left=insert(a.left,l,m,f);\n\
    \            else if(better(f,*a.line,r-1))a.right=insert(a.right,m,r,f);\n  \
    \      }\n        return save(a);\n    }\n    S segment(S p,S l,S r,S a,S b,Line\
    \ f){\n        if(r<=a||b<=l)return p;\n        if(a<=l&&r<=b)return insert(p,l,r,f);\n\
    \        const S m=l+(r-l)/2;\n        Node next=nodes_[p];\n        next.left=segment(next.left,l,m,a,b,f);next.right=segment(next.right,m,r,a,b,f);\n\
    \        return save(next);\n    }\n    S rank(I x) const{return static_cast<S>(std::lower_bound(x_.begin(),x_.end(),x)-x_.begin());}\n\
    \npublic:\n    explicit PersistentLiChao(std::vector<I> xs,bool maximize=false):x_(std::move(xs)),max_(maximize){\n\
    \        std::sort(x_.begin(),x_.end());x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \    }\n    S coordinates() const{return x_.size();}\n    S versions() const{return\
    \ roots_.size();}\n    Version add_index_segment(Version v,S l,S r,Line f){\n\
    \        if(l>r||r>x_.size())throw std::out_of_range(\"PersistentLiChao index\
    \ range\");\n        S p=roots_.at(v);\n        if(l<r){\n            eval(f,x_[l]);eval(f,x_[r-1]);\n\
    \            p=segment(p,0,x_.size(),l,r,f);\n        }\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    Version add_line(Version v,Line f){return add_index_segment(v,0,x_.size(),f);}\n\
    \    Version add_segment(Version v,I l,I r,Line f){\n        if(l>r)throw std::out_of_range(\"\
    PersistentLiChao coordinate range\");\n        return add_index_segment(v,rank(l),rank(r),f);\n\
    \    }\n    std::optional<Result> query(Version v,I x) const {\n        S i=rank(x);\n\
    \        if(i==x_.size()||x_[i]!=x)throw std::out_of_range(\"PersistentLiChao\
    \ coordinate\");\n        std::optional<Result> ans;\n        for(S p=roots_.at(v),l=0,r=x_.size();p;){\n\
    \            const auto& a=nodes_[p];\n            if(a.line){\n             \
    \   const auto z=eval(*a.line,x);\n                if(!ans||better(z,*ans))ans=z;\n\
    \            }\n            if(r-l==1)break;\n            const S m=l+(r-l)/2;\n\
    \            if(i<m){r=m;p=a.left;}else{l=m;p=a.right;}\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"tests/daily_version_bits_and_intervals.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_version_bits_and_intervals.cpp\"\n\
    #include <random>\n#include <set>\n#line 14 \"tests/daily_version_bits_and_intervals.cpp\"\
    \nusing namespace eez::daily;\nstd::mt19937 g(122077);\nint rnd(int n){return\
    \ static_cast<int>(g()%static_cast<unsigned>(n));}\nvoid lines() {\n    using\
    \ P=PersistentLiChao;\n    using I=P::I;\n    for(int it=0;it<550;++it) {\n  \
    \      bool max=it%2;\n        std::vector<I> x{0};for(int i=0,n=rnd(50);i<n;++i)x.push_back(rnd(201)-100);\n\
    \        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        P p(x,max);\n        std::vector<std::vector<std::tuple<std::size_t,std::size_t,P::Line>>>\
    \ states(1);\n        for(int j=0;j<130;++j){\n            int v=rnd(static_cast<int>(states.size()));\n\
    \            std::size_t l=rnd(static_cast<int>(x.size()+1)),r=rnd(static_cast<int>(x.size()+1));\n\
    \            if(l>r)std::swap(l,r);\n            P::Line f{rnd(201)-100,rnd(201)-100,rnd(14)};\n\
    \            auto s=states[v];s.emplace_back(l,r,f);\n            assert(p.add_index_segment(v,l,r,f)==states.size());states.push_back(std::move(s));\n\
    \            for(int k=0;k<3;++k){\n                v=rnd(static_cast<int>(states.size()));\n\
    \                auto i=static_cast<std::size_t>(rnd(static_cast<int>(x.size())));\n\
    \                std::optional<P::Result> expected;\n                for(auto\
    \ [a,b,line]:states[v])if(a<=i&&i<b){\n                    P::Result z{line.a*x[i]+line.b,line.id};\n\
    \                    if(!expected||(max?z.value>expected->value:z.value<expected->value)||\n\
    \                       (z.value==expected->value&&z.id<expected->id))expected=z;\n\
    \                }\n                auto got=p.query(v,x[i]);assert(bool(got)==bool(expected));\n\
    \                if(got)assert(got->value==expected->value&&got->id==expected->id);\n\
    \            }\n        }\n    }\n    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    P p({lo,-1,0,hi});\n    auto a=p.add_line(0,{1,0,1});\n    auto b=p.add_index_segment(0,1,4,{-1,0,9});\n\
    \    assert(p.query(a,lo)->value==lo&&!p.query(b,lo)&&p.query(b,hi)->value==-hi);\n\
    \    bool err=false;\n    try{(void)p.add_line(a,{-1,1,5});}catch(const std::overflow_error&){err=true;}\n\
    \    assert(err&&p.versions()==3&&p.query(a,hi)->value==hi);\n}\nvoid bits(){\n\
    \    for(int it=0;it<480;++it){\n        std::vector<bool>a(rnd(45));for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=rnd(2);\n        DynamicBitVector b(a,g());\n      \
    \  for(int j=0;j<430;++j){\n            int n=static_cast<int>(a.size()),op=rnd(6);\n\
    \            if(!n||op<2){int i=rnd(n+1);bool x=rnd(2);a.insert(a.begin()+i,x);b.insert(i,x);}\n\
    \            else if(op==2){int i=rnd(n);assert(b.erase(i)==a[i]);a.erase(a.begin()+i);}\n\
    \            else if(op==3){int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);b.flip(l,r);for(int\
    \ i=l;i<r;++i)a[i]=!a[i];}\n            n=static_cast<int>(a.size());\n      \
    \      int r=rnd(n+1),k=rnd(n+1);\n            bool bit=rnd(2);\n            assert(b.rank(r,bit)==static_cast<std::size_t>(std::count(a.begin(),a.begin()+r,bit)));\n\
    \            std::optional<std::size_t>want;\n            for(int i=0;i<n;++i)if(a[i]==bit&&k--==0){want=i;break;}\n\
    \            const int query=want?static_cast<int>(std::count(a.begin(),a.begin()+*want,bit)):n;\n\
    \            assert(b.select(query,bit)==want);\n            if(n){int i=rnd(n);assert(b.get(i)==a[i]);}\n\
    \        }\n    }\n}\nvoid intervals(){\n    using X=IntervalOverlapIndex::Coord;\n\
    \    constexpr X lo=std::numeric_limits<X>::min(),hi=std::numeric_limits<X>::max();\n\
    \    IntervalOverlapIndex wide;\n    auto a=wide.insert(lo,hi),b=wide.insert(0,hi);\n\
    \    assert(wide.first_overlap(hi-1,hi)->id==a);\n    assert(wide.erase(a)&&wide.first_overlap(hi-1,hi)->id==b);\n\
    \    assert(wide.overlaps(lo,0).empty()&&wide.overlaps(hi,hi).empty());\n    for(int\
    \ it=0;it<280;++it){\n        IntervalOverlapIndex s(g());\n        std::map<std::size_t,std::pair<X,X>>\
    \ m;\n        std::size_t issued=0;\n        for(int j=0;j<450;++j){\n       \
    \     X l=rnd(350)-175,r=rnd(350)-175;if(l>r)std::swap(l,r);\n            if(rnd(2)&&l<r){auto\
    \ id=s.insert(l,r);assert(id==issued++);m.emplace(id,std::pair{l,r});}\n     \
    \       else{auto id=static_cast<std::size_t>(rnd(static_cast<int>(issued+1)));assert(s.erase(id)==bool(m.erase(id)));}\n\
    \            int cap=rnd(12);\n            std::vector<std::tuple<X,std::size_t,X>>\
    \ want;\n            if(l<r)for(auto [k,v]:m)if(v.first<r&&l<v.second)want.emplace_back(v.first,k,v.second);\n\
    \            std::sort(want.begin(),want.end());\n            auto first=s.first_overlap(l,r);if(want.empty())assert(!first);else\
    \ assert(first&&first->id==std::get<1>(want[0]));\n            auto out=s.overlaps(l,r,cap);\n\
    \            assert(out.size()==std::min<std::size_t>(cap,want.size()));\n   \
    \         for(std::size_t i=0;i<out.size();++i)assert((std::tuple{out[i].begin,out[i].id,out[i].end}==want[i]));\n\
    \        }\n    }\n}\nvoid subarray(){\n    using I=std::int64_t;\n    for(int\
    \ it=0;it<480;++it){\n        int n=rnd(65);std::vector<I>a(n);for(auto& x:a)x=rnd(17)-8;\n\
    \        MaxSubarrayTree tree(a);\n        for(int j=0;j<240;++j){\n         \
    \   int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            int action=rnd(3);\n\
    \            if(action==0){tree.negate(l,r);for(int i=l;i<r;++i)a[i]=-a[i];}\n\
    \            if(action==1&&n){int i=rnd(n);a[i]=rnd(21)-10;tree.set(i,a[i]);}\n\
    \            auto out=tree.fold(l,r);\n            if(l==r){assert(!out);continue;}\n\
    \            std::tuple<I,int,int>want_max{a[l],l,l+1},want_min=want_max;\n  \
    \          for(int i=l;i<r;++i){\n                I sum=0;\n                for(int\
    \ k=i;k<r;++k){\n                    sum+=a[k];\n                    if(sum>std::get<0>(want_max))want_max={sum,i,k+1};\n\
    \                    if(sum<std::get<0>(want_min))want_min={sum,i,k+1};\n    \
    \            }\n            }\n            assert(out&&out->total==std::accumulate(a.begin()+l,a.begin()+r,I{}));\n\
    \            assert((std::tuple{out->maximum.sum,int(out->maximum.left),int(out->maximum.right)}==want_max));\n\
    \            assert((std::tuple{out->minimum.sum,int(out->minimum.left),int(out->minimum.right)}==want_min));\n\
    \        }\n    }\n}\nvoid deletions(){\n    for(int it=0;it<500;++it){\n    \
    \    int n=rnd(1900);DeletableIndexSet s(n);std::set<std::size_t> a;\n       \
    \ for(int i=0;i<n;++i)a.insert(i);\n        for(int j=0;j<200;++j){\n        \
    \    int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            auto lower=a.lower_bound(l);\n\
    \            if(lower==a.end())assert(s.next(l)==static_cast<std::size_t>(n));else\
    \ assert(s.next(l)==*lower);\n            auto previous=a.lower_bound(r);\n  \
    \          if(previous==a.begin())assert(!s.previous(r));else assert(s.previous(r)==*std::prev(previous));\n\
    \            if(j<4||rnd(8)==0){\n                std::vector<std::size_t>want(lower,a.lower_bound(r)),got;\n\
    \                assert(s.erase_each(l,r,[&](auto i){got.push_back(i);})==want.size()&&want==got);\n\
    \                for(auto x:got)a.erase(x);\n            }else if(l<n)assert(s.erase(l)==bool(a.erase(l)));\n\
    \            assert(s.remaining()==a.size());\n        }\n    }\n}\nint main(){lines();bits();intervals();subarray();deletions();}\n"
  code: "#include \"../daily/data-structure/DeletableIndexSet.hpp\"\n#include \"../daily/data-structure/DynamicBitVector.hpp\"\
    \n#include \"../daily/data-structure/IntervalOverlapIndex.hpp\"\n#include \"../daily/data-structure/MaxSubarrayTree.hpp\"\
    \n#include \"../daily/data-structure/PersistentLiChao.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <map>\n#include <random>\n#include\
    \ <set>\n#include <tuple>\n#include <vector>\nusing namespace eez::daily;\nstd::mt19937\
    \ g(122077);\nint rnd(int n){return static_cast<int>(g()%static_cast<unsigned>(n));}\n\
    void lines() {\n    using P=PersistentLiChao;\n    using I=P::I;\n    for(int\
    \ it=0;it<550;++it) {\n        bool max=it%2;\n        std::vector<I> x{0};for(int\
    \ i=0,n=rnd(50);i<n;++i)x.push_back(rnd(201)-100);\n        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        P p(x,max);\n        std::vector<std::vector<std::tuple<std::size_t,std::size_t,P::Line>>>\
    \ states(1);\n        for(int j=0;j<130;++j){\n            int v=rnd(static_cast<int>(states.size()));\n\
    \            std::size_t l=rnd(static_cast<int>(x.size()+1)),r=rnd(static_cast<int>(x.size()+1));\n\
    \            if(l>r)std::swap(l,r);\n            P::Line f{rnd(201)-100,rnd(201)-100,rnd(14)};\n\
    \            auto s=states[v];s.emplace_back(l,r,f);\n            assert(p.add_index_segment(v,l,r,f)==states.size());states.push_back(std::move(s));\n\
    \            for(int k=0;k<3;++k){\n                v=rnd(static_cast<int>(states.size()));\n\
    \                auto i=static_cast<std::size_t>(rnd(static_cast<int>(x.size())));\n\
    \                std::optional<P::Result> expected;\n                for(auto\
    \ [a,b,line]:states[v])if(a<=i&&i<b){\n                    P::Result z{line.a*x[i]+line.b,line.id};\n\
    \                    if(!expected||(max?z.value>expected->value:z.value<expected->value)||\n\
    \                       (z.value==expected->value&&z.id<expected->id))expected=z;\n\
    \                }\n                auto got=p.query(v,x[i]);assert(bool(got)==bool(expected));\n\
    \                if(got)assert(got->value==expected->value&&got->id==expected->id);\n\
    \            }\n        }\n    }\n    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    P p({lo,-1,0,hi});\n    auto a=p.add_line(0,{1,0,1});\n    auto b=p.add_index_segment(0,1,4,{-1,0,9});\n\
    \    assert(p.query(a,lo)->value==lo&&!p.query(b,lo)&&p.query(b,hi)->value==-hi);\n\
    \    bool err=false;\n    try{(void)p.add_line(a,{-1,1,5});}catch(const std::overflow_error&){err=true;}\n\
    \    assert(err&&p.versions()==3&&p.query(a,hi)->value==hi);\n}\nvoid bits(){\n\
    \    for(int it=0;it<480;++it){\n        std::vector<bool>a(rnd(45));for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=rnd(2);\n        DynamicBitVector b(a,g());\n      \
    \  for(int j=0;j<430;++j){\n            int n=static_cast<int>(a.size()),op=rnd(6);\n\
    \            if(!n||op<2){int i=rnd(n+1);bool x=rnd(2);a.insert(a.begin()+i,x);b.insert(i,x);}\n\
    \            else if(op==2){int i=rnd(n);assert(b.erase(i)==a[i]);a.erase(a.begin()+i);}\n\
    \            else if(op==3){int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);b.flip(l,r);for(int\
    \ i=l;i<r;++i)a[i]=!a[i];}\n            n=static_cast<int>(a.size());\n      \
    \      int r=rnd(n+1),k=rnd(n+1);\n            bool bit=rnd(2);\n            assert(b.rank(r,bit)==static_cast<std::size_t>(std::count(a.begin(),a.begin()+r,bit)));\n\
    \            std::optional<std::size_t>want;\n            for(int i=0;i<n;++i)if(a[i]==bit&&k--==0){want=i;break;}\n\
    \            const int query=want?static_cast<int>(std::count(a.begin(),a.begin()+*want,bit)):n;\n\
    \            assert(b.select(query,bit)==want);\n            if(n){int i=rnd(n);assert(b.get(i)==a[i]);}\n\
    \        }\n    }\n}\nvoid intervals(){\n    using X=IntervalOverlapIndex::Coord;\n\
    \    constexpr X lo=std::numeric_limits<X>::min(),hi=std::numeric_limits<X>::max();\n\
    \    IntervalOverlapIndex wide;\n    auto a=wide.insert(lo,hi),b=wide.insert(0,hi);\n\
    \    assert(wide.first_overlap(hi-1,hi)->id==a);\n    assert(wide.erase(a)&&wide.first_overlap(hi-1,hi)->id==b);\n\
    \    assert(wide.overlaps(lo,0).empty()&&wide.overlaps(hi,hi).empty());\n    for(int\
    \ it=0;it<280;++it){\n        IntervalOverlapIndex s(g());\n        std::map<std::size_t,std::pair<X,X>>\
    \ m;\n        std::size_t issued=0;\n        for(int j=0;j<450;++j){\n       \
    \     X l=rnd(350)-175,r=rnd(350)-175;if(l>r)std::swap(l,r);\n            if(rnd(2)&&l<r){auto\
    \ id=s.insert(l,r);assert(id==issued++);m.emplace(id,std::pair{l,r});}\n     \
    \       else{auto id=static_cast<std::size_t>(rnd(static_cast<int>(issued+1)));assert(s.erase(id)==bool(m.erase(id)));}\n\
    \            int cap=rnd(12);\n            std::vector<std::tuple<X,std::size_t,X>>\
    \ want;\n            if(l<r)for(auto [k,v]:m)if(v.first<r&&l<v.second)want.emplace_back(v.first,k,v.second);\n\
    \            std::sort(want.begin(),want.end());\n            auto first=s.first_overlap(l,r);if(want.empty())assert(!first);else\
    \ assert(first&&first->id==std::get<1>(want[0]));\n            auto out=s.overlaps(l,r,cap);\n\
    \            assert(out.size()==std::min<std::size_t>(cap,want.size()));\n   \
    \         for(std::size_t i=0;i<out.size();++i)assert((std::tuple{out[i].begin,out[i].id,out[i].end}==want[i]));\n\
    \        }\n    }\n}\nvoid subarray(){\n    using I=std::int64_t;\n    for(int\
    \ it=0;it<480;++it){\n        int n=rnd(65);std::vector<I>a(n);for(auto& x:a)x=rnd(17)-8;\n\
    \        MaxSubarrayTree tree(a);\n        for(int j=0;j<240;++j){\n         \
    \   int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            int action=rnd(3);\n\
    \            if(action==0){tree.negate(l,r);for(int i=l;i<r;++i)a[i]=-a[i];}\n\
    \            if(action==1&&n){int i=rnd(n);a[i]=rnd(21)-10;tree.set(i,a[i]);}\n\
    \            auto out=tree.fold(l,r);\n            if(l==r){assert(!out);continue;}\n\
    \            std::tuple<I,int,int>want_max{a[l],l,l+1},want_min=want_max;\n  \
    \          for(int i=l;i<r;++i){\n                I sum=0;\n                for(int\
    \ k=i;k<r;++k){\n                    sum+=a[k];\n                    if(sum>std::get<0>(want_max))want_max={sum,i,k+1};\n\
    \                    if(sum<std::get<0>(want_min))want_min={sum,i,k+1};\n    \
    \            }\n            }\n            assert(out&&out->total==std::accumulate(a.begin()+l,a.begin()+r,I{}));\n\
    \            assert((std::tuple{out->maximum.sum,int(out->maximum.left),int(out->maximum.right)}==want_max));\n\
    \            assert((std::tuple{out->minimum.sum,int(out->minimum.left),int(out->minimum.right)}==want_min));\n\
    \        }\n    }\n}\nvoid deletions(){\n    for(int it=0;it<500;++it){\n    \
    \    int n=rnd(1900);DeletableIndexSet s(n);std::set<std::size_t> a;\n       \
    \ for(int i=0;i<n;++i)a.insert(i);\n        for(int j=0;j<200;++j){\n        \
    \    int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            auto lower=a.lower_bound(l);\n\
    \            if(lower==a.end())assert(s.next(l)==static_cast<std::size_t>(n));else\
    \ assert(s.next(l)==*lower);\n            auto previous=a.lower_bound(r);\n  \
    \          if(previous==a.begin())assert(!s.previous(r));else assert(s.previous(r)==*std::prev(previous));\n\
    \            if(j<4||rnd(8)==0){\n                std::vector<std::size_t>want(lower,a.lower_bound(r)),got;\n\
    \                assert(s.erase_each(l,r,[&](auto i){got.push_back(i);})==want.size()&&want==got);\n\
    \                for(auto x:got)a.erase(x);\n            }else if(l<n)assert(s.erase(l)==bool(a.erase(l)));\n\
    \            assert(s.remaining()==a.size());\n        }\n    }\n}\nint main(){lines();bits();intervals();subarray();deletions();}\n"
  dependsOn:
  - daily/data-structure/DeletableIndexSet.hpp
  - daily/data-structure/DynamicBitVector.hpp
  - daily/data-structure/IntervalOverlapIndex.hpp
  - daily/data-structure/MaxSubarrayTree.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/data-structure/PersistentLiChao.hpp
  isVerificationFile: false
  path: tests/daily_version_bits_and_intervals.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_version_bits_and_intervals.cpp
layout: document
redirect_from:
- /library/tests/daily_version_bits_and_intervals.cpp
- /library/tests/daily_version_bits_and_intervals.cpp.html
title: tests/daily_version_bits_and_intervals.cpp
---
