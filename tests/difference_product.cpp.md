---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps/DifferenceProduct.hpp
    title: "\u6DFB\u5B57\u9806\u3092\u4FDD\u3063\u305F\u5168\u30DA\u30A2\u306E\u5DEE\
      \u306E\u7A4D (Difference Product)"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PolynomialPointTree.hpp
    title: "\u591A\u9805\u5F0F\u306E\u7A4D\u6728\uFF08Product Tree\uFF09\u306B\u3088\
      \u308B\u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/difference_product.cpp\"\n// Independent oracles for\
    \ Difference Product proposal  #1417.\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/DifferenceProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html\n\
    #line 2 \"daily/fps/PolynomialPointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
    // Product tree for multipoint evaluation and interpolation.\n#line 8 \"daily/fps/PolynomialPointTree.hpp\"\
    \n#include <utility>\n#line 10 \"daily/fps/PolynomialPointTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace polynomial_point_tree_detail {\n\ninline constexpr std::size_t\
    \ direct_pair_cutoff = 32;\n\ntemplate<class T>\nT difference_product_naive(std::span<const\
    \ T> a, T result) {\n    for (std::size_t i = 0; i < a.size(); ++i)\n        for\
    \ (std::size_t j = i + 1; j < a.size(); ++j)\n            result = result * (a[i]\
    \ - a[j]);\n    return result;\n}\n\n} // namespace polynomial_point_tree_detail\n\
    \ntemplate<class T, class Convolve>\nclass PolynomialPointTree {\n    using Poly\
    \ = std::vector<T>;\n    using Span = std::span<const T>;\n    using Size = std::size_t;\n\
    \    static constexpr Size cutoff = 32;\n\n    Poly points_;\n    T zero_, one_;\n\
    \    Convolve convolve_;\n    std::vector<Poly> tree_;\n\n    Poly multiply(Span\
    \ a, Span b) const {\n        if (a.empty() || b.empty()) return {};\n       \
    \ if (std::min(a.size(), b.size()) > cutoff) {\n            Poly c = convolve_(a,\
    \ b);\n            if (c.size() != a.size() + b.size() - 1)\n                throw\
    \ std::length_error(\"invalid point-tree convolution length\");\n            return\
    \ c;\n        }\n        Poly c(a.size() + b.size() - 1, zero_);\n        for\
    \ (Size i = 0; i < a.size(); ++i)\n            for (Size j = 0; j < b.size();\
    \ ++j)\n                c[i + j] = c[i + j] + a[i] * b[j];\n        return c;\n\
    \    }\n\n    void build(Size v, Size l, Size r) {\n        if (r - l == 1) {\n\
    \            tree_[v] = {zero_ - points_[l], one_};\n            return;\n   \
    \     }\n        const Size m = l + (r - l) / 2;\n        build(2 * v, l, m);\n\
    \        build(2 * v + 1, m, r);\n        tree_[v] = multiply(tree_[2 * v], tree_[2\
    \ * v + 1]);\n    }\n\n    Poly remainder(Span f, Span g) const {\n        if\
    \ (f.size() < g.size()) return Poly(f.begin(), f.end());\n        const Size d\
    \ = g.size() - 1, qn = f.size() - d;\n        if (std::min(d, qn) <= cutoff) {\n\
    \            Poly a(f.begin(), f.end());\n            for (Size k = qn; k-- >\
    \ 0;)\n                for (Size j = 0; j < d; ++j)\n                    a[k +\
    \ j] = a[k + j] - a[k + d] * g[j];\n            a.resize(d, zero_);\n        \
    \    return a;\n        }\n\n        // Reverse the monic divisor, then compute\
    \ its reciprocal modulo X^qn.\n        const Size gn = std::min(g.size(), qn);\n\
    \        Poly rev(g.rbegin(), g.rbegin() + gn), h{one_};\n        while (h.size()\
    \ < qn) {\n            const Size k = h.size() + std::min(h.size(), qn - h.size());\n\
    \            Poly e = multiply(Span(rev).first(std::min(k, gn)), h);\n       \
    \     e.resize(k, zero_);\n            for (T& x : e) x = zero_ - x;\n       \
    \     e[0] = e[0] + one_ + one_;\n            h = multiply(h, e);\n          \
    \  h.resize(k, zero_);\n        }\n        Poly top(f.rbegin(), f.rbegin() + qn);\n\
    \        Poly q = multiply(top, h);\n        q.resize(qn, zero_);\n        std::reverse(q.begin(),\
    \ q.end());\n        Poly a = multiply(q, g.first(d));\n        a.resize(d, zero_);\n\
    \        for (Size i = 0; i < d; ++i) a[i] = f[i] - a[i];\n        return a;\n\
    \    }\n\n    void evaluate_at(Size v, Size l, Size r, Span f, Poly& out) const\
    \ {\n        if (r - l <= cutoff) {\n            for (Size i = l; i < r; ++i)\
    \ {\n                T acc = zero_;\n                for (Size j = f.size(); j--\
    \ > 0;) acc = acc * points_[i] + f[j];\n                out[i] = acc;\n      \
    \      }\n            return;\n        }\n        const Size m = l + (r - l) /\
    \ 2;\n        evaluate_at(2 * v, l, m, remainder(f, tree_[2 * v]), out);\n   \
    \     evaluate_at(2 * v + 1, m, r, remainder(f, tree_[2 * v + 1]), out);\n   \
    \ }\n\n    T difference_product_at(Size v, Size l, Size r, Poly& values) const\
    \ {\n        if (r - l <= polynomial_point_tree_detail::direct_pair_cutoff)\n\
    \            return polynomial_point_tree_detail::difference_product_naive(Span(points_).subspan(l,\
    \ r - l), one_);\n        const Size m = l + (r - l) / 2;\n        T left = difference_product_at(2\
    \ * v, l, m, values);\n        if (left == zero_) return zero_;\n        T right\
    \ = difference_product_at(2 * v + 1, m, r, values);\n        T result = left *\
    \ right;\n        if (result == zero_) return zero_;\n        // At each left\
    \ point, the right product contributes all cross pairs.\n        evaluate_at(2\
    \ * v, l, m, remainder(tree_[2 * v + 1], tree_[2 * v]), values);\n        for\
    \ (Size i = l; i < m; ++i) result = result * values[i];\n        return result;\n\
    \    }\n\n    Poly recover(Size v, Size l, Size r, Span weights) const {\n   \
    \     if (r - l == 1) return Poly{weights[l]};\n        const Size m = l + (r\
    \ - l) / 2;\n        Poly a = multiply(recover(2 * v, l, m, weights), tree_[2\
    \ * v + 1]);\n        Poly b = multiply(recover(2 * v + 1, m, r, weights), tree_[2\
    \ * v]);\n        for (Size i = 0; i < a.size(); ++i) a[i] = a[i] + b[i];\n  \
    \      return a;\n    }\n\npublic:\n    PolynomialPointTree(Span points, T zero,\
    \ T one, Convolve convolve)\n        : points_(points.begin(), points.end()),\
    \ zero_(std::move(zero)),\n          one_(std::move(one)), convolve_(std::move(convolve))\
    \ {\n        if (points_.size() > tree_.max_size() / 4)\n            throw std::length_error(\"\
    too many polynomial points\");\n        if (!points_.empty()) {\n            tree_.resize(4\
    \ * points_.size());\n            build(1, 0, points_.size());\n        }\n  \
    \  }\n\n    Size size() const { return points_.size(); }\n\n    Poly product()\
    \ const { return size() ? tree_[1] : Poly{one_}; }\n\n    // Ordered product of\
    \ (points[i] - points[j]) over i < j.\n    T difference_product() const {\n  \
    \      if (size() < 2) return one_;\n        Poly values(size(), zero_);\n   \
    \     return difference_product_at(1, 0, size(), values);\n    }\n\n    // sum_i\
    \ w[i] product_{j!=i} (X - points[j]), including repeated points.\n    Poly weighted_sum(Span\
    \ w) const {\n        if (w.size() != size()) throw std::invalid_argument(\"wrong\
    \ number of weights\");\n        return size() ? recover(1, 0, size(), w) : Poly{};\n\
    \    }\n\n    Poly evaluate(Span coefficients) const {\n        Poly out(size(),\
    \ zero_);\n        if (size() <= cutoff) {\n            if (size()) evaluate_at(1,\
    \ 0, size(), coefficients, out);\n        } else {\n            evaluate_at(1,\
    \ 0, size(), remainder(coefficients, tree_[1]), out);\n        }\n        return\
    \ out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span values,\
    \ Inverse inverse) const {\n        if (values.size() != size()) throw std::invalid_argument(\"\
    wrong number of values\");\n        if (!size()) return {};\n        Poly derivative(size(),\
    \ zero_), prefix(size() + 1, one_);\n        T i = one_;\n        for (Size j\
    \ = 1; j <= size(); ++j, i = i + one_)\n            derivative[j - 1] = tree_[1][j]\
    \ * i;\n        Poly weights = evaluate(derivative);\n        for (Size j = 0;\
    \ j < size(); ++j) {\n            if (weights[j] == zero_) throw std::invalid_argument(\"\
    interpolation needs distinct points\");\n            prefix[j + 1] = prefix[j]\
    \ * weights[j];\n        }\n        T inv = inverse(prefix.back());\n        for\
    \ (Size j = size(); j-- > 0;) {\n            T next = inv * weights[j];\n    \
    \        weights[j] = values[j] * prefix[j] * inv;\n            inv = next;\n\
    \        }\n        return recover(1, 0, size(), weights);\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 6 \"daily/fps/DifferenceProduct.hpp\"\n#include\
    \ <type_traits>\n#line 8 \"daily/fps/DifferenceProduct.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Product of (points[i] - points[j]) for i < j, in the original order.\n\
    template<class T, class Convolve>\nT difference_product(std::type_identity_t<std::span<const\
    \ T>> points,\n                     T zero, T one, Convolve convolve) {\n    if\
    \ (points.size() <= polynomial_point_tree_detail::direct_pair_cutoff)\n      \
    \  return polynomial_point_tree_detail::difference_product_naive(points, std::move(one));\n\
    \    return PolynomialPointTree<T, Convolve>(points, std::move(zero), std::move(one),\n\
    \                                           std::move(convolve)).difference_product();\n\
    }\n\ninline ntt998::mint difference_product(std::span<const ntt998::mint> points)\
    \ {\n    return difference_product(points, ntt998::mint(0), ntt998::mint(1), ntt998::convolution);\n\
    }\n\n} // namespace eez::daily\n#line 5 \"tests/difference_product.cpp\"\n#include\
    \ <array>\n#line 7 \"tests/difference_product.cpp\"\n#include <cstdio>\n#include\
    \ <cstdlib>\n#include <numeric>\n#include <random>\n#include <string_view>\n#line\
    \ 14 \"tests/difference_product.cpp\"\n\nnamespace {\nusing Mint=eez::daily::ntt998::mint;\n\
    using Word=std::uint64_t;\nconstexpr Word p=998244353;\nWord mul(Word a,Word b){return\
    \ a*b%p;}\nWord neg(Word a){return a?p-a:0;}\nWord pow(Word a,Word n){\n    Word\
    \ b=1;\n    for(;n;n>>=1,a=mul(a,a))if(n&1)b=mul(a,b);\n    return b;\n}\nWord\
    \ brute(const std::vector<Word>& a){\n    Word ans=1;\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=i+1;j<a.size();++j)\n            ans=mul(ans,(a[i]+p-a[j])%p);\n\
    \    return ans;\n}\n// Gap k occurs n-k times: product = (-d)^(n choose 2) *\
    \ product k!.\nWord ap(std::size_t n, Word d) {\n    if (n < 2) return 1;\n  \
    \  Word fac=1, ans=1;\n    for(Word i=1;i<n;++i){\n        fac=mul(fac,i);\n \
    \       ans=mul(ans,fac);\n    }\n    return mul(ans,pow(neg(d),Word(n)*(n-1)/2));\n\
    }\n// g^i - g^j = g^i (1-g^(j-i)); sum_{i<j} i = n choose 3.\nWord gp(std::size_t\
    \ n, Word g){\n    Word ans=1, powers=1, factors=1;\n    for(Word k=1;k<n;++k)\
    \ {\n        powers=mul(powers,g);\n        factors=mul(factors,(1+p-powers)%p);\n\
    \        ans=mul(ans,factors);\n    }\n    return n<3?ans:mul(ans,pow(g,Word(n)*(n-1)*(n-2)/6));\n\
    }\nbool odd_permutation(const std::vector<std::size_t>& order) {\n    bool odd=false;\n\
    \    std::vector<bool> visited(order.size());\n    for(std::size_t i=0;i<order.size();++i)\
    \ {\n        if(visited[i]) continue;\n        for(std::size_t j=i;!visited[j];j=order[j])\
    \ {\n            if(j!=i)odd=!odd;\n            visited[j]=true;\n        }\n\
    \    }\n    return odd;\n}\nstd::size_t checks=0;\nvoid check(const std::vector<Word>&\
    \ a,Word expected,std::string_view label){\n    const auto input=std::vector<Mint>(a.begin(),\
    \ a.end());\n    auto candidate=eez::daily::difference_product(input).val();\n\
    \    if(candidate!=expected) {\n        std::fprintf(stderr,\"%.*s n=%zu check=%zu\
    \ got=%lu expected=%lu\\n\",\n              static_cast<int>(label.size()),label.data(),a.size(),checks,\n\
    \              static_cast<unsigned long>(candidate),static_cast<unsigned long>(expected));\n\
    \        std::exit(1);\n    }\n    ++checks;\n}\nvoid short_cases(){\n    constexpr\
    \ std::array<Word,4> values{0,1,p-1, (p+1)/2};\n    for(std::size_t n=0, count=1;n<=7;++n,count*=values.size())\
    \ {\n        for(std::size_t k=0;k<count;++k){\n            std::vector<Word>\
    \ a(n);\n            for(std::size_t j=0, m=k;j<n;++j,m/=values.size())a[j]=values[m%values.size()];\n\
    \            check(a,brute(a),\"exhaustive\");\n        }\n    }\n    const std::vector<Word>\
    \ normalize={1,1+p,p-1};\n    check(normalize,0,\"distinct integer inputs normalize\
    \ to same residue\");\n    std::mt19937_64 rng(0x436D49250919ull);\n    constexpr\
    \ std::array<std::size_t,33> sizes={0,1,2,3,7,8,9,15,16,17,30,31,32,33,\n    \
    \      47,63,64,65,95,96,97,127,128,129,255,256,257,511,512,513,1023,1024,1025};\n\
    \    for(auto n:sizes) {\n        for(int t=0;t<18;++t){\n            std::vector<Word>\
    \ a(n);\n            for(std::size_t i=0;i<n;++i)a[i]=rng()%p;\n            if(n>1\
    \ && t%7==0)a[n-1]=a[n/2-1];\n            check(a,brute(a),\"cutoffs and power-of-two\
    \ boundaries\");\n            if(n>1 && t%4==0){\n                std::swap(a[0],a[n-1]);\n\
    \                check(a,brute(a),\"one swap\");\n            }\n        }\n \
    \   }\n    std::vector<Word> a(32769);\n    for(std::size_t i=0;i<a.size();++i)a[i]=rng()%p;\n\
    \    a.back()=a.front();\n    check(a,0,\"one induced collision\");\n}\nvoid limit_cases(){\n\
    \    std::vector<Word> a(1u<<17);\n    check(a,0,\"upper limit constant input\"\
    );\n    const std::size_t n=a.size();\n    std::mt19937_64 rng(658967);\n    const\
    \ Word step=901993575, shift=319800164;\n    for(std::size_t i=0;i<n;++i)a[i]=(shift+i*step)%p;\n\
    \    check(a,ap(n,step),\"upper limit wrapped arithmetic progression\");\n   \
    \ std::vector<std::size_t> perm(n);\n    std::iota(perm.begin(),perm.end(),std::size_t(0));\n\
    \    std::shuffle(perm.begin(),perm.end(),rng);\n    const bool odd=odd_permutation(perm);\n\
    \    const auto previous=a;\n    for(std::size_t i=0;i<n;++i)a[i]=previous[perm[i]];\n\
    \    check(a,odd?neg(ap(n,step)):ap(n,step),\"upper limit permuted AP\");\n  \
    \  std::swap(a[1],a[n-1]);\n    check(a,odd?ap(n,step):neg(ap(n,step)),\"upper\
    \ limit one swap after permuting AP\");\n    // A non-power-of-two count, with\
    \ an odd number of pairs.\n    a.assign(previous.begin(),previous.end()-1);\n\
    \    std::reverse(a.begin(),a.end());\n    const Word size=a.size();\n    const\
    \ auto v=ap(size,step);\n    check(a,(size*(size-1)/2)%2?neg(v):v,\"near upper\
    \ limit reversed AP\");\n    a.resize(n);\n    a[0]=1;\n    for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],3);\n\
    \    const auto geometric=gp(n,3);\n    if (!geometric) std::abort();\n    check(a,geometric,\"\
    upper limit geometric sequence\");\n    const auto unity=pow(3,(p-1)/static_cast<Word>(n));\n\
    \    if (pow(unity,n)!=1 || pow(unity,n/2)==1) std::abort();\n    a[0]=1;\n  \
    \  for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],unity);\n    check(a,gp(n,unity),\"\
    upper limit full group of N-th roots\");\n    a[n-1]=a[111];\n    check(a,0,\"\
    upper limit one duplicate in distinct input\");\n}\n}\nint main(int argc,char**\
    \ argv){\n    const bool onlymax=argc>1 && std::string_view(argv[1])==\"max\"\
    ;\n    const bool onlysmall=argc>1 && std::string_view(argv[1])==\"small\";\n\
    \    if(!onlymax)short_cases();\n    if(!onlysmall)limit_cases();\n    std::printf(\"\
    PASS %zu independent check%s\\n\",checks,checks==1?\"\":\"s\");\n}\n"
  code: "// Independent oracles for Difference Product proposal  #1417.\n#include\
    \ \"../daily/convolution/ntt998.hpp\"\n#include \"../daily/fps/DifferenceProduct.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstdint>\n#include <cstdio>\n\
    #include <cstdlib>\n#include <numeric>\n#include <random>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace {\nusing Mint=eez::daily::ntt998::mint;\n\
    using Word=std::uint64_t;\nconstexpr Word p=998244353;\nWord mul(Word a,Word b){return\
    \ a*b%p;}\nWord neg(Word a){return a?p-a:0;}\nWord pow(Word a,Word n){\n    Word\
    \ b=1;\n    for(;n;n>>=1,a=mul(a,a))if(n&1)b=mul(a,b);\n    return b;\n}\nWord\
    \ brute(const std::vector<Word>& a){\n    Word ans=1;\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=i+1;j<a.size();++j)\n            ans=mul(ans,(a[i]+p-a[j])%p);\n\
    \    return ans;\n}\n// Gap k occurs n-k times: product = (-d)^(n choose 2) *\
    \ product k!.\nWord ap(std::size_t n, Word d) {\n    if (n < 2) return 1;\n  \
    \  Word fac=1, ans=1;\n    for(Word i=1;i<n;++i){\n        fac=mul(fac,i);\n \
    \       ans=mul(ans,fac);\n    }\n    return mul(ans,pow(neg(d),Word(n)*(n-1)/2));\n\
    }\n// g^i - g^j = g^i (1-g^(j-i)); sum_{i<j} i = n choose 3.\nWord gp(std::size_t\
    \ n, Word g){\n    Word ans=1, powers=1, factors=1;\n    for(Word k=1;k<n;++k)\
    \ {\n        powers=mul(powers,g);\n        factors=mul(factors,(1+p-powers)%p);\n\
    \        ans=mul(ans,factors);\n    }\n    return n<3?ans:mul(ans,pow(g,Word(n)*(n-1)*(n-2)/6));\n\
    }\nbool odd_permutation(const std::vector<std::size_t>& order) {\n    bool odd=false;\n\
    \    std::vector<bool> visited(order.size());\n    for(std::size_t i=0;i<order.size();++i)\
    \ {\n        if(visited[i]) continue;\n        for(std::size_t j=i;!visited[j];j=order[j])\
    \ {\n            if(j!=i)odd=!odd;\n            visited[j]=true;\n        }\n\
    \    }\n    return odd;\n}\nstd::size_t checks=0;\nvoid check(const std::vector<Word>&\
    \ a,Word expected,std::string_view label){\n    const auto input=std::vector<Mint>(a.begin(),\
    \ a.end());\n    auto candidate=eez::daily::difference_product(input).val();\n\
    \    if(candidate!=expected) {\n        std::fprintf(stderr,\"%.*s n=%zu check=%zu\
    \ got=%lu expected=%lu\\n\",\n              static_cast<int>(label.size()),label.data(),a.size(),checks,\n\
    \              static_cast<unsigned long>(candidate),static_cast<unsigned long>(expected));\n\
    \        std::exit(1);\n    }\n    ++checks;\n}\nvoid short_cases(){\n    constexpr\
    \ std::array<Word,4> values{0,1,p-1, (p+1)/2};\n    for(std::size_t n=0, count=1;n<=7;++n,count*=values.size())\
    \ {\n        for(std::size_t k=0;k<count;++k){\n            std::vector<Word>\
    \ a(n);\n            for(std::size_t j=0, m=k;j<n;++j,m/=values.size())a[j]=values[m%values.size()];\n\
    \            check(a,brute(a),\"exhaustive\");\n        }\n    }\n    const std::vector<Word>\
    \ normalize={1,1+p,p-1};\n    check(normalize,0,\"distinct integer inputs normalize\
    \ to same residue\");\n    std::mt19937_64 rng(0x436D49250919ull);\n    constexpr\
    \ std::array<std::size_t,33> sizes={0,1,2,3,7,8,9,15,16,17,30,31,32,33,\n    \
    \      47,63,64,65,95,96,97,127,128,129,255,256,257,511,512,513,1023,1024,1025};\n\
    \    for(auto n:sizes) {\n        for(int t=0;t<18;++t){\n            std::vector<Word>\
    \ a(n);\n            for(std::size_t i=0;i<n;++i)a[i]=rng()%p;\n            if(n>1\
    \ && t%7==0)a[n-1]=a[n/2-1];\n            check(a,brute(a),\"cutoffs and power-of-two\
    \ boundaries\");\n            if(n>1 && t%4==0){\n                std::swap(a[0],a[n-1]);\n\
    \                check(a,brute(a),\"one swap\");\n            }\n        }\n \
    \   }\n    std::vector<Word> a(32769);\n    for(std::size_t i=0;i<a.size();++i)a[i]=rng()%p;\n\
    \    a.back()=a.front();\n    check(a,0,\"one induced collision\");\n}\nvoid limit_cases(){\n\
    \    std::vector<Word> a(1u<<17);\n    check(a,0,\"upper limit constant input\"\
    );\n    const std::size_t n=a.size();\n    std::mt19937_64 rng(658967);\n    const\
    \ Word step=901993575, shift=319800164;\n    for(std::size_t i=0;i<n;++i)a[i]=(shift+i*step)%p;\n\
    \    check(a,ap(n,step),\"upper limit wrapped arithmetic progression\");\n   \
    \ std::vector<std::size_t> perm(n);\n    std::iota(perm.begin(),perm.end(),std::size_t(0));\n\
    \    std::shuffle(perm.begin(),perm.end(),rng);\n    const bool odd=odd_permutation(perm);\n\
    \    const auto previous=a;\n    for(std::size_t i=0;i<n;++i)a[i]=previous[perm[i]];\n\
    \    check(a,odd?neg(ap(n,step)):ap(n,step),\"upper limit permuted AP\");\n  \
    \  std::swap(a[1],a[n-1]);\n    check(a,odd?ap(n,step):neg(ap(n,step)),\"upper\
    \ limit one swap after permuting AP\");\n    // A non-power-of-two count, with\
    \ an odd number of pairs.\n    a.assign(previous.begin(),previous.end()-1);\n\
    \    std::reverse(a.begin(),a.end());\n    const Word size=a.size();\n    const\
    \ auto v=ap(size,step);\n    check(a,(size*(size-1)/2)%2?neg(v):v,\"near upper\
    \ limit reversed AP\");\n    a.resize(n);\n    a[0]=1;\n    for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],3);\n\
    \    const auto geometric=gp(n,3);\n    if (!geometric) std::abort();\n    check(a,geometric,\"\
    upper limit geometric sequence\");\n    const auto unity=pow(3,(p-1)/static_cast<Word>(n));\n\
    \    if (pow(unity,n)!=1 || pow(unity,n/2)==1) std::abort();\n    a[0]=1;\n  \
    \  for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],unity);\n    check(a,gp(n,unity),\"\
    upper limit full group of N-th roots\");\n    a[n-1]=a[111];\n    check(a,0,\"\
    upper limit one duplicate in distinct input\");\n}\n}\nint main(int argc,char**\
    \ argv){\n    const bool onlymax=argc>1 && std::string_view(argv[1])==\"max\"\
    ;\n    const bool onlysmall=argc>1 && std::string_view(argv[1])==\"small\";\n\
    \    if(!onlymax)short_cases();\n    if(!onlysmall)limit_cases();\n    std::printf(\"\
    PASS %zu independent check%s\\n\",checks,checks==1?\"\":\"s\");\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/DifferenceProduct.hpp
  - daily/fps/PolynomialPointTree.hpp
  isVerificationFile: false
  path: tests/difference_product.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/difference_product.cpp
layout: document
redirect_from:
- /library/tests/difference_product.cpp
- /library/tests/difference_product.cpp.html
title: tests/difference_product.cpp
---
