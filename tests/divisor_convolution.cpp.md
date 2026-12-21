---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/DivisorConvolution.hpp
    title: "\u7D04\u6570\u5909\u63DB\u30FBGCD / LCM \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/divisor_convolution.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n#line 2\
    \ \"daily/convolution/DivisorConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/DivisorConvolution.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#line 6 \"daily/convolution/DivisorConvolution.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#include <vector>\n#line 2 \"daily/math/Factor64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n#include\
    \ <algorithm>\n#line 5 \"daily/math/Factor64.hpp\"\n#include <bit>\n#line 11 \"\
    daily/math/Factor64.hpp\"\n\nnamespace eez::daily {\n\nnamespace factor64_detail\
    \ {\nusing U = std::uint64_t;\ninline constexpr std::array<U, 12> bases{2, 3,\
    \ 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\
    \ninline U mul(U a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n);\
    \ }\n\ninline U pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a =\
    \ mul(a, a, n))\n        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline\
    \ U random(U& s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \    return z ^ (z >> 31);\n}\n\ninline U difference(U a, U b) { return a < b\
    \ ? b - a : a - b; }\n\ninline U split(U n, U& state) {\n    constexpr U batch\
    \ = 128, limit = U(1) << 19;\n    for (;;) {\n        const U c = 1 + random(state)\
    \ % (n - 1);\n        U y = 1 + random(state) % (n - 1);\n        const auto step\
    \ = [&](U x) {\n            const U z = mul(x, x, n);\n            return z <\
    \ n - c ? z + c : z - (n - c);\n        };\n        U g = 1, x = 0, last = 0,\
    \ len = 0;\n        for (U r = 1; r <= limit && g == 1; r *= 2) {\n          \
    \  x = y;\n            for (U i = 0; i < r; ++i) y = step(y);\n            for\
    \ (U i = 0; i < r && g == 1; i += len) {\n                last = y;\n        \
    \        len = std::min(batch, r - i);\n                U product = 1;\n     \
    \           for (U j = 0; j < len; ++j) {\n                    y = step(y);\n\
    \                    product = mul(product, difference(x, y), n);\n          \
    \      }\n                g = std::gcd(product, n);\n            }\n        }\n\
    \        if (g == n) {\n            for (U j = 0; j < len; ++j) {\n          \
    \      last = step(last);\n                g = std::gcd(difference(x, last), n);\n\
    \                if (g > 1 && g < n) return g;\n            }\n        } else\
    \ if (g > 1) return g;\n    }\n}\n\n} // namespace factor64_detail\n\ninline bool\
    \ is_prime_64(std::uint64_t n) {\n    using namespace factor64_detail;\n    if\
    \ (n < 2) return false;\n    for (U p : bases) if (n % p == 0) return n == p;\n\
    \    const int s = std::countr_zero(n - 1);\n    const U d = (n - 1) >> s;\n \
    \   for (U a : bases) {\n        U x = pow(a, d, n);\n        if (x == 1 || x\
    \ == n - 1) continue;\n        for (int k = 1; k < s && x != n - 1; ++k) x = mul(x,\
    \ x, n);\n        if (x != n - 1) return false;\n    }\n    return true;\n}\n\n\
    inline std::vector<std::uint64_t> factorize_64(\n    std::uint64_t n, std::uint64_t\
    \ seed = factor64_detail::default_seed) {\n    using namespace factor64_detail;\n\
    \    if (!n) throw std::invalid_argument(\"zero has no finite prime factorization\"\
    );\n    U state = seed ^ n;\n    std::vector<U> factors;\n    for (U p : bases)\n\
    \        for (; n % p == 0; n /= p) factors.push_back(p);\n    const auto visit\
    \ = [&](const auto& self, U x) -> void {\n        if (x == 1) return;\n      \
    \  if (is_prime_64(x)) { factors.push_back(x); return; }\n        const U d =\
    \ split(x, state);\n        self(self, d);\n        self(self, x / d);\n    };\n\
    \    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n    return\
    \ factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n    std::uint64_t\
    \ n, std::uint64_t seed = factor64_detail::default_seed) {\n    const auto p =\
    \ factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n    for (std::size_t\
    \ l = 0, r; l < p.size(); l = r) {\n        r = l;\n        const std::size_t\
    \ old = result.size();\n        std::uint64_t power = 1;\n        for (; r < p.size()\
    \ && p[r] == p[l]; ++r) {\n            power *= p[l];\n            for (std::size_t\
    \ j = 0; j < old; ++j) {\n                const auto d = result[j] * power; //\
    \ A divisor of n.\n                result.push_back(d);\n            }\n     \
    \   }\n    }\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n} // namespace eez::daily\n#line 10 \"daily/convolution/DivisorConvolution.hpp\"\
    \n\nnamespace eez::daily {\nenum class DivisorFold { gcd, lcm };\n\n// gcd uses\
    \ upper (multiple) sums; lcm uses lower (divisor) sums.\ntemplate<bool Inverse=false,class\
    \ T>\nvoid divisor_transform(std::vector<T>& a,DivisorFold kind) {\n    using\
    \ S=std::size_t;\n    const S n=a.size();\n    std::vector<bool> composite(n);\n\
    \    for (S p=2;p && p<=n;++p) if(!composite[p-1]) {\n        if(p<=n/p) for(S\
    \ i=p*p;;i+=p) {\n            composite[i-1]=true;\n            if(n-i<p) break;\n\
    \        }\n        const bool lower=kind==DivisorFold::lcm;\n        const auto\
    \ step=[&](S i) {\n            const S x=lower?i*p-1:i-1,y=lower?i-1:i*p-1;\n\
    \            if constexpr(Inverse) a[x]=a[x]-a[y];\n            else a[x]=a[x]+a[y];\n\
    \        };\n        if(lower!=Inverse) for(S i=1;i<=n/p;++i) step(i);\n     \
    \   else for(S i=n/p;i>0;--i) step(i);\n    }\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ divisor_convolution(std::vector<T> a,std::vector<T> b,DivisorFold kind) {\n\
    \    if(a.size()!=b.size()) throw std::invalid_argument(\"unequal dense divisor\
    \ widths\");\n    divisor_transform(a,kind);\n    divisor_transform(b,kind);\n\
    \    for(std::size_t i=0;i<a.size();++i) a[i]=a[i]*b[i];\n    divisor_transform<true>(a,kind);\n\
    \    return a;\n}\n\nclass DivisorLattice {\n    using U=std::uint64_t;\n    using\
    \ S=std::size_t;\n    struct Axis {U prime; S stride,radix;};\n    U modulus_;\n\
    \    std::vector<Axis> axes_;\n    std::vector<U> divisors_;\npublic:\n    explicit\
    \ DivisorLattice(U modulus,S max_entries=1'000'000):modulus_(modulus) {\n    \
    \    if(!modulus) throw std::invalid_argument(\"zero divisor modulus\");\n   \
    \     if(!max_entries) throw std::length_error(\"divisor lattice budget exceeded\"\
    );\n        const auto factors=factorize_64(modulus);\n        S size=1;\n   \
    \     for(S i=0;i<factors.size();) {\n            const U p=factors[i];\n    \
    \        S radix=1;\n            do { ++radix; } while(++i<factors.size() && factors[i]==p);\n\
    \            if(size>max_entries/radix || size>divisors_.max_size()/radix)\n \
    \               throw std::length_error(\"divisor lattice budget exceeded\");\n\
    \            axes_.push_back({p,size,radix});\n            size*=radix;\n    \
    \    }\n        divisors_.reserve(size);\n        divisors_.push_back(1);\n  \
    \      for(auto [p,s,r]:axes_)\n            for(S i=s;i<s*r;++i) divisors_.push_back(divisors_[i-s]*p);\n\
    \    }\n    std::span<const U> divisors() const { return divisors_; }\n    S index(U\
    \ d) const {\n        if(!d || modulus_%d) throw std::out_of_range(\"not a divisor\
    \ of the modulus\");\n        S id=0;\n        for(auto [p,s,r]:axes_) {\n   \
    \         while(d%p==0) {d/=p;id+=s;}\n        }\n        return id;\n    }\n\
    \    template<bool Inverse=false,class T>\n    void transform(std::vector<T>&\
    \ a,DivisorFold kind) const {\n        if(a.size()!=divisors_.size()) throw std::invalid_argument(\"\
    wrong divisor lattice width\");\n        for(auto [p,s,r]:axes_) {\n         \
    \   const bool lower=kind==DivisorFold::lcm;\n            for(S base=0;base<a.size();base+=s*r)\
    \ for(S j=0;j<s;++j) {\n                const auto step=[&](S k) {\n         \
    \           const S l=base+j+k*s,h=l+s;\n                    const S x=lower?h:l,y=lower?l:h;\n\
    \                    if constexpr(Inverse) a[x]=a[x]-a[y];\n                 \
    \   else a[x]=a[x]+a[y];\n                };\n                if(lower!=Inverse)\
    \ for(S k=0;k+1<r;++k) step(k);\n                else for(S k=r-1;k>0;--k) step(k-1);\n\
    \            }\n        }\n    }\n    template<class T>\n    std::vector<T> convolution(std::vector<T>\
    \ a,std::vector<T> b,DivisorFold kind) const {\n        transform(a,kind);\n \
    \       transform(b,kind);\n        for(S i=0;i<a.size();++i) a[i]=a[i]*b[i];\n\
    \        transform<true>(a,kind);\n        return a;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 7 \"tests/divisor_convolution.cpp\"\nusing namespace eez::daily;\n\
    struct M {\n    std::array<unsigned,4> a;\n    bool operator==(const M&)const=default;\n\
    \    friend M operator+(M x,M y){for(int i=0;i<4;++i)x.a[i]=(x.a[i]+y.a[i])%8;return\
    \ x;}\n    friend M operator-(M x,M y){for(int i=0;i<4;++i)x.a[i]=(x.a[i]+8-y.a[i])%8;return\
    \ x;}\n    friend M operator*(M x,M y){\n        M z{};\n        for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)for(int k=0;k<2;++k)\n            z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%8;\n\
    \        return z;\n    }\n};\nint main(){\n    std::mt19937 rng(7741);\n    using\
    \ U=std::uint64_t;\n    for(int t=0;t<1000;++t){\n        const U q=t==0?std::numeric_limits<U>::max():1+rng()%1200;\n\
    \        const DivisorLattice lattice(q);\n        const auto ds=lattice.divisors();\n\
    \        const auto fill=[&](std::size_t n){\n            std::vector<M> a(n);\n\
    \            for(auto& m:a) for(auto& x:m.a) x=rng()%8;\n            return a;\n\
    \        };\n        auto a=fill(ds.size()),b=fill(ds.size());\n        for(auto\
    \ op:{DivisorFold::gcd,DivisorFold::lcm}){\n            std::vector<M> ans(a.size());\n\
    \            for(std::size_t i=0;i<a.size();++i) {\n                assert(lattice.index(ds[i])==i);\n\
    \                for(std::size_t j=0;j<b.size();++j){\n                    const\
    \ auto d=op==DivisorFold::gcd?std::gcd(ds[i],ds[j]):std::lcm(ds[i],ds[j]);\n \
    \                   const auto k=lattice.index(d);\n                    ans[k]=ans[k]+a[i]*b[j];\n\
    \                }\n            }\n            assert(lattice.convolution(a,b,op)==ans);\n\
    \            const U n=rng()%99;\n            auto x=fill(n),y=fill(n);\n    \
    \        auto z=x;\n            divisor_transform(z,op);\n            divisor_transform<true>(z,op);\n\
    \            assert(z==x);\n            ans.assign(n,M{});\n            for(U\
    \ i=1;i<=n;++i)for(U j=1;j<=n;++j){\n                const U d=op==DivisorFold::gcd?std::gcd(i,j):std::lcm(i,j);\n\
    \                if(d<=n) ans[d-1]=ans[d-1]+x[i-1]*y[j-1];\n            }\n  \
    \          assert(divisor_convolution(x,y,op)==ans);\n        }\n    }\n    try{(void)DivisorLattice(0);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)DivisorLattice(72,11);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)DivisorLattice(72).index(5);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{(void)divisor_convolution(std::vector<M>(1),std::vector<M>(),DivisorFold::gcd);assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  code: "#include <array>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include \"../daily/convolution/DivisorConvolution.hpp\"\n\
    using namespace eez::daily;\nstruct M {\n    std::array<unsigned,4> a;\n    bool\
    \ operator==(const M&)const=default;\n    friend M operator+(M x,M y){for(int\
    \ i=0;i<4;++i)x.a[i]=(x.a[i]+y.a[i])%8;return x;}\n    friend M operator-(M x,M\
    \ y){for(int i=0;i<4;++i)x.a[i]=(x.a[i]+8-y.a[i])%8;return x;}\n    friend M operator*(M\
    \ x,M y){\n        M z{};\n        for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int\
    \ k=0;k<2;++k)\n            z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%8;\n\
    \        return z;\n    }\n};\nint main(){\n    std::mt19937 rng(7741);\n    using\
    \ U=std::uint64_t;\n    for(int t=0;t<1000;++t){\n        const U q=t==0?std::numeric_limits<U>::max():1+rng()%1200;\n\
    \        const DivisorLattice lattice(q);\n        const auto ds=lattice.divisors();\n\
    \        const auto fill=[&](std::size_t n){\n            std::vector<M> a(n);\n\
    \            for(auto& m:a) for(auto& x:m.a) x=rng()%8;\n            return a;\n\
    \        };\n        auto a=fill(ds.size()),b=fill(ds.size());\n        for(auto\
    \ op:{DivisorFold::gcd,DivisorFold::lcm}){\n            std::vector<M> ans(a.size());\n\
    \            for(std::size_t i=0;i<a.size();++i) {\n                assert(lattice.index(ds[i])==i);\n\
    \                for(std::size_t j=0;j<b.size();++j){\n                    const\
    \ auto d=op==DivisorFold::gcd?std::gcd(ds[i],ds[j]):std::lcm(ds[i],ds[j]);\n \
    \                   const auto k=lattice.index(d);\n                    ans[k]=ans[k]+a[i]*b[j];\n\
    \                }\n            }\n            assert(lattice.convolution(a,b,op)==ans);\n\
    \            const U n=rng()%99;\n            auto x=fill(n),y=fill(n);\n    \
    \        auto z=x;\n            divisor_transform(z,op);\n            divisor_transform<true>(z,op);\n\
    \            assert(z==x);\n            ans.assign(n,M{});\n            for(U\
    \ i=1;i<=n;++i)for(U j=1;j<=n;++j){\n                const U d=op==DivisorFold::gcd?std::gcd(i,j):std::lcm(i,j);\n\
    \                if(d<=n) ans[d-1]=ans[d-1]+x[i-1]*y[j-1];\n            }\n  \
    \          assert(divisor_convolution(x,y,op)==ans);\n        }\n    }\n    try{(void)DivisorLattice(0);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)DivisorLattice(72,11);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)DivisorLattice(72).index(5);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{(void)divisor_convolution(std::vector<M>(1),std::vector<M>(),DivisorFold::gcd);assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  dependsOn:
  - daily/convolution/DivisorConvolution.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: tests/divisor_convolution.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/divisor_convolution.cpp
layout: document
redirect_from:
- /library/tests/divisor_convolution.cpp
- /library/tests/divisor_convolution.cpp.html
title: tests/divisor_convolution.cpp
---
