---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/CyclicBlocks.hpp
    title: "\u884C\u5217\u306E\u5DE1\u56DE\u30D6\u30ED\u30C3\u30AF\u5206\u89E3\u30FB\
      \u7D2F\u4E57\u30FB\u7D2F\u4E57\u30D9\u30AF\u30C8\u30EB\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/pow_of_matrix
    links:
    - https://judge.yosupo.jp/problem/pow_of_matrix
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n#line 2 \"\
    fast/linear-algebra/CyclicBlocks.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CyclicBlocks.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n// Deterministic\
    \ decomposition over an exact field. No factorization and\n// no assumption that\
    \ the matrix is cyclic or that the field is large.\ntemplate<class F>\nclass CyclicBlocks\
    \ {\npublic:\n    using Vector = std::vector<F>;\n    using Matrix = std::vector<Vector>;\n\
    \nprivate:\n    int n_ = 0;\n    Matrix s_, inv_, blocks_;\n    Vector minimum_{F(1)};\n\
    \n    static Vector zero(int n) { return Vector(n,F(0)); }\n    static Matrix\
    \ zeros(int n,int m) { return Matrix(n,zero(m)); }\n    static Matrix identity(int\
    \ n) {\n        Matrix a = zeros(n,n);\n        for (int i=0; i<n; ++i) a[i][i]=F(1);\n\
    \        return a;\n    }\n    static void axpy(Vector& v, const Vector& a, F\
    \ c) {\n        if (c == F(0)) return;\n        for (std::size_t i=0; i<a.size();\
    \ ++i) v[i]=v[i]+c*a[i];\n    }\n    static Vector times(const Matrix& a, const\
    \ Vector& v) {\n        Vector y = zero(int(a.size()));\n        for (std::size_t\
    \ i=0; i<a.size(); ++i)\n            for (std::size_t j=0; j<v.size(); ++j) y[i]=y[i]+a[i][j]*v[j];\n\
    \        return y;\n    }\n    static Matrix product(const Matrix& a, const Matrix&\
    \ b) {\n        if (a.empty()) return {};\n        Matrix c = zeros(int(a.size()),int(b[0].size()));\n\
    \        for (std::size_t i=0; i<a.size(); ++i)\n            for (std::size_t\
    \ j=0; j<b.size(); ++j) axpy(c[i],b[j],a[i][j]);\n        return c;\n    }\n \
    \   static Matrix inverse(Matrix a) {\n        int n=int(a.size());\n        Matrix\
    \ b=identity(n);\n        for (int i=0; i<n; ++i) {\n            int j=i;\n  \
    \          while (j<n && a[j][i]==F(0)) ++j;\n            if (j==n) throw std::logic_error(\"\
    not a field or invalid inverse\");\n            std::swap(a[j],a[i]);\n      \
    \      std::swap(b[j],b[i]);\n            F x=a[i][i].inv();\n            for\
    \ (F& y:a[i]) y=y*x;\n            for (F& y:b[i]) y=y*x;\n            for (j=0;\
    \ j<n; ++j) if (j!=i) {\n                F q=F(0)-a[j][i];\n                axpy(a[j],a[i],q);\n\
    \                axpy(b[j],b[i],q);\n            }\n        }\n        return\
    \ b;\n    }\n\n    static void trim(Vector& a) {\n        while (!a.empty() &&\
    \ a.back()==F(0)) a.pop_back();\n    }\n    // Monic divisor. Quotient is used\
    \ only for exact divisions.\n    static Vector divide(Vector a, const Vector&\
    \ b, bool quotient=false) {\n        int n=int(a.size()), m=int(b.size());\n \
    \       Vector q=zero(std::max(0,n-m+1));\n        for (int i=n-m; i>=0; --i)\
    \ {\n            F c=a[i+m-1];\n            q[i]=c;\n            for (int j=0;\
    \ j<m; ++j) a[i+j]=a[i+j]-c*b[j];\n        }\n        if (quotient) return q;\n\
    \        trim(a);\n        return a;\n    }\n    static Vector gcd(Vector a, Vector\
    \ b) {\n        while (!b.empty()) {\n            F x=b.back().inv();\n      \
    \      for (F& y:b) y=y*x;\n            Vector r=divide(std::move(a),b);\n   \
    \         a=std::move(b);\n            b=std::move(r);\n        }\n        return\
    \ a;\n    }\n    static Vector multiply(const Vector& a,const Vector& b) {\n \
    \       if (a.empty() || b.empty()) return {};\n        Vector c=zero(int(a.size()+b.size()-1));\n\
    \        for (std::size_t i=0; i<a.size(); ++i)\n            for (std::size_t\
    \ j=0; j<b.size(); ++j)\n                c[i+j]=c[i+j]+a[i]*b[j];\n        return\
    \ c;\n    }\n\n    struct Orbit {\n        Matrix columns; // Transposed Krylov\
    \ basis W.\n        std::vector<int> pivots;\n        Vector polynomial;\n   \
    \ };\n    static Orbit orbit(const Matrix& a,Vector v) {\n        Orbit z;\n \
    \       int n=int(v.size());\n        Matrix rows, expressions;\n        for (int\
    \ i=0;; ++i) {\n            Vector y=v, f=zero(i+1);\n            f[i]=F(1);\n\
    \            for (int j=0; j<i; ++j) {\n                F c=F(0)-y[z.pivots[j]];\n\
    \                axpy(y,rows[j],c);\n                axpy(f,expressions[j],c);\n\
    \            }\n            int j=0;\n            while (j<n && y[j]==F(0)) ++j;\n\
    \            if (j==n) {\n                z.polynomial=std::move(f);\n       \
    \         return z;\n            }\n            F x=y[j].inv();\n            for\
    \ (F& b:y) b=b*x;\n            for (F& b:f) b=b*x;\n            rows.push_back(std::move(y));\n\
    \            expressions.push_back(std::move(f));\n            z.pivots.push_back(j);\n\
    \            z.columns.push_back(v);\n            v=times(a,v);\n        }\n \
    \   }\n    static Vector apply_poly(const Orbit& z,const Vector& f) {\n      \
    \  Vector y=zero(int(z.columns.front().size()));\n        if (f!=z.polynomial)\n\
    \            for (std::size_t j=0; j<f.size(); ++j) axpy(y,z.columns[j],f[j]);\n\
    \        return y;\n    }\n    // If g does not divide f, extract from g the complete\
    \ prime powers\n    // with higher exponent than in f. Combining coprime components\
    \ yields\n    // a vector with annihilator lcm(f,g), strictly increasing the degree.\n\
    \    static Vector grow(const Orbit& a,const Orbit& b) {\n        const auto&\
    \ f=a.polynomial;\n        const auto& g=b.polynomial;\n        Vector h=divide(g,gcd(f,g),true),\
    \ left=g;\n        if (h.size()<=1) throw std::logic_error(\"field arithmetic\"\
    );\n        for (;;) {\n            Vector shared=gcd(left,h);\n            if\
    \ (shared.size()==1) break;\n            left=divide(std::move(left),shared,true);\n\
    \        }\n        Vector v=apply_poly(a,gcd(f,divide(g,left,true)));\n     \
    \   axpy(v,apply_poly(b,left),F(1));\n        return v;\n    }\n\n    // Extract\
    \ one invariant direct summand in the current basis E.\n    void peel(Matrix&\
    \ a, Matrix& e) {\n        int n=int(a.size()), offset=n_-n;\n        Vector seed=zero(n);\n\
    \        seed[0]=F(1);\n        for (;;) {\n            Orbit z=orbit(a,std::move(seed));\n\
    \            const auto& f=z.polynomial;\n            int d=int(f.size())-1;\n\
    \            Matrix w=zeros(n,d);\n            for (int i=0;i<n;++i)\n       \
    \         for (int j=0;j<d;++j) w[i][j]=z.columns[j][i];\n            Matrix left,\
    \ r;\n            if (d<n) {\n                Matrix pivot;\n                for\
    \ (int i:z.pivots) pivot.push_back(w[i]);\n                r=inverse(std::move(pivot));\n\
    \                // u W = (0,...,0,1). Then K W has a unit antidiagonal.\n   \
    \             Vector u=zero(n), check=zero(n);\n                for (int i=0;i<d;++i)\
    \ u[z.pivots[i]]=r.back()[i];\n                Matrix k;\n                for\
    \ (int i=0;i<d;++i) {\n                    axpy(check,u,f[i]);\n             \
    \       Vector next=zero(n);\n                    for (int j=0;j<n;++j) axpy(next,a[j],u[j]);\n\
    \                    k.push_back(std::move(u));\n                    u=std::move(next);\n\
    \                }\n                axpy(check,u,F(1));\n                int j=0;\n\
    \                while (j<n && check[j]==F(0)) ++j;\n                if (j<n)\
    \ {\n                    // u f(A) e_j != 0 witnesses f(A) e_j != 0.\n       \
    \             Vector unit=zero(n);\n                    unit[j]=F(1);\n      \
    \              seed=grow(z,orbit(a,std::move(unit)));\n                    continue;\n\
    \                }\n                left=product(inverse(product(k,w)),k);\n \
    \           }\n            minimum_=multiply(divide(minimum_,gcd(minimum_,f),true),f);\n\
    \            blocks_.push_back(f);\n            Matrix global=product(e,w);\n\
    \            for (int i=0;i<n_;++i)\n                std::copy(global[i].begin(),global[i].end(),s_[i].begin()+offset);\n\
    \            if (d==n) {\n                a.clear();\n                return;\n\
    \            }\n\n            // ker(K) is invariant and complementary to W. Nonpivot\n\
    \            // coordinate vectors projected by I-W*left form its basis.\n   \
    \         std::vector<bool> used(n);\n            for (int i:z.pivots) used[i]=true;\n\
    \            std::vector<int> keep;\n            for (int i=0;i<n;++i) if (!used[i])\
    \ keep.push_back(i);\n            int m=n-d;\n            Matrix next_e=zeros(n_,m),\
    \ next_a=zeros(m,m);\n            for (int i=0;i<n_;++i) for (int j=0;j<m;++j)\
    \ {\n                F x=e[i][keep[j]];\n                for (int t=0;t<d;++t)\
    \ x=x-global[i][t]*left[t][keep[j]];\n                next_e[i][j]=x;\n      \
    \      }\n            // Quotient coordinates of x: x_N - W_N W_P^{-1} x_P.\n\
    \            Matrix wr=product(w,r);\n            for (int i=0;i<m;++i) for (int\
    \ j=0;j<m;++j) {\n                F x=a[keep[i]][keep[j]];\n                for\
    \ (int t=0;t<d;++t) x=x-wr[keep[i]][t]*a[z.pivots[t]][keep[j]];\n            \
    \    next_a[i][j]=x;\n            }\n            a=std::move(next_a);\n      \
    \      e=std::move(next_e);\n            return;\n        }\n    }\n\n    static\
    \ Vector remainder(std::uint64_t k,const Vector& f) {\n        Vector b{F(1)},\
    \ x=divide({F(0),F(1)},f);\n        while (k) {\n            if (k&1) b=divide(multiply(b,x),f);\n\
    \            k>>=1;\n            if (k) x=divide(multiply(x,x),f);\n        }\n\
    \        b.resize(f.size()-1,F(0));\n        return b;\n    }\npublic:\n    explicit\
    \ CyclicBlocks(Matrix a) {\n        if (a.size()>INT_MAX/4) throw std::length_error(\"\
    matrix size\");\n        for (const auto& row:a) if (row.size()!=a.size())\n \
    \           throw std::invalid_argument(\"square matrix required\");\n       \
    \ n_=int(a.size());\n        Matrix e=identity(n_);\n        s_=zeros(n_,n_);\n\
    \        while (!a.empty()) peel(a,e);\n        inv_=inverse(s_);\n    }\n   \
    \ const Matrix& basis() const { return s_; }\n    const Matrix& inverse_basis()\
    \ const { return inv_; }\n    // Monic polynomials, low coefficient first. Not\
    \ a divisibility chain.\n    const Matrix& blocks() const { return blocks_; }\n\
    \    const Vector& minimal_polynomial() const { return minimum_; }\n\n    Vector\
    \ apply(std::uint64_t k, const Vector& v) const {\n        if (v.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"vector length\");\n        Vector x=times(inv_,v);\n\
    \        int pos=0;\n        for (const auto& f:blocks_) {\n            int d=int(f.size())-1;\n\
    \            Vector y(x.begin()+pos,x.begin()+pos+d);\n            y=divide(multiply(y,remainder(k,f)),f);\n\
    \            y.resize(d,F(0));\n            std::copy(y.begin(),y.end(),x.begin()+pos);\n\
    \            pos+=d;\n        }\n        return times(s_,x);\n    }\n    Matrix\
    \ power(std::uint64_t k) const {\n        Matrix a=zeros(n_,n_);\n        int\
    \ pos=0;\n        for (const auto& f:blocks_) {\n            int d=int(f.size())-1;\n\
    \            auto x=remainder(k,f);\n            for (int j=0; j<d; ++j) {\n \
    \               for (int i=0; i<d; ++i) axpy(a[pos+i],inv_[pos+j],x[i]);\n   \
    \             F last=x.back();\n                for (int i=d-1;i>0;--i) x[i]=x[i-1]-last*f[i];\n\
    \                x[0]=F(0)-last*f[0];\n            }\n            pos+=d;\n  \
    \      }\n        return product(s_,a);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #include <cstddef>\n#line 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n;std::uint64_t k;if(!(std::cin>>n>>k))return 1;\n using Mint=eez::daily::ntt998::mint;using\
    \ D=eez::fast::CyclicBlocks<Mint>;\n D::Matrix a(n,D::Vector(n));for(auto& row:a)for(auto&\
    \ x:row){int v;std::cin>>v;x=Mint(v);}\n D d(a);auto p=d.power(k);for(auto& row:p){for(int\
    \ j=0;j<n;++j)std::cout<<row[j].val()<<(j==n-1?'\\n':' ');}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n#include\
    \ \"../../fast/linear-algebra/CyclicBlocks.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n;std::uint64_t k;if(!(std::cin>>n>>k))return 1;\n using Mint=eez::daily::ntt998::mint;using\
    \ D=eez::fast::CyclicBlocks<Mint>;\n D::Matrix a(n,D::Vector(n));for(auto& row:a)for(auto&\
    \ x:row){int v;std::cin>>v;x=Mint(v);}\n D d(a);auto p=d.power(k);for(auto& row:p){for(int\
    \ j=0;j<n;++j)std::cout<<row[j].val()<<(j==n-1?'\\n':' ');}\n}\n"
  dependsOn:
  - fast/linear-algebra/CyclicBlocks.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp.html
title: verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
---
