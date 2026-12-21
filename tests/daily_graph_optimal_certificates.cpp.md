---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/graph/DAGReachability.hpp
    title: "DAG \u306E\u5230\u9054\u53EF\u80FD\u6027\u3068\u63A8\u79FB\u7C21\u7D04"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ExactGraphColoring.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u53B3\u5BC6\u306A\u6700\u5C0F\u5F69\
      \u8272"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MinimumSpanningForestCount.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u68EE\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/graph/PosetChainDecomposition.hpp
    title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u9396\u5206\u5272\u3068\u53CD\u9396"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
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
  bundledCode: "#line 2 \"daily/graph/ExactGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct ExactColoring {\n    int color_count;\n    std::vector<int> color;  //\
    \ Colors numbered from zero.\n};\n\n// DSATUR branch and bound on n <= 63. Exponential\
    \ worst case.\ninline ExactColoring exact_graph_coloring(int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    using Mask=std::uint64_t;\n    if (n<0 ||\
    \ n>63) throw std::invalid_argument(\"graph coloring requires 0 <= n <= 63\");\n\
    \    std::vector<Mask> adj(n);\n    auto bit=[](int u) { return Mask{1}<<u; };\n\
    \    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    graph coloring vertex\");\n        if (u==v) throw std::invalid_argument(\"self-loop\
    \ has no coloring\");\n        adj[u]|=bit(v); adj[v]|=bit(u);\n    }\n    const\
    \ Mask all=bit(n)-1;\n    std::vector<Mask> adjacent_colors(n);\n    std::vector<int>\
    \ now(n,-1);\n    auto pick=[&](Mask left) {\n        int u=-1,best_sat=-1,best_degree=-1;\n\
    \        for (Mask todo=left;todo;todo&=todo-1) {\n            const int v=std::countr_zero(todo);\n\
    \            const int sat=std::popcount(adjacent_colors[v]),degree=std::popcount(adj[v]&left);\n\
    \            if (sat>best_sat || (sat==best_sat && degree>best_degree)) {\n  \
    \              best_sat=sat; best_degree=degree; u=v;\n            }\n       \
    \ }\n        return u;\n    };\n    auto put=[&](int v,int c,Mask left) {\n  \
    \      Mask changed=0;\n        for (Mask todo=adj[v]&left;todo;todo&=todo-1)\
    \ {\n            const int w=std::countr_zero(todo);\n            if (!(adjacent_colors[w]&bit(c)))\
    \ {\n                adjacent_colors[w]|=bit(c); changed|=bit(w);\n          \
    \  }\n        }\n        now[v]=c;\n        return changed;\n    };\n    int colors=0;\n\
    \    for (Mask left=all;left;) {\n        const int v=pick(left),c=std::countr_one(adjacent_colors[v]);\n\
    \        left^=bit(v); put(v,c,left); colors=std::max(colors,c+1);\n    }\n  \
    \  ExactColoring best{colors,now};\n    std::fill(adjacent_colors.begin(),adjacent_colors.end(),0);\n\
    \    int lower=0;\n    for (int start=0;start<n;++start) {\n        int size=1;\n\
    \        for (Mask candidate=adj[start];candidate;) {\n            int choose=-1,\
    \ degree=-1;\n            for (Mask todo=candidate;todo;todo&=todo-1) {\n    \
    \            const int v=std::countr_zero(todo),d=std::popcount(adj[v]&candidate);\n\
    \                if (d>degree) { degree=d; choose=v; }\n            }\n      \
    \      ++size; candidate&=adj[choose];\n        }\n        lower=std::max(lower,size);\n\
    \    }\n    auto dfs=[&](auto&& self,Mask left,int used)->void {\n        if (lower==best.color_count\
    \ || used>=best.color_count) return;\n        if (!left) { best={used,now}; return;\
    \ }\n        const int v=pick(left);\n        left^=bit(v);\n        const Mask\
    \ allow=((bit(used)-1)&~adjacent_colors[v]) | (used+1<best.color_count ? bit(used)\
    \ : 0);\n        for (Mask colors_left=allow;colors_left && lower<best.color_count;colors_left&=colors_left-1)\
    \ {\n            const int c=std::countr_zero(colors_left);\n            const\
    \ Mask changes=put(v,c,left);\n            self(self,left,used+int(c==used));\n\
    \            for (Mask todo=changes;todo;todo&=todo-1) adjacent_colors[std::countr_zero(todo)]^=bit(c);\n\
    \        }\n    };\n    if (lower<best.color_count) dfs(dfs,all,0);\n    return\
    \ best;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/MinimumSpanningForestCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumSpanningForestCount.hpp.html\n\
    #line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
    #line 5 \"daily/graph/KruskalForest.hpp\"\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 12 \"daily/graph/KruskalForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct KruskalEdge { int u, v; std::int64_t weight;\
    \ };\nstruct KruskalForest { int components; std::vector<int> edge_ids; };\n\n\
    // Equal-weight edges are considered in input order. Sum only if needed, in\n\
    // a type appropriate for the caller's constraints.\ntemplate<class Compare =\
    \ std::less<>>\nKruskalForest kruskal_forest(int n, std::span<const KruskalEdge>\
    \ edges, Compare before = {}) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    for (const auto&\
    \ e : edges)\n        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#line 10 \"daily/linear-algebra/DenseMatrix.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass DenseMatrix {\n    std::size_t rows_,\
    \ cols_;\n    std::vector<T> data_;\n\npublic:\n    DenseMatrix(std::size_t n,\
    \ std::size_t m, const T& fill = T{}) : rows_(n), cols_(m) {\n        if (m &&\
    \ n > data_.max_size() / m) throw std::length_error(\"matrix too large\");\n \
    \       data_.assign(n * m, fill);\n    }\n    std::size_t rows() const { return\
    \ rows_; }\n    std::size_t cols() const { return cols_; }\n    typename std::vector<T>::reference\
    \ operator()(std::size_t i, std::size_t j) {\n        assert(i < rows_ && j <\
    \ cols_);\n        return data_[i * cols_ + j];\n    }\n    typename std::vector<T>::const_reference\
    \ operator()(std::size_t i, std::size_t j) const {\n        assert(i < rows_ &&\
    \ j < cols_);\n        return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class\
    \ T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T>\
    \ matrix_product(const DenseMatrix<T>& a, const DenseMatrix<T>& b,\n         \
    \                     T zero = T{}, Add add = {}, Mul mul = {}) {\n    if (a.cols()\
    \ != b.rows()) throw std::invalid_argument(\"matrix product dimensions\");\n \
    \   DenseMatrix<T> c(a.rows(), b.cols(), zero);\n    for (std::size_t i = 0; i\
    \ < a.rows(); ++i)\n        for (std::size_t k = 0; k < a.cols(); ++k)\n     \
    \       for (std::size_t j = 0; j < b.cols(); ++j)\n                c(i, j) =\
    \ add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n}\n\ntemplate<class T,\
    \ class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_power(DenseMatrix<T>\
    \ a, std::uint64_t k, T zero = T{},\n                            T one = T{1},\
    \ Add add = {}, Mul mul = {}) {\n    if (a.rows() != a.cols()) throw std::invalid_argument(\"\
    matrix power needs square matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(),\
    \ zero);\n    for (std::size_t i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for\
    \ (; k; k >>= 1) {\n        if (k & 1) r = matrix_product(r, a, zero, add, mul);\n\
    \        if (k > 1) a = matrix_product(a, a, zero, add, mul);\n    }\n    return\
    \ r;\n}\n\n}  // namespace eez::daily\n#line 8 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n#include <optional>\n#line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct FieldReduction {\n   \
    \ DenseMatrix<T> matrix;\n    std::vector<std::size_t> pivots;\n    std::optional<T>\
    \ determinant;  // Present iff the coefficient block is square.\n};\n\ntemplate<class\
    \ T>\nFieldReduction<T> field_rref(DenseMatrix<T> a, std::size_t variables) {\n\
    \    if (variables > a.cols()) throw std::invalid_argument(\"invalid coefficient\
    \ width\");\n    std::vector<std::size_t> pivots;\n    T det{1};\n    for (std::size_t\
    \ c = 0; c < variables && pivots.size() < a.rows(); ++c) {\n        const auto\
    \ r = pivots.size();\n        auto p = r;\n        while (p < a.rows() && a(p,\
    \ c) == T{}) ++p;\n        if (p == a.rows()) continue;\n        if (p != r) {\n\
    \            for (std::size_t j = c; j < a.cols(); ++j) std::swap(a(p, j), a(r,\
    \ j));\n            det = T{} - det;\n        }\n        const T d = a(r, c),\
    \ inv = T{1} / d;\n        det = det * d;\n        for (std::size_t j = c; j <\
    \ a.cols(); ++j) a(r, j) = a(r, j) * inv;\n        for (std::size_t i = 0; i <\
    \ a.rows(); ++i) {\n            if (i == r || a(i, c) == T{}) continue;\n    \
    \        const T f = a(i, c);\n            for (std::size_t j = c; j < a.cols();\
    \ ++j) a(i, j) = a(i, j) - f * a(r, j);\n        }\n        pivots.push_back(c);\n\
    \    }\n    std::optional<T> determinant;\n    if (a.rows() == variables) determinant\
    \ = pivots.size() == variables ? det : T{};\n    return {std::move(a), std::move(pivots),\
    \ determinant};\n}\n\ntemplate<class T>\nFieldReduction<T> field_rref(DenseMatrix<T>\
    \ a) {\n    auto cols = a.cols();\n    return field_rref(std::move(a), cols);\n\
    }\n\ntemplate<class T>\nstruct FieldSolutions {\n    std::vector<T> particular;\n\
    \    std::vector<std::vector<T>> nullspace;\n};\n\ntemplate<class T>\nstd::optional<FieldSolutions<T>>\
    \ field_solve(const DenseMatrix<T>& a, const std::vector<T>& b) {\n    if (b.size()\
    \ != a.rows()) throw std::invalid_argument(\"right-hand side size\");\n    const\
    \ auto m = a.cols();\n    if (m == std::numeric_limits<std::size_t>::max()) throw\
    \ std::length_error(\"matrix too wide\");\n    DenseMatrix<T> aug(a.rows(), m\
    \ + 1);\n    for (std::size_t i = 0; i < a.rows(); ++i) {\n        for (std::size_t\
    \ j = 0; j < m; ++j) aug(i, j) = a(i, j);\n        aug(i, m) = b[i];\n    }\n\
    \    auto r = field_rref(std::move(aug), m);\n    const auto rank = r.pivots.size();\n\
    \    for (std::size_t i = rank; i < a.rows(); ++i)\n        if (r.matrix(i, m)\
    \ != T{}) return std::nullopt;\n    FieldSolutions<T> s;\n    s.particular.resize(m);\n\
    \    for (std::size_t i = 0; i < rank; ++i) s.particular[r.pivots[i]] = r.matrix(i,\
    \ m);\n    for (std::size_t j = 0, i = 0; j < m; ++j) {\n        if (i < rank\
    \ && r.pivots[i] == j) { ++i; continue; }\n        auto& v = s.nullspace.emplace_back(m);\n\
    \        v[j] = T{1};\n        for (std::size_t p = 0; p < rank; ++p) v[r.pivots[p]]\
    \ = T{} - r.matrix(p, j);\n    }\n    return s;\n}\n\ntemplate<class T>\nstd::optional<DenseMatrix<T>>\
    \ field_inverse(const DenseMatrix<T>& a) {\n    const auto n = a.rows();\n   \
    \ if (n != a.cols()) throw std::invalid_argument(\"inverse needs square matrix\"\
    );\n    if (n > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error(\"\
    matrix too wide\");\n    DenseMatrix<T> aug(n, n * 2);\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        for (std::size_t j = 0; j < n; ++j) aug(i, j) =\
    \ a(i, j);\n        aug(i, i + n) = T{1};\n    }\n    auto r = field_rref(std::move(aug),\
    \ n);\n    if (r.pivots.size() != n) return std::nullopt;\n    DenseMatrix<T>\
    \ inv(n, n);\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < n; ++j) inv(i, j) = r.matrix(i, j + n);\n    return inv;\n}\n\n}\
    \  // namespace eez::daily\n#line 11 \"daily/graph/MinimumSpanningForestCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Field>\nstruct SpanningForestCount\
    \ { Field count; int components; };\n\n// Different input edge IDs distinguish\
    \ forests; each component must be spanned.\ntemplate<class Field>\nSpanningForestCount<Field>\
    \ count_minimum_spanning_forests(int n,std::span<const KruskalEdge> edges) {\n\
    \    using Size=std::size_t;\n    if (n<0) throw std::invalid_argument(\"negative\
    \ spanning forest size\");\n    for (const auto& e:edges)\n        if (e.u<0 ||\
    \ e.v<0 || e.u>=n || e.v>=n) throw std::out_of_range(\"spanning forest vertex\"\
    );\n    std::vector<KruskalEdge> sorted(edges.begin(),edges.end());\n    std::sort(sorted.begin(),sorted.end(),[](const\
    \ auto& a,const auto& b){return a.weight<b.weight;});\n    UnionFind global(n);\n\
    \    Field count{1};\n    std::vector<int> id(n,-1),roots;\n    std::vector<std::pair<int,int>>\
    \ local_edges;\n    for (Size l=0,r;l<sorted.size();l=r) {\n        for (r=l+1;r<sorted.size()\
    \ && sorted[r].weight==sorted[l].weight;++r) {}\n        if (r==l+1) { global.merge(sorted[l].u,sorted[l].v);\
    \ continue; }\n        roots.clear(); local_edges.clear();\n        auto index=[&](int\
    \ v) {\n            if (id[v]<0) { id[v]=static_cast<int>(roots.size()); roots.push_back(v);\
    \ }\n            return id[v];\n        };\n        for (Size i=l;i<r;++i) {\n\
    \            const int a=global.leader(sorted[i].u),b=global.leader(sorted[i].v);\n\
    \            if (a!=b) local_edges.emplace_back(index(a),index(b));\n        }\n\
    \        UnionFind local(static_cast<std::uint32_t>(roots.size()));\n        for\
    \ (auto [a,b]:local_edges) local.merge(a,b);\n        const auto groups=local.groups();\n\
    \        std::vector<int> group_of(roots.size()),pos(roots.size());\n        for\
    \ (int g=0;g<static_cast<int>(groups.size());++g) {\n            const auto& vs=groups[g];\n\
    \            for (int j=0;j<static_cast<int>(vs.size());++j) { group_of[vs[j]]=g;\
    \ pos[vs[j]]=j; }\n        }\n        std::vector<std::vector<std::pair<int,int>>>\
    \ grouped(groups.size());\n        for (auto [a,b]:local_edges) grouped[group_of[a]].emplace_back(pos[a],pos[b]);\n\
    \        for (Size g=0;g<groups.size();++g) {\n            const Size k=groups[g].size()-1;\n\
    \            DenseMatrix<Field> lap(k,k);\n            for (auto [a,b]:grouped[g])\
    \ {\n                const Size u=a,v=b;\n                if (u<k) lap(u,u)=lap(u,u)+Field{1};\n\
    \                if (v<k) lap(v,v)=lap(v,v)+Field{1};\n                if (u<k\
    \ && v<k) { lap(u,v)=lap(u,v)-Field{1}; lap(v,u)=lap(v,u)-Field{1}; }\n      \
    \      }\n            count=count * *field_rref(std::move(lap),k).determinant;\n\
    \        }\n        for (int v:roots) id[v]=-1;\n        for (Size i=l;i<r;++i)\
    \ global.merge(sorted[i].u,sorted[i].v);\n    }\n    return {count,static_cast<int>(global.component_count())};\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/graph/PosetChainDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/PosetChainDecomposition.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 11 \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    struct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n\
    \    std::vector<int> left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover,\
    \ right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int\
    \ nr,std::span<const std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
    \    if(nl<0 || nr<0) throw std::invalid_argument(\"negative bipartite size\"\
    );\n    if (nl==inf || edges.size()>std::size_t(inf))\n        throw std::length_error(\"\
    bipartite graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n  \
    \  for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/DAGReachability.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n#line\
    \ 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 6 \"daily/graph/TopologicalSort.hpp\"\n#include <queue>\n#line 8 \"daily/graph/TopologicalSort.hpp\"\
    \n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int> order,\
    \ cycle; // cycle omits the repeated closing vertex\n    bool unique; // false\
    \ if the graph is cyclic\n    bool acyclic() const { return cycle.empty(); }\n\
    };\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 12 \"daily/graph/DAGReachability.hpp\"\n\n\
    namespace eez::daily {\n\nclass DAGReachability {\n    using Word=std::uint64_t;\n\
    \    std::vector<std::vector<Word>> reach_;\n    std::vector<std::pair<int,int>>\
    \ reduction_;\n    void check(int u) const {\n        if (u<0 || std::size_t(u)>=reach_.size())\
    \ throw std::out_of_range(\"DAG reachability vertex\");\n    }\n    bool test(int\
    \ u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n\
    \    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {\n    \
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n        const\
    \ std::size_t blocks=(std::size_t(n)+63)/64;\n        reach_.resize(n);\n    \
    \    std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) { check(u);\
    \ check(v); g[u].push_back(v); }\n        auto t=topological_sort(g);\n      \
    \  if (!t.acyclic()) throw std::invalid_argument(\"reachability input is not a\
    \ DAG\");\n        std::vector<int> rank(n);\n        for (int i=0;i<n;++i) rank[t.order[i]]=i;\n\
    \        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {\n            int\
    \ u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
    \            row[u/64] |= Word(1)<<(u%64);\n            // Earlier outgoing neighbors\
    \ are the only ones that can reach a\n            // later neighbor. Skip an edge\
    \ when an alternate path is known.\n            std::sort(g[u].begin(),g[u].end(),[&](int\
    \ a,int b) { return rank[a]<rank[b]; });\n            for (int v:g[u]) if (!test(u,v))\
    \ {\n                reduction_.emplace_back(u,v);\n                for (std::size_t\
    \ j=0;j<blocks;++j) row[j]|=reach_[v][j];\n            }\n        }\n    }\n\n\
    \    bool reachable(int u,int v) const { check(u); check(v); return test(u,v);\
    \ }\n    int reachable_count(int u) const {\n        check(u);\n        int count=0;\n\
    \        for (Word w:reach_[u]) count+=std::popcount(w);\n        return count;\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const { return\
    \ reduction_; }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/PosetChainDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PosetChains {\n    std::vector<std::vector<int>>\
    \ chains;\n    std::vector<int> maximum_antichain;\n};\n\n// A chain only requires\
    \ comparability; missing direct arcs are allowed.\ninline PosetChains decompose_reachability_poset(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    const DAGReachability\
    \ reach(n,edges);\n    std::vector<std::pair<int,int>> strict;\n    for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v)\n        if (u!=v && reach.reachable(u,v)) strict.emplace_back(u,v);\n\
    \    const auto match=bipartite_matching(n,n,strict);\n    std::vector<bool> covered(n);\n\
    \    for (int u:match.left_cover) covered[u]=true;\n    for (int u:match.right_cover)\
    \ covered[u]=true;\n    PosetChains out;\n    for (int u=0;u<n;++u) {\n      \
    \  if (!covered[u]) out.maximum_antichain.push_back(u);\n        if (match.right_edge[u]!=-1)\
    \ continue;\n        auto& chain=out.chains.emplace_back();\n        for (int\
    \ v=u;v!=-1;) {\n            chain.push_back(v);\n            const auto e=match.left_edge[v];\n\
    \            v=e==-1 ? -1 : strict[e].second;\n        }\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 10 \"tests/daily_graph_optimal_certificates.cpp\"\
    \n#include <random>\n\nusing P=std::pair<int,int>;\nusing namespace eez::daily;\n\
    \nstatic void check_coloring(int n,const std::vector<P>& es,int optimal) {\n \
    \   const auto a=exact_graph_coloring(n,es);\n    assert(a.color_count==optimal\
    \ && int(a.color.size())==n);\n    for (auto [u,v]:es) assert(a.color[u]!=a.color[v]);\n\
    \    for (int c:a.color) assert(0<=c && c<a.color_count);\n}\n\nint main() {\n\
    \    std::mt19937 rng(64622680);\n    auto r=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1450;++rep) {\n        const int n=r(8),m=n ? r(13)\
    \ : 0;\n        std::vector<KruskalEdge> es;\n        for (int i=0;i<m;++i) es.push_back({r(n),r(n),r(9)-4});\n\
    \        auto connect=[](std::vector<int>& id,int u,int v) {\n            const\
    \ int a=id[u],b=id[v];\n            if (a==b) return false;\n            for (int&\
    \ x:id) if (x==a) x=b;\n            return true;\n        };\n        std::vector<int>\
    \ initial(n);\n        std::iota(initial.begin(),initial.end(),0);\n        auto\
    \ all=initial;\n        int components=n;\n        for (auto e:es) components-=int(connect(all,e.u,e.v));\n\
    \        std::int64_t weight=std::numeric_limits<std::int64_t>::max();\n     \
    \   int count=0;\n        for (unsigned mask=0;mask<(1u<<m);++mask) if (std::popcount(mask)==n-components)\
    \ {\n            auto id=initial;\n            std::int64_t sum=0;\n         \
    \   bool forest=true;\n            for (int i=0;i<m;++i) if (mask&(1u<<i)) {\n\
    \                const auto e=es[i];\n                if (!connect(id,e.u,e.v))\
    \ { forest=false; break; }\n                sum+=e.weight;\n            }\n  \
    \          if (!forest) continue;\n            if (sum<weight) { weight=sum; count=0;\
    \ }\n            if (sum==weight) ++count;\n        }\n        const auto a=count_minimum_spanning_forests<ModInt<998244353>>(n,es);\n\
    \        const auto b=count_minimum_spanning_forests<ModInt<2>>(n,es);\n     \
    \   assert(a.count.value()==unsigned(count) && a.components==components);\n  \
    \      assert(b.count.value()==unsigned(count%2) && b.components==components);\n\
    \    }\n    {\n        std::vector<KruskalEdge> g;\n        const int n=130;\n\
    \        for (int a=0;a<n;++a) for (int b=0;b<a;++b) g.push_back({a,b,std::numeric_limits<std::int64_t>::min()});\n\
    \        using Field=ModInt<998244353>;\n        assert(count_minimum_spanning_forests<Field>(n,g).count==Field(n).pow(n-2));\n\
    \    }\n    for (int rep=0;rep<1150;++rep) {\n        const int n=r(10);\n   \
    \     std::vector<P> es;\n        std::vector<std::vector<bool>> reach(n,std::vector<bool>(n));\n\
    \        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(3)==0) {\n      \
    \      es.emplace_back(u,v); reach[u][v]=true;\n        }\n        for (int k=0;k<n;++k)\
    \ for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n            if (reach[u][k] &&\
    \ reach[k][v]) reach[u][v]=true;\n        int maximum=0;\n        for (unsigned\
    \ mask=0;mask<(1u<<n);++mask) {\n            bool good=true;\n            for\
    \ (int u=0;u<n;++u) if (mask&(1u<<u))\n                for (int v=u+1;v<n;++v)\
    \ if ((mask&(1u<<v)) && reach[u][v]) good=false;\n            if (good) maximum=std::max(maximum,std::popcount(mask));\n\
    \        }\n        const auto a=decompose_reachability_poset(n,es);\n       \
    \ assert(int(a.chains.size())==maximum && int(a.maximum_antichain.size())==maximum);\n\
    \        std::vector<bool> seen(n);\n        for (const auto& c:a.chains) for\
    \ (std::size_t i=0;i<c.size();++i) {\n            assert(!seen[c[i]]); seen[c[i]]=true;\n\
    \            if (i) assert(reach[c[i-1]][c[i]]);\n        }\n        assert(std::all_of(seen.begin(),seen.end(),[](bool\
    \ x){return x;}));\n        for (int u:a.maximum_antichain) for (int v:a.maximum_antichain)\n\
    \            assert(!reach[u][v] && !reach[v][u]);\n    }\n    for (int rep=0;rep<1200;++rep)\
    \ {\n        const int n=r(11);\n        std::vector<P> es;\n        std::vector<unsigned>\
    \ a(n);\n        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(4)>r(4))\
    \ {\n            es.emplace_back(u,v); a[u]|=1u<<v; a[v]|=1u<<u;\n           \
    \ if (r(5)==0) es.emplace_back(v,u); // Parallel inputs do not change coloring.\n\
    \        }\n        const unsigned all=(1u<<n)-1;\n        std::vector<bool> independent(1u<<n);\
    \ independent[0]=true;\n        std::vector<int> dp(1u<<n,n);\n        dp[0]=0;\n\
    \        for (unsigned mask=1;mask<=all;++mask) {\n            const unsigned\
    \ bit=mask&-mask;\n            const int x=std::countr_zero(bit);\n          \
    \  independent[mask]=independent[mask^bit] && !(a[x]&mask);\n            for (unsigned\
    \ sub=mask;sub;sub=(sub-1)&mask)\n                if ((sub&bit) && independent[sub])\
    \ dp[mask]=std::min(dp[mask],dp[mask^sub]+1);\n        }\n        check_coloring(n,es,dp[all]);\n\
    \    }\n    {\n        const int n=63;\n        std::vector<P> odd,clique;\n \
    \       for (int u=0;u<n;++u) {\n            odd.emplace_back(u,(u+1)%n);\n  \
    \          for (int v=0;v<u;++v) clique.emplace_back(u,v);\n        }\n      \
    \  check_coloring(n,odd,3);\n        check_coloring(n,clique,n);\n    }\n}\n"
  code: "#include \"../daily/graph/ExactGraphColoring.hpp\"\n#include \"../daily/graph/MinimumSpanningForestCount.hpp\"\
    \n#include \"../daily/graph/PosetChainDecomposition.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n\nusing P=std::pair<int,int>;\nusing namespace\
    \ eez::daily;\n\nstatic void check_coloring(int n,const std::vector<P>& es,int\
    \ optimal) {\n    const auto a=exact_graph_coloring(n,es);\n    assert(a.color_count==optimal\
    \ && int(a.color.size())==n);\n    for (auto [u,v]:es) assert(a.color[u]!=a.color[v]);\n\
    \    for (int c:a.color) assert(0<=c && c<a.color_count);\n}\n\nint main() {\n\
    \    std::mt19937 rng(64622680);\n    auto r=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1450;++rep) {\n        const int n=r(8),m=n ? r(13)\
    \ : 0;\n        std::vector<KruskalEdge> es;\n        for (int i=0;i<m;++i) es.push_back({r(n),r(n),r(9)-4});\n\
    \        auto connect=[](std::vector<int>& id,int u,int v) {\n            const\
    \ int a=id[u],b=id[v];\n            if (a==b) return false;\n            for (int&\
    \ x:id) if (x==a) x=b;\n            return true;\n        };\n        std::vector<int>\
    \ initial(n);\n        std::iota(initial.begin(),initial.end(),0);\n        auto\
    \ all=initial;\n        int components=n;\n        for (auto e:es) components-=int(connect(all,e.u,e.v));\n\
    \        std::int64_t weight=std::numeric_limits<std::int64_t>::max();\n     \
    \   int count=0;\n        for (unsigned mask=0;mask<(1u<<m);++mask) if (std::popcount(mask)==n-components)\
    \ {\n            auto id=initial;\n            std::int64_t sum=0;\n         \
    \   bool forest=true;\n            for (int i=0;i<m;++i) if (mask&(1u<<i)) {\n\
    \                const auto e=es[i];\n                if (!connect(id,e.u,e.v))\
    \ { forest=false; break; }\n                sum+=e.weight;\n            }\n  \
    \          if (!forest) continue;\n            if (sum<weight) { weight=sum; count=0;\
    \ }\n            if (sum==weight) ++count;\n        }\n        const auto a=count_minimum_spanning_forests<ModInt<998244353>>(n,es);\n\
    \        const auto b=count_minimum_spanning_forests<ModInt<2>>(n,es);\n     \
    \   assert(a.count.value()==unsigned(count) && a.components==components);\n  \
    \      assert(b.count.value()==unsigned(count%2) && b.components==components);\n\
    \    }\n    {\n        std::vector<KruskalEdge> g;\n        const int n=130;\n\
    \        for (int a=0;a<n;++a) for (int b=0;b<a;++b) g.push_back({a,b,std::numeric_limits<std::int64_t>::min()});\n\
    \        using Field=ModInt<998244353>;\n        assert(count_minimum_spanning_forests<Field>(n,g).count==Field(n).pow(n-2));\n\
    \    }\n    for (int rep=0;rep<1150;++rep) {\n        const int n=r(10);\n   \
    \     std::vector<P> es;\n        std::vector<std::vector<bool>> reach(n,std::vector<bool>(n));\n\
    \        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(3)==0) {\n      \
    \      es.emplace_back(u,v); reach[u][v]=true;\n        }\n        for (int k=0;k<n;++k)\
    \ for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n            if (reach[u][k] &&\
    \ reach[k][v]) reach[u][v]=true;\n        int maximum=0;\n        for (unsigned\
    \ mask=0;mask<(1u<<n);++mask) {\n            bool good=true;\n            for\
    \ (int u=0;u<n;++u) if (mask&(1u<<u))\n                for (int v=u+1;v<n;++v)\
    \ if ((mask&(1u<<v)) && reach[u][v]) good=false;\n            if (good) maximum=std::max(maximum,std::popcount(mask));\n\
    \        }\n        const auto a=decompose_reachability_poset(n,es);\n       \
    \ assert(int(a.chains.size())==maximum && int(a.maximum_antichain.size())==maximum);\n\
    \        std::vector<bool> seen(n);\n        for (const auto& c:a.chains) for\
    \ (std::size_t i=0;i<c.size();++i) {\n            assert(!seen[c[i]]); seen[c[i]]=true;\n\
    \            if (i) assert(reach[c[i-1]][c[i]]);\n        }\n        assert(std::all_of(seen.begin(),seen.end(),[](bool\
    \ x){return x;}));\n        for (int u:a.maximum_antichain) for (int v:a.maximum_antichain)\n\
    \            assert(!reach[u][v] && !reach[v][u]);\n    }\n    for (int rep=0;rep<1200;++rep)\
    \ {\n        const int n=r(11);\n        std::vector<P> es;\n        std::vector<unsigned>\
    \ a(n);\n        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(4)>r(4))\
    \ {\n            es.emplace_back(u,v); a[u]|=1u<<v; a[v]|=1u<<u;\n           \
    \ if (r(5)==0) es.emplace_back(v,u); // Parallel inputs do not change coloring.\n\
    \        }\n        const unsigned all=(1u<<n)-1;\n        std::vector<bool> independent(1u<<n);\
    \ independent[0]=true;\n        std::vector<int> dp(1u<<n,n);\n        dp[0]=0;\n\
    \        for (unsigned mask=1;mask<=all;++mask) {\n            const unsigned\
    \ bit=mask&-mask;\n            const int x=std::countr_zero(bit);\n          \
    \  independent[mask]=independent[mask^bit] && !(a[x]&mask);\n            for (unsigned\
    \ sub=mask;sub;sub=(sub-1)&mask)\n                if ((sub&bit) && independent[sub])\
    \ dp[mask]=std::min(dp[mask],dp[mask^sub]+1);\n        }\n        check_coloring(n,es,dp[all]);\n\
    \    }\n    {\n        const int n=63;\n        std::vector<P> odd,clique;\n \
    \       for (int u=0;u<n;++u) {\n            odd.emplace_back(u,(u+1)%n);\n  \
    \          for (int v=0;v<u;++v) clique.emplace_back(u,v);\n        }\n      \
    \  check_coloring(n,odd,3);\n        check_coloring(n,clique,n);\n    }\n}\n"
  dependsOn:
  - daily/graph/ExactGraphColoring.hpp
  - daily/graph/MinimumSpanningForestCount.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/graph/PosetChainDecomposition.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/DAGReachability.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_graph_optimal_certificates.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_optimal_certificates.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_optimal_certificates.cpp
- /library/tests/daily_graph_optimal_certificates.cpp.html
title: tests/daily_graph_optimal_certificates.cpp
---
