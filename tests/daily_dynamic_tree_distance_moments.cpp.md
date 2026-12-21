---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/DynamicTreeDistanceMoments.hpp
    title: "\u9802\u70B9\u91CD\u307F\u306E\u66F4\u65B0\u3068\u68EE\u306E\u8DDD\u96E2\
      \u30E2\u30FC\u30E1\u30F3\u30C8 (DynamicTreeDistanceMoments)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeDistanceMoments.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\
    \n#include <cstddef>\n#line 9 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\n\n\
    namespace eez::daily {\ntemplate<class T>\nstruct TreeDistanceMomentQuery { T\
    \ weight=T(0),distance=T(0),squared_distance=T(0); };\n\ntemplate<class T>\nclass\
    \ DynamicTreeDistanceMoments {\n    using Moment=TreeDistanceMomentQuery<T>;\n\
    \    CentroidDecomposition decomposition_;\n    std::vector<T> weight_;\n    std::vector<Moment>\
    \ all_,branch_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<std::size_t>(v)>=weight_.size())\n\
    \            throw std::out_of_range(\"dynamic tree distance moment vertex\");\n\
    \    }\n    static void accumulate(Moment& a,const Moment& x) {\n        a.weight=a.weight+x.weight;\n\
    \        a.distance=a.distance+x.distance;\n        a.squared_distance=a.squared_distance+x.squared_distance;\n\
    \    }\n    void apply(int v,const T& delta) {\n        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c])\
    \ {\n            const T d(decomposition_.dist[v][decomposition_.level[c]]);\n\
    \            const T first=delta*d;\n            const Moment x{delta,first,first*d};\n\
    \            accumulate(all_[c],x);\n            // Store this branch's moments\
    \ measured from its parent's centroid.\n            if(child>=0) accumulate(branch_[child],x);\n\
    \        }\n    }\n\npublic:\n    DynamicTreeDistanceMoments(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                               std::span<const T>\
    \ initial={})\n        :decomposition_(n,edges,true),weight_(n,T(0)),all_(n),branch_(n)\
    \ {\n        if(!initial.empty() && initial.size()!=weight_.size())\n        \
    \    throw std::invalid_argument(\"dynamic tree distance moment initial size\"\
    );\n        if(!initial.empty()) for(int v=0;v<n;++v) {weight_[v]=initial[v];apply(v,initial[v]);}\n\
    \    }\n\n    T weight(int v) const {check(v);return weight_[v];}\n    void add_weight(int\
    \ v,T delta) {\n        check(v);weight_[v]=weight_[v]+delta;apply(v,delta);\n\
    \    }\n    void set_weight(int v,T next) {\n        check(v);add_weight(v,next-weight_[v]);\n\
    \    }\n\n    Moment query(int v) const {\n        check(v);\n        Moment answer;\n\
    \        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c]) {\n   \
    \         const T d(decomposition_.dist[v][decomposition_.level[c]]);\n      \
    \      auto [w,first,second]=all_[c];\n            if(child>=0) {\n          \
    \      w=w-branch_[child].weight;\n                first=first-branch_[child].distance;\n\
    \                second=second-branch_[child].squared_distance;\n            }\n\
    \            // Remaining vertices are separated by c, so their distance is d\
    \ + d(c,u).\n            answer.weight=answer.weight+w;\n            answer.distance=answer.distance+first+d*w;\n\
    \            answer.squared_distance=answer.squared_distance+second+T(2)*d*first+d*d*w;\n\
    \        }\n        return answer;\n    }\n};\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_dynamic_tree_distance_moments.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_dynamic_tree_distance_moments.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_dynamic_tree_distance_moments.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    using I=std::int64_t;\n   \
    \ using F=ModInt<101>;\n    std::mt19937 gen(926451);\n    auto r=[&](unsigned\
    \ n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<2200;++it) {\n \
    \       const int n=1+r(34);\n        std::vector<std::pair<int,int>> edges;\n\
    \        std::vector<std::vector<int>> g(n);\n        std::vector<I> w(n);\n \
    \       std::vector<F> init(n);\n        for(int i=0;i<n;++i) {\n            if(i\
    \ && r(5)) {\n                int p=r(i);\n                edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);\n\
    \            }\n            w[i]=r(45)-22;init[i]=F(w[i]);\n        }\n      \
    \  DynamicTreeDistanceMoments<I> plain(n,edges,w);\n        DynamicTreeDistanceMoments<F>\
    \ mod(n,edges,init);\n        for(int update=0;update<35;++update) {\n       \
    \     const int i=r(n);\n            const I delta=r(81)-40;\n            if(r(2))\
    \ {\n                plain.add_weight(i,delta);mod.add_weight(i,F(delta));w[i]+=delta;\n\
    \            } else {\n                plain.set_weight(i,delta);mod.set_weight(i,F(delta));w[i]=delta;\n\
    \            }\n            assert(plain.weight(i)==w[i] && mod.weight(i)==F(w[i]));\n\
    \            for(int trial=0;trial<3;++trial) {\n                const int src=r(n);\n\
    \                std::vector<int> dist(n,-1),q{src};dist[src]=0;\n           \
    \     I mass=0,first=0,second=0;\n                for(std::size_t j=0;j<q.size();++j)\
    \ {\n                    const int u=q[j],d=dist[u];\n                    mass+=w[u];first+=w[u]*d;second+=w[u]*d*d;\n\
    \                    for(int v:g[u]) if(dist[v]<0) {dist[v]=d+1;q.push_back(v);}\n\
    \                }\n                const auto a=plain.query(src);\n         \
    \       const auto b=mod.query(src);\n                assert(a.weight==mass &&\
    \ a.distance==first && a.squared_distance==second);\n                assert(b.weight==F(mass)\
    \ && b.distance==F(first) && b.squared_distance==F(second));\n            }\n\
    \        }\n    }\n    constexpr I n=120000;\n    std::vector<I> mass(n,1);\n\
    \    std::vector<std::pair<int,int>> chain;\n    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n\
    \    DynamicTreeDistanceMoments<I> line(n,chain,mass);\n    line.set_weight(n-1,-2);\n\
    \    const auto a=line.query(0);\n    assert(a.weight==n-3 && a.distance==n*(n-1)/2-3*(n-1));\n\
    \    assert(a.squared_distance==n*(n-1)*(2*n-1)/6-3*(n-1)*(n-1));\n    DynamicTreeDistanceMoments<I>\
    \ zero(1,{});\n    assert(zero.query(0).weight==0);\n    try { (void)zero.query(1);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/tree/DynamicTreeDistanceMoments.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nint main() {\n    using I=std::int64_t;\n    using F=ModInt<101>;\n    std::mt19937\
    \ gen(926451);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<2200;++it) {\n        const int n=1+r(34);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<std::vector<int>> g(n);\n        std::vector<I>\
    \ w(n);\n        std::vector<F> init(n);\n        for(int i=0;i<n;++i) {\n   \
    \         if(i && r(5)) {\n                int p=r(i);\n                edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);\n\
    \            }\n            w[i]=r(45)-22;init[i]=F(w[i]);\n        }\n      \
    \  DynamicTreeDistanceMoments<I> plain(n,edges,w);\n        DynamicTreeDistanceMoments<F>\
    \ mod(n,edges,init);\n        for(int update=0;update<35;++update) {\n       \
    \     const int i=r(n);\n            const I delta=r(81)-40;\n            if(r(2))\
    \ {\n                plain.add_weight(i,delta);mod.add_weight(i,F(delta));w[i]+=delta;\n\
    \            } else {\n                plain.set_weight(i,delta);mod.set_weight(i,F(delta));w[i]=delta;\n\
    \            }\n            assert(plain.weight(i)==w[i] && mod.weight(i)==F(w[i]));\n\
    \            for(int trial=0;trial<3;++trial) {\n                const int src=r(n);\n\
    \                std::vector<int> dist(n,-1),q{src};dist[src]=0;\n           \
    \     I mass=0,first=0,second=0;\n                for(std::size_t j=0;j<q.size();++j)\
    \ {\n                    const int u=q[j],d=dist[u];\n                    mass+=w[u];first+=w[u]*d;second+=w[u]*d*d;\n\
    \                    for(int v:g[u]) if(dist[v]<0) {dist[v]=d+1;q.push_back(v);}\n\
    \                }\n                const auto a=plain.query(src);\n         \
    \       const auto b=mod.query(src);\n                assert(a.weight==mass &&\
    \ a.distance==first && a.squared_distance==second);\n                assert(b.weight==F(mass)\
    \ && b.distance==F(first) && b.squared_distance==F(second));\n            }\n\
    \        }\n    }\n    constexpr I n=120000;\n    std::vector<I> mass(n,1);\n\
    \    std::vector<std::pair<int,int>> chain;\n    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n\
    \    DynamicTreeDistanceMoments<I> line(n,chain,mass);\n    line.set_weight(n-1,-2);\n\
    \    const auto a=line.query(0);\n    assert(a.weight==n-3 && a.distance==n*(n-1)/2-3*(n-1));\n\
    \    assert(a.squared_distance==n*(n-1)*(2*n-1)/6-3*(n-1)*(n-1));\n    DynamicTreeDistanceMoments<I>\
    \ zero(1,{});\n    assert(zero.query(0).weight==0);\n    try { (void)zero.query(1);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/tree/DynamicTreeDistanceMoments.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_tree_distance_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_tree_distance_moments.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_tree_distance_moments.cpp
- /library/tests/daily_dynamic_tree_distance_moments.cpp.html
title: tests/daily_dynamic_tree_distance_moments.cpp
---
