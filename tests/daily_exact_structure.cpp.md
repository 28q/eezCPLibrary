---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/fps/DividedPowerSeries.hpp
    title: "\u5206\u5272\u51AA\u57FA\u5E95\u306E\u7D1A\u6570\u6F14\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PrimeFieldPolynomialRoots.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u6839"
  - icon: ':warning:'
    path: daily/linear-algebra/SmithNormalForm.hpp
    title: "\u6574\u6570\u884C\u5217\u306ESmith\u6A19\u6E96\u5F62"
  - icon: ':warning:'
    path: daily/linear-algebra/TridiagonalSystem.hpp
    title: "\u4E09\u91CD\u5BFE\u89D2\u884C\u5217\u306E\u7DDA\u5F62\u65B9\u7A0B\u5F0F"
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
  bundledCode: "#line 2 \"daily/linear-algebra/TridiagonalSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/TridiagonalSystem.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Exact field. Reuse a factorization\
    \ for multiple right-hand sides.\ntemplate<class T>\nclass TridiagonalSystem {\n\
    \    std::vector<T> lower_,diag_,upper_,second_,invdiag_;\n    std::vector<bool>\
    \ swapped_;\n    T determinant_;\n    bool singular_=false;\npublic:\n    template<class\
    \ Inverse>\n    TridiagonalSystem(std::vector<T> lower,std::vector<T> diag,std::vector<T>\
    \ upper,\n                      const T& zero,const T& one,Inverse inv)\n    \
    \    :lower_(std::move(lower)),diag_(std::move(diag)),upper_(std::move(upper)),\n\
    \         determinant_(one) {\n        const auto n=diag_.size(),adj=n?n-1:0;\n\
    \        if(lower_.size()!=adj||upper_.size()!=adj)\n            throw std::invalid_argument(\"\
    tridiagonal diagonal lengths do not match\");\n        second_.assign(n>=2?n-2:0,zero);\n\
    \        invdiag_.assign(n,zero);\n        swapped_.assign(adj,false);\n     \
    \   for(std::size_t i=0;i<n;++i){\n            if(diag_[i]==zero){\n         \
    \       if(i==adj||lower_[i]==zero){\n                    singular_=true;determinant_=zero;return;\n\
    \                }\n                // With a zero diagonal pivot, swapping adjacent\
    \ rows creates\n                // a second superdiagonal but no nonzero multiplier\
    \ at this step.\n                swapped_[i]=true;\n                diag_[i]=lower_[i];\n\
    \                std::swap(diag_[i+1],upper_[i]);\n                if(i+1<adj)\
    \ {\n                    second_[i]=upper_[i+1];\n                    upper_[i+1]=zero;\n\
    \                }\n                determinant_=zero-determinant_;\n        \
    \    }else if(i<adj){\n                invdiag_[i]=inv(diag_[i]);\n          \
    \      lower_[i]=lower_[i]*invdiag_[i];\n                diag_[i+1]=diag_[i+1]-lower_[i]*upper_[i];\n\
    \                determinant_=determinant_*diag_[i];\n                continue;\n\
    \            }\n            invdiag_[i]=inv(diag_[i]);\n            determinant_=determinant_*diag_[i];\n\
    \        }\n    }\n    std::size_t size() const{return diag_.size();}\n    bool\
    \ singular() const{return singular_;}\n    T determinant() const{return determinant_;}\n\
    \    std::optional<std::vector<T>> solve(std::vector<T> b) const {\n        const\
    \ auto n=size();\n        if(b.size()!=n)throw std::invalid_argument(\"tridiagonal\
    \ RHS length\");\n        if(singular_)return std::nullopt;\n        for(std::size_t\
    \ i=0;i+1<n;++i)\n            if(swapped_[i])std::swap(b[i],b[i+1]);\n       \
    \     else b[i+1]=b[i+1]-lower_[i]*b[i];\n        for(std::size_t i=n;i-- >0;){\n\
    \            if(i+1<n)b[i]=b[i]-upper_[i]*b[i+1];\n            if(i+2<n)b[i]=b[i]-second_[i]*b[i+2];\n\
    \            b[i]=b[i]*invdiag_[i];\n        }\n        return b;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"daily/linear-algebra/SmithNormalForm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SmithNormalForm.hpp.html\n\
    #line 8 \"daily/linear-algebra/SmithNormalForm.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class Int>\nstruct SmithNormalForm {\n    std::vector<Int> diagonal;\n\
    \    std::optional<std::vector<std::vector<Int>>> left,right;\n};\n\n// Integer\
    \ Euclidean division and exact arithmetic. With witnesses U*A*V=D.\ntemplate<class\
    \ Int>\nSmithNormalForm<Int> smith_normal_form(std::vector<std::vector<Int>> a,\n\
    \                                      std::size_t columns,bool witnesses=false)\
    \ {\n    const auto n=a.size(),m=columns;\n    for(const auto& row:a)if(row.size()!=m)throw\
    \ std::invalid_argument(\"Smith matrix shape\");\n    const Int zero=0,one=1;\n\
    \    SmithNormalForm<Int> result;\n    const auto identity=[&](std::size_t k){\n\
    \        std::vector<std::vector<Int>> z(k,std::vector<Int>(k,zero));\n      \
    \  for(std::size_t i=0;i<k;++i)z[i][i]=one;\n        return z;\n    };\n    if(witnesses){result.left=identity(n);result.right=identity(m);}\n\
    \    const auto swap_rows=[&](std::size_t i,std::size_t j){\n        a[i].swap(a[j]);\n\
    \        if(witnesses)(*result.left)[i].swap((*result.left)[j]);\n    };\n   \
    \ const auto swap_cols=[&](std::size_t i,std::size_t j){\n        for(auto& row:a)std::swap(row[i],row[j]);\n\
    \        if(witnesses)for(auto& row:*result.right)std::swap(row[i],row[j]);\n\
    \    };\n    const auto row_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(std::size_t l=0;l<m;++l)a[i][l]-=q*a[j][l];\n        if(witnesses)\n\
    \            for(std::size_t l=0;l<n;++l)(*result.left)[i][l]-=q*(*result.left)[j][l];\n\
    \    };\n    const auto col_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(auto& row:a)row[i]-=q*row[j];\n        if(witnesses)for(auto& row:*result.right)row[i]-=q*row[j];\n\
    \    };\n    for(std::size_t k=0;k<n&&k<m;++k){\n        std::size_t pi=n,pj=m;\n\
    \        for(std::size_t i=k;i<n&&pi==n;++i)\n            for(std::size_t j=k;j<m;++j)if(a[i][j]!=zero){pi=i;pj=j;break;}\n\
    \        if(pi==n)break;\n        swap_rows(k,pi);swap_cols(k,pj);\n        while(true){\n\
    \            bool retry=false;\n            for(std::size_t i=k+1;i<n;++i)if(a[i][k]!=zero){\n\
    \                const Int q=a[i][k]/a[k][k];\n                row_sub(i,k,q);\n\
    \                if(a[i][k]!=zero){swap_rows(i,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            for(std::size_t j=k+1;j<m;++j)if(a[k][j]!=zero){\n\
    \                const Int q=a[k][j]/a[k][k];\n                col_sub(j,k,q);\n\
    \                if(a[k][j]!=zero){swap_cols(j,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            // A nondivisible trailing\
    \ entry can be brought into the pivot row.\n            for(std::size_t i=k+1;i<n&&!retry;++i)\n\
    \                for(std::size_t j=k+1;j<m;++j)if(a[i][j]%a[k][k]!=zero){\n  \
    \                  const Int minus_one=zero-one;\n                    row_sub(k,i,minus_one);retry=true;break;\n\
    \                }\n            if(!retry)break;\n        }\n        if(a[k][k]<zero){\n\
    \            for(auto& x:a[k])x=-x;\n            if(witnesses)for(auto& x:(*result.left)[k])x=-x;\n\
    \        }\n        result.diagonal.push_back(a[k][k]);\n    }\n    result.diagonal.resize(n<m?n:m,zero);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/fps/ConsecutiveSampleShift.hpp\"\n#include\
    \ <limits>\n#include <span>\n#line 9 \"daily/fps/ConsecutiveSampleShift.hpp\"\n\
    \nnamespace eez::daily {\n\n// Given f(0),...,f(n-1) for deg f<n over a field,\
    \ find f(c),...,f(c+m-1).\ntemplate<class T,class Convolution,class Inverse>\n\
    std::vector<T> consecutive_sample_shift(std::span<const T> y,const T& c,std::size_t\
    \ m,\n    const T& zero,const T& one,Convolution conv,Inverse inv) {\n    const\
    \ auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n    if(n==1)return\
    \ std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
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
    \ eez::daily\n#line 2 \"daily/fps/DividedPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/DividedPowerSeries.hpp.html\n\
    #line 8 \"daily/fps/DividedPowerSeries.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ divided_power_detail {\ntemplate<class T,class Step>\nstd::vector<T> rows(std::size_t\
    \ n,const T& zero,const T& one,Step step) {\n    std::vector<T> b(n,zero),choose(n,zero);\n\
    \    if(n)choose[0]=one;\n    for(std::size_t i=0;i<n;++i){\n        step(i,choose,b);\n\
    \        if(i+1<n)for(std::size_t j=i+1;j>0;--j)choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return b;\n}\n}\n\n// Coefficients refer to the divided-power basis\
    \ x^[n], not the ordinary x^n.\ntemplate<class T>\nstd::vector<T> divided_power_product(std::span<const\
    \ T> a,std::span<const T> b,\n    std::size_t n,const T& zero,const T& one) {\n\
    \    return divided_power_detail::rows<T>(n,zero,one,[&](auto i,const auto& c,auto&\
    \ out){\n        const auto lo=i>=b.size()?i-b.size()+1:0;\n        const auto\
    \ hi=std::min(a.size(),i+1);\n        for(auto j=lo;j<hi;++j)out[i]=out[i]+c[j]*a[j]*b[i-j];\n\
    \    });\n}\n\ntemplate<class T,class Inverse>\nstd::vector<T> divided_power_inverse(std::span<const\
    \ T> a,std::size_t n,\n    const T& zero,const T& one,Inverse inv) {\n    if(!n)return\
    \ {};\n    if(a.empty())throw std::invalid_argument(\"divided-power inverse needs\
    \ a unit constant\");\n    const T unit=inv(a[0]);\n    return divided_power_detail::rows<T>(n,zero,one,[&](auto\
    \ i,const auto& c,auto& ans){\n        if(!i){ans[0]=unit;return;}\n        T\
    \ x=zero;\n        for(std::size_t j=1;j<std::min(a.size(),i+1);++j)x=x+c[j]*a[j]*ans[i-j];\n\
    \        ans[i]=(zero-x)*unit;\n    });\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ divided_power_exp(std::span<const T> a,std::size_t n,\n    const T& zero,const\
    \ T& one) {\n    if(!n)return {};\n    if(!a.empty()&&!(a[0]==zero))throw std::invalid_argument(\"\
    divided-power exp needs zero constant\");\n    std::vector<T> ans(n,zero);\n \
    \   ans[0]=one;\n    divided_power_detail::rows<T>(n-1,zero,one,[&](auto i,const\
    \ auto& c,auto&){\n        for(std::size_t j=0;a.size()>1&&j<std::min(a.size()-1,i+1);++j)\n\
    \            ans[i+1]=ans[i+1]+c[j]*a[j+1]*ans[i-j];\n    });\n    return ans;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/PrimeFieldPolynomialRoots.hpp.html\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t\
    \ a, std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 7 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\
    \n#include <random>\n#line 11 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\n\n\
    namespace eez::daily {\nnamespace prime_polynomial_roots_detail {\ntemplate<std::uint32_t\
    \ P>\nclass Arithmetic {\n    using F=ModInt<P>;\n    using Poly=std::vector<F>;\n\
    public:\n    static void trim(Poly& a) {\n        while(!a.empty()&&a.back()==F{0})a.pop_back();\n\
    \    }\n    static std::pair<Poly,Poly> div(Poly a,const Poly& b) {\n        if(a.size()<b.size())return\
    \ {{},std::move(a)};\n        const F r=b.back()==F{1}?F{1}:b.back().inv();\n\
    \        Poly q(a.size()-b.size()+1);\n        for(std::size_t i=q.size();i--\
    \ >0;){\n            const F c=a.back()*r;\n            q[i]=c;\n            if(c!=F{0})for(std::size_t\
    \ j=0;j+1<b.size();++j)a[i+j]-=c*b[j];\n            a.pop_back();\n        }\n\
    \        trim(a);\n        return {std::move(q),std::move(a)};\n    }\n    static\
    \ Poly gcd(Poly a,Poly b) {\n        while(!b.empty()){\n            auto r=div(std::move(a),b).second;\n\
    \            a=std::move(b);b=std::move(r);\n        }\n        if(!a.empty()&&a.back()!=F{1}){\n\
    \            const F r=a.back().inv();\n            for(auto& c:a)c*=r;\n    \
    \    }\n        return a;\n    }\n    static Poly multiply(const Poly& a,const\
    \ Poly& b,const Poly& mod) {\n        if(a.empty()||b.empty())return {};\n   \
    \     Poly c(a.size()+b.size()-1);\n        if(&a==&b){\n            for(std::size_t\
    \ i=0;i<a.size();++i){\n                c[2*i]+=a[i]*a[i];\n                const\
    \ F d=a[i]+a[i];\n                for(std::size_t j=i+1;j<a.size();++j)c[i+j]+=d*a[j];\n\
    \            }\n        }else{\n            for(std::size_t i=0;i<a.size();++i)\n\
    \                for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];\n     \
    \   }\n        trim(c);\n        return div(std::move(c),mod).second;\n    }\n\
    \    static Poly power(Poly a,std::uint32_t x,const Poly& mod) {\n        a=div(std::move(a),mod).second;\n\
    \        Poly b{1};\n        while(x){\n            if(x&1)b=multiply(b,a,mod);\n\
    \            x>>=1;\n            if(x)a=multiply(a,a,mod);\n        }\n      \
    \  return b;\n    }\n};\n} // namespace prime_polynomial_roots_detail\n\n// P\
    \ is a prime. Always returns exact roots; split search uses randomness.\ntemplate<std::uint32_t\
    \ P,class Random>\nstd::vector<std::uint32_t> prime_field_polynomial_roots(std::vector<ModInt<P>>\
    \ f,\n                                                        Random& rng) {\n\
    \    using F=ModInt<P>;\n    using Arithmetic=prime_polynomial_roots_detail::Arithmetic<P>;\n\
    \    using Poly=std::vector<F>;\n    Arithmetic::trim(f);\n    if(f.empty())throw\
    \ std::invalid_argument(\"all residues are roots of the zero polynomial\");\n\
    \    std::vector<std::uint32_t> ans;\n    if(f.size()==1)return ans;\n    if constexpr(P<=64)\
    \ {\n        for(std::uint32_t a=0;a<P;++a){\n            F v{0};\n          \
    \  for(auto i=f.size();i-- >0;)v=v*F{a}+f[i];\n            if(v==F{0})ans.push_back(a);\n\
    \        }\n        return ans;\n    }else{\n        const F unit=f.back().inv();\n\
    \        for(auto& c:f)c*=unit;\n        auto r=Arithmetic::power(Poly{0,1},P,f);\n\
    \        if(r.size()<2)r.resize(2);\n        r[1]-=F{1};\n        Arithmetic::trim(r);\n\
    \        std::vector<Poly> stack;\n        stack.push_back(Arithmetic::gcd(std::move(f),std::move(r)));\n\
    \        std::uniform_int_distribution<std::uint32_t> residue(0,P-1);\n      \
    \  while(!stack.empty()){\n            auto g=std::move(stack.back());\n     \
    \       stack.pop_back();\n            if(g.size()<=1)continue;\n            if(g.size()==2){ans.push_back((-g[0]).value());continue;}\n\
    \            while(true){\n                Poly a(g.size()-1);\n             \
    \   for(auto& v:a)v=F{residue(rng)};\n                auto h=Arithmetic::power(std::move(a),(P-1)/2,g);\n\
    \                if(h.empty())h.push_back(0);\n                h[0]-=F{1};\n \
    \               Arithmetic::trim(h);\n                auto part=Arithmetic::gcd(g,std::move(h));\n\
    \                if(part.size()<=1||part.size()==g.size())continue;\n        \
    \        auto rest=Arithmetic::div(std::move(g),part).first;\n               \
    \ stack.push_back(std::move(part));\n                stack.push_back(std::move(rest));\n\
    \                break;\n            }\n        }\n        std::sort(ans.begin(),ans.end());\n\
    \        return ans;\n    }\n}\n\n} // namespace eez::daily\n#line 7 \"tests/daily_exact_structure.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 10 \"tests/daily_exact_structure.cpp\"\
    \n#include <numeric>\n#line 13 \"tests/daily_exact_structure.cpp\"\n\nusing namespace\
    \ eez::daily;\ntemplate<class T> using Mat=std::vector<std::vector<T>>;\n\ntemplate<class\
    \ T>\nT brute_det(const Mat<T>& a) {\n    const auto n=a.size();\n    std::vector<std::size_t>\
    \ p(n);\n    std::iota(p.begin(),p.end(),0);\n    T ans=0;\n    do{\n        T\
    \ v=1;unsigned odd=0;\n        for(std::size_t i=0;i<n;++i){\n            v=v*a[i][p[i]];\n\
    \            for(std::size_t j=0;j<i;++j)odd^=p[j]>p[i];\n        }\n        if(odd)ans-=v;else\
    \ ans+=v;\n    }while(std::next_permutation(p.begin(),p.end()));\n    return ans;\n\
    }\nvoid tridiagonal(std::mt19937_64& rng) {\n    using F=ModInt<7>;\n    for(unsigned\
    \ t=0;t<2400;++t){\n        const auto n=rng()%8, z=n?n-1:0;\n        std::vector<F>\
    \ l(z),d(n),u(z);\n        Mat<F> a(n,std::vector<F>(n,0));\n        for(std::size_t\
    \ i=0;i<n;++i){\n            d[i]=a[i][i]=rng()%7;\n            if(i+1<n){l[i]=a[i+1][i]=rng()%7;u[i]=a[i][i+1]=rng()%7;}\n\
    \        }\n        const TridiagonalSystem<F> s(l,d,u,0,1,[](F v){return v.inv();});\n\
    \        const F det=brute_det(a);\n        assert(s.determinant()==det&&s.singular()==(det==F{0}));\n\
    \        for(int x=0;x<3;++x){\n            std::vector<F> b(n);\n           \
    \ for(auto& v:b)v=rng()%7;\n            auto y=s.solve(b);\n            assert(bool(y)==(det!=F{0}));\n\
    \            if(y)for(std::size_t i=0;i<n;++i){\n                F z0=d[i]*(*y)[i];\n\
    \                if(i)z0+=l[i-1]*(*y)[i-1];\n                if(i+1<n)z0+=u[i]*(*y)[i+1];\n\
    \                assert(z0==b[i]);\n            }\n        }\n    }\n    const\
    \ std::size_t n=200'000;\n    std::vector<F> l(n-1,1),u(n-1,1),d(n,0), b(n,1);\n\
    \    const auto f=TridiagonalSystem<F>(l,d,u,0,1,[](F c){return c.inv();});\n\
    \    assert(!f.singular()&&f.solve(b)->size()==n);\n}\nusing Big=std::int64_t;\n\
    Big magnitude(const Big& a){return a<0?Big(-a):a;}\nBig gcd(Big a,Big b){\n  \
    \  a=magnitude(a);b=magnitude(b);\n    while(b!=0){const Big r=a%b;a=b;b=r;}\n\
    \    return a;\n}\nMat<Big> multiply_matrix(const Mat<Big>& a,const Mat<Big>&\
    \ b,std::size_t n,std::size_t m,std::size_t p){\n    Mat<Big> c(n,std::vector<Big>(p));\n\
    \    for(std::size_t i=0;i<n;++i)\n        for(std::size_t j=0;j<m;++j)\n    \
    \        for(std::size_t k=0;k<p;++k)c[i][k]+=a[i][j]*b[j][k];\n    return c;\n\
    }\nvoid check_smith(const Mat<Big>& a,std::size_t n,std::size_t m) {\n    auto\
    \ s=smith_normal_form(a,m,true);\n    assert(s.diagonal==smith_normal_form(a,m).diagonal);\n\
    \    assert(magnitude(brute_det(*s.left))==1&&magnitude(brute_det(*s.right))==1);\n\
    \    auto b=multiply_matrix(multiply_matrix(*s.left,a,n,n,m),*s.right,n,m,m);\n\
    \    for(std::size_t i=0;i<n;++i)\n        for(std::size_t j=0;j<m;++j)\n    \
    \        assert(b[i][j]==(i==j?s.diagonal[i]:Big{0}));\n    Big prod=1;\n    for(unsigned\
    \ k=1;k<=std::min(n,m);++k){\n        assert(s.diagonal[k-1]>=0);\n        if(k>1){\n\
    \            if(s.diagonal[k-2]==0)assert(s.diagonal[k-1]==0);\n            else\
    \ assert(s.diagonal[k-1]%s.diagonal[k-2]==0);\n        }\n        prod*=s.diagonal[k-1];\n\
    \        Big want=0;\n        for(unsigned x=0;x<(1u<<n);++x)if(std::popcount(x)==int(k))\n\
    \            for(unsigned y=0;y<(1u<<m);++y)if(std::popcount(y)==int(k)){\n  \
    \              Mat<Big> sub;\n                for(std::size_t i=0;i<n;++i)if((x>>i)&1){\n\
    \                    auto& z=sub.emplace_back();\n                    for(std::size_t\
    \ j=0;j<m;++j)if((y>>j)&1)z.push_back(a[i][j]);\n                }\n         \
    \       want=gcd(want,brute_det(sub));\n            }\n        assert(prod==want);\n\
    \    }\n}\nvoid smith(std::mt19937_64& rng){\n    for(unsigned t=0;t<1200;++t){\n\
    \        const auto n=rng()%5,m=rng()%5;\n        Mat<Big> a(n,std::vector<Big>(m));\n\
    \        for(auto& row:a)for(auto& x:row)x=int(rng()%11)-5;\n        if(n&&m&&t%13==0)for(auto&\
    \ row:a)row=a[0];\n        check_smith(a,n,m);\n    }\n    const Big big=Big{1}<<12;\n\
    \    Mat<Big> a;\n    a.push_back({big,big+1,2*big});\n    a.push_back({-big,big-3,5*big});\n\
    \    check_smith(a,2,3);\n}\n\ntemplate<class F>\nstd::vector<F> conv(const std::vector<F>&\
    \ a,const std::vector<F>& b){\n    if(a.empty()||b.empty())return {};\n    std::vector<F>\
    \ c(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\n        for(std::size_t\
    \ j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];\n    while(!c.empty()&&c.back()==F{0})c.pop_back();\n\
    \    return c;\n}\nvoid samples(std::mt19937_64& rng) {\n    using F=ModInt<7>;\n\
    \    for(unsigned t=0;t<3000;++t){\n        const auto n=rng()%8,m=rng()%35;\n\
    \        std::vector<F> poly(n),y(n);\n        for(auto& v:poly)v=rng()%7;\n \
    \       const auto eval=[&](F x){\n            F p=0;\n            for(auto i=n;i--\
    \ >0;)p=p*x+poly[i];\n            return p;\n        };\n        for(std::size_t\
    \ i=0;i<n;++i)y[i]=eval(F{i});\n        const F c{rng()%7};\n        const auto\
    \ actual=consecutive_sample_shift<F>(y,c,m,0,1,conv<F>,[](F x){return x.inv();});\n\
    \        assert(actual.size()==m);\n        for(std::size_t i=0;i<m;++i)assert(actual[i]==eval(c+F{i}));\n\
    \    }\n}\nvoid divided(std::mt19937_64& rng) {\n    using F=ModInt<8>;\n    for(unsigned\
    \ t=0;t<450;++t){\n        const auto n=t%9;\n        std::vector<F> a(n,0);\n\
    \        for(auto& v:a)v=rng()%8;\n        if(n)a[0]=0;\n        const auto exp=divided_power_exp<F>(a,n,0,1);\n\
    \        for(std::size_t j=0;j<n;++j){\n            F want=0;\n            std::vector<unsigned>\
    \ sizes;\n            const auto walk=[&](auto self,unsigned i)->void{\n     \
    \           if(i==j){\n                    F w=1;\n                    for(auto\
    \ count:sizes)w*=a[count];\n                    want+=w;return;\n            \
    \    }\n                for(std::size_t k=0;k<sizes.size();++k){\n           \
    \         ++sizes[k];self(self,i+1);--sizes[k];\n                }\n         \
    \       sizes.push_back(1);self(self,i+1);sizes.pop_back();\n            };\n\
    \            walk(walk,0);\n            assert(exp[j]==want);\n        }\n   \
    \     if(n)a[0]=F{1+2*(rng()%4)};\n        auto b=divided_power_inverse<F>(a,n,0,1,[](F\
    \ x){return x.inv();});\n        auto prod=divided_power_product<F>(a,b,n,0,1);\n\
    \        for(std::size_t i=0;i<n;++i){\n            F got=0;\n            for(unsigned\
    \ mask=0;mask<(1u<<i);++mask){\n                const auto c=std::popcount(mask);\n\
    \                got+=a[c]*b[i-c];\n            }\n            assert(prod[i]==got&&got==F{int(i==0)});\n\
    \        }\n    }\n}\ntemplate<std::uint32_t p>\nvoid roots(std::mt19937_64& rng)\
    \ {\n    using F=ModInt<p>;\n    for(unsigned t=0;t<1200;++t){\n        std::vector<F>\
    \ f(1+rng()%25);\n        for(auto& v:f)v=rng()%p;\n        if(f.back()==F{0})f.back()=1;\n\
    \        std::vector<std::uint32_t> expect;\n        for(std::uint32_t x=0;x<p;++x){\n\
    \            F val=0;\n            for(auto j=f.size();j-- >0;)val=val*F{x}+f[j];\n\
    \            if(val==F{0})expect.push_back(x);\n        }\n        assert(prime_field_polynomial_roots<p>(f,rng)==expect);\n\
    \    }\n}\nint main(){\n    std::mt19937_64 rng(50061219);\n    tridiagonal(rng);smith(rng);samples(rng);divided(rng);roots<2>(rng);roots<7>(rng);roots<101>(rng);\n\
    \    constexpr std::uint32_t p=998244353;\n    using F=ModInt<p>;\n    std::vector<F>\
    \ f{1};\n    for(unsigned i=0;i<100;++i)f=conv(f,std::vector<F>{-F{i%31},1});\n\
    \    auto ans=prime_field_polynomial_roots<p>(f,rng);\n    assert(ans.size()==31);\n\
    \    for(unsigned i=0;i<ans.size();++i)assert(ans[i]==i);\n}\n"
  code: "#include \"../daily/linear-algebra/TridiagonalSystem.hpp\"\n#include \"../daily/linear-algebra/SmithNormalForm.hpp\"\
    \n#include \"../daily/fps/ConsecutiveSampleShift.hpp\"\n#include \"../daily/fps/DividedPowerSeries.hpp\"\
    \n#include \"../daily/fps/PrimeFieldPolynomialRoots.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <numeric>\n#include\
    \ <random>\n#include <vector>\n\nusing namespace eez::daily;\ntemplate<class T>\
    \ using Mat=std::vector<std::vector<T>>;\n\ntemplate<class T>\nT brute_det(const\
    \ Mat<T>& a) {\n    const auto n=a.size();\n    std::vector<std::size_t> p(n);\n\
    \    std::iota(p.begin(),p.end(),0);\n    T ans=0;\n    do{\n        T v=1;unsigned\
    \ odd=0;\n        for(std::size_t i=0;i<n;++i){\n            v=v*a[i][p[i]];\n\
    \            for(std::size_t j=0;j<i;++j)odd^=p[j]>p[i];\n        }\n        if(odd)ans-=v;else\
    \ ans+=v;\n    }while(std::next_permutation(p.begin(),p.end()));\n    return ans;\n\
    }\nvoid tridiagonal(std::mt19937_64& rng) {\n    using F=ModInt<7>;\n    for(unsigned\
    \ t=0;t<2400;++t){\n        const auto n=rng()%8, z=n?n-1:0;\n        std::vector<F>\
    \ l(z),d(n),u(z);\n        Mat<F> a(n,std::vector<F>(n,0));\n        for(std::size_t\
    \ i=0;i<n;++i){\n            d[i]=a[i][i]=rng()%7;\n            if(i+1<n){l[i]=a[i+1][i]=rng()%7;u[i]=a[i][i+1]=rng()%7;}\n\
    \        }\n        const TridiagonalSystem<F> s(l,d,u,0,1,[](F v){return v.inv();});\n\
    \        const F det=brute_det(a);\n        assert(s.determinant()==det&&s.singular()==(det==F{0}));\n\
    \        for(int x=0;x<3;++x){\n            std::vector<F> b(n);\n           \
    \ for(auto& v:b)v=rng()%7;\n            auto y=s.solve(b);\n            assert(bool(y)==(det!=F{0}));\n\
    \            if(y)for(std::size_t i=0;i<n;++i){\n                F z0=d[i]*(*y)[i];\n\
    \                if(i)z0+=l[i-1]*(*y)[i-1];\n                if(i+1<n)z0+=u[i]*(*y)[i+1];\n\
    \                assert(z0==b[i]);\n            }\n        }\n    }\n    const\
    \ std::size_t n=200'000;\n    std::vector<F> l(n-1,1),u(n-1,1),d(n,0), b(n,1);\n\
    \    const auto f=TridiagonalSystem<F>(l,d,u,0,1,[](F c){return c.inv();});\n\
    \    assert(!f.singular()&&f.solve(b)->size()==n);\n}\nusing Big=std::int64_t;\n\
    Big magnitude(const Big& a){return a<0?Big(-a):a;}\nBig gcd(Big a,Big b){\n  \
    \  a=magnitude(a);b=magnitude(b);\n    while(b!=0){const Big r=a%b;a=b;b=r;}\n\
    \    return a;\n}\nMat<Big> multiply_matrix(const Mat<Big>& a,const Mat<Big>&\
    \ b,std::size_t n,std::size_t m,std::size_t p){\n    Mat<Big> c(n,std::vector<Big>(p));\n\
    \    for(std::size_t i=0;i<n;++i)\n        for(std::size_t j=0;j<m;++j)\n    \
    \        for(std::size_t k=0;k<p;++k)c[i][k]+=a[i][j]*b[j][k];\n    return c;\n\
    }\nvoid check_smith(const Mat<Big>& a,std::size_t n,std::size_t m) {\n    auto\
    \ s=smith_normal_form(a,m,true);\n    assert(s.diagonal==smith_normal_form(a,m).diagonal);\n\
    \    assert(magnitude(brute_det(*s.left))==1&&magnitude(brute_det(*s.right))==1);\n\
    \    auto b=multiply_matrix(multiply_matrix(*s.left,a,n,n,m),*s.right,n,m,m);\n\
    \    for(std::size_t i=0;i<n;++i)\n        for(std::size_t j=0;j<m;++j)\n    \
    \        assert(b[i][j]==(i==j?s.diagonal[i]:Big{0}));\n    Big prod=1;\n    for(unsigned\
    \ k=1;k<=std::min(n,m);++k){\n        assert(s.diagonal[k-1]>=0);\n        if(k>1){\n\
    \            if(s.diagonal[k-2]==0)assert(s.diagonal[k-1]==0);\n            else\
    \ assert(s.diagonal[k-1]%s.diagonal[k-2]==0);\n        }\n        prod*=s.diagonal[k-1];\n\
    \        Big want=0;\n        for(unsigned x=0;x<(1u<<n);++x)if(std::popcount(x)==int(k))\n\
    \            for(unsigned y=0;y<(1u<<m);++y)if(std::popcount(y)==int(k)){\n  \
    \              Mat<Big> sub;\n                for(std::size_t i=0;i<n;++i)if((x>>i)&1){\n\
    \                    auto& z=sub.emplace_back();\n                    for(std::size_t\
    \ j=0;j<m;++j)if((y>>j)&1)z.push_back(a[i][j]);\n                }\n         \
    \       want=gcd(want,brute_det(sub));\n            }\n        assert(prod==want);\n\
    \    }\n}\nvoid smith(std::mt19937_64& rng){\n    for(unsigned t=0;t<1200;++t){\n\
    \        const auto n=rng()%5,m=rng()%5;\n        Mat<Big> a(n,std::vector<Big>(m));\n\
    \        for(auto& row:a)for(auto& x:row)x=int(rng()%11)-5;\n        if(n&&m&&t%13==0)for(auto&\
    \ row:a)row=a[0];\n        check_smith(a,n,m);\n    }\n    const Big big=Big{1}<<12;\n\
    \    Mat<Big> a;\n    a.push_back({big,big+1,2*big});\n    a.push_back({-big,big-3,5*big});\n\
    \    check_smith(a,2,3);\n}\n\ntemplate<class F>\nstd::vector<F> conv(const std::vector<F>&\
    \ a,const std::vector<F>& b){\n    if(a.empty()||b.empty())return {};\n    std::vector<F>\
    \ c(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\n        for(std::size_t\
    \ j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];\n    while(!c.empty()&&c.back()==F{0})c.pop_back();\n\
    \    return c;\n}\nvoid samples(std::mt19937_64& rng) {\n    using F=ModInt<7>;\n\
    \    for(unsigned t=0;t<3000;++t){\n        const auto n=rng()%8,m=rng()%35;\n\
    \        std::vector<F> poly(n),y(n);\n        for(auto& v:poly)v=rng()%7;\n \
    \       const auto eval=[&](F x){\n            F p=0;\n            for(auto i=n;i--\
    \ >0;)p=p*x+poly[i];\n            return p;\n        };\n        for(std::size_t\
    \ i=0;i<n;++i)y[i]=eval(F{i});\n        const F c{rng()%7};\n        const auto\
    \ actual=consecutive_sample_shift<F>(y,c,m,0,1,conv<F>,[](F x){return x.inv();});\n\
    \        assert(actual.size()==m);\n        for(std::size_t i=0;i<m;++i)assert(actual[i]==eval(c+F{i}));\n\
    \    }\n}\nvoid divided(std::mt19937_64& rng) {\n    using F=ModInt<8>;\n    for(unsigned\
    \ t=0;t<450;++t){\n        const auto n=t%9;\n        std::vector<F> a(n,0);\n\
    \        for(auto& v:a)v=rng()%8;\n        if(n)a[0]=0;\n        const auto exp=divided_power_exp<F>(a,n,0,1);\n\
    \        for(std::size_t j=0;j<n;++j){\n            F want=0;\n            std::vector<unsigned>\
    \ sizes;\n            const auto walk=[&](auto self,unsigned i)->void{\n     \
    \           if(i==j){\n                    F w=1;\n                    for(auto\
    \ count:sizes)w*=a[count];\n                    want+=w;return;\n            \
    \    }\n                for(std::size_t k=0;k<sizes.size();++k){\n           \
    \         ++sizes[k];self(self,i+1);--sizes[k];\n                }\n         \
    \       sizes.push_back(1);self(self,i+1);sizes.pop_back();\n            };\n\
    \            walk(walk,0);\n            assert(exp[j]==want);\n        }\n   \
    \     if(n)a[0]=F{1+2*(rng()%4)};\n        auto b=divided_power_inverse<F>(a,n,0,1,[](F\
    \ x){return x.inv();});\n        auto prod=divided_power_product<F>(a,b,n,0,1);\n\
    \        for(std::size_t i=0;i<n;++i){\n            F got=0;\n            for(unsigned\
    \ mask=0;mask<(1u<<i);++mask){\n                const auto c=std::popcount(mask);\n\
    \                got+=a[c]*b[i-c];\n            }\n            assert(prod[i]==got&&got==F{int(i==0)});\n\
    \        }\n    }\n}\ntemplate<std::uint32_t p>\nvoid roots(std::mt19937_64& rng)\
    \ {\n    using F=ModInt<p>;\n    for(unsigned t=0;t<1200;++t){\n        std::vector<F>\
    \ f(1+rng()%25);\n        for(auto& v:f)v=rng()%p;\n        if(f.back()==F{0})f.back()=1;\n\
    \        std::vector<std::uint32_t> expect;\n        for(std::uint32_t x=0;x<p;++x){\n\
    \            F val=0;\n            for(auto j=f.size();j-- >0;)val=val*F{x}+f[j];\n\
    \            if(val==F{0})expect.push_back(x);\n        }\n        assert(prime_field_polynomial_roots<p>(f,rng)==expect);\n\
    \    }\n}\nint main(){\n    std::mt19937_64 rng(50061219);\n    tridiagonal(rng);smith(rng);samples(rng);divided(rng);roots<2>(rng);roots<7>(rng);roots<101>(rng);\n\
    \    constexpr std::uint32_t p=998244353;\n    using F=ModInt<p>;\n    std::vector<F>\
    \ f{1};\n    for(unsigned i=0;i<100;++i)f=conv(f,std::vector<F>{-F{i%31},1});\n\
    \    auto ans=prime_field_polynomial_roots<p>(f,rng);\n    assert(ans.size()==31);\n\
    \    for(unsigned i=0;i<ans.size();++i)assert(ans[i]==i);\n}\n"
  dependsOn:
  - daily/linear-algebra/TridiagonalSystem.hpp
  - daily/linear-algebra/SmithNormalForm.hpp
  - daily/fps/ConsecutiveSampleShift.hpp
  - daily/fps/DividedPowerSeries.hpp
  - daily/fps/PrimeFieldPolynomialRoots.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_exact_structure.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_structure.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_structure.cpp
- /library/tests/daily_exact_structure.cpp.html
title: tests/daily_exact_structure.cpp
---
