---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/CauchyLinearSystem.hpp
    title: "Cauchy \u884C\u5217\u306E\u9023\u7ACB\u65B9\u7A0B\u5F0F"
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
  bundledCode: "#line 2 \"daily/linear-algebra/CauchyLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CauchyLinearSystem.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Structured square system A[i,j]=1/(x[i]-y[j]),\
    \ over an exact field.\ntemplate<class Field>\nclass CauchyLinearSystem {\n  \
    \  std::vector<Field> x_,y_,left_,right_;\n    Field det_{1};\n\npublic:\n   \
    \ CauchyLinearSystem(std::vector<Field> x,std::vector<Field> y):x_(std::move(x)),y_(std::move(y))\
    \ {\n        const auto n=size();\n        if (y_.size()!=n) throw std::invalid_argument(\"\
    Cauchy node counts\");\n        const Field one{1},zero{};\n        left_.assign(n,one);\n\
    \        right_.assign(n,one);\n        std::vector<Field> dx(n,one),dy(n,one);\n\
    \        Field denominator{1};\n        for (std::size_t i=0;i<n;++i) {\n    \
    \        for (std::size_t j=i+1;j<n;++j) {\n                const Field a=x_[j]-x_[i],b=y_[j]-y_[i];\n\
    \                if (a==zero||b==zero) throw std::invalid_argument(\"repeated\
    \ Cauchy node\");\n                dx[i]=dx[i]*(zero-a);\n                dx[j]=dx[j]*a;\n\
    \                dy[i]=dy[i]*(zero-b);\n                dy[j]=dy[j]*b;\n     \
    \           det_=det_*a*(zero-b);\n            }\n            for (std::size_t\
    \ j=0;j<n;++j) {\n                const Field a=x_[i]-y_[j];\n               \
    \ if (a==zero) throw std::invalid_argument(\"overlapping Cauchy nodes\");\n  \
    \              left_[i]=left_[i]*a;\n                right_[j]=right_[j]*(zero-a);\n\
    \            }\n            denominator=denominator*left_[i];\n        }\n   \
    \     det_=det_/denominator;\n        for (std::size_t i=0;i<n;++i) {\n      \
    \      left_[i]=left_[i]/dx[i];\n            right_[i]=right_[i]/dy[i];\n    \
    \    }\n    }\n\n    std::size_t size() const noexcept { return x_.size(); }\n\
    \    const Field& determinant() const noexcept { return det_; }\n\n    // Row\
    \ j corresponds to y[j] and column i to x[i] in the inverse.\n    Field inverse_entry(std::size_t\
    \ j,std::size_t i) const {\n        if (i>=size()||j>=size()) throw std::out_of_range(\"\
    Cauchy inverse entry\");\n        return right_[j]*left_[i]/(y_[j]-x_[i]);\n \
    \   }\n\n    std::vector<Field> solve(std::span<const Field> rhs) const {\n  \
    \      const auto n=size();\n        if (rhs.size()!=n) throw std::invalid_argument(\"\
    Cauchy RHS size\");\n        std::vector<Field> weighted(n),out(n),delta(n),prefix(n+1,Field{1});\n\
    \        for (std::size_t i=0;i<n;++i) weighted[i]=left_[i]*rhs[i];\n        for\
    \ (std::size_t j=0;j<n;++j) {\n            for (std::size_t i=0;i<n;++i) {\n \
    \               delta[i]=y_[j]-x_[i];\n                prefix[i+1]=prefix[i]*delta[i];\n\
    \            }\n            Field inv=Field{1}/prefix[n],sum{};\n            for\
    \ (std::size_t i=n;i-->0;) {\n                sum=sum+weighted[i]*(prefix[i]*inv);\n\
    \                inv=inv*delta[i];\n            }\n            out[j]=right_[j]*sum;\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_cauchy_linear_system.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n\nusing namespace\
    \ eez::daily;\n\ntemplate<class F>\nF direct_det(std::vector<std::vector<F>> a)\
    \ {\n    F d{1};\n    for (std::size_t i=0;i<a.size();++i) {\n        auto j=i;\n\
    \        while (j<a.size()&&a[j][i]==F{}) ++j;\n        if (j==a.size()) return\
    \ F{};\n        if (i!=j) { a[i].swap(a[j]);d=-d; }\n        d*=a[i][i];\n   \
    \     for (std::size_t j2=i+1;j2<a.size();++j2) {\n            const auto c=a[j2][i]/a[i][i];\n\
    \            for (std::size_t k=i;k<a.size();++k) a[j2][k]-=c*a[i][k];\n     \
    \   }\n    }\n    return d;\n}\n\ntemplate<std::uint32_t P>\nvoid check(unsigned\
    \ trials,unsigned max_size,std::mt19937& rng) {\n    using F=ModInt<P>;\n    std::vector<F>\
    \ pool;\n    for (unsigned i=0;i<std::min(P,1000U);++i) pool.emplace_back(i);\n\
    \    for (unsigned z=0;z<trials;++z) {\n        const unsigned n=rng()%(max_size+1);\n\
    \        std::shuffle(pool.begin(),pool.end(),rng);\n        const std::vector<F>\
    \ x(pool.begin(),pool.begin()+n),y(pool.begin()+n,pool.begin()+2*n);\n       \
    \ const CauchyLinearSystem<F> plan(x,y);\n        std::vector<std::vector<F>>\
    \ a(n,std::vector<F>(n));\n        for (unsigned i=0;i<n;++i)\n            for\
    \ (unsigned j=0;j<n;++j) a[i][j]=F{1}/(x[i]-y[j]);\n        assert(plan.determinant()==direct_det(a));\n\
    \        for (unsigned i=0;i<n;++i) for (unsigned j=0;j<n;++j) {\n           \
    \ F d{};\n            for (unsigned k=0;k<n;++k) d+=a[i][k]*plan.inverse_entry(k,j);\n\
    \            assert(d==F(i==j?1:0));\n        }\n        for (unsigned q=0;q<3;++q)\
    \ {\n            std::vector<F> v(n),b(n);\n            for (auto& e:v) e=rng();\n\
    \            for (unsigned i=0;i<n;++i)\n                for (unsigned j=0;j<n;++j)\
    \ b[i]+=a[i][j]*v[j];\n            assert(plan.solve(b)==v);\n        }\n    }\n\
    }\n\nint main() {\n    std::mt19937 rng(529291);\n    check<2>(150,1,rng);\n \
    \   check<3>(150,1,rng);\n    check<7>(250,3,rng);\n    check<43>(450,12,rng);\n\
    \    check<998244353>(750,15,rng);\n    using F=ModInt<998244353>;\n    using\
    \ V=std::vector<F>;\n    constexpr int n=725;\n    V x(n),y(n),rhs(n),expected(n);\n\
    \    for (int i=0;i<n;++i) { x[i]=2*i+1;y[i]=2*i+2; }\n    // Take numerator P(t)=t^2+1,\
    \ then b_i=P(x_i)/Q(x_i) and\n    // z_j=P(y_j)/Q'(y_j). Directly evaluate each\
    \ independent product.\n    for (int i=0;i<n;++i) {\n        F b{1},d{1};\n  \
    \      for (int j=0;j<n;++j) {\n            b*=x[i]-y[j];\n            if (j!=i)\
    \ d*=y[i]-y[j];\n        }\n        rhs[i]=(x[i]*x[i]+F{1})/b;\n        expected[i]=(y[i]*y[i]+F{1})/d;\n\
    \    }\n    const CauchyLinearSystem<F> plan(x,y);\n    assert(plan.solve(rhs)==expected);\n\
    \    try { (void)CauchyLinearSystem<F>({0,0},{1,2});assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0,2},{1,1});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0,2},{1,2});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0},{});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)plan.solve({});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)plan.inverse_entry(n,0);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/CauchyLinearSystem.hpp\"\n#include \"\
    ../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\n\ntemplate<class F>\nF direct_det(std::vector<std::vector<F>>\
    \ a) {\n    F d{1};\n    for (std::size_t i=0;i<a.size();++i) {\n        auto\
    \ j=i;\n        while (j<a.size()&&a[j][i]==F{}) ++j;\n        if (j==a.size())\
    \ return F{};\n        if (i!=j) { a[i].swap(a[j]);d=-d; }\n        d*=a[i][i];\n\
    \        for (std::size_t j2=i+1;j2<a.size();++j2) {\n            const auto c=a[j2][i]/a[i][i];\n\
    \            for (std::size_t k=i;k<a.size();++k) a[j2][k]-=c*a[i][k];\n     \
    \   }\n    }\n    return d;\n}\n\ntemplate<std::uint32_t P>\nvoid check(unsigned\
    \ trials,unsigned max_size,std::mt19937& rng) {\n    using F=ModInt<P>;\n    std::vector<F>\
    \ pool;\n    for (unsigned i=0;i<std::min(P,1000U);++i) pool.emplace_back(i);\n\
    \    for (unsigned z=0;z<trials;++z) {\n        const unsigned n=rng()%(max_size+1);\n\
    \        std::shuffle(pool.begin(),pool.end(),rng);\n        const std::vector<F>\
    \ x(pool.begin(),pool.begin()+n),y(pool.begin()+n,pool.begin()+2*n);\n       \
    \ const CauchyLinearSystem<F> plan(x,y);\n        std::vector<std::vector<F>>\
    \ a(n,std::vector<F>(n));\n        for (unsigned i=0;i<n;++i)\n            for\
    \ (unsigned j=0;j<n;++j) a[i][j]=F{1}/(x[i]-y[j]);\n        assert(plan.determinant()==direct_det(a));\n\
    \        for (unsigned i=0;i<n;++i) for (unsigned j=0;j<n;++j) {\n           \
    \ F d{};\n            for (unsigned k=0;k<n;++k) d+=a[i][k]*plan.inverse_entry(k,j);\n\
    \            assert(d==F(i==j?1:0));\n        }\n        for (unsigned q=0;q<3;++q)\
    \ {\n            std::vector<F> v(n),b(n);\n            for (auto& e:v) e=rng();\n\
    \            for (unsigned i=0;i<n;++i)\n                for (unsigned j=0;j<n;++j)\
    \ b[i]+=a[i][j]*v[j];\n            assert(plan.solve(b)==v);\n        }\n    }\n\
    }\n\nint main() {\n    std::mt19937 rng(529291);\n    check<2>(150,1,rng);\n \
    \   check<3>(150,1,rng);\n    check<7>(250,3,rng);\n    check<43>(450,12,rng);\n\
    \    check<998244353>(750,15,rng);\n    using F=ModInt<998244353>;\n    using\
    \ V=std::vector<F>;\n    constexpr int n=725;\n    V x(n),y(n),rhs(n),expected(n);\n\
    \    for (int i=0;i<n;++i) { x[i]=2*i+1;y[i]=2*i+2; }\n    // Take numerator P(t)=t^2+1,\
    \ then b_i=P(x_i)/Q(x_i) and\n    // z_j=P(y_j)/Q'(y_j). Directly evaluate each\
    \ independent product.\n    for (int i=0;i<n;++i) {\n        F b{1},d{1};\n  \
    \      for (int j=0;j<n;++j) {\n            b*=x[i]-y[j];\n            if (j!=i)\
    \ d*=y[i]-y[j];\n        }\n        rhs[i]=(x[i]*x[i]+F{1})/b;\n        expected[i]=(y[i]*y[i]+F{1})/d;\n\
    \    }\n    const CauchyLinearSystem<F> plan(x,y);\n    assert(plan.solve(rhs)==expected);\n\
    \    try { (void)CauchyLinearSystem<F>({0,0},{1,2});assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0,2},{1,1});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0,2},{1,2});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)CauchyLinearSystem<F>({0},{});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)plan.solve({});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)plan.inverse_entry(n,0);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/CauchyLinearSystem.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_cauchy_linear_system.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_cauchy_linear_system.cpp
layout: document
redirect_from:
- /library/tests/daily_cauchy_linear_system.cpp
- /library/tests/daily_cauchy_linear_system.cpp.html
title: tests/daily_cauchy_linear_system.cpp
---
