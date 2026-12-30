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
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums
    links:
    - https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums\"\
    \n#line 2 \"fast/math/QuotientAlgebra.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html\n\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ t;std::cin>>t;\n using F=eez::daily::ntt998::mint;using Q=eez::fast::QuotientAlgebra<F>;\n\
    \ while(t--){uint64_t n;std::cin>>n;Q q(n);std::vector<F> a(q.size());for(F& x:a){int\
    \ z;std::cin>>z;x=F(z);}\n#ifdef INVERSE\n auto c=q.inverse(a,a[0].inv());\n#else\n\
    \ std::vector<F> b(q.size());for(F& x:b){int z;std::cin>>z;x=F(z);}auto c=q.product(a,b);\n\
    #endif\n for(int i=0;i<q.size();++i)std::cout<<c[i].val()<<(i+1==q.size()?'\\\
    n':' ');\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums\"\
    \n#include \"../../fast/math/QuotientAlgebra.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ t;std::cin>>t;\n using F=eez::daily::ntt998::mint;using Q=eez::fast::QuotientAlgebra<F>;\n\
    \ while(t--){uint64_t n;std::cin>>n;Q q(n);std::vector<F> a(q.size());for(F& x:a){int\
    \ z;std::cin>>z;x=F(z);}\n#ifdef INVERSE\n auto c=q.inverse(a,a[0].inv());\n#else\n\
    \ std::vector<F> b(q.size());for(F& x:b){int z;std::cin>>z;x=F(z);}auto c=q.product(a,b);\n\
    #endif\n for(int i=0;i<q.size();++i)std::cout<<c[i].val()<<(i+1==q.size()?'\\\
    n':' ');\n }\n}\n"
  dependsOn:
  - fast/math/QuotientAlgebra.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 19:08:13+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp.html
title: verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
---
