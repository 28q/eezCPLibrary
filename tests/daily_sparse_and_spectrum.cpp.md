---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/FourierTransform.hpp
    title: "\u4EFB\u610F\u9577\u306E\u8907\u7D20\u96E2\u6563 Fourier \u5909\u63DB"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PolynomialProductMany.hpp
    title: "\u591A\u9805\u5F0F\u5217\u306E\u4E00\u62EC\u7A4D"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':warning:'
    path: daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
    title: "\u5B9F\u5BFE\u79F0\u4E09\u91CD\u5BFE\u89D2\u884C\u5217\u306E\u56FA\u6709\
      \u5024"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/FourierTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/FourierTransform.hpp.html\n\
    #include <bit>\n#include <cmath>\n#include <complex>\n#include <cstddef>\n#include\
    \ <limits>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing FourierComplex=std::complex<long\
    \ double>;\n\nnamespace fourier_detail {\ninline std::size_t padded_size(std::size_t\
    \ n) {\n    if(n>std::bit_floor(std::vector<FourierComplex>().max_size()))\n \
    \       throw std::length_error(\"Fourier transform padding exceeds vector capacity\"\
    );\n    return std::bit_ceil(n);\n}\n}  // namespace fourier_detail\n\ninline\
    \ void fft_power_of_two(std::span<FourierComplex> a,bool inverse=false) {\n  \
    \  const auto n=a.size();\n    if(!n) return;\n    if(!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"FFT size must be a power of two\");\n    for(std::size_t\
    \ i=1,j=0;i<n;++i) {\n        auto bit=n/2;\n        for(;j&bit;bit>>=1) j^=bit;\n\
    \        j^=bit;\n        if(i<j) std::swap(a[i],a[j]);\n    }\n    constexpr\
    \ auto pi=std::numbers::pi_v<long double>;\n    for(std::size_t half=1;half<n;half*=2)\
    \ {\n        const auto angle=(inverse?pi:-pi)/static_cast<long double>(half);\n\
    \        const auto step=std::polar(1.0L,angle);\n        for(std::size_t i=0;i<n;i+=2*half)\
    \ {\n            FourierComplex w{1};\n            for(std::size_t j=0;j<half;++j)\
    \ {\n                if(j && j%256==0) w=std::polar(1.0L,angle*static_cast<long\
    \ double>(j));\n                const auto x=a[i+j],y=a[i+j+half]*w;\n       \
    \         a[i+j]=x+y;a[i+j+half]=x-y;\n                w*=step;\n            }\n\
    \        }\n    }\n    if(inverse) for(auto& x:a) x/=static_cast<long double>(n);\n\
    }\n\n// Uses Bluestein's identity when the input length is not a power of two.\n\
    inline std::vector<FourierComplex> discrete_fourier_transform(\n    std::span<const\
    \ FourierComplex> input,bool inverse=false) {\n    const auto n=input.size();\n\
    \    if(!n) return {};\n    if(std::has_single_bit(n)) {\n        std::vector<FourierComplex>\
    \ out(input.begin(),input.end());\n        fft_power_of_two(out,inverse);\n  \
    \      return out;\n    }\n    if(n>std::numeric_limits<std::size_t>::max()/2)\
    \ throw std::length_error(\"Bluestein length overflows\");\n    const auto m=fourier_detail::padded_size(2*n-1);\n\
    \    std::vector<FourierComplex> a(m),b(m),chirp(n);\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto factor=(inverse?pi:-pi)/static_cast<long double>(n);\n\
    \    const auto period=2*n;\n    for(std::size_t i=0,q=0;i<n;++i) {\n        chirp[i]=std::polar(1.0L,factor*static_cast<long\
    \ double>(q));\n        a[i]=input[i]*chirp[i];\n        b[i]=std::conj(chirp[i]);\n\
    \        if(i) b[m-i]=b[i];\n        const auto step=2*i+1;\n        q=q>=period-step?q-(period-step):q+step;\n\
    \    }\n    fft_power_of_two(a);fft_power_of_two(b);\n    for(std::size_t i=0;i<m;++i)\
    \ a[i]*=b[i];\n    fft_power_of_two(a,true);\n    a.resize(n);\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        a[i]*=chirp[i];\n        if(inverse) a[i]/=static_cast<long\
    \ double>(n);\n    }\n    return a;\n}\n\ninline std::vector<long double> real_convolution(\n\
    \    std::span<const long double> a,std::span<const long double> b) {\n    if(a.empty()\
    \ || b.empty()) return {};\n    if(a.size()>std::numeric_limits<std::size_t>::max()-(b.size()-1))\n\
    \        throw std::length_error(\"real convolution length overflows\");\n   \
    \ const auto n=a.size()+b.size()-1,m=fourier_detail::padded_size(n);\n    std::vector<FourierComplex>\
    \ x(m),y(m);\n    for(std::size_t i=0;i<a.size();++i) x[i]=a[i];\n    for(std::size_t\
    \ i=0;i<b.size();++i) y[i]=b[i];\n    fft_power_of_two(x);fft_power_of_two(y);\n\
    \    for(std::size_t i=0;i<m;++i) x[i]*=y[i];\n    fft_power_of_two(x,true);\n\
    \    std::vector<long double> out(n);\n    for(std::size_t i=0;i<n;++i) out[i]=x[i].real();\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/fps/PolynomialProductMany.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialProductMany.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/fps/PolynomialProductMany.hpp\"\n#include\
    \ <map>\n#line 10 \"daily/fps/PolynomialProductMany.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// The coefficient ring must be commutative: factors may be reordered.\n\
    template<class F,class Multiply>\nstd::vector<F> polynomial_product_many(std::vector<std::vector<F>>\
    \ factors,Multiply multiply,\n    std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ {\n    using Poly=std::vector<F>;\n    if(!limit) return {};\n    F scale{1};\n\
    \    std::multimap<std::size_t,Poly> pending;\n    for(auto& f:factors) {\n  \
    \      if(f.empty()) return {};\n        if(f.size()>limit) f.resize(limit);\n\
    \        if(f.size()==1) scale=scale*f[0];\n        else pending.emplace(f.size(),std::move(f));\n\
    \    }\n    if(pending.empty()) return {scale};\n    while(pending.size()>1) {\n\
    \        auto a=pending.extract(pending.begin()),b=pending.extract(pending.begin());\n\
    \        const auto as=a.key(),bs=b.key();\n        if(as>std::numeric_limits<std::size_t>::max()-(bs-1))\n\
    \            throw std::length_error(\"polynomial product size overflows\");\n\
    \        auto c=multiply(a.mapped(),b.mapped());\n        // Trailing zeroes may\
    \ be omitted by the supplied multiplier.\n        c.resize(std::min(limit,as+bs-1),F{0});\n\
    \        const auto size=c.size();\n        pending.emplace(size,std::move(c));\n\
    \    }\n    auto p=std::move(pending.begin()->second);\n    if(!(scale==F{1}))\
    \ for(auto& x:p) x=x*scale;\n    return p;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/fps/SparseFormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SparseFormalPowerSeries.hpp.html\n\
    #line 5 \"daily/fps/SparseFormalPowerSeries.hpp\"\n#include <cstdint>\n#include\
    \ <optional>\n#line 11 \"daily/fps/SparseFormalPowerSeries.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class F>\nclass SparseFormalPowerSeries {\npublic:\n\
    \    using Term=std::pair<std::size_t,F>;\n    using Poly=std::vector<F>;\nprivate:\n\
    \    std::vector<Term> terms_;\n\n    static F invert(F a) {\n        if(a==F{0})\
    \ throw std::domain_error(\"zero sparse FPS denominator\");\n        const F b=[&]\
    \ {\n            if constexpr(requires { a.inv(); }) return a.inv();\n       \
    \     else return F{1}/a;\n        }();\n        if(!(a*b==F{1})) throw std::domain_error(\"\
    nonunit sparse FPS denominator\");\n        return b;\n    }\n    static Poly\
    \ inverse_integers(std::size_t n) {\n        Poly t(n,F{1});\n        if(n<=1)\
    \ return t;\n        for(std::size_t i=1;i<n;++i) t[i]=t[i-1]*static_cast<F>(i);\n\
    \        auto u=invert(t.back());\n        for(auto i=n-1;i>0;--i) {\n       \
    \     t[i]=t[i-1]*u;\n            u=u*static_cast<F>(i);\n        }\n        return\
    \ t;\n    }\n\n    F constant() const { return !terms_.empty() && !terms_.front().first\
    \ ? terms_.front().second : F{0}; }\n\n    Poly shifted_power(F alpha,F value,std::size_t\
    \ n) const {\n        const auto d=terms_.front().first;\n        if(terms_.size()==1\
    \ || terms_[1].first-d>=n) {\n            Poly g(n,F{0});g[0]=value;return g;\n\
    \        }\n        const auto scale=invert(terms_.front().second);\n        const\
    \ auto div=inverse_integers(n);\n        std::vector<Term> coeff;\n        std::vector<F>\
    \ weighted;\n        for(std::size_t j=1;j<terms_.size();++j) {\n            const\
    \ auto [i,x]=terms_[j];\n            if(i-d>=n) break;\n            coeff.push_back({i-d,x*scale});\n\
    \            weighted.push_back(static_cast<F>(i-d)*(alpha+F{1}));\n        }\n\
    \        Poly g(n,F{0});\n        g[0]=value;\n        for(std::size_t i=1;i<n;++i)\
    \ {\n            const auto deg=static_cast<F>(i);\n            F s{0};\n    \
    \        for(std::size_t j=0;j<coeff.size();++j) {\n                const auto\
    \ [q,x]=coeff[j];\n                if(q>i) break;\n                s=s+(weighted[j]-deg)*x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\npublic:\n    explicit SparseFormalPowerSeries(std::span<const Term> terms)\
    \ {\n        for(std::size_t i=0;i<terms.size();++i) {\n            if(i && terms[i-1].first>=terms[i].first)\n\
    \                throw std::invalid_argument(\"sparse FPS terms must strictly\
    \ increase\");\n            if(!(terms[i].second==F{0})) terms_.push_back(terms[i]);\n\
    \        }\n    }\n\n    Poly inverse(std::size_t n) const {\n        if(!n) return\
    \ {};\n        const auto c=invert(constant());\n        Poly g(n,F{0});\n   \
    \     g[0]=c;\n        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n \
    \           for(std::size_t j=1;j<terms_.size();++j) {\n                const\
    \ auto [q,x]=terms_[j];\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=(F{0}-s)*c;\n        }\n        return g;\n \
    \   }\n\n    Poly logarithm(std::size_t n) const {\n        if(!n) return {};\n\
    \        if(!(constant()==F{1})) throw std::invalid_argument(\"sparse FPS log\
    \ needs constant one\");\n        Poly out(n,F{0});\n        if(terms_.size()==1\
    \ || terms_[1].first>=n) return out;\n        const auto div=inverse_integers(n);\n\
    \        Poly d(n,F{0});\n        for(const auto& [q,x]:terms_) if(q && q<n) d[q]=static_cast<F>(q)*x;\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n                const auto [q,x]=terms_[j];\n                if(q>=i) break;\n\
    \                d[i]=d[i]-x*d[i-q];\n            }\n            out[i]=d[i]*div[i];\n\
    \        }\n        return out;\n    }\n\n    Poly exponential(std::size_t n)\
    \ const {\n        if(!n) return {};\n        if(!(constant()==F{0})) throw std::invalid_argument(\"\
    sparse FPS exp needs constant zero\");\n        if(terms_.empty() || terms_.front().first>=n)\
    \ {\n            Poly g(n,F{0});g[0]=F{1};return g;\n        }\n        const\
    \ auto div=inverse_integers(n);\n        auto coeff=terms_;\n        for(auto&\
    \ [q,x]:coeff) x=x*static_cast<F>(q);\n        Poly g(n,F{0});\n        g[0]=F{1};\n\
    \        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n            for(const\
    \ auto& [q,x]:coeff) {\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\n\n    Poly power(std::uint64_t k,std::size_t n) const {\n        if(!n) return\
    \ {};\n        Poly out(n,F{0});\n        if(!k) { out[0]=F{1};return out; }\n\
    \        if(k==1) {\n            for(const auto& [q,x]:terms_) if(q<n) out[q]=x;\n\
    \            return out;\n        }\n        if(terms_.empty()) return out;\n\
    \        const auto v=terms_.front().first;\n        if(v && k>(n-1)/v) return\
    \ out;\n        const auto shift=v?std::size_t(k)*v:0;\n        F c{1},x=terms_.front().second;\n\
    \        const auto alpha=static_cast<F>(k);\n        while(k) {\n           \
    \ if(k&1) c=c*x;\n            k>>=1;\n            if(k) x=x*x;\n        }\n  \
    \      auto g=shifted_power(alpha,c,n-shift);\n        std::copy(g.begin(),g.end(),out.begin()+shift);\n\
    \        return out;\n    }\n\n    template<class ChooseRoot>\n    std::optional<Poly>\
    \ square_root(std::size_t n,ChooseRoot choose) const {\n        Poly out(n,F{0});\n\
    \        if(terms_.empty() || terms_.front().first>=n) return out;\n        const\
    \ auto [v,c]=terms_.front();\n        if(v&1) return std::nullopt;\n        const\
    \ auto s=choose(c);\n        if(!s || !((*s)*(*s)==c)) return std::nullopt;\n\
    \        auto g=shifted_power(invert(F{2}),*s,n-v);\n        std::copy(g.begin(),g.end(),out.begin()+v/2);\n\
    \        return out;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp.html\n\
    #line 7 \"daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\"\n#include <numeric>\n\
    #line 11 \"daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass SymmetricTridiagonalSpectrum {\n    std::vector<long double>\
    \ diag_,off_;\n    long double scale_=0;\n\n    std::size_t count_scaled(long\
    \ double x) const {\n        constexpr auto tiny=4*std::numeric_limits<long double>::min();\n\
    \        std::size_t count=0;\n        long double pivot=1;\n        for(std::size_t\
    \ i=0;i<diag_.size();++i) {\n            auto d=diag_[i]-x;\n            if(i)\
    \ d-=(off_[i-1]/pivot)*off_[i-1];\n            if(std::abs(d)<tiny) d=d>0?tiny:-tiny;\n\
    \            count+=d<0;\n            pivot=d;\n        }\n        return count;\n\
    \    }\n\npublic:\n    SymmetricTridiagonalSpectrum(std::vector<long double> diagonal,std::vector<long\
    \ double> off_diagonal)\n        : diag_(std::move(diagonal)),off_(std::move(off_diagonal))\
    \ {\n        if(off_.size()!=(diag_.empty()?0:diag_.size()-1))\n            throw\
    \ std::invalid_argument(\"tridiagonal spectrum shape mismatch\");\n        for(auto\
    \ v:diag_) {\n            if(!std::isfinite(v)) throw std::invalid_argument(\"\
    nonfinite tridiagonal diagonal\");\n            scale_=std::max(scale_,std::abs(v));\n\
    \        }\n        for(auto v:off_) {\n            if(!std::isfinite(v)) throw\
    \ std::invalid_argument(\"nonfinite tridiagonal off-diagonal\");\n           \
    \ scale_=std::max(scale_,std::abs(v));\n        }\n        if(scale_) {\n    \
    \        for(auto& v:diag_) v/=scale_;\n            for(auto& v:off_) v/=scale_;\n\
    \        }\n    }\n\n    std::size_t size() const { return diag_.size(); }\n\n\
    \    std::size_t count_at_most(long double x) const {\n        if(std::isnan(x))\
    \ throw std::invalid_argument(\"NaN eigenvalue threshold\");\n        if(!scale_)\
    \ return x>=0?size():0;\n        const auto t=x/scale_;\n        if(t<=-4) return\
    \ 0;\n        if(t>=4) return size();\n        return count_scaled(t);\n    }\n\
    \n    long double eigenvalue(std::size_t k,\n        long double tolerance=64*std::numeric_limits<long\
    \ double>::epsilon()) const {\n        if(k>=size()) throw std::out_of_range(\"\
    eigenvalue index\");\n        if(!(tolerance>0 && tolerance<1)) throw std::invalid_argument(\"\
    invalid eigenvalue tolerance\");\n        if(!scale_) return 0;\n        long\
    \ double l=-4,r=4;\n        while(r-l>tolerance) {\n            const auto mid=std::midpoint(l,r);\n\
    \            if(mid==l || mid==r) break;\n            if(count_scaled(mid)>k)\
    \ r=mid;\n            else l=mid;\n        }\n        const auto x=std::midpoint(l,r)*scale_;\n\
    \        if(!std::isfinite(x)) throw std::overflow_error(\"tridiagonal eigenvalue\
    \ overflows\");\n        return x;\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 7 \"tests/daily_sparse_and_spectrum.cpp\"\
    \n#include <cassert>\n#line 13 \"tests/daily_sparse_and_spectrum.cpp\"\n#include\
    \ <random>\n#line 17 \"tests/daily_sparse_and_spectrum.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing F=ModInt<101>;\nusing P=std::vector<F>;\nusing R=long double;\n\
    \ntemplate<class T>\nstd::vector<T> naive(const std::vector<T>& a,const std::vector<T>&\
    \ b,std::size_t n) {\n    std::vector<T> g(n);\n    for(std::size_t i=0;i<a.size()\
    \ && i<n;++i)\n        for(std::size_t j=0;j<b.size() && j<n-i;++j) g[i+j]+=a[i]*b[j];\n\
    \    return g;\n}\n\nstd::vector<R> jacobi(const std::vector<R>& d,const std::vector<R>&\
    \ e) {\n    const auto n=d.size();\n    std::vector<std::vector<R>> a(n,std::vector<R>(n));\n\
    \    for(std::size_t i=0;i<n;++i) {\n        a[i][i]=d[i];\n        if(i) a[i-1][i]=a[i][i-1]=e[i-1];\n\
    \    }\n    for(unsigned step=0;step<10000;++step) {\n        std::size_t p=0,q=0;\n\
    \        R best=0;\n        for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)\n\
    \            if(std::abs(a[i][j])>best) { best=std::abs(a[i][j]);p=i;q=j; }\n\
    \        if(best<1e-16L) break;\n        const auto theta=std::atan2(2*a[p][q],a[q][q]-a[p][p])/2;\n\
    \        const auto c=std::cos(theta),s=std::sin(theta);\n        const auto x=a[p][p],y=a[p][q],z=a[q][q];\n\
    \        a[p][p]=c*c*x-2*s*c*y+s*s*z;\n        a[q][q]=s*s*x+2*s*c*y+c*c*z;\n\
    \        a[p][q]=a[q][p]=0;\n        for(std::size_t k=0;k<n;++k) if(k!=p && k!=q)\
    \ {\n            const auto u=a[k][p],v=a[k][q];\n            a[k][p]=a[p][k]=c*u-s*v;\n\
    \            a[k][q]=a[q][k]=s*u+c*v;\n        }\n    }\n    std::vector<R> out(n);\n\
    \    for(std::size_t i=0;i<n;++i) out[i]=a[i][i];\n    std::sort(out.begin(),out.end());\n\
    \    return out;\n}\n\nint main() {\n    std::mt19937 rng(30573);\n    using FPS=SparseFormalPowerSeries<F>;\n\
    \    const auto sparse=[](const P& a) {\n        std::vector<FPS::Term> terms;\n\
    \        for(std::size_t i=0;i<a.size();++i) if(a[i]!=F(0)) terms.push_back({i,a[i]});\n\
    \        return FPS(terms);\n    };\n    const auto root=[](F x)->std::optional<F>\
    \ {\n        for(unsigned i=0;i<101;++i) if(F(i)*F(i)==x) return F(i);\n     \
    \   return std::nullopt;\n    };\n    for(int rep=0;rep<1200;++rep) {\n      \
    \  const std::size_t n=1+rng()%50;\n        P a(n),g(n),one(n);\n        one[0]=g[0]=1;\n\
    \        for(auto& x:a) if(rng()%4==0) x=rng()%101;\n        a[0]=0;\n       \
    \ for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];\n\
    \            g[i]/=F(i);\n        }\n        assert(sparse(a).exponential(n)==g);\n\
    \        assert(sparse(g).logarithm(n)==a);\n        a[0]=1+rng()%100;\n     \
    \   assert(naive(a,sparse(a).inverse(n),n)==one);\n        if(rep%2==0) a[0]=0;\n\
    \        const auto k=rng()%12;\n        auto expected=one;\n        for(unsigned\
    \ j=0;j<k;++j) expected=naive(expected,a,n);\n        assert(sparse(a).power(k,n)==expected);\n\
    \        if(a[0]==F(0)) assert(sparse(a).power(std::numeric_limits<std::uint64_t>::max(),n)==P(n));\n\
    \        const auto sq=naive(a,a,n);\n        const auto x=sparse(sq).square_root(n,root);\n\
    \        assert(x && naive(*x,*x,n)==sq);\n    }\n    assert(!sparse(P{0,1}).square_root(3,root));\n\
    \    assert(!sparse(P{2}).square_root(1,root));\n    using R8=ModInt<8>;\n   \
    \ const std::vector<SparseFormalPowerSeries<R8>::Term> terms{{0,3},{2,7}};\n \
    \   const std::vector<R8> a{3,0,7};\n    auto prod=naive(a,SparseFormalPowerSeries<R8>(terms).inverse(80),80);\n\
    \    assert(prod[0]==R8(1) && std::all_of(prod.begin()+1,prod.end(),[](R8 x){return\
    \ x==R8(0);}));\n\n    for(int rep=0;rep<1700;++rep) {\n        std::vector<std::vector<R8>>\
    \ factors(rng()%12);\n        for(auto& f:factors) {\n            f.resize(rng()%12);\n\
    \            for(auto& x:f) x=R8(rng());\n        }\n        const std::size_t\
    \ lim=rng()%42;\n        std::vector<R8> want;\n        if(lim) {\n          \
    \  want={1};\n            for(const auto& f:factors) {\n                if(f.empty()\
    \ || want.empty()) { want.clear();break; }\n                want=naive(want,f,std::min(lim,want.size()+f.size()-1));\n\
    \            }\n        }\n        const auto got=polynomial_product_many(factors,[](const\
    \ auto& x,const auto& y) {\n            return naive(x,y,x.size()+y.size()-1);\n\
    \        },lim);\n        assert(got==want);\n    }\n\n    constexpr auto pi=std::numbers::pi_v<R>;\n\
    \    for(std::size_t n=0;n<=140;++n) {\n        std::vector<FourierComplex> a(n);\n\
    \        for(auto& x:a) x={R(int(rng()%31)-15),R(int(rng()%31)-15)};\n       \
    \ const auto got=discrete_fourier_transform(a);\n        for(std::size_t k=0;k<n;++k)\
    \ {\n            FourierComplex ref{0};\n            for(std::size_t j=0;j<n;++j)\n\
    \                ref+=a[j]*std::polar(1.0L,-2*pi*static_cast<R>((j*k)%n)/static_cast<R>(n));\n\
    \            assert(std::abs(got[k]-ref)<1e-9L);\n        }\n        const auto\
    \ round=discrete_fourier_transform(got,true);\n        for(std::size_t i=0;i<n;++i)\
    \ assert(std::abs(round[i]-a[i])<1e-10L);\n    }\n    for(int it=0;it<220;++it)\
    \ {\n        const std::size_t n=1+rng()%100,m=1+rng()%100;\n        std::vector<R>\
    \ a(n),b(m);\n        for(auto& x:a) x=R(int(rng()%29)-14);\n        for(auto&\
    \ x:b) x=R(int(rng()%29)-14);\n        const auto want=naive(a,b,n+m-1),got=real_convolution(a,b);\n\
    \        for(std::size_t i=0;i<got.size();++i) assert(std::abs(got[i]-want[i])<1e-8L);\n\
    \    }\n    {\n        const std::size_t n=65535;\n        std::vector<FourierComplex>\
    \ a(n);\n        a[0]=3;\n        const auto out=discrete_fourier_transform(a);\n\
    \        for(const auto& x:out) assert(std::abs(x-FourierComplex(3))<1e-8L);\n\
    \    }\n\n    for(int it=0;it<1000;++it) {\n        const std::size_t n=1+rng()%16;\n\
    \        std::vector<R> d(n),e(n-1);\n        for(auto& x:d) x=int(rng()%33)-16;\n\
    \        for(auto& x:e) x=int(rng()%17)-8;\n        const auto want=jacobi(d,e);\n\
    \        const SymmetricTridiagonalSpectrum s(d,e);\n        for(std::size_t k=0;k<n;++k)\
    \ assert(std::abs(s.eigenvalue(k)-want[k])<1e-10L);\n        for(std::size_t i=1;i<n;++i)\
    \ if(want[i]-want[i-1]>1e-7L)\n            assert(s.count_at_most((want[i]+want[i-1])/2)==i);\n\
    \        assert(s.count_at_most(-1e10L)==0 && s.count_at_most(1e10L)==n);\n  \
    \  }\n    {\n        const std::size_t n=30000;\n        const SymmetricTridiagonalSpectrum\
    \ a(std::vector<R>(n,5),std::vector<R>(n-1,-2));\n        for(const auto k:{0U,123U,17000U,29999U})\
    \ {\n            const auto x=5-4*std::cos(pi*static_cast<R>(k+1)/static_cast<R>(n+1));\n\
    \            assert(std::abs(a.eigenvalue(k)-x)<1e-10L);\n        }\n        const\
    \ SymmetricTridiagonalSpectrum repeated({1,1,1},{0,0});\n        assert(repeated.count_at_most(1)==3\
    \ && repeated.count_at_most(0)==0);\n        const SymmetricTridiagonalSpectrum\
    \ tiny({1e-150L,1e-150L},{1e-150L});\n        assert(std::abs(tiny.eigenvalue(1)/1e-150L-2)<1e-10L);\n\
    \    }\n}\n"
  code: "#include \"../daily/convolution/FourierTransform.hpp\"\n#include \"../daily/fps/PolynomialProductMany.hpp\"\
    \n#include \"../daily/fps/SparseFormalPowerSeries.hpp\"\n#include \"../daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cmath>\n#include <cstddef>\n#include <limits>\n#include <numbers>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing F=ModInt<101>;\nusing\
    \ P=std::vector<F>;\nusing R=long double;\n\ntemplate<class T>\nstd::vector<T>\
    \ naive(const std::vector<T>& a,const std::vector<T>& b,std::size_t n) {\n   \
    \ std::vector<T> g(n);\n    for(std::size_t i=0;i<a.size() && i<n;++i)\n     \
    \   for(std::size_t j=0;j<b.size() && j<n-i;++j) g[i+j]+=a[i]*b[j];\n    return\
    \ g;\n}\n\nstd::vector<R> jacobi(const std::vector<R>& d,const std::vector<R>&\
    \ e) {\n    const auto n=d.size();\n    std::vector<std::vector<R>> a(n,std::vector<R>(n));\n\
    \    for(std::size_t i=0;i<n;++i) {\n        a[i][i]=d[i];\n        if(i) a[i-1][i]=a[i][i-1]=e[i-1];\n\
    \    }\n    for(unsigned step=0;step<10000;++step) {\n        std::size_t p=0,q=0;\n\
    \        R best=0;\n        for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)\n\
    \            if(std::abs(a[i][j])>best) { best=std::abs(a[i][j]);p=i;q=j; }\n\
    \        if(best<1e-16L) break;\n        const auto theta=std::atan2(2*a[p][q],a[q][q]-a[p][p])/2;\n\
    \        const auto c=std::cos(theta),s=std::sin(theta);\n        const auto x=a[p][p],y=a[p][q],z=a[q][q];\n\
    \        a[p][p]=c*c*x-2*s*c*y+s*s*z;\n        a[q][q]=s*s*x+2*s*c*y+c*c*z;\n\
    \        a[p][q]=a[q][p]=0;\n        for(std::size_t k=0;k<n;++k) if(k!=p && k!=q)\
    \ {\n            const auto u=a[k][p],v=a[k][q];\n            a[k][p]=a[p][k]=c*u-s*v;\n\
    \            a[k][q]=a[q][k]=s*u+c*v;\n        }\n    }\n    std::vector<R> out(n);\n\
    \    for(std::size_t i=0;i<n;++i) out[i]=a[i][i];\n    std::sort(out.begin(),out.end());\n\
    \    return out;\n}\n\nint main() {\n    std::mt19937 rng(30573);\n    using FPS=SparseFormalPowerSeries<F>;\n\
    \    const auto sparse=[](const P& a) {\n        std::vector<FPS::Term> terms;\n\
    \        for(std::size_t i=0;i<a.size();++i) if(a[i]!=F(0)) terms.push_back({i,a[i]});\n\
    \        return FPS(terms);\n    };\n    const auto root=[](F x)->std::optional<F>\
    \ {\n        for(unsigned i=0;i<101;++i) if(F(i)*F(i)==x) return F(i);\n     \
    \   return std::nullopt;\n    };\n    for(int rep=0;rep<1200;++rep) {\n      \
    \  const std::size_t n=1+rng()%50;\n        P a(n),g(n),one(n);\n        one[0]=g[0]=1;\n\
    \        for(auto& x:a) if(rng()%4==0) x=rng()%101;\n        a[0]=0;\n       \
    \ for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];\n\
    \            g[i]/=F(i);\n        }\n        assert(sparse(a).exponential(n)==g);\n\
    \        assert(sparse(g).logarithm(n)==a);\n        a[0]=1+rng()%100;\n     \
    \   assert(naive(a,sparse(a).inverse(n),n)==one);\n        if(rep%2==0) a[0]=0;\n\
    \        const auto k=rng()%12;\n        auto expected=one;\n        for(unsigned\
    \ j=0;j<k;++j) expected=naive(expected,a,n);\n        assert(sparse(a).power(k,n)==expected);\n\
    \        if(a[0]==F(0)) assert(sparse(a).power(std::numeric_limits<std::uint64_t>::max(),n)==P(n));\n\
    \        const auto sq=naive(a,a,n);\n        const auto x=sparse(sq).square_root(n,root);\n\
    \        assert(x && naive(*x,*x,n)==sq);\n    }\n    assert(!sparse(P{0,1}).square_root(3,root));\n\
    \    assert(!sparse(P{2}).square_root(1,root));\n    using R8=ModInt<8>;\n   \
    \ const std::vector<SparseFormalPowerSeries<R8>::Term> terms{{0,3},{2,7}};\n \
    \   const std::vector<R8> a{3,0,7};\n    auto prod=naive(a,SparseFormalPowerSeries<R8>(terms).inverse(80),80);\n\
    \    assert(prod[0]==R8(1) && std::all_of(prod.begin()+1,prod.end(),[](R8 x){return\
    \ x==R8(0);}));\n\n    for(int rep=0;rep<1700;++rep) {\n        std::vector<std::vector<R8>>\
    \ factors(rng()%12);\n        for(auto& f:factors) {\n            f.resize(rng()%12);\n\
    \            for(auto& x:f) x=R8(rng());\n        }\n        const std::size_t\
    \ lim=rng()%42;\n        std::vector<R8> want;\n        if(lim) {\n          \
    \  want={1};\n            for(const auto& f:factors) {\n                if(f.empty()\
    \ || want.empty()) { want.clear();break; }\n                want=naive(want,f,std::min(lim,want.size()+f.size()-1));\n\
    \            }\n        }\n        const auto got=polynomial_product_many(factors,[](const\
    \ auto& x,const auto& y) {\n            return naive(x,y,x.size()+y.size()-1);\n\
    \        },lim);\n        assert(got==want);\n    }\n\n    constexpr auto pi=std::numbers::pi_v<R>;\n\
    \    for(std::size_t n=0;n<=140;++n) {\n        std::vector<FourierComplex> a(n);\n\
    \        for(auto& x:a) x={R(int(rng()%31)-15),R(int(rng()%31)-15)};\n       \
    \ const auto got=discrete_fourier_transform(a);\n        for(std::size_t k=0;k<n;++k)\
    \ {\n            FourierComplex ref{0};\n            for(std::size_t j=0;j<n;++j)\n\
    \                ref+=a[j]*std::polar(1.0L,-2*pi*static_cast<R>((j*k)%n)/static_cast<R>(n));\n\
    \            assert(std::abs(got[k]-ref)<1e-9L);\n        }\n        const auto\
    \ round=discrete_fourier_transform(got,true);\n        for(std::size_t i=0;i<n;++i)\
    \ assert(std::abs(round[i]-a[i])<1e-10L);\n    }\n    for(int it=0;it<220;++it)\
    \ {\n        const std::size_t n=1+rng()%100,m=1+rng()%100;\n        std::vector<R>\
    \ a(n),b(m);\n        for(auto& x:a) x=R(int(rng()%29)-14);\n        for(auto&\
    \ x:b) x=R(int(rng()%29)-14);\n        const auto want=naive(a,b,n+m-1),got=real_convolution(a,b);\n\
    \        for(std::size_t i=0;i<got.size();++i) assert(std::abs(got[i]-want[i])<1e-8L);\n\
    \    }\n    {\n        const std::size_t n=65535;\n        std::vector<FourierComplex>\
    \ a(n);\n        a[0]=3;\n        const auto out=discrete_fourier_transform(a);\n\
    \        for(const auto& x:out) assert(std::abs(x-FourierComplex(3))<1e-8L);\n\
    \    }\n\n    for(int it=0;it<1000;++it) {\n        const std::size_t n=1+rng()%16;\n\
    \        std::vector<R> d(n),e(n-1);\n        for(auto& x:d) x=int(rng()%33)-16;\n\
    \        for(auto& x:e) x=int(rng()%17)-8;\n        const auto want=jacobi(d,e);\n\
    \        const SymmetricTridiagonalSpectrum s(d,e);\n        for(std::size_t k=0;k<n;++k)\
    \ assert(std::abs(s.eigenvalue(k)-want[k])<1e-10L);\n        for(std::size_t i=1;i<n;++i)\
    \ if(want[i]-want[i-1]>1e-7L)\n            assert(s.count_at_most((want[i]+want[i-1])/2)==i);\n\
    \        assert(s.count_at_most(-1e10L)==0 && s.count_at_most(1e10L)==n);\n  \
    \  }\n    {\n        const std::size_t n=30000;\n        const SymmetricTridiagonalSpectrum\
    \ a(std::vector<R>(n,5),std::vector<R>(n-1,-2));\n        for(const auto k:{0U,123U,17000U,29999U})\
    \ {\n            const auto x=5-4*std::cos(pi*static_cast<R>(k+1)/static_cast<R>(n+1));\n\
    \            assert(std::abs(a.eigenvalue(k)-x)<1e-10L);\n        }\n        const\
    \ SymmetricTridiagonalSpectrum repeated({1,1,1},{0,0});\n        assert(repeated.count_at_most(1)==3\
    \ && repeated.count_at_most(0)==0);\n        const SymmetricTridiagonalSpectrum\
    \ tiny({1e-150L,1e-150L},{1e-150L});\n        assert(std::abs(tiny.eigenvalue(1)/1e-150L-2)<1e-10L);\n\
    \    }\n}\n"
  dependsOn:
  - daily/convolution/FourierTransform.hpp
  - daily/fps/PolynomialProductMany.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_sparse_and_spectrum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sparse_and_spectrum.cpp
layout: document
redirect_from:
- /library/tests/daily_sparse_and_spectrum.cpp
- /library/tests/daily_sparse_and_spectrum.cpp.html
title: tests/daily_sparse_and_spectrum.cpp
---
