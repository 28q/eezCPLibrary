---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/CapacitatedStableMatching.hpp
    title: "\u5B9A\u54E1\u4ED8\u304D\u4E8C\u90E8\u5B89\u5B9A\u30DE\u30C3\u30C1\u30F3\
      \u30B0 (CapacitatedStableMatching)"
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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/CapacitatedStableMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CapacitatedStableMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CapacitatedStableMatching {\n    std::vector<int>\
    \ resident_match;\n    std::vector<std::vector<int>> assigned;\n};\n\ninline CapacitatedStableMatching\
    \ capacitated_stable_matching(\n    std::span<const std::vector<int>> resident_preference,\n\
    \    std::span<const std::vector<int>> facility_preference,\n    std::span<const\
    \ std::size_t> capacity) {\n    using Id=std::size_t;\n    using Entry=std::pair<int,int>;\n\
    \    constexpr Id limit=std::numeric_limits<int>::max();\n    if(resident_preference.size()>limit\
    \ || facility_preference.size()>limit)\n        throw std::length_error(\"capacitated\
    \ matching size\");\n    const int nr=static_cast<int>(resident_preference.size()),nf=static_cast<int>(facility_preference.size());\n\
    \    if(capacity.size()!=Id(nf)) throw std::invalid_argument(\"wrong capacity\
    \ count\");\n    std::vector<int> stamp(nf,-1);\n    for(int r=0;r<nr;++r) for(int\
    \ f:resident_preference[r]) {\n        if(f<0 || f>=nf) throw std::out_of_range(\"\
    resident preference\");\n        if(stamp[f]==r) throw std::invalid_argument(\"\
    duplicate resident preference\");\n        stamp[f]=r;\n    }\n    std::vector<std::vector<Entry>>\
    \ rank(nf);\n    stamp.assign(nr,-1);\n    for(int f=0;f<nf;++f) {\n        auto&\
    \ table=rank[f];\n        table.reserve(facility_preference[f].size());\n    \
    \    for(int r:facility_preference[f]) {\n            if(r<0 || r>=nr) throw std::out_of_range(\"\
    facility preference\");\n            if(stamp[r]==f) throw std::invalid_argument(\"\
    duplicate facility preference\");\n            stamp[r]=f;\n            table.emplace_back(r,static_cast<int>(table.size()));\n\
    \        }\n        std::sort(table.begin(),table.end());\n    }\n    std::vector<std::priority_queue<Entry>>\
    \ accepted(nf);\n    std::vector<Id> cursor(nr);\n    std::queue<int> free;\n\
    \    for(int r=0;r<nr;++r) free.push(r);\n    CapacitatedStableMatching result{std::vector<int>(nr,-1),std::vector<std::vector<int>>(nf)};\n\
    \    while(!free.empty()) {\n        const int r=free.front();free.pop();\n  \
    \      while(cursor[r]<resident_preference[r].size()) {\n            const int\
    \ f=resident_preference[r][cursor[r]++];\n            if(!capacity[f]) continue;\n\
    \            const auto it=std::lower_bound(rank[f].begin(),rank[f].end(),Entry{r,-1});\n\
    \            if(it==rank[f].end() || it->first!=r) continue;\n            auto&\
    \ holder=accepted[f];\n            if(holder.size()==capacity[f]) {\n        \
    \        if(it->second>=holder.top().first) continue;\n                const int\
    \ drop=holder.top().second;\n                holder.pop();result.resident_match[drop]=-1;free.push(drop);\n\
    \            }\n            holder.emplace(it->second,r);result.resident_match[r]=f;\n\
    \            break;\n        }\n    }\n    for(int f=0;f<nf;++f) {\n        while(!accepted[f].empty())\
    \ {\n            result.assigned[f].push_back(accepted[f].top().second);accepted[f].pop();\n\
    \        }\n        std::reverse(result.assigned[f].begin(),result.assigned[f].end());\n\
    \    }\n    return result;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html\n\
    #line 2 \"daily/graph/arborescence_weights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html\n\
    #line 4 \"daily/graph/arborescence_weights.hpp\"\n#include <tuple>\n#line 2 \"\
    daily/math/maximal_minors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n\
    #line 4 \"daily/math/maximal_minors.hpp\"\n#include <numeric>\n#line 8 \"daily/math/maximal_minors.hpp\"\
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
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 5 \"tests/daily_capacity_and_euler.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_capacity_and_euler.cpp\"\n#include\
    \ <random>\n#line 11 \"tests/daily_capacity_and_euler.cpp\"\nusing namespace eez::daily;\n\
    \nint main() {\n    std::mt19937 gen(135791);\n    auto r=[&](unsigned bound)\
    \ {return static_cast<int>(gen()%bound);};\n    for(int it=0;it<2600;++it) {\n\
    \        const int nr=r(7),nf=r(5),inf=100;\n        std::vector<std::vector<int>>\
    \ residents(nr),facilities(nf);\n        std::vector<std::vector<int>> left_rank(nr,std::vector<int>(nf,inf)),\n\
    \                                      right_rank(nf,std::vector<int>(nr,inf));\n\
    \        auto list=[&](int n) {\n            std::vector<int> out(n);\n      \
    \      std::iota(out.begin(),out.end(),0);\n            std::shuffle(out.begin(),out.end(),gen);\n\
    \            out.resize(r(n+1));\n            return out;\n        };\n      \
    \  for(int a=0;a<nr;++a) {\n            residents[a]=list(nf);\n            for(int\
    \ b=0;b<static_cast<int>(residents[a].size());++b) left_rank[a][residents[a][b]]=b;\n\
    \        }\n        for(int a=0;a<nf;++a) {\n            facilities[a]=list(nr);\n\
    \            for(int b=0;b<static_cast<int>(facilities[a].size());++b) right_rank[a][facilities[a][b]]=b;\n\
    \        }\n        std::vector<std::size_t> cap(nf);\n        for(auto& x:cap)\
    \ x=r(4);\n        auto stable=[&](const std::vector<int>& assignment) {\n   \
    \         std::vector<std::size_t> count(nf);\n            std::vector<int> worst(nf,-1);\n\
    \            for(int a=0;a<nr;++a) if(int f=assignment[a];f>=0) {\n          \
    \      if(left_rank[a][f]==inf || right_rank[f][a]==inf || ++count[f]>cap[f])\
    \ return false;\n                worst[f]=std::max(worst[f],right_rank[f][a]);\n\
    \            }\n            for(int a=0;a<nr;++a) {\n                const int\
    \ current=assignment[a]<0?inf:left_rank[a][assignment[a]];\n                for(int\
    \ f=0;f<nf;++f) if(left_rank[a][f]<current && right_rank[f][a]<inf &&\n      \
    \              (count[f]<cap[f] || right_rank[f][a]<worst[f])) return false;\n\
    \            }\n            return true;\n        };\n        const auto got=capacitated_stable_matching(residents,facilities,cap);\n\
    \        assert(stable(got.resident_match));\n        std::vector<int> membership(nr,-1);\n\
    \        for(int f=0;f<nf;++f) {\n            int before=-1;\n            assert(got.assigned[f].size()<=cap[f]);\n\
    \            for(int a:got.assigned[f]) {\n                assert(membership[a]==-1\
    \ && before<right_rank[f][a]);\n                membership[a]=f;before=right_rank[f][a];\n\
    \            }\n        }\n        assert(membership==got.resident_match);\n \
    \       std::vector<int> trial(nr),best(nr,inf);\n        auto exhaustive=[&](auto\
    \ self,int a)->void {\n            if(a==nr) {\n                if(stable(trial))\
    \ for(int i=0;i<nr;++i) {\n                    const int p=trial[i]<0?inf:left_rank[i][trial[i]];\n\
    \                    best[i]=std::min(best[i],p);\n                }\n       \
    \         return;\n            }\n            trial[a]=-1;self(self,a+1);\n  \
    \          for(int f:residents[a]) if(right_rank[f][a]!=inf) {trial[a]=f;self(self,a+1);}\n\
    \        };\n        exhaustive(exhaustive,0);\n        for(int a=0;a<nr;++a)\
    \ {\n            const int f=got.resident_match[a];\n            assert(best[a]==(f<0?inf:left_rank[a][f]));\n\
    \        }\n    }\n    using F=ModInt<998244353>;\n    using F2=ModInt<2>;\n \
    \   for(int it=0;it<2400;++it) {\n        const int n=1+r(6),m=r(9);\n       \
    \ std::vector<std::pair<int,int>> e;\n        if(it%2 || !m) for(int i=0;i<m;++i)\
    \ e.emplace_back(r(n),r(n));\n        else {\n            const int start=r(n);\n\
    \            int a=start;\n            for(int i=0;i<m;++i) {\n              \
    \  const int b=i+1==m?start:r(n);\n                e.emplace_back(a,b);a=b;\n\
    \            }\n            std::shuffle(e.begin(),e.end(),gen);\n        }\n\
    \        auto count=[&](auto self,int root,int a,unsigned used)->int {\n     \
    \       if(used==(1U<<m)-1) return a==root;\n            int ways=0;\n       \
    \     for(int i=0;i<m;++i) if(!(used>>i&1U) && e[i].first==a)\n              \
    \  ways+=self(self,root,e[i].second,used|(1U<<i));\n            return ways;\n\
    \        };\n        const int cyclic=m?count(count,e[0].first,e[0].second,1):1;\n\
    \        auto actual=count_directed_euler_circuits<F>(n,e);\n        auto parity=count_directed_euler_circuits<F2>(n,e);\n\
    \        assert(actual.exists==(cyclic>0));\n        assert(parity.exists==actual.exists);\n\
    \        assert(actual.cyclic==F(cyclic) && parity.cyclic==F2(cyclic));\n    \
    \    for(int s=0;s<n;++s) {\n            const int expect=count(count,s,s,0);\n\
    \            assert(actual.by_start[s]==F(expect) && parity.by_start[s]==F2(expect));\n\
    \        }\n    }\n    assert(count_directed_euler_circuits<F>(0,{}).cyclic==F(1));\n\
    \    const std::vector<std::vector<int>> prefs{ {0}, {0} }, facilities{ {1,0}\
    \ };\n    const std::vector<std::size_t> enormous{std::numeric_limits<std::size_t>::max()};\n\
    \    assert(capacitated_stable_matching(prefs,facilities,enormous).assigned[0].size()==2);\n\
    }\n"
  code: "#include \"../daily/graph/CapacitatedStableMatching.hpp\"\n#include \"../daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstddef>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <vector>\nusing namespace eez::daily;\n\nint main() {\n    std::mt19937\
    \ gen(135791);\n    auto r=[&](unsigned bound) {return static_cast<int>(gen()%bound);};\n\
    \    for(int it=0;it<2600;++it) {\n        const int nr=r(7),nf=r(5),inf=100;\n\
    \        std::vector<std::vector<int>> residents(nr),facilities(nf);\n       \
    \ std::vector<std::vector<int>> left_rank(nr,std::vector<int>(nf,inf)),\n    \
    \                                  right_rank(nf,std::vector<int>(nr,inf));\n\
    \        auto list=[&](int n) {\n            std::vector<int> out(n);\n      \
    \      std::iota(out.begin(),out.end(),0);\n            std::shuffle(out.begin(),out.end(),gen);\n\
    \            out.resize(r(n+1));\n            return out;\n        };\n      \
    \  for(int a=0;a<nr;++a) {\n            residents[a]=list(nf);\n            for(int\
    \ b=0;b<static_cast<int>(residents[a].size());++b) left_rank[a][residents[a][b]]=b;\n\
    \        }\n        for(int a=0;a<nf;++a) {\n            facilities[a]=list(nr);\n\
    \            for(int b=0;b<static_cast<int>(facilities[a].size());++b) right_rank[a][facilities[a][b]]=b;\n\
    \        }\n        std::vector<std::size_t> cap(nf);\n        for(auto& x:cap)\
    \ x=r(4);\n        auto stable=[&](const std::vector<int>& assignment) {\n   \
    \         std::vector<std::size_t> count(nf);\n            std::vector<int> worst(nf,-1);\n\
    \            for(int a=0;a<nr;++a) if(int f=assignment[a];f>=0) {\n          \
    \      if(left_rank[a][f]==inf || right_rank[f][a]==inf || ++count[f]>cap[f])\
    \ return false;\n                worst[f]=std::max(worst[f],right_rank[f][a]);\n\
    \            }\n            for(int a=0;a<nr;++a) {\n                const int\
    \ current=assignment[a]<0?inf:left_rank[a][assignment[a]];\n                for(int\
    \ f=0;f<nf;++f) if(left_rank[a][f]<current && right_rank[f][a]<inf &&\n      \
    \              (count[f]<cap[f] || right_rank[f][a]<worst[f])) return false;\n\
    \            }\n            return true;\n        };\n        const auto got=capacitated_stable_matching(residents,facilities,cap);\n\
    \        assert(stable(got.resident_match));\n        std::vector<int> membership(nr,-1);\n\
    \        for(int f=0;f<nf;++f) {\n            int before=-1;\n            assert(got.assigned[f].size()<=cap[f]);\n\
    \            for(int a:got.assigned[f]) {\n                assert(membership[a]==-1\
    \ && before<right_rank[f][a]);\n                membership[a]=f;before=right_rank[f][a];\n\
    \            }\n        }\n        assert(membership==got.resident_match);\n \
    \       std::vector<int> trial(nr),best(nr,inf);\n        auto exhaustive=[&](auto\
    \ self,int a)->void {\n            if(a==nr) {\n                if(stable(trial))\
    \ for(int i=0;i<nr;++i) {\n                    const int p=trial[i]<0?inf:left_rank[i][trial[i]];\n\
    \                    best[i]=std::min(best[i],p);\n                }\n       \
    \         return;\n            }\n            trial[a]=-1;self(self,a+1);\n  \
    \          for(int f:residents[a]) if(right_rank[f][a]!=inf) {trial[a]=f;self(self,a+1);}\n\
    \        };\n        exhaustive(exhaustive,0);\n        for(int a=0;a<nr;++a)\
    \ {\n            const int f=got.resident_match[a];\n            assert(best[a]==(f<0?inf:left_rank[a][f]));\n\
    \        }\n    }\n    using F=ModInt<998244353>;\n    using F2=ModInt<2>;\n \
    \   for(int it=0;it<2400;++it) {\n        const int n=1+r(6),m=r(9);\n       \
    \ std::vector<std::pair<int,int>> e;\n        if(it%2 || !m) for(int i=0;i<m;++i)\
    \ e.emplace_back(r(n),r(n));\n        else {\n            const int start=r(n);\n\
    \            int a=start;\n            for(int i=0;i<m;++i) {\n              \
    \  const int b=i+1==m?start:r(n);\n                e.emplace_back(a,b);a=b;\n\
    \            }\n            std::shuffle(e.begin(),e.end(),gen);\n        }\n\
    \        auto count=[&](auto self,int root,int a,unsigned used)->int {\n     \
    \       if(used==(1U<<m)-1) return a==root;\n            int ways=0;\n       \
    \     for(int i=0;i<m;++i) if(!(used>>i&1U) && e[i].first==a)\n              \
    \  ways+=self(self,root,e[i].second,used|(1U<<i));\n            return ways;\n\
    \        };\n        const int cyclic=m?count(count,e[0].first,e[0].second,1):1;\n\
    \        auto actual=count_directed_euler_circuits<F>(n,e);\n        auto parity=count_directed_euler_circuits<F2>(n,e);\n\
    \        assert(actual.exists==(cyclic>0));\n        assert(parity.exists==actual.exists);\n\
    \        assert(actual.cyclic==F(cyclic) && parity.cyclic==F2(cyclic));\n    \
    \    for(int s=0;s<n;++s) {\n            const int expect=count(count,s,s,0);\n\
    \            assert(actual.by_start[s]==F(expect) && parity.by_start[s]==F2(expect));\n\
    \        }\n    }\n    assert(count_directed_euler_circuits<F>(0,{}).cyclic==F(1));\n\
    \    const std::vector<std::vector<int>> prefs{ {0}, {0} }, facilities{ {1,0}\
    \ };\n    const std::vector<std::size_t> enormous{std::numeric_limits<std::size_t>::max()};\n\
    \    assert(capacitated_stable_matching(prefs,facilities,enormous).assigned[0].size()==2);\n\
    }\n"
  dependsOn:
  - daily/graph/CapacitatedStableMatching.hpp
  - daily/graph/DirectedEulerCircuitCount.hpp
  - daily/graph/arborescence_weights.hpp
  - daily/math/maximal_minors.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_capacity_and_euler.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_capacity_and_euler.cpp
layout: document
redirect_from:
- /library/tests/daily_capacity_and_euler.cpp
- /library/tests/daily_capacity_and_euler.cpp.html
title: tests/daily_capacity_and_euler.cpp
---
