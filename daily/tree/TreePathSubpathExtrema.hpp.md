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
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_path_subpath_extrema.cpp
    title: tests/daily_tree_path_subpath_extrema.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathSubpathExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathSubpathExtrema.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathSubpathExtrema.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathSubpathExtrema.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r; bool\
    \ reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/tree/TreePathSubpathExtrema.hpp\"\
    \n#include <algorithm>\n#line 11 \"daily/tree/TreePathSubpathExtrema.hpp\"\n#include\
    \ <tuple>\n#line 14 \"daily/tree/TreePathSubpathExtrema.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct SubpathExtremum { long long sum; int first,last; };\nstruct TreePathSubpathResult\
    \ { long long total; SubpathExtremum minimum,maximum; };\n\nclass TreePathSubpathExtrema\
    \ {\n    using I = long long;\n    struct Interval { I sum; int l,r; }; // half-open\
    \ offsets\n    struct Tri { Interval prefix,suffix,inside; };\n    struct Summary\
    \ { int len = 0; I sum = 0; Tri lo{},hi{}; };\n    struct Action { std::optional<I>\
    \ assignment; bool negate = false; };\n\n    static Interval shifted(Interval\
    \ x,int n) { return {x.sum,x.l+n,x.r+n}; }\n    static Interval choose(Interval\
    \ a,Interval b,bool max) {\n        if (a.sum != b.sum) return ((a.sum > b.sum)\
    \ == max) ? a : b;\n        const auto ka = std::pair{a.r-a.l,a.l}, kb = std::pair{b.r-b.l,b.l};\n\
    \        return ka <= kb ? a : b;\n    }\n    static Tri merge_tri(const Summary&\
    \ a,const Summary& b,Tri x,Tri y,bool max) {\n        return {\n            choose(x.prefix,{a.sum+y.prefix.sum,0,a.len+y.prefix.r},max),\n\
    \            choose(shifted(y.suffix,a.len),{x.suffix.sum+b.sum,x.suffix.l,a.len+b.len},max),\n\
    \            choose(choose(x.inside,shifted(y.inside,a.len),max),\n          \
    \         {x.suffix.sum+y.prefix.sum,x.suffix.l,a.len+y.prefix.r},max)\n     \
    \   };\n    }\n    struct Op {\n        Summary operator()(const Summary& a,const\
    \ Summary& b) const {\n            if (!a.len) return b;\n            if (!b.len)\
    \ return a;\n            return {a.len+b.len,a.sum+b.sum,merge_tri(a,b,a.lo,b.lo,false),merge_tri(a,b,a.hi,b.hi,true)};\n\
    \        }\n    };\n    static Summary constant(int n,I w) {\n        if (!n)\
    \ return {};\n        const Interval whole{n*w,0,n}, front{w,0,1}, back{w,n-1,n};\n\
    \        const Tri one{front,back,front}, all{whole,whole,whole};\n        return\
    \ {n,n*w,w < 0 ? all : one,w > 0 ? all : one};\n    }\n    static Tri negative(Tri\
    \ x) {\n        x.prefix.sum = -x.prefix.sum; x.suffix.sum = -x.suffix.sum; x.inside.sum\
    \ = -x.inside.sum;\n        return x;\n    }\n    static Interval reverse_interval(Interval\
    \ x,int len) { return {x.sum,len-x.r,len-x.l}; }\n    static Tri reverse_tri(Tri\
    \ x,int len) {\n        return {reverse_interval(x.suffix,len),reverse_interval(x.prefix,len),reverse_interval(x.inside,len)};\n\
    \    }\n    struct Mapping {\n        Summary operator()(const Action& a,Summary\
    \ x) const {\n            if (a.assignment) return constant(x.len,*a.assignment);\n\
    \            if (a.negate) return {x.len,-x.sum,negative(x.hi),negative(x.lo)};\n\
    \            return x;\n        }\n    };\n    struct Compose {\n        Action\
    \ operator()(Action newer,Action older) const {\n            if (newer.assignment)\
    \ return newer;\n            if (!newer.negate) return older;\n            if\
    \ (older.assignment) *older.assignment = -*older.assignment;\n            else\
    \ older.negate = !older.negate;\n            return older;\n        }\n    };\n\
    \n    HeavyLightDecomposition tree;\n    I bound;\n    LazySegmentTree<Summary,Action,Op,Mapping,Compose>\
    \ data;\n\n    static int checked(std::size_t n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"tree subpath size\");\n        return static_cast<int>(n);\n\
    \    }\n    void check_weight(I x) const {\n        if (x < -bound || x > bound)\
    \ throw std::overflow_error(\"tree subpath value outside safe bound\");\n    }\n\
    \    std::vector<Summary> initial(std::span<const I> values) const {\n       \
    \ std::vector<Summary> ordered(values.size());\n        for (int v = 0; v < tree.size();\
    \ ++v) {\n            check_weight(values[v]);\n            ordered[tree.position(v)]\
    \ = constant(1,values[v]);\n        }\n        return ordered;\n    }\n    void\
    \ edit(int u,int v,const Action& a) {\n        tree.for_each_path(u,v,[&](auto\
    \ s) { data.apply(s.l,s.r,a); });\n    }\n\npublic:\n    TreePathSubpathExtrema(std::span<const\
    \ I> values,std::span<const std::pair<int,int>> edges,int root = 0)\n        :\
    \ tree(checked(values.size()),edges,root), bound(std::numeric_limits<I>::max()/std::max(1,tree.size())),\n\
    \          data(initial(values),Summary{},Op{},Mapping{},Compose{}) {}\n    I\
    \ value_bound() const { return bound; }\n    void assign(int u,int v,I value)\
    \ { check_weight(value); edit(u,v,{value,false}); }\n    void negate(int u,int\
    \ v) { edit(u,v,{std::nullopt,true}); }\n    TreePathSubpathResult query(int u,int\
    \ v) {\n        Summary state;\n        tree.for_each_path(u,v,[&](auto s) {\n\
    \            auto piece = data.fold(s.l,s.r);\n            if (s.reversed) {\n\
    \                piece.lo = reverse_tri(piece.lo,piece.len);\n               \
    \ piece.hi = reverse_tri(piece.hi,piece.len);\n            }\n            state\
    \ = Op{}(state,piece);\n        });\n        auto hit = [&](Interval x) {\n  \
    \          return SubpathExtremum{x.sum,tree.kth_on_path(u,v,x.l),tree.kth_on_path(u,v,x.r-1)};\n\
    \        };\n        return {state.sum,hit(state.lo.inside),hit(state.hi.inside)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathSubpathExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathSubpathExtrema.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include \"../data-structure/LazySegmentTree.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct SubpathExtremum { long long\
    \ sum; int first,last; };\nstruct TreePathSubpathResult { long long total; SubpathExtremum\
    \ minimum,maximum; };\n\nclass TreePathSubpathExtrema {\n    using I = long long;\n\
    \    struct Interval { I sum; int l,r; }; // half-open offsets\n    struct Tri\
    \ { Interval prefix,suffix,inside; };\n    struct Summary { int len = 0; I sum\
    \ = 0; Tri lo{},hi{}; };\n    struct Action { std::optional<I> assignment; bool\
    \ negate = false; };\n\n    static Interval shifted(Interval x,int n) { return\
    \ {x.sum,x.l+n,x.r+n}; }\n    static Interval choose(Interval a,Interval b,bool\
    \ max) {\n        if (a.sum != b.sum) return ((a.sum > b.sum) == max) ? a : b;\n\
    \        const auto ka = std::pair{a.r-a.l,a.l}, kb = std::pair{b.r-b.l,b.l};\n\
    \        return ka <= kb ? a : b;\n    }\n    static Tri merge_tri(const Summary&\
    \ a,const Summary& b,Tri x,Tri y,bool max) {\n        return {\n            choose(x.prefix,{a.sum+y.prefix.sum,0,a.len+y.prefix.r},max),\n\
    \            choose(shifted(y.suffix,a.len),{x.suffix.sum+b.sum,x.suffix.l,a.len+b.len},max),\n\
    \            choose(choose(x.inside,shifted(y.inside,a.len),max),\n          \
    \         {x.suffix.sum+y.prefix.sum,x.suffix.l,a.len+y.prefix.r},max)\n     \
    \   };\n    }\n    struct Op {\n        Summary operator()(const Summary& a,const\
    \ Summary& b) const {\n            if (!a.len) return b;\n            if (!b.len)\
    \ return a;\n            return {a.len+b.len,a.sum+b.sum,merge_tri(a,b,a.lo,b.lo,false),merge_tri(a,b,a.hi,b.hi,true)};\n\
    \        }\n    };\n    static Summary constant(int n,I w) {\n        if (!n)\
    \ return {};\n        const Interval whole{n*w,0,n}, front{w,0,1}, back{w,n-1,n};\n\
    \        const Tri one{front,back,front}, all{whole,whole,whole};\n        return\
    \ {n,n*w,w < 0 ? all : one,w > 0 ? all : one};\n    }\n    static Tri negative(Tri\
    \ x) {\n        x.prefix.sum = -x.prefix.sum; x.suffix.sum = -x.suffix.sum; x.inside.sum\
    \ = -x.inside.sum;\n        return x;\n    }\n    static Interval reverse_interval(Interval\
    \ x,int len) { return {x.sum,len-x.r,len-x.l}; }\n    static Tri reverse_tri(Tri\
    \ x,int len) {\n        return {reverse_interval(x.suffix,len),reverse_interval(x.prefix,len),reverse_interval(x.inside,len)};\n\
    \    }\n    struct Mapping {\n        Summary operator()(const Action& a,Summary\
    \ x) const {\n            if (a.assignment) return constant(x.len,*a.assignment);\n\
    \            if (a.negate) return {x.len,-x.sum,negative(x.hi),negative(x.lo)};\n\
    \            return x;\n        }\n    };\n    struct Compose {\n        Action\
    \ operator()(Action newer,Action older) const {\n            if (newer.assignment)\
    \ return newer;\n            if (!newer.negate) return older;\n            if\
    \ (older.assignment) *older.assignment = -*older.assignment;\n            else\
    \ older.negate = !older.negate;\n            return older;\n        }\n    };\n\
    \n    HeavyLightDecomposition tree;\n    I bound;\n    LazySegmentTree<Summary,Action,Op,Mapping,Compose>\
    \ data;\n\n    static int checked(std::size_t n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"tree subpath size\");\n        return static_cast<int>(n);\n\
    \    }\n    void check_weight(I x) const {\n        if (x < -bound || x > bound)\
    \ throw std::overflow_error(\"tree subpath value outside safe bound\");\n    }\n\
    \    std::vector<Summary> initial(std::span<const I> values) const {\n       \
    \ std::vector<Summary> ordered(values.size());\n        for (int v = 0; v < tree.size();\
    \ ++v) {\n            check_weight(values[v]);\n            ordered[tree.position(v)]\
    \ = constant(1,values[v]);\n        }\n        return ordered;\n    }\n    void\
    \ edit(int u,int v,const Action& a) {\n        tree.for_each_path(u,v,[&](auto\
    \ s) { data.apply(s.l,s.r,a); });\n    }\n\npublic:\n    TreePathSubpathExtrema(std::span<const\
    \ I> values,std::span<const std::pair<int,int>> edges,int root = 0)\n        :\
    \ tree(checked(values.size()),edges,root), bound(std::numeric_limits<I>::max()/std::max(1,tree.size())),\n\
    \          data(initial(values),Summary{},Op{},Mapping{},Compose{}) {}\n    I\
    \ value_bound() const { return bound; }\n    void assign(int u,int v,I value)\
    \ { check_weight(value); edit(u,v,{value,false}); }\n    void negate(int u,int\
    \ v) { edit(u,v,{std::nullopt,true}); }\n    TreePathSubpathResult query(int u,int\
    \ v) {\n        Summary state;\n        tree.for_each_path(u,v,[&](auto s) {\n\
    \            auto piece = data.fold(s.l,s.r);\n            if (s.reversed) {\n\
    \                piece.lo = reverse_tri(piece.lo,piece.len);\n               \
    \ piece.hi = reverse_tri(piece.hi,piece.len);\n            }\n            state\
    \ = Op{}(state,piece);\n        });\n        auto hit = [&](Interval x) {\n  \
    \          return SubpathExtremum{x.sum,tree.kth_on_path(u,v,x.l),tree.kth_on_path(u,v,x.r-1)};\n\
    \        };\n        return {state.sum,hit(state.lo.inside),hit(state.hi.inside)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/tree/TreePathSubpathExtrema.hpp
  requiredBy:
  - tests/daily_tree_path_subpath_extrema.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreePathSubpathExtrema.hpp
layout: document
title: "\u30D1\u30B9\u66F4\u65B0\u306B\u5BFE\u5FDC\u3059\u308B\u6728\u306E\u6700\u5927\
  \u30FB\u6700\u5C0F\u90E8\u5206\u30D1\u30B9\u548C (TreePathSubpathExtrema)"
---

頂点に値を持つ木が与えられる。パス上の値を一括代入または符号反転しながら、指定パスに含まれる空でない連続部分パスの和の最大値・最小値を求める。

## 問題例

経路上の得点を区間ごとに更新し、指定された始点から終点までの中で、途中の連続区間だけを選んだときの最大・最小得点と区間の両端を求める。

## API

- `TreePathSubpathExtrema(values,edges,root=0)`: 各頂点の値を持つ無向木を構築する。
- `assign(u,v,value)` は両端を含むパス全体に同じ値を代入。`negate(u,v)` はパス全体を符号反転する。
- `query(u,v)`: パス全体の `total` と、空でない部分パスの `minimum,maximum`。それぞれ `sum,first,last` を持ち、端点は `u` から `v` へたどる順。複数の最適区間から一つを返す。
- 各値の絶対値は `value_bound() == LLONG_MAX / max(1,N)` 以下。代入ではこの範囲を検査する。空の木は構築できるがパスクエリは不可。

## 計算量

構築 $O(N)$、更新・取得 $O(\log^2 N)$、領域 $O(N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数です。 C++20、AVX2 不要です。

heavy-light 分解でパスを順序付きの区間に分ける。セグメント木に最大・最小の接頭区間、接尾区間、内部区間を持たせ、逆向きに読む区間は端点を反転して結合する。

```cpp
#include "daily/tree/TreePathSubpathExtrema.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{-3,5,-1,4};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        TreePathSubpathExtrema x(values,edges);
        assert(x.query(3,0).maximum.sum==8);
        x.assign(1,2,-4);
        assert(x.query(0,3).minimum.sum==-11);
        x.negate(0,2);
        assert(x.query(0,3).maximum.sum==15);
}
```
