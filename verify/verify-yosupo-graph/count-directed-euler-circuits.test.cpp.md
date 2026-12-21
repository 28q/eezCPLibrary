---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DirectedEulerCircuitCount.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u30AA\u30A4\u30E9\u30FC\u9589\u8DEF\
      \u6570 (DirectedEulerCircuitCount)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/arborescence_weights.hpp
    title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\
      \u6728\u306E\u91CD\u307F\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/maximal_minors.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\
      \u62EC\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/counting_eulerian_circuits
    links:
    - https://judge.yosupo.jp/problem/counting_eulerian_circuits
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/counting_eulerian_circuits\"\
    \n#line 2 \"daily/graph/DirectedEulerCircuitCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html\n\
    #line 2 \"daily/graph/arborescence_weights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    #line 2 \"daily/math/maximal_minors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#line 8 \"daily/math/maximal_minors.hpp\"\
    \n\nnamespace eez::daily {\n// m x (m+1) over a field: entry j = (-1)^(m+j) det(A\
    \ without column j).\ntemplate<class F>\nstd::vector<F> signed_maximal_minors(std::vector<std::vector<F>>\
    \ a) {\n    using std::size_t;\n    const size_t m = a.size();\n    for (const\
    \ auto& row : a)\n        if (row.size() != m + 1) throw std::invalid_argument(\"\
    expected m x (m+1)\");\n    std::vector<size_t> col(m + 1);\n    std::iota(col.begin(),\
    \ col.end(), size_t{0});\n    std::vector<F> y(m + 1, F(0));\n    F det(1);\n\
    \    for (size_t i = 0; i < m; ++i) {\n        size_t p = i;\n        while (p\
    \ <= m && a[i][p] == F(0)) ++p;\n        if (p > m) return y; // dependent rows:\
    \ all maximal minors vanish\n        if (p != i) {\n            for (auto& row\
    \ : a) std::swap(row[i], row[p]);\n            std::swap(col[i], col[p]);\n  \
    \          det = F(0) - det;\n        }\n        det *= a[i][i];\n        const\
    \ F inv = a[i][i].inv();\n        for (size_t j = i + 1; j <= m; ++j) a[i][j]\
    \ *= inv;\n        for (size_t k = i + 1; k < m; ++k)\n            if (!(a[k][i]\
    \ == F(0)))\n                for (size_t j = i + 1; j <= m; ++j) a[k][j] -= a[k][i]\
    \ * a[i][j];\n    }\n    // Ay = 0; the minor at the one free column fixes the\
    \ scale.\n    y[col[m]] = det;\n    for (size_t i = m; i-- > 0;)\n        for\
    \ (size_t j = i + 1; j <= m; ++j) y[col[i]] -= a[i][j] * y[col[j]];\n    return\
    \ y;\n}\n} // namespace eez::daily\n#line 8 \"daily/graph/arborescence_weights.hpp\"\
    \n\nnamespace eez::daily {\n// Sum of products of edge weights over spanning trees\
    \ directed toward each root.\ntemplate<class F>\nstd::vector<F> arborescence_weights(int\
    \ n, const std::vector<std::tuple<int, int, F>>& edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n    // Transposed out-Laplacian\
    \ without its last row.\n    std::vector<std::vector<F>> a(n ? n - 1 : 0, std::vector<F>(n,\
    \ F(0)));\n    for (const auto& [u, v, w] : edges) {\n        if (u < 0 || u >=\
    \ n || v < 0 || v >= n) throw std::invalid_argument(\"invalid endpoint\");\n \
    \       if (u == v) continue;\n        if (u < n - 1) a[u][u] += w;\n        if\
    \ (v < n - 1) a[v][u] -= w;\n    }\n    if (!n) return {};\n    return signed_maximal_minors(std::move(a));\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n#include <limits>\n#include <span>\n#line 11 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class F>\nstruct DirectedEulerCircuitCount\
    \ {\n    bool exists;\n    F cyclic;\n    std::vector<F> by_start;\n};\n\n// The\
    \ edges are labelled by their input indices, including parallel edges and loops.\n\
    template<class F>\nDirectedEulerCircuitCount<F> count_directed_euler_circuits(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    if(n<0) throw std::invalid_argument(\"\
    negative directed Euler size\");\n    if(edges.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed Euler edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    std::vector<int> out(n),in(n),active(n,-1);\n    for(auto [u,v]:edges)\
    \ {\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"directed\
    \ Euler edge endpoint\");\n        ++out[u];++in[v];adj[u].push_back(v);\n   \
    \ }\n    DirectedEulerCircuitCount<F> result{false,F(0),std::vector<F>(n,F(0))};\n\
    \    if(edges.empty()) return {true,F(1),std::vector<F>(n,F(1))};\n    if(out!=in)\
    \ return result;\n    // For a balanced digraph, reaching the entire support implies\
    \ strong connectivity.\n    const int root=edges.front().first;\n    std::vector<int>\
    \ order{root};\n    active[root]=0;\n    for(std::size_t i=0;i<order.size();++i)\
    \ for(int v:adj[order[i]]) if(active[v]<0) {\n        active[v]=static_cast<int>(order.size());\n\
    \        order.push_back(v);\n    }\n    for(int v=0;v<n;++v) if(out[v] && active[v]<0)\
    \ return result;\n    std::vector<std::tuple<int,int,F>> compact;\n    compact.reserve(edges.size());\n\
    \    for(auto [u,v]:edges) if(u!=v) compact.emplace_back(active[u],active[v],F(1));\n\
    \    const auto tree=arborescence_weights(static_cast<int>(order.size()),compact);\n\
    \    F factorial_product(1);\n    for(int u:order) for(int k=2;k<out[u];++k) factorial_product*=F(k);\n\
    \    result.exists=true;\n    result.cyclic=tree[0]*factorial_product;\n    for(int\
    \ u:order) result.by_start[u]=result.cyclic*F(out[u]);\n    return result;\n}\n\
    \n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if(!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<std::pair<int,int>> edges(m);\n    for(auto& [a,b]:edges) std::cin>>a>>b;\n\
    \    using F=eez::daily::ModInt<998244353>;\n    std::cout<<eez::daily::count_directed_euler_circuits<F>(n,edges).cyclic.value()<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/counting_eulerian_circuits\"\
    \n#include \"../../daily/graph/DirectedEulerCircuitCount.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if(!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<std::pair<int,int>> edges(m);\n    for(auto& [a,b]:edges) std::cin>>a>>b;\n\
    \    using F=eez::daily::ModInt<998244353>;\n    std::cout<<eez::daily::count_directed_euler_circuits<F>(n,edges).cyclic.value()<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/graph/DirectedEulerCircuitCount.hpp
  - daily/graph/arborescence_weights.hpp
  - daily/math/maximal_minors.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
- /verify/verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp.html
title: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
---
