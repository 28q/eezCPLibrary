---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PotentialUnionFind.hpp
    title: "\u91CD\u307F\u4ED8\u304D Union-Find\uFF08\u5DEE\u30FB\u76F8\u5BFE\u95A2\
      \u4FC2\u3068\u77DB\u76FE\u5224\u5B9A\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/edge_range_connectivity.cpp
    title: benchmarks/edge_range_connectivity.cpp
  - icon: ':warning:'
    path: tests/fast_edge_range_connectivity.cpp
    title: tests/fast_edge_range_connectivity.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/EdgeRangeConnectivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeRangeConnectivity.hpp
  bundledCode: "#line 2 \"fast/graph/EdgeRangeConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeRangeConnectivity.hpp.html\n\
    #line 2 \"daily/data-structure/PotentialUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// An accepted\
    \ constraint impose(u,v,x) means A_u = A_v * x.\ntemplate<class T, class Op, class\
    \ Inv, class Eq = std::equal_to<T>>\nclass PotentialUnionFind {\n    std::vector<int>\
    \ parent_;\n    std::vector<T> link_; // inverse(A_parent[v]) * A_v\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Inv inv_;\n    [[no_unique_address]] Eq eq_;\n\
    \    int components_;\n\n    static std::size_t checked(int n) {\n        if (n\
    \ < 0) throw std::invalid_argument(\"negative potential DSU size\");\n       \
    \ return std::size_t(n);\n    }\n\npublic:\n    PotentialUnionFind(int n, T identity,\
    \ Op op, Inv inverse, Eq equal = {})\n        : parent_(checked(n), -1), link_(parent_.size(),\
    \ identity),\n          op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)),\
    \ components_(n) {}\n\n    int leader(int v) {\n        const int p = parent_.at(v);\n\
    \        if (p < 0) return v;\n        const int root = leader(p);\n        link_[v]\
    \ = op_(link_[p], link_[v]);\n        return parent_[v] = root;\n    }\n    bool\
    \ same(int u, int v) { return leader(u) == leader(v); }\n    int size(int v) {\
    \ return -parent_[leader(v)]; }\n    int component_count() const noexcept { return\
    \ components_; }\n\n    std::optional<T> relation(int u, int v) {\n        if\
    \ (!same(u, v)) return std::nullopt;\n        return op_(inv_(link_[v]), link_[u]);\n\
    \    }\n\n    // Return false and do not retain the new constraint if it contradicts\
    \ the old ones.\n    bool impose(int u, int v, const T& x) {\n        int ru =\
    \ leader(u), rv = leader(v);\n        if (ru == rv) return eq_(link_[u], op_(link_[v],\
    \ x));\n        T shift = op_(op_(link_[v], x), inv_(link_[u]));\n        if (parent_[rv]\
    \ > parent_[ru]) {\n            std::swap(ru, rv);\n            shift = inv_(shift);\n\
    \        }\n        parent_[rv] += parent_[ru];\n        parent_[ru] = rv;\n \
    \       link_[ru] = std::move(shift);\n        --components_;\n        return\
    \ true;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/StaticBitVector.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#line 7 \"daily/data-structure/StaticBitVector.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/data-structure/StaticBitVector.hpp\"\n\n\
    namespace eez::daily {\n\nclass StaticBitVector {\n    std::size_t n_;\n    std::vector<std::uint64_t>\
    \ words_;\n    std::vector<std::size_t> prefix_;\n\n    static std::uint64_t mask(std::size_t\
    \ n) {\n        return n == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) -\
    \ 1;\n    }\n\npublic:\n    explicit StaticBitVector(const std::vector<bool>&\
    \ bits)\n        : n_(bits.size()), words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size()\
    \ + 1) {\n        for (std::size_t i = 0; i < n_; ++i)\n            if (bits[i])\
    \ words_[i / 64] |= std::uint64_t(1) << (i % 64);\n        for (std::size_t i\
    \ = 0; i < words_.size(); ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 5 \"daily/data-structure/UnionFind.hpp\"\n#include <limits>\n#line 9 \"\
    daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 13 \"fast/graph/EdgeRangeConnectivity.hpp\"\
    \n#include <numeric>\n#line 15 \"fast/graph/EdgeRangeConnectivity.hpp\"\n#include\
    \ <span>\n#line 17 \"fast/graph/EdgeRangeConnectivity.hpp\"\n#include <type_traits>\n\
    #line 20 \"fast/graph/EdgeRangeConnectivity.hpp\"\n\nnamespace eez::fast {\n\n\
    struct EdgeRangeEdge { int u,v; };\nstruct EdgeRangeParityEdge { int u,v; bool\
    \ parity=true; };\nstruct EdgeRangeEndpointQuery { std::size_t l,r; int u,v; };\n\
    \nstruct EdgeRangeConnectivityStats {\n    int components,forest_edges;\n    std::size_t\
    \ cycle_rank;\n    bool acyclic() const { return cycle_rank==0; }\n    friend\
    \ bool operator==(const EdgeRangeConnectivityStats&,const EdgeRangeConnectivityStats&)=default;\n\
    };\nstruct EdgeRangeParityStats {\n    EdgeRangeConnectivityStats graph;\n   \
    \ int inconsistent_components;\n    bool consistent() const { return inconsistent_components==0;\
    \ }\n    friend bool operator==(const EdgeRangeParityStats&,const EdgeRangeParityStats&)=default;\n\
    };\nenum class EdgeRangeParityRelation { disconnected, same, opposite, inconsistent\
    \ };\n\nnamespace edge_range_detail {\n\ninline constexpr int max_index=std::numeric_limits<std::int32_t>::max();\n\
    \ninline void check_vertex(int n,int v) {\n    if (v<0 || v>=n) throw std::out_of_range(\"\
    edge-range vertex\");\n}\ninline void check_range(std::size_t m,std::size_t l,std::size_t\
    \ r) {\n    if (l>r || r>m) throw std::out_of_range(\"edge-range interval\");\n\
    }\ninline int edge_slots(int n,std::size_t m) {\n    if (n<0) throw std::invalid_argument(\"\
    negative edge-range vertex count\");\n    if (m>static_cast<std::size_t>(max_index))\
    \ throw std::length_error(\"edge-range edge count\");\n    const int slots=std::min(n>0?n-1:0,static_cast<int>(m));\n\
    \    if (slots>max_index-n) throw std::length_error(\"edge-range forest node count\"\
    );\n    return slots;\n}\ntemplate<class Edge>\nvoid validate(int n,std::span<const\
    \ Edge> edges) {\n    (void)edge_slots(n,edges.size());\n    for (const auto&\
    \ [u,v]:edges) {\n        check_vertex(n,u);\n        check_vertex(n,v);\n   \
    \ }\n}\ninline void validate(int n,std::span<const EdgeRangeParityEdge> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative edge-range vertex count\"\
    );\n    if (n>max_index/2 || edges.size()>static_cast<std::size_t>(max_index/2))\n\
    \        throw std::length_error(\"edge-range lifted graph size\");\n    (void)edge_slots(2*n,2*edges.size());\n\
    \    for (const auto& [u,v,p]:edges) {\n        (void)p;\n        check_vertex(n,u);\n\
    \        check_vertex(n,v);\n    }\n}\n\n// Incremental newest-edge forest. Unlike\
    \ two generic cuts and two links,\n// the replacement detaches both neighboring\
    \ trees from the exposed splay.\nclass PrefixForest {\n    using Key=std::uint64_t;\n\
    \    static constexpr Key infinity=std::numeric_limits<Key>::max();\n    struct\
    \ Node {\n        int c[2]{},p=0;\n        bool flipped=false;\n        Key edge=infinity,best=infinity;\n\
    \    };\n    int n_,used_=0;\n    eez::daily::UnionFind prefix_;\n    std::vector<Node>\
    \ node_;\n    std::vector<int> spine_;\n\n    bool auxiliary_root(int x) const\
    \ {\n        const int p=node_[x].p;\n        return !p||(node_[p].c[0]!=x&&node_[p].c[1]!=x);\n\
    \    }\n    void pull(int x) {\n        auto& a=node_[x];\n        a.best=std::min(a.edge,std::min(node_[a.c[0]].best,node_[a.c[1]].best));\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& a=node_[x];\n\
    \        std::swap(a.c[0],a.c[1]);\n        a.flipped=!a.flipped;\n    }\n   \
    \ void rotate(int x) {\n        const int p=node_[x].p,g=node_[p].p;\n       \
    \ const int d=node_[p].c[1]==x;\n        const int move=node_[x].c[d^1];\n   \
    \     if (!auxiliary_root(p)) node_[g].c[node_[g].c[1]==p]=x;\n        node_[x].p=g;\n\
    \        node_[p].p=x;node_[x].c[d^1]=p;\n        node_[p].c[d]=move;\n      \
    \  if (move) node_[move].p=p;\n        pull(p);pull(x);\n    }\n    void splay(int\
    \ x) {\n        spine_.clear();\n        spine_.push_back(x);\n        for (int\
    \ u=x;!auxiliary_root(u);) {u=node_[u].p;spine_.push_back(u);}\n        for (auto\
    \ it=spine_.rbegin();it!=spine_.rend();++it) {\n            auto& a=node_[*it];\n\
    \            if (a.flipped) {\n                flip(a.c[0]);flip(a.c[1]);a.flipped=false;\n\
    \            }\n        }\n        while (!auxiliary_root(x)) {\n            const\
    \ int p=node_[x].p,g=node_[p].p;\n            if (!auxiliary_root(p))\n      \
    \          rotate((node_[p].c[1]==x)==(node_[g].c[1]==p)?p:x);\n            rotate(x);\n\
    \        }\n    }\n    void access(int x) {\n        int last=0;\n        for\
    \ (int v=x;v;v=node_[v].p) {\n            splay(v);\n            node_[v].c[1]=last;\
    \ // Last already has v as its path parent.\n            pull(v);\n          \
    \  last=v;\n        }\n        splay(x);\n    }\n    void make_root(int x) {access(x);flip(x);}\n\
    \    Key expose_min(int u,int v) {\n        make_root(u);access(v);\n        return\
    \ node_[v].best;\n    }\n\npublic:\n    PrefixForest(int n,std::size_t m)\n  \
    \      : n_(n),prefix_(n),node_(static_cast<std::size_t>(n)+edge_slots(n,m)+1)\
    \ {}\n\n    int insert(int u,int v,int edge_id) {\n        if (u==v) return edge_id;\
    \ // Empty path makes every loop redundant.\n        const bool linked=prefix_.merge(u,v);\n\
    \        ++u;++v;\n        int replaced=-1,slot;\n        if (linked) {\n    \
    \        slot=n_+1+used_++;\n            make_root(u);\n        } else {\n   \
    \         const auto oldest=expose_min(u,v);\n            replaced=static_cast<int>(oldest>>32);\n\
    \            slot=static_cast<int>(oldest&UINT64_C(0xffffffff));\n           \
    \ splay(slot);\n            auto& s=node_[slot];\n            // The removed edge\
    \ node is internal on the exposed u-v path.\n            // Every virtual branch\
    \ stays attached to its original vertex.\n            assert(s.c[0]&&s.c[1]);\n\
    \            node_[s.c[0]].p=node_[s.c[1]].p=0;\n            s.c[0]=s.c[1]=0;\n\
    \            // u still roots its represented tree. Expose it before linking.\n\
    \            access(u);\n        }\n        auto& s=node_[slot];\n        s.p=v;\n\
    \        s.best=s.edge=(Key(edge_id)<<32)|static_cast<Key>(slot);\n        node_[u].p=slot;\n\
    \        return replaced;\n    }\n\n    bool connected(int u,int v,std::size_t\
    \ l) {\n        if (u==v) return true;\n        if (!prefix_.same(u,v)) return\
    \ false;\n        return (expose_min(u+1,v+1)>>32)>=l;\n    }\n};\n\ntemplate<class\
    \ EdgeAt>\nstd::vector<unsigned> cutoffs(int n,std::size_t m,const EdgeAt& edge)\
    \ {\n    std::vector<unsigned> a(m);\n    if (!m) return a;\n    PrefixForest\
    \ forest(n,m);\n    for (std::size_t i=0;i<m;++i) {\n        const auto [u,v]=edge(i);\n\
    \        a[i]=static_cast<unsigned>(forest.insert(u,v,static_cast<int>(i))+1);\n\
    \    }\n    return a;\n}\ninline EdgeRangeEdge lifted_edge(std::span<const EdgeRangeParityEdge>\
    \ edges,std::size_t i) {\n    const auto [u,v,p]=edges[i/2];\n    const int s=static_cast<int>(i%2);\n\
    \    return {2*u+s,2*v+(s^int(p))};\n}\ninline bool globally_consistent(int n,std::span<const\
    \ EdgeRangeParityEdge> edges) {\n    if (edges.empty()) return true;\n    using\
    \ Bit=unsigned char;\n    const auto inverse=[](Bit bit){return bit;};\n    eez::daily::PotentialUnionFind\
    \ dsu(n,Bit(0),std::bit_xor<Bit>{},inverse);\n    for (const auto [u,v,p]:edges)\
    \ if (!dsu.impose(u,v,Bit(p))) return false;\n    return true;\n}\n\nclass CutoffIndex\
    \ {\n    struct Level { eez::daily::StaticBitVector bits; std::size_t zeros; };\n\
    \    std::vector<unsigned> a_;\n    unsigned maximum_=0;\n    std::vector<Level>\
    \ levels_;\n\npublic:\n    explicit CutoffIndex(std::vector<unsigned> a):a_(std::move(a))\
    \ {\n        if (a_.size()<=16) return;\n        maximum_=*std::max_element(a_.begin(),a_.end());\n\
    \        const auto width=std::bit_width(maximum_);\n        if (width==0) return;\n\
    \        std::vector<unsigned> current=a_,next(a_.size());\n        std::vector<bool>\
    \ flags(a_.size());\n        levels_.reserve(width);\n        for (unsigned bit=width;bit--;)\
    \ {\n            std::size_t zeros=0;\n            for (std::size_t i=0;i<current.size();++i)\
    \ {\n                flags[i]=(current[i]>>bit)&1;\n                zeros+=!flags[i];\n\
    \            }\n            levels_.push_back({eez::daily::StaticBitVector(flags),zeros});\n\
    \            std::size_t l=0,r=zeros;\n            for (std::size_t i=0;i<current.size();++i)\
    \ {\n                next[flags[i]?r++:l++]=current[i];\n            }\n     \
    \       current.swap(next);\n        }\n    }\n    std::size_t size() const {\
    \ return a_.size(); }\n    std::optional<std::size_t> last_redundant_left(std::size_t\
    \ i) const {\n        if (i>=size()) throw std::out_of_range(\"edge-range edge\
    \ index\");\n        if (a_[i]==0) return std::nullopt;\n        return a_[i]-1;\n\
    \    }\n    int rank(std::size_t l,std::size_t r) const {\n        if (r-l<=16)\
    \ {\n            int rank=0;\n            for (auto i=l;i<r;++i) rank+=a_[i]<=l;\n\
    \            return rank;\n        }\n        if (l>=maximum_) return static_cast<int>(r-l);\n\
    \        const auto bound=l+1;\n        std::size_t answer=0,bit=levels_.size();\n\
    \        for (const auto& level:levels_) {\n            const auto a=level.bits.rank(l),b=level.bits.rank(r);\n\
    \            const auto zl=l-a,zr=r-b;\n            if ((bound>>--bit)&1) {\n\
    \                answer+=zr-zl;\n                l=level.zeros+a; r=level.zeros+b;\n\
    \            } else {\n                l=zl; r=zr;\n            }\n        }\n\
    \        return static_cast<int>(answer);\n    }\n};\n\ntemplate<class Edge>\n\
    std::vector<unsigned> original_cutoffs(int n,std::span<const Edge> edges) {\n\
    \    validate(n,edges);\n    return cutoffs(n,edges.size(),[&](std::size_t i)\
    \ {\n        return EdgeRangeEdge{edges[i].u,edges[i].v};\n    });\n}\ninline\
    \ EdgeRangeConnectivityStats stats(int n,const CutoffIndex& index,std::size_t\
    \ l,std::size_t r) {\n    const auto rank=index.rank(l,r);\n    return {n-rank,rank,r-l-static_cast<std::size_t>(rank)};\n\
    }\n\ntemplate<class Answer,class EdgeAt,class Ask>\nstd::vector<Answer> pairs(int\
    \ n,std::size_t edge_count,int stride,const EdgeAt& edge,\n                  \
    \        std::span<const EdgeRangeEndpointQuery> q,const Ask& ask) {\n    for\
    \ (const auto [l,r,u,v]:q) {\n        check_range(edge_count,l,r);\n        check_vertex(n,u);check_vertex(n,v);\n\
    \    }\n    std::vector<Answer> answer(q.size());\n    if (q.empty()) return answer;\n\
    \    std::vector<std::size_t> order(q.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t b){return\
    \ q[a].r<q[b].r;});\n    const auto last=q[order.back()].r*stride;\n    // Empty\
    \ windows need no auxiliary forest (even if all n vertices isolated).\n    if\
    \ (!last) {\n        for (std::size_t i=0;i<q.size();++i) {\n            if constexpr\
    \ (std::is_same_v<Answer,bool>) answer[i]=q[i].u==q[i].v;\n            else answer[i]=q[i].u==q[i].v\n\
    \                ?EdgeRangeParityRelation::same:EdgeRangeParityRelation::disconnected;\n\
    \        }\n        return answer;\n    }\n    PrefixForest forest(stride*n,last);\n\
    \    std::size_t pos=0;\n    for (auto id:order) {\n        const auto [l,r,u,v]=q[id];\n\
    \        for (;pos<r*stride;++pos) {\n            const auto [x,y]=edge(pos);\n\
    \            forest.insert(x,y,static_cast<int>(pos));\n        }\n        answer[id]=ask(forest,u,v,l*stride);\n\
    \    }\n    return answer;\n}\n\n} // namespace edge_range_detail\n\nclass EdgeRangeConnectivityIndex\
    \ {\n    int n_;\n    edge_range_detail::CutoffIndex cutoffs_;\npublic:\n    EdgeRangeConnectivityIndex(int\
    \ n,std::span<const EdgeRangeEdge> edges)\n        : n_(n),cutoffs_(edge_range_detail::original_cutoffs(n,edges))\
    \ {}\n\n    std::size_t size() const { return cutoffs_.size(); }\n    EdgeRangeConnectivityStats\
    \ query(std::size_t l,std::size_t r) const {\n        edge_range_detail::check_range(size(),l,r);\n\
    \        return edge_range_detail::stats(n_,cutoffs_,l,r);\n    }\n    // Largest\
    \ l for which edge i is redundant in [l,i+1); nullopt if none.\n    std::optional<std::size_t>\
    \ last_redundant_left(std::size_t i) const {\n        return cutoffs_.last_redundant_left(i);\n\
    \    }\n};\n\nclass EdgeRangeParityIndex {\n    int n_;\n    edge_range_detail::CutoffIndex\
    \ original_;\n    std::optional<edge_range_detail::CutoffIndex> lifted_;\npublic:\n\
    \    EdgeRangeParityIndex(int n,std::span<const EdgeRangeParityEdge> edges)\n\
    \        : n_(n),original_(edge_range_detail::original_cutoffs(n,edges)) {\n \
    \       if (!edge_range_detail::globally_consistent(n,edges)) {\n            lifted_.emplace(edge_range_detail::cutoffs(2*n,2*edges.size(),\n\
    \                [&](std::size_t i){return edge_range_detail::lifted_edge(edges,i);}));\n\
    \        }\n    }\n\n    std::size_t size() const { return original_.size(); }\n\
    \    EdgeRangeParityStats query(std::size_t l,std::size_t r) const {\n       \
    \ edge_range_detail::check_range(size(),l,r);\n        const auto base=edge_range_detail::stats(n_,original_,l,r);\n\
    \        if (!lifted_) return {base,0};\n        const auto rank=lifted_->rank(2*l,2*r);\n\
    \        return {base,static_cast<int>(std::int64_t(rank)-2*std::int64_t(base.forest_edges))};\n\
    \    }\n};\n\ninline std::vector<bool> edge_range_connected(\n        int n,std::span<const\
    \ EdgeRangeEdge> edges,std::span<const EdgeRangeEndpointQuery> queries) {\n  \
    \  using namespace edge_range_detail;\n    validate(n,edges);\n    return pairs<bool>(n,edges.size(),1,[&](std::size_t\
    \ i){return edges[i];},queries,\n        [](PrefixForest& f,int u,int v,std::size_t\
    \ l){return f.connected(u,v,l);});\n}\n\ninline std::vector<EdgeRangeParityRelation>\
    \ edge_range_parity_relations(\n        int n,std::span<const EdgeRangeParityEdge>\
    \ edges,std::span<const EdgeRangeEndpointQuery> queries) {\n    using namespace\
    \ edge_range_detail;\n    using R=EdgeRangeParityRelation;\n    validate(n,edges);\n\
    \    return pairs<R>(n,edges.size(),2,[&](std::size_t i){return lifted_edge(edges,i);},queries,\n\
    \        [](PrefixForest& f,int u,int v,std::size_t l) {\n            const bool\
    \ same=f.connected(2*u,2*v,l);\n            const bool opposite=f.connected(2*u,2*v+1,l);\n\
    \            return same?(opposite?R::inconsistent:R::same):(opposite?R::opposite:R::disconnected);\n\
    \        });\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeRangeConnectivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/EdgeRangeConnectivity.hpp.html\n\
    #include \"../../daily/data-structure/PotentialUnionFind.hpp\"\n#include \"../../daily/data-structure/StaticBitVector.hpp\"\
    \n#include \"../../daily/data-structure/UnionFind.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <functional>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\nstruct EdgeRangeEdge { int u,v; };\nstruct\
    \ EdgeRangeParityEdge { int u,v; bool parity=true; };\nstruct EdgeRangeEndpointQuery\
    \ { std::size_t l,r; int u,v; };\n\nstruct EdgeRangeConnectivityStats {\n    int\
    \ components,forest_edges;\n    std::size_t cycle_rank;\n    bool acyclic() const\
    \ { return cycle_rank==0; }\n    friend bool operator==(const EdgeRangeConnectivityStats&,const\
    \ EdgeRangeConnectivityStats&)=default;\n};\nstruct EdgeRangeParityStats {\n \
    \   EdgeRangeConnectivityStats graph;\n    int inconsistent_components;\n    bool\
    \ consistent() const { return inconsistent_components==0; }\n    friend bool operator==(const\
    \ EdgeRangeParityStats&,const EdgeRangeParityStats&)=default;\n};\nenum class\
    \ EdgeRangeParityRelation { disconnected, same, opposite, inconsistent };\n\n\
    namespace edge_range_detail {\n\ninline constexpr int max_index=std::numeric_limits<std::int32_t>::max();\n\
    \ninline void check_vertex(int n,int v) {\n    if (v<0 || v>=n) throw std::out_of_range(\"\
    edge-range vertex\");\n}\ninline void check_range(std::size_t m,std::size_t l,std::size_t\
    \ r) {\n    if (l>r || r>m) throw std::out_of_range(\"edge-range interval\");\n\
    }\ninline int edge_slots(int n,std::size_t m) {\n    if (n<0) throw std::invalid_argument(\"\
    negative edge-range vertex count\");\n    if (m>static_cast<std::size_t>(max_index))\
    \ throw std::length_error(\"edge-range edge count\");\n    const int slots=std::min(n>0?n-1:0,static_cast<int>(m));\n\
    \    if (slots>max_index-n) throw std::length_error(\"edge-range forest node count\"\
    );\n    return slots;\n}\ntemplate<class Edge>\nvoid validate(int n,std::span<const\
    \ Edge> edges) {\n    (void)edge_slots(n,edges.size());\n    for (const auto&\
    \ [u,v]:edges) {\n        check_vertex(n,u);\n        check_vertex(n,v);\n   \
    \ }\n}\ninline void validate(int n,std::span<const EdgeRangeParityEdge> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative edge-range vertex count\"\
    );\n    if (n>max_index/2 || edges.size()>static_cast<std::size_t>(max_index/2))\n\
    \        throw std::length_error(\"edge-range lifted graph size\");\n    (void)edge_slots(2*n,2*edges.size());\n\
    \    for (const auto& [u,v,p]:edges) {\n        (void)p;\n        check_vertex(n,u);\n\
    \        check_vertex(n,v);\n    }\n}\n\n// Incremental newest-edge forest. Unlike\
    \ two generic cuts and two links,\n// the replacement detaches both neighboring\
    \ trees from the exposed splay.\nclass PrefixForest {\n    using Key=std::uint64_t;\n\
    \    static constexpr Key infinity=std::numeric_limits<Key>::max();\n    struct\
    \ Node {\n        int c[2]{},p=0;\n        bool flipped=false;\n        Key edge=infinity,best=infinity;\n\
    \    };\n    int n_,used_=0;\n    eez::daily::UnionFind prefix_;\n    std::vector<Node>\
    \ node_;\n    std::vector<int> spine_;\n\n    bool auxiliary_root(int x) const\
    \ {\n        const int p=node_[x].p;\n        return !p||(node_[p].c[0]!=x&&node_[p].c[1]!=x);\n\
    \    }\n    void pull(int x) {\n        auto& a=node_[x];\n        a.best=std::min(a.edge,std::min(node_[a.c[0]].best,node_[a.c[1]].best));\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& a=node_[x];\n\
    \        std::swap(a.c[0],a.c[1]);\n        a.flipped=!a.flipped;\n    }\n   \
    \ void rotate(int x) {\n        const int p=node_[x].p,g=node_[p].p;\n       \
    \ const int d=node_[p].c[1]==x;\n        const int move=node_[x].c[d^1];\n   \
    \     if (!auxiliary_root(p)) node_[g].c[node_[g].c[1]==p]=x;\n        node_[x].p=g;\n\
    \        node_[p].p=x;node_[x].c[d^1]=p;\n        node_[p].c[d]=move;\n      \
    \  if (move) node_[move].p=p;\n        pull(p);pull(x);\n    }\n    void splay(int\
    \ x) {\n        spine_.clear();\n        spine_.push_back(x);\n        for (int\
    \ u=x;!auxiliary_root(u);) {u=node_[u].p;spine_.push_back(u);}\n        for (auto\
    \ it=spine_.rbegin();it!=spine_.rend();++it) {\n            auto& a=node_[*it];\n\
    \            if (a.flipped) {\n                flip(a.c[0]);flip(a.c[1]);a.flipped=false;\n\
    \            }\n        }\n        while (!auxiliary_root(x)) {\n            const\
    \ int p=node_[x].p,g=node_[p].p;\n            if (!auxiliary_root(p))\n      \
    \          rotate((node_[p].c[1]==x)==(node_[g].c[1]==p)?p:x);\n            rotate(x);\n\
    \        }\n    }\n    void access(int x) {\n        int last=0;\n        for\
    \ (int v=x;v;v=node_[v].p) {\n            splay(v);\n            node_[v].c[1]=last;\
    \ // Last already has v as its path parent.\n            pull(v);\n          \
    \  last=v;\n        }\n        splay(x);\n    }\n    void make_root(int x) {access(x);flip(x);}\n\
    \    Key expose_min(int u,int v) {\n        make_root(u);access(v);\n        return\
    \ node_[v].best;\n    }\n\npublic:\n    PrefixForest(int n,std::size_t m)\n  \
    \      : n_(n),prefix_(n),node_(static_cast<std::size_t>(n)+edge_slots(n,m)+1)\
    \ {}\n\n    int insert(int u,int v,int edge_id) {\n        if (u==v) return edge_id;\
    \ // Empty path makes every loop redundant.\n        const bool linked=prefix_.merge(u,v);\n\
    \        ++u;++v;\n        int replaced=-1,slot;\n        if (linked) {\n    \
    \        slot=n_+1+used_++;\n            make_root(u);\n        } else {\n   \
    \         const auto oldest=expose_min(u,v);\n            replaced=static_cast<int>(oldest>>32);\n\
    \            slot=static_cast<int>(oldest&UINT64_C(0xffffffff));\n           \
    \ splay(slot);\n            auto& s=node_[slot];\n            // The removed edge\
    \ node is internal on the exposed u-v path.\n            // Every virtual branch\
    \ stays attached to its original vertex.\n            assert(s.c[0]&&s.c[1]);\n\
    \            node_[s.c[0]].p=node_[s.c[1]].p=0;\n            s.c[0]=s.c[1]=0;\n\
    \            // u still roots its represented tree. Expose it before linking.\n\
    \            access(u);\n        }\n        auto& s=node_[slot];\n        s.p=v;\n\
    \        s.best=s.edge=(Key(edge_id)<<32)|static_cast<Key>(slot);\n        node_[u].p=slot;\n\
    \        return replaced;\n    }\n\n    bool connected(int u,int v,std::size_t\
    \ l) {\n        if (u==v) return true;\n        if (!prefix_.same(u,v)) return\
    \ false;\n        return (expose_min(u+1,v+1)>>32)>=l;\n    }\n};\n\ntemplate<class\
    \ EdgeAt>\nstd::vector<unsigned> cutoffs(int n,std::size_t m,const EdgeAt& edge)\
    \ {\n    std::vector<unsigned> a(m);\n    if (!m) return a;\n    PrefixForest\
    \ forest(n,m);\n    for (std::size_t i=0;i<m;++i) {\n        const auto [u,v]=edge(i);\n\
    \        a[i]=static_cast<unsigned>(forest.insert(u,v,static_cast<int>(i))+1);\n\
    \    }\n    return a;\n}\ninline EdgeRangeEdge lifted_edge(std::span<const EdgeRangeParityEdge>\
    \ edges,std::size_t i) {\n    const auto [u,v,p]=edges[i/2];\n    const int s=static_cast<int>(i%2);\n\
    \    return {2*u+s,2*v+(s^int(p))};\n}\ninline bool globally_consistent(int n,std::span<const\
    \ EdgeRangeParityEdge> edges) {\n    if (edges.empty()) return true;\n    using\
    \ Bit=unsigned char;\n    const auto inverse=[](Bit bit){return bit;};\n    eez::daily::PotentialUnionFind\
    \ dsu(n,Bit(0),std::bit_xor<Bit>{},inverse);\n    for (const auto [u,v,p]:edges)\
    \ if (!dsu.impose(u,v,Bit(p))) return false;\n    return true;\n}\n\nclass CutoffIndex\
    \ {\n    struct Level { eez::daily::StaticBitVector bits; std::size_t zeros; };\n\
    \    std::vector<unsigned> a_;\n    unsigned maximum_=0;\n    std::vector<Level>\
    \ levels_;\n\npublic:\n    explicit CutoffIndex(std::vector<unsigned> a):a_(std::move(a))\
    \ {\n        if (a_.size()<=16) return;\n        maximum_=*std::max_element(a_.begin(),a_.end());\n\
    \        const auto width=std::bit_width(maximum_);\n        if (width==0) return;\n\
    \        std::vector<unsigned> current=a_,next(a_.size());\n        std::vector<bool>\
    \ flags(a_.size());\n        levels_.reserve(width);\n        for (unsigned bit=width;bit--;)\
    \ {\n            std::size_t zeros=0;\n            for (std::size_t i=0;i<current.size();++i)\
    \ {\n                flags[i]=(current[i]>>bit)&1;\n                zeros+=!flags[i];\n\
    \            }\n            levels_.push_back({eez::daily::StaticBitVector(flags),zeros});\n\
    \            std::size_t l=0,r=zeros;\n            for (std::size_t i=0;i<current.size();++i)\
    \ {\n                next[flags[i]?r++:l++]=current[i];\n            }\n     \
    \       current.swap(next);\n        }\n    }\n    std::size_t size() const {\
    \ return a_.size(); }\n    std::optional<std::size_t> last_redundant_left(std::size_t\
    \ i) const {\n        if (i>=size()) throw std::out_of_range(\"edge-range edge\
    \ index\");\n        if (a_[i]==0) return std::nullopt;\n        return a_[i]-1;\n\
    \    }\n    int rank(std::size_t l,std::size_t r) const {\n        if (r-l<=16)\
    \ {\n            int rank=0;\n            for (auto i=l;i<r;++i) rank+=a_[i]<=l;\n\
    \            return rank;\n        }\n        if (l>=maximum_) return static_cast<int>(r-l);\n\
    \        const auto bound=l+1;\n        std::size_t answer=0,bit=levels_.size();\n\
    \        for (const auto& level:levels_) {\n            const auto a=level.bits.rank(l),b=level.bits.rank(r);\n\
    \            const auto zl=l-a,zr=r-b;\n            if ((bound>>--bit)&1) {\n\
    \                answer+=zr-zl;\n                l=level.zeros+a; r=level.zeros+b;\n\
    \            } else {\n                l=zl; r=zr;\n            }\n        }\n\
    \        return static_cast<int>(answer);\n    }\n};\n\ntemplate<class Edge>\n\
    std::vector<unsigned> original_cutoffs(int n,std::span<const Edge> edges) {\n\
    \    validate(n,edges);\n    return cutoffs(n,edges.size(),[&](std::size_t i)\
    \ {\n        return EdgeRangeEdge{edges[i].u,edges[i].v};\n    });\n}\ninline\
    \ EdgeRangeConnectivityStats stats(int n,const CutoffIndex& index,std::size_t\
    \ l,std::size_t r) {\n    const auto rank=index.rank(l,r);\n    return {n-rank,rank,r-l-static_cast<std::size_t>(rank)};\n\
    }\n\ntemplate<class Answer,class EdgeAt,class Ask>\nstd::vector<Answer> pairs(int\
    \ n,std::size_t edge_count,int stride,const EdgeAt& edge,\n                  \
    \        std::span<const EdgeRangeEndpointQuery> q,const Ask& ask) {\n    for\
    \ (const auto [l,r,u,v]:q) {\n        check_range(edge_count,l,r);\n        check_vertex(n,u);check_vertex(n,v);\n\
    \    }\n    std::vector<Answer> answer(q.size());\n    if (q.empty()) return answer;\n\
    \    std::vector<std::size_t> order(q.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t b){return\
    \ q[a].r<q[b].r;});\n    const auto last=q[order.back()].r*stride;\n    // Empty\
    \ windows need no auxiliary forest (even if all n vertices isolated).\n    if\
    \ (!last) {\n        for (std::size_t i=0;i<q.size();++i) {\n            if constexpr\
    \ (std::is_same_v<Answer,bool>) answer[i]=q[i].u==q[i].v;\n            else answer[i]=q[i].u==q[i].v\n\
    \                ?EdgeRangeParityRelation::same:EdgeRangeParityRelation::disconnected;\n\
    \        }\n        return answer;\n    }\n    PrefixForest forest(stride*n,last);\n\
    \    std::size_t pos=0;\n    for (auto id:order) {\n        const auto [l,r,u,v]=q[id];\n\
    \        for (;pos<r*stride;++pos) {\n            const auto [x,y]=edge(pos);\n\
    \            forest.insert(x,y,static_cast<int>(pos));\n        }\n        answer[id]=ask(forest,u,v,l*stride);\n\
    \    }\n    return answer;\n}\n\n} // namespace edge_range_detail\n\nclass EdgeRangeConnectivityIndex\
    \ {\n    int n_;\n    edge_range_detail::CutoffIndex cutoffs_;\npublic:\n    EdgeRangeConnectivityIndex(int\
    \ n,std::span<const EdgeRangeEdge> edges)\n        : n_(n),cutoffs_(edge_range_detail::original_cutoffs(n,edges))\
    \ {}\n\n    std::size_t size() const { return cutoffs_.size(); }\n    EdgeRangeConnectivityStats\
    \ query(std::size_t l,std::size_t r) const {\n        edge_range_detail::check_range(size(),l,r);\n\
    \        return edge_range_detail::stats(n_,cutoffs_,l,r);\n    }\n    // Largest\
    \ l for which edge i is redundant in [l,i+1); nullopt if none.\n    std::optional<std::size_t>\
    \ last_redundant_left(std::size_t i) const {\n        return cutoffs_.last_redundant_left(i);\n\
    \    }\n};\n\nclass EdgeRangeParityIndex {\n    int n_;\n    edge_range_detail::CutoffIndex\
    \ original_;\n    std::optional<edge_range_detail::CutoffIndex> lifted_;\npublic:\n\
    \    EdgeRangeParityIndex(int n,std::span<const EdgeRangeParityEdge> edges)\n\
    \        : n_(n),original_(edge_range_detail::original_cutoffs(n,edges)) {\n \
    \       if (!edge_range_detail::globally_consistent(n,edges)) {\n            lifted_.emplace(edge_range_detail::cutoffs(2*n,2*edges.size(),\n\
    \                [&](std::size_t i){return edge_range_detail::lifted_edge(edges,i);}));\n\
    \        }\n    }\n\n    std::size_t size() const { return original_.size(); }\n\
    \    EdgeRangeParityStats query(std::size_t l,std::size_t r) const {\n       \
    \ edge_range_detail::check_range(size(),l,r);\n        const auto base=edge_range_detail::stats(n_,original_,l,r);\n\
    \        if (!lifted_) return {base,0};\n        const auto rank=lifted_->rank(2*l,2*r);\n\
    \        return {base,static_cast<int>(std::int64_t(rank)-2*std::int64_t(base.forest_edges))};\n\
    \    }\n};\n\ninline std::vector<bool> edge_range_connected(\n        int n,std::span<const\
    \ EdgeRangeEdge> edges,std::span<const EdgeRangeEndpointQuery> queries) {\n  \
    \  using namespace edge_range_detail;\n    validate(n,edges);\n    return pairs<bool>(n,edges.size(),1,[&](std::size_t\
    \ i){return edges[i];},queries,\n        [](PrefixForest& f,int u,int v,std::size_t\
    \ l){return f.connected(u,v,l);});\n}\n\ninline std::vector<EdgeRangeParityRelation>\
    \ edge_range_parity_relations(\n        int n,std::span<const EdgeRangeParityEdge>\
    \ edges,std::span<const EdgeRangeEndpointQuery> queries) {\n    using namespace\
    \ edge_range_detail;\n    using R=EdgeRangeParityRelation;\n    validate(n,edges);\n\
    \    return pairs<R>(n,edges.size(),2,[&](std::size_t i){return lifted_edge(edges,i);},queries,\n\
    \        [](PrefixForest& f,int u,int v,std::size_t l) {\n            const bool\
    \ same=f.connected(2*u,2*v,l);\n            const bool opposite=f.connected(2*u,2*v+1,l);\n\
    \            return same?(opposite?R::inconsistent:R::same):(opposite?R::opposite:R::disconnected);\n\
    \        });\n}\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/PotentialUnionFind.hpp
  - daily/data-structure/StaticBitVector.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: fast/graph/EdgeRangeConnectivity.hpp
  requiredBy:
  - benchmarks/edge_range_connectivity.cpp
  - tests/fast_edge_range_connectivity.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/EdgeRangeConnectivity.hpp
layout: document
title: "\u8FBA\u5217\u306E\u533A\u9593\u306B\u304A\u3051\u308B\u9023\u7D50\u6210\u5206\
  \u6570\u30FB\u4E8C\u90E8\u6027"
---

## 問題

無向辺の列が与えられる。各問い合わせの半開区間 $[l,r)$ にある辺だけを使うとき、
連結成分数、全域森の辺数、閉路階数を求める。端点の組を指定して連結性を調べることもできる。

各辺に $0$ または $1$ が付く場合は、辺 $(u,v,p)$ を条件 $x_u\oplus x_v=p$ とみなす。
条件を満たせない連結成分の個数や、2 頂点間の等しさ・異なりを求める。
全辺で $p=1$ とすれば、通常の二部性判定になる。

## API

`#include "fast/graph/EdgeRangeConnectivity.hpp"`、名前空間 `eez::fast`。
頂点は $0$ 始まり。空区間、平行辺、自己ループを許す。孤立点も成分数に含む。

- `EdgeRangeConnectivityIndex(n, edges)`：`EdgeRangeEdge{u,v}` の列を前処理する。
  `query(l,r)` は `{components,forest_edges,cycle_rank}` を返す。
  閉路階数は $$r-l-\text{forest\_edges}$$。多重辺と自己ループも数え、`acyclic()` は階数が 0 かを返す。
- `last_redundant_left(i)`：辺 $i$ の両端が $[l,i)$ だけで連結である最大の $l$。
  存在しなければ `nullopt`。自己ループなら $i$。
  これは端点間の連結性の閾値で、入力上の重みではない。
- `EdgeRangeParityIndex(n, edges)`：`EdgeRangeParityEdge{u,v,parity}` の列を前処理する。
  `query(l,r)` は `{graph,inconsistent_components}` を返す。
  `consistent()` は矛盾する成分がないかを返す。`parity` の既定値は `true`。
- `edge_range_connected(n, edges, queries)`：
  `EdgeRangeEndpointQuery{l,r,u,v}` をまとめて処理し、入力順に連結かを返す。
- `edge_range_parity_relations(n, edges, queries)`：
  各組の関係を `disconnected`、`same`、`opposite`、`inconsistent` のいずれかで返す。
  連結成分が矛盾していれば、頂点の組が同じでも `inconsistent`。
  別成分なら一方が矛盾していても `disconnected`。

成分数と閉路階数の問い合わせは、構築後に任意の順番で呼べる。端点照会は一括処理する。
どちらのクラスも入力列を借用せず、`size()` は辺数を返す。
頂点・区間・辺番号の範囲外は `out_of_range`、負の頂点数は `invalid_argument`。
辺数と森の補助ノードを含むノード数は符号付き 32 ビットの上限まで。
パリティ版は頂点数・辺数を 2 倍にした表現にも同じ上限が適用される。
上限を超える場合は `length_error`。

~~~cpp
#include "fast/graph/EdgeRangeConnectivity.hpp"
#include <cassert>

int main() {
    using namespace eez::fast;
    const EdgeRangeEdge edge[]{ {0,1}, {1,2}, {0,2}, {2,2} };
    const EdgeRangeConnectivityIndex g(4,edge);
    const auto first=g.query(0,3);
    assert(first.components==2 && first.forest_edges==2 && first.cycle_rank==1);
    assert(g.last_redundant_left(2)==0);
    assert(g.query(1,3).acyclic());
    assert(g.query(3,4).cycle_rank==1); // 自己ループ

    const EdgeRangeParityEdge sign[]{ {0,1,0}, {1,2,1}, {0,2,0}, {2,2,0} };
    const EdgeRangeParityIndex g2(4,sign);
    assert(g2.query(0,3).inconsistent_components==1);
    assert(g2.query(1,3).consistent());
    const EdgeRangeEndpointQuery q[]{ {0,3,0,1}, {1,3,0,1}, {0,3,0,3} };
    const auto rel=edge_range_parity_relations(4,sign,q);
    using R=EdgeRangeParityRelation;
    assert(rel[0]==R::inconsistent && rel[1]==R::opposite && rel[2]==R::disconnected);
}
~~~

## 仕組み

各時点で、新しい辺を優先する全域森を持つ。新しい辺 $i$ が閉路を作るなら、
その閉路の最も古い辺 $d_i$ と交換する。元から別成分なら $d_i=-1$、自己ループなら $d_i=i$ とする。
この森から辺番号 $l$ 未満を除いた森は、辺列を $l$ から始めたときの連結性を保つ。

したがって $i$ が $[l,r)$ の全域森の階数を増やすのは $d_i<l$ のときだけ。
$[l,r)$ にある閾値のうち $l$ 未満のものを、ビット列に詰めた Wavelet Matrix で数える。
端点照会では右端を小さい順に処理し、現在の森のパスで最も古い辺と $l$ を比較する。

パリティ付きの場合は、各頂点を $(v,0),(v,1)$ に複製し、
各辺を $(u,b)$ と $(v,b\oplus p)$ の間の辺 2 本で表す。
矛盾のない成分は複製後に 2 成分、矛盾がある成分は 1 成分になる。
元の全域森の階数が $a$、複製したグラフの階数が $b$ なら、矛盾する成分数は $b-2a$。
辺列全体に矛盾がなければ、その部分区間にも矛盾はないため、成分数用の複製した表は作らない。

## 計算量

頂点数 $N$、辺数 $M$、端点照会数 $Q$ とする。
小さい入力でも対数項は少なくとも定数時間とする。

- 成分数・閉路階数・矛盾成分数の表の構築は $O(N+M\log N+M\log M)$。
  1 区間の集計は $O(\log M)$、`last_redundant_left` は $O(1)$。
  構築中は $O(N+M)$ ワードの作業領域を使い、完成後は $O(M)$ ワードと $O(M\log M)$ ビットを保持する。
- 一括端点照会は $O(N+(M+Q)\log N+Q\log Q)$。入力列を除く作業領域は $O(N+Q)$。

各辺に生存時刻区間が決まり、その時刻ごとの最小全域森が必要なら、
[IntervalMSF](https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html) が別にある。

## 実測

`benchmarks/edge_range_connectivity.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 5 回の中央値、単位は ms。パリティ付き成分数を比較した。
ブロック法は右端を整列してロールバック可能なパリティ DSU で処理し、直接法は区間ごとに DSU を作り直す。
構築と照会はそれぞれ中央値を取っている。

| 辺数・照会数・条件 | 構築 | 最初の照会 | 同じ表で逆順に照会 | 構築＋最初の照会 | ブロック法 | 直接法 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 160,000・100,000、広い乱数区間 | 758 | 94.4 | 85.7 | 897 | 1,368 | 未計測 |
| 160,000・260,000、広い乱数区間 | 753 | 192 | 197 | 946 | 2,046 | 未計測 |
| 140,000・70,000、矛盾のないパス上の多重辺 | 57.7 | 23.1 | 24.2 | 80.8 | 311 | 未計測 |
| 160,000・100,000、長さ 0〜7 の区間のみ | 988 | 3.16 | 2.82 | 991 | 15.5 | 8.36 |
| 160,000・8、広い乱数区間 | 1,022 | 0.05 | 0.01 | 1,023 | 12.8 | 6.64 |

照会が少ないか短区間に偏るなら直接法が速い。表を使い回す場合や、
前の答えから次の区間が決まり、照会を事前に並べ替えられない場合に向く。

検索例：区間連結性、辺列、閉路階数、二部性、パリティ制約、edge range connectivity。
