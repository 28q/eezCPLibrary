---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/MatrixKrylov.hpp
    title: "\u7DDA\u5F62\u5199\u50CF\u306EKrylov\u5217\u3068\u30D9\u30AF\u30C8\u30EB\
      \u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/GaussianBinomial.hpp
    title: "\u30AC\u30A6\u30B9\u4E8C\u9805\u4FC2\u6570"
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
  bundledCode: "#line 2 \"daily/math/GaussianBinomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstd::vector<T> gaussian_binomial_row(std::size_t n,std::size_t max_k,const\
    \ T& q,\n                                     const T& zero,const T& one) {\n\
    \    if(n==std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    q-binomial row too large\");\n    const auto k=std::min(n,max_k);\n    std::vector<T>\
    \ row(k+1,zero), powers(k+1,one);\n    for(std::size_t i=1;i<=k;++i)powers[i]=powers[i-1]*q;\n\
    \    row[0]=one;\n    for(std::size_t i=1;i<=n;++i)\n        for(auto j=std::min(k,i);j>0;--j)row[j]=row[j-1]+powers[j]*row[j];\n\
    \    return row;\n}\n\nclass GaussianBinomialPrime {\n    using U=std::uint32_t;\n\
    \    using W=std::uint64_t;\n    U p_,q_;\n    std::size_t limit_,order_=0;\n\
    \    std::vector<U> f_,fi_,ordinary_,ordinary_inverse_;\n    U mul(U a,U b) const\
    \ { return W(a)*b%p_; }\n    U unit_term(U r) const { return r > 1 ? U(W(p_)+1-r)\
    \ : U(1-r); }\n    U pow(U x,U k) const {\n        U r=1;\n        for(;k;k>>=1,x=mul(x,x))if(k&1)r=mul(r,x);\n\
    \        return r;\n    }\n    static bool prime(U x) {\n        if(x<2)return\
    \ false;\n        for(U d=2;d<=x/d;++d)if(x%d==0)return false;\n        return\
    \ true;\n    }\n    U ordinary(std::size_t n,std::size_t k) const {\n        U\
    \ result=1;\n        while(k) {\n            const auto a=n%p_,b=k%p_;\n     \
    \       if(b>a)return 0;\n            result=mul(result,mul(ordinary_[a],mul(ordinary_inverse_[b],ordinary_inverse_[a-b])));\n\
    \            n/=p_;k/=p_;\n        }\n        return result;\n    }\npublic:\n\
    \    GaussianBinomialPrime(U prime_modulus,U q,std::size_t limit)\n        :p_(prime_modulus),q_(0),limit_(limit)\
    \ {\n        if(!prime(p_))throw std::invalid_argument(\"q-binomial requires a\
    \ prime modulus\");\n        if(limit_>=std::vector<U>().max_size())throw std::length_error(\"\
    q-binomial table too large\");\n        q_=q%p_;\n        if(q_==0)return;\n \
    \       if(q_==1)order_=1;\n        else {\n            f_.push_back(1);\n   \
    \         U last=1;\n            for(std::size_t i=1;i<=limit_;++i) {\n      \
    \          const U v=mul(last,q_);\n                if(v==1){order_=i;break;}\n\
    \                f_.push_back(mul(f_.back(),unit_term(v)));\n                last=v;\n\
    \            }\n            fi_.resize(f_.size());\n            fi_.back()=pow(f_.back(),p_-2);\n\
    \            const U iq=pow(q_,p_-2);\n            for(std::size_t i=f_.size()-1;i>0;--i,last=mul(last,iq))\n\
    \                fi_[i-1]=mul(fi_[i],unit_term(last));\n        }\n        if(order_){\n\
    \            const auto top=std::min(limit_/order_,std::size_t(p_-1));\n     \
    \       ordinary_.resize(top+1,1);ordinary_inverse_.resize(top+1,1);\n       \
    \     for(std::size_t i=1;i<=top;++i)ordinary_[i]=mul(ordinary_[i-1],U(i));\n\
    \            ordinary_inverse_[top]=pow(ordinary_[top],p_-2);\n            for(std::size_t\
    \ i=top;i>0;--i)ordinary_inverse_[i-1]=mul(ordinary_inverse_[i],U(i));\n     \
    \   }\n    }\n    U choose(std::size_t n,std::size_t k) const {\n        if(n>limit_)throw\
    \ std::out_of_range(\"q-binomial exceeds table length\");\n        if(k>n)return\
    \ 0;\n        if(q_==0)return 1;\n        if(q_==1)return ordinary(n,k);\n   \
    \     U upper=1;\n        if(order_){\n            upper=ordinary(n/order_,k/order_);\n\
    \            n%=order_;k%=order_;\n            if(k>n)return 0;\n        }\n \
    \       return mul(upper,mul(f_[n],mul(fi_[k],fi_[n-k])));\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/linear-algebra/MatrixKrylov.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html\n\
    #line 6 \"daily/linear-algebra/MatrixKrylov.hpp\"\n#include <span>\n#line 8 \"\
    daily/linear-algebra/MatrixKrylov.hpp\"\n#include <utility>\n#line 10 \"daily/linear-algebra/MatrixKrylov.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nclass MatrixKrylov {\n    T zero_,one_;\n\
    \    std::size_t dimension_;\n    std::vector<std::vector<T>> terms_;\n    std::vector<T>\
    \ recurrence_;\n\n    std::vector<T> reduce_product(const std::vector<T>& a,const\
    \ std::vector<T>& b) const {\n        const auto d=a.size();\n        std::vector<T>\
    \ c(d+d-1,zero_);\n        for(std::size_t i=0;i<d;++i)\n            for(std::size_t\
    \ j=0;j<d;++j)c[i+j]=c[i+j]+a[i]*b[j];\n        for(std::size_t i=c.size();i--\
    \ >d;) {\n            const T x=c[i];\n            for(std::size_t j=0;j<d;++j)c[i-d+j]=c[i-d+j]+x*recurrence_[j];\n\
    \        }\n        return std::vector<T>(c.begin(),c.begin()+d);\n    }\npublic:\n\
    \    template<class Apply,class Inverse>\n    MatrixKrylov(std::span<const T>\
    \ start,const T& zero,const T& one,Apply apply,Inverse inv)\n        :zero_(zero),one_(one),dimension_(start.size())\
    \ {\n        const auto n=dimension_;\n        if(n>std::numeric_limits<std::size_t>::max()/2)\n\
    \            throw std::length_error(\"Krylov dimension too large\");\n      \
    \  std::vector<std::vector<T>> basis(n),proof(n);\n        std::vector<T> current(start.begin(),start.end());\n\
    \        for(std::size_t k=0;k<=n;++k){\n            auto r=current;\n       \
    \     std::vector<T> c(k+1,zero_);\n            c[k]=one_;\n            for(std::size_t\
    \ j=0;j<n;++j)\n                if(!basis[j].empty()&&!(r[j]==zero_)) {\n    \
    \                const T t=r[j];\n                    for(std::size_t i=j;i<n;++i)r[i]=r[i]-t*basis[j][i];\n\
    \                    for(std::size_t i=0;i<proof[j].size();++i)c[i]=c[i]-t*proof[j][i];\n\
    \                }\n            std::size_t j=0;\n            while(j<n&&r[j]==zero_)++j;\n\
    \            if(j==n) {\n                for(std::size_t i=0;i<k;++i)recurrence_.push_back(zero_-c[i]);\n\
    \                return;\n            }\n            const T scale=inv(r[j]);\n\
    \            for(std::size_t i=j;i<n;++i)r[i]=r[i]*scale;\n            for(auto&\
    \ t:c)t=t*scale;\n            basis[j]=std::move(r);\n            proof[j]=std::move(c);\n\
    \            terms_.push_back(std::move(current));\n            current=apply(std::span<const\
    \ T>(terms_.back()));\n            if(current.size()!=n)throw std::invalid_argument(\"\
    Krylov map dimension\");\n        }\n        throw std::invalid_argument(\"Krylov\
    \ requires a linear map over an exact field\");\n    }\n    const std::vector<T>&\
    \ recurrence() const { return recurrence_; }\n    std::vector<T> power(std::uint64_t\
    \ k) const {\n        const auto d=terms_.size();\n        if(!d)return std::vector<T>(dimension_,zero_);\n\
    \        if(k<d)return terms_[k];\n        std::vector<T> p(d,zero_),q(d,zero_);\n\
    \        p[0]=one_;\n        if(d==1)q[0]=recurrence_[0];else q[1]=one_;\n   \
    \     while(k){\n            if(k&1)p=reduce_product(p,q);\n            k>>=1;\n\
    \            if(k)q=reduce_product(q,q);\n        }\n        std::vector<T> result(dimension_,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<dimension_;++j)result[j]=result[j]+p[i]*terms_[i][j];\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 5 \"tests/daily_q_binomial_and_krylov.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 9 \"tests/daily_q_binomial_and_krylov.cpp\"\
    \n#include <random>\n#line 11 \"tests/daily_q_binomial_and_krylov.cpp\"\n\nusing\
    \ namespace eez::daily;\n\nvoid q_binomial(){\n    for(unsigned p:{2u,3u,5u,7u,11u,17u,31u,37u,97u,251u,998244353u,4294967291u})\
    \ {\n        for(unsigned q0=0;q0<std::min(21u,p);++q0)\n            for(unsigned\
    \ q:{q0,p-1}) {\n                GaussianBinomialPrime g(p,q,90);\n          \
    \      std::vector<unsigned> powers(91,1),prev(91),cur(91);\n                for(unsigned\
    \ i=1;i<=90;++i)powers[i]=std::uint64_t(powers[i-1])*q%p;\n                prev[0]=1;\n\
    \                assert(g.choose(0,0)==1&&g.choose(0,1)==0);\n               \
    \ for(unsigned n=1;n<=90;++n){\n                    cur[0]=1;\n              \
    \      for(unsigned k=1;k<=n;++k)\n                        cur[k]=(std::uint64_t(prev[k])+std::uint64_t(powers[n-k])*prev[k-1])%p;\n\
    \                    for(unsigned k=0;k<=n;++k)assert(g.choose(n,k)==cur[k]);\n\
    \                    prev.swap(cur);\n                }\n            }\n    }\n\
    \    using M=ModInt<12>;\n    for(unsigned n=0;n<=12;++n)\n        for(unsigned\
    \ q=0;q<12;++q){\n            auto row=gaussian_binomial_row(n,n,M{q},M{0},M{1});\n\
    \            std::vector<M> enum_row(n+1,0);\n            for(unsigned mask=0;mask<(1u<<n);++mask){\n\
    \                unsigned seen=0,inversions=0;\n                for(unsigned i=0;i<n;++i)\n\
    \                    if((mask>>i)&1)++seen;else inversions+=seen;\n          \
    \      enum_row[seen]+=M{q}.pow(inversions);\n            }\n            assert(row==enum_row);\n\
    \        }\n}\n\nusing F=ModInt<7>;\ntemplate<class T>\nstd::vector<T> mat_mul(unsigned\
    \ n,const std::vector<T>& a,const std::vector<T>& b){\n    std::vector<T> c(n*n,0);\n\
    \    for(unsigned i=0;i<n;++i)\n        for(unsigned j=0;j<n;++j)\n          \
    \  for(unsigned k=0;k<n;++k)c[i*n+j]+=a[i*n+k]*b[k*n+j];\n    return c;\n}\nunsigned\
    \ rank(unsigned n,std::vector<std::vector<F>> a){\n    unsigned r=0;\n    for(unsigned\
    \ j=0;j<n;++j){\n        auto i=r;\n        while(i<a.size()&&a[i][j]==F{0})++i;\n\
    \        if(i==a.size())continue;\n        a[i].swap(a[r]);\n        const F u=a[r][j].inv();\n\
    \        for(unsigned k=r+1;k<a.size();++k){\n            F t=a[k][j]*u;\n   \
    \         for(unsigned l=j;l<n;++l)a[k][l]-=t*a[r][l];\n        }\n        ++r;\n\
    \    }\n    return r;\n}\nvoid krylov(std::mt19937_64& rng) {\n    for(unsigned\
    \ t=0;t<2100;++t){\n        const unsigned n=rng()%9;\n        std::vector<F>\
    \ a(n*n),start(n);\n        for(auto& x:a)x=rng()%7;\n        for(auto& x:start)x=t%10\
    \ ? rng()%7 : 0;\n        auto matvec=[&](const std::vector<F>& a0,std::span<const\
    \ F> v){\n            std::vector<F> w(n,0);\n            for(unsigned i=0;i<n;++i)for(unsigned\
    \ j=0;j<n;++j)w[i]+=a0[i*n+j]*v[j];\n            return w;\n        };\n     \
    \   auto apply=[&](std::span<const F> v){return matvec(a,v);};\n        MatrixKrylov<F>\
    \ m(start,0,1,apply,[](F v){return v.inv();});\n        const auto d=m.recurrence().size();\n\
    \        std::vector<std::vector<F>> powers;\n        auto v=start;\n        for(std::size_t\
    \ k=0;k<d;++k){powers.push_back(v);v=apply(v);}\n        assert(rank(n,powers)==d);\n\
    \        std::vector<F> combination(n,0);\n        for(std::size_t k=0;k<d;++k)for(unsigned\
    \ j=0;j<n;++j)\n            combination[j]+=powers[k][j]*m.recurrence()[k];\n\
    \        assert(combination==v);\n        v=start;\n        for(unsigned k=0;k<25;++k){assert(v==m.power(k));v=apply(v);}\n\
    \        std::uint64_t k=t%3 ? rng() : std::numeric_limits<std::uint64_t>::max();\n\
    \        v=start;auto base=a;\n        for(auto j=k;j;j>>=1){\n            if(j&1)v=matvec(base,v);\n\
    \            base=mat_mul(n,base,base);\n        }\n        assert(v==m.power(k));\n\
    \    }\n}\nint main(){\n    q_binomial();\n    std::mt19937_64 rng(20261219);krylov(rng);\n\
    }\n"
  code: "#include \"../daily/math/GaussianBinomial.hpp\"\n#include \"../daily/linear-algebra/MatrixKrylov.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <bit>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <vector>\n\nusing namespace eez::daily;\n\nvoid q_binomial(){\n    for(unsigned\
    \ p:{2u,3u,5u,7u,11u,17u,31u,37u,97u,251u,998244353u,4294967291u}) {\n       \
    \ for(unsigned q0=0;q0<std::min(21u,p);++q0)\n            for(unsigned q:{q0,p-1})\
    \ {\n                GaussianBinomialPrime g(p,q,90);\n                std::vector<unsigned>\
    \ powers(91,1),prev(91),cur(91);\n                for(unsigned i=1;i<=90;++i)powers[i]=std::uint64_t(powers[i-1])*q%p;\n\
    \                prev[0]=1;\n                assert(g.choose(0,0)==1&&g.choose(0,1)==0);\n\
    \                for(unsigned n=1;n<=90;++n){\n                    cur[0]=1;\n\
    \                    for(unsigned k=1;k<=n;++k)\n                        cur[k]=(std::uint64_t(prev[k])+std::uint64_t(powers[n-k])*prev[k-1])%p;\n\
    \                    for(unsigned k=0;k<=n;++k)assert(g.choose(n,k)==cur[k]);\n\
    \                    prev.swap(cur);\n                }\n            }\n    }\n\
    \    using M=ModInt<12>;\n    for(unsigned n=0;n<=12;++n)\n        for(unsigned\
    \ q=0;q<12;++q){\n            auto row=gaussian_binomial_row(n,n,M{q},M{0},M{1});\n\
    \            std::vector<M> enum_row(n+1,0);\n            for(unsigned mask=0;mask<(1u<<n);++mask){\n\
    \                unsigned seen=0,inversions=0;\n                for(unsigned i=0;i<n;++i)\n\
    \                    if((mask>>i)&1)++seen;else inversions+=seen;\n          \
    \      enum_row[seen]+=M{q}.pow(inversions);\n            }\n            assert(row==enum_row);\n\
    \        }\n}\n\nusing F=ModInt<7>;\ntemplate<class T>\nstd::vector<T> mat_mul(unsigned\
    \ n,const std::vector<T>& a,const std::vector<T>& b){\n    std::vector<T> c(n*n,0);\n\
    \    for(unsigned i=0;i<n;++i)\n        for(unsigned j=0;j<n;++j)\n          \
    \  for(unsigned k=0;k<n;++k)c[i*n+j]+=a[i*n+k]*b[k*n+j];\n    return c;\n}\nunsigned\
    \ rank(unsigned n,std::vector<std::vector<F>> a){\n    unsigned r=0;\n    for(unsigned\
    \ j=0;j<n;++j){\n        auto i=r;\n        while(i<a.size()&&a[i][j]==F{0})++i;\n\
    \        if(i==a.size())continue;\n        a[i].swap(a[r]);\n        const F u=a[r][j].inv();\n\
    \        for(unsigned k=r+1;k<a.size();++k){\n            F t=a[k][j]*u;\n   \
    \         for(unsigned l=j;l<n;++l)a[k][l]-=t*a[r][l];\n        }\n        ++r;\n\
    \    }\n    return r;\n}\nvoid krylov(std::mt19937_64& rng) {\n    for(unsigned\
    \ t=0;t<2100;++t){\n        const unsigned n=rng()%9;\n        std::vector<F>\
    \ a(n*n),start(n);\n        for(auto& x:a)x=rng()%7;\n        for(auto& x:start)x=t%10\
    \ ? rng()%7 : 0;\n        auto matvec=[&](const std::vector<F>& a0,std::span<const\
    \ F> v){\n            std::vector<F> w(n,0);\n            for(unsigned i=0;i<n;++i)for(unsigned\
    \ j=0;j<n;++j)w[i]+=a0[i*n+j]*v[j];\n            return w;\n        };\n     \
    \   auto apply=[&](std::span<const F> v){return matvec(a,v);};\n        MatrixKrylov<F>\
    \ m(start,0,1,apply,[](F v){return v.inv();});\n        const auto d=m.recurrence().size();\n\
    \        std::vector<std::vector<F>> powers;\n        auto v=start;\n        for(std::size_t\
    \ k=0;k<d;++k){powers.push_back(v);v=apply(v);}\n        assert(rank(n,powers)==d);\n\
    \        std::vector<F> combination(n,0);\n        for(std::size_t k=0;k<d;++k)for(unsigned\
    \ j=0;j<n;++j)\n            combination[j]+=powers[k][j]*m.recurrence()[k];\n\
    \        assert(combination==v);\n        v=start;\n        for(unsigned k=0;k<25;++k){assert(v==m.power(k));v=apply(v);}\n\
    \        std::uint64_t k=t%3 ? rng() : std::numeric_limits<std::uint64_t>::max();\n\
    \        v=start;auto base=a;\n        for(auto j=k;j;j>>=1){\n            if(j&1)v=matvec(base,v);\n\
    \            base=mat_mul(n,base,base);\n        }\n        assert(v==m.power(k));\n\
    \    }\n}\nint main(){\n    q_binomial();\n    std::mt19937_64 rng(20261219);krylov(rng);\n\
    }\n"
  dependsOn:
  - daily/math/GaussianBinomial.hpp
  - daily/linear-algebra/MatrixKrylov.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_q_binomial_and_krylov.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_q_binomial_and_krylov.cpp
layout: document
redirect_from:
- /library/tests/daily_q_binomial_and_krylov.cpp
- /library/tests/daily_q_binomial_and_krylov.cpp.html
title: tests/daily_q_binomial_and_krylov.cpp
---
