---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BernsteinPolynomial.hpp
    title: "Bernstein \u57FA\u5E95\u306E\u591A\u9805\u5F0F\u30FB\u90E8\u5206\u533A\
      \u9593\u5206\u5272"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/IntegerAliasSampler.hpp
    title: "\u6574\u6570\u91CD\u307F\u306B\u6BD4\u4F8B\u3057\u305F\u96E2\u6563\u30B5\
      \u30F3\u30D7\u30EA\u30F3\u30B0"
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
  bundledCode: "#line 2 \"daily/math/IntegerAliasSampler.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerAliasSampler.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IntegerAliasSampler {\n    using U=std::uint64_t;\n\
    \    struct Mass { std::size_t units; U rest; }; // units * total_ + rest\n  \
    \  struct Bucket { U cut; std::size_t fallback; };\n    U total_=0;\n    std::vector<Bucket>\
    \ buckets_;\n\n    Mass add(Mass a,Mass b) const noexcept {\n        a.units+=b.units;\n\
    \        if (a.rest>=total_-b.rest) {\n            a.rest-=total_-b.rest;\n  \
    \          ++a.units;\n        } else a.rest+=b.rest;\n        return a;\n   \
    \ }\n\n    Mass scale(U weight,std::size_t n) const noexcept {\n        // Use\
    \ ordinary division whenever the scaled numerator fits.\n        if (std::in_range<U>(n)\
    \ &&\n            (weight==0 || static_cast<U>(n)<=std::numeric_limits<U>::max()/weight))\
    \ {\n            const U p=weight*static_cast<U>(n);\n            return {static_cast<std::size_t>(p/total_),p%total_};\n\
    \        }\n        Mass ans{0,0},x{weight==total_?1U:0U,weight==total_?U{0}:weight};\n\
    \        for (;n;n>>=1) {\n            if (n&1) ans=add(ans,x);\n            if\
    \ (n>1) x=add(x,x);\n        }\n        return ans;\n    }\n\npublic:\n    explicit\
    \ IntegerAliasSampler(std::span<const U> weights) {\n        for (const U w:weights)\
    \ {\n            if (w>std::numeric_limits<U>::max()-total_)\n               \
    \ throw std::overflow_error(\"alias total weight\");\n            total_+=w;\n\
    \        }\n        if (!total_) throw std::invalid_argument(\"alias total weight\
    \ is zero\");\n        const auto n=weights.size();\n        buckets_.resize(n);\n\
    \        std::vector<Mass> masses;\n        masses.reserve(n);\n        std::vector<std::size_t>\
    \ small,large;\n        small.reserve(n);\n        large.reserve(n);\n       \
    \ for (std::size_t i=0;i<n;++i) {\n            auto m=scale(weights[i],n);\n \
    \           masses.push_back(m);\n            (m.units?large:small).push_back(i);\n\
    \        }\n        while (!small.empty()&&!large.empty()) {\n            const\
    \ auto s=small.back(),l=large.back();\n            small.pop_back();\n       \
    \     large.pop_back();\n            buckets_[s]={masses[s].rest,l};\n       \
    \     const auto need=total_-masses[s].rest;\n            auto& m=masses[l];\n\
    \            if (m.rest>=need) m.rest-=need;\n            else { --m.units;m.rest=total_-(need-m.rest);\
    \ }\n            (m.units?large:small).push_back(l);\n        }\n        // Conservation\
    \ of integer mass implies every remaining bucket is exactly full.\n        for\
    \ (const auto l:large) buckets_[l]={total_,l};\n    }\n\n    std::size_t size()\
    \ const noexcept { return buckets_.size(); }\n    U total_weight() const noexcept\
    \ { return total_; }\n\n    // A uniform independent column and ticket yield the\
    \ exact integer-weight distribution.\n    std::size_t pick(std::size_t column,U\
    \ ticket) const {\n        if (column>=size()||ticket>=total_) throw std::out_of_range(\"\
    alias column or ticket\");\n        const auto& b=buckets_[column];\n        return\
    \ ticket<b.cut?column:b.fallback;\n    }\n\n    template<class URBG>\n    std::size_t\
    \ sample(URBG& engine) const {\n        const auto column=std::uniform_int_distribution<std::size_t>(0,size()-1)(engine);\n\
    \        const auto ticket=std::uniform_int_distribution<U>(0,total_-1)(engine);\n\
    \        return pick(column,ticket);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/math/BernsteinPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BernsteinPolynomial.hpp.html\n\
    #include <algorithm>\n#line 9 \"daily/math/BernsteinPolynomial.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class Field>\nclass BernsteinPolynomial {\n    std::vector<Field>\
    \ b_;\n    using Poly=BernsteinPolynomial;\n\n    static void blend(std::vector<Field>&\
    \ row,std::size_t width,const Field& t) {\n        const Field s=Field{1}-t;\n\
    \        for (std::size_t i=0;i+1<width;++i) row[i]=s*row[i]+t*row[i+1];\n   \
    \ }\n\npublic:\n    explicit BernsteinPolynomial(std::vector<Field> b):b_(std::move(b))\
    \ {\n        if (b_.empty()) throw std::invalid_argument(\"Bernstein needs at\
    \ least one coefficient\");\n    }\n\n    // The basis degree n is the number\
    \ of supplied coefficients minus one.\n    static Poly from_power(std::span<const\
    \ Field> power) {\n        if (power.empty()) throw std::invalid_argument(\"Bernstein\
    \ needs at least one coefficient\");\n        const auto n=power.size()-1;\n \
    \       std::vector<Field> b(power.size()),inv(n+1);\n        for (std::size_t\
    \ j=1;j<=n;++j) inv[j]=Field{1}/Field(j);\n        for (std::size_t k=0;k<=n;++k)\
    \ {\n            Field ratio{1};\n            b[k]=power[0];\n            for\
    \ (std::size_t j=0;j<k;++j) {\n                ratio=ratio*Field(k-j)*inv[n-j];\n\
    \                b[k]=b[k]+ratio*power[j+1];\n            }\n        }\n     \
    \   return Poly(std::move(b));\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return b_; }\n\n    std::vector<Field> to_power() const {\n     \
    \   auto row=b_;\n        const auto n=b_.size()-1;\n        std::vector<Field>\
    \ power(b_.size());\n        Field binom{1};\n        for (std::size_t j=0;j<=n;++j)\
    \ {\n            power[j]=binom*row[0];\n            for (std::size_t i=0;i<n-j;++i)\
    \ row[i]=row[i+1]-row[i];\n            if (j<n) binom=binom*Field(n-j)/Field(j+1);\n\
    \        }\n        return power;\n    }\n\n    Field evaluate(const Field& t)\
    \ const {\n        auto row=b_;\n        for (std::size_t width=row.size();width>1;--width)\
    \ blend(row,width,t);\n        return row.front();\n    }\n\n    // Return p(t*u)\
    \ and p(t+(1-t)*u), each in the original basis degree.\n    std::pair<Poly,Poly>\
    \ split(const Field& t) const {\n        auto row=b_;\n        std::vector<Field>\
    \ l(b_.size()),r(b_.size());\n        for (std::size_t width=row.size();width>0;--width)\
    \ {\n            l[row.size()-width]=row.front();\n            r[width-1]=row[width-1];\n\
    \            blend(row,width,t);\n        }\n        return {Poly(std::move(l)),Poly(std::move(r))};\n\
    \    }\n\n    Poly derivative() const {\n        const auto n=b_.size()-1;\n \
    \       if (!n) return Poly({Field{}});\n        std::vector<Field> d(n);\n  \
    \      for (std::size_t i=0;i<n;++i) d[i]=Field(n)*(b_[i+1]-b_[i]);\n        return\
    \ Poly(std::move(d));\n    }\n\n    // For real ordered coefficients this interval\
    \ contains every p(t), 0<=t<=1.\n    std::pair<Field,Field> coefficient_bounds()\
    \ const {\n        const auto [l,r]=std::minmax_element(b_.begin(),b_.end());\n\
    \        return {*l,*r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"tests/daily_alias_bernstein.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#line 8 \"tests/daily_alias_bernstein.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing F=ModInt<998244353>;\n\
    \ntemplate<class T>\nT horner(const std::vector<T>& a,T x) {\n    T out{};\n \
    \   for (auto i=a.size();i-->0;) out=out*x+a[i];\n    return out;\n}\n\nstatic\
    \ U choose(unsigned n,unsigned k) {\n    U x=1;\n    for (unsigned i=1;i<=k;++i)\
    \ x=x*(n-i+1)/i;\n    return x;\n}\n\nint main() {\n    std::mt19937 rng(997187);\n\
    \    for (int z=0;z<2700;++z) {\n        std::vector<U> w(1+rng()%28);\n     \
    \   U total=0;\n        for (auto& x:w) {\n            x=(rng()%3?0:rng()%33);\n\
    \            total+=x;\n        }\n        if (!total) { w[rng()%w.size()]=1;total=1;\
    \ }\n        const IntegerAliasSampler a(w);\n        assert(a.size()==w.size()&&a.total_weight()==total);\n\
    \        std::vector<U> actual(w.size());\n        for (std::size_t i=0;i<w.size();++i)\n\
    \            for (U ticket=0;ticket<total;++ticket) ++actual[a.pick(i,ticket)];\n\
    \        for (std::size_t i=0;i<w.size();++i) assert(actual[i]==w.size()*w[i]);\n\
    \    }\n    for (int z=0;z<700;++z) {\n        const auto n=2+rng()%31;\n    \
    \    const U max=std::numeric_limits<U>::max();\n        U left=max;\n       \
    \ std::vector<U> w(n);\n        for (std::size_t i=0;i+1<n;++i) {\n          \
    \  // Partition the full uint64 mass in deliberately large and uneven pieces.\n\
    \            w[i]=(left/(n-i))*(rng()%3)/2;\n            left-=w[i];\n       \
    \ }\n        w.back()=left;\n        std::shuffle(w.begin(),w.end(),rng);\n  \
    \      const IntegerAliasSampler a(w);\n        std::vector<F> actual(n);\n  \
    \      for (std::size_t i=0;i<n;++i) {\n            const auto fallback=a.pick(i,max-1);\n\
    \            U cut=max;\n            if (fallback!=i) {\n                U l=0,r=max-1;\n\
    \                while (l<r) {\n                    const auto m=l+(r-l)/2;\n\
    \                    if (a.pick(i,m)==i) l=m+1;\n                    else r=m;\n\
    \                }\n                cut=l;\n                assert(a.pick(i,cut)==fallback);\n\
    \                if (cut) assert(a.pick(i,cut-1)==i);\n            }\n       \
    \     actual[i]+=F(cut);\n            actual[fallback]+=F(max-cut);\n        }\n\
    \        for (std::size_t i=0;i<n;++i) assert(actual[i]==F(n)*F(w[i]));\n    }\n\
    \    const U max=std::numeric_limits<U>::max();\n    {\n        const IntegerAliasSampler\
    \ a(std::vector<U>{1,max-1});\n        assert(a.total_weight()==max&&a.pick(0,0)==0&&a.pick(0,1)==0&&a.pick(0,2)==1&&a.pick(0,max-1)==1);\n\
    \        assert(a.pick(1,0)==1&&a.pick(1,max-1)==1);\n    }\n    {\n        const\
    \ IntegerAliasSampler a(std::vector<U>{0,max,0,0,0});\n        for (std::size_t\
    \ i=0;i<a.size();++i) {\n            assert(a.pick(i,0)==1&&a.pick(i,max-1)==1&&a.sample(rng)==1);\n\
    \        }\n        try { (void)a.pick(0,max); assert(false); }\n        catch\
    \ (const std::out_of_range&) {}\n    }\n    {\n        const IntegerAliasSampler\
    \ a(std::vector<U>{1,3,6});\n        std::vector<U> hits(3);\n        for (int\
    \ i=0;i<20000;++i) ++hits[a.sample(rng)];\n        assert(hits[0]>1600&&hits[0]<2400);\n\
    \        assert(hits[1]>5500&&hits[1]<6500);\n        assert(hits[2]>11500&&hits[2]<12500);\n\
    \    }\n    try { (void)IntegerAliasSampler(std::vector<U>{max,1}); assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    try { (void)IntegerAliasSampler(std::vector<U>{0});\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    for (int\
    \ z=0;z<1800;++z) {\n        const unsigned n=rng()%25;\n        std::vector<F>\
    \ p(n+1),d(n);\n        for (auto& x:p) x=rng();\n        for (unsigned i=1;i<=n;++i)\
    \ d[i-1]=F(i)*p[i];\n        const auto b=BernsteinPolynomial<F>::from_power(p);\n\
    \        assert(b.to_power()==p);\n        auto split_at=F(rng());\n        if\
    \ (z%5==0) split_at=0;\n        if (z%7==0) split_at=1;\n        const auto [l,r]=b.split(split_at);\n\
    \        const auto db=b.derivative();\n        for (int j=0;j<6;++j) {\n    \
    \        const F t(rng());\n            const auto expected=horner(p,t);\n   \
    \         assert(b.evaluate(t)==expected);\n            assert(db.evaluate(t)==horner(d,t));\n\
    \            assert(l.evaluate(t)==horner(p,split_at*t));\n            assert(r.evaluate(t)==horner(p,split_at+(F{1}-split_at)*t));\n\
    \            F sum{};\n            for (unsigned k=0;k<=n;++k)\n             \
    \   sum+=F(choose(n,k))*t.pow(k)*(F{1}-t).pow(n-k)*b.coefficients()[k];\n    \
    \        assert(sum==expected);\n        }\n    }\n    for (int z=0;z<700;++z)\
    \ {\n        std::vector<long double> c(1+rng()%25);\n        for (auto& x:c)\
    \ x=(int(rng()%201)-100)/10.L;\n        const BernsteinPolynomial<long double>\
    \ p(c);\n        const auto [lo,hi]=p.coefficient_bounds();\n        const auto\
    \ [l,r]=p.split(0.375L);\n        for (int j=0;j<=20;++j) {\n            const\
    \ auto x=j/20.L;\n            const auto y=p.evaluate(x);\n            assert(lo-1e-12L<=y&&y<=hi+1e-12L);\n\
    \            assert(std::abs(l.evaluate(x)-p.evaluate(0.375L*x))<1e-11L);\n  \
    \          assert(std::abs(r.evaluate(x)-p.evaluate(0.375L+0.625L*x))<1e-11L);\n\
    \        }\n    }\n}\n"
  code: "#include \"../daily/math/IntegerAliasSampler.hpp\"\n#include \"../daily/math/BernsteinPolynomial.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <cassert>\n#include <cmath>\n\
    #include <limits>\n#include <random>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using F=ModInt<998244353>;\n\ntemplate<class T>\nT horner(const std::vector<T>&\
    \ a,T x) {\n    T out{};\n    for (auto i=a.size();i-->0;) out=out*x+a[i];\n \
    \   return out;\n}\n\nstatic U choose(unsigned n,unsigned k) {\n    U x=1;\n \
    \   for (unsigned i=1;i<=k;++i) x=x*(n-i+1)/i;\n    return x;\n}\n\nint main()\
    \ {\n    std::mt19937 rng(997187);\n    for (int z=0;z<2700;++z) {\n        std::vector<U>\
    \ w(1+rng()%28);\n        U total=0;\n        for (auto& x:w) {\n            x=(rng()%3?0:rng()%33);\n\
    \            total+=x;\n        }\n        if (!total) { w[rng()%w.size()]=1;total=1;\
    \ }\n        const IntegerAliasSampler a(w);\n        assert(a.size()==w.size()&&a.total_weight()==total);\n\
    \        std::vector<U> actual(w.size());\n        for (std::size_t i=0;i<w.size();++i)\n\
    \            for (U ticket=0;ticket<total;++ticket) ++actual[a.pick(i,ticket)];\n\
    \        for (std::size_t i=0;i<w.size();++i) assert(actual[i]==w.size()*w[i]);\n\
    \    }\n    for (int z=0;z<700;++z) {\n        const auto n=2+rng()%31;\n    \
    \    const U max=std::numeric_limits<U>::max();\n        U left=max;\n       \
    \ std::vector<U> w(n);\n        for (std::size_t i=0;i+1<n;++i) {\n          \
    \  // Partition the full uint64 mass in deliberately large and uneven pieces.\n\
    \            w[i]=(left/(n-i))*(rng()%3)/2;\n            left-=w[i];\n       \
    \ }\n        w.back()=left;\n        std::shuffle(w.begin(),w.end(),rng);\n  \
    \      const IntegerAliasSampler a(w);\n        std::vector<F> actual(n);\n  \
    \      for (std::size_t i=0;i<n;++i) {\n            const auto fallback=a.pick(i,max-1);\n\
    \            U cut=max;\n            if (fallback!=i) {\n                U l=0,r=max-1;\n\
    \                while (l<r) {\n                    const auto m=l+(r-l)/2;\n\
    \                    if (a.pick(i,m)==i) l=m+1;\n                    else r=m;\n\
    \                }\n                cut=l;\n                assert(a.pick(i,cut)==fallback);\n\
    \                if (cut) assert(a.pick(i,cut-1)==i);\n            }\n       \
    \     actual[i]+=F(cut);\n            actual[fallback]+=F(max-cut);\n        }\n\
    \        for (std::size_t i=0;i<n;++i) assert(actual[i]==F(n)*F(w[i]));\n    }\n\
    \    const U max=std::numeric_limits<U>::max();\n    {\n        const IntegerAliasSampler\
    \ a(std::vector<U>{1,max-1});\n        assert(a.total_weight()==max&&a.pick(0,0)==0&&a.pick(0,1)==0&&a.pick(0,2)==1&&a.pick(0,max-1)==1);\n\
    \        assert(a.pick(1,0)==1&&a.pick(1,max-1)==1);\n    }\n    {\n        const\
    \ IntegerAliasSampler a(std::vector<U>{0,max,0,0,0});\n        for (std::size_t\
    \ i=0;i<a.size();++i) {\n            assert(a.pick(i,0)==1&&a.pick(i,max-1)==1&&a.sample(rng)==1);\n\
    \        }\n        try { (void)a.pick(0,max); assert(false); }\n        catch\
    \ (const std::out_of_range&) {}\n    }\n    {\n        const IntegerAliasSampler\
    \ a(std::vector<U>{1,3,6});\n        std::vector<U> hits(3);\n        for (int\
    \ i=0;i<20000;++i) ++hits[a.sample(rng)];\n        assert(hits[0]>1600&&hits[0]<2400);\n\
    \        assert(hits[1]>5500&&hits[1]<6500);\n        assert(hits[2]>11500&&hits[2]<12500);\n\
    \    }\n    try { (void)IntegerAliasSampler(std::vector<U>{max,1}); assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    try { (void)IntegerAliasSampler(std::vector<U>{0});\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    for (int\
    \ z=0;z<1800;++z) {\n        const unsigned n=rng()%25;\n        std::vector<F>\
    \ p(n+1),d(n);\n        for (auto& x:p) x=rng();\n        for (unsigned i=1;i<=n;++i)\
    \ d[i-1]=F(i)*p[i];\n        const auto b=BernsteinPolynomial<F>::from_power(p);\n\
    \        assert(b.to_power()==p);\n        auto split_at=F(rng());\n        if\
    \ (z%5==0) split_at=0;\n        if (z%7==0) split_at=1;\n        const auto [l,r]=b.split(split_at);\n\
    \        const auto db=b.derivative();\n        for (int j=0;j<6;++j) {\n    \
    \        const F t(rng());\n            const auto expected=horner(p,t);\n   \
    \         assert(b.evaluate(t)==expected);\n            assert(db.evaluate(t)==horner(d,t));\n\
    \            assert(l.evaluate(t)==horner(p,split_at*t));\n            assert(r.evaluate(t)==horner(p,split_at+(F{1}-split_at)*t));\n\
    \            F sum{};\n            for (unsigned k=0;k<=n;++k)\n             \
    \   sum+=F(choose(n,k))*t.pow(k)*(F{1}-t).pow(n-k)*b.coefficients()[k];\n    \
    \        assert(sum==expected);\n        }\n    }\n    for (int z=0;z<700;++z)\
    \ {\n        std::vector<long double> c(1+rng()%25);\n        for (auto& x:c)\
    \ x=(int(rng()%201)-100)/10.L;\n        const BernsteinPolynomial<long double>\
    \ p(c);\n        const auto [lo,hi]=p.coefficient_bounds();\n        const auto\
    \ [l,r]=p.split(0.375L);\n        for (int j=0;j<=20;++j) {\n            const\
    \ auto x=j/20.L;\n            const auto y=p.evaluate(x);\n            assert(lo-1e-12L<=y&&y<=hi+1e-12L);\n\
    \            assert(std::abs(l.evaluate(x)-p.evaluate(0.375L*x))<1e-11L);\n  \
    \          assert(std::abs(r.evaluate(x)-p.evaluate(0.375L+0.625L*x))<1e-11L);\n\
    \        }\n    }\n}\n"
  dependsOn:
  - daily/math/IntegerAliasSampler.hpp
  - daily/math/BernsteinPolynomial.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_alias_bernstein.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_alias_bernstein.cpp
layout: document
redirect_from:
- /library/tests/daily_alias_bernstein.cpp
- /library/tests/daily_alias_bernstein.cpp.html
title: tests/daily_alias_bernstein.cpp
---
