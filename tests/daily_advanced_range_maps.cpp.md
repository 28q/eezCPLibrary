---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DenseSegmentTree2D.hpp
    title: "\u70B9\u4EE3\u5165\u4ED8\u304D\u306E\u5BC6\u306A\u9577\u65B9\u5F62\u96C6\
      \u7D04"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OrderedFoldMap.hpp
    title: "\u672A\u767B\u9332\u30AD\u30FC\u3067\u4F5C\u308B\u9806\u5E8F\u4ED8\u304D\
      \u533A\u9593\u7A4D\u30DE\u30C3\u30D7"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentDistinctRange.hpp
    title: "\u7167\u4F1A\u3092\u5148\u8AAD\u307F\u3057\u306A\u3044\u9759\u7684\u533A\
      \u9593\u306E\u7A2E\u985E\u6570"
  - icon: ':warning:'
    path: daily/data-structure/RollbackLazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\u306E\u7BC4\u56F2\u66F4\
      \u65B0\u3092\u5DFB\u304D\u623B\u3059"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/SparseBitPaint.hpp
    title: "\u5E83\u3044\u5EA7\u6A19\u306E\u533A\u9593\u5857\u308A\u66FF\u3048\u30FB\
      \u53CD\u8EE2\u30FB\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DenseSegmentTree2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DenseSegmentTree2D.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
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
    } // namespace eez::daily\n#line 8 \"daily/data-structure/DenseSegmentTree2D.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T,class Op>\nclass DenseSegmentTree2D\
    \ {\n    using S=std::size_t;\n    S h_,w_,ybase_,xbase_,stride_;\n    T id_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<T> a_;\n\n    S i(S y,S x)\
    \ const { return y*stride_+x; }\n    T row(S y,S l,S r) const {\n        T acc=id_;\n\
    \        for(l+=xbase_,r+=xbase_;l<r;l>>=1,r>>=1){\n            if(l&1)acc=op_(acc,a_[i(y,l++)]);\n\
    \            if(r&1)acc=op_(acc,a_[i(y,--r)]);\n        }\n        return acc;\n\
    \    }\n    void check(S y,S x) const {\n        if(y>=h_||x>=w_)throw std::out_of_range(\"\
    DenseSegmentTree2D point\");\n    }\n\npublic:\n    DenseSegmentTree2D(S h,S w,T\
    \ identity,Op op)\n        :h_(h),w_(w),ybase_(segment_tree_detail::leaves(h)),xbase_(segment_tree_detail::leaves(w)),\n\
    \         stride_(xbase_*2),id_(std::move(identity)),op_(std::move(op)) {\n  \
    \      if(h_&&w_){\n            if(ybase_*2>a_.max_size()/stride_)throw std::length_error(\"\
    DenseSegmentTree2D grid\");\n            a_.assign(ybase_*2*stride_,id_);\n  \
    \      }\n    }\n    DenseSegmentTree2D(const std::vector<std::vector<T>>& grid,T\
    \ identity,Op op)\n        :DenseSegmentTree2D(grid.size(),grid.empty()?0:grid.front().size(),std::move(identity),std::move(op)){\n\
    \        for(const auto& row:grid)if(row.size()!=w_)throw std::invalid_argument(\"\
    DenseSegmentTree2D ragged grid\");\n        if(a_.empty())return;\n        for(S\
    \ y=0;y<h_;++y){\n            for(S x=0;x<w_;++x)a_[i(y+ybase_,x+xbase_)]=grid[y][x];\n\
    \            for(S x=xbase_;--x;)a_[i(y+ybase_,x)]=op_(a_[i(y+ybase_,2*x)],a_[i(y+ybase_,2*x+1)]);\n\
    \        }\n        for(S y=ybase_;--y;)for(S x=1;x<stride_;++x)\n           \
    \ a_[i(y,x)]=op_(a_[i(2*y,x)],a_[i(2*y+1,x)]);\n    }\n    S height() const{return\
    \ h_;}\n    S width() const{return w_;}\n    T get(S y,S x) const{check(y,x);return\
    \ a_[i(y+ybase_,x+xbase_)];}\n    void set(S y,S x,const T& value) {\n       \
    \ check(y,x);y+=ybase_;x+=xbase_;\n        a_[i(y,x)]=value;\n        for(S k=x;k>>=1;)a_[i(y,k)]=op_(a_[i(y,2*k)],a_[i(y,2*k+1)]);\n\
    \        while(y>>=1)for(S k=x;k;k>>=1)a_[i(y,k)]=op_(a_[i(2*y,k)],a_[i(2*y+1,k)]);\n\
    \    }\n    T fold(S y0,S x0,S y1,S x1) const {\n        if(y0>y1||x0>x1||y1>h_||x1>w_)throw\
    \ std::out_of_range(\"DenseSegmentTree2D range\");\n        if(y0==y1||x0==x1)return\
    \ id_;\n        T acc=id_;\n        for(y0+=ybase_,y1+=ybase_;y0<y1;y0>>=1,y1>>=1){\n\
    \            if(y0&1)acc=op_(acc,row(y0++,x0,x1));\n            if(y1&1)acc=op_(acc,row(--y1,x0,x1));\n\
    \        }\n        return acc;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/OrderedFoldMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html\n\
    #line 4 \"daily/data-structure/OrderedFoldMap.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#include <memory>\n#include <optional>\n#line 9 \"daily/data-structure/OrderedFoldMap.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Key,class T,class Op,class Less=std::less<Key>>\n\
    class OrderedFoldMap {\n    using S=std::size_t;\n    struct Node;\n    using\
    \ Ptr=std::unique_ptr<Node>;\n    struct Node{\n        Key key;\n        T value,fold;\n\
    \        std::uint64_t priority;\n        S size=1;\n        Ptr left,right;\n\
    \        Node(Key k,T v,std::uint64_t p):key(std::move(k)),value(std::move(v)),fold(value),priority(p){}\n\
    \    };\n    Ptr root_;\n    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n   \
    \     auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    static S count(const Ptr& p){return p?p->size:0;}\n    const T& fold(const\
    \ Ptr& p) const{return p?p->fold:id_;}\n    void pull(Node& p){\n        p.size=1+count(p.left)+count(p.right);\n\
    \        p.fold=op_(op_(fold(p.left),p.value),fold(p.right));\n    }\n    template<bool\
    \ Left>\n    void rotate(Ptr& p){\n        auto& side=Left?p->left:p->right;\n\
    \        auto q=std::move(side);\n        auto& other=Left?q->right:q->left;\n\
    \        side=std::move(other);\n        pull(*p);\n        other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    void edit(Ptr& p,Key& key,T& value){\n        if(!p){p=std::make_unique<Node>(std::move(key),std::move(value),priority());return;}\n\
    \        if(less_(key,p->key)){edit(p->left,key,value);if(p->left->priority<p->priority)rotate<true>(p);}\n\
    \        else if(less_(p->key,key)){edit(p->right,key,value);if(p->right->priority<p->priority)rotate<false>(p);}\n\
    \        else p->value=std::move(value);\n        pull(*p);\n    }\n    Ptr join(Ptr\
    \ a,Ptr b) {\n        if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=join(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=join(std::move(a),std::move(b->left));pull(*b);return b;\n\
    \    }\n    bool erase(Ptr& p,const Key& key){\n        if(!p)return false;\n\
    \        bool erased;\n        if(less_(key,p->key))erased=erase(p->left,key);\n\
    \        else if(less_(p->key,key))erased=erase(p->right,key);\n        else{p=join(std::move(p->left),std::move(p->right));return\
    \ true;}\n        if(erased)pull(*p);\n        return erased;\n    }\n    T before(const\
    \ Ptr& p,const Key& key) const {\n        if(!p)return id_;\n        if(!less_(p->key,key))return\
    \ before(p->left,key);\n        return op_(op_(fold(p->left),p->value),before(p->right,key));\n\
    \    }\n    T from(const Ptr& p,const Key& key) const {\n        if(!p)return\
    \ id_;\n        if(less_(p->key,key))return from(p->right,key);\n        return\
    \ op_(from(p->left,key),op_(p->value,fold(p->right)));\n    }\n\npublic:\n   \
    \ explicit OrderedFoldMap(T id,Op op,Less less={},std::uint64_t seed=0x5576c9538f712eabULL)\n\
    \        :id_(std::move(id)),op_(std::move(op)),less_(std::move(less)),seed_(seed){}\n\
    \    void set(Key key,T value){edit(root_,key,value);}\n    bool erase(const Key&\
    \ key){return erase(root_,key);}\n    const T* find(const Key& key) const {\n\
    \        const Node* p=root_.get();\n        while(p) {\n            if(less_(key,p->key))p=p->left.get();\n\
    \            else if(less_(p->key,key))p=p->right.get();\n            else return\
    \ &p->value;\n        }\n        return nullptr;\n    }\n    S size() const {return\
    \ count(root_);}\n    S order_of_key(const Key& key) const {\n        S seen=0;const\
    \ Node* p=root_.get();\n        while(p) {\n            if(less_(p->key,key)){seen+=1+count(p->left);p=p->right.get();}\n\
    \            else p=p->left.get();\n        }\n        return seen;\n    }\n \
    \   std::optional<std::pair<Key,T>> kth(S i) const {\n        auto p=root_.get();\n\
    \        while(p){\n            S left=count(p->left);\n            if(i==left)return\
    \ std::pair<Key,T>{p->key,p->value};\n            if(i<left)p=p->left.get();\n\
    \            else{i-=left+1;p=p->right.get();}\n        }\n        return std::nullopt;\n\
    \    }\n    T range_fold(const Key& lo,const Key& hi) const {\n        if(!less_(lo,hi))return\
    \ id_;\n        auto p=root_.get();\n        while(p){\n            if(less_(p->key,lo))p=p->right.get();\n\
    \            else if(!less_(p->key,hi))p=p->left.get();\n            else return\
    \ op_(from(p->left,lo),op_(p->value,before(p->right,hi)));\n        }\n      \
    \  return id_;\n    }\n    T all_fold() const {return fold(root_);}\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/PersistentDistinctRange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html\n\
    #include <algorithm>\n#line 8 \"daily/data-structure/PersistentDistinctRange.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/data-structure/PersistentDistinctRange.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PersistentDistinctRange {\n    using S=std::size_t;\n\
    \    using I=std::uint32_t;\n    struct Node { I left=0,right=0,total=0; };\n\
    \    std::vector<Node> nodes_{Node{}};\n    std::vector<I> roots_{0};\n    S n_;\n\
    \n    I write(I p,S l,S r,S i,bool add) {\n        Node a=nodes_[p];\n       \
    \ if(r-l==1)a.total=add;\n        else {\n            S m=l+(r-l)/2;\n       \
    \     if(i<m)a.left=write(a.left,l,m,i,add);\n            else a.right=write(a.right,m,r,i,add);\n\
    \            a.total=nodes_[a.left].total+nodes_[a.right].total;\n        }\n\
    \        if(!a.total)return 0;\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange node index\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I suffix(I p,S l,S r,S cut) const\
    \ {\n        if(!p||r<=cut)return 0;\n        if(cut<=l)return nodes_[p].total;\n\
    \        S m=l+(r-l)/2;\n        return suffix(nodes_[p].left,l,m,cut)+suffix(nodes_[p].right,m,r,cut);\n\
    \    }\n\npublic:\n    template<class Seq,class Less=std::less<>>\n    explicit\
    \ PersistentDistinctRange(const Seq& a,Less less={}):n_(a.size()) {\n        if(n_>=std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange size\");\n        std::vector<S>\
    \ order(n_),old(n_,n_);\n        std::iota(order.begin(),order.end(),S(0));\n\
    \        std::sort(order.begin(),order.end(),[&](S i,S j){\n            if(less(a[i],a[j]))return\
    \ true;\n            if(less(a[j],a[i]))return false;\n            return i<j;\n\
    \        });\n        for(S k=1;k<n_;++k){\n            S i=order[k-1],j=order[k];\n\
    \            if(!less(a[i],a[j]))old[j]=i;\n        }\n        roots_.reserve(n_+1);\n\
    \        for(S i=0;i<n_;++i){\n            I p=roots_.back();\n            if(old[i]!=n_)p=write(p,0,n_,old[i],false);\n\
    \            roots_.push_back(write(p,0,n_,i,true));\n        }\n    }\n    S\
    \ size() const { return n_; }\n    S count(S l,S r) const {\n        if(l>r||r>n_)throw\
    \ std::out_of_range(\"PersistentDistinctRange range\");\n        return l==r ?\
    \ 0 : suffix(roots_[r],0,n_,l);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/RollbackLazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLazySegmentTree.hpp.html\n\
    #line 9 \"daily/data-structure/RollbackLazySegmentTree.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T,class Action,class Op,class Map,class Compose>\nclass\
    \ RollbackLazySegmentTree {\n    using S=std::size_t;\n    using Tag=std::optional<Action>;\n\
    \    struct Node {T value;Tag pending;};\n    struct Change {S p;Node old;};\n\
    \    S n_,base_;\n    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Map map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<Node>\
    \ tree_;\n    std::vector<Change> log_;\n\n    void check(S l,S r) const {if(l>r||r>n_)throw\
    \ std::out_of_range(\"RollbackLazySegmentTree range\");}\n    Tag join(const Tag&\
    \ newer,const Tag& older) const {\n        return newer&&older ? Tag(compose_(*newer,*older))\
    \ : (newer?newer:older);\n    }\n    void save(S p){log_.push_back({p,tree_[p]});}\n\
    \    void cover(S p,S len,const Action& f) {\n        auto& a=tree_[p];save(p);\n\
    \        a.value=map_(f,a.value,len);\n        if(len>1)a.pending=join(Tag(f),a.pending);\n\
    \    }\n    void push(S p,S left,S right) {\n        if(!tree_[p].pending)return;\n\
    \        const auto f=*tree_[p].pending;\n        cover(p*2,left,f);cover(p*2+1,right,f);\n\
    \        save(p);tree_[p].pending.reset();\n    }\n    void pull(S p){save(p);tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);}\n\
    \    void edit(S p,S l,S r,S a,S b,const Action& f){\n        if(r<=a||b<=l)return;\n\
    \        if(a<=l&&r<=b){cover(p,r-l,f);return;}\n        S m=l+(r-l)/2;push(p,m-l,r-m);\n\
    \        edit(p*2,l,m,a,b,f);edit(p*2+1,m,r,a,b,f);pull(p);\n    }\n    void assign(S\
    \ p,S l,S r,S i,const T& value){\n        if(r-l==1){save(p);tree_[p].value=value;return;}\n\
    \        S m=l+(r-l)/2;push(p,m-l,r-m);\n        if(i<m)assign(p*2,l,m,i,value);\n\
    \        else assign(p*2+1,m,r,i,value);\n        pull(p);\n    }\n    T read(S\
    \ p,S l,S r,S a,S b,const Tag& carry) const {\n        if(r<=a||b<=l)return id_;\n\
    \        const auto& x=tree_[p];\n        if(a<=l&&r<=b)return carry?map_(*carry,x.value,r-l):x.value;\n\
    \        auto tag=join(carry,x.pending);\n        S m=l+(r-l)/2;\n        return\
    \ op_(read(p*2,l,m,a,b,tag),read(p*2+1,m,r,a,b,tag));\n    }\n\npublic:\n    using\
    \ Snapshot=S;\n    RollbackLazySegmentTree(const std::vector<T>& a,T id,Op op,Map\
    \ map,Compose compose)\n        :n_(a.size()),base_(segment_tree_detail::leaves(n_)),id_(std::move(id)),\n\
    \         op_(std::move(op)),map_(std::move(map)),compose_(std::move(compose)),tree_(2*base_,Node{id_,std::nullopt}){\n\
    \        for(S i=0;i<n_;++i)tree_[base_+i].value=a[i];\n        for(S p=base_;--p;)tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);\n\
    \    }\n    S size() const{return n_;}\n    Snapshot snapshot() const{return log_.size();}\n\
    \    void rollback(Snapshot s){\n        if(s>log_.size())throw std::out_of_range(\"\
    RollbackLazySegmentTree snapshot\");\n        while(log_.size()>s){\n        \
    \    auto& u=log_.back();tree_[u.p]=std::move(u.old);log_.pop_back();\n      \
    \  }\n    }\n    void discard_history(){std::vector<Change>().swap(log_);}\n \
    \   void apply(S l,S r,const Action& f){check(l,r);if(l<r)edit(1,0,base_,l,r,f);}\n\
    \    void set(S i,const T& value){\n        if(i>=n_)throw std::out_of_range(\"\
    RollbackLazySegmentTree point\");\n        assign(1,0,base_,i,value);\n    }\n\
    \    T fold(S l,S r) const {check(l,r);return l==r?id_:read(1,0,base_,l,r,std::nullopt);}\n\
    \    T all_fold() const {return tree_[1].value;}\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/SparseBitPaint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseBitPaint.hpp.html\n\
    #line 9 \"daily/data-structure/SparseBitPaint.hpp\"\n\nnamespace eez::daily {\n\
    \nclass SparseBitPaint {\n    using U=std::uint64_t;\n    using S=std::size_t;\n\
    \    struct Node { S a=0,b=0; U ones=0; bool flipped=false; };\n    U n_;\n  \
    \  S root_=0;\n    std::vector<Node> nodes_{2};\n    std::vector<S> free_;\n\n\
    \    S reserve(Node node) {\n        if(free_.empty()){nodes_.push_back(node);return\
    \ nodes_.size()-1;}\n        S p=free_.back();free_.pop_back();nodes_[p]=node;return\
    \ p;\n    }\n    void destroy(S p) {\n        if(p<2)return;\n        destroy(nodes_[p].a);destroy(nodes_[p].b);free_.push_back(p);\n\
    \    }\n    S invert(S p,U len) {\n        if(p<2)return 1-p;\n        nodes_[p].ones=len-nodes_[p].ones;\n\
    \        nodes_[p].flipped=!nodes_[p].flipped;\n        return p;\n    }\n   \
    \ U ones(S p,U len) const { return p==0 ? 0 : p==1 ? len : nodes_[p].ones; }\n\
    \    enum class Op { zero, one, flip };\n    S edit(S p,U l,U r,U a,U b,Op op)\
    \ {\n        if(b<=l||r<=a)return p;\n        if(a<=l&&r<=b){\n            if(op==Op::flip)return\
    \ invert(p,r-l);\n            destroy(p);return op==Op::one;\n        }\n    \
    \    const U m=l+(r-l)/2;\n        S x=p<2?p:nodes_[p].a,y=p<2?p:nodes_[p].b;\n\
    \        if(p>=2&&nodes_[p].flipped){x=invert(x,m-l);y=invert(y,r-m);}\n     \
    \   x=edit(x,l,m,a,b,op);y=edit(y,m,r,a,b,op);\n        if(x==y&&x<2){if(p>=2)free_.push_back(p);return\
    \ x;}\n        Node next{x,y,ones(x,m-l)+ones(y,r-m),false};\n        if(p<2)return\
    \ reserve(next);\n        nodes_[p]=next;return p;\n    }\n    U count(S p,U l,U\
    \ r,U a,U b,bool invert_flag) const {\n        if(b<=l||r<=a)return 0;\n     \
    \   if(p<2)return (bool(p)!=invert_flag) ? (b<r?b:r)-(a>l?a:l) : 0;\n        if(a<=l&&r<=b)return\
    \ invert_flag?r-l-nodes_[p].ones:nodes_[p].ones;\n        U m=l+(r-l)/2;bool f=invert_flag!=nodes_[p].flipped;\n\
    \        return count(nodes_[p].a,l,m,a,b,f)+count(nodes_[p].b,m,r,a,b,f);\n \
    \   }\n    U select(S p,U l,U r,U k,bool bit,bool invert_flag) const {\n     \
    \   if(p<2)return l+k;\n        U m=l+(r-l)/2;\n        bool f=invert_flag!=nodes_[p].flipped;\n\
    \        const U left=ones(nodes_[p].a,m-l);\n        const U good=(bit!=f)?left:m-l-left;\n\
    \        if(k<good)return select(nodes_[p].a,l,m,k,bit,f);\n        return select(nodes_[p].b,m,r,k-good,bit,f);\n\
    \    }\n    void check(U l,U r) const { if(l>r||r>n_)throw std::out_of_range(\"\
    SparseBitPaint range\"); }\n\npublic:\n    explicit SparseBitPaint(U n,bool initially=false):n_(n),root_(initially){}\n\
    \    U size() const { return n_; }\n    void assign(U l,U r,bool bit) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,bit?Op::one:Op::zero);}\n\
    \    void flip(U l,U r) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,Op::flip);}\n\
    \    U count(U l,U r,bool bit=true) const {\n        check(l,r);\n        if(l==r)return\
    \ 0;\n        const U x=count(root_,0,n_,l,r,false);\n        return bit?x:r-l-x;\n\
    \    }\n    U rank(U r,bool bit=true) const {return count(0,r,bit);}\n    std::optional<U>\
    \ select(U k,bool bit=true) const {\n        const U all=ones(root_,n_);\n   \
    \     if(k>=(bit?all:n_-all))return std::nullopt;\n        return select(root_,0,n_,k,bit,false);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 7 \"tests/daily_advanced_range_maps.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_advanced_range_maps.cpp\"\n#include\
    \ <map>\n#line 12 \"tests/daily_advanced_range_maps.cpp\"\n#include <set>\n#include\
    \ <string>\n#line 16 \"tests/daily_advanced_range_maps.cpp\"\n#include <random>\n\
    \nusing namespace eez::daily;\nstd::mt19937 g(2249175);\nint rnd(int n){return\
    \ static_cast<int>(g()%static_cast<unsigned>(n));}\n\nvoid test_paint(){\n   \
    \ using U=std::uint64_t;\n    constexpr auto mx=std::numeric_limits<U>::max();\n\
    \    SparseBitPaint huge(mx,true);\n    huge.flip(1,mx-1);\n    assert(huge.rank(mx)==2&&huge.select(1)==mx-1&&huge.select(mx-3,false)==mx-2);\n\
    \    huge.assign(0,mx,false);huge.assign(mx-32,mx,true);\n    assert(huge.rank(mx)==32&&huge.select(31)==mx-1&&!huge.select(32));\n\
    \    huge.flip(mx-31,mx-29);\n    assert(huge.count(mx-32,mx)==30&&huge.select(0,false)==0);\n\
    \    for(int it=0;it<550;++it){\n        int n=rnd(220);bool init=rnd(2);\n  \
    \      SparseBitPaint p(n,init);std::vector<bool> a(n,init);\n        for(int\
    \ j=0;j<290;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            int op=rnd(6);\n            if(op<2){p.assign(l,r,op);for(int i=l;i<r;++i)a[i]=op;}\n\
    \            if(op==2){p.flip(l,r);for(int i=l;i<r;++i)a[i]=!a[i];}\n        \
    \    bool bit=rnd(2);\n            assert(p.count(l,r,bit)==static_cast<U>(std::count(a.begin()+l,a.begin()+r,bit)));\n\
    \            U k=static_cast<U>(rnd(n+1));std::optional<U> want;\n           \
    \ for(int i=0;i<n;++i)if(a[i]==bit){if(!k){want=i;break;}--k;}\n            const\
    \ U rank=want?static_cast<U>(std::count(a.begin(),a.begin()+*want,bit)):0;\n \
    \           if(want)assert(p.select(rank,bit)==want);\n            assert(!p.select(static_cast<U>(std::count(a.begin(),a.end(),bit)),bit));\n\
    \        }\n    }\n}\nvoid test_distinct(){\n    for(int run=0;run<620;++run){\n\
    \        int n=rnd(180),mod=1+rnd(50);std::vector<std::string>a(n);\n        for(auto&\
    \ x:a)x=std::to_string(rnd(mod));\n        const PersistentDistinctRange table(a,std::greater<std::string>{});\n\
    \        for(int j=0;j<170;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            std::set<std::string> b(a.begin()+l,a.begin()+r);\n            assert(table.count(l,r)==b.size());\n\
    \        }\n    }\n    const std::vector<bool> b{true,true,false,true};\n    assert(PersistentDistinctRange(b).count(0,4)==2);\n\
    }\nvoid test_dense(){\n    auto op=[](int a,int b){return std::min(a,b);};\n \
    \   for(int run=0;run<370;++run){\n        int h=1+rnd(30),w=1+rnd(24);std::vector\
    \ a(h,std::vector<int>(w));\n        for(auto& row:a)for(auto& v:row)v=rnd(800)-400;\n\
    \        DenseSegmentTree2D t(a,2000,op);\n        for(int j=0;j<230;++j){\n \
    \           int y=rnd(h),x=rnd(w),v=rnd(800)-400;\n            if(rnd(3)==0){a[y][x]=v;t.set(y,x,v);}\n\
    \            assert(t.get(y,x)==a[y][x]);\n            int y0=rnd(h+1),y1=rnd(h+1),x0=rnd(w+1),x1=rnd(w+1);\n\
    \            if(y0>y1)std::swap(y0,y1);\n            if(x0>x1)std::swap(x0,x1);\n\
    \            int want=2000;\n            for(int i=y0;i<y1;++i)for(int j=x0;j<x1;++j)want=std::min(want,a[i][j]);\n\
    \            assert(t.fold(y0,x0,y1,x1)==want);\n        }\n    }\n    const DenseSegmentTree2D\
    \ t(6,0,1000,op);\n    assert(t.fold(0,0,6,0)==1000);\n}\nvoid test_map(){\n \
    \   auto op=[](const std::string& a,const std::string& b){return a+b;};\n    for(int\
    \ it=0;it<300;++it){\n        auto less=[it](int a,int b){return it%2?a>b:a<b;};\n\
    \        OrderedFoldMap<int,std::string,decltype(op),decltype(less)> t(\"\",op,less,g());\n\
    \        std::map<int,std::string,decltype(less)> m(less);\n        for(int j=0;j<600;++j){\n\
    \            int p=rnd(170)-85;\n            if(rnd(4)==0){assert(t.erase(p)==bool(m.erase(p)));}\n\
    \            else{auto v=std::to_string(rnd(80))+\":\";m[p]=v;t.set(p,v);}\n \
    \           int lo=rnd(175)-85,hi=rnd(175)-85;\n            if(less(hi,lo))std::swap(lo,hi);\n\
    \            std::string want;\n            for(auto a=m.lower_bound(lo),b=m.lower_bound(hi);a!=b;++a)want+=a->second;\n\
    \            assert(t.range_fold(lo,hi)==want);\n            assert(t.order_of_key(p)==static_cast<std::size_t>(std::distance(m.begin(),m.lower_bound(p))));\n\
    \            assert(t.size()==m.size());\n            if(m.contains(p))assert(t.find(p)&&*t.find(p)==m.at(p));\n\
    \            else assert(!t.find(p));\n            auto k=static_cast<std::size_t>(rnd(static_cast<int>(m.size()+1)));\n\
    \            auto entry=t.kth(k);\n            if(k<m.size()) {\n            \
    \    auto it=std::next(m.begin(),k);assert(entry&&entry->first==it->first&&entry->second==it->second);\n\
    \            }else assert(!entry);\n        }\n    }\n}\nvoid test_rollback(){\n\
    \    using A=std::pair<long long,long long>;constexpr long long mod=101;\n   \
    \ auto op=[](long long a,long long b){return(a+b)%mod;};\n    auto map=[](A f,long\
    \ long a,std::size_t len){return(f.first*a+f.second*static_cast<long long>(len))%mod;};\n\
    \    auto compose=[](A newer,A older){return A{newer.first*older.first%mod,(newer.first*older.second+newer.second)%mod};};\n\
    \    for(int it=0;it<410;++it){\n        int n=rnd(110);std::vector<long long>a(n);\n\
    \        for(auto& x:a)x=rnd(101);\n        RollbackLazySegmentTree<long long,A,decltype(op),decltype(map),decltype(compose)>\
    \ t(a,0,op,map,compose);\n        std::vector<std::pair<std::size_t,std::vector<long\
    \ long>>> snaps{{t.snapshot(),a}};\n        for(int j=0;j<350;++j){\n        \
    \    int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            int kind=rnd(8);\n\
    \            if(kind<3){\n                A f{rnd(101),rnd(101)};t.apply(l,r,f);\n\
    \                for(int i=l;i<r;++i)a[i]=map(f,a[i],1);\n            }\n    \
    \        if(kind==3&&n){int p=rnd(n),v=rnd(101);a[p]=v;t.set(p,v);}\n        \
    \    if(kind==4)snaps.emplace_back(t.snapshot(),a);\n            if(kind==5){\n\
    \                auto i=static_cast<std::size_t>(rnd(static_cast<int>(snaps.size())));\n\
    \                t.rollback(snaps[i].first);a=snaps[i].second;snaps.resize(i+1);\n\
    \            }\n            if(kind==6){t.discard_history();snaps={{0,a}};}\n\
    \            auto before=t.snapshot();\n            assert(t.fold(l,r)==std::accumulate(a.begin()+l,a.begin()+r,0LL,op));\n\
    \            assert(t.all_fold()==std::accumulate(a.begin(),a.end(),0LL,op));\n\
    \            assert(t.snapshot()==before);\n        }\n    }\n}\nint main(){test_paint();test_distinct();test_dense();test_map();test_rollback();}\n"
  code: "#include \"../daily/data-structure/DenseSegmentTree2D.hpp\"\n#include \"\
    ../daily/data-structure/OrderedFoldMap.hpp\"\n#include \"../daily/data-structure/PersistentDistinctRange.hpp\"\
    \n#include \"../daily/data-structure/RollbackLazySegmentTree.hpp\"\n#include \"\
    ../daily/data-structure/SparseBitPaint.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <set>\n#include <string>\n#include <utility>\n#include <vector>\n#include <random>\n\
    \nusing namespace eez::daily;\nstd::mt19937 g(2249175);\nint rnd(int n){return\
    \ static_cast<int>(g()%static_cast<unsigned>(n));}\n\nvoid test_paint(){\n   \
    \ using U=std::uint64_t;\n    constexpr auto mx=std::numeric_limits<U>::max();\n\
    \    SparseBitPaint huge(mx,true);\n    huge.flip(1,mx-1);\n    assert(huge.rank(mx)==2&&huge.select(1)==mx-1&&huge.select(mx-3,false)==mx-2);\n\
    \    huge.assign(0,mx,false);huge.assign(mx-32,mx,true);\n    assert(huge.rank(mx)==32&&huge.select(31)==mx-1&&!huge.select(32));\n\
    \    huge.flip(mx-31,mx-29);\n    assert(huge.count(mx-32,mx)==30&&huge.select(0,false)==0);\n\
    \    for(int it=0;it<550;++it){\n        int n=rnd(220);bool init=rnd(2);\n  \
    \      SparseBitPaint p(n,init);std::vector<bool> a(n,init);\n        for(int\
    \ j=0;j<290;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            int op=rnd(6);\n            if(op<2){p.assign(l,r,op);for(int i=l;i<r;++i)a[i]=op;}\n\
    \            if(op==2){p.flip(l,r);for(int i=l;i<r;++i)a[i]=!a[i];}\n        \
    \    bool bit=rnd(2);\n            assert(p.count(l,r,bit)==static_cast<U>(std::count(a.begin()+l,a.begin()+r,bit)));\n\
    \            U k=static_cast<U>(rnd(n+1));std::optional<U> want;\n           \
    \ for(int i=0;i<n;++i)if(a[i]==bit){if(!k){want=i;break;}--k;}\n            const\
    \ U rank=want?static_cast<U>(std::count(a.begin(),a.begin()+*want,bit)):0;\n \
    \           if(want)assert(p.select(rank,bit)==want);\n            assert(!p.select(static_cast<U>(std::count(a.begin(),a.end(),bit)),bit));\n\
    \        }\n    }\n}\nvoid test_distinct(){\n    for(int run=0;run<620;++run){\n\
    \        int n=rnd(180),mod=1+rnd(50);std::vector<std::string>a(n);\n        for(auto&\
    \ x:a)x=std::to_string(rnd(mod));\n        const PersistentDistinctRange table(a,std::greater<std::string>{});\n\
    \        for(int j=0;j<170;++j){\n            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n\
    \            std::set<std::string> b(a.begin()+l,a.begin()+r);\n            assert(table.count(l,r)==b.size());\n\
    \        }\n    }\n    const std::vector<bool> b{true,true,false,true};\n    assert(PersistentDistinctRange(b).count(0,4)==2);\n\
    }\nvoid test_dense(){\n    auto op=[](int a,int b){return std::min(a,b);};\n \
    \   for(int run=0;run<370;++run){\n        int h=1+rnd(30),w=1+rnd(24);std::vector\
    \ a(h,std::vector<int>(w));\n        for(auto& row:a)for(auto& v:row)v=rnd(800)-400;\n\
    \        DenseSegmentTree2D t(a,2000,op);\n        for(int j=0;j<230;++j){\n \
    \           int y=rnd(h),x=rnd(w),v=rnd(800)-400;\n            if(rnd(3)==0){a[y][x]=v;t.set(y,x,v);}\n\
    \            assert(t.get(y,x)==a[y][x]);\n            int y0=rnd(h+1),y1=rnd(h+1),x0=rnd(w+1),x1=rnd(w+1);\n\
    \            if(y0>y1)std::swap(y0,y1);\n            if(x0>x1)std::swap(x0,x1);\n\
    \            int want=2000;\n            for(int i=y0;i<y1;++i)for(int j=x0;j<x1;++j)want=std::min(want,a[i][j]);\n\
    \            assert(t.fold(y0,x0,y1,x1)==want);\n        }\n    }\n    const DenseSegmentTree2D\
    \ t(6,0,1000,op);\n    assert(t.fold(0,0,6,0)==1000);\n}\nvoid test_map(){\n \
    \   auto op=[](const std::string& a,const std::string& b){return a+b;};\n    for(int\
    \ it=0;it<300;++it){\n        auto less=[it](int a,int b){return it%2?a>b:a<b;};\n\
    \        OrderedFoldMap<int,std::string,decltype(op),decltype(less)> t(\"\",op,less,g());\n\
    \        std::map<int,std::string,decltype(less)> m(less);\n        for(int j=0;j<600;++j){\n\
    \            int p=rnd(170)-85;\n            if(rnd(4)==0){assert(t.erase(p)==bool(m.erase(p)));}\n\
    \            else{auto v=std::to_string(rnd(80))+\":\";m[p]=v;t.set(p,v);}\n \
    \           int lo=rnd(175)-85,hi=rnd(175)-85;\n            if(less(hi,lo))std::swap(lo,hi);\n\
    \            std::string want;\n            for(auto a=m.lower_bound(lo),b=m.lower_bound(hi);a!=b;++a)want+=a->second;\n\
    \            assert(t.range_fold(lo,hi)==want);\n            assert(t.order_of_key(p)==static_cast<std::size_t>(std::distance(m.begin(),m.lower_bound(p))));\n\
    \            assert(t.size()==m.size());\n            if(m.contains(p))assert(t.find(p)&&*t.find(p)==m.at(p));\n\
    \            else assert(!t.find(p));\n            auto k=static_cast<std::size_t>(rnd(static_cast<int>(m.size()+1)));\n\
    \            auto entry=t.kth(k);\n            if(k<m.size()) {\n            \
    \    auto it=std::next(m.begin(),k);assert(entry&&entry->first==it->first&&entry->second==it->second);\n\
    \            }else assert(!entry);\n        }\n    }\n}\nvoid test_rollback(){\n\
    \    using A=std::pair<long long,long long>;constexpr long long mod=101;\n   \
    \ auto op=[](long long a,long long b){return(a+b)%mod;};\n    auto map=[](A f,long\
    \ long a,std::size_t len){return(f.first*a+f.second*static_cast<long long>(len))%mod;};\n\
    \    auto compose=[](A newer,A older){return A{newer.first*older.first%mod,(newer.first*older.second+newer.second)%mod};};\n\
    \    for(int it=0;it<410;++it){\n        int n=rnd(110);std::vector<long long>a(n);\n\
    \        for(auto& x:a)x=rnd(101);\n        RollbackLazySegmentTree<long long,A,decltype(op),decltype(map),decltype(compose)>\
    \ t(a,0,op,map,compose);\n        std::vector<std::pair<std::size_t,std::vector<long\
    \ long>>> snaps{{t.snapshot(),a}};\n        for(int j=0;j<350;++j){\n        \
    \    int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);\n            int kind=rnd(8);\n\
    \            if(kind<3){\n                A f{rnd(101),rnd(101)};t.apply(l,r,f);\n\
    \                for(int i=l;i<r;++i)a[i]=map(f,a[i],1);\n            }\n    \
    \        if(kind==3&&n){int p=rnd(n),v=rnd(101);a[p]=v;t.set(p,v);}\n        \
    \    if(kind==4)snaps.emplace_back(t.snapshot(),a);\n            if(kind==5){\n\
    \                auto i=static_cast<std::size_t>(rnd(static_cast<int>(snaps.size())));\n\
    \                t.rollback(snaps[i].first);a=snaps[i].second;snaps.resize(i+1);\n\
    \            }\n            if(kind==6){t.discard_history();snaps={{0,a}};}\n\
    \            auto before=t.snapshot();\n            assert(t.fold(l,r)==std::accumulate(a.begin()+l,a.begin()+r,0LL,op));\n\
    \            assert(t.all_fold()==std::accumulate(a.begin(),a.end(),0LL,op));\n\
    \            assert(t.snapshot()==before);\n        }\n    }\n}\nint main(){test_paint();test_distinct();test_dense();test_map();test_rollback();}\n"
  dependsOn:
  - daily/data-structure/DenseSegmentTree2D.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/data-structure/OrderedFoldMap.hpp
  - daily/data-structure/PersistentDistinctRange.hpp
  - daily/data-structure/RollbackLazySegmentTree.hpp
  - daily/data-structure/SparseBitPaint.hpp
  isVerificationFile: false
  path: tests/daily_advanced_range_maps.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_advanced_range_maps.cpp
layout: document
redirect_from:
- /library/tests/daily_advanced_range_maps.cpp
- /library/tests/daily_advanced_range_maps.cpp.html
title: tests/daily_advanced_range_maps.cpp
---
