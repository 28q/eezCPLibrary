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
  - icon: ':warning:'
    path: fast/graph/EdgeRangeConnectivity.hpp
    title: "\u8FBA\u5217\u306E\u533A\u9593\u306B\u304A\u3051\u308B\u9023\u7D50\u6210\
      \u5206\u6570\u30FB\u4E8C\u90E8\u6027"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        });\n}\n\n} // namespace eez::fast\n#line 5 \"tests/fast_edge_range_connectivity.cpp\"\
    \n#include <iostream>\n#line 7 \"tests/fast_edge_range_connectivity.cpp\"\n#include\
    \ <random>\n#line 12 \"tests/fast_edge_range_connectivity.cpp\"\n\nusing namespace\
    \ eez::fast;\n\nnamespace {\n\nstruct Colors {\n    std::vector<int> component,color;\n\
    \    std::vector<bool> bad;\n};\n\nColors independent_coloring(int n,std::span<const\
    \ EdgeRangeParityEdge> edges) {\n    std::vector<std::vector<std::pair<int,bool>>>\
    \ adj(n);\n    for (auto [u,v,p]:edges) {\n        adj[u].emplace_back(v,p);\n\
    \        adj[v].emplace_back(u,p);\n    }\n    Colors out{std::vector<int>(n,-1),std::vector<int>(n,-1),{}};\n\
    \    std::vector<int> bfs;\n    for (int v=0;v<n;++v) if (out.component[v]<0)\
    \ {\n        bfs={v};\n        const int id=static_cast<int>(out.bad.size());\n\
    \        out.component[v]=id; out.color[v]=0;\n        bool bad=false;\n     \
    \   for (std::size_t i=0;i<bfs.size();++i) {\n            const int u=bfs[i];\n\
    \            for (const auto& [x,p]:adj[u]) {\n                const int c=out.color[u]^p;\n\
    \                if (out.component[x]<0) {\n                    out.color[x]=c;out.component[x]=id;bfs.push_back(x);\n\
    \                } else if (out.color[x]!=c) bad=true;\n            }\n      \
    \  }\n        out.bad.push_back(bad);\n    }\n    return out;\n}\n\nEdgeRangeParityStats\
    \ stats(int n,std::size_t width,const Colors& c) {\n    const int components=static_cast<int>(c.bad.size()),\
    \ rank=n-components;\n    return {{components,rank,width-static_cast<std::size_t>(rank)},\n\
    \            static_cast<int>(std::count(c.bad.begin(),c.bad.end(),true))};\n\
    }\n\nEdgeRangeParityRelation relation(const Colors& c,int u,int v) {\n    using\
    \ R=EdgeRangeParityRelation;\n    if (c.component[u]!=c.component[v]) return R::disconnected;\n\
    \    if (c.bad[c.component[u]]) return R::inconsistent;\n    return c.color[u]==c.color[v]?R::same:R::opposite;\n\
    }\n\nstruct Counts { std::size_t windows{},endpoint_queries{},cutoffs{}; };\n\n\
    void check(int n,const std::vector<EdgeRangeParityEdge>& e,\n           const\
    \ std::vector<EdgeRangeEndpointQuery>& q,Counts& tested,bool check_all_cutoffs)\
    \ {\n    std::vector<EdgeRangeEdge> plain;\n    for (const auto [u,v,p]:e) { (void)p;plain.push_back({u,v});\
    \ }\n    const EdgeRangeConnectivityIndex graph(n,plain);\n    const EdgeRangeParityIndex\
    \ signed_graph(n,e);\n    assert(graph.size()==e.size()&&signed_graph.size()==e.size());\n\
    \    const auto connected=edge_range_connected(n,plain,q);\n    const auto parity=edge_range_parity_relations(n,e,q);\n\
    \    const auto view=std::span<const EdgeRangeParityEdge>(e);\n    for (std::size_t\
    \ i=0;i<q.size();++i) {\n        const auto [l,r,u,v]=q[i];\n        const auto\
    \ colors=independent_coloring(n,view.subspan(l,r-l));\n        const auto expect=stats(n,r-l,colors);\n\
    \        assert(graph.query(l,r)==expect.graph&&signed_graph.query(l,r)==expect);\n\
    \        assert(connected[i]==(colors.component[u]==colors.component[v]));\n \
    \       assert(parity[i]==relation(colors,u,v));\n        assert(graph.query(l,r).acyclic()==(expect.graph.cycle_rank==0));\n\
    \        assert(signed_graph.query(l,r).consistent()==(expect.inconsistent_components==0));\n\
    \        ++tested.windows;\n        tested.endpoint_queries+=2;\n    }\n    if\
    \ (check_all_cutoffs) for (std::size_t i=0;i<e.size();++i) {\n        std::optional<std::size_t>\
    \ last;\n        const auto [u,v,p]=e[i];\n        (void)p;\n        for (std::size_t\
    \ l=0;l<=i;++l) {\n            const auto colors=independent_coloring(n,view.subspan(l,i-l));\n\
    \            if (colors.component[u]==colors.component[v]) last=l;\n        }\n\
    \        assert(graph.last_redundant_left(i)==last);\n        ++tested.cutoffs;\n\
    \    }\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n    try { f();assert(false);\
    \ }\n    catch (const Error&) {}\n}\n\nvoid boundaries() {\n    const EdgeRangeConnectivityIndex\
    \ nothing(0,{});\n    const EdgeRangeParityIndex no_constraints(0,{});\n    assert(nothing.size()==0&&(nothing.query(0,0)==EdgeRangeConnectivityStats{0,0,0}));\n\
    \    assert(no_constraints.query(0,0).consistent());\n    assert(edge_range_connected(0,{},{}).empty());\n\
    \    assert(edge_range_parity_relations(0,{},{}).empty());\n    const EdgeRangeParityIndex\
    \ isolated(111,{});\n    assert(isolated.query(0,0).graph.components==111);\n\
    \    const EdgeRangeEndpointQuery stops[]{{0,0,0,0},{0,0,0,2}};\n    assert((edge_range_connected(3,{},stops)==std::vector<bool>{true,false}));\n\
    \    using R=EdgeRangeParityRelation;\n    assert((edge_range_parity_relations(3,{},stops)==std::vector<R>{R::same,R::disconnected}));\n\
    \n    const EdgeRangeEdge edge[]{{0,1}};\n    const EdgeRangeParityEdge opposite[]{{0,1,true}};\n\
    \    const EdgeRangeEndpointQuery bad_v[]{{0,0,1,2}},bad_l[]{{1,0,0,0}},bad_r[]{{0,2,0,0}};\n\
    \    throws<std::invalid_argument>([] { const EdgeRangeConnectivityIndex x(-1,{});\
    \ });\n    throws<std::invalid_argument>([] { const EdgeRangeParityIndex x(-1,{});\
    \ });\n    throws<std::out_of_range>([&] { const EdgeRangeConnectivityIndex x(1,edge);\
    \ });\n    throws<std::out_of_range>([&] { const EdgeRangeParityIndex x(1,opposite);\
    \ });\n    throws<std::out_of_range>([&] { (void)nothing.last_redundant_left(0);\
    \ });\n    throws<std::out_of_range>([&] { (void)nothing.query(1,0); });\n   \
    \ throws<std::out_of_range>([&] { (void)no_constraints.query(0,1); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_connected(2,edge,bad_v); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_connected(2,edge,bad_l); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_parity_relations(2,opposite,bad_v); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_parity_relations(2,opposite,bad_r); });\n    const int limit=std::numeric_limits<int>::max();\n\
    \    const EdgeRangeConnectivityIndex many_isolated(limit,{});\n    assert(many_isolated.query(0,0).components==limit);\n\
    \    throws<std::length_error>([&] { const EdgeRangeConnectivityIndex x(limit,edge);\
    \ });\n    throws<std::length_error>([&] { const EdgeRangeParityIndex x(limit/2+1,{});\
    \ });\n\n    // Two separate contradictions, then joined into one; loops with\
    \ p=0\n    // still increase ordinary cycle rank but never cause a contradiction.\n\
    \    Counts count;\n    const std::vector<EdgeRangeParityEdge> multi{\n      \
    \  {0,0,true},{1,1,false},{2,3,true},{2,3,false},{0,2,false},{1,3,true}\n    };\n\
    \    std::vector<EdgeRangeEndpointQuery> q;\n    for (std::size_t r=0;r<=multi.size();++r)\
    \ for (std::size_t l=0;l<=r;++l)\n        for (int u=0;u<5;++u) for (int v=0;v<5;++v)\
    \ q.push_back({l,r,u,v});\n    std::reverse(q.begin(),q.end());\n    check(5,multi,q,count,true);\n\
    }\n\nvoid structured_stress(Counts& tested) {\n    constexpr std::size_t w=25012,m=5*w;\n\
    \    constexpr int n=static_cast<int>(w+1);\n    std::vector<EdgeRangeEdge> plain;\n\
    \    std::vector<EdgeRangeParityEdge> parity;\n    for (std::size_t i=0;i<m;++i)\
    \ {\n        const auto u=static_cast<int>(i%w);\n        plain.push_back({u,u+1});\n\
    \        parity.push_back({u,u+1,true});\n    }\n    const EdgeRangeConnectivityIndex\
    \ graph(n,plain);\n    const EdgeRangeParityIndex signed_graph(n,parity);\n  \
    \  std::mt19937_64 rng(221754);\n    std::vector<EdgeRangeEndpointQuery> q;\n\
    \    for (int i=0;i<12000;++i) {\n        auto l=rng()%(m+1),r=rng()%(m+1);\n\
    \        if (l>r) std::swap(l,r);\n        if (i%3==0) r=std::min(m,l+r%w);\n\
    \        if (i%13==0) r=l;\n        q.push_back({l,r,static_cast<int>(rng()%n),static_cast<int>(rng()%n)});\n\
    \    }\n    const auto c=edge_range_connected(n,plain,q);\n    const auto p=edge_range_parity_relations(n,parity,q);\n\
    \    using R=EdgeRangeParityRelation;\n    for (std::size_t i=0;i<q.size();++i)\
    \ {\n        const auto [l,r,u,v]=q[i];\n        const auto count=std::min(w,r-l);\n\
    \        const EdgeRangeConnectivityStats expected{n-static_cast<int>(count),static_cast<int>(count),r-l-count};\n\
    \        assert(graph.query(l,r)==expected);\n        assert((signed_graph.query(l,r)==EdgeRangeParityStats{expected,0}));\n\
    \        const std::size_t a=std::min(u,v),b=std::max(u,v),start=l%w;\n      \
    \  const bool connected=u==v||r-l>=w||(start+r-l<=w\n            ?a>=start&&b<=start+r-l\n\
    \            :a>=start||b<=start+r-l-w);\n        assert(c[i]==connected);\n \
    \       const auto rel=!connected?R::disconnected:((b-a)%2?R::opposite:R::same);\n\
    \        assert(p[i]==rel);\n        ++tested.windows;\n        tested.endpoint_queries+=2;\n\
    \    }\n    for (std::size_t i=0;i<m;++i) {\n        assert(graph.last_redundant_left(i)==(i<w?std::nullopt:std::optional<std::size_t>{i-w}));\n\
    \        ++tested.cutoffs;\n    }\n\n    // A late contradiction forces the full\
    \ lifted index even though every\n    // earlier window remains consistent. This\
    \ also reaches long rank words.\n    const int at=static_cast<int>(w/2);\n   \
    \ parity.push_back({at,at,true});\n    const EdgeRangeParityIndex late(n,parity);\n\
    \    for (std::size_t i=0;i<q.size();i+=6) {\n        const auto [l,r,u,v]=q[i];\n\
    \        (void)u;(void)v;\n        assert(late.query(l,r)==signed_graph.query(l,r));\n\
    \        auto to_end=graph.query(l,m);\n        ++to_end.cycle_rank;\n       \
    \ assert((late.query(l,m+1)==EdgeRangeParityStats{to_end,1}));\n        tested.windows+=2;\n\
    \    }\n    const EdgeRangeEndpointQuery last[]{ {m,m+1,at,at}, {m,m+1,at,at+1},\
    \ {0,m+1,0,n-1} };\n    assert((edge_range_parity_relations(n,parity,last)==\n\
    \        std::vector<R>{R::inconsistent,R::disconnected,R::inconsistent}));\n\
    \    tested.endpoint_queries+=3;\n}\n\n} // namespace\n\nint main() {\n    boundaries();\n\
    \    Counts checked;\n    for (int n=1;n<=3;++n) {\n        std::vector<EdgeRangeParityEdge>\
    \ opts;\n        for (int u=0;u<n;++u) for (int v=u;v<n;++v)\n            for\
    \ (bool p:{false,true}) opts.push_back({u,v,p});\n        const std::size_t limit=n==3?3:4;\n\
    \        for (std::size_t m=0,sets=1;m<=limit;++m,sets*=opts.size())\n       \
    \     for (std::size_t id=0;id<sets;++id) {\n                auto k=id;\n    \
    \            std::vector<EdgeRangeParityEdge> edges;\n                for (std::size_t\
    \ i=0;i<m;++i) { edges.push_back(opts[k%opts.size()]);k/=opts.size(); }\n    \
    \            std::vector<EdgeRangeEndpointQuery> q;\n                for (std::size_t\
    \ r=0;r<=m;++r) for (std::size_t l=0;l<=r;++l) {\n                    const int\
    \ u=static_cast<int>((l+id)%n),v=static_cast<int>((r+id)%n);\n               \
    \     q.push_back({l,r,u,v});\n                }\n                check(n,edges,q,checked,true);\n\
    \            }\n    }\n    std::mt19937_64 rng(221104);\n    for (int rep=0;rep<1650;++rep)\
    \ {\n        const int n=1+static_cast<int>(rng()%90);\n        const std::size_t\
    \ m=rng()%110;\n        std::vector<EdgeRangeParityEdge> e;\n        for (std::size_t\
    \ i=0;i<m;++i) {\n            const int u=static_cast<int>(rng()%n);\n       \
    \     const int v=rep%5?static_cast<int>(rng()%n):u;\n            e.push_back({u,v,bool(rng()%2)});\n\
    \        }\n        std::vector<EdgeRangeEndpointQuery> q;\n        for (int i=0;i<70;++i)\
    \ {\n            auto l=rng()%(m+1),r=rng()%(m+1);\n            if (l>r) std::swap(l,r);\n\
    \            const int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);\n\
    \            q.push_back({l,r,u,v});\n        }\n        check(n,e,q,checked,rep<190);\n\
    \    }\n    structured_stress(checked);\n    std::cout<<checked.windows<<\" exact\
    \ windows, \"<<checked.endpoint_queries\n             <<\" endpoint answers, \"\
    <<checked.cutoffs<<\" redundancy thresholds\\n\";\n}\n"
  code: "#include \"../fast/graph/EdgeRangeConnectivity.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nusing namespace eez::fast;\n\nnamespace {\n\nstruct Colors\
    \ {\n    std::vector<int> component,color;\n    std::vector<bool> bad;\n};\n\n\
    Colors independent_coloring(int n,std::span<const EdgeRangeParityEdge> edges)\
    \ {\n    std::vector<std::vector<std::pair<int,bool>>> adj(n);\n    for (auto\
    \ [u,v,p]:edges) {\n        adj[u].emplace_back(v,p);\n        adj[v].emplace_back(u,p);\n\
    \    }\n    Colors out{std::vector<int>(n,-1),std::vector<int>(n,-1),{}};\n  \
    \  std::vector<int> bfs;\n    for (int v=0;v<n;++v) if (out.component[v]<0) {\n\
    \        bfs={v};\n        const int id=static_cast<int>(out.bad.size());\n  \
    \      out.component[v]=id; out.color[v]=0;\n        bool bad=false;\n       \
    \ for (std::size_t i=0;i<bfs.size();++i) {\n            const int u=bfs[i];\n\
    \            for (const auto& [x,p]:adj[u]) {\n                const int c=out.color[u]^p;\n\
    \                if (out.component[x]<0) {\n                    out.color[x]=c;out.component[x]=id;bfs.push_back(x);\n\
    \                } else if (out.color[x]!=c) bad=true;\n            }\n      \
    \  }\n        out.bad.push_back(bad);\n    }\n    return out;\n}\n\nEdgeRangeParityStats\
    \ stats(int n,std::size_t width,const Colors& c) {\n    const int components=static_cast<int>(c.bad.size()),\
    \ rank=n-components;\n    return {{components,rank,width-static_cast<std::size_t>(rank)},\n\
    \            static_cast<int>(std::count(c.bad.begin(),c.bad.end(),true))};\n\
    }\n\nEdgeRangeParityRelation relation(const Colors& c,int u,int v) {\n    using\
    \ R=EdgeRangeParityRelation;\n    if (c.component[u]!=c.component[v]) return R::disconnected;\n\
    \    if (c.bad[c.component[u]]) return R::inconsistent;\n    return c.color[u]==c.color[v]?R::same:R::opposite;\n\
    }\n\nstruct Counts { std::size_t windows{},endpoint_queries{},cutoffs{}; };\n\n\
    void check(int n,const std::vector<EdgeRangeParityEdge>& e,\n           const\
    \ std::vector<EdgeRangeEndpointQuery>& q,Counts& tested,bool check_all_cutoffs)\
    \ {\n    std::vector<EdgeRangeEdge> plain;\n    for (const auto [u,v,p]:e) { (void)p;plain.push_back({u,v});\
    \ }\n    const EdgeRangeConnectivityIndex graph(n,plain);\n    const EdgeRangeParityIndex\
    \ signed_graph(n,e);\n    assert(graph.size()==e.size()&&signed_graph.size()==e.size());\n\
    \    const auto connected=edge_range_connected(n,plain,q);\n    const auto parity=edge_range_parity_relations(n,e,q);\n\
    \    const auto view=std::span<const EdgeRangeParityEdge>(e);\n    for (std::size_t\
    \ i=0;i<q.size();++i) {\n        const auto [l,r,u,v]=q[i];\n        const auto\
    \ colors=independent_coloring(n,view.subspan(l,r-l));\n        const auto expect=stats(n,r-l,colors);\n\
    \        assert(graph.query(l,r)==expect.graph&&signed_graph.query(l,r)==expect);\n\
    \        assert(connected[i]==(colors.component[u]==colors.component[v]));\n \
    \       assert(parity[i]==relation(colors,u,v));\n        assert(graph.query(l,r).acyclic()==(expect.graph.cycle_rank==0));\n\
    \        assert(signed_graph.query(l,r).consistent()==(expect.inconsistent_components==0));\n\
    \        ++tested.windows;\n        tested.endpoint_queries+=2;\n    }\n    if\
    \ (check_all_cutoffs) for (std::size_t i=0;i<e.size();++i) {\n        std::optional<std::size_t>\
    \ last;\n        const auto [u,v,p]=e[i];\n        (void)p;\n        for (std::size_t\
    \ l=0;l<=i;++l) {\n            const auto colors=independent_coloring(n,view.subspan(l,i-l));\n\
    \            if (colors.component[u]==colors.component[v]) last=l;\n        }\n\
    \        assert(graph.last_redundant_left(i)==last);\n        ++tested.cutoffs;\n\
    \    }\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n    try { f();assert(false);\
    \ }\n    catch (const Error&) {}\n}\n\nvoid boundaries() {\n    const EdgeRangeConnectivityIndex\
    \ nothing(0,{});\n    const EdgeRangeParityIndex no_constraints(0,{});\n    assert(nothing.size()==0&&(nothing.query(0,0)==EdgeRangeConnectivityStats{0,0,0}));\n\
    \    assert(no_constraints.query(0,0).consistent());\n    assert(edge_range_connected(0,{},{}).empty());\n\
    \    assert(edge_range_parity_relations(0,{},{}).empty());\n    const EdgeRangeParityIndex\
    \ isolated(111,{});\n    assert(isolated.query(0,0).graph.components==111);\n\
    \    const EdgeRangeEndpointQuery stops[]{{0,0,0,0},{0,0,0,2}};\n    assert((edge_range_connected(3,{},stops)==std::vector<bool>{true,false}));\n\
    \    using R=EdgeRangeParityRelation;\n    assert((edge_range_parity_relations(3,{},stops)==std::vector<R>{R::same,R::disconnected}));\n\
    \n    const EdgeRangeEdge edge[]{{0,1}};\n    const EdgeRangeParityEdge opposite[]{{0,1,true}};\n\
    \    const EdgeRangeEndpointQuery bad_v[]{{0,0,1,2}},bad_l[]{{1,0,0,0}},bad_r[]{{0,2,0,0}};\n\
    \    throws<std::invalid_argument>([] { const EdgeRangeConnectivityIndex x(-1,{});\
    \ });\n    throws<std::invalid_argument>([] { const EdgeRangeParityIndex x(-1,{});\
    \ });\n    throws<std::out_of_range>([&] { const EdgeRangeConnectivityIndex x(1,edge);\
    \ });\n    throws<std::out_of_range>([&] { const EdgeRangeParityIndex x(1,opposite);\
    \ });\n    throws<std::out_of_range>([&] { (void)nothing.last_redundant_left(0);\
    \ });\n    throws<std::out_of_range>([&] { (void)nothing.query(1,0); });\n   \
    \ throws<std::out_of_range>([&] { (void)no_constraints.query(0,1); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_connected(2,edge,bad_v); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_connected(2,edge,bad_l); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_parity_relations(2,opposite,bad_v); });\n    throws<std::out_of_range>([&]\
    \ { (void)edge_range_parity_relations(2,opposite,bad_r); });\n    const int limit=std::numeric_limits<int>::max();\n\
    \    const EdgeRangeConnectivityIndex many_isolated(limit,{});\n    assert(many_isolated.query(0,0).components==limit);\n\
    \    throws<std::length_error>([&] { const EdgeRangeConnectivityIndex x(limit,edge);\
    \ });\n    throws<std::length_error>([&] { const EdgeRangeParityIndex x(limit/2+1,{});\
    \ });\n\n    // Two separate contradictions, then joined into one; loops with\
    \ p=0\n    // still increase ordinary cycle rank but never cause a contradiction.\n\
    \    Counts count;\n    const std::vector<EdgeRangeParityEdge> multi{\n      \
    \  {0,0,true},{1,1,false},{2,3,true},{2,3,false},{0,2,false},{1,3,true}\n    };\n\
    \    std::vector<EdgeRangeEndpointQuery> q;\n    for (std::size_t r=0;r<=multi.size();++r)\
    \ for (std::size_t l=0;l<=r;++l)\n        for (int u=0;u<5;++u) for (int v=0;v<5;++v)\
    \ q.push_back({l,r,u,v});\n    std::reverse(q.begin(),q.end());\n    check(5,multi,q,count,true);\n\
    }\n\nvoid structured_stress(Counts& tested) {\n    constexpr std::size_t w=25012,m=5*w;\n\
    \    constexpr int n=static_cast<int>(w+1);\n    std::vector<EdgeRangeEdge> plain;\n\
    \    std::vector<EdgeRangeParityEdge> parity;\n    for (std::size_t i=0;i<m;++i)\
    \ {\n        const auto u=static_cast<int>(i%w);\n        plain.push_back({u,u+1});\n\
    \        parity.push_back({u,u+1,true});\n    }\n    const EdgeRangeConnectivityIndex\
    \ graph(n,plain);\n    const EdgeRangeParityIndex signed_graph(n,parity);\n  \
    \  std::mt19937_64 rng(221754);\n    std::vector<EdgeRangeEndpointQuery> q;\n\
    \    for (int i=0;i<12000;++i) {\n        auto l=rng()%(m+1),r=rng()%(m+1);\n\
    \        if (l>r) std::swap(l,r);\n        if (i%3==0) r=std::min(m,l+r%w);\n\
    \        if (i%13==0) r=l;\n        q.push_back({l,r,static_cast<int>(rng()%n),static_cast<int>(rng()%n)});\n\
    \    }\n    const auto c=edge_range_connected(n,plain,q);\n    const auto p=edge_range_parity_relations(n,parity,q);\n\
    \    using R=EdgeRangeParityRelation;\n    for (std::size_t i=0;i<q.size();++i)\
    \ {\n        const auto [l,r,u,v]=q[i];\n        const auto count=std::min(w,r-l);\n\
    \        const EdgeRangeConnectivityStats expected{n-static_cast<int>(count),static_cast<int>(count),r-l-count};\n\
    \        assert(graph.query(l,r)==expected);\n        assert((signed_graph.query(l,r)==EdgeRangeParityStats{expected,0}));\n\
    \        const std::size_t a=std::min(u,v),b=std::max(u,v),start=l%w;\n      \
    \  const bool connected=u==v||r-l>=w||(start+r-l<=w\n            ?a>=start&&b<=start+r-l\n\
    \            :a>=start||b<=start+r-l-w);\n        assert(c[i]==connected);\n \
    \       const auto rel=!connected?R::disconnected:((b-a)%2?R::opposite:R::same);\n\
    \        assert(p[i]==rel);\n        ++tested.windows;\n        tested.endpoint_queries+=2;\n\
    \    }\n    for (std::size_t i=0;i<m;++i) {\n        assert(graph.last_redundant_left(i)==(i<w?std::nullopt:std::optional<std::size_t>{i-w}));\n\
    \        ++tested.cutoffs;\n    }\n\n    // A late contradiction forces the full\
    \ lifted index even though every\n    // earlier window remains consistent. This\
    \ also reaches long rank words.\n    const int at=static_cast<int>(w/2);\n   \
    \ parity.push_back({at,at,true});\n    const EdgeRangeParityIndex late(n,parity);\n\
    \    for (std::size_t i=0;i<q.size();i+=6) {\n        const auto [l,r,u,v]=q[i];\n\
    \        (void)u;(void)v;\n        assert(late.query(l,r)==signed_graph.query(l,r));\n\
    \        auto to_end=graph.query(l,m);\n        ++to_end.cycle_rank;\n       \
    \ assert((late.query(l,m+1)==EdgeRangeParityStats{to_end,1}));\n        tested.windows+=2;\n\
    \    }\n    const EdgeRangeEndpointQuery last[]{ {m,m+1,at,at}, {m,m+1,at,at+1},\
    \ {0,m+1,0,n-1} };\n    assert((edge_range_parity_relations(n,parity,last)==\n\
    \        std::vector<R>{R::inconsistent,R::disconnected,R::inconsistent}));\n\
    \    tested.endpoint_queries+=3;\n}\n\n} // namespace\n\nint main() {\n    boundaries();\n\
    \    Counts checked;\n    for (int n=1;n<=3;++n) {\n        std::vector<EdgeRangeParityEdge>\
    \ opts;\n        for (int u=0;u<n;++u) for (int v=u;v<n;++v)\n            for\
    \ (bool p:{false,true}) opts.push_back({u,v,p});\n        const std::size_t limit=n==3?3:4;\n\
    \        for (std::size_t m=0,sets=1;m<=limit;++m,sets*=opts.size())\n       \
    \     for (std::size_t id=0;id<sets;++id) {\n                auto k=id;\n    \
    \            std::vector<EdgeRangeParityEdge> edges;\n                for (std::size_t\
    \ i=0;i<m;++i) { edges.push_back(opts[k%opts.size()]);k/=opts.size(); }\n    \
    \            std::vector<EdgeRangeEndpointQuery> q;\n                for (std::size_t\
    \ r=0;r<=m;++r) for (std::size_t l=0;l<=r;++l) {\n                    const int\
    \ u=static_cast<int>((l+id)%n),v=static_cast<int>((r+id)%n);\n               \
    \     q.push_back({l,r,u,v});\n                }\n                check(n,edges,q,checked,true);\n\
    \            }\n    }\n    std::mt19937_64 rng(221104);\n    for (int rep=0;rep<1650;++rep)\
    \ {\n        const int n=1+static_cast<int>(rng()%90);\n        const std::size_t\
    \ m=rng()%110;\n        std::vector<EdgeRangeParityEdge> e;\n        for (std::size_t\
    \ i=0;i<m;++i) {\n            const int u=static_cast<int>(rng()%n);\n       \
    \     const int v=rep%5?static_cast<int>(rng()%n):u;\n            e.push_back({u,v,bool(rng()%2)});\n\
    \        }\n        std::vector<EdgeRangeEndpointQuery> q;\n        for (int i=0;i<70;++i)\
    \ {\n            auto l=rng()%(m+1),r=rng()%(m+1);\n            if (l>r) std::swap(l,r);\n\
    \            const int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);\n\
    \            q.push_back({l,r,u,v});\n        }\n        check(n,e,q,checked,rep<190);\n\
    \    }\n    structured_stress(checked);\n    std::cout<<checked.windows<<\" exact\
    \ windows, \"<<checked.endpoint_queries\n             <<\" endpoint answers, \"\
    <<checked.cutoffs<<\" redundancy thresholds\\n\";\n}\n"
  dependsOn:
  - fast/graph/EdgeRangeConnectivity.hpp
  - daily/data-structure/PotentialUnionFind.hpp
  - daily/data-structure/StaticBitVector.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/fast_edge_range_connectivity.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_edge_range_connectivity.cpp
layout: document
redirect_from:
- /library/tests/fast_edge_range_connectivity.cpp
- /library/tests/fast_edge_range_connectivity.cpp.html
title: tests/fast_edge_range_connectivity.cpp
---
