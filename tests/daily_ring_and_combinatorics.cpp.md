---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/linear-algebra/RingCharacteristicPolynomial.hpp
    title: "\u53EF\u63DB\u74B0\u4E0A\u306E\u7279\u6027\u591A\u9805\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerPartitions.hpp
    title: "\u6574\u6570\u5206\u5272\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  - icon: ':warning:'
    path: daily/math/StirlingNumbers.hpp
    title: "\u30B9\u30BF\u30FC\u30EA\u30F3\u30B0\u6570\u306E1\u884C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/linear-algebra/RingCharacteristicPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RingCharacteristicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#line 7 \"daily/linear-algebra/RingCharacteristicPolynomial.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\n// Coefficients of det(xI-A),\
    \ low degree first. Addition, subtraction and\n// multiplication in a commutative\
    \ ring suffice; no division or pivoting.\ntemplate<class T>\nstd::vector<T> ring_characteristic_polynomial(std::size_t\
    \ n, std::span<const T> a,\n                                               const\
    \ T& zero, const T& one) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()/n)\
    \ || a.size() != n*n)\n        throw std::invalid_argument(\"matrix must be square\
    \ and row-major\");\n    std::vector<T> q{one}; // Descending until the final\
    \ return.\n    for (std::size_t i = n; i-- > 0;) {\n        const std::size_t\
    \ first = i+1, m = n-first;\n        std::vector<T> moments(m, zero), v(m, zero),\
    \ w(m, zero);\n        for (std::size_t j=0; j<m; ++j) v[j] = a[(first+j)*n+i];\n\
    \        for (std::size_t k=0; k<m; ++k) {\n            for (std::size_t j=0;\
    \ j<m; ++j)\n                moments[k] = moments[k] + a[i*n+first+j]*v[j];\n\
    \            if (k+1 == m) break;\n            for (std::size_t j=0; j<m; ++j)\
    \ {\n                w[j] = zero;\n                for (std::size_t l=0; l<m;\
    \ ++l)\n                    w[j] = w[j] + a[(first+j)*n+first+l]*v[l];\n     \
    \       }\n            v.swap(w);\n        }\n        std::vector<T> p(m+2, zero);\n\
    \        p[0] = q[0];\n        for (std::size_t j=1; j<p.size(); ++j) {\n    \
    \        if (j<q.size()) p[j] = q[j];\n            p[j] = p[j] - a[i*n+i]*q[j-1];\n\
    \            for (std::size_t k=0; k+2<=j; ++k)\n                p[j] = p[j] -\
    \ moments[k]*q[j-k-2];\n        }\n        q.swap(p);\n    }\n    return std::vector<T>(q.rbegin(),\
    \ q.rend());\n}\n\n} // namespace eez::daily\n#line 2 \"daily/fps/TaylorShift.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/TaylorShift.hpp.html\n#line\
    \ 7 \"daily/fps/TaylorShift.hpp\"\n\nnamespace eez::daily {\n\n// ascending coefficients\
    \ of f(x+shift); convolution must return a full product\n// (it may omit trailing\
    \ zeros). inv is called once, at (n-1)!.\ntemplate<class T, class Convolution,\
    \ class Inverse>\nstd::vector<T> taylor_shift(std::span<const T> f, const T& shift,\
    \ const T& zero,\n                           const T& one, Convolution conv, Inverse\
    \ inv) {\n    const std::size_t n = f.size();\n    if (n <= 1) return std::vector<T>(f.begin(),\
    \ f.end());\n    std::vector<T> fact(n, one), ifact(n, one), a(n, zero), b(n,\
    \ zero);\n    T integer = one;\n    for (std::size_t i=1; i<n; ++i) {\n      \
    \  fact[i] = fact[i-1]*integer;\n        integer = integer + one;\n    }\n   \
    \ if (fact.back() == zero) throw std::invalid_argument(\"Taylor shift requires\
    \ invertible factorial\");\n    ifact.back() = inv(fact.back());\n    integer\
    \ = integer - one;\n    for (std::size_t i=n-1; i>0; --i) {\n        ifact[i-1]\
    \ = ifact[i]*integer;\n        integer = integer - one;\n    }\n    T power =\
    \ one;\n    for (std::size_t i=0; i<n; ++i) {\n        a[n-1-i] = f[i]*fact[i];\n\
    \        b[i] = power*ifact[i];\n        power = power*shift;\n    }\n    auto\
    \ ab = conv(a, b);\n    for (std::size_t i=0; i<n; ++i)\n        a[i] = n-1-i\
    \ < ab.size() ? ab[n-1-i]*ifact[i] : zero;\n    return a;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/IntegerPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html\n\
    #include <algorithm>\n#line 8 \"daily/math/IntegerPartitions.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Result[s] is the number of partitions of s with each part\
    \ <= max_part.\ntemplate<class T>\nstd::vector<T> integer_partitions(std::size_t\
    \ n, std::size_t max_part,\n                                  const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"partition table size overflows\");\n    std::vector<T> p(n+1,\
    \ zero);\n    p[0] = one;\n    for (std::size_t part=1; part<=std::min(n, max_part);\
    \ ++part)\n        for (std::size_t s=part; s<=n; ++s)\n            p[s] = p[s]+p[s-part];\n\
    \    return p;\n}\n\n// Result[s] is the unrestricted partition count p(s), using\
    \ Euler's\n// pentagonal recurrence. Unlike the bounded version, requires subtraction.\n\
    template<class T>\nstd::vector<T> partition_numbers(std::size_t n, const T& zero,\
    \ const T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"partition table size overflows\");\n    std::vector<T>\
    \ p(n+1, zero);\n    p[0] = one;\n    std::vector<std::size_t> offsets;\n    for\
    \ (std::size_t k=1, x=1; x<=n; ++k) {\n        offsets.push_back(x);\n       \
    \ if (k<=n-x) offsets.push_back(x+k);\n        if (k>(n-x)/3 || 3*k==n-x) break;\n\
    \        x+=3*k+1;\n    }\n    for (std::size_t s=1; s<=n; ++s) {\n        T value=zero;\n\
    \        for (std::size_t i=0; i<offsets.size() && offsets[i]<=s; ++i) {\n   \
    \         if (i%4<2) value=value+p[s-offsets[i]];\n            else value=value-p[s-offsets[i]];\n\
    \        }\n        p[s]=value;\n    }\n    return p;\n}\n\n// Result[k] is the\
    \ number of partitions of n with exactly k positive parts.\ntemplate<class T>\n\
    std::vector<T> integer_partitions_by_count(std::size_t n, std::size_t max_count,\n\
    \                                          const T& zero, const T& one) {\n  \
    \  if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    partition table size overflows\");\n    const std::size_t kmax = std::min(n, max_count);\n\
    \    std::vector<T> result(kmax+1, zero), p(n+1, zero);\n    p[0] = one;\n   \
    \ result[0] = p[n];\n    // Removing one from each of k positive parts leaves\
    \ a partition of n-k\n    // with at most k parts. Conjugation exchanges part\
    \ count and largest part.\n    for (std::size_t k=1; k<=kmax; ++k) {\n       \
    \ for (std::size_t s=k; s<=n-k; ++s) p[s] = p[s]+p[s-k];\n        result[k] =\
    \ p[n-k];\n    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/math/StirlingNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/StirlingNumbers.hpp.html\n\
    #line 8 \"daily/math/StirlingNumbers.hpp\"\n\nnamespace eez::daily {\n\nenum class\
    \ StirlingKind { unsigned_first, signed_first, second };\n\n// Computes entries\
    \ 0..min(n,max_k) of a single Stirling row.\ntemplate<class T>\nstd::vector<T>\
    \ stirling_row(std::size_t n, std::size_t max_k, StirlingKind kind,\n        \
    \                    const T& zero, const T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"Stirling row size overflows\");\n    const\
    \ auto kmax = std::min(n, max_k);\n    std::vector<T> row(kmax+1, zero);\n   \
    \ row[0] = one;\n    T previous=zero, top=zero;\n    for (std::size_t i=1; i<=n;\
    \ ++i) {\n        if (i<=kmax) top=top+one;\n        T j_ring=top;\n        for\
    \ (auto j=std::min(i,kmax); j>0; --j) {\n            if (kind == StirlingKind::second)\
    \ row[j] = row[j-1]+j_ring*row[j];\n            else if (kind == StirlingKind::signed_first)\
    \ row[j] = row[j-1]-previous*row[j];\n            else row[j] = row[j-1]+previous*row[j];\n\
    \            j_ring=j_ring-one;\n        }\n        row[0]=zero;\n        previous=previous+one;\n\
    \    }\n    return row;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 8 \"tests/daily_ring_and_combinatorics.cpp\"\
    \n#include <array>\n#include <bit>\n#include <cassert>\n#line 13 \"tests/daily_ring_and_combinatorics.cpp\"\
    \n#include <numeric>\n#include <random>\n#include <utility>\n#line 17 \"tests/daily_ring_and_combinatorics.cpp\"\
    \n\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    \nstd::pair<I,U> mul_wide(I a, I b) {\n    const auto mag=[](I x){ return x<0\
    \ ? U{0}-U(x) : U(x); };\n    const U x=mag(a), y=mag(b), mask=0xffffffff;\n \
    \   const U p0=(x&mask)*(y&mask), p1=(x>>32)*(y&mask),\n            p2=(x&mask)*(y>>32),\
    \ p3=(x>>32)*(y>>32);\n    const U mid=(p0>>32)+(p1&mask)+(p2&mask);\n    U lo=(mid<<32)|(p0&mask),\
    \ hi=p3+(p1>>32)+(p2>>32)+(mid>>32);\n    if ((a<0)!=(b<0)) { hi=~hi+(lo==0);\
    \ lo=U{0}-lo; }\n    return {std::bit_cast<I>(hi),lo};\n}\n\nvoid test_rational(std::mt19937_64&\
    \ rng) {\n    constexpr I lo=std::numeric_limits<I>::min(), hi=std::numeric_limits<I>::max();\n\
    \    auto check=[](I a,I b,I c,I d) {\n        auto x=mul_wide(a,d), y=mul_wide(c,b);\n\
    \        int sign=(b<0)!=(d<0) ? -1 : 1;\n        assert(rational_compare(a,b,c,d)==sign*((x>y)-(x<y)));\n\
    \    };\n    for (I a:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})\n        for\
    \ (I b:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi})\n            for (I c:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})\n\
    \                for (I d:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi}) check(a,b,c,d);\n\
    \    const auto random_signed=[&]{ return std::bit_cast<I>(rng()); };\n    for\
    \ (int trial=0; trial<150000; ++trial) {\n        I a=random_signed(), b=random_signed(),\
    \ c=random_signed(), d=random_signed();\n        if (b&&d) check(a,b,c,d);\n \
    \   }\n    check(7540113804746346429LL,4660046610375530309LL,\n          4660046610375530309LL,2880067194370816120LL);\n\
    \    bool rejected=false;\n    try { rational_compare(0,0,1,1); } catch (const\
    \ std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n}\n\ntemplate<class\
    \ R>\nstd::vector<R> brute_char_poly(int n,const std::vector<R>& a) {\n    std::vector<int>\
    \ sigma(n);\n    std::iota(sigma.begin(),sigma.end(),0);\n    std::vector<R> ans(n+1,R{0});\n\
    \    do {\n        int inv=0;\n        std::vector<R> cur{R{1}};\n        for\
    \ (int i=0; i<n; ++i) {\n            inv += std::count_if(sigma.begin(),sigma.begin()+i,[&](int\
    \ j){ return j>sigma[i]; });\n            std::vector<R> next(cur.size()+1,R{0});\n\
    \            for (std::size_t j=0; j<cur.size(); ++j) {\n                next[j]\
    \ = next[j] - a[i*n+sigma[i]]*cur[j];\n                if (i==sigma[i]) next[j+1]\
    \ = next[j+1] + cur[j];\n            }\n            cur=std::move(next);\n   \
    \     }\n        for (int j=0; j<=n; ++j) ans[j]=inv%2 ? ans[j]-cur[j] : ans[j]+cur[j];\n\
    \    } while(std::next_permutation(sigma.begin(),sigma.end()));\n    return ans;\n\
    }\n\nstruct Ring7 {\n    int v;\n    constexpr explicit Ring7(int x):v((x%7+7)%7)\
    \ {}\n    friend constexpr Ring7 operator+(Ring7 a,Ring7 b) { return Ring7(a.v+b.v);\
    \ }\n    friend constexpr Ring7 operator-(Ring7 a,Ring7 b) { return Ring7(a.v-b.v);\
    \ }\n    friend constexpr Ring7 operator*(Ring7 a,Ring7 b) { return Ring7(a.v*b.v);\
    \ }\n    friend constexpr bool operator==(Ring7,Ring7)=default;\n};\n\nvoid test_ring(std::mt19937_64&\
    \ rng) {\n    using Z=ModInt<6>;\n    for (int t=0;t<1200;++t) {\n        const\
    \ int n=t%7;\n        std::vector<Z> a(n*n);\n        for (auto& x:a) x=Z{rng()%6};\n\
    \        assert(ring_characteristic_polynomial<Z>(n,a,Z{0},Z{1})==brute_char_poly(n,a));\n\
    \    }\n    std::vector<Ring7> a{Ring7{4},Ring7{1},Ring7{2},Ring7{3}};\n    assert(ring_characteristic_polynomial<Ring7>(2,a,Ring7{0},Ring7{1})==brute_char_poly(2,a));\n\
    }\n\nvoid test_shift(std::mt19937_64& rng) {\n    using Z=ModInt<998244353>;\n\
    \    auto conv=[](auto& a,auto& b){\n        std::vector<Z> c(a.size()+b.size()-1);\n\
    \        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\
    \ c[i+j]+=a[i]*b[j];\n        while(!c.empty() && c.back()==Z{0}) c.pop_back();\n\
    \        return c;\n    };\n    for(int t=0;t<2000;++t) {\n        const int n=t%35;\n\
    \        std::vector<Z> f(n);\n        for(auto& x:f) x=Z{rng()};\n        if(t%11==0)\
    \ std::fill(f.begin(),f.end(),Z{0});\n        Z c=t%7==0?Z{0}:Z{rng()};\n    \
    \    std::vector<Z> ans(n);\n        for(int i=n-1;i>=0;--i) {\n            for(int\
    \ j=n-1;j>0;--j) ans[j]=ans[j]*c+ans[j-1];\n            ans[0]=ans[0]*c+f[i];\n\
    \        }\n        assert(taylor_shift<Z>(f,c,0,1,conv,[](Z x){return x.inv();})==ans);\n\
    \    }\n    bool rejected=false;\n    try {\n        const std::vector<Ring7>\
    \ a(8,Ring7{1});\n        taylor_shift<Ring7>(a,Ring7{1},Ring7{0},Ring7{1},\n\
    \            [](auto&,auto&){return std::vector<Ring7>{};},[](auto x){return x;});\n\
    \    } catch (const std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n\
    }\n\nvoid test_partitions() {\n    assert(partition_numbers(1000,ModInt<1009>{0},ModInt<1009>{1})==\n\
    \           integer_partitions(1000,1000,ModInt<1009>{0},ModInt<1009>{1}));\n\
    \    auto all=partition_numbers(27,I{0},I{1});\n    for(int n=0;n<=27;++n) {\n\
    \        std::vector<I> counts(n+1), largest(n+1);\n        const auto dfs=[&](auto\
    \ self,int s,int next,int k,int mx)->void {\n            if(s==0) { ++counts[k];\
    \ ++largest[mx]; return; }\n            for(int x=next;x<=s;++x) self(self,s-x,x,k+1,x);\n\
    \        };\n        dfs(dfs,n,1,0,0);\n        assert(all[n]==std::accumulate(counts.begin(),counts.end(),I{0}));\n\
    \        for (int cap=0;cap<=n+1;++cap) {\n            const auto x=integer_partitions(n,cap,I{0},I{1});\n\
    \            I tot=0;\n            for(int i=0;i<=std::min(n,cap);++i) tot+=largest[i];\n\
    \            assert(x[n]==tot);\n            auto expected=counts;\n         \
    \   expected.resize(std::min(n,cap)+1);\n            assert(integer_partitions_by_count(n,cap,I{0},I{1})==expected);\n\
    \        }\n    }\n}\n\nvoid test_stirling() {\n    for(int n=0;n<=8;++n) {\n\
    \        std::vector<I> by_cycles(n+1), by_groups(n+1);\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(),p.end(),0);\n        do {\n            int\
    \ cycles=0; std::vector<bool> seen(n);\n            for(int i=0;i<n;++i) if(!seen[i])\
    \ {\n                ++cycles;\n                for(int j=i;!seen[j];j=p[j]) seen[j]=true;\n\
    \            }\n            ++by_cycles[cycles];\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        const auto dfs=[&](auto self,int i,int k)->void {\n            if(i==n)\
    \ { ++by_groups[k]; return; }\n            for(int j=0;j<=k;++j) self(self,i+1,k+(j==k));\n\
    \        };\n        dfs(dfs,0,0);\n        assert(stirling_row(n,n,StirlingKind::unsigned_first,I{0},I{1})==by_cycles);\n\
    \        assert(stirling_row(n,n,StirlingKind::second,I{0},I{1})==by_groups);\n\
    \        for(int k=0;k<=n;++k) if((n-k)%2) by_cycles[k]=-by_cycles[k];\n     \
    \   assert(stirling_row(n,n,StirlingKind::signed_first,I{0},I{1})==by_cycles);\n\
    \        for (int cap=0;cap<n;++cap) {\n            const auto truncated=stirling_row(n,cap,StirlingKind::second,I{0},I{1});\n\
    \            assert(std::equal(truncated.begin(),truncated.end(),by_groups.begin()));\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937_64 rng(20261219);\n   \
    \ test_rational(rng); test_ring(rng); test_shift(rng); test_partitions(); test_stirling();\n\
    }\n"
  code: "#include \"../daily/math/RationalCompare.hpp\"\n#include \"../daily/linear-algebra/RingCharacteristicPolynomial.hpp\"\
    \n#include \"../daily/fps/TaylorShift.hpp\"\n#include \"../daily/math/IntegerPartitions.hpp\"\
    \n#include \"../daily/math/StirlingNumbers.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing I\
    \ = std::int64_t;\nusing U = std::uint64_t;\n\nstd::pair<I,U> mul_wide(I a, I\
    \ b) {\n    const auto mag=[](I x){ return x<0 ? U{0}-U(x) : U(x); };\n    const\
    \ U x=mag(a), y=mag(b), mask=0xffffffff;\n    const U p0=(x&mask)*(y&mask), p1=(x>>32)*(y&mask),\n\
    \            p2=(x&mask)*(y>>32), p3=(x>>32)*(y>>32);\n    const U mid=(p0>>32)+(p1&mask)+(p2&mask);\n\
    \    U lo=(mid<<32)|(p0&mask), hi=p3+(p1>>32)+(p2>>32)+(mid>>32);\n    if ((a<0)!=(b<0))\
    \ { hi=~hi+(lo==0); lo=U{0}-lo; }\n    return {std::bit_cast<I>(hi),lo};\n}\n\n\
    void test_rational(std::mt19937_64& rng) {\n    constexpr I lo=std::numeric_limits<I>::min(),\
    \ hi=std::numeric_limits<I>::max();\n    auto check=[](I a,I b,I c,I d) {\n  \
    \      auto x=mul_wide(a,d), y=mul_wide(c,b);\n        int sign=(b<0)!=(d<0) ?\
    \ -1 : 1;\n        assert(rational_compare(a,b,c,d)==sign*((x>y)-(x<y)));\n  \
    \  };\n    for (I a:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})\n        for\
    \ (I b:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi})\n            for (I c:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})\n\
    \                for (I d:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi}) check(a,b,c,d);\n\
    \    const auto random_signed=[&]{ return std::bit_cast<I>(rng()); };\n    for\
    \ (int trial=0; trial<150000; ++trial) {\n        I a=random_signed(), b=random_signed(),\
    \ c=random_signed(), d=random_signed();\n        if (b&&d) check(a,b,c,d);\n \
    \   }\n    check(7540113804746346429LL,4660046610375530309LL,\n          4660046610375530309LL,2880067194370816120LL);\n\
    \    bool rejected=false;\n    try { rational_compare(0,0,1,1); } catch (const\
    \ std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n}\n\ntemplate<class\
    \ R>\nstd::vector<R> brute_char_poly(int n,const std::vector<R>& a) {\n    std::vector<int>\
    \ sigma(n);\n    std::iota(sigma.begin(),sigma.end(),0);\n    std::vector<R> ans(n+1,R{0});\n\
    \    do {\n        int inv=0;\n        std::vector<R> cur{R{1}};\n        for\
    \ (int i=0; i<n; ++i) {\n            inv += std::count_if(sigma.begin(),sigma.begin()+i,[&](int\
    \ j){ return j>sigma[i]; });\n            std::vector<R> next(cur.size()+1,R{0});\n\
    \            for (std::size_t j=0; j<cur.size(); ++j) {\n                next[j]\
    \ = next[j] - a[i*n+sigma[i]]*cur[j];\n                if (i==sigma[i]) next[j+1]\
    \ = next[j+1] + cur[j];\n            }\n            cur=std::move(next);\n   \
    \     }\n        for (int j=0; j<=n; ++j) ans[j]=inv%2 ? ans[j]-cur[j] : ans[j]+cur[j];\n\
    \    } while(std::next_permutation(sigma.begin(),sigma.end()));\n    return ans;\n\
    }\n\nstruct Ring7 {\n    int v;\n    constexpr explicit Ring7(int x):v((x%7+7)%7)\
    \ {}\n    friend constexpr Ring7 operator+(Ring7 a,Ring7 b) { return Ring7(a.v+b.v);\
    \ }\n    friend constexpr Ring7 operator-(Ring7 a,Ring7 b) { return Ring7(a.v-b.v);\
    \ }\n    friend constexpr Ring7 operator*(Ring7 a,Ring7 b) { return Ring7(a.v*b.v);\
    \ }\n    friend constexpr bool operator==(Ring7,Ring7)=default;\n};\n\nvoid test_ring(std::mt19937_64&\
    \ rng) {\n    using Z=ModInt<6>;\n    for (int t=0;t<1200;++t) {\n        const\
    \ int n=t%7;\n        std::vector<Z> a(n*n);\n        for (auto& x:a) x=Z{rng()%6};\n\
    \        assert(ring_characteristic_polynomial<Z>(n,a,Z{0},Z{1})==brute_char_poly(n,a));\n\
    \    }\n    std::vector<Ring7> a{Ring7{4},Ring7{1},Ring7{2},Ring7{3}};\n    assert(ring_characteristic_polynomial<Ring7>(2,a,Ring7{0},Ring7{1})==brute_char_poly(2,a));\n\
    }\n\nvoid test_shift(std::mt19937_64& rng) {\n    using Z=ModInt<998244353>;\n\
    \    auto conv=[](auto& a,auto& b){\n        std::vector<Z> c(a.size()+b.size()-1);\n\
    \        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\
    \ c[i+j]+=a[i]*b[j];\n        while(!c.empty() && c.back()==Z{0}) c.pop_back();\n\
    \        return c;\n    };\n    for(int t=0;t<2000;++t) {\n        const int n=t%35;\n\
    \        std::vector<Z> f(n);\n        for(auto& x:f) x=Z{rng()};\n        if(t%11==0)\
    \ std::fill(f.begin(),f.end(),Z{0});\n        Z c=t%7==0?Z{0}:Z{rng()};\n    \
    \    std::vector<Z> ans(n);\n        for(int i=n-1;i>=0;--i) {\n            for(int\
    \ j=n-1;j>0;--j) ans[j]=ans[j]*c+ans[j-1];\n            ans[0]=ans[0]*c+f[i];\n\
    \        }\n        assert(taylor_shift<Z>(f,c,0,1,conv,[](Z x){return x.inv();})==ans);\n\
    \    }\n    bool rejected=false;\n    try {\n        const std::vector<Ring7>\
    \ a(8,Ring7{1});\n        taylor_shift<Ring7>(a,Ring7{1},Ring7{0},Ring7{1},\n\
    \            [](auto&,auto&){return std::vector<Ring7>{};},[](auto x){return x;});\n\
    \    } catch (const std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n\
    }\n\nvoid test_partitions() {\n    assert(partition_numbers(1000,ModInt<1009>{0},ModInt<1009>{1})==\n\
    \           integer_partitions(1000,1000,ModInt<1009>{0},ModInt<1009>{1}));\n\
    \    auto all=partition_numbers(27,I{0},I{1});\n    for(int n=0;n<=27;++n) {\n\
    \        std::vector<I> counts(n+1), largest(n+1);\n        const auto dfs=[&](auto\
    \ self,int s,int next,int k,int mx)->void {\n            if(s==0) { ++counts[k];\
    \ ++largest[mx]; return; }\n            for(int x=next;x<=s;++x) self(self,s-x,x,k+1,x);\n\
    \        };\n        dfs(dfs,n,1,0,0);\n        assert(all[n]==std::accumulate(counts.begin(),counts.end(),I{0}));\n\
    \        for (int cap=0;cap<=n+1;++cap) {\n            const auto x=integer_partitions(n,cap,I{0},I{1});\n\
    \            I tot=0;\n            for(int i=0;i<=std::min(n,cap);++i) tot+=largest[i];\n\
    \            assert(x[n]==tot);\n            auto expected=counts;\n         \
    \   expected.resize(std::min(n,cap)+1);\n            assert(integer_partitions_by_count(n,cap,I{0},I{1})==expected);\n\
    \        }\n    }\n}\n\nvoid test_stirling() {\n    for(int n=0;n<=8;++n) {\n\
    \        std::vector<I> by_cycles(n+1), by_groups(n+1);\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(),p.end(),0);\n        do {\n            int\
    \ cycles=0; std::vector<bool> seen(n);\n            for(int i=0;i<n;++i) if(!seen[i])\
    \ {\n                ++cycles;\n                for(int j=i;!seen[j];j=p[j]) seen[j]=true;\n\
    \            }\n            ++by_cycles[cycles];\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        const auto dfs=[&](auto self,int i,int k)->void {\n            if(i==n)\
    \ { ++by_groups[k]; return; }\n            for(int j=0;j<=k;++j) self(self,i+1,k+(j==k));\n\
    \        };\n        dfs(dfs,0,0);\n        assert(stirling_row(n,n,StirlingKind::unsigned_first,I{0},I{1})==by_cycles);\n\
    \        assert(stirling_row(n,n,StirlingKind::second,I{0},I{1})==by_groups);\n\
    \        for(int k=0;k<=n;++k) if((n-k)%2) by_cycles[k]=-by_cycles[k];\n     \
    \   assert(stirling_row(n,n,StirlingKind::signed_first,I{0},I{1})==by_cycles);\n\
    \        for (int cap=0;cap<n;++cap) {\n            const auto truncated=stirling_row(n,cap,StirlingKind::second,I{0},I{1});\n\
    \            assert(std::equal(truncated.begin(),truncated.end(),by_groups.begin()));\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937_64 rng(20261219);\n   \
    \ test_rational(rng); test_ring(rng); test_shift(rng); test_partitions(); test_stirling();\n\
    }\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  - daily/linear-algebra/RingCharacteristicPolynomial.hpp
  - daily/fps/TaylorShift.hpp
  - daily/math/IntegerPartitions.hpp
  - daily/math/StirlingNumbers.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_ring_and_combinatorics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_ring_and_combinatorics.cpp
layout: document
redirect_from:
- /library/tests/daily_ring_and_combinatorics.cpp
- /library/tests/daily_ring_and_combinatorics.cpp.html
title: tests/daily_ring_and_combinatorics.cpp
---
