---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BoundedCompositionCounts.hpp
    title: "\u4E0A\u4E0B\u9650\u4ED8\u304D\u6574\u6570\u5217\u306E\u548C\u3054\u3068\
      \u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/math/EisensteinEuclid.hpp
    title: "Eisenstein \u6574\u6570\u306E Euclid \u4E92\u9664\u6CD5"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/optimization/IsotonicL2.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u4E8C\u4E57\u8AA4\u5DEE\u306E\u5358\u8ABF\u56DE\
      \u5E30"
  - icon: ':warning:'
    path: daily/optimization/SimplexLinearProgram.hpp
    title: "\u7DDA\u5F62\u8A08\u753B\u306E\u4E8C\u6BB5\u968E\u30B7\u30F3\u30D7\u30EC\
      \u30C3\u30AF\u30B9\u6CD5"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/BoundedCompositionCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient s is the number of tuples with sum s and lower[i]<=x[i]<=upper[i].\n\
    template<class T>\nstd::vector<T> bounded_composition_counts(\n    std::span<const\
    \ std::pair<std::size_t,std::size_t>> ranges,std::size_t max_sum) {\n    if(max_sum==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"composition table too long\");\n    std::size_t base=0;\n\
    \    bool empty=false;\n    for(const auto& [l,r]:ranges) {\n        if(l>r) throw\
    \ std::invalid_argument(\"reversed composition range\");\n        if(!empty &&\
    \ l>max_sum-base) empty=true;\n        if(!empty) base+=l;\n    }\n    std::vector<T>\
    \ answer(max_sum+1,T{0});\n    if(empty) return answer;\n    const auto cap=max_sum-base;\n\
    \    std::vector<T> a(cap+1,T{0}),b(cap+1,T{0});\n    a[0]=T{1};\n    auto hi=std::size_t{0};\n\
    \    for(const auto& [l,r]:ranges) {\n        const auto width=std::min(r-l,cap-hi),next=hi+width;\n\
    \        const auto limit=std::min(r-l,cap);\n        T sum{0};\n        for(std::size_t\
    \ s=0;s<=next;++s) {\n            if(s<=hi) sum=sum+a[s];\n            if(s>limit\
    \ && s-limit-1<=hi) sum=sum-a[s-limit-1];\n            b[s]=sum;\n        }\n\
    \        a.swap(b);\n        hi=next;\n    }\n    for(std::size_t s=0;s<=hi;++s)\
    \ answer[base+s]=std::move(a[s]);\n    return answer;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/EisensteinEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/EisensteinEuclid.hpp.html\n\
    #line 5 \"daily/math/EisensteinEuclid.hpp\"\n\nnamespace eez::daily {\n// omega\
    \ satisfies omega^2 + omega + 1 = 0. Z must hold all exact intermediates.\ntemplate<class\
    \ Z>\nstruct EisensteinInteger {\n    Z a{},b{};\n    friend bool operator==(const\
    \ EisensteinInteger&,const EisensteinInteger&)=default;\n    friend EisensteinInteger\
    \ operator+(const EisensteinInteger& x,const EisensteinInteger& y) {\n       \
    \ return {x.a+y.a,x.b+y.b};\n    }\n    friend EisensteinInteger operator-(const\
    \ EisensteinInteger& x,const EisensteinInteger& y) {\n        return {x.a-y.a,x.b-y.b};\n\
    \    }\n    friend EisensteinInteger operator*(const EisensteinInteger& x,const\
    \ EisensteinInteger& y) {\n        return {x.a*y.a-x.b*y.b,x.a*y.b+x.b*y.a-x.b*y.b};\n\
    \    }\n    EisensteinInteger conjugate() const { return {a-b,-b}; }\n    Z norm()\
    \ const { return a*a-a*b+b*b; }\n};\n\ntemplate<class Z>\nstd::pair<EisensteinInteger<Z>,EisensteinInteger<Z>>\
    \ eisenstein_divmod(\n    const EisensteinInteger<Z>& x,const EisensteinInteger<Z>&\
    \ y) {\n    using E=EisensteinInteger<Z>;\n    const Z den=y.norm();\n    if(den==Z{0})\
    \ throw std::domain_error(\"Eisenstein division by zero\");\n    const auto xy=x*y.conjugate();\n\
    \    const auto floor=[&](const Z& u) {\n        Z q=u/den;\n        if(u%den<Z{0})\
    \ q=q-Z{1};\n        return q;\n    };\n    const auto a=floor(xy.a),b=floor(xy.b);\n\
    \    E q{a,b},r=x-q*y;\n    Z best=r.norm();\n    for(int i=0;i<=1;++i) for(int\
    \ j=0;j<=1;++j) if(i||j) {\n        const E s{a+Z{i},b+Z{j}};\n        const auto\
    \ t=x-s*y;\n        const Z norm=t.norm();\n        if(norm<best) { q=s;r=t;best=norm;\
    \ }\n    }\n    return {q,r};\n}\n\ntemplate<class Z>\nstruct EisensteinBezout\
    \ { EisensteinInteger<Z> gcd,u,v; };\n\ntemplate<class Z>\nEisensteinBezout<Z>\
    \ eisenstein_extended_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n \
    \   using E=EisensteinInteger<Z>;\n    const E zero{},one{Z{1},Z{0}},unit{Z{1},Z{1}};\n\
    \    E u=one,v=zero,s=zero,t=one;\n    while(y!=zero) {\n        auto [q,r]=eisenstein_divmod(x,y);\n\
    \        if(r==zero) { x=y;u=s;v=t;break; }\n        x=y;y=r;\n        const auto\
    \ next_u=u-q*s,next_v=v-q*t;\n        u=s;s=next_u;v=t;t=next_v;\n    }\n    E\
    \ factor=one,best=x,rot=one;\n    for(int i=1;i<6;++i) {\n        rot=rot*unit;\n\
    \        const E candidate=rot*x;\n        if(candidate.a>best.a || (candidate.a==best.a\
    \ && candidate.b>best.b)) {\n            factor=rot;best=candidate;\n        }\n\
    \    }\n    return {best,u*factor,v*factor};\n}\n\ntemplate<class Z>\nEisensteinInteger<Z>\
    \ eisenstein_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n    return\
    \ eisenstein_extended_gcd(x,y).gcd;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/optimization/IsotonicL2.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL2.hpp.html\n\
    #line 4 \"daily/optimization/IsotonicL2.hpp\"\n#include <cmath>\n#line 9 \"daily/optimization/IsotonicL2.hpp\"\
    \n\nnamespace eez::daily {\nstruct IsotonicL2Block { std::size_t begin,end; long\
    \ double value; };\nstruct IsotonicL2Result {\n    std::vector<long double> values;\n\
    \    std::vector<IsotonicL2Block> blocks;\n};\n\n// Weighted least squares subject\
    \ to monotonicity.\ninline IsotonicL2Result isotonic_l2(std::span<const long double>\
    \ values,\n    std::span<const long double> weights={},bool nondecreasing=true)\
    \ {\n    if(!weights.empty() && weights.size()!=values.size())\n        throw\
    \ std::invalid_argument(\"isotonic weight count mismatch\");\n    long double\
    \ scale=weights.empty()?1:0;\n    for(const auto w:weights) {\n        if(!(w>0)\
    \ || !std::isfinite(w)) throw std::invalid_argument(\"isotonic weights must be\
    \ positive and finite\");\n        scale=std::max(scale,w);\n    }\n    struct\
    \ Block { std::size_t begin,end;long double average,weight; };\n    std::vector<Block>\
    \ stack;\n    for(std::size_t i=0;i<values.size();++i) {\n        if(!std::isfinite(values[i]))\
    \ throw std::invalid_argument(\"nonfinite isotonic sample\");\n        const auto\
    \ w=weights.empty()?1:weights[i]/scale;\n        if(w==0) throw std::underflow_error(\"\
    isotonic weight ratio underflows\");\n        stack.push_back({i,i+1,values[i],w});\n\
    \        while(stack.size()>1) {\n            const auto b=stack.back();\n   \
    \         auto& a=stack[stack.size()-2];\n            if(nondecreasing?a.average<b.average:a.average>b.average)\
    \ break;\n            const auto sum=a.weight+b.weight;\n            a.average=std::lerp(a.average,b.average,b.weight/sum);\n\
    \            a.weight=sum;\n            a.end=b.end;\n            stack.pop_back();\n\
    \        }\n    }\n    IsotonicL2Result result;\n    result.values.resize(values.size());result.blocks.reserve(stack.size());\n\
    \    for(const auto& b:stack) {\n        result.blocks.push_back({b.begin,b.end,b.average});\n\
    \        for(auto j=b.begin;j<b.end;++j) result.values[j]=b.average;\n    }\n\
    \    return result;\n}\n}  // namespace eez::daily\n#line 2 \"daily/optimization/SimplexLinearProgram.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexLinearProgram.hpp.html\n\
    #line 10 \"daily/optimization/SimplexLinearProgram.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class LinearProgramStatus { Optimal, Infeasible, Unbounded, NumericalLimit\
    \ };\nstruct LinearProgramResult {\n    LinearProgramStatus status;\n    long\
    \ double value=0;\n    std::vector<long double> x,ray;\n};\n\nnamespace simplex_lp_detail\
    \ {\nclass Solver {\n    using R=long double;\n    using I=std::size_t;\n    const\
    \ I m_,n_,art_;\n    I remaining_;\n    const R tol_;\n    std::vector<I> basic_,nonbasic_;\n\
    \    std::vector<std::vector<R>> d_;\n    R scale_=1;\n\n    bool pivot(I r,I\
    \ s) {\n        if(!remaining_) return false;\n        --remaining_;\n       \
    \ const R inv=1/d_[r][s];\n        for(I i=0;i<m_+2;++i) if(i!=r) {\n        \
    \    const auto k=d_[i][s]*inv;\n            for(I j=0;j<n_+2;++j) if(j!=s) d_[i][j]-=d_[r][j]*k;\n\
    \            d_[i][s]=-k;\n        }\n        for(I j=0;j<n_+2;++j) if(j!=s) d_[r][j]*=inv;\n\
    \        d_[r][s]=inv;\n        std::swap(basic_[r],nonbasic_[s]);\n        for(const\
    \ auto& row:d_) for(const auto x:row) if(!std::isfinite(x)) return false;\n  \
    \      return true;\n    }\n\n    LinearProgramStatus optimize(I objective,I&\
    \ entering) {\n        for(;;) {\n            entering=n_+1;\n            for(I\
    \ j=0;j<=n_;++j) {\n                if(nonbasic_[j]==art_ || d_[objective][j]>=-tol_)\
    \ continue;\n                if(entering==n_+1 || nonbasic_[j]<nonbasic_[entering])\
    \ entering=j;\n            }\n            if(entering==n_+1) return LinearProgramStatus::Optimal;\n\
    \            I leaving=m_;\n            R best=0;\n            for(I i=0;i<m_;++i)\
    \ if(d_[i][entering]>tol_) {\n                const auto r=std::max(R{0},d_[i][n_+1])/d_[i][entering];\n\
    \                if(!std::isfinite(r)) return LinearProgramStatus::NumericalLimit;\n\
    \                if(leaving==m_ || r<best-tol_ || (std::abs(r-best)<=tol_ && basic_[i]<basic_[leaving]))\
    \ {\n                    leaving=i;best=r;\n                }\n            }\n\
    \            if(leaving==m_) return LinearProgramStatus::Unbounded;\n        \
    \    if(!pivot(leaving,entering)) return LinearProgramStatus::NumericalLimit;\n\
    \        }\n    }\n\n    std::vector<R> current_point() const {\n        std::vector<R>\
    \ x(n_);\n        for(I i=0;i<m_;++i) if(basic_[i]<n_) x[basic_[i]]=std::max(R{0},d_[i][n_+1]);\n\
    \        return x;\n    }\n\npublic:\n    Solver(const std::vector<std::vector<R>>&\
    \ a,const std::vector<R>& b,const std::vector<R>& c,\n           R tol,I iterations)\n\
    \        : m_(b.size()),n_(c.size()),art_(m_+n_),remaining_(iterations),tol_(tol),\n\
    \          basic_(m_),nonbasic_(n_+1),d_(m_+2,std::vector<R>(n_+2)) {\n      \
    \  for(I i=0;i<m_;++i) {\n            R scale=0;\n            for(auto v:a[i])\
    \ scale=std::max(scale,std::abs(v));\n            if(!scale) scale=1;\n      \
    \      if(!std::isfinite(b[i]/scale)) scale=std::max(scale,std::abs(b[i]));\n\
    \            for(I j=0;j<n_;++j) d_[i][j]=a[i][j]/scale;\n            d_[i][n_]=-1;\n\
    \            d_[i][n_+1]=b[i]/scale;\n            basic_[i]=n_+i;\n        }\n\
    \        scale_=0;\n        for(auto v:c) scale_=std::max(scale_,std::abs(v));\n\
    \        if(!scale_) scale_=1;\n        for(I j=0;j<n_;++j) {\n            nonbasic_[j]=j;\n\
    \            d_[m_][j]=-c[j]/scale_;\n        }\n        nonbasic_[n_]=art_;\n\
    \        d_[m_+1][n_]=1;\n    }\n\n    LinearProgramResult solve() {\n       \
    \ const auto limit=LinearProgramResult{LinearProgramStatus::NumericalLimit,0,{},{}};\n\
    \        I leaving=m_,entering=0;\n        for(I i=0;i<m_;++i)\n            if(d_[i][n_+1]<-tol_\
    \ && (leaving==m_ || d_[i][n_+1]<d_[leaving][n_+1])) leaving=i;\n        if(leaving!=m_)\
    \ {\n            if(!pivot(leaving,n_)) return limit;\n            if(optimize(m_+1,entering)!=LinearProgramStatus::Optimal)\
    \ return limit;\n            const auto phase=d_[m_+1][n_+1];\n            if(phase<-tol_)\
    \ return {LinearProgramStatus::Infeasible,0,{},{}};\n            if(phase>tol_)\
    \ return limit;\n            for(I i=0;i<m_;++i) if(basic_[i]==art_) {\n     \
    \           I s=n_+1;\n                for(I j=0;j<=n_;++j) if(std::abs(d_[i][j])>tol_\
    \ &&\n                    (s==n_+1 || nonbasic_[j]<nonbasic_[s])) s=j;\n     \
    \           if(s!=n_+1 && !pivot(i,s)) return limit;\n            }\n        }\n\
    \        const auto status=optimize(m_,entering);\n        if(status==LinearProgramStatus::Optimal)\
    \ {\n            const auto value=d_[m_][n_+1]*scale_;\n            if(!std::isfinite(value))\
    \ return limit;\n            return {status,value,current_point(),{}};\n     \
    \   }\n        if(status==LinearProgramStatus::Unbounded) {\n            auto\
    \ ray=std::vector<R>(n_,0);\n            if(nonbasic_[entering]<n_) ray[nonbasic_[entering]]=1;\n\
    \            for(I i=0;i<m_;++i)\n                if(basic_[i]<n_) ray[basic_[i]]=std::max(R{0},-d_[i][entering]);\n\
    \            return {status,0,current_point(),std::move(ray)};\n        }\n  \
    \      return limit;\n    }\n};\n}  // namespace simplex_lp_detail\n\n// Maximize\
    \ c*x subject to A*x <= b and x >= 0.\ninline LinearProgramResult simplex_linear_program(\n\
    \    const std::vector<std::vector<long double>>& a,const std::vector<long double>&\
    \ b,\n    const std::vector<long double>& c,long double tolerance=1e-12L,std::size_t\
    \ max_pivots=100000) {\n    constexpr auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if(a.size()!=b.size() || !(tolerance>0 && tolerance<1) || b.size()>max-2\
    \ ||\n       c.size()>max-2-b.size()) throw std::invalid_argument(\"invalid simplex\
    \ dimensions or tolerance\");\n    for(const auto& row:a) {\n        if(row.size()!=c.size())\
    \ throw std::invalid_argument(\"ragged simplex matrix\");\n        for(const auto\
    \ x:row) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite simplex\
    \ input\");\n    }\n    for(const auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite simplex RHS\");\n    for(const auto x:c) if(!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite simplex objective\");\n    for(std::size_t\
    \ i=0;i<a.size();++i)\n        if(b[i]<0 && std::all_of(a[i].begin(),a[i].end(),[](long\
    \ double x){return x==0;}))\n            return {LinearProgramStatus::Infeasible,0,{},{}};\n\
    \    return simplex_lp_detail::Solver(a,b,c,tolerance,max_pivots).solve();\n}\n\
    }  // namespace eez::daily\n#line 7 \"tests/daily_lp_and_euclid.cpp\"\n#include\
    \ <cassert>\n#line 11 \"tests/daily_lp_and_euclid.cpp\"\n#include <numeric>\n\
    #include <random>\n#line 15 \"tests/daily_lp_and_euclid.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing R=long double;\nusing M=std::vector<std::vector<R>>;\nusing\
    \ V=std::vector<R>;\n\nint main() {\n    std::mt19937 rng(34012);\n    const auto\
    \ dot=[](const V& x,const V& y) {\n        return std::inner_product(x.begin(),x.end(),y.begin(),R{0});\n\
    \    };\n    using Status=LinearProgramStatus;\n    for(int t=0;t<3000;++t) {\n\
    \        M a{ {1,0},{0,1} };\n        V b{R(1+rng()%12),R(1+rng()%12)};\n    \
    \    for(unsigned j=0;j<rng()%10;++j) {\n            a.push_back({R(int(rng()%17)-8),R(int(rng()%17)-8)});\n\
    \            b.push_back(R(int(rng()%39)-17));\n        }\n        const V c{R(int(rng()%19)-9),R(int(rng()%19)-9)};\n\
    \        const auto got=simplex_linear_program(a,b,c);\n        a.push_back({-1,0});b.push_back(0);\n\
    \        a.push_back({0,-1});b.push_back(0);\n        auto want=-std::numeric_limits<R>::infinity();\n\
    \        for(std::size_t i=0;i<a.size();++i) for(auto j=i+1;j<a.size();++j) {\n\
    \            const auto det=a[i][0]*a[j][1]-a[i][1]*a[j][0];\n            if(det==0)\
    \ continue;\n            const V x{(b[i]*a[j][1]-b[j]*a[i][1])/det,(a[i][0]*b[j]-a[j][0]*b[i])/det};\n\
    \            bool ok=true;\n            for(std::size_t k=0;k<a.size();++k) if(dot(a[k],x)>b[k]+1e-15L)\
    \ ok=false;\n            if(ok) want=std::max(want,dot(x,c));\n        }\n   \
    \     if(std::isfinite(want)) {\n            assert(got.status==Status::Optimal\
    \ && std::abs(got.value-want)<1e-9L);\n            for(std::size_t i=0;i<a.size();++i)\
    \ assert(dot(a[i],got.x)<=b[i]+1e-8L);\n            assert(std::abs(dot(c,got.x)-got.value)<1e-8L);\n\
    \        } else assert(got.status==Status::Infeasible);\n    }\n    for(int t=0;t<800;++t)\
    \ {\n        M a{{-1,0},{1,-1},{0,-1}};\n        V b{-R(1+rng()%20),R(int(rng()%31)-15),-R(1+rng()%20)};\n\
    \        V c{R(int(rng()%7)-3),8};\n        const auto got=simplex_linear_program(a,b,c);\n\
    \        assert(got.status==Status::Unbounded && dot(c,got.ray)>0);\n        for(std::size_t\
    \ i=0;i<b.size();++i) {\n            assert(dot(a[i],got.x)<=b[i]+1e-10L);\n \
    \           assert(dot(a[i],got.ray)<=1e-10L);\n        }\n    }\n    {\n    \
    \    const auto r=simplex_linear_program({ {0.5L,-5.5L,-2.5L,9}, {0.5L,-1.5L,-0.5L,1},\
    \ {1,0,0,0} },\n                                           {0,0,1},{10,-57,-9,-24});\n\
    \        assert(r.status==Status::Optimal && std::abs(r.value-1)<1e-10L);\n  \
    \      assert(simplex_linear_program({ {1} },{1},{1},1e-12L,0).status==Status::NumericalLimit);\n\
    \        assert(simplex_linear_program({ {0} },{-1e-20L},{0}).status==Status::Infeasible);\n\
    \        const auto large=simplex_linear_program({ {1} },{1e30L},{2});\n     \
    \   assert(large.status==Status::Optimal && large.value==2e30L);\n        assert(simplex_linear_program({},\
    \ {}, {1}).status==Status::Unbounded);\n        assert(simplex_linear_program({},\
    \ {}, {}).status==Status::Optimal);\n    }\n    for(int t=0;t<1700;++t) {\n  \
    \      const std::size_t n=1+rng()%11;\n        V a(n),w(n);\n        for(auto&\
    \ x:a) x=int(rng()%21)-10;\n        for(auto& x:w) x=1+rng()%13;\n        for(const\
    \ bool up:{false,true}) {\n            const auto fit=isotonic_l2(a,w,up);\n \
    \           auto want=std::numeric_limits<R>::infinity();\n            for(std::size_t\
    \ mask=0;mask<(std::size_t{1}<<(n-1));++mask) {\n                R v=0,prev=0;\n\
    \                bool ok=true;\n                for(std::size_t i=0,j=0;j<n;)\
    \ {\n                    R sum=0,weight=0;\n                    do { sum+=a[j]*w[j];weight+=w[j];++j;\
    \ } while(j<n && !((mask>>(j-1))&1));\n                    const auto avg=sum/weight;\n\
    \                    if(i && (up?prev>avg:prev<avg)) ok=false;\n             \
    \       prev=avg;\n                    for(;i<j;++i) v+=w[i]*(a[i]-avg)*(a[i]-avg);\n\
    \                }\n                if(ok) want=std::min(want,v);\n          \
    \  }\n            R cost=0;\n            for(std::size_t j=0;j<n;++j) {\n    \
    \            if(j) assert(up?fit.values[j-1]<=fit.values[j]+1e-15L:fit.values[j-1]>=fit.values[j]-1e-15L);\n\
    \                cost+=w[j]*(a[j]-fit.values[j])*(a[j]-fit.values[j]);\n     \
    \       }\n            assert(std::abs(cost-want)<1e-9L);\n        }\n    }\n\
    \    for(int t=0;t<2100;++t) {\n        const std::size_t n=rng()%8,cap=rng()%22;\n\
    \        using Bound=std::pair<std::size_t,std::size_t>;\n        std::vector<Bound>\
    \ ranges(n);\n        for(auto& [l,r]:ranges) { l=rng()%5;r=l+rng()%4; }\n   \
    \     std::vector<long long> expected(cap+1);\n        const auto visit=[&](const\
    \ auto& self,std::size_t i,std::size_t s)->void {\n            if(i==n) { ++expected[s];return;\
    \ }\n            const auto [l,r]=ranges[i];\n            for(auto x=l;x<=r &&\
    \ x<=cap-s;++x) self(self,i+1,s+x);\n        };\n        visit(visit,0,0);\n \
    \       assert(bounded_composition_counts<long long>(ranges,cap)==expected);\n\
    \        const auto mod=bounded_composition_counts<ModInt<8>>(ranges,cap);\n \
    \       for(std::size_t i=0;i<=cap;++i) assert(mod[i]==ModInt<8>(expected[i]));\n\
    \    }\n    {\n        const auto max=std::numeric_limits<std::size_t>::max();\n\
    \        const std::vector<std::pair<std::size_t,std::size_t>> ranges{{max,max},{1,1}};\n\
    \        assert(bounded_composition_counts<long long>(ranges,10)==std::vector<long\
    \ long>(11));\n    }\n    using E=EisensteinInteger<long long>;\n    for(int t=0;t<5200;++t)\
    \ {\n        const auto small=[&]{return int(rng()%201)-100;};\n        const\
    \ E a{small(),small()},b{small(),small()};\n        if(b!=E{}) {\n           \
    \ const auto [q,r]=eisenstein_divmod(a,b);\n            assert(a==q*b+r && r.norm()<b.norm());\n\
    \            for(int i=-3;i<=3;++i) for(int j=-3;j<=3;++j)\n                assert((a-(q+E{i,j})*b).norm()>=r.norm());\n\
    \        }\n        const auto g=eisenstein_extended_gcd(a,b);\n        assert(g.gcd==a*g.u+b*g.v);\n\
    \        assert(g.gcd==eisenstein_gcd(b,a));\n        if(g.gcd!=E{}) {\n     \
    \       assert(eisenstein_divmod(a,g.gcd).second==E{});\n            assert(eisenstein_divmod(b,g.gcd).second==E{});\n\
    \            E unit{1,0};\n            for(int i=0;i<6;++i) {\n              \
    \  assert(eisenstein_gcd(a*unit,b)==g.gcd);\n                unit=unit*E{1,1};\n\
    \            }\n        }\n    }\n}\n"
  code: "#include \"../daily/math/BoundedCompositionCounts.hpp\"\n#include \"../daily/math/EisensteinEuclid.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/optimization/IsotonicL2.hpp\"\
    \n#include \"../daily/optimization/SimplexLinearProgram.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <utility>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing R=long double;\nusing M=std::vector<std::vector<R>>;\n\
    using V=std::vector<R>;\n\nint main() {\n    std::mt19937 rng(34012);\n    const\
    \ auto dot=[](const V& x,const V& y) {\n        return std::inner_product(x.begin(),x.end(),y.begin(),R{0});\n\
    \    };\n    using Status=LinearProgramStatus;\n    for(int t=0;t<3000;++t) {\n\
    \        M a{ {1,0},{0,1} };\n        V b{R(1+rng()%12),R(1+rng()%12)};\n    \
    \    for(unsigned j=0;j<rng()%10;++j) {\n            a.push_back({R(int(rng()%17)-8),R(int(rng()%17)-8)});\n\
    \            b.push_back(R(int(rng()%39)-17));\n        }\n        const V c{R(int(rng()%19)-9),R(int(rng()%19)-9)};\n\
    \        const auto got=simplex_linear_program(a,b,c);\n        a.push_back({-1,0});b.push_back(0);\n\
    \        a.push_back({0,-1});b.push_back(0);\n        auto want=-std::numeric_limits<R>::infinity();\n\
    \        for(std::size_t i=0;i<a.size();++i) for(auto j=i+1;j<a.size();++j) {\n\
    \            const auto det=a[i][0]*a[j][1]-a[i][1]*a[j][0];\n            if(det==0)\
    \ continue;\n            const V x{(b[i]*a[j][1]-b[j]*a[i][1])/det,(a[i][0]*b[j]-a[j][0]*b[i])/det};\n\
    \            bool ok=true;\n            for(std::size_t k=0;k<a.size();++k) if(dot(a[k],x)>b[k]+1e-15L)\
    \ ok=false;\n            if(ok) want=std::max(want,dot(x,c));\n        }\n   \
    \     if(std::isfinite(want)) {\n            assert(got.status==Status::Optimal\
    \ && std::abs(got.value-want)<1e-9L);\n            for(std::size_t i=0;i<a.size();++i)\
    \ assert(dot(a[i],got.x)<=b[i]+1e-8L);\n            assert(std::abs(dot(c,got.x)-got.value)<1e-8L);\n\
    \        } else assert(got.status==Status::Infeasible);\n    }\n    for(int t=0;t<800;++t)\
    \ {\n        M a{{-1,0},{1,-1},{0,-1}};\n        V b{-R(1+rng()%20),R(int(rng()%31)-15),-R(1+rng()%20)};\n\
    \        V c{R(int(rng()%7)-3),8};\n        const auto got=simplex_linear_program(a,b,c);\n\
    \        assert(got.status==Status::Unbounded && dot(c,got.ray)>0);\n        for(std::size_t\
    \ i=0;i<b.size();++i) {\n            assert(dot(a[i],got.x)<=b[i]+1e-10L);\n \
    \           assert(dot(a[i],got.ray)<=1e-10L);\n        }\n    }\n    {\n    \
    \    const auto r=simplex_linear_program({ {0.5L,-5.5L,-2.5L,9}, {0.5L,-1.5L,-0.5L,1},\
    \ {1,0,0,0} },\n                                           {0,0,1},{10,-57,-9,-24});\n\
    \        assert(r.status==Status::Optimal && std::abs(r.value-1)<1e-10L);\n  \
    \      assert(simplex_linear_program({ {1} },{1},{1},1e-12L,0).status==Status::NumericalLimit);\n\
    \        assert(simplex_linear_program({ {0} },{-1e-20L},{0}).status==Status::Infeasible);\n\
    \        const auto large=simplex_linear_program({ {1} },{1e30L},{2});\n     \
    \   assert(large.status==Status::Optimal && large.value==2e30L);\n        assert(simplex_linear_program({},\
    \ {}, {1}).status==Status::Unbounded);\n        assert(simplex_linear_program({},\
    \ {}, {}).status==Status::Optimal);\n    }\n    for(int t=0;t<1700;++t) {\n  \
    \      const std::size_t n=1+rng()%11;\n        V a(n),w(n);\n        for(auto&\
    \ x:a) x=int(rng()%21)-10;\n        for(auto& x:w) x=1+rng()%13;\n        for(const\
    \ bool up:{false,true}) {\n            const auto fit=isotonic_l2(a,w,up);\n \
    \           auto want=std::numeric_limits<R>::infinity();\n            for(std::size_t\
    \ mask=0;mask<(std::size_t{1}<<(n-1));++mask) {\n                R v=0,prev=0;\n\
    \                bool ok=true;\n                for(std::size_t i=0,j=0;j<n;)\
    \ {\n                    R sum=0,weight=0;\n                    do { sum+=a[j]*w[j];weight+=w[j];++j;\
    \ } while(j<n && !((mask>>(j-1))&1));\n                    const auto avg=sum/weight;\n\
    \                    if(i && (up?prev>avg:prev<avg)) ok=false;\n             \
    \       prev=avg;\n                    for(;i<j;++i) v+=w[i]*(a[i]-avg)*(a[i]-avg);\n\
    \                }\n                if(ok) want=std::min(want,v);\n          \
    \  }\n            R cost=0;\n            for(std::size_t j=0;j<n;++j) {\n    \
    \            if(j) assert(up?fit.values[j-1]<=fit.values[j]+1e-15L:fit.values[j-1]>=fit.values[j]-1e-15L);\n\
    \                cost+=w[j]*(a[j]-fit.values[j])*(a[j]-fit.values[j]);\n     \
    \       }\n            assert(std::abs(cost-want)<1e-9L);\n        }\n    }\n\
    \    for(int t=0;t<2100;++t) {\n        const std::size_t n=rng()%8,cap=rng()%22;\n\
    \        using Bound=std::pair<std::size_t,std::size_t>;\n        std::vector<Bound>\
    \ ranges(n);\n        for(auto& [l,r]:ranges) { l=rng()%5;r=l+rng()%4; }\n   \
    \     std::vector<long long> expected(cap+1);\n        const auto visit=[&](const\
    \ auto& self,std::size_t i,std::size_t s)->void {\n            if(i==n) { ++expected[s];return;\
    \ }\n            const auto [l,r]=ranges[i];\n            for(auto x=l;x<=r &&\
    \ x<=cap-s;++x) self(self,i+1,s+x);\n        };\n        visit(visit,0,0);\n \
    \       assert(bounded_composition_counts<long long>(ranges,cap)==expected);\n\
    \        const auto mod=bounded_composition_counts<ModInt<8>>(ranges,cap);\n \
    \       for(std::size_t i=0;i<=cap;++i) assert(mod[i]==ModInt<8>(expected[i]));\n\
    \    }\n    {\n        const auto max=std::numeric_limits<std::size_t>::max();\n\
    \        const std::vector<std::pair<std::size_t,std::size_t>> ranges{{max,max},{1,1}};\n\
    \        assert(bounded_composition_counts<long long>(ranges,10)==std::vector<long\
    \ long>(11));\n    }\n    using E=EisensteinInteger<long long>;\n    for(int t=0;t<5200;++t)\
    \ {\n        const auto small=[&]{return int(rng()%201)-100;};\n        const\
    \ E a{small(),small()},b{small(),small()};\n        if(b!=E{}) {\n           \
    \ const auto [q,r]=eisenstein_divmod(a,b);\n            assert(a==q*b+r && r.norm()<b.norm());\n\
    \            for(int i=-3;i<=3;++i) for(int j=-3;j<=3;++j)\n                assert((a-(q+E{i,j})*b).norm()>=r.norm());\n\
    \        }\n        const auto g=eisenstein_extended_gcd(a,b);\n        assert(g.gcd==a*g.u+b*g.v);\n\
    \        assert(g.gcd==eisenstein_gcd(b,a));\n        if(g.gcd!=E{}) {\n     \
    \       assert(eisenstein_divmod(a,g.gcd).second==E{});\n            assert(eisenstein_divmod(b,g.gcd).second==E{});\n\
    \            E unit{1,0};\n            for(int i=0;i<6;++i) {\n              \
    \  assert(eisenstein_gcd(a*unit,b)==g.gcd);\n                unit=unit*E{1,1};\n\
    \            }\n        }\n    }\n}\n"
  dependsOn:
  - daily/math/BoundedCompositionCounts.hpp
  - daily/math/EisensteinEuclid.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/optimization/IsotonicL2.hpp
  - daily/optimization/SimplexLinearProgram.hpp
  isVerificationFile: false
  path: tests/daily_lp_and_euclid.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_lp_and_euclid.cpp
layout: document
redirect_from:
- /library/tests/daily_lp_and_euclid.cpp
- /library/tests/daily_lp_and_euclid.cpp.html
title: tests/daily_lp_and_euclid.cpp
---
