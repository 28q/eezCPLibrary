---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/ArbitraryModConvolution.hpp
    title: "\u4EFB\u610F\u306E 32 \u30D3\u30C3\u30C8\u56FA\u5B9A\u6CD5\u306E\u7573\
      \u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/harmonic_number.cpp
    title: tests/harmonic_number.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/math/HarmonicNumber.hpp.html
    - https://codeforces.com/blog/entry/160387
    - https://github.com/28q/eezCPLibrary/blob/main/fast/math/HarmonicNumber.hpp
  bundledCode: "#line 2 \"fast/math/HarmonicNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/HarmonicNumber.hpp.html\n\
    #line 2 \"daily/convolution/ArbitraryModConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ArbitraryModConvolution.hpp.html\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n\
    #line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n#include <ostream>\n#line\
    \ 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily {\n\ntemplate<std::uint32_t\
    \ P>\nclass ModInt {\n    static_assert(P >= 2);\n    std::uint32_t v_ = 0;\n\n\
    public:\n    constexpr ModInt() = default;\n    template<std::integral I>\n  \
    \  constexpr ModInt(I x) {\n        if constexpr (std::signed_integral<I>) {\n\
    \            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);\n\
    \            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);\n        } else\
    \ {\n            v_ = static_cast<std::uint64_t>(x) % P;\n        }\n    }\n \
    \   static constexpr std::uint32_t modulus() { return P; }\n    constexpr std::uint32_t\
    \ value() const { return v_; }\n    constexpr ModInt& operator+=(ModInt b) {\n\
    \        const auto s = std::uint64_t(v_) + b.v_;\n        v_ = static_cast<std::uint32_t>(s\
    \ < P ? s : s - P);\n        return *this;\n    }\n    constexpr ModInt& operator-=(ModInt\
    \ b) {\n        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);\n        return\
    \ *this;\n    }\n    constexpr ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"daily/convolution/ArbitraryModConvolution.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#line 8 \"daily/convolution/ArbitraryModConvolution.hpp\"\
    \n#include <span>\n#line 10 \"daily/convolution/ArbitraryModConvolution.hpp\"\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace arbitrary_conv_detail {\n\
    using U=std::uint32_t;\nusing W=std::uint64_t;\nusing Size=std::size_t;\ninline\
    \ constexpr U p=998244353,q=469762049,r=167772161;\ninline constexpr Size max_length=Size(1)<<23;\n\
    inline constexpr W pq=W(p)*q;\n\n// All three primes admit 2^23-th roots generated\
    \ by 3. Forward uses DIF\n// and inverse uses DIT, so the bit-reversed order never\
    \ needs a permutation.\ntemplate<U P,bool inverse>\nvoid transform(std::vector<ModInt<P>>&\
    \ a) {\n    using F=ModInt<P>;\n    const Size n=a.size();\n    for (Size len=inverse\
    \ ? 2 : n; len>=2 && len<=n; len=inverse ? len*2 : len/2) {\n        const Size\
    \ h=len/2;\n        const F step=F(3).pow(inverse ? P-1-(P-1)/len : (P-1)/len);\n\
    \        for (Size i=0; i<n; i+=len) {\n            F w=1;\n            for (Size\
    \ j=i; j<i+h; ++j,w*=step) {\n                F u=a[j],v=a[j+h];\n           \
    \     if constexpr (inverse) {\n                    v*=w;\n                  \
    \  a[j]=u+v;\n                    a[j+h]=u-v;\n                } else {\n    \
    \                a[j]=u+v;\n                    a[j+h]=(u-v)*w;\n            \
    \    }\n            }\n        }\n    }\n    if constexpr (inverse) {\n      \
    \  F scale=F(n).inv();\n        for (auto& x:a) x*=scale;\n    }\n}\n\ntemplate<U\
    \ P,U M>\nstd::vector<ModInt<P>> convolution(std::span<const ModInt<M>> a,std::span<const\
    \ ModInt<M>> b) {\n    const Size len=a.size()+b.size()-1,n=std::bit_ceil(len);\n\
    \    auto convert=[n](auto s) {\n        std::vector<ModInt<P>> x(n);\n      \
    \  for (Size i=0; i<s.size(); ++i) x[i]=s[i].value();\n        transform<P,false>(x);\n\
    \        return x;\n    };\n    auto x=convert(a);\n    if (a.data()==b.data()\
    \ && a.size()==b.size()) {\n        for (auto& v:x) v*=v;\n    } else {\n    \
    \    auto y=convert(b);\n        for (Size i=0; i<n; ++i) x[i]*=y[i];\n    }\n\
    \    transform<P,true>(x);\n    x.resize(len);\n    return x;\n}\n} // namespace\
    \ arbitrary_conv_detail\n\n// Exact ordinary convolution modulo any fixed 32-bit\
    \ modulus >= 2.\n// At most 2^22 products contribute to each coefficient. Even\
    \ the largest\n// canonical representatives fit below p*q*r when multiplied and\
    \ summed.\ntemplate<std::uint32_t M>\nstd::vector<ModInt<M>> convolution_any_mod(std::span<const\
    \ ModInt<M>> a,\n                                           std::span<const ModInt<M>>\
    \ b) {\n    using namespace arbitrary_conv_detail;\n    using F=ModInt<M>;\n \
    \   if (a.empty() || b.empty()) return {};\n    if (a.size()>max_length || b.size()>max_length-a.size()+1)\n\
    \        throw std::length_error(\"convolution length exceeds 2^23\");\n    const\
    \ Size n=a.size()+b.size()-1;\n    if (std::min(a.size(),b.size())<=32) {\n  \
    \      std::vector<F> out(n);\n        if (a.size()>b.size()) std::swap(a,b);\n\
    \        for (Size i=0; i<a.size(); ++i)\n            for (Size j=0; j<b.size();\
    \ ++j) out[i+j]+=a[i]*b[j];\n        return out;\n    }\n    if constexpr (M==p\
    \ || M==q || M==r) return convolution<M>(a,b);\n    else {\n        static_assert(W(UINT32_MAX)*UINT32_MAX/pq\
    \ < r/(max_length/2));\n        const auto x=convolution<p>(a,b);\n        const\
    \ auto y=convolution<q>(a,b);\n        const auto z=convolution<r>(a,b);\n   \
    \     constexpr auto inv_p=ModInt<q>(p).pow(q-2);\n        constexpr auto inv_pq=ModInt<r>(pq).pow(r-2);\n\
    \        std::vector<F> out(n);\n        for (Size i=0; i<n; ++i) {\n        \
    \    auto t=(y[i]-ModInt<q>(x[i].value()))*inv_p;\n            const W low=x[i].value()+W(p)*t.value();\n\
    \            auto high=(z[i]-ModInt<r>(low))*inv_pq;\n            out[i]=F(low)+F(pq)*F(high.value());\n\
    \        }\n        return out;\n    }\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #line 9 \"daily/fps/ConsecutiveSampleShift.hpp\"\n\nnamespace eez::daily {\n\n\
    // Given f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class\
    \ T,class Convolution,class Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const\
    \ T> y,const T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n#line 9 \"fast/math/HarmonicNumber.hpp\"\n#include <utility>\n#line\
    \ 11 \"fast/math/HarmonicNumber.hpp\"\n\nnamespace eez::fast {\n\n// QCFium, https://codeforces.com/blog/entry/160387\n\
    // H(n) = 1 + 1/2 + ... + 1/n in F_P, 0 <= n < P.\ntemplate<std::uint32_t P =\
    \ 998244353>\nclass HarmonicNumber {\n    using U = std::uint32_t;\n    using\
    \ W = std::uint64_t;\n    using Wide = __uint128_t;\n    using F = daily::ModInt<P>;\n\
    \    using Vec = std::vector<F>;\n    static_assert([] {\n        for (U i = 2;\
    \ W(i)*i <= P; ++i) if (P%i == 0) return false;\n        return P >= 2;\n    }(),\
    \ \"HarmonicNumber requires a prime modulus\");\n\n    static constexpr W pp =\
    \ W(P)*P;\n    static constexpr U m = [] {\n        U k = 1;\n        while (W(k)*k*k\
    \ < P) k *= 2;\n        return k;\n    }();\n    // No division by m for tiny\
    \ fields: use a direct prefix table.\n    static constexpr bool small = P <= 4096;\n\
    \    static constexpr U block = [] {\n        U b = 1;\n        while (W(2*b)*(2*b)*2*m\
    \ <= P) b *= 2;\n        return b;\n    }();\n    Vec prefix, product, derivative;\n\
    \n    static W pth_power(W x) {\n        W y = 1;\n        for (U e = P; e; e\
    \ >>= 1) {\n            if (e & 1) y = Wide(y)*x % pp;\n            x = Wide(x)*x\
    \ % pp;\n        }\n        return y;\n    }\n\n    // Return m times the coefficients\
    \ of the finite logarithm mod x^m-1.\n    // Evaluate the numerator at ordinary\
    \ lifts, divide by P, then invert\n    // the DFT over F_P. The inverse transform\
    \ is intentionally unscaled.\n    static Vec via_roots() {\n        constexpr\
    \ F root = [] {\n            for (U g = 2; ; ++g) {\n                F w = F(g).pow((P-1)/m);\n\
    \                if (w.pow(m/2) != F(1)) return w;\n            }\n        }();\n\
    \        Vec a(m);\n        F x = 1;\n        for (U i = 0, j = 0; i < m; ++i,\
    \ x *= root) {\n            W u = pth_power(x.value()), v = pth_power((1-x).value());\n\
    \            a[j] = F(W((Wide(pp)*2 + 1 - u - v)/P));\n            U bit = m/2;\n\
    \            while (j & bit) { j ^= bit; bit >>= 1; }\n            j ^= bit;\n\
    \        }\n        for (U len = 2; len <= m; len *= 2) {\n            const F\
    \ step = root.pow(m - m/len);\n            for (U i = 0; i < m; i += len) {\n\
    \                F w = 1;\n                for (U j = i; j < i+len/2; ++j, w *=\
    \ step) {\n                    F u = a[j], v = a[j+len/2]*w;\n               \
    \     a[j] = u+v;\n                    a[j+len/2] = u-v;\n                }\n\
    \            }\n        }\n        return a;\n    }\n\n    // For A = L + P*H,\
    \ only L*L and L*H are needed modulo P^2.\n    // Both cyclic products have integer\
    \ coefficients < m*P^2 < 2^75.\n    template<U Q>\n    static auto products(const\
    \ Vec& low, const Vec& high) {\n        using T = daily::ModInt<Q>;\n        std::vector<T>\
    \ a(m), b(m);\n        for (U i = 0; i < m; ++i) {\n            a[i] = low[i].value();\n\
    \            b[i] = high[i].value();\n        }\n        using daily::arbitrary_conv_detail::transform;\n\
    \        transform<Q,false>(a);\n        transform<Q,false>(b);\n        for (U\
    \ i = 0; i < m; ++i) { b[i] *= a[i]; a[i] *= a[i]; }\n        transform<Q,true>(a);\n\
    \        transform<Q,true>(b);\n        return std::pair{std::move(a),std::move(b)};\n\
    \    }\n\n    static void square(std::vector<W>& a) {\n        using namespace\
    \ daily::arbitrary_conv_detail;\n        Vec low(m), high(m);\n        for (U\
    \ i = 0; i < m; ++i) { low[i] = a[i]%P; high[i] = a[i]/P; }\n        const auto\
    \ [x,xx] = products<p>(low,high);\n        const auto [y,yy] = products<q>(low,high);\n\
    \        const auto [z,zz] = products<r>(low,high);\n        static_assert(Wide(pq)*r\
    \ > Wide(m)*pp);\n        const auto crt = [](auto a0, auto a1, auto a2) -> Wide\
    \ {\n            using B = daily::ModInt<q>;\n            using C = daily::ModInt<r>;\n\
    \            constexpr B ib = B(p).pow(q-2);\n            constexpr C ic = C(pq).pow(r-2);\n\
    \            W t = a0.value() + W(p)*((a1-B(a0.value()))*ib).value();\n      \
    \      return t + Wide(pq)*((a2-C(t))*ic).value();\n        };\n        for (U\
    \ i = 0; i < m; ++i)\n            a[i] = (crt(x[i],y[i],z[i]) + W(2)*P*crt(xx[i],yy[i],zz[i]))\
    \ % pp;\n    }\n\n    static Vec via_squaring() {\n        // Left-to-right powering:\
    \ a set bit multiplies by (1-x).\n        std::vector<W> a(m);\n        a[0] =\
    \ 1;\n        a[1] = pp-1;\n        for (U bit = std::bit_floor(P)/2; bit; bit\
    \ >>= 1) {\n            square(a);\n            if (P & bit) {\n             \
    \   W prev = a.back();\n                for (auto& v : a) {\n                \
    \    W next = v >= prev ? v-prev : pp-(prev-v);\n                    prev = v;\n\
    \                    v = next;\n                }\n            }\n        }\n\
    \        Vec sums(m);\n        for (U i = 0; i < m; ++i) {\n            Wide v\
    \ = Wide(pp) + (i == 0) - (i == P%m) - a[i];\n            sums[i] = F(m)*F(W(v/P));\n\
    \        }\n        return sums;\n    }\n    static Vec shift(const Vec& a, F\
    \ start, U n) {\n        return daily::consecutive_sample_shift<F>(\n        \
    \    a,start,n,F(0),F(1),daily::convolution_any_mod<P>,[](F x){ return x.inv();\
    \ });\n    }\n\n    // Sample f_b(b*x) and f'_b(b*x) for x=0,...,b, where\n  \
    \  // f_b(t) = (t+1)...(t+b). Doubling pairs consecutive samples.\n    void build_samples()\
    \ {\n        product = {1,2};\n        derivative = {1,1};\n        for (U b =\
    \ 1; b < block; b *= 2) {\n            for (Vec* a : {&product,&derivative}) {\n\
    \                auto more = shift(*a,b+1,3*b+1);\n                a->insert(a->end(),more.begin(),more.end());\n\
    \            }\n            for (U i = 0; i <= 2*b; ++i) {\n                U\
    \ j = 2*i;\n                derivative[i] = derivative[j]*product[j+1]+product[j]*derivative[j+1];\n\
    \                product[i] = product[j]*product[j+1];\n            }\n      \
    \      product.resize(2*b+1);\n            derivative.resize(2*b+1);\n       \
    \ }\n    }\n\n    F tail(U l, U r) const {\n        if (l == r) return 0;\n  \
    \      F f = 1, g = 0;\n        const U chunks = (r-l)/block;\n        if (chunks\
    \ && r-l > 4096) {\n            F start = F(l)/block;\n            auto a = shift(product,start,chunks);\n\
    \            auto b = shift(derivative,start,chunks);\n            for (U i =\
    \ 0; i < chunks; ++i) {\n                g = g*a[i]+f*b[i];\n                f\
    \ *= a[i];\n            }\n            l += chunks*block;\n        }\n       \
    \ while (l < r) {\n            ++l;\n            g = g*l+f;\n            f *=\
    \ l;\n        }\n        return g/f;\n    }\n\npublic:\n    using value_type =\
    \ F;\n\n    HarmonicNumber() {\n        if constexpr (small) {\n            prefix.resize(P);\n\
    \            for (U i = 1; i < P; ++i) prefix[i] = prefix[i-1]+F(i).inv();\n \
    \       } else {\n            Vec sums;\n            if constexpr ((P-1)%m ==\
    \ 0) sums = via_roots();\n            else sums = via_squaring();\n          \
    \  prefix.resize(m+1);\n            for (U j = 0; j < m; ++j)\n              \
    \  prefix[j+1] = prefix[j] + sums[(m-W(P)*j%m)%m];\n            build_samples();\n\
    \        }\n    }\n\n    F operator()(W n) const {\n        if (n >= P) throw\
    \ std::out_of_range(\"harmonic number requires n < P\");\n        if constexpr\
    \ (small) return prefix[n];\n        const U j = n*m/P;\n        const U l = W(j)*P/m,\
    \ r = std::min<W>(P-1,W(j+1)*P/m);\n        if (n-l <= r-n) return prefix[j] +\
    \ tail(l,n);\n        return prefix[j+1] - tail(n,r);\n    }\n\n    // Sum of\
    \ 1/i over [l,r), with 1 <= l <= r <= P.\n    F sum(W l, W r) const {\n      \
    \  if (!l || l > r || r > P) throw std::out_of_range(\"invalid reciprocal interval\"\
    );\n        if (l == r) return 0;\n        if (r-l <= 4096) return tail(l-1,r-1);\n\
    \        return (*this)(r-1)-(*this)(l-1);\n    }\n};\n\ntemplate<std::uint32_t\
    \ P = 998244353>\ndaily::ModInt<P> harmonic_number(std::uint64_t n) {\n    static\
    \ const HarmonicNumber<P> h;\n    return h(n);\n}\n}  // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/HarmonicNumber.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/math/HarmonicNumber.hpp.html\n#include\
    \ \"../../daily/convolution/ArbitraryModConvolution.hpp\"\n#include \"../../daily/fps/ConsecutiveSampleShift.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// QCFium, https://codeforces.com/blog/entry/160387\n\
    // H(n) = 1 + 1/2 + ... + 1/n in F_P, 0 <= n < P.\ntemplate<std::uint32_t P =\
    \ 998244353>\nclass HarmonicNumber {\n    using U = std::uint32_t;\n    using\
    \ W = std::uint64_t;\n    using Wide = __uint128_t;\n    using F = daily::ModInt<P>;\n\
    \    using Vec = std::vector<F>;\n    static_assert([] {\n        for (U i = 2;\
    \ W(i)*i <= P; ++i) if (P%i == 0) return false;\n        return P >= 2;\n    }(),\
    \ \"HarmonicNumber requires a prime modulus\");\n\n    static constexpr W pp =\
    \ W(P)*P;\n    static constexpr U m = [] {\n        U k = 1;\n        while (W(k)*k*k\
    \ < P) k *= 2;\n        return k;\n    }();\n    // No division by m for tiny\
    \ fields: use a direct prefix table.\n    static constexpr bool small = P <= 4096;\n\
    \    static constexpr U block = [] {\n        U b = 1;\n        while (W(2*b)*(2*b)*2*m\
    \ <= P) b *= 2;\n        return b;\n    }();\n    Vec prefix, product, derivative;\n\
    \n    static W pth_power(W x) {\n        W y = 1;\n        for (U e = P; e; e\
    \ >>= 1) {\n            if (e & 1) y = Wide(y)*x % pp;\n            x = Wide(x)*x\
    \ % pp;\n        }\n        return y;\n    }\n\n    // Return m times the coefficients\
    \ of the finite logarithm mod x^m-1.\n    // Evaluate the numerator at ordinary\
    \ lifts, divide by P, then invert\n    // the DFT over F_P. The inverse transform\
    \ is intentionally unscaled.\n    static Vec via_roots() {\n        constexpr\
    \ F root = [] {\n            for (U g = 2; ; ++g) {\n                F w = F(g).pow((P-1)/m);\n\
    \                if (w.pow(m/2) != F(1)) return w;\n            }\n        }();\n\
    \        Vec a(m);\n        F x = 1;\n        for (U i = 0, j = 0; i < m; ++i,\
    \ x *= root) {\n            W u = pth_power(x.value()), v = pth_power((1-x).value());\n\
    \            a[j] = F(W((Wide(pp)*2 + 1 - u - v)/P));\n            U bit = m/2;\n\
    \            while (j & bit) { j ^= bit; bit >>= 1; }\n            j ^= bit;\n\
    \        }\n        for (U len = 2; len <= m; len *= 2) {\n            const F\
    \ step = root.pow(m - m/len);\n            for (U i = 0; i < m; i += len) {\n\
    \                F w = 1;\n                for (U j = i; j < i+len/2; ++j, w *=\
    \ step) {\n                    F u = a[j], v = a[j+len/2]*w;\n               \
    \     a[j] = u+v;\n                    a[j+len/2] = u-v;\n                }\n\
    \            }\n        }\n        return a;\n    }\n\n    // For A = L + P*H,\
    \ only L*L and L*H are needed modulo P^2.\n    // Both cyclic products have integer\
    \ coefficients < m*P^2 < 2^75.\n    template<U Q>\n    static auto products(const\
    \ Vec& low, const Vec& high) {\n        using T = daily::ModInt<Q>;\n        std::vector<T>\
    \ a(m), b(m);\n        for (U i = 0; i < m; ++i) {\n            a[i] = low[i].value();\n\
    \            b[i] = high[i].value();\n        }\n        using daily::arbitrary_conv_detail::transform;\n\
    \        transform<Q,false>(a);\n        transform<Q,false>(b);\n        for (U\
    \ i = 0; i < m; ++i) { b[i] *= a[i]; a[i] *= a[i]; }\n        transform<Q,true>(a);\n\
    \        transform<Q,true>(b);\n        return std::pair{std::move(a),std::move(b)};\n\
    \    }\n\n    static void square(std::vector<W>& a) {\n        using namespace\
    \ daily::arbitrary_conv_detail;\n        Vec low(m), high(m);\n        for (U\
    \ i = 0; i < m; ++i) { low[i] = a[i]%P; high[i] = a[i]/P; }\n        const auto\
    \ [x,xx] = products<p>(low,high);\n        const auto [y,yy] = products<q>(low,high);\n\
    \        const auto [z,zz] = products<r>(low,high);\n        static_assert(Wide(pq)*r\
    \ > Wide(m)*pp);\n        const auto crt = [](auto a0, auto a1, auto a2) -> Wide\
    \ {\n            using B = daily::ModInt<q>;\n            using C = daily::ModInt<r>;\n\
    \            constexpr B ib = B(p).pow(q-2);\n            constexpr C ic = C(pq).pow(r-2);\n\
    \            W t = a0.value() + W(p)*((a1-B(a0.value()))*ib).value();\n      \
    \      return t + Wide(pq)*((a2-C(t))*ic).value();\n        };\n        for (U\
    \ i = 0; i < m; ++i)\n            a[i] = (crt(x[i],y[i],z[i]) + W(2)*P*crt(xx[i],yy[i],zz[i]))\
    \ % pp;\n    }\n\n    static Vec via_squaring() {\n        // Left-to-right powering:\
    \ a set bit multiplies by (1-x).\n        std::vector<W> a(m);\n        a[0] =\
    \ 1;\n        a[1] = pp-1;\n        for (U bit = std::bit_floor(P)/2; bit; bit\
    \ >>= 1) {\n            square(a);\n            if (P & bit) {\n             \
    \   W prev = a.back();\n                for (auto& v : a) {\n                \
    \    W next = v >= prev ? v-prev : pp-(prev-v);\n                    prev = v;\n\
    \                    v = next;\n                }\n            }\n        }\n\
    \        Vec sums(m);\n        for (U i = 0; i < m; ++i) {\n            Wide v\
    \ = Wide(pp) + (i == 0) - (i == P%m) - a[i];\n            sums[i] = F(m)*F(W(v/P));\n\
    \        }\n        return sums;\n    }\n    static Vec shift(const Vec& a, F\
    \ start, U n) {\n        return daily::consecutive_sample_shift<F>(\n        \
    \    a,start,n,F(0),F(1),daily::convolution_any_mod<P>,[](F x){ return x.inv();\
    \ });\n    }\n\n    // Sample f_b(b*x) and f'_b(b*x) for x=0,...,b, where\n  \
    \  // f_b(t) = (t+1)...(t+b). Doubling pairs consecutive samples.\n    void build_samples()\
    \ {\n        product = {1,2};\n        derivative = {1,1};\n        for (U b =\
    \ 1; b < block; b *= 2) {\n            for (Vec* a : {&product,&derivative}) {\n\
    \                auto more = shift(*a,b+1,3*b+1);\n                a->insert(a->end(),more.begin(),more.end());\n\
    \            }\n            for (U i = 0; i <= 2*b; ++i) {\n                U\
    \ j = 2*i;\n                derivative[i] = derivative[j]*product[j+1]+product[j]*derivative[j+1];\n\
    \                product[i] = product[j]*product[j+1];\n            }\n      \
    \      product.resize(2*b+1);\n            derivative.resize(2*b+1);\n       \
    \ }\n    }\n\n    F tail(U l, U r) const {\n        if (l == r) return 0;\n  \
    \      F f = 1, g = 0;\n        const U chunks = (r-l)/block;\n        if (chunks\
    \ && r-l > 4096) {\n            F start = F(l)/block;\n            auto a = shift(product,start,chunks);\n\
    \            auto b = shift(derivative,start,chunks);\n            for (U i =\
    \ 0; i < chunks; ++i) {\n                g = g*a[i]+f*b[i];\n                f\
    \ *= a[i];\n            }\n            l += chunks*block;\n        }\n       \
    \ while (l < r) {\n            ++l;\n            g = g*l+f;\n            f *=\
    \ l;\n        }\n        return g/f;\n    }\n\npublic:\n    using value_type =\
    \ F;\n\n    HarmonicNumber() {\n        if constexpr (small) {\n            prefix.resize(P);\n\
    \            for (U i = 1; i < P; ++i) prefix[i] = prefix[i-1]+F(i).inv();\n \
    \       } else {\n            Vec sums;\n            if constexpr ((P-1)%m ==\
    \ 0) sums = via_roots();\n            else sums = via_squaring();\n          \
    \  prefix.resize(m+1);\n            for (U j = 0; j < m; ++j)\n              \
    \  prefix[j+1] = prefix[j] + sums[(m-W(P)*j%m)%m];\n            build_samples();\n\
    \        }\n    }\n\n    F operator()(W n) const {\n        if (n >= P) throw\
    \ std::out_of_range(\"harmonic number requires n < P\");\n        if constexpr\
    \ (small) return prefix[n];\n        const U j = n*m/P;\n        const U l = W(j)*P/m,\
    \ r = std::min<W>(P-1,W(j+1)*P/m);\n        if (n-l <= r-n) return prefix[j] +\
    \ tail(l,n);\n        return prefix[j+1] - tail(n,r);\n    }\n\n    // Sum of\
    \ 1/i over [l,r), with 1 <= l <= r <= P.\n    F sum(W l, W r) const {\n      \
    \  if (!l || l > r || r > P) throw std::out_of_range(\"invalid reciprocal interval\"\
    );\n        if (l == r) return 0;\n        if (r-l <= 4096) return tail(l-1,r-1);\n\
    \        return (*this)(r-1)-(*this)(l-1);\n    }\n};\n\ntemplate<std::uint32_t\
    \ P = 998244353>\ndaily::ModInt<P> harmonic_number(std::uint64_t n) {\n    static\
    \ const HarmonicNumber<P> h;\n    return h(n);\n}\n}  // namespace eez::fast\n"
  dependsOn:
  - daily/convolution/ArbitraryModConvolution.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/fps/ConsecutiveSampleShift.hpp
  isVerificationFile: false
  path: fast/math/HarmonicNumber.hpp
  requiredBy:
  - tests/harmonic_number.cpp
  timestamp: '2026-12-30 18:47:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/math/HarmonicNumber.hpp
layout: document
title: "\u7D20\u6570 mod \u3067\u306E\u8ABF\u548C\u6570\u3068\u533A\u9593\u9006\u6570\
  \u548C"
---

## 問題

32 ビット素数 $$P$$ と $$0\le N<P$$ が与えられる。調和数 $$H_N=\sum_{i=1}^N i^{-1}\bmod P$$ を求める。同じ法で複数の累積和や区間和を計算できる。

## 計算量

前計算は $$m\mid P-1$$ なら $$O(P^{1/3}\log P)$$、それ以外は $$O(P^{1/3}\log^2 P)$$。照会は $$O(P^{1/3}\log P)$$、空間は $$O(P^{1/3})$$。
ここで $$m$$ は $$P^{1/3}$$ 以上の最小の 2 冪。法はコンパイル時に指定し、素数判定もコンパイル時に行う。

## 使用例

```cpp
#include "fast/math/HarmonicNumber.hpp"
#include <cassert>

int main() {
    using namespace eez::fast;
    assert(harmonic_number(100000000).value() == 309527231);
    HarmonicNumber<1000000007> h;
    assert(h(0) == 0);
    assert(h(3) * 6 == 11);           // 1 + 1/2 + 1/3
    assert(h.sum(2, 4) * 6 == 5);     // 1/2 + 1/3
    assert(h(100000000).value() == 397787437);
}
```

## API

- `eez::fast::harmonic_number<P>(n)` は $$H_n$$ を返す。法ごとに初回に表を作り、次回以降は再利用する。
- `eez::fast::HarmonicNumber<P> h` で表を構築する。`h(n)` は $$H_n$$ を返し、$$H_0=0$$。
- `h.sum(l,r)` は半開区間 $$[l,r)$$ の逆元の和。$$1\le l\le r\le P$$ で、空区間の和は 0。

法の既定値は 998244353。返り値は `eez::daily::ModInt<P>` で、整数値は `.value()` で取り出せる。
$$n\ge P$$ では分母に $$P$$ が現れる。範囲外の照会では `std::out_of_range` を送出する。
$$P\le4096$$ では全累積和を保持し、短い区間の逆数和は直接計算する。

## 計算方法

添字 $$i$$ を $$j=\lfloor mi/P\rfloor$$ ごとにまとめる。同じ組の $$mi-jP$$ は 1 以上 $$P-1$$ 以下で $$-jP\bmod m$$ に属する整数をちょうど一度ずつ通る。
したがって各組の和は、次の多項式を $$x^m-1$$ で割った余りの対応する係数の $$m$$ 倍になる。

$$
\sum_{i=1}^{P-1} \frac{x^i}{i}
\equiv \frac{1-x^P-(1-x)^P}{P}\pmod P.
$$

分子を $$P^2$$ を法として計算し、整数として $$P$$ で割る。
$$m\mid P-1$$ なら 1 の $$m$$ 乗根で評価し、正規化を省いた逆 NTT で各組の和を得る。
それ以外では巡回畳み込みで二乗を繰り返す。係数を $$L+PH$$ と分け、$$L^2$$ と $$LH$$ を 3 素数の中国剰余定理で復元する。

照会では近い方の組の端から残りを足すか引く。$$B=\Theta(P^{1/3})$$ とし、
$$f(t)=\prod_{i=1}^{B}(t+i)$$ とすると、$$t+1$$ から $$t+B$$ の逆数和は $$f'(t)/f(t)$$。
前計算では積の微分則で長さを倍々にし、照会時には等間隔の評価点を移動して複数ブロックをまとめて計算する。
たとえば $$P=998244353$$ なら $$m=1024$$、各組は 974848 項、$$B=512$$ となる。

参考文献は [QCFium による調和数の計算法](https://codeforces.com/blog/entry/160387)。
