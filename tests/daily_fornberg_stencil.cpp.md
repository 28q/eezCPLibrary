---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/FornbergStencil.hpp
    title: "\u4E0D\u7B49\u9593\u9694\u7BC0\u70B9\u306E\u6709\u9650\u5DEE\u5206\u91CD\
      \u307F"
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
  bundledCode: "#line 2 \"daily/math/FornbergStencil.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FornbergStencil.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Derivative weights of the interpolating polynomial at a fixed point\
    \ on distinct nodes.\ntemplate<class Field>\nclass FornbergStencil {\n    std::vector<std::vector<Field>>\
    \ weights_;\n\n    static void check_finite(const Field& x) {\n        if constexpr\
    \ (std::floating_point<Field>)\n            if (!std::isfinite(x)) throw std::overflow_error(\"\
    finite-difference weight or gap overflow\");\n    }\n\npublic:\n    FornbergStencil(std::span<const\
    \ Field> nodes,Field point,std::size_t order) {\n        const auto n=nodes.size();\n\
    \        if (!n||order>=n) throw std::invalid_argument(\"finite-difference stencil\
    \ order\");\n        if constexpr (std::floating_point<Field>) {\n           \
    \ if (!std::isfinite(point)||std::any_of(nodes.begin(),nodes.end(),[](Field x){return\
    \ !std::isfinite(x);}))\n                throw std::invalid_argument(\"nonfinite\
    \ stencil node\");\n        }\n        weights_.assign(order+1,std::vector<Field>(n));\n\
    \        weights_[0][0]=Field{1};\n        Field previous=nodes[0]-point;\n  \
    \      check_finite(previous);\n        for (std::size_t i=1;i<n;++i) {\n    \
    \        const Field shift=nodes[i]-point;\n            check_finite(shift);\n\
    \            Field ratio{1};\n            const auto top=std::min(i,order);\n\
    \            for (std::size_t j=0;j<i;++j) {\n                const Field gap=nodes[i]-nodes[j];\n\
    \                if (gap==Field{}) throw std::invalid_argument(\"repeated stencil\
    \ node\");\n                check_finite(gap);\n                if (j+1<i) ratio=ratio*((nodes[i-1]-nodes[j])/gap);\n\
    \                else {\n                    // Build the new column from the\
    \ old last column before overwriting it.\n                    for (std::size_t\
    \ k=top;k>0;--k)\n                        weights_[k][i]=ratio*(Field(k)*weights_[k-1][j]-previous*weights_[k][j])/gap;\n\
    \                    weights_[0][i]=ratio*((Field{}-previous)*weights_[0][j])/gap;\n\
    \                }\n                for (std::size_t k=top;k>0;--k)\n        \
    \            weights_[k][j]=(shift*weights_[k][j]-Field(k)*weights_[k-1][j])/gap;\n\
    \                weights_[0][j]=shift*weights_[0][j]/gap;\n            }\n   \
    \         previous=shift;\n        }\n        if constexpr (std::floating_point<Field>)\n\
    \            for (const auto& row:weights_) for (const auto& x:row) check_finite(x);\n\
    \    }\n\n    std::size_t size() const noexcept { return weights_.front().size();\
    \ }\n    std::size_t max_order() const noexcept { return weights_.size()-1; }\n\
    \n    std::span<const Field> weights(std::size_t derivative) const {\n       \
    \ if (derivative>max_order()) throw std::out_of_range(\"finite-difference order\
    \ outside stencil\");\n        return weights_[derivative];\n    }\n\n    Field\
    \ apply(std::span<const Field> samples,std::size_t derivative) const {\n     \
    \   if (samples.size()!=size()) throw std::invalid_argument(\"finite-difference\
    \ sample count\");\n        const auto w=weights(derivative);\n        Field result{};\n\
    \        for (std::size_t i=0;i<size();++i) result=result+w[i]*samples[i];\n \
    \       return result;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/math/ModInt.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_fornberg_stencil.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ F=ModInt<998244353>;\nusing R=long double;\n\ntemplate<class T>\nT horner(const\
    \ std::vector<T>& c,T x) {\n    T answer{};\n    for (std::size_t i=c.size();i-->0;)\
    \ answer=answer*x+c[i];\n    return answer;\n}\n\ntemplate<class T>\nvoid differentiate(std::vector<T>&\
    \ c) {\n    for (std::size_t i=1;i<c.size();++i) c[i-1]=T(i)*c[i];\n    c.pop_back();\n\
    }\n\nint main() {\n    std::mt19937 rng(585634);\n    for (int z=0;z<2100;++z)\
    \ {\n        const std::size_t n=1+rng()%18,m=rng()%n;\n        std::vector<F>\
    \ nodes(n),coeff(n),samples(n);\n        for (std::size_t i=0;i<n;++i) nodes[i]=F(3*i+10+rng()%3);\n\
    \        std::shuffle(nodes.begin(),nodes.end(),rng);\n        const auto x=z%3?F(rng()):nodes[rng()%n];\n\
    \        for (auto& c:coeff) c=rng();\n        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]);\n\
    \        const FornbergStencil<F> st(nodes,x,m);\n        assert(st.size()==n&&st.max_order()==m);\n\
    \        for (std::size_t k=0;k<=m;++k) {\n            assert(st.apply(samples,k)==horner(coeff,x));\n\
    \            differentiate(coeff);\n        }\n    }\n    for (int z=0;z<1300;++z)\
    \ {\n        const std::size_t n=1+rng()%11,m=rng()%n;\n        const R center=(int(rng()%21)-10)*1024.L;\n\
    \        const R at=(int(rng()%49)-24)/16.L;\n        std::vector<R> nodes(n),coeff(n),samples(n);\n\
    \        for (std::size_t i=0;i<n;++i)\n            nodes[i]=center+(static_cast<R>(i)-static_cast<R>(n-1)/2)/3+static_cast<R>(rng()%3)/48;\n\
    \        std::shuffle(nodes.begin(),nodes.end(),rng);\n        for (auto& v:coeff)\
    \ v=(int(rng()%81)-40)/40.L;\n        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]-center);\n\
    \        const FornbergStencil<R> st(nodes,center+at,m);\n        for (std::size_t\
    \ k=0;k<=m;++k) {\n            const R estimate=st.apply(samples,k),want=horner(coeff,at);\n\
    \            assert(std::abs(estimate-want)<3e-7L*std::max(1.L,std::abs(want)));\n\
    \            differentiate(coeff);\n        }\n    }\n    const std::vector<R>\
    \ x{-1,0,1};\n    const FornbergStencil<R> centered(x,0,2);\n    assert(centered.weights(1)[0]==-0.5L&&centered.weights(1)[1]==0&&centered.weights(1)[2]==0.5L);\n\
    \    assert(centered.weights(2)[0]==1&&centered.weights(2)[1]==-2&&centered.weights(2)[2]==1);\n\
    \    for (const R scale:{1e-100L,1e100L}) {\n        std::vector<R> points,samples,quadratic;\n\
    \        for (int i=-7;i<=7;++i) {\n            const R x0=i*scale;\n        \
    \    points.push_back(x0);\n            samples.push_back(x0);\n            quadratic.push_back(x0*x0);\n\
    \        }\n        const FornbergStencil<R> scaled(points,0,2);\n        assert(std::abs(scaled.apply(samples,1)-1)<1e-10L);\n\
    \        assert(std::abs(scaled.apply(quadratic,2)-2)<1e-10L);\n    }\n    try\
    \ { (void)FornbergStencil<R>(std::vector<R>{0,0},0,1);assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)FornbergStencil<R>(x,0,3);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)centered.weights(3);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/math/FornbergStencil.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ F=ModInt<998244353>;\nusing R=long double;\n\ntemplate<class T>\nT horner(const\
    \ std::vector<T>& c,T x) {\n    T answer{};\n    for (std::size_t i=c.size();i-->0;)\
    \ answer=answer*x+c[i];\n    return answer;\n}\n\ntemplate<class T>\nvoid differentiate(std::vector<T>&\
    \ c) {\n    for (std::size_t i=1;i<c.size();++i) c[i-1]=T(i)*c[i];\n    c.pop_back();\n\
    }\n\nint main() {\n    std::mt19937 rng(585634);\n    for (int z=0;z<2100;++z)\
    \ {\n        const std::size_t n=1+rng()%18,m=rng()%n;\n        std::vector<F>\
    \ nodes(n),coeff(n),samples(n);\n        for (std::size_t i=0;i<n;++i) nodes[i]=F(3*i+10+rng()%3);\n\
    \        std::shuffle(nodes.begin(),nodes.end(),rng);\n        const auto x=z%3?F(rng()):nodes[rng()%n];\n\
    \        for (auto& c:coeff) c=rng();\n        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]);\n\
    \        const FornbergStencil<F> st(nodes,x,m);\n        assert(st.size()==n&&st.max_order()==m);\n\
    \        for (std::size_t k=0;k<=m;++k) {\n            assert(st.apply(samples,k)==horner(coeff,x));\n\
    \            differentiate(coeff);\n        }\n    }\n    for (int z=0;z<1300;++z)\
    \ {\n        const std::size_t n=1+rng()%11,m=rng()%n;\n        const R center=(int(rng()%21)-10)*1024.L;\n\
    \        const R at=(int(rng()%49)-24)/16.L;\n        std::vector<R> nodes(n),coeff(n),samples(n);\n\
    \        for (std::size_t i=0;i<n;++i)\n            nodes[i]=center+(static_cast<R>(i)-static_cast<R>(n-1)/2)/3+static_cast<R>(rng()%3)/48;\n\
    \        std::shuffle(nodes.begin(),nodes.end(),rng);\n        for (auto& v:coeff)\
    \ v=(int(rng()%81)-40)/40.L;\n        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]-center);\n\
    \        const FornbergStencil<R> st(nodes,center+at,m);\n        for (std::size_t\
    \ k=0;k<=m;++k) {\n            const R estimate=st.apply(samples,k),want=horner(coeff,at);\n\
    \            assert(std::abs(estimate-want)<3e-7L*std::max(1.L,std::abs(want)));\n\
    \            differentiate(coeff);\n        }\n    }\n    const std::vector<R>\
    \ x{-1,0,1};\n    const FornbergStencil<R> centered(x,0,2);\n    assert(centered.weights(1)[0]==-0.5L&&centered.weights(1)[1]==0&&centered.weights(1)[2]==0.5L);\n\
    \    assert(centered.weights(2)[0]==1&&centered.weights(2)[1]==-2&&centered.weights(2)[2]==1);\n\
    \    for (const R scale:{1e-100L,1e100L}) {\n        std::vector<R> points,samples,quadratic;\n\
    \        for (int i=-7;i<=7;++i) {\n            const R x0=i*scale;\n        \
    \    points.push_back(x0);\n            samples.push_back(x0);\n            quadratic.push_back(x0*x0);\n\
    \        }\n        const FornbergStencil<R> scaled(points,0,2);\n        assert(std::abs(scaled.apply(samples,1)-1)<1e-10L);\n\
    \        assert(std::abs(scaled.apply(quadratic,2)-2)<1e-10L);\n    }\n    try\
    \ { (void)FornbergStencil<R>(std::vector<R>{0,0},0,1);assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)FornbergStencil<R>(x,0,3);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)centered.weights(3);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/math/FornbergStencil.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_fornberg_stencil.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fornberg_stencil.cpp
layout: document
redirect_from:
- /library/tests/daily_fornberg_stencil.cpp
- /library/tests/daily_fornberg_stencil.cpp.html
title: tests/daily_fornberg_stencil.cpp
---
