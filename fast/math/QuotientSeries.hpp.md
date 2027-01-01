---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/math/QuotientAlgebra.hpp
    title: "\u5546\u96C6\u5408\u4E0A\u306E Dirichlet \u7573\u307F\u8FBC\u307F\u30FB\
      \u9664\u7B97\u3068\u7D2F\u7A4D\u548C"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: fast/math/QuotientSeriesAvx2.hpp
    title: fast/math/QuotientSeriesAvx2.hpp
  - icon: ':warning:'
    path: tests/quotient_series.cpp
    title: tests/quotient_series.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientSeries.hpp
  bundledCode: "#line 2 \"fast/math/QuotientSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html\n\
    #line 2 \"fast/math/QuotientAlgebra.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Prefix tables indexed by the\
    \ increasing distinct positive quotients of n.\n// Multiplication is Dirichlet\
    \ convolution, not entrywise multiplication.\n// The coefficient ring may be noncommutative.\n\
    template<class T>\nclass QuotientAlgebra {\n    using U = std::uint64_t;\n   \
    \ using Vec = std::vector<T>;\n    U n_;\n    int low_, high_;\n    std::vector<U>\
    \ reciprocal_;\n\n    void check(const Vec& a) const {\n        if (a.size() !=\
    \ std::size_t(size()))\n            throw std::invalid_argument(\"QuotientAlgebra:\
    \ shape\");\n    }\n    template<bool Reverse>\n    static T mul(const T& a,const\
    \ T& b) {\n        if constexpr (Reverse) return b*a;\n        else return a*b;\n\
    \    }\nprotected:\n    // g is either the other operand or the output currently\
    \ being solved.\n    template<bool Solve, bool Reverse, class SmallProduct = std::nullptr_t>\n\
    \    Vec run(const Vec& f,const Vec& rhs,const T& unit,SmallProduct small = nullptr)\
    \ const {\n        check(f);\n        check(rhs);\n        if constexpr (Solve)\
    \ {\n            if (!(unit*f[0] == T(1)) || !(f[0]*unit == T(1)))\n         \
    \       throw std::invalid_argument(\"QuotientAlgebra: inverse\");\n        }\n\
    \        Vec a(low_+1,T(0)), b(low_+1,T(0)), out(size(),T(0));\n        for (int\
    \ i = 1; i <= low_; ++i) {\n            a[i] = i == 1 ? f[0] : f[i-1]-f[i-2];\n\
    \            b[i] = i == 1 ? rhs[0] : rhs[i-1]-rhs[i-2];\n        }\n        //\
    \ Sieve small coefficients. For division, b[i] first holds\n        // the unaccounted\
    \ part of the right hand side, then becomes g(i).\n        for (int i = 1; i <=\
    \ low_; ++i) {\n            int end = low_/i;\n            if constexpr (Solve)\
    \ {\n                b[i] = mul<Reverse>(unit,b[i]);\n                out[i-1]\
    \ = b[i];\n                for (int j = 2; j <= end; ++j)\n                  \
    \  b[i*j] = b[i*j]-mul<Reverse>(a[j],b[i]);\n            } else {\n          \
    \      for (int j = 1; j <= end; ++j)\n                    out[i*j-1] = out[i*j-1]+a[j]*b[i];\n\
    \            }\n        }\n        for (int i = 1; i < low_; ++i) out[i] = out[i]+out[i-1];\n\
    \n        const Vec& g = Solve ? out : rhs;\n        if constexpr (!std::is_same_v<SmallProduct,std::nullptr_t>)\
    \ {\n            // small supplies the i,j <= low_ rectangle at all remaining\
    \ points.\n            if constexpr (Reverse) small(b,a,out);\n            else\
    \ small(a,b,out);\n            for (int d = high_; d > 0; --d) {\n           \
    \     int row = size()-d;\n                // At most one index can exceed low_.\
    \ Isolate a[1]*g[row].\n                T z = out[row]+mul<Reverse>(f[row]-f[low_-1],b[1])\n\
    \                              -mul<Reverse>(a[1],g[low_-1]);\n              \
    \  for (int i = 2; i <= high_/d; ++i) {\n                    int j = size()-i*d;\n\
    \                    z = z+mul<Reverse>(a[i],g[j]-g[low_-1])\n               \
    \          +mul<Reverse>(f[j]-f[low_-1],b[i]);\n                }\n          \
    \      if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n      \
    \          else out[row] = z+a[1]*g[row];\n            }\n            return out;\n\
    \        }\n        int root = 1;\n        for (int d = high_; d > 0; --d) {\n\
    \            U x = n_/d;\n            while (U(root+1)*(root+1) <= x) ++root;\n\
    \            int row = size()-d;\n            // Hyperbola split at floor(sqrt(x));\
    \ keep the term\n            // f(1)*G(x) separate, since G(x) may still be unknown.\n\
    \            T z = mul<Reverse>(f[row],b[1])-mul<Reverse>(f[root-1],g[root-1]);\n\
    \            int split = high_/d;\n            for (int i = 2; i <= split; ++i)\
    \ {\n                int j = size()-i*d;\n                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n\
    \            }\n            for (int i = split+1; i <= root; ++i) {\n        \
    \        // x*i < 2^63, so the rounded-up reciprocal is exact here.\n        \
    \        int j = int((__uint128_t(x)*reciprocal_[i])>>64)-1;\n               \
    \ z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n            }\n    \
    \        if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n    \
    \        else out[row] = z+a[1]*g[row];\n        }\n        return out;\n    }\n\
    \npublic:\n    explicit QuotientAlgebra(U n) : n_(n), low_(1) {\n        if (!n)\
    \ throw std::invalid_argument(\"QuotientAlgebra: zero\");\n        if (n >= (U(1)<<42))\
    \ throw std::length_error(\"QuotientAlgebra: size\");\n        while (U(low_+1)*(low_+1)\
    \ <= n) ++low_;\n        high_ = int(n/(low_+1));\n        reciprocal_.resize(low_+1);\n\
    \        for (int i = 2; i <= low_; ++i) reciprocal_[i] = ~U(0)/i+1;\n    }\n\n\
    \    int size() const { return low_+high_; }\n    U point(int i) const {\n   \
    \     if (i < 0 || i >= size()) throw std::out_of_range(\"QuotientAlgebra: index\"\
    );\n        return i < low_ ? U(i+1) : n_/(size()-i);\n    }\n    int index(U\
    \ x) const {\n        if (x > 0 && x <= U(low_)) return int(x)-1;\n        if\
    \ (x > U(low_) && x <= n_) {\n            U d = n_/x;\n            if (n_/d ==\
    \ x) return size()-int(d);\n        }\n        throw std::out_of_range(\"QuotientAlgebra:\
    \ not a quotient\");\n    }\n\n    Vec product(const Vec& f,const Vec& g) const\
    \ {\n        return run<false,false>(f,g,T(1));\n    }\n    // Return g such that\
    \ f*g=h. Supply the two-sided inverse of f(1).\n    Vec solve_left(const Vec&\
    \ f,const Vec& h,const T& unit) const {\n        return run<true,false>(f,h,unit);\n\
    \    }\n    // Return g such that g*f=h.\n    Vec solve_right(const Vec& f,const\
    \ Vec& h,const T& unit) const {\n        return run<true,true>(f,h,unit);\n  \
    \  }\n    Vec inverse(const Vec& f,const T& unit) const {\n        return solve_left(f,Vec(size(),T(1)),unit);\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#line 8 \"daily/convolution/ntt998.hpp\"\
    \n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 9 \"fast/math/QuotientSeries.hpp\"\n#include <utility>\n\
    #include <optional>\n\nnamespace eez::fast {\nnamespace quotient_detail {\nusing\
    \ U = std::uint64_t;\n\n// A lower bound for 2^32 log2(x), with error < 2 units.\n\
    // Normalize to [1,2) in Q63. Each downward rounding loses < 2^-62\n// in log2;\
    \ after undoing the squarings their weighted sum is < 2^-62.\ninline U log_lower(U\
    \ x) {\n    int e = int(std::bit_width(x))-1;\n    U y = x << (63-e), r = e;\n\
    \    for (int k = 0; k < 32; ++k) {\n        __uint128_t z = __uint128_t(y)*y;\n\
    \        int bit = int(z >> 127);\n        y = U(z >> (63+bit));\n        r =\
    \ 2*r+bit;\n    }\n    return r;\n}\n\n// One-sided rounding makes corrections\
    \ additive. No floating-point log.\nclass Grid {\n    U n, first;\n    int m,\
    \ h;\n    std::vector<int> bucket, threshold, primes;\n\n    // Enumerate unordered\
    \ triples. For equal partial products break ties\n    // by descending exponent\
    \ of the current prime. Unequal products can\n    // never become equal after\
    \ multiplying by fresh prime factors.\n    struct Factor { int p, e, prev; };\n\
    \    template<class F>\n    void triples(const std::vector<Factor>& fac,int k,U\
    \ i,U j,U d,const F& emit) const {\n        if (k < 0) {\n            auto at\
    \ = [&](int x,int y,int z) {\n                if (z <= h && bucket[x]+bucket[y]\
    \ > threshold[z]) emit(x,y,z);\n            };\n            at(i,j,d);\n     \
    \       if (j != d) at(i,d,j);\n            if (i != j) at(j,d,i);\n         \
    \   return;\n        }\n        auto [p,e,prev] = fac[k];\n        if (e == 1)\
    \ {\n            if (i*p <= U(m)) triples(fac,prev,i*p,j,d,emit);\n          \
    \  if (i != j && j*p <= U(m)) triples(fac,prev,i,j*p,d,emit);\n            if\
    \ (j != d && d*p <= U(m)) triples(fac,prev,i,j,d*p,emit);\n            return;\n\
    \        }\n        U pe = 1;\n        for (int a = 0; a < e; ++a) pe *= p;\n\
    \        for (U x = i; x <= U(m); x *= p) {\n            U z = d*pe;\n       \
    \     for (U y = j; y <= U(m); y *= p) {\n                if (i == j && x < y)\
    \ break;\n                if (z <= U(m) && (j != d || y >= z)) triples(fac,prev,x,y,z,emit);\n\
    \                if (z == d) break;\n                z /= p;\n            }\n\
    \            if (pe == 1) break;\n            pe /= p;\n        }\n    }\n\n \
    \   template<class F>\n    void corrections(const F& emit) const {\n        //\
    \ Keep the sieve local to a block; discard numbers with a prime > m.\n       \
    \ for (U lo = first; lo <= n; lo += m) {\n            int len = int(std::min<U>(m,n-lo+1));\n\
    \            std::vector<U> rest(len);\n            std::vector<int> head(len,-1);\n\
    \            std::vector<Factor> fac;\n            fac.reserve(3*len);\n     \
    \       for (int i = 0; i < len; ++i) rest[i] = lo+i;\n            for (int p\
    \ : primes) {\n                for (int i = int((p-lo%p)%p); i < len; i += p)\
    \ {\n                    int e = 0;\n                    do { rest[i] /= p; ++e;\
    \ } while (rest[i]%p == 0);\n                    fac.push_back({p,e,head[i]});\n\
    \                    head[i] = int(fac.size())-1;\n                }\n       \
    \     }\n            for (int i = 0; i < len; ++i)\n                if (rest[i]\
    \ == 1) triples(fac,head[i],1,1,1,emit);\n        }\n    }\n\npublic:\n    //\
    \ limit is the maximum *output* length supported by convolution.\n    Grid(U n_,int\
    \ m_,int h_,int limit) : n(n_), m(m_), h(h_), bucket(m+1), threshold(h+1) {\n\
    \        if (limit < 64) throw std::invalid_argument(\"QuotientSeries: convolution\
    \ limit\");\n        U s = std::min<U>(m,(limit/2-2)/int(std::bit_width(unsigned(m))));\n\
    \        U ln = log_lower(n);\n        std::vector<bool> composite(m+1);\n   \
    \     for (int i = 1; i <= m; ++i) {\n            U li = log_lower(i);\n     \
    \       bucket[i] = int(((li+2)*s >> 32)+1);\n            if (i <= h) threshold[i]\
    \ = int(((ln-li-2)*s) >> 32);\n            if (i > 1 && !composite[i]) {\n   \
    \             primes.push_back(i);\n                for (U j = U(i)*i; j <= U(m);\
    \ j += i) composite[j] = true;\n            }\n        }\n        // A missed\
    \ triple satisfies log2(n/(ijd)) < (2 + 8s/2^32)/s.\n        // Therefore n-ijd\
    \ < 1.4 n/s. Use a slightly wider integer band.\n        U width = (7*n)/(5*s);\n\
    \        first = n > width ? n-width : 1;\n    }\n\n    template<class T,class\
    \ Conv>\n    void apply(const std::vector<T>& a,const std::vector<T>& b,\n   \
    \            std::vector<T>& out,const Conv& conv,bool square) const {\n     \
    \   using V = std::vector<T>;\n        auto pack = [&](const V& f) {\n       \
    \     V v(bucket[m]+1,T(0));\n            for (int i = 1; i <= m; ++i) v[bucket[i]]\
    \ = v[bucket[i]]+f[i];\n            return v;\n        };\n        {\n       \
    \     V x = pack(a);\n            V c = square ? conv(x,x) : conv(x,pack(b));\n\
    \            if (c.size() != 2*x.size()-1)\n                throw std::invalid_argument(\"\
    QuotientSeries: convolution shape\");\n            for (int i = 1; i < int(c.size());\
    \ ++i) c[i] = c[i-1]+c[i];\n            for (int d = 1; d <= h; ++d)\n       \
    \         out[m+h-d] = c[std::min(threshold[d],int(c.size())-1)];\n        }\n\
    \        corrections([&](int i,int j,int d) {\n            T t = a[i]*b[j];\n\
    \            if (i != j) t = t+a[j]*b[i];\n            out[m+h-d] = out[m+h-d]+t;\n\
    \        });\n    }\n};\n\nstruct Ntt998 {\n    using V = std::vector<daily::ntt998::mint>;\n\
    \    V operator()(const V& a,const V& b) const {\n        return daily::ntt998::convolution(a,b);\n\
    \    }\n};\n} // namespace quotient_detail\n\n// Prefix sums in increasing quotient\
    \ order, exactly as in QuotientAlgebra.\n// With Conv=nullptr_t use the hyperbola\
    \ method. Otherwise Conv(a,b) must\n// return an ordinary linear convolution preserving\
    \ operand order.\ntemplate<class T,class Conv = std::nullptr_t>\nclass QuotientSeries\
    \ : private QuotientAlgebra<T> {\n    using Base = QuotientAlgebra<T>;\n    using\
    \ U = std::uint64_t;\n    using V = std::vector<T>;\n    U n;\n    [[no_unique_address]]\
    \ Conv conv;\n    std::optional<quotient_detail::Grid> grid;\n\n    void check(const\
    \ V& f) const {\n        if (f.size() != std::size_t(size())) throw std::invalid_argument(\"\
    QuotientSeries: shape\");\n    }\n    void require(const V& f,const T& a) const\
    \ {\n        check(f);\n        if (!(f[0] == a)) throw std::invalid_argument(\"\
    QuotientSeries: constant\");\n    }\n    template<bool Solve,bool Reverse>\n \
    \   V run_series(const V& f,const V& rhs,const T& unit) const {\n        if constexpr\
    \ (std::is_same_v<Conv,std::nullptr_t>) {\n            return Base::template run<Solve,Reverse>(f,rhs,unit);\n\
    \        } else {\n            return Base::template run<Solve,Reverse>(f,rhs,unit,\n\
    \                [&](const V& a,const V& b,V& out) {\n                    grid->apply(a,b,out,conv,!Solve\
    \ && &f == &rhs);\n                });\n        }\n    }\n    T leading_inverse(const\
    \ V& f) const {\n        check(f);\n        if (f[0] == T(0)) throw std::domain_error(\"\
    QuotientSeries: zero constant\");\n        return f[0].inv();\n    }\n    V without_one(V\
    \ f) const {\n        require(f,T(1));\n        for (auto& x : f) x = x-T(1);\n\
    \        return f;\n    }\n    V powers(V f,U k) const {\n        V r;\n     \
    \   while (k) {\n            if (k&1) r = r.empty() ? f : product(r,f);\n    \
    \        k >>= 1;\n            if (k) f = square(f);\n        }\n        return\
    \ r;\n    }\n    // sin and cos use the same factorials as exp.\n    V factorial_series(const\
    \ V& f,int parity) const {\n        require(f,T(0));\n        V c(degree()+1,T(0));\n\
    \        T t(1);\n        for (int i = 0; i <= degree(); ++i) {\n            if\
    \ (i) t = t*T(i).inv();\n            if (parity < 0) c[i] = t;\n            else\
    \ if (i%2 == parity) c[i] = i%4 >= 2 ? T(0)-t : t;\n        }\n        return\
    \ compose(c,f);\n    }\n\npublic:\n    using Base::size;\n    using Base::point;\n\
    \    using Base::index;\n    explicit QuotientSeries(U n_,Conv op = {},int limit\
    \ = 1<<23)\n        : Base(n_), n(n_), conv(std::move(op)) {\n        if constexpr\
    \ (!std::is_same_v<Conv,std::nullptr_t>) {\n            int m = size();\n    \
    \        while (U(m)*m > n) --m;\n            grid.emplace(n,m,size()-m,limit);\n\
    \        }\n    }\n    int degree() const { return int(std::bit_width(n))-1; }\n\
    \    V zero() const { return V(size(),T(0)); }\n    V one() const { return V(size(),T(1));\
    \ }\n    V product(const V& f,const V& g) const { return run_series<false,false>(f,g,T(1));\
    \ }\n    V square(const V& f) const { return product(f,f); }\n    V solve_left(const\
    \ V& f,const V& h,const T& unit) const {\n        return run_series<true,false>(f,h,unit);\n\
    \    }\n    V solve_right(const V& f,const V& h,const T& unit) const {\n     \
    \   return run_series<true,true>(f,h,unit);\n    }\n    V inverse(const V& f,const\
    \ T& unit) const { return solve_left(f,one(),unit); }\n    V solve_left(const\
    \ V& f,const V& h) const { return solve_left(f,h,leading_inverse(f)); }\n    V\
    \ solve_right(const V& f,const V& h) const { return solve_right(f,h,leading_inverse(f));\
    \ }\n    V inverse(const V& f) const { return inverse(f,leading_inverse(f)); }\n\
    \n    template<std::integral I> requires (sizeof(I) <= sizeof(U))\n    V pow(const\
    \ V& f,I k) const {\n        check(f);\n        if constexpr (std::signed_integral<I>)\
    \ {\n            if (k < 0) {\n                if constexpr (requires { f[0].inv();\
    \ }) return powers(inverse(f),U(0)-U(k));\n                else throw std::invalid_argument(\"\
    QuotientSeries: negative power needs inv()\");\n            }\n        }\n   \
    \     if (U(k) > U(degree()) && f[0] == T(0)) return zero();\n        if (k ==\
    \ 0) return one();\n        return powers(f,U(k));\n    }\n\n    // Left coefficients:\
    \ sum c[i]*f^i. Since f(1)=0, f^(degree()+1)=0.\n    V compose(const V& c,const\
    \ V& f) const {\n        require(f,T(0));\n        int len = int(std::min(c.size(),std::size_t(degree()+1)));\n\
    \        while (len && c[len-1] == T(0)) --len;\n        if (!len) return zero();\n\
    \        if (len == 1) return V(size(),c[0]);\n        int b = 2;\n        while\
    \ (b*b < len) ++b;\n        std::vector<V> p{one(),f};\n        for (int i = 2;\
    \ i <= b && i < len; ++i) p.push_back(product(p.back(),f));\n        V r;\n  \
    \      for (int k = (len-1)/b*b; k >= 0; k -= b) {\n            if (r.empty())\
    \ r = zero();\n            else r = product(r,p[b]);\n            for (int j =\
    \ 0; j < b && k+j < len; ++j) {\n                if (c[k+j] == T(0)) continue;\n\
    \                for (int t = 0; t < size(); ++t) r[t] = r[t]+c[k+j]*p[j][t];\n\
    \            }\n        }\n        return r;\n    }\n\n    V exp(const V& f) const\
    \ { return factorial_series(f,-1); }\n    V sin(const V& f) const { return factorial_series(f,1);\
    \ }\n    V cos(const V& f) const { return factorial_series(f,0); }\n    V log(const\
    \ V& f) const {\n        V x = without_one(f), c(degree()+1,T(0));\n        for\
    \ (int i = 1; i <= degree(); ++i) {\n            T u = T(i).inv();\n         \
    \   c[i] = i%2 ? u : T(0)-u;\n        }\n        return compose(c,x);\n    }\n\
    \    // Generalized binomial series. alpha must be central.\n    V pow_unit(const\
    \ V& f,const T& alpha) const {\n        V x = without_one(f), c(degree()+1,T(1));\n\
    \        for (int i = 1; i <= degree(); ++i)\n            c[i] = c[i-1]*(alpha-T(i-1))*T(i).inv();\n\
    \        return compose(c,x);\n    }\n    V sqrt(const V& f) const { return pow_unit(f,T(2).inv());\
    \ }\n    V root(const V& f,const T& k) const {\n        if (k == T(0)) throw std::domain_error(\"\
    QuotientSeries: zero root degree\");\n        return pow_unit(f,k.inv());\n  \
    \  }\n\n    // 1+f+...+f^(k-1), with no division or invertibility assumptions.\n\
    \    V geometric_sum(const V& f,U k) const {\n        check(f);\n        if (!k)\
    \ return zero();\n        if (f[0] == T(0))\n            return compose(V(std::min<U>(k,degree()+1),T(1)),f);\n\
    \        V p = f, r = one();\n        for (int i = int(std::bit_width(k))-2; i\
    \ >= 0; --i) {\n            V z = product(p,r);\n            for (int j = 0; j\
    \ < size(); ++j) r[j] = r[j]+z[j];\n            if (i || ((k>>i)&1)) p = square(p);\n\
    \            if ((k>>i)&1) {\n                for (int j = 0; j < size(); ++j)\
    \ r[j] = r[j]+p[j];\n                if (i) p = product(p,f);\n            }\n\
    \        }\n        return r;\n    }\n};\n\nusing QuotientSeries998 = QuotientSeries<daily::ntt998::mint,quotient_detail::Ntt998>;\n\
    } // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html\n#include\
    \ \"QuotientAlgebra.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstdint>\n#include\
    \ <utility>\n#include <optional>\n\nnamespace eez::fast {\nnamespace quotient_detail\
    \ {\nusing U = std::uint64_t;\n\n// A lower bound for 2^32 log2(x), with error\
    \ < 2 units.\n// Normalize to [1,2) in Q63. Each downward rounding loses < 2^-62\n\
    // in log2; after undoing the squarings their weighted sum is < 2^-62.\ninline\
    \ U log_lower(U x) {\n    int e = int(std::bit_width(x))-1;\n    U y = x << (63-e),\
    \ r = e;\n    for (int k = 0; k < 32; ++k) {\n        __uint128_t z = __uint128_t(y)*y;\n\
    \        int bit = int(z >> 127);\n        y = U(z >> (63+bit));\n        r =\
    \ 2*r+bit;\n    }\n    return r;\n}\n\n// One-sided rounding makes corrections\
    \ additive. No floating-point log.\nclass Grid {\n    U n, first;\n    int m,\
    \ h;\n    std::vector<int> bucket, threshold, primes;\n\n    // Enumerate unordered\
    \ triples. For equal partial products break ties\n    // by descending exponent\
    \ of the current prime. Unequal products can\n    // never become equal after\
    \ multiplying by fresh prime factors.\n    struct Factor { int p, e, prev; };\n\
    \    template<class F>\n    void triples(const std::vector<Factor>& fac,int k,U\
    \ i,U j,U d,const F& emit) const {\n        if (k < 0) {\n            auto at\
    \ = [&](int x,int y,int z) {\n                if (z <= h && bucket[x]+bucket[y]\
    \ > threshold[z]) emit(x,y,z);\n            };\n            at(i,j,d);\n     \
    \       if (j != d) at(i,d,j);\n            if (i != j) at(j,d,i);\n         \
    \   return;\n        }\n        auto [p,e,prev] = fac[k];\n        if (e == 1)\
    \ {\n            if (i*p <= U(m)) triples(fac,prev,i*p,j,d,emit);\n          \
    \  if (i != j && j*p <= U(m)) triples(fac,prev,i,j*p,d,emit);\n            if\
    \ (j != d && d*p <= U(m)) triples(fac,prev,i,j,d*p,emit);\n            return;\n\
    \        }\n        U pe = 1;\n        for (int a = 0; a < e; ++a) pe *= p;\n\
    \        for (U x = i; x <= U(m); x *= p) {\n            U z = d*pe;\n       \
    \     for (U y = j; y <= U(m); y *= p) {\n                if (i == j && x < y)\
    \ break;\n                if (z <= U(m) && (j != d || y >= z)) triples(fac,prev,x,y,z,emit);\n\
    \                if (z == d) break;\n                z /= p;\n            }\n\
    \            if (pe == 1) break;\n            pe /= p;\n        }\n    }\n\n \
    \   template<class F>\n    void corrections(const F& emit) const {\n        //\
    \ Keep the sieve local to a block; discard numbers with a prime > m.\n       \
    \ for (U lo = first; lo <= n; lo += m) {\n            int len = int(std::min<U>(m,n-lo+1));\n\
    \            std::vector<U> rest(len);\n            std::vector<int> head(len,-1);\n\
    \            std::vector<Factor> fac;\n            fac.reserve(3*len);\n     \
    \       for (int i = 0; i < len; ++i) rest[i] = lo+i;\n            for (int p\
    \ : primes) {\n                for (int i = int((p-lo%p)%p); i < len; i += p)\
    \ {\n                    int e = 0;\n                    do { rest[i] /= p; ++e;\
    \ } while (rest[i]%p == 0);\n                    fac.push_back({p,e,head[i]});\n\
    \                    head[i] = int(fac.size())-1;\n                }\n       \
    \     }\n            for (int i = 0; i < len; ++i)\n                if (rest[i]\
    \ == 1) triples(fac,head[i],1,1,1,emit);\n        }\n    }\n\npublic:\n    //\
    \ limit is the maximum *output* length supported by convolution.\n    Grid(U n_,int\
    \ m_,int h_,int limit) : n(n_), m(m_), h(h_), bucket(m+1), threshold(h+1) {\n\
    \        if (limit < 64) throw std::invalid_argument(\"QuotientSeries: convolution\
    \ limit\");\n        U s = std::min<U>(m,(limit/2-2)/int(std::bit_width(unsigned(m))));\n\
    \        U ln = log_lower(n);\n        std::vector<bool> composite(m+1);\n   \
    \     for (int i = 1; i <= m; ++i) {\n            U li = log_lower(i);\n     \
    \       bucket[i] = int(((li+2)*s >> 32)+1);\n            if (i <= h) threshold[i]\
    \ = int(((ln-li-2)*s) >> 32);\n            if (i > 1 && !composite[i]) {\n   \
    \             primes.push_back(i);\n                for (U j = U(i)*i; j <= U(m);\
    \ j += i) composite[j] = true;\n            }\n        }\n        // A missed\
    \ triple satisfies log2(n/(ijd)) < (2 + 8s/2^32)/s.\n        // Therefore n-ijd\
    \ < 1.4 n/s. Use a slightly wider integer band.\n        U width = (7*n)/(5*s);\n\
    \        first = n > width ? n-width : 1;\n    }\n\n    template<class T,class\
    \ Conv>\n    void apply(const std::vector<T>& a,const std::vector<T>& b,\n   \
    \            std::vector<T>& out,const Conv& conv,bool square) const {\n     \
    \   using V = std::vector<T>;\n        auto pack = [&](const V& f) {\n       \
    \     V v(bucket[m]+1,T(0));\n            for (int i = 1; i <= m; ++i) v[bucket[i]]\
    \ = v[bucket[i]]+f[i];\n            return v;\n        };\n        {\n       \
    \     V x = pack(a);\n            V c = square ? conv(x,x) : conv(x,pack(b));\n\
    \            if (c.size() != 2*x.size()-1)\n                throw std::invalid_argument(\"\
    QuotientSeries: convolution shape\");\n            for (int i = 1; i < int(c.size());\
    \ ++i) c[i] = c[i-1]+c[i];\n            for (int d = 1; d <= h; ++d)\n       \
    \         out[m+h-d] = c[std::min(threshold[d],int(c.size())-1)];\n        }\n\
    \        corrections([&](int i,int j,int d) {\n            T t = a[i]*b[j];\n\
    \            if (i != j) t = t+a[j]*b[i];\n            out[m+h-d] = out[m+h-d]+t;\n\
    \        });\n    }\n};\n\nstruct Ntt998 {\n    using V = std::vector<daily::ntt998::mint>;\n\
    \    V operator()(const V& a,const V& b) const {\n        return daily::ntt998::convolution(a,b);\n\
    \    }\n};\n} // namespace quotient_detail\n\n// Prefix sums in increasing quotient\
    \ order, exactly as in QuotientAlgebra.\n// With Conv=nullptr_t use the hyperbola\
    \ method. Otherwise Conv(a,b) must\n// return an ordinary linear convolution preserving\
    \ operand order.\ntemplate<class T,class Conv = std::nullptr_t>\nclass QuotientSeries\
    \ : private QuotientAlgebra<T> {\n    using Base = QuotientAlgebra<T>;\n    using\
    \ U = std::uint64_t;\n    using V = std::vector<T>;\n    U n;\n    [[no_unique_address]]\
    \ Conv conv;\n    std::optional<quotient_detail::Grid> grid;\n\n    void check(const\
    \ V& f) const {\n        if (f.size() != std::size_t(size())) throw std::invalid_argument(\"\
    QuotientSeries: shape\");\n    }\n    void require(const V& f,const T& a) const\
    \ {\n        check(f);\n        if (!(f[0] == a)) throw std::invalid_argument(\"\
    QuotientSeries: constant\");\n    }\n    template<bool Solve,bool Reverse>\n \
    \   V run_series(const V& f,const V& rhs,const T& unit) const {\n        if constexpr\
    \ (std::is_same_v<Conv,std::nullptr_t>) {\n            return Base::template run<Solve,Reverse>(f,rhs,unit);\n\
    \        } else {\n            return Base::template run<Solve,Reverse>(f,rhs,unit,\n\
    \                [&](const V& a,const V& b,V& out) {\n                    grid->apply(a,b,out,conv,!Solve\
    \ && &f == &rhs);\n                });\n        }\n    }\n    T leading_inverse(const\
    \ V& f) const {\n        check(f);\n        if (f[0] == T(0)) throw std::domain_error(\"\
    QuotientSeries: zero constant\");\n        return f[0].inv();\n    }\n    V without_one(V\
    \ f) const {\n        require(f,T(1));\n        for (auto& x : f) x = x-T(1);\n\
    \        return f;\n    }\n    V powers(V f,U k) const {\n        V r;\n     \
    \   while (k) {\n            if (k&1) r = r.empty() ? f : product(r,f);\n    \
    \        k >>= 1;\n            if (k) f = square(f);\n        }\n        return\
    \ r;\n    }\n    // sin and cos use the same factorials as exp.\n    V factorial_series(const\
    \ V& f,int parity) const {\n        require(f,T(0));\n        V c(degree()+1,T(0));\n\
    \        T t(1);\n        for (int i = 0; i <= degree(); ++i) {\n            if\
    \ (i) t = t*T(i).inv();\n            if (parity < 0) c[i] = t;\n            else\
    \ if (i%2 == parity) c[i] = i%4 >= 2 ? T(0)-t : t;\n        }\n        return\
    \ compose(c,f);\n    }\n\npublic:\n    using Base::size;\n    using Base::point;\n\
    \    using Base::index;\n    explicit QuotientSeries(U n_,Conv op = {},int limit\
    \ = 1<<23)\n        : Base(n_), n(n_), conv(std::move(op)) {\n        if constexpr\
    \ (!std::is_same_v<Conv,std::nullptr_t>) {\n            int m = size();\n    \
    \        while (U(m)*m > n) --m;\n            grid.emplace(n,m,size()-m,limit);\n\
    \        }\n    }\n    int degree() const { return int(std::bit_width(n))-1; }\n\
    \    V zero() const { return V(size(),T(0)); }\n    V one() const { return V(size(),T(1));\
    \ }\n    V product(const V& f,const V& g) const { return run_series<false,false>(f,g,T(1));\
    \ }\n    V square(const V& f) const { return product(f,f); }\n    V solve_left(const\
    \ V& f,const V& h,const T& unit) const {\n        return run_series<true,false>(f,h,unit);\n\
    \    }\n    V solve_right(const V& f,const V& h,const T& unit) const {\n     \
    \   return run_series<true,true>(f,h,unit);\n    }\n    V inverse(const V& f,const\
    \ T& unit) const { return solve_left(f,one(),unit); }\n    V solve_left(const\
    \ V& f,const V& h) const { return solve_left(f,h,leading_inverse(f)); }\n    V\
    \ solve_right(const V& f,const V& h) const { return solve_right(f,h,leading_inverse(f));\
    \ }\n    V inverse(const V& f) const { return inverse(f,leading_inverse(f)); }\n\
    \n    template<std::integral I> requires (sizeof(I) <= sizeof(U))\n    V pow(const\
    \ V& f,I k) const {\n        check(f);\n        if constexpr (std::signed_integral<I>)\
    \ {\n            if (k < 0) {\n                if constexpr (requires { f[0].inv();\
    \ }) return powers(inverse(f),U(0)-U(k));\n                else throw std::invalid_argument(\"\
    QuotientSeries: negative power needs inv()\");\n            }\n        }\n   \
    \     if (U(k) > U(degree()) && f[0] == T(0)) return zero();\n        if (k ==\
    \ 0) return one();\n        return powers(f,U(k));\n    }\n\n    // Left coefficients:\
    \ sum c[i]*f^i. Since f(1)=0, f^(degree()+1)=0.\n    V compose(const V& c,const\
    \ V& f) const {\n        require(f,T(0));\n        int len = int(std::min(c.size(),std::size_t(degree()+1)));\n\
    \        while (len && c[len-1] == T(0)) --len;\n        if (!len) return zero();\n\
    \        if (len == 1) return V(size(),c[0]);\n        int b = 2;\n        while\
    \ (b*b < len) ++b;\n        std::vector<V> p{one(),f};\n        for (int i = 2;\
    \ i <= b && i < len; ++i) p.push_back(product(p.back(),f));\n        V r;\n  \
    \      for (int k = (len-1)/b*b; k >= 0; k -= b) {\n            if (r.empty())\
    \ r = zero();\n            else r = product(r,p[b]);\n            for (int j =\
    \ 0; j < b && k+j < len; ++j) {\n                if (c[k+j] == T(0)) continue;\n\
    \                for (int t = 0; t < size(); ++t) r[t] = r[t]+c[k+j]*p[j][t];\n\
    \            }\n        }\n        return r;\n    }\n\n    V exp(const V& f) const\
    \ { return factorial_series(f,-1); }\n    V sin(const V& f) const { return factorial_series(f,1);\
    \ }\n    V cos(const V& f) const { return factorial_series(f,0); }\n    V log(const\
    \ V& f) const {\n        V x = without_one(f), c(degree()+1,T(0));\n        for\
    \ (int i = 1; i <= degree(); ++i) {\n            T u = T(i).inv();\n         \
    \   c[i] = i%2 ? u : T(0)-u;\n        }\n        return compose(c,x);\n    }\n\
    \    // Generalized binomial series. alpha must be central.\n    V pow_unit(const\
    \ V& f,const T& alpha) const {\n        V x = without_one(f), c(degree()+1,T(1));\n\
    \        for (int i = 1; i <= degree(); ++i)\n            c[i] = c[i-1]*(alpha-T(i-1))*T(i).inv();\n\
    \        return compose(c,x);\n    }\n    V sqrt(const V& f) const { return pow_unit(f,T(2).inv());\
    \ }\n    V root(const V& f,const T& k) const {\n        if (k == T(0)) throw std::domain_error(\"\
    QuotientSeries: zero root degree\");\n        return pow_unit(f,k.inv());\n  \
    \  }\n\n    // 1+f+...+f^(k-1), with no division or invertibility assumptions.\n\
    \    V geometric_sum(const V& f,U k) const {\n        check(f);\n        if (!k)\
    \ return zero();\n        if (f[0] == T(0))\n            return compose(V(std::min<U>(k,degree()+1),T(1)),f);\n\
    \        V p = f, r = one();\n        for (int i = int(std::bit_width(k))-2; i\
    \ >= 0; --i) {\n            V z = product(p,r);\n            for (int j = 0; j\
    \ < size(); ++j) r[j] = r[j]+z[j];\n            if (i || ((k>>i)&1)) p = square(p);\n\
    \            if ((k>>i)&1) {\n                for (int j = 0; j < size(); ++j)\
    \ r[j] = r[j]+p[j];\n                if (i) p = product(p,f);\n            }\n\
    \        }\n        return r;\n    }\n};\n\nusing QuotientSeries998 = QuotientSeries<daily::ntt998::mint,quotient_detail::Ntt998>;\n\
    } // namespace eez::fast\n"
  dependsOn:
  - fast/math/QuotientAlgebra.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/math/QuotientSeries.hpp
  requiredBy:
  - tests/quotient_series.cpp
  - fast/math/QuotientSeriesAvx2.hpp
  timestamp: '2026-12-30 19:08:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/math/QuotientSeries.hpp
layout: document
title: "\u5546\u96C6\u5408\u4E0A\u306E\u30C7\u30A3\u30EA\u30AF\u30EC\u7573\u307F\u8FBC\
  \u307F\u30FB\u9006\u5143\u30FB\u51AA\u30FB\u5BFE\u6570\u30FB\u6307\u6570\uFF08\u5BFE\
  \u6570 NTT\uFF09"
---

## 問題

整数 $1\le N<2^{42}$ と、異なる正の商 $x=\lfloor N/d\rfloor$ ごとの累積和 $F(x)=\sum_{i\le x}f(i)$ が与えられる。
ディリクレ積 $H(x)=\sum_{ij\le x}f(i)g(j)$、除算、形式的な冪や指数などを同じ商すべてについて求める。

入力も出力も商の昇順に並ぶ累積和表。先頭は $f(1)$、末尾は $F(N)$。積の単位元 $\delta$ は係数では $\delta(1)=1$、$\delta(i>1)=0$ なので、表では全要素が 1 になる。

## 使用例

$\zeta$ の係数をすべて 1 とすれば、$\zeta^2$ の係数は約数の個数、$\zeta^{-1}$ の係数はメビウス関数になる。

```cpp
#include "fast/math/QuotientSeries.hpp"
#include <cassert>

int main() {
    eez::fast::QuotientSeries998 q(10);
    auto zeta = q.zero();
    for (int i = 0; i < q.size(); ++i) zeta[i] = q.point(i);
    auto tau = q.square(zeta);
    assert(tau.back() == 27);
    assert(q.inverse(zeta).back() == -1);
    assert(q.solve_left(zeta, tau) == zeta);
    assert(q.exp(q.log(zeta)) == zeta);
    assert(q.pow(zeta, 3) == q.product(tau, zeta));
}
```

## 実装の選択

- `eez::fast::QuotientSeries<T> q(N)` は [双曲線法](https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html) を使う。小さな $N$ や一般の環向け。
- `eez::fast::QuotientSeries998 q(N)` は法 998244353 の対数 NTT 版。係数は `eez::daily::ntt998::mint`。
- `fast/math/QuotientSeriesAvx2.hpp` を include すると `eez::fast::QuotientSeriesAvx2 q(N)` を使える。係数は `eez::ntt998::mint`。GCC で `-O3 -mavx2 -mbmi -mbmi2 -mpopcnt -mlzcnt` を指定し、対応 CPU で実行する。
- `QuotientSeries<T, Conv> q(N, conv, limit)` では通常の多項式の線形畳み込みを指定できる。定数オブジェクトとして呼べる `conv(a,b)` は積順を保ち、長さ $|a|+|b|-1$ の vector を返すこと。`limit` は畳み込みの出力長の上限（64 以上、既定 $2^{23}$）。小さくすると丸め誤差の補正が増える。

## API

以下の積・冪はすべてディリクレ積。表は `std::vector<T>` で、`size()`、`point(i)`、`index(x)` は QuotientAlgebra と共通。`degree()` は $D=\lfloor\log_2 N\rfloor$ を返す。

| 呼び出し | 結果・条件 |
| --- | --- |
| `zero(), one()` | 零元、単位元 $\delta$ |
| `product(f,g), square(f)` | $f*g, f*f$ |
| `solve_left(f,h), solve_right(f,h)` | それぞれ $f*g=h, g*f=h$ を解いて $g$ を返す |
| `inverse(f)` | $f^{-1}$。除算と逆元は最後の引数に $f(1)$ の両側逆元を明示してもよい |
| `pow(f,k)` | 64 bit までの整数冪。0 乗は単位元、負の冪には逆元が必要 |
| `geometric_sum(f,k)` | $\sum_{0\le j<k}f^j$。$k$ は非負の uint64、除算不要 |
| `compose(c,f)` | 通常の係数列 $c$ を定数項から渡し、$\sum c_j f^j$ を計算。$f(1)=0$、係数を左から掛ける |
| `log(f)` | $f(1)=1$ で $\log f$ |
| `exp(f), sin(f), cos(f)` | $f(1)=0$ でそれぞれの Taylor 展開 |
| `pow_unit(f,a)` | $f(1)=1$ で一般化二項展開による $f^a$。$a$ は他の係数と可換 |
| `sqrt(f), root(f,k)` | $f(1)=1$ で先頭係数が 1 の平方根・$k$ 乗根。$2,k$ はそれぞれ可逆 |

除算・逆元の逆係数を省略すると `f[0].inv()` を使う。積・左右の除算・合成は非可換環にも対応する。Taylor 展開と二項展開では $1,\ldots,D$ が可逆で `T(i).inv()` が使えること。長さや先頭係数の条件違反、明示した逆係数の誤りは `std::invalid_argument`。自動で反転する先頭係数や根の次数が 0 なら `std::domain_error`。

## アルゴリズム

$M=\lfloor\sqrt N\rfloor$, $H=\lfloor N/(M+1)\rfloor$ とする。$1$ から $M$ の係数は累積和の差分で得る。まずこの範囲で約数篩を行う。除算の場合も、未知の $g(1),\ldots,g(M)$ はここで確定する。

大きい商 $x=\lfloor N/d\rfloor$ に対して、$i,j\le M$ かつ $ijd\le N$ の項をまとめて求める。$s$ を対数の倍率として、$s\log_2 i$ を上側へ丸めた位置に係数を加え、線形畳み込み後に累積和を取る。$s\log_2(N/d)$ の下界までを採用すれば余分な項は入らない。

`log_lower` は仮数を固定小数点 Q63 で正規化し、32 回の二乗で対数の小数部を取り出す。各切り捨ての対数誤差は $2^{-62}$ 未満で、元の対数に換算すると幾何級数で抑えられる。返り値は $2^{32}\log_2 i$ の下界で誤差は 2 未満。この誤差も含め、取りこぼす組は
$\log_2(N/(ijd))<(2+8s/2^{32})/s$ を満たす。$s\le M<2^{21}$ より $N-ijd<1.4N/s$。
そこでこの短区間を区間篩で素因数分解し、素因数の指数を 3 つの添字に割り振る。等しい部分積の対称性を省き、最後に添字の順序を復元して、取りこぼした項だけを足す。

$i,j$ の双方が $M$ を超える項はない。一方だけが超える項には
$\sum_{i\le H/d} f(i)(G(\lfloor N/(id)\rfloor)-G(M))$
と左右を入れ替えた和を使う。除算では $i=1$ の未知項を分離すると、残りは小さい商から決まる。したがって逆元・左右の除算も線形畳み込みは 1 回で足りる。

$f(1)=0$ のときは $f^j$ の最初の非零係数が現れ得る添字は $2^j$ 以上なので $f^{D+1}=0$。合成は $D$ 次で打ち切り、約 $\sqrt{D+1}$ 項ずつに分けてブロック単位で Horner 法を使う。対数や指数にも同じ合成を使う。

## 計算量

積・除算・逆元 1 回の時間を $P$ とする。

- 双曲線法は $P=O(N^{3/4})$、空間 $O(M)$。
- 対数 NTT は $P=O((s+N/s)\log^2 N)$、空間 $O(M\log N)$。$s=\min(M,\lfloor(\lfloor\mathrm{limit}/2\rfloor-2)/(1+\lfloor\log_2 M\rfloor)\rfloor)$。$s=\Theta(M)$ なら $P=O(\sqrt N\log^2 N)$。補正の列挙数は [Shiu の評価（補題 12）](https://arxiv.org/pdf/1805.05123) を三重約数関数に適用すると $O((N/s)\log^2 N)$。
- 整数冪・等比和は $O(P\log(2+|k|))$ 時間。合成・対数・指数・三角関数・二項展開・根は $O(P\sqrt{D+1}+M(D+1))$ 時間、積の作業領域に加えて $O(M\sqrt{D+1})$ 空間。

## 検証

`tests/quotient_series.cpp` は双曲線法との全商比較、平方数と $M(M+1)$ の前後、短い NTT 上限、非可換な 2 次行列の左右除算、合成の逐次評価、指数と対数の往復などを検証する。
