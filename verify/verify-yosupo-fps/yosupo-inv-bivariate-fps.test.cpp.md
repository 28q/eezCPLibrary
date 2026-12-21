---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/BivariateSeriesInverse.hpp
    title: "2 \u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SparseBivariateSeries.hpp
    title: "\u758E\u306A2\u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\
      \u5143\u30FB\u5BFE\u6570\u30FB\u6307\u6570\u30FB\u5358\u5143\u306E\u51AA\u3068\
      \u6839"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d
    links:
    - https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d\"\
    \n#line 2 \"daily/fps/BivariateSeriesInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html\n\
    #line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Convolution accepts two spans and returns their\
    \ ordinary product.\ntemplate<class F,class Convolution>\nclass FormalPowerSeries\
    \ {\npublic:\n    using Poly=std::vector<F>;\nprivate:\n    Convolution conv_;\n\
    \    static std::size_t grow(std::size_t m,std::size_t n) { return m+std::min(m,n-m);\
    \ }\n\n    static F inv_unit(F a) {\n        if(a==F{0}) throw std::domain_error(\"\
    zero FPS denominator\");\n        const F inv=[&] {\n            if constexpr(requires\
    \ { a.inv(); }) return a.inv();\n            else return F{1}/a;\n        }();\n\
    \        if(!(a*inv==F{1})) throw std::domain_error(\"FPS denominator is not a\
    \ unit\");\n        return inv;\n    }\n\n    static F scalar_power(F a,std::uint64_t\
    \ k) {\n        F r{1};\n        while(k) {\n            if(k&1) r=r*a;\n    \
    \        k>>=1;\n            if(k) a=a*a;\n        }\n        return r;\n    }\n\
    \n    static Poly integer_inverses(std::size_t n) {\n        Poly r(n,F{1});\n\
    \        if(n<=1) return r;\n        for(std::size_t i=1;i<n;++i) r[i]=r[i-1]*static_cast<F>(i);\n\
    \        auto inv=inv_unit(r.back());\n        for(auto i=n-1;i>0;--i) {\n   \
    \         r[i]=r[i-1]*inv;\n            inv=inv*static_cast<F>(i);\n        }\n\
    \        return r;\n    }\n\n    Poly log_with(std::span<const F> a,std::span<const\
    \ F> divisions,std::size_t n) {\n        Poly result(n,F{0});\n        if(n<=1)\
    \ return result;\n        Poly derivative(std::min(n,a.size())-1,F{0});\n    \
    \    for(std::size_t i=1;i<=derivative.size();++i) derivative[i-1]=a[i]*static_cast<F>(i);\n\
    \        const auto prod=multiply(derivative,inverse(a,n-1),n-1);\n        for(std::size_t\
    \ i=1;i<n;++i) result[i]=prod[i-1]*divisions[i];\n        return result;\n   \
    \ }\n\n    Poly exp_with(std::span<const F> a,std::span<const F> divisions,std::size_t\
    \ n) {\n        Poly g{F{1}},h{F{1}};\n        while(g.size()<n) {\n         \
    \   const auto m=g.size(),next=grow(m,n),len=next-m;\n            // g = exp(a)\
    \ mod x^m. Only the low len coefficients of 1/g\n            // are needed. Reuse\
    \ the previous inverse and lift its high half.\n            if(h.size()<len) {\n\
    \                const auto k=h.size();\n                auto gh=multiply(g,h,m);\n\
    \                auto high=multiply(h,std::span<const F>(gh).subspan(k),m-k);\n\
    \                for(const auto& x:high) h.push_back(F{0}-x);\n            }\n\
    \            // D=x*d/dx. g*Da-Dg vanishes below x^m, and Dg has degree <m.\n\
    \            // The high block times h is D(a-log g), shifted right by m.\n  \
    \          Poly da(std::min(next,a.size()),F{0});\n            for(std::size_t\
    \ i=1;i<da.size();++i) da[i]=a[i]*static_cast<F>(i);\n            auto residual=multiply(g,da,next);\n\
    \            auto correction=multiply(h,std::span<const F>(residual).subspan(m),len);\n\
    \            for(std::size_t i=0;i<len;++i) correction[i]=correction[i]*divisions[m+i];\n\
    \            auto high=multiply(g,correction,len);\n            g.insert(g.end(),high.begin(),high.end());\n\
    \        }\n        return g;\n    }\n\n    static std::size_t valuation(std::span<const\
    \ F> a,std::size_t n) {\n        std::size_t i=0;\n        for(;i<std::min(a.size(),n)\
    \ && a[i]==F{0};++i) {}\n        return i==std::min(a.size(),n)?n:i;\n    }\n\n\
    public:\n    explicit FormalPowerSeries(Convolution conv) : conv_(std::move(conv))\
    \ {}\n\n    Poly multiply(std::span<const F> a,std::span<const F> b,std::size_t\
    \ n) {\n        if(!n || a.empty() || b.empty()) return Poly(n,F{0});\n      \
    \  auto c=conv_(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \        c.resize(n,F{0});\n        return c;\n    }\n\n    Poly inverse(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty()) throw\
    \ std::invalid_argument(\"FPS inverse needs a unit constant\");\n        Poly\
    \ g{inv_unit(a[0])};\n        while(g.size()<n) {\n            const auto k=g.size(),m=grow(k,n);\n\
    \            // ag = 1 + x^k e. The low k coefficients of g stay unchanged.\n\
    \            auto ag=multiply(a,g,m);\n            auto high=multiply(g,std::span<const\
    \ F>(ag).subspan(k),m-k);\n            for(const auto& x:high) g.push_back(F{0}-x);\n\
    \        }\n        return g;\n    }\n\n    Poly logarithm(std::span<const F>\
    \ a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty() || !(a[0]==F{1}))\
    \ throw std::invalid_argument(\"FPS log needs constant one\");\n        return\
    \ log_with(a,integer_inverses(n),n);\n    }\n\n    Poly exponential(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(!a.empty() && !(a[0]==F{0}))\
    \ throw std::invalid_argument(\"FPS exp needs constant zero\");\n        return\
    \ exp_with(a,integer_inverses(n),n);\n    }\n\n    Poly power(std::span<const\
    \ F> a,std::uint64_t k,std::size_t n) {\n        Poly result(n,F{0});\n      \
    \  if(!n) return result;\n        if(!k) { result[0]=F{1};return result; }\n \
    \       if(k==1) { std::copy_n(a.begin(),std::min(n,a.size()),result.begin());return\
    \ result; }\n        const auto v=valuation(a,n);\n        if(v==n || (v && k>(n-1)/v))\
    \ return result;\n        const auto shift=v?std::size_t(k)*v:0, len=n-shift;\n\
    \        const auto lead=a[v],scale=inv_unit(lead);\n        const auto src=a.subspan(v,std::min(a.size()-v,len));\n\
    \        Poly normalized(src.begin(),src.end());\n        for(auto& x:normalized)\
    \ x=x*scale;\n        const auto div=integer_inverses(len);\n        auto log=log_with(normalized,div,len);\n\
    \        for(auto& x:log) x=x*static_cast<F>(k);\n        const auto g=exp_with(log,div,len);\n\
    \        const auto c=scalar_power(lead,k);\n        for(std::size_t i=0;i<len;++i)\
    \ result[i+shift]=g[i]*c;\n        return result;\n    }\n\n    // ChooseRoot\
    \ returns an optional scalar square root; either sign is valid.\n    template<class\
    \ ChooseRoot>\n    std::optional<Poly> square_root(std::span<const F> a,std::size_t\
    \ n,ChooseRoot choose) {\n        Poly result(n,F{0});\n        const auto v=valuation(a,n);\n\
    \        if(v==n) return result;\n        if(v&1) return std::nullopt;\n     \
    \   const auto c=choose(a[v]);\n        if(!c || !((*c) * (*c)==a[v])) return\
    \ std::nullopt;\n        const auto half=inv_unit(F{2});\n        const auto len=n-v;\n\
    \        const auto src=a.subspan(v,std::min(a.size()-v,len));\n        Poly g{*c};\n\
    \        while(g.size()<len) {\n            const auto m=grow(g.size(),len);\n\
    \            auto t=multiply(src,inverse(g,m),m);\n            for(std::size_t\
    \ i=0;i<m;++i) t[i]=(t[i]+(i<g.size()?g[i]:F{0}))*half;\n            g=std::move(t);\n\
    \        }\n        std::copy(g.begin(),g.end(),result.begin()+v/2);\n       \
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 6 \"daily/fps/BivariateSeriesInverse.hpp\"\
    \n#include <limits>\n#line 10 \"daily/fps/BivariateSeriesInverse.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Return 1/f modulo (x^height,y^width). Input and output use\
    \ row-major x then y.\ntemplate<class Field,class Convolution>\nstd::vector<Field>\
    \ bivariate_series_inverse(std::span<const Field> f,std::size_t height,\n    \
    \                                         std::size_t width,Convolution&& convolution)\
    \ {\n    using V=std::vector<Field>;\n    const auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if (width&&height>max/width) throw std::length_error(\"bivariate series size\"\
    );\n    if (f.size()!=height*width) throw std::invalid_argument(\"bivariate series\
    \ shape\");\n    if (f.empty()) return {};\n    const bool transpose=width>height;\n\
    \    V transposed;\n    if (transpose) {\n        transposed.resize(f.size());\n\
    \        for (std::size_t i=0;i<height;++i)\n            for (std::size_t j=0;j<width;++j)\
    \ transposed[j*height+i]=f[i*width+j];\n        f=transposed;\n        std::swap(height,width);\n\
    \    }\n    if (width>max/2+1) throw std::length_error(\"bivariate packing stride\"\
    );\n    const auto stride=width+(width-1);\n    if (height-1>(max-width)/stride)\
    \ throw std::length_error(\"bivariate packed size\");\n    const auto packed_size=[&](std::size_t\
    \ rows) { return (rows-1)*stride+width; };\n    auto convolve=[&](std::span<const\
    \ Field> a,std::span<const Field> b) {\n        if (!a.empty()&&a.size()-1>max-b.size())\
    \ throw std::length_error(\"bivariate convolution size\");\n        return convolution(a,b);\n\
    \    };\n    FormalPowerSeries<Field,decltype(convolve)> univariate(convolve);\n\
    \    if (width==1) return univariate.inverse(f,height);\n    V g=univariate.inverse(f.first(width),width);\n\
    \    const auto pack=[&](std::span<const Field> a,std::size_t rows) {\n      \
    \  V packed(packed_size(rows));\n        for (std::size_t i=0;i<rows;++i)\n  \
    \          std::copy_n(a.data()+i*width,width,packed.data()+i*stride);\n     \
    \   return packed;\n    };\n    for (std::size_t ready=1;ready<height;) {\n  \
    \      const auto count=std::min(ready,height-ready),next=ready+count;\n     \
    \   const auto b=pack(g,ready);\n        V error(packed_size(count));\n      \
    \  {\n            auto product=convolve(pack(f,next),b);\n            product.resize(packed_size(next),Field{});\n\
    \            for (std::size_t i=0;i<count;++i)\n                for (std::size_t\
    \ j=0;j<width;++j)\n                    error[i*stride+j]=Field{}-product[(ready+i)*stride+j];\n\
    \        }\n        auto append=convolve(b,error);\n        append.resize(packed_size(count),Field{});\n\
    \        g.resize(next*width);\n        for (std::size_t i=0;i<count;++i)\n  \
    \          std::copy_n(append.data()+i*stride,width,g.data()+(ready+i)*width);\n\
    \        ready=next;\n    }\n    if (!transpose) return g;\n    for (std::size_t\
    \ i=0;i<height;++i)\n        for (std::size_t j=0;j<width;++j) transposed[j*height+i]=g[i*width+j];\n\
    \    return transposed;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/fps/SparseBivariateSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html\n\
    #line 10 \"daily/fps/SparseBivariateSeries.hpp\"\n#include <tuple>\n#line 13 \"\
    daily/fps/SparseBivariateSeries.hpp\"\n\nnamespace eez::daily {\n\n// A sparse\
    \ operand in F[x,y]/(x^h,y^w). Results are dense, [x^i y^j] at i*w+j.\ntemplate<class\
    \ F> class SparseBivariateSeries {\npublic:\n    using size_type=std::size_t;\n\
    \    using Poly=std::vector<F>;\n    struct Term { size_type x,y; F value; };\n\
    private:\n    size_type h,w;\n    std::vector<Term> tail;\n    F c=F(0);\n   \
    \ enum class Op { divide, log, exp, power };\n\n    static F inverse_of(F x) {\n\
    \        if (x==F(0)) throw std::domain_error(\"sparse bivariate FPS: nonunit\"\
    );\n        const F u=[&] { if constexpr(requires { x.inv(); }) return x.inv();\
    \ else return F(1)/x; }();\n        if (!(u*x==F(1))) throw std::domain_error(\"\
    sparse bivariate FPS: nonunit\");\n        return u;\n    }\n    static F scalar_power(F\
    \ x,std::uint64_t n) {\n        F v(1);\n        while (n) { if (n&1) v=v*x; n>>=1;\
    \ if (n) x=x*x; }\n        return v;\n    }\n    static Poly inverse_indices(size_type\
    \ n) {\n        Poly v(n,F(1));\n        for (size_type i=1;i<n;++i) v[i]=v[i-1]*F(i);\n\
    \        F r=inverse_of(v.back());\n        for (size_type i=n-1;i>0;--i) { v[i]=v[i-1]*r;\
    \ r=r*F(i); }\n        return v;\n    }\n\n    template<Op op> Poly solve(Poly\
    \ a,F alpha,F inv_c) const {\n        if (tail.empty()) {\n            if constexpr(op==Op::divide)\
    \ for (auto& x:a) x=x*inv_c;\n            return a;\n        }\n        Poly inv;\n\
    \        if constexpr(op!=Op::divide) inv=inverse_indices(std::max(h,w));\n  \
    \      for (size_type i=0;i<h;++i) for (size_type j=0;j<w;++j) {\n           \
    \ const size_type idx=i*w+j;\n            if constexpr(op!=Op::divide) if (!idx)\
    \ continue;\n            // Use x*d/dx for i>0; the x=0 row only needs y*d/dy.\n\
    \            const size_type d=i?i:j;\n            F sum(0);\n            for\
    \ (const auto& t:tail) {\n                if (t.x>i) break;\n                if\
    \ (t.y>j) continue;\n                F v=t.value*a[(i-t.x)*w+j-t.y];\n       \
    \         if constexpr(op==Op::divide) sum=sum-v;\n                else {\n  \
    \                  const auto u=i?t.x:t.y;\n                    if constexpr(op==Op::log)\
    \ sum=sum-F(d-u)*v;\n                    if constexpr(op==Op::exp) sum=sum+F(u)*v;\n\
    \                    if constexpr(op==Op::power) sum=sum+(alpha*F(u)-F(d-u))*v;\n\
    \                }\n            }\n            if constexpr(op==Op::divide) a[idx]=(a[idx]+sum)*inv_c;\n\
    \            if constexpr(op==Op::log) a[idx]=a[idx]+sum*inv[d];\n           \
    \ if constexpr(op==Op::exp) a[idx]=sum*inv[d];\n            if constexpr(op==Op::power)\
    \ a[idx]=sum*inv[d]*inv_c;\n        }\n        return a;\n    }\n    Poly constant(F\
    \ value) const {\n        Poly a(h*w,F(0)); if (!a.empty()) a[0]=value; return\
    \ a;\n    }\npublic:\n    SparseBivariateSeries(size_type height,size_type width,std::span<const\
    \ Term> terms)\n        : h(height),w(width),tail(terms.begin(),terms.end()) {\n\
    \        if (w && h>std::numeric_limits<size_type>::max()/w) throw std::length_error(\"\
    sparse bivariate FPS: shape\");\n        for (const auto& t:tail) if (t.x>=h ||\
    \ t.y>=w) throw std::invalid_argument(\"sparse bivariate FPS: term outside shape\"\
    );\n        const auto less=[](const Term& a,const Term& b) { return std::tie(a.x,a.y)<std::tie(b.x,b.y);\
    \ };\n        if (!std::is_sorted(tail.begin(),tail.end(),less)) std::sort(tail.begin(),tail.end(),less);\n\
    \        size_type n=0;\n        for (const auto& t:tail) {\n            if (!t.x\
    \ && !t.y) c=c+t.value;\n            else if (n && t.x==tail[n-1].x && t.y==tail[n-1].y)\
    \ tail[n-1].value=tail[n-1].value+t.value;\n            else tail[n++]=t;\n  \
    \      }\n        tail.resize(n);\n        std::erase_if(tail,[](const Term& t){return\
    \ t.value==F(0);});\n    }\n    // Dense numerator divided by this sparse denominator.\n\
    \    Poly divide(std::span<const F> numerator) const {\n        if (numerator.size()!=h*w)\
    \ throw std::invalid_argument(\"sparse bivariate FPS: numerator shape\");\n  \
    \      if (numerator.empty()) return {};\n        return solve<Op::divide>(Poly(numerator.begin(),numerator.end()),F(0),inverse_of(c));\n\
    \    }\n    Poly inverse() const {\n        if (!h||!w) return {};\n        return\
    \ solve<Op::divide>(constant(F(1)),F(0),inverse_of(c));\n    }\n    Poly log()\
    \ const {\n        if (!h||!w) return {};\n        if (!(c==F(1))) throw std::invalid_argument(\"\
    sparse bivariate FPS: log constant\");\n        Poly r=constant(F(0)); for (const\
    \ auto& t:tail) r[t.x*w+t.y]=t.value;\n        return solve<Op::log>(std::move(r),F(0),F(1));\n\
    \    }\n    Poly exp() const {\n        if (!h||!w) return {};\n        if (!(c==F(0)))\
    \ throw std::invalid_argument(\"sparse bivariate FPS: exp constant\");\n     \
    \   return solve<Op::exp>(constant(F(1)),F(0),F(1));\n    }\n    // Integer power\
    \ on a unit; k=0 also works for nonunits. INT64_MIN is supported.\n    Poly unit_power(std::int64_t\
    \ k) const {\n        if (!h||!w) return {};\n        if (!k) return constant(F(1));\n\
    \        const F u=inverse_of(c);\n        const auto n=k<0?std::uint64_t(-(k+1))+1:std::uint64_t(k);\n\
    \        return solve<Op::power>(constant(scalar_power(k<0?u:c,n)),F(k),u);\n\
    \    }\n    // Select the branch by supplying its constant coefficient. Not a\
    \ general nonunit root test.\n    std::optional<Poly> unit_root(std::uint64_t\
    \ k,F root_constant) const {\n        if (!k) throw std::invalid_argument(\"sparse\
    \ bivariate FPS: zeroth root\");\n        if (!h||!w) return Poly{};\n       \
    \ const F u=inverse_of(c),a=inverse_of(F(k));\n        if (!(scalar_power(root_constant,k)==c))\
    \ return std::nullopt;\n        return solve<Op::power>(constant(root_constant),a,u);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n#line\
    \ 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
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
    \    return out;\n}\n}\n#line 6 \"verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using namespace eez::daily;\n    std::size_t\
    \ n,m;\n    if (!(std::cin>>n>>m)) return 0;\n    std::vector<ntt998::mint> f(n*m);\n\
    \    for (auto& value:f) {\n        std::uint32_t x;\n        std::cin>>x;\n \
    \       value=x;\n    }\n    using Sparse=SparseBivariateSeries<ntt998::mint>;\n\
    \    std::vector<Sparse::Term> terms;\n    for (std::size_t i=0;i<f.size() &&\
    \ terms.size()<=8;++i)\n        if (f[i]!=0) terms.push_back({i/m,i%m,f[i]});\n\
    \    const auto g=terms.size()<=8 ? Sparse(n,m,terms).inverse() :\n        bivariate_series_inverse<ntt998::mint>(f,n,m,ntt998::convolution);\n\
    \    for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j)\n        std::cout<<g[i*m+j].val()<<(j+1==m?'\\\
    n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d\"\
    \n#include \"../../daily/fps/BivariateSeriesInverse.hpp\"\n#include \"../../daily/fps/SparseBivariateSeries.hpp\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using namespace eez::daily;\n    std::size_t n,m;\n    if (!(std::cin>>n>>m))\
    \ return 0;\n    std::vector<ntt998::mint> f(n*m);\n    for (auto& value:f) {\n\
    \        std::uint32_t x;\n        std::cin>>x;\n        value=x;\n    }\n   \
    \ using Sparse=SparseBivariateSeries<ntt998::mint>;\n    std::vector<Sparse::Term>\
    \ terms;\n    for (std::size_t i=0;i<f.size() && terms.size()<=8;++i)\n      \
    \  if (f[i]!=0) terms.push_back({i/m,i%m,f[i]});\n    const auto g=terms.size()<=8\
    \ ? Sparse(n,m,terms).inverse() :\n        bivariate_series_inverse<ntt998::mint>(f,n,m,ntt998::convolution);\n\
    \    for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j)\n        std::cout<<g[i*m+j].val()<<(j+1==m?'\\\
    n':' ');\n}\n"
  dependsOn:
  - daily/fps/BivariateSeriesInverse.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseBivariateSeries.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 21:15:33+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
---
