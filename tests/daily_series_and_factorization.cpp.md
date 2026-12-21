---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/BinomialTransform.hpp
    title: "\u4E8C\u9805\u5909\u63DB\u3068\u9006\u5909\u63DB"
  - icon: ':warning:'
    path: daily/convolution/DirichletSeries.hpp
    title: "\u30C7\u30A3\u30EA\u30AF\u30EC\u7573\u307F\u8FBC\u307F\u3068\u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':warning:'
    path: daily/fps/SquarefreePolynomial.hpp
    title: "\u6709\u9650\u6A19\u6570\u3067\u306E\u591A\u9805\u5F0F\u306E\u5E73\u65B9\
      \u56E0\u5B50\u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/LinearDiophantineBox.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E00\u6B21\u4E0D\u5B9A\u65B9\u7A0B\u5F0F"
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
  bundledCode: "#line 2 \"daily/fps/RationalFunctionCoefficient.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/RationalFunctionCoefficient.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// [x^n] P(x)/Q(x), where Q(0)\
    \ is a unit in the coefficient ring.\ntemplate<class T,class Convolution,class\
    \ Inverse>\nT rational_function_coefficient(std::vector<T> p,std::vector<T> q,std::uint64_t\
    \ n,\n                                  const T& zero,Convolution conv,Inverse\
    \ inv) {\n    const auto trim=[&](auto& a){ while(!a.empty()&&a.back()==zero)\
    \ a.pop_back(); };\n    const auto extract=[&](const auto& a,std::size_t parity){\n\
    \        std::vector<T> b;\n        b.reserve(a.size()/2+(parity==0&&a.size()%2));\n\
    \        for(std::size_t i=parity;i<a.size();) {\n            b.push_back(a[i]);\n\
    \            if(a.size()-i<=2) break;\n            i+=2;\n        }\n        trim(b);return\
    \ b;\n    };\n    trim(p);trim(q);\n    if(q.empty()||q[0]==zero) throw std::invalid_argument(\"\
    nonunit denominator constant\");\n    while(n&&!p.empty()) {\n        auto reflected=q;\n\
    \        for(std::size_t i=1;i<reflected.size();) {\n            reflected[i]=zero-reflected[i];\n\
    \            if(reflected.size()-i<=2) break;\n            i+=2;\n        }\n\
    \        p=extract(conv(p,reflected),n&1);\n        q=extract(conv(q,reflected),0);\n\
    \        n>>=1;\n    }\n    return p.empty() ? zero : p[0]*inv(q[0]);\n}\n\n}\
    \ // namespace eez::daily\n#line 2 \"daily/convolution/DirichletSeries.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/DirichletSeries.hpp.html\n\
    #line 4 \"daily/convolution/DirichletSeries.hpp\"\n#include <span>\n#line 7 \"\
    daily/convolution/DirichletSeries.hpp\"\n\nnamespace eez::daily {\n\n// Index\
    \ 0 is ignored. (a*b)(k)=sum_{d|k} a(d)b(k/d).\ntemplate<class T,class Add,class\
    \ Multiply>\nstd::vector<T> dirichlet_product(std::span<const T> a,std::span<const\
    \ T> b,\n                                  const T& zero,Add add,Multiply mul)\
    \ {\n    if(a.size()!=b.size()) throw std::invalid_argument(\"Dirichlet series\
    \ length mismatch\");\n    std::vector<T> c(a.size(),zero);\n    if(a.empty())\
    \ return c;\n    const auto n=a.size()-1;\n    for(std::size_t i=1;i<=n;++i)\n\
    \        for(std::size_t j=1;j<=n/i;++j)\n            c[i*j]=add(c[i*j],mul(a[i],b[j]));\n\
    \    return c;\n}\n\n// Left factor a satisfies a*result = delta. inv(a[1]) must\
    \ be a two-sided inverse.\ntemplate<class T,class Inverse>\nstd::vector<T> dirichlet_inverse(std::span<const\
    \ T> a,const T& zero,Inverse inv) {\n    std::vector<T> b(a.size(),zero);\n  \
    \  if(a.size()<2) return b;\n    const auto n=a.size()-1;\n    const T q=inv(a[1]);\n\
    \    b[1]=q;\n    for(std::size_t i=1;i<=n;++i){\n        if(i>1)b[i]=q*b[i];\n\
    \        for(std::size_t j=2;j<=n/i;++j)\n            b[i*j]=b[i*j]-a[j]*b[i];\n\
    \    }\n    return b;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/LinearDiophantineBox.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html\n\
    #line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#include <optional>\n\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 4 \"daily/math/LinearDiophantineBox.hpp\"\
    \n#include <algorithm>\n#line 9 \"daily/math/LinearDiophantineBox.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass LinearDiophantineBox {\n    using I=std::int64_t;\n  \
    \  using U=std::uint64_t;\n    U count_=0, height_=0;\n    I x_=0,y_=0,sx_=0,sy_=0;\n\
    \    static I floor_div(I x,I d) { return x/d-(x%d<0); }\n    static I ceil_div(I\
    \ x,I d) { return x/d+(x%d>0); }\n    static I mod(I x,I m) { const I r=x%m; return\
    \ r<0?r+m:r; }\npublic:\n    // a,b and the box endpoints must all be in [-10^9,10^9].\n\
    \    LinearDiophantineBox(I a,I b,I c,I lx,I rx,I ly,I ry) {\n        constexpr\
    \ I limit=1'000'000'000, max_rhs=2*limit*limit;\n        const auto inside=[](I\
    \ z){return -limit<=z&&z<=limit;};\n        if(!inside(a)||!inside(b)||!inside(lx)||!inside(rx)||!inside(ly)||!inside(ry))\n\
    \            throw std::invalid_argument(\"LinearDiophantineBox exceeds the 1e9\
    \ coordinate bound\");\n        if(lx>rx||ly>ry||c<-max_rhs||c>max_rhs) return;\n\
    \        if(!a&&!b){\n            if(c) return;\n            x_=lx;y_=ly;\n  \
    \          height_=U(ry-ly+1);\n            count_=U(rx-lx+1)*height_;\n     \
    \       return;\n        }\n        if(!b){\n            if(c%a||c/a<lx||c/a>rx)return;\n\
    \            x_=c/a;y_=ly;sy_=1;count_=U(ry-ly+1);\n            return;\n    \
    \    }\n        const auto e=extended_gcd(a,b);\n        if(c%e.gcd) return;\n\
    \        sx_=(b<0 ? -b : b)/e.gcd;\n        sy_=b<0 ? a/e.gcd : -a/e.gcd;\n  \
    \      const I x0=(mod(e.x,sx_)*mod(c/e.gcd,sx_))%sx_;\n        const I y0=(c-a*x0)/b;\n\
    \        I low=ceil_div(lx-x0,sx_),high=floor_div(rx-x0,sx_);\n        if(sy_>0){\n\
    \            low=std::max(low,ceil_div(ly-y0,sy_));\n            high=std::min(high,floor_div(ry-y0,sy_));\n\
    \        }else if(sy_<0){\n            low=std::max(low,ceil_div(y0-ry,-sy_));\n\
    \            high=std::min(high,floor_div(y0-ly,-sy_));\n        }else if(y0<ly||y0>ry)return;\n\
    \        if(low>high) return;\n        x_=x0+sx_*low;y_=y0+sy_*low;\n        count_=U(high-low+1);\n\
    \    }\n    U count() const { return count_; }\n    std::optional<std::pair<I,I>>\
    \ kth(U k) const {\n        if(k>=count_) return std::nullopt;\n        if(height_)\
    \ return std::pair{x_+I(k/height_),y_+I(k%height_)};\n        return std::pair{x_+I(k)*sx_,y_+I(k)*sy_};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/convolution/BinomialTransform.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/BinomialTransform.hpp.html\n\
    #line 7 \"daily/convolution/BinomialTransform.hpp\"\n\nnamespace eez::daily {\n\
    \n// b[n] = sum_{k<=n} C(n,k)*a[k]. Inverse weights the terms by (-1)^(n-k).\n\
    template<class T,class Convolution,class Inverse>\nstd::vector<T> binomial_transform(std::span<const\
    \ T> a,const T& zero,const T& one,\n                                   Convolution\
    \ conv,Inverse inv,bool inverse=false) {\n    const auto n=a.size();\n    if(n<=1)\
    \ return std::vector<T>(a.begin(),a.end());\n    std::vector<T> fact(n,one),ifact(n,one),x(n,zero),y(n,zero);\n\
    \    T i_ring=one;\n    for(std::size_t i=1;i<n;++i) {\n        fact[i]=fact[i-1]*i_ring;\n\
    \        i_ring=i_ring+one;\n    }\n    if(fact.back()==zero) throw std::invalid_argument(\"\
    nonunit factorial in binomial transform\");\n    ifact.back()=inv(fact.back());\n\
    \    i_ring=i_ring-one;\n    for(std::size_t i=n-1;i>0;--i){\n        ifact[i-1]=ifact[i]*i_ring;\n\
    \        i_ring=i_ring-one;\n    }\n    for(std::size_t i=0;i<n;++i){\n      \
    \  x[i]=a[i]*ifact[i];\n        y[i]=inverse&&(i&1) ? zero-ifact[i] : ifact[i];\n\
    \    }\n    auto p=conv(x,y);\n    for(std::size_t i=0;i<n;++i) x[i]=i<p.size()\
    \ ? p[i]*fact[i] : zero;\n    return x;\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/fps/SquarefreePolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SquarefreePolynomial.hpp.html\n\
    #line 7 \"daily/fps/SquarefreePolynomial.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct SquarefreePolynomial {\n    T leading;\n    // Each nonconstant monic\
    \ factor is squarefree and paired with its multiplicity.\n    std::vector<std::pair<std::vector<T>,std::size_t>>\
    \ factors;\n};\n\ntemplate<class T,class Inverse,class FrobeniusRoot>\nSquarefreePolynomial<T>\
    \ squarefree_polynomial(std::vector<T> f,std::size_t p,\n    const T& zero,const\
    \ T& one,Inverse inv,FrobeniusRoot frobenius_root) {\n    if(p<2) throw std::invalid_argument(\"\
    prime characteristic required\");\n    const auto trim=[&](auto& a){while(!a.empty()&&a.back()==zero)a.pop_back();};\n\
    \    trim(f);\n    if(f.empty()) throw std::invalid_argument(\"squarefree decomposition\
    \ of zero polynomial\");\n    SquarefreePolynomial<T> result{f.back(),{}};\n \
    \   const T unit=inv(f.back());\n    for(auto& x:f)x=x*unit;\n\n    const auto\
    \ div=[&](std::vector<T> a,const std::vector<T>& b){\n        std::vector<T> q(a.size()>=b.size()\
    \ ? a.size()-b.size()+1 : 0,zero);\n        const T z=(b.back()==one ? one : inv(b.back()));\n\
    \        for(std::size_t i=q.size();i-- >0;){\n            q[i]=a.back()*z;\n\
    \            for(std::size_t j=0;j+1<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];\n \
    \           a.pop_back();\n        }\n        trim(a);\n        return std::pair{std::move(q),std::move(a)};\n\
    \    };\n    const auto gcd=[&](std::vector<T> a,std::vector<T> b){\n        while(!b.empty()){\n\
    \            auto r=div(std::move(a),b).second;\n            a=std::move(b);b=std::move(r);\n\
    \        }\n        const T z=inv(a.back());\n        for(auto& x:a)x=x*z;\n \
    \       return a;\n    };\n    const auto exact=[&](std::vector<T> a,const std::vector<T>&\
    \ b){\n        auto [q,r]=div(std::move(a),b);\n        if(!r.empty())throw std::invalid_argument(\"\
    inexact division in squarefree decomposition\");\n        return q;\n    };\n\
    \    std::size_t multiplier=1;\n    while(f.size()>1){\n        std::vector<T>\
    \ derivative(f.size()-1,zero);\n        T i_ring=one;\n        for(std::size_t\
    \ i=1;i<f.size();++i){\n            derivative[i-1]=f[i]*i_ring;i_ring=i_ring+one;\n\
    \        }\n        trim(derivative);\n        auto common=gcd(f,std::move(derivative));\n\
    \        auto w=exact(std::move(f),common);\n        for(std::size_t i=1;w.size()>1;++i){\n\
    \            auto y=gcd(w,common);\n            auto z=exact(std::move(w),y);\n\
    \            if(z.size()>1)result.factors.emplace_back(std::move(z),i*multiplier);\n\
    \            common=exact(std::move(common),y);\n            w=std::move(y);\n\
    \        }\n        if(common.size()<=1)break;\n        std::vector<T> next((common.size()-1)/p+1,zero);\n\
    \        for(std::size_t i=0;i<common.size();++i){\n            if(i%p==0)next[i/p]=frobenius_root(common[i]);\n\
    \            else if(!(common[i]==zero))throw std::invalid_argument(\"wrong field\
    \ characteristic\");\n        }\n        trim(next);\n        if(next.empty())throw\
    \ std::invalid_argument(\"invalid Frobenius root\");\n        multiplier*=p;\n\
    \        f=std::move(next);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 8 \"tests/daily_series_and_factorization.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 12 \"tests/daily_series_and_factorization.cpp\"\
    \n#include <random>\n#line 14 \"tests/daily_series_and_factorization.cpp\"\n\n\
    using namespace eez::daily;\nusing I=std::int64_t;\n\ntemplate<class T>\nstd::vector<T>\
    \ convolution(const std::vector<T>& a,const std::vector<T>& b){\n    const T zero{0};\n\
    \    if(a.empty()||b.empty()) return {};\n    std::vector<T> c(a.size()+b.size()-1,zero);\n\
    \    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\n\
    \        c[i+j]=c[i+j]+a[i]*b[j];\n    while(!c.empty()&&c.back()==zero)c.pop_back();\n\
    \    return c;\n}\n\nvoid coefficient(std::mt19937_64& rng){\n    using Z=ModInt<8>;\n\
    \    for(int tt=0;tt<1600;++tt){\n        std::vector<Z> p(rng()%28),q(1+rng()%16);\n\
    \        const auto n=rng()%180;\n        for(auto& x:p)x=rng()%8;\n        for(auto&\
    \ x:q)x=rng()%8;\n        q[0]=1+2*(rng()%4);\n        std::vector<Z> series(n+1);\n\
    \        for(std::size_t i=0;i<=n;++i){\n            auto v=i<p.size()?p[i]:Z{0};\n\
    \            for(std::size_t j=1;j<=i&&j<q.size();++j)v-=q[j]*series[i-j];\n \
    \           series[i]=v*q[0].inv();\n        }\n        assert(rational_function_coefficient(p,q,n,Z{0},convolution<Z>,[](Z\
    \ x){return x.inv();})==series[n]);\n    }\n    const std::vector<Z> p{1}, q{1,-1};\n\
    \    assert(rational_function_coefficient(p,q,std::numeric_limits<std::uint64_t>::max(),\n\
    \                                         Z{0},convolution<Z>,[](Z x){return x.inv();})==Z{1});\n\
    }\nstruct Matrix {\n    int a,b,c;\n    explicit Matrix(int x):a(x),b(0),c(x){}\n\
    \    Matrix(int a_,int b_,int c_):a(a_),b(b_),c(c_){}\n    friend bool operator==(const\
    \ Matrix&,const Matrix&)=default;\n};\nMatrix operator+(Matrix a,Matrix b){return\
    \ {(a.a+b.a)%7,(a.b+b.b)%7,(a.c+b.c)%7};}\nMatrix operator-(Matrix a,Matrix b){return\
    \ {(a.a-b.a+7)%7,(a.b-b.b+7)%7,(a.c-b.c+7)%7};}\nMatrix operator*(Matrix a,Matrix\
    \ b){return {a.a*b.a%7,(a.a*b.b+a.b*b.c)%7,a.c*b.c%7};}\nvoid dirichlet(std::mt19937_64&\
    \ rng){\n    for(int tt=0;tt<650;++tt){\n        std::size_t n=1+rng()%160;\n\
    \        std::vector<Matrix> a(n+1,Matrix{0});\n        a[1]=Matrix(1,1,1);\n\
    \        for(std::size_t i=2;i<=n;++i)a[i]=Matrix(int(rng()%7),int(rng()%7),int(rng()%7));\n\
    \        auto b=dirichlet_inverse<Matrix>(a,Matrix{0},[](Matrix e){return Matrix(e.a,6,e.c);});\n\
    \        auto c=dirichlet_product<Matrix>(a,b,Matrix{0},\n            [](auto\
    \ x,auto y){return x+y;},[](auto x,auto y){return x*y;});\n        for(std::size_t\
    \ i=1;i<=n;++i){\n            Matrix x{0},y{0};\n            for(std::size_t j=1;j<=i;++j)if(i%j==0){\n\
    \                x=x+a[j]*b[i/j];y=y+b[j]*a[i/j];\n            }\n           \
    \ assert(x==Matrix{int(i==1)}&&c[i]==x&&y==x);\n        }\n    }\n}\n\nvoid diophantine(std::mt19937_64&\
    \ rng){\n    auto small=[&]{return I(rng()%19)-9;};\n    for(unsigned t=0;t<9000;++t){\n\
    \        I a=small(),b=small(),c=small()*5,lx=small(),rx=small(),ly=small(),ry=small();\n\
    \        if(t%2){if(lx>rx)std::swap(lx,rx);if(ly>ry)std::swap(ly,ry);}\n     \
    \   std::vector<std::pair<I,I>> ans;\n        for(I x=lx;x<=rx;++x)for(I y=ly;y<=ry;++y)if(a*x+b*y==c)\
    \ ans.emplace_back(x,y);\n        LinearDiophantineBox box(a,b,c,lx,rx,ly,ry);\n\
    \        assert(box.count()==ans.size()&&!box.kth(ans.size()));\n        for(std::size_t\
    \ i=0;i<ans.size();++i)assert(box.kth(i)==ans[i]);\n    }\n    constexpr I u=1'000'000'000;\n\
    \    LinearDiophantineBox degen(0,0,0,-u,u,-u,u);\n    assert(degen.count()==std::uint64_t(2*u+1)*(2*u+1));\n\
    \    assert(degen.kth(0)==std::make_pair(-u,-u)&&degen.kth(degen.count()-1)==std::make_pair(u,u));\n\
    \    for(I s:{-1,1})for(I t:{-1,1}) {\n        LinearDiophantineBox end(s*u,t*u,2*u*u,-u,u,-u,u);\n\
    \        assert(end.count()==1&&end.kth(0)==std::make_pair(s*u,t*u));\n    }\n\
    }\n\nvoid binomial(std::mt19937_64& rng) {\n    using Z=ModInt<1009>;\n    for(int\
    \ tt=0;tt<1500;++tt){\n        const auto n=rng()%80;\n        std::vector<Z>\
    \ a(n);\n        for(auto& x:a)x=rng();\n        std::vector<Z> row(n,0),ref(n,0);\n\
    \        if(n)row[0]=1;\n        for(std::size_t i=0;i<n;++i){\n            for(auto\
    \ j=i;j>0;--j)row[j]+=row[j-1];\n            for(std::size_t j=0;j<=i;++j)ref[i]+=row[j]*a[j];\n\
    \        }\n        auto b=binomial_transform<Z>(a,0,1,convolution<Z>,[](Z x){return\
    \ x.inv();});\n        assert(b==ref);\n        assert(binomial_transform<Z>(b,0,1,convolution<Z>,[](Z\
    \ x){return x.inv();},true)==a);\n    }\n}\n\nstruct F4{\n    unsigned v;\n  \
    \  explicit F4(unsigned a):v(a){}\n    friend bool operator==(F4,F4)=default;\n\
    };\nF4 operator+(F4 x,F4 y){return F4(x.v^y.v);}\nF4 operator-(F4 x,F4 y){return\
    \ x+y;}\nF4 operator*(F4 x,F4 y){\n    unsigned z=0;\n    for(auto a=x.v,b=y.v;b;b>>=1){\n\
    \        if(b&1)z^=a;\n        a<<=1;if(a&4)a^=7;\n    }\n    return F4(z);\n\
    }\nvoid squarefree(std::mt19937_64& rng){\n    const auto f4_inv=[](F4 x){return\
    \ x*x;};\n    for(unsigned t=0;t<2500;++t){\n        const F4 unit(1+rng()%3);\n\
    \        std::vector<F4> f{unit};\n        std::vector<std::vector<F4>> expected(18);\n\
    \        for(unsigned a=0;a<4;++a){\n            const auto mult=rng()%18;\n \
    \           const std::vector<F4> shape{F4(a),F4(1)};\n            for(unsigned\
    \ i=0;i<mult;++i)f=convolution(f,shape);\n            if (!mult) continue;\n \
    \           if(expected[mult].empty())expected[mult]={F4(1)};\n            expected[mult]=convolution(expected[mult],shape);\n\
    \        }\n        auto q=squarefree_polynomial(f,2,F4(0),F4(1),f4_inv,[](F4\
    \ x){return x*x;});\n        assert(q.leading==unit);\n        std::vector<F4>\
    \ built{q.leading};\n        for(const auto& [g,m]:q.factors){\n            assert(m<expected.size()&&expected[m]==g);\n\
    \            expected[m].clear();\n            for(std::size_t i=0;i<m;++i)built=convolution(built,g);\n\
    \        }\n        assert(std::all_of(expected.begin(),expected.end(),[](const\
    \ auto& x){return x.empty();}));\n        assert(built==f);\n    }\n    using\
    \ F=ModInt<3>;\n    const std::vector<F> irreducible{1,0,1},linear{2,1};\n   \
    \ std::vector<F> f{2};\n    for(int i=0;i<9;++i)f=convolution(f,irreducible);\n\
    \    for(int i=0;i<9;++i)f=convolution(f,linear);\n    auto q=squarefree_polynomial(f,3,F{0},F{1},[](F\
    \ x){return x.inv();},[](F x){return x;});\n    assert(q.leading==F{2}&&q.factors.size()==1&&q.factors[0].second==9);\n\
    \    assert(q.factors[0].first==convolution(irreducible,linear));\n}\nint main(){\n\
    \    std::mt19937_64 rng(612190031);\n    coefficient(rng);dirichlet(rng);diophantine(rng);binomial(rng);squarefree(rng);\n\
    }\n"
  code: "#include \"../daily/fps/RationalFunctionCoefficient.hpp\"\n#include \"../daily/convolution/DirichletSeries.hpp\"\
    \n#include \"../daily/math/LinearDiophantineBox.hpp\"\n#include \"../daily/convolution/BinomialTransform.hpp\"\
    \n#include \"../daily/fps/SquarefreePolynomial.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\ntemplate<class T>\nstd::vector<T> convolution(const std::vector<T>&\
    \ a,const std::vector<T>& b){\n    const T zero{0};\n    if(a.empty()||b.empty())\
    \ return {};\n    std::vector<T> c(a.size()+b.size()-1,zero);\n    for(std::size_t\
    \ i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\n        c[i+j]=c[i+j]+a[i]*b[j];\n\
    \    while(!c.empty()&&c.back()==zero)c.pop_back();\n    return c;\n}\n\nvoid\
    \ coefficient(std::mt19937_64& rng){\n    using Z=ModInt<8>;\n    for(int tt=0;tt<1600;++tt){\n\
    \        std::vector<Z> p(rng()%28),q(1+rng()%16);\n        const auto n=rng()%180;\n\
    \        for(auto& x:p)x=rng()%8;\n        for(auto& x:q)x=rng()%8;\n        q[0]=1+2*(rng()%4);\n\
    \        std::vector<Z> series(n+1);\n        for(std::size_t i=0;i<=n;++i){\n\
    \            auto v=i<p.size()?p[i]:Z{0};\n            for(std::size_t j=1;j<=i&&j<q.size();++j)v-=q[j]*series[i-j];\n\
    \            series[i]=v*q[0].inv();\n        }\n        assert(rational_function_coefficient(p,q,n,Z{0},convolution<Z>,[](Z\
    \ x){return x.inv();})==series[n]);\n    }\n    const std::vector<Z> p{1}, q{1,-1};\n\
    \    assert(rational_function_coefficient(p,q,std::numeric_limits<std::uint64_t>::max(),\n\
    \                                         Z{0},convolution<Z>,[](Z x){return x.inv();})==Z{1});\n\
    }\nstruct Matrix {\n    int a,b,c;\n    explicit Matrix(int x):a(x),b(0),c(x){}\n\
    \    Matrix(int a_,int b_,int c_):a(a_),b(b_),c(c_){}\n    friend bool operator==(const\
    \ Matrix&,const Matrix&)=default;\n};\nMatrix operator+(Matrix a,Matrix b){return\
    \ {(a.a+b.a)%7,(a.b+b.b)%7,(a.c+b.c)%7};}\nMatrix operator-(Matrix a,Matrix b){return\
    \ {(a.a-b.a+7)%7,(a.b-b.b+7)%7,(a.c-b.c+7)%7};}\nMatrix operator*(Matrix a,Matrix\
    \ b){return {a.a*b.a%7,(a.a*b.b+a.b*b.c)%7,a.c*b.c%7};}\nvoid dirichlet(std::mt19937_64&\
    \ rng){\n    for(int tt=0;tt<650;++tt){\n        std::size_t n=1+rng()%160;\n\
    \        std::vector<Matrix> a(n+1,Matrix{0});\n        a[1]=Matrix(1,1,1);\n\
    \        for(std::size_t i=2;i<=n;++i)a[i]=Matrix(int(rng()%7),int(rng()%7),int(rng()%7));\n\
    \        auto b=dirichlet_inverse<Matrix>(a,Matrix{0},[](Matrix e){return Matrix(e.a,6,e.c);});\n\
    \        auto c=dirichlet_product<Matrix>(a,b,Matrix{0},\n            [](auto\
    \ x,auto y){return x+y;},[](auto x,auto y){return x*y;});\n        for(std::size_t\
    \ i=1;i<=n;++i){\n            Matrix x{0},y{0};\n            for(std::size_t j=1;j<=i;++j)if(i%j==0){\n\
    \                x=x+a[j]*b[i/j];y=y+b[j]*a[i/j];\n            }\n           \
    \ assert(x==Matrix{int(i==1)}&&c[i]==x&&y==x);\n        }\n    }\n}\n\nvoid diophantine(std::mt19937_64&\
    \ rng){\n    auto small=[&]{return I(rng()%19)-9;};\n    for(unsigned t=0;t<9000;++t){\n\
    \        I a=small(),b=small(),c=small()*5,lx=small(),rx=small(),ly=small(),ry=small();\n\
    \        if(t%2){if(lx>rx)std::swap(lx,rx);if(ly>ry)std::swap(ly,ry);}\n     \
    \   std::vector<std::pair<I,I>> ans;\n        for(I x=lx;x<=rx;++x)for(I y=ly;y<=ry;++y)if(a*x+b*y==c)\
    \ ans.emplace_back(x,y);\n        LinearDiophantineBox box(a,b,c,lx,rx,ly,ry);\n\
    \        assert(box.count()==ans.size()&&!box.kth(ans.size()));\n        for(std::size_t\
    \ i=0;i<ans.size();++i)assert(box.kth(i)==ans[i]);\n    }\n    constexpr I u=1'000'000'000;\n\
    \    LinearDiophantineBox degen(0,0,0,-u,u,-u,u);\n    assert(degen.count()==std::uint64_t(2*u+1)*(2*u+1));\n\
    \    assert(degen.kth(0)==std::make_pair(-u,-u)&&degen.kth(degen.count()-1)==std::make_pair(u,u));\n\
    \    for(I s:{-1,1})for(I t:{-1,1}) {\n        LinearDiophantineBox end(s*u,t*u,2*u*u,-u,u,-u,u);\n\
    \        assert(end.count()==1&&end.kth(0)==std::make_pair(s*u,t*u));\n    }\n\
    }\n\nvoid binomial(std::mt19937_64& rng) {\n    using Z=ModInt<1009>;\n    for(int\
    \ tt=0;tt<1500;++tt){\n        const auto n=rng()%80;\n        std::vector<Z>\
    \ a(n);\n        for(auto& x:a)x=rng();\n        std::vector<Z> row(n,0),ref(n,0);\n\
    \        if(n)row[0]=1;\n        for(std::size_t i=0;i<n;++i){\n            for(auto\
    \ j=i;j>0;--j)row[j]+=row[j-1];\n            for(std::size_t j=0;j<=i;++j)ref[i]+=row[j]*a[j];\n\
    \        }\n        auto b=binomial_transform<Z>(a,0,1,convolution<Z>,[](Z x){return\
    \ x.inv();});\n        assert(b==ref);\n        assert(binomial_transform<Z>(b,0,1,convolution<Z>,[](Z\
    \ x){return x.inv();},true)==a);\n    }\n}\n\nstruct F4{\n    unsigned v;\n  \
    \  explicit F4(unsigned a):v(a){}\n    friend bool operator==(F4,F4)=default;\n\
    };\nF4 operator+(F4 x,F4 y){return F4(x.v^y.v);}\nF4 operator-(F4 x,F4 y){return\
    \ x+y;}\nF4 operator*(F4 x,F4 y){\n    unsigned z=0;\n    for(auto a=x.v,b=y.v;b;b>>=1){\n\
    \        if(b&1)z^=a;\n        a<<=1;if(a&4)a^=7;\n    }\n    return F4(z);\n\
    }\nvoid squarefree(std::mt19937_64& rng){\n    const auto f4_inv=[](F4 x){return\
    \ x*x;};\n    for(unsigned t=0;t<2500;++t){\n        const F4 unit(1+rng()%3);\n\
    \        std::vector<F4> f{unit};\n        std::vector<std::vector<F4>> expected(18);\n\
    \        for(unsigned a=0;a<4;++a){\n            const auto mult=rng()%18;\n \
    \           const std::vector<F4> shape{F4(a),F4(1)};\n            for(unsigned\
    \ i=0;i<mult;++i)f=convolution(f,shape);\n            if (!mult) continue;\n \
    \           if(expected[mult].empty())expected[mult]={F4(1)};\n            expected[mult]=convolution(expected[mult],shape);\n\
    \        }\n        auto q=squarefree_polynomial(f,2,F4(0),F4(1),f4_inv,[](F4\
    \ x){return x*x;});\n        assert(q.leading==unit);\n        std::vector<F4>\
    \ built{q.leading};\n        for(const auto& [g,m]:q.factors){\n            assert(m<expected.size()&&expected[m]==g);\n\
    \            expected[m].clear();\n            for(std::size_t i=0;i<m;++i)built=convolution(built,g);\n\
    \        }\n        assert(std::all_of(expected.begin(),expected.end(),[](const\
    \ auto& x){return x.empty();}));\n        assert(built==f);\n    }\n    using\
    \ F=ModInt<3>;\n    const std::vector<F> irreducible{1,0,1},linear{2,1};\n   \
    \ std::vector<F> f{2};\n    for(int i=0;i<9;++i)f=convolution(f,irreducible);\n\
    \    for(int i=0;i<9;++i)f=convolution(f,linear);\n    auto q=squarefree_polynomial(f,3,F{0},F{1},[](F\
    \ x){return x.inv();},[](F x){return x;});\n    assert(q.leading==F{2}&&q.factors.size()==1&&q.factors[0].second==9);\n\
    \    assert(q.factors[0].first==convolution(irreducible,linear));\n}\nint main(){\n\
    \    std::mt19937_64 rng(612190031);\n    coefficient(rng);dirichlet(rng);diophantine(rng);binomial(rng);squarefree(rng);\n\
    }\n"
  dependsOn:
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/convolution/DirichletSeries.hpp
  - daily/math/LinearDiophantineBox.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/convolution/BinomialTransform.hpp
  - daily/fps/SquarefreePolynomial.hpp
  - daily/math/ModInt.hpp
  isVerificationFile: false
  path: tests/daily_series_and_factorization.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_series_and_factorization.cpp
layout: document
redirect_from:
- /library/tests/daily_series_and_factorization.cpp
- /library/tests/daily_series_and_factorization.cpp.html
title: tests/daily_series_and_factorization.cpp
---
