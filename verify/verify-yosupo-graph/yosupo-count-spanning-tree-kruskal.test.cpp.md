---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MinimumSpanningForestCount.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u68EE\u306E\u500B\u6570"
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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/counting_spanning_tree_undirected
    links:
    - https://judge.yosupo.jp/problem/counting_spanning_tree_undirected
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/counting_spanning_tree_undirected\"\
    \n#line 2 \"daily/graph/MinimumSpanningForestCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumSpanningForestCount.hpp.html\n\
    #line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<eez::daily::KruskalEdge> edges(m);\n    for (auto& e:edges) {\
    \ std::cin>>e.u>>e.v; e.weight=0; }\n    using Field=eez::daily::ModInt<998244353>;\n\
    \    const auto result=eez::daily::count_minimum_spanning_forests<Field>(n,edges);\n\
    \    std::cout<<(result.components==1 ? result.count.value() : 0)<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/counting_spanning_tree_undirected\"\
    \n#include \"../../daily/graph/MinimumSpanningForestCount.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<eez::daily::KruskalEdge> edges(m);\n    for (auto& e:edges) {\
    \ std::cin>>e.u>>e.v; e.weight=0; }\n    using Field=eez::daily::ModInt<998244353>;\n\
    \    const auto result=eez::daily::count_minimum_spanning_forests<Field>(n,edges);\n\
    \    std::cout<<(result.components==1 ? result.count.value() : 0)<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/MinimumSpanningForestCount.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
---
