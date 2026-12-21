---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/ArithmeticSubsequenceCounts.hpp
    title: "\u9577\u3055\u3054\u3068\u306E\u7B49\u5DEE\u90E8\u5206\u5217\u6570"
  - icon: ':warning:'
    path: daily/dp/WeightedNoncrossingMatching.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u975E\u4EA4\u5DEE\u30DE\u30C3\u30C1\u30F3\u30B0"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':warning:'
    path: daily/math/GaussLattice2D.hpp
    title: "\u4E8C\u6B21\u5143\u6574\u6570\u683C\u5B50\u306E\u6700\u77ED\u30FB\u6700\
      \u8FD1\u30D9\u30AF\u30C8\u30EB"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/SegmentedMultiplicativeValues.hpp
    title: "\u6574\u6570\u533A\u9593\u306E\u7D20\u56E0\u6570\u5206\u89E3\u3068\u4E57\
      \u6CD5\u7684\u95A2\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/SegmentedPrimeSieve.hpp
    title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\
      \u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/ArithmeticSubsequenceCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Entries are counts by length; subsequences at different\
    \ positions are distinct.\ntemplate<class T>\nstd::vector<T> arithmetic_subsequence_counts(std::span<const\
    \ std::int64_t> values) {\n    using I=std::size_t;\n    struct Edge { bool negative;std::uint64_t\
    \ magnitude;I to,from; };\n    const auto n=values.size();\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"arithmetic sequence too long\");\n    std::vector<T>\
    \ out(n+1,T{0});\n    out[0]=T{1};\n    if(!n) return out;\n    std::vector<Edge>\
    \ edges;\n    for(I i=0;i<n;++i) {\n        out[1]=out[1]+T{1};\n        for(I\
    \ j=0;j<i;++j) {\n            const auto a=values[i],b=values[j];\n          \
    \  const auto x=static_cast<std::uint64_t>(a),y=static_cast<std::uint64_t>(b);\n\
    \            edges.push_back({a<b,a<b?y-x:x-y,i,j});\n        }\n    }\n    std::sort(edges.begin(),edges.end(),[](const\
    \ Edge& a,const Edge& b) {\n        return std::tie(a.negative,a.magnitude,a.to,a.from)<std::tie(b.negative,b.magnitude,b.to,b.from);\n\
    \    });\n    std::vector<std::vector<T>> ways(n);\n    std::vector<I> active;\n\
    \    for(I l=0;l<edges.size();) {\n        I r=l;\n        for(;r<edges.size()\
    \ && edges[r].negative==edges[l].negative &&\n             edges[r].magnitude==edges[l].magnitude;++r)\
    \ {\n            const auto i=edges[r].to,j=edges[r].from;\n            auto&\
    \ to=ways[i];\n            const auto& from=ways[j];\n            if(to.empty())\
    \ active.push_back(i);\n            const auto size=std::max<I>(3,from.size()+1);\n\
    \            if(to.size()<size) to.resize(size,T{0});\n            to[2]=to[2]+T{1};\n\
    \            out[2]=out[2]+T{1};\n            for(I k=2;k<from.size();++k) {\n\
    \                to[k+1]=to[k+1]+from[k];\n                out[k+1]=out[k+1]+from[k];\n\
    \            }\n        }\n        for(auto i:active) ways[i].clear();\n     \
    \   active.clear();l=r;\n    }\n    return out;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html\n\
    #line 4 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n#include <functional>\n\
    #line 6 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n#include <optional>\n#line\
    \ 8 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n#include <utility>\n#line 10\
    \ \"daily/dp/WeightedNoncrossingMatching.hpp\"\n\nnamespace eez::daily {\ntemplate<class\
    \ T>\nstruct WeightedNoncrossingMatching {\n    T cost;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ pairs;\n};\n\n// Weight returns std::optional<T> for each pair i<j; nullopt\
    \ forbids that pair.\ntemplate<class T,class Weight,class Better=std::less<T>>\n\
    std::optional<WeightedNoncrossingMatching<T>> weighted_noncrossing_matching(\n\
    \    std::size_t n,Weight weight,bool perfect,const T& zero=T{0},Better better={})\
    \ {\n    using I=std::size_t;\n    if(n==std::numeric_limits<I>::max()) throw\
    \ std::length_error(\"matching interval too long\");\n    if(perfect && n%2) return\
    \ std::nullopt;\n    std::vector<std::vector<std::optional<T>>> cost(n,std::vector<std::optional<T>>(n));\n\
    \    for(I i=0;i<n;++i) for(I j=i+1;j<n;++j) cost[i][j]=weight(i,j);\n    std::vector<std::vector<std::optional<T>>>\
    \ dp(n+1,std::vector<std::optional<T>>(n+1));\n    std::vector<std::vector<I>>\
    \ pick(n+1,std::vector<I>(n+1,n));\n    for(I i=0;i<=n;++i) dp[i][i]=zero;\n \
    \   for(I len=1;len<=n;++len) {\n        if(perfect && len%2) continue;\n    \
    \    for(I l=0;l<=n-len;++l) {\n            const auto r=l+len;\n            if(!perfect)\
    \ dp[l][r]=dp[l+1][r];\n            for(auto j=l+1;j<r;j+=perfect?2:1) {\n   \
    \             if(!cost[l][j] || !dp[l+1][j] || !dp[j+1][r]) continue;\n      \
    \          const auto value=*cost[l][j]+*dp[l+1][j]+*dp[j+1][r];\n           \
    \     if(!dp[l][r] || better(value,*dp[l][r])) {\n                    dp[l][r]=value;pick[l][r]=j;\n\
    \                }\n            }\n        }\n    }\n    if(!dp[0][n]) return\
    \ std::nullopt;\n    WeightedNoncrossingMatching<T> out{*dp[0][n],{}};\n    std::vector<std::pair<I,I>>\
    \ pending{{0,n}};\n    while(!pending.empty()) {\n        const auto [l,r]=pending.back();\n\
    \        pending.pop_back();\n        if(l==r) continue;\n        const auto j=pick[l][r];\n\
    \        if(j==n) pending.push_back({l+1,r});\n        else {\n            out.pairs.push_back({l,j});\n\
    \            pending.push_back({j+1,r});\n            pending.push_back({l+1,j});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#include <bit>\n#line 8\
    \ \"daily/math/Factor64.hpp\"\n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\
    \n\nnamespace eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\n\
    inline constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31,\
    \ 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U\
    \ a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U\
    \ pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n\
    \        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U&\
    \ s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/math/GaussLattice2D.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/GaussLattice2D.hpp.html\n#line\
    \ 5 \"daily/math/GaussLattice2D.hpp\"\n\nnamespace eez::daily {\n\n// All operations\
    \ must be representable exactly in Z.\ntemplate<class Z>\nstruct LatticeVector2\
    \ {\n    Z x{},y{};\n    friend bool operator==(const LatticeVector2&,const LatticeVector2&)=default;\n\
    \    friend LatticeVector2 operator+(const LatticeVector2& a,const LatticeVector2&\
    \ b) {\n        return {a.x+b.x,a.y+b.y};\n    }\n    friend LatticeVector2 operator-(const\
    \ LatticeVector2& a,const LatticeVector2& b) {\n        return {a.x-b.x,a.y-b.y};\n\
    \    }\n    friend LatticeVector2 operator*(const LatticeVector2& a,const Z& b)\
    \ { return {a.x*b,a.y*b}; }\n    Z dot(const LatticeVector2& b) const { return\
    \ x*b.x+y*b.y; }\n    Z cross(const LatticeVector2& b) const { return x*b.y-y*b.x;\
    \ }\n    Z norm2() const { return dot(*this); }\n};\n\ntemplate<class Z>\nclass\
    \ GaussLattice2D {\npublic:\n    using Vec=LatticeVector2<Z>;\n    struct BasisVector\
    \ { Vec vector,coefficients; };\n    struct Closest { Vec vector,coefficients;Z\
    \ squared_distance; };\nprivate:\n    BasisVector u_,v_;\n\n    static Z nearest(const\
    \ Z& x,const Z& den) {\n        Z q=x/den,r=x%den;\n        if(r>Z{0} && r>den-r)\
    \ q=q+Z{1};\n        else if(r<Z{0} && -r>den+r) q=q-Z{1};\n        return q;\n\
    \    }\n\npublic:\n    GaussLattice2D(Vec a,Vec b):u_{a,{Z{1},Z{0}}},v_{b,{Z{0},Z{1}}}\
    \ {\n        if(a.cross(b)==Z{0}) throw std::invalid_argument(\"lattice basis\
    \ must have rank two\");\n        if(v_.vector.norm2()<u_.vector.norm2()) std::swap(u_,v_);\n\
    \        for(;;) {\n            const auto den=u_.vector.norm2();\n          \
    \  const auto k=nearest(u_.vector.dot(v_.vector),den);\n            v_.vector=v_.vector-u_.vector*k;\n\
    \            v_.coefficients=v_.coefficients-u_.coefficients*k;\n            if(!(v_.vector.norm2()<den))\
    \ break;\n            std::swap(u_,v_);\n        }\n    }\n\n    const BasisVector&\
    \ shortest_nonzero() const { return u_; }\n\n    std::pair<BasisVector,BasisVector>\
    \ reduced_basis() const { return {u_,v_}; }\n\n    Closest closest(Vec x) const\
    \ {\n        Z num=u_.vector.cross(x),den=u_.vector.cross(v_.vector);\n      \
    \  if(den<Z{0}) { den=-den;num=-num; }\n        Z floor=num/den;\n        if(num%den<Z{0})\
    \ floor=floor-Z{1};\n        const auto at=[&](const Z& k) {\n            const\
    \ auto base=v_.vector*k;\n            const auto j=nearest(u_.vector.dot(x-base),u_.vector.norm2());\n\
    \            const auto p=base+u_.vector*j;\n            return Closest{p,v_.coefficients*k+u_.coefficients*j,(x-p).norm2()};\n\
    \        };\n        auto a=at(floor);\n        if(num%den==Z{0}) return a;\n\
    \        auto b=at(floor+Z{1});\n        return b.squared_distance<a.squared_distance?b:a;\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2 \"\
    daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/SegmentedMultiplicativeValues.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedMultiplicativeValues.hpp.html\n\
    #line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#line 7 \"daily/math/IntegerKthRoot.hpp\"\n\nnamespace eez::daily {\n\ninline\
    \ constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n  \
    \  if (!k) throw std::invalid_argument(\"zero root exponent\");\n    if (k ==\
    \ 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n    if\
    \ (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t\
    \ p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n            if (p > x /\
    \ a) return false;\n            p *= a;\n        }\n        return true;\n   \
    \ };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n\
    \    while (hi - lo > 1) {\n        const auto m = lo + (hi - lo) / 2;\n     \
    \   (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/SegmentedPrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#line 8 \"daily/math/SegmentedPrimeSieve.hpp\"\n\nnamespace eez::daily {\n\n\
    class SegmentedPrimeSieve {\n    std::uint32_t limit_;\n    std::vector<std::uint32_t>\
    \ primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t root_limit)\
    \ : limit_(root_limit) {\n        using U = std::uint64_t;\n        std::vector<bool>\
    \ composite;\n        if (U(limit_) >= composite.max_size()) throw std::length_error(\"\
    base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n#line 9 \"daily/math/SegmentedMultiplicativeValues.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SegmentedMultiplicativeValues {\n    using\
    \ U=std::uint64_t;\n    std::uint32_t root_;\n    std::vector<std::uint32_t> primes_;\n\
    \n    std::size_t length(U lo,U hi) const {\n        if(lo>hi) return 0;\n   \
    \     if(!lo) throw std::invalid_argument(\"zero has no finite factorization\"\
    );\n        const U next=U(root_)+1,delta=hi-lo;\n        if(hi/next>=next) throw\
    \ std::out_of_range(\"base factor sieve limit is too small\");\n        if(delta>=std::vector<U>().max_size())\
    \ throw std::length_error(\"factor interval too large\");\n        return static_cast<std::size_t>(delta+1);\n\
    \    }\n\npublic:\n    // Enough base primes for any requested interval with floor(sqrt(hi))\
    \ <= root_limit.\n    explicit SegmentedMultiplicativeValues(std::uint32_t root_limit):root_(root_limit)\
    \ {\n        const SegmentedPrimeSieve sieve(static_cast<std::uint32_t>(integer_kth_root(root_,2)));\n\
    \        const auto flags=sieve.flags(0,root_);\n        for(std::size_t i=2;i<flags.size();++i)\
    \ if(flags[i]) primes_.push_back(static_cast<std::uint32_t>(i));\n    }\n\n  \
    \  // visit(value, prime, exponent); factors of an individual value arrive ascending.\n\
    \    template<class Visitor>\n    void for_each_prime_power(U lo,U hi,Visitor&&\
    \ visit) const {\n        const auto size=length(lo,hi);\n        if(!size) return;\n\
    \        std::vector<U> rem(size);\n        for(std::size_t i=0;i<size;++i) rem[i]=lo+i;\n\
    \        for(const U p:primes_) {\n            if(p>hi/p) break;\n           \
    \ const auto r=lo%p,offset=r?p-r:0;\n            if(offset>hi-lo) continue;\n\
    \            for(U v=lo+offset;;) {\n                auto& q=rem[static_cast<std::size_t>(v-lo)];\n\
    \                unsigned e=0;\n                while(q%p==0) { q/=p;++e; }\n\
    \                if(e) visit(v,p,e);\n                if(hi-v<p) break;\n    \
    \            v+=p;\n            }\n        }\n        for(std::size_t i=0;i<size;++i)\
    \ if(rem[i]>1) visit(lo+i,rem[i],1U);\n    }\n\n    template<class T,class PrimePower>\n\
    \    std::vector<T> evaluate(U lo,U hi,const T& one,PrimePower&& prime_power)\
    \ const {\n        std::vector<T> out(length(lo,hi),one);\n        for_each_prime_power(lo,hi,[&](U\
    \ v,U p,unsigned e) {\n            auto& x=out[static_cast<std::size_t>(v-lo)];\n\
    \            x=x*prime_power(p,e);\n        });\n        return out;\n    }\n\
    };\n}  // namespace eez::daily\n#line 9 \"tests/daily_interval_counts_and_lattice.cpp\"\
    \n#include <cassert>\n#line 14 \"tests/daily_interval_counts_and_lattice.cpp\"\
    \n#include <random>\n#line 17 \"tests/daily_interval_counts_and_lattice.cpp\"\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::size_t;\n\
    using S=std::int64_t;\nusing L=long long;\n\nint main() {\n    std::mt19937_64\
    \ rng(940921);\n    {\n        const SegmentedMultiplicativeValues sieve(1000000);\n\
    \        const auto terms=[&](U lo,U hi) {\n            std::vector<std::vector<U>>\
    \ received(hi-lo+1);\n            sieve.for_each_prime_power(lo,hi,[&](U x,U p,unsigned\
    \ e) {\n                for(unsigned i=0;i<e;++i) received[x-lo].push_back(p);\n\
    \            });\n            for(U x=lo;x<=hi;++x) assert(received[x-lo]==factorize_64(x));\n\
    \        };\n        for(int i=0;i<220;++i) {\n            const auto lo=1+rng()%10000000;\n\
    \            terms(lo,lo+90);\n        }\n        terms(1,3000);\n        terms(999999999900ULL,1000000000000ULL);\n\
    \        const auto phi=sieve.evaluate<U>(1,700,1,[](U p,unsigned e) {\n     \
    \       U tot=p-1;\n            for(unsigned j=1;j<e;++j) tot*=p;\n          \
    \  return tot;\n        });\n        const auto mu=sieve.evaluate<int>(1,700,1,[](U,unsigned\
    \ e){return e>1?0:-1;});\n        for(U x=1;x<=700;++x) {\n            assert(phi[x-1]+0U>0);\n\
    \            U v=0;\n            for(U i=1;i<=x;++i) v+=std::gcd(x,i)==1;\n  \
    \          assert(v==phi[x-1]);\n            int sum=0;\n            for(U i=1;i<=x;++i)\
    \ if(x%i==0) sum+=mu[i-1];\n            assert(sum==int(x==1));\n        }\n \
    \       assert(sieve.evaluate<U>(3,2,1,[](U,unsigned){return U{0};}).empty());\n\
    \        bool bad=false;\n        try { (void)sieve.evaluate<U>(0,1,1,[](U,unsigned){return\
    \ U{0};}); }\n        catch(const std::invalid_argument&) { bad=true; }\n    \
    \    assert(bad);\n        bad=false;\n        try { (void)sieve.evaluate<U>(1000002000001ULL,1000002000001ULL,1,[](U,unsigned){return\
    \ U{0};}); }\n        catch(const std::out_of_range&) { bad=true; }\n        assert(bad);\n\
    \    }\n\n    for(int rep=0;rep<2200;++rep) {\n        std::vector<S> a(rng()%15);\n\
    \        for(auto& x:a) x=static_cast<S>(rng()%31)-15;\n        std::vector<U>\
    \ want(a.size()+1);\n        const U end=U{1}<<a.size();\n        for(U mask=0;mask<end;++mask)\
    \ {\n            auto t=mask;\n            if(t) t&=t-1;\n            if(!t) {\
    \ ++want[std::popcount(mask)];continue; }\n            auto prev=std::countr_zero(mask),i=std::countr_zero(t);\n\
    \            const auto d=a[i]-a[prev];\n            bool ok=true;\n         \
    \   prev=i;t&=t-1;\n            while(t) {\n                i=std::countr_zero(t);\n\
    \                if(a[i]-a[prev]!=d) {ok=false;break;}\n                prev=i;t&=t-1;\n\
    \            }\n            if(ok) ++want[std::popcount(mask)];\n        }\n \
    \       assert(arithmetic_subsequence_counts<U>(a)==want);\n    }\n    {\n   \
    \     const auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \        const std::vector<S> a{lo,-1,hi-1},b{lo,hi,lo},c{hi-1,-1,lo};\n     \
    \   assert(arithmetic_subsequence_counts<U>(a)[3]==1);\n        assert(arithmetic_subsequence_counts<U>(b)[3]==0);\n\
    \        assert(arithmetic_subsequence_counts<U>(c)[3]==1);\n        const std::vector<S>\
    \ same(80,lo);\n        const auto got=arithmetic_subsequence_counts<ModInt<101>>(same);\n\
    \        std::vector<ModInt<101>> row(81);\n        row[0]=1;\n        for(I i=1;i<=80;++i)\
    \ for(I j=i;j>0;--j) row[j]+=row[j-1];\n        assert(row==got);\n    }\n\n \
    \   for(int rep=0;rep<750;++rep) {\n        const I n=rng()%10;\n        std::vector<std::vector<std::optional<L>>>\
    \ w(n,std::vector<std::optional<L>>(n));\n        for(I i=0;i<n;++i) for(auto\
    \ j=i+1;j<n;++j) if(rng()%3) w[i][j]=L(rng()%31)-15;\n        const auto weight=[&](I\
    \ i,I j){return w[i][j];};\n        for(const bool perfect:{false,true}) for(const\
    \ bool maximum:{false,true}) {\n            const auto better=[&](L a,L b){ return\
    \ maximum?a>b:a<b; };\n            std::optional<L> best;\n            std::vector<std::pair<I,I>>\
    \ chosen;\n            const auto dfs=[&](auto&& self,U busy,L total)->void {\n\
    \                if(busy==(U{1}<<n)-1) {\n                    for(const auto&\
    \ [a,b]:chosen) for(const auto& [c,d]:chosen)\n                        if(a<c\
    \ && c<b && b<d) return;\n                    if(!best || better(total,*best))\
    \ best=total;\n                    return;\n                }\n              \
    \  const auto i=static_cast<I>(std::countr_zero(~busy));\n                busy|=U{1}<<i;\n\
    \                if(!perfect) self(self,busy,total);\n                for(I j=i+1;j<n;++j)\
    \ if(!(busy&(U{1}<<j)) && w[i][j]) {\n                    chosen.emplace_back(i,j);\n\
    \                    self(self,busy|(U{1}<<j),total+*w[i][j]);\n             \
    \       chosen.pop_back();\n                }\n            };\n            dfs(dfs,0,0);\n\
    \            const auto got=weighted_noncrossing_matching<L>(n,weight,perfect,0,better);\n\
    \            assert(got.has_value()==best.has_value());\n            if(got) {\n\
    \                assert(got->cost==*best);\n                L cost=0;\n      \
    \          U busy=0;\n                for(const auto& [a,b]:got->pairs) {\n  \
    \                  assert(a<b && b<n && w[a][b] && !(busy&((U{1}<<a)|(U{1}<<b))));\n\
    \                    busy|=(U{1}<<a)|(U{1}<<b);\n                    cost+=*w[a][b];\n\
    \                    for(const auto& [c,d]:got->pairs) assert(!(a<c && c<b &&\
    \ b<d));\n                }\n                assert(cost==*best && (!perfect ||\
    \ std::popcount(busy)==static_cast<int>(n)));\n            }\n        }\n    }\n\
    \n    using V=LatticeVector2<L>;\n    for(int rep=0;rep<2400;++rep) {\n      \
    \  const auto val=[&](unsigned r){return L(rng()%(2*r+1))-r;};\n        const\
    \ V a{val(8),val(8)},b{val(8),val(8)},t{val(20),val(20)};\n        const auto\
    \ det=a.cross(b);\n        if(!det) continue;\n        const GaussLattice2D<L>\
    \ index(a,b);\n        const auto g=index.shortest_nonzero();\n        const auto\
    \ c=index.closest(t);\n        assert(a*g.coefficients.x+b*g.coefficients.y==g.vector);\n\
    \        assert(a*c.coefficients.x+b*c.coefficients.y==c.vector);\n        assert((t-c.vector).norm2()==c.squared_distance);\n\
    \        auto closest=t.norm2(),shortest=std::min(a.norm2(),b.norm2());\n    \
    \    for(L x=-50;x<=50;++x) for(L y=-50;y<=50;++y) {\n            const V s{x,y};\n\
    \            if(s.cross(b)%det || a.cross(s)%det) continue;\n            closest=std::min(closest,(t-s).norm2());\n\
    \            if(x || y) shortest=std::min(shortest,s.norm2());\n        }\n  \
    \      assert(c.squared_distance==closest && g.vector.norm2()==shortest);\n  \
    \  }\n    {\n        const V a{1'000'000,999'999},b{999'999,999'998},t{-1'000'000,1'000'000};\n\
    \        const GaussLattice2D<L> matrix(a,b);\n        assert(matrix.shortest_nonzero().vector.norm2()==1);\n\
    \        const auto c=matrix.closest(t);\n        assert(c.squared_distance==0\
    \ && a*c.coefficients.x+b*c.coefficients.y==t);\n    }\n}\n"
  code: "#include \"../daily/dp/ArithmeticSubsequenceCounts.hpp\"\n#include \"../daily/dp/WeightedNoncrossingMatching.hpp\"\
    \n#include \"../daily/math/Factor64.hpp\"\n#include \"../daily/math/GaussLattice2D.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/SegmentedMultiplicativeValues.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <random>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using I=std::size_t;\nusing S=std::int64_t;\nusing L=long long;\n\nint main()\
    \ {\n    std::mt19937_64 rng(940921);\n    {\n        const SegmentedMultiplicativeValues\
    \ sieve(1000000);\n        const auto terms=[&](U lo,U hi) {\n            std::vector<std::vector<U>>\
    \ received(hi-lo+1);\n            sieve.for_each_prime_power(lo,hi,[&](U x,U p,unsigned\
    \ e) {\n                for(unsigned i=0;i<e;++i) received[x-lo].push_back(p);\n\
    \            });\n            for(U x=lo;x<=hi;++x) assert(received[x-lo]==factorize_64(x));\n\
    \        };\n        for(int i=0;i<220;++i) {\n            const auto lo=1+rng()%10000000;\n\
    \            terms(lo,lo+90);\n        }\n        terms(1,3000);\n        terms(999999999900ULL,1000000000000ULL);\n\
    \        const auto phi=sieve.evaluate<U>(1,700,1,[](U p,unsigned e) {\n     \
    \       U tot=p-1;\n            for(unsigned j=1;j<e;++j) tot*=p;\n          \
    \  return tot;\n        });\n        const auto mu=sieve.evaluate<int>(1,700,1,[](U,unsigned\
    \ e){return e>1?0:-1;});\n        for(U x=1;x<=700;++x) {\n            assert(phi[x-1]+0U>0);\n\
    \            U v=0;\n            for(U i=1;i<=x;++i) v+=std::gcd(x,i)==1;\n  \
    \          assert(v==phi[x-1]);\n            int sum=0;\n            for(U i=1;i<=x;++i)\
    \ if(x%i==0) sum+=mu[i-1];\n            assert(sum==int(x==1));\n        }\n \
    \       assert(sieve.evaluate<U>(3,2,1,[](U,unsigned){return U{0};}).empty());\n\
    \        bool bad=false;\n        try { (void)sieve.evaluate<U>(0,1,1,[](U,unsigned){return\
    \ U{0};}); }\n        catch(const std::invalid_argument&) { bad=true; }\n    \
    \    assert(bad);\n        bad=false;\n        try { (void)sieve.evaluate<U>(1000002000001ULL,1000002000001ULL,1,[](U,unsigned){return\
    \ U{0};}); }\n        catch(const std::out_of_range&) { bad=true; }\n        assert(bad);\n\
    \    }\n\n    for(int rep=0;rep<2200;++rep) {\n        std::vector<S> a(rng()%15);\n\
    \        for(auto& x:a) x=static_cast<S>(rng()%31)-15;\n        std::vector<U>\
    \ want(a.size()+1);\n        const U end=U{1}<<a.size();\n        for(U mask=0;mask<end;++mask)\
    \ {\n            auto t=mask;\n            if(t) t&=t-1;\n            if(!t) {\
    \ ++want[std::popcount(mask)];continue; }\n            auto prev=std::countr_zero(mask),i=std::countr_zero(t);\n\
    \            const auto d=a[i]-a[prev];\n            bool ok=true;\n         \
    \   prev=i;t&=t-1;\n            while(t) {\n                i=std::countr_zero(t);\n\
    \                if(a[i]-a[prev]!=d) {ok=false;break;}\n                prev=i;t&=t-1;\n\
    \            }\n            if(ok) ++want[std::popcount(mask)];\n        }\n \
    \       assert(arithmetic_subsequence_counts<U>(a)==want);\n    }\n    {\n   \
    \     const auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \        const std::vector<S> a{lo,-1,hi-1},b{lo,hi,lo},c{hi-1,-1,lo};\n     \
    \   assert(arithmetic_subsequence_counts<U>(a)[3]==1);\n        assert(arithmetic_subsequence_counts<U>(b)[3]==0);\n\
    \        assert(arithmetic_subsequence_counts<U>(c)[3]==1);\n        const std::vector<S>\
    \ same(80,lo);\n        const auto got=arithmetic_subsequence_counts<ModInt<101>>(same);\n\
    \        std::vector<ModInt<101>> row(81);\n        row[0]=1;\n        for(I i=1;i<=80;++i)\
    \ for(I j=i;j>0;--j) row[j]+=row[j-1];\n        assert(row==got);\n    }\n\n \
    \   for(int rep=0;rep<750;++rep) {\n        const I n=rng()%10;\n        std::vector<std::vector<std::optional<L>>>\
    \ w(n,std::vector<std::optional<L>>(n));\n        for(I i=0;i<n;++i) for(auto\
    \ j=i+1;j<n;++j) if(rng()%3) w[i][j]=L(rng()%31)-15;\n        const auto weight=[&](I\
    \ i,I j){return w[i][j];};\n        for(const bool perfect:{false,true}) for(const\
    \ bool maximum:{false,true}) {\n            const auto better=[&](L a,L b){ return\
    \ maximum?a>b:a<b; };\n            std::optional<L> best;\n            std::vector<std::pair<I,I>>\
    \ chosen;\n            const auto dfs=[&](auto&& self,U busy,L total)->void {\n\
    \                if(busy==(U{1}<<n)-1) {\n                    for(const auto&\
    \ [a,b]:chosen) for(const auto& [c,d]:chosen)\n                        if(a<c\
    \ && c<b && b<d) return;\n                    if(!best || better(total,*best))\
    \ best=total;\n                    return;\n                }\n              \
    \  const auto i=static_cast<I>(std::countr_zero(~busy));\n                busy|=U{1}<<i;\n\
    \                if(!perfect) self(self,busy,total);\n                for(I j=i+1;j<n;++j)\
    \ if(!(busy&(U{1}<<j)) && w[i][j]) {\n                    chosen.emplace_back(i,j);\n\
    \                    self(self,busy|(U{1}<<j),total+*w[i][j]);\n             \
    \       chosen.pop_back();\n                }\n            };\n            dfs(dfs,0,0);\n\
    \            const auto got=weighted_noncrossing_matching<L>(n,weight,perfect,0,better);\n\
    \            assert(got.has_value()==best.has_value());\n            if(got) {\n\
    \                assert(got->cost==*best);\n                L cost=0;\n      \
    \          U busy=0;\n                for(const auto& [a,b]:got->pairs) {\n  \
    \                  assert(a<b && b<n && w[a][b] && !(busy&((U{1}<<a)|(U{1}<<b))));\n\
    \                    busy|=(U{1}<<a)|(U{1}<<b);\n                    cost+=*w[a][b];\n\
    \                    for(const auto& [c,d]:got->pairs) assert(!(a<c && c<b &&\
    \ b<d));\n                }\n                assert(cost==*best && (!perfect ||\
    \ std::popcount(busy)==static_cast<int>(n)));\n            }\n        }\n    }\n\
    \n    using V=LatticeVector2<L>;\n    for(int rep=0;rep<2400;++rep) {\n      \
    \  const auto val=[&](unsigned r){return L(rng()%(2*r+1))-r;};\n        const\
    \ V a{val(8),val(8)},b{val(8),val(8)},t{val(20),val(20)};\n        const auto\
    \ det=a.cross(b);\n        if(!det) continue;\n        const GaussLattice2D<L>\
    \ index(a,b);\n        const auto g=index.shortest_nonzero();\n        const auto\
    \ c=index.closest(t);\n        assert(a*g.coefficients.x+b*g.coefficients.y==g.vector);\n\
    \        assert(a*c.coefficients.x+b*c.coefficients.y==c.vector);\n        assert((t-c.vector).norm2()==c.squared_distance);\n\
    \        auto closest=t.norm2(),shortest=std::min(a.norm2(),b.norm2());\n    \
    \    for(L x=-50;x<=50;++x) for(L y=-50;y<=50;++y) {\n            const V s{x,y};\n\
    \            if(s.cross(b)%det || a.cross(s)%det) continue;\n            closest=std::min(closest,(t-s).norm2());\n\
    \            if(x || y) shortest=std::min(shortest,s.norm2());\n        }\n  \
    \      assert(c.squared_distance==closest && g.vector.norm2()==shortest);\n  \
    \  }\n    {\n        const V a{1'000'000,999'999},b{999'999,999'998},t{-1'000'000,1'000'000};\n\
    \        const GaussLattice2D<L> matrix(a,b);\n        assert(matrix.shortest_nonzero().vector.norm2()==1);\n\
    \        const auto c=matrix.closest(t);\n        assert(c.squared_distance==0\
    \ && a*c.coefficients.x+b*c.coefficients.y==t);\n    }\n}\n"
  dependsOn:
  - daily/dp/ArithmeticSubsequenceCounts.hpp
  - daily/dp/WeightedNoncrossingMatching.hpp
  - daily/math/Factor64.hpp
  - daily/math/GaussLattice2D.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/SegmentedMultiplicativeValues.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/math/SegmentedPrimeSieve.hpp
  isVerificationFile: false
  path: tests/daily_interval_counts_and_lattice.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_interval_counts_and_lattice.cpp
layout: document
redirect_from:
- /library/tests/daily_interval_counts_and_lattice.cpp
- /library/tests/daily_interval_counts_and_lattice.cpp.html
title: tests/daily_interval_counts_and_lattice.cpp
---
