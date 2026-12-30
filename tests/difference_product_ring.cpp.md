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
  bundledCode: "#line 1 \"tests/difference_product_ring.cpp\"\n// No inverse or raw-representation\
    \ API: arithmetic in Z/10403Z.\n#line 2 \"daily/fps/DifferenceProduct.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html\n#line\
    \ 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/PolynomialPointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 6 \"tests/difference_product_ring.cpp\"\n\
    #include <cstdlib>\n#include <iostream>\n#include <random>\n#line 11 \"tests/difference_product_ring.cpp\"\
    \n\nnamespace {\nconstexpr auto q=10403u; // 101 * 103\nstruct Ring {\n    Ring()=default;\n\
    \    explicit Ring(std::uint32_t x):value(x%q){}\n    std::uint32_t value=0;\n\
    \    bool operator==(const Ring&) const=default;\n    friend Ring operator+(Ring\
    \ a,Ring b){return Ring(a.value+b.value);}\n    friend Ring operator-(Ring a,Ring\
    \ b){return Ring(a.value+q-b.value);}\n    friend Ring operator*(Ring a,Ring b){return\
    \ Ring(a.value*b.value);}\n};\nint calls=0,cases=0;\nauto conv(std::span<const\
    \ Ring> a,std::span<const Ring> b){\n    ++calls;\n    std::vector<Ring> ans(a.size()+b.size()-1);\n\
    \    for(std::size_t i=0;i<a.size();++i)\n        for(std::size_t j=0;j<b.size();++j)\n\
    \            ans[i+j]=ans[i+j]+a[i]*b[j];\n    return ans;\n}\nvoid check(std::vector<std::uint32_t>\
    \ a){\n    std::uint64_t expected=1;\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=i+1;j<a.size();++j)\n            expected=expected*((a[i]+q-a[j])%q)%q;\n\
    \    std::vector<Ring> v;\n    for(auto x:a)v.emplace_back(x);\n    using namespace\
    \ eez::daily;\n    const auto z=Ring(0), one=Ring(1);\n    // Both entry points;\
    \ std::vector and span overload paths.\n    const auto ans=difference_product(v,z,one,conv).value;\n\
    \    auto tree=PolynomialPointTree<Ring,decltype(&conv)>(v,z,one,conv);\n    if(ans!=expected||tree.difference_product().value!=expected||\n\
    \       difference_product(std::span<const Ring>(v),z,one,conv).value!=expected)\
    \ {\n        std::cerr<<\"case \"<<cases<<\" length \"<<v.size()<<\" expected\
    \ \"<<expected<<\" but got \"<<ans<<\"\\n\";\n        std::exit(1);\n    }\n \
    \   const auto before=tree.product();\n    const auto expected_roots=tree.evaluate(before);\n\
    \    if(tree.difference_product().value!=expected||tree.product()!=before||\n\
    \       std::any_of(expected_roots.begin(),expected_roots.end(),[z](auto x){return\
    \ x!=z;}))\n        std::exit(2);\n    ++cases;\n}\n}\nint main(){\n    check({});check({1});check({0,1});check({0,101});check({0,101,103});check({4,4});\n\
    \    std::mt19937 rng(9503);\n    for(std::size_t n : {31,32,33,63,64,65,66,69,81,91,97,99,101}){\n\
    \        std::vector<std::uint32_t> v(n);\n        for(std::size_t i=0;i<n;++i)v[i]=static_cast<std::uint32_t>(i);\n\
    \        check(v);\n        if(n>70) {\n            v[70]=102; // zero divisor\
    \ enters only in cross pairs at root\n            check(v);\n        }\n     \
    \   for(int i=0;i<12;++i){\n            std::shuffle(v.begin(),v.end(),rng);\n\
    \            check(v);\n        }\n    }\n    if(!calls)return 3;\n    std::cout<<\"\
    PASS \"<<cases<<\" ring oracle cases, \"<<calls<<\" custom convolution calls\\\
    n\";\n}\n"
  code: "// No inverse or raw-representation API: arithmetic in Z/10403Z.\n#include\
    \ \"../daily/fps/DifferenceProduct.hpp\"\n#include \"../daily/fps/PolynomialPointTree.hpp\"\
    \n#include <algorithm>\n#include <cstdint>\n#include <cstdlib>\n#include <iostream>\n\
    #include <random>\n#include <span>\n#include <vector>\n\nnamespace {\nconstexpr\
    \ auto q=10403u; // 101 * 103\nstruct Ring {\n    Ring()=default;\n    explicit\
    \ Ring(std::uint32_t x):value(x%q){}\n    std::uint32_t value=0;\n    bool operator==(const\
    \ Ring&) const=default;\n    friend Ring operator+(Ring a,Ring b){return Ring(a.value+b.value);}\n\
    \    friend Ring operator-(Ring a,Ring b){return Ring(a.value+q-b.value);}\n \
    \   friend Ring operator*(Ring a,Ring b){return Ring(a.value*b.value);}\n};\n\
    int calls=0,cases=0;\nauto conv(std::span<const Ring> a,std::span<const Ring>\
    \ b){\n    ++calls;\n    std::vector<Ring> ans(a.size()+b.size()-1);\n    for(std::size_t\
    \ i=0;i<a.size();++i)\n        for(std::size_t j=0;j<b.size();++j)\n         \
    \   ans[i+j]=ans[i+j]+a[i]*b[j];\n    return ans;\n}\nvoid check(std::vector<std::uint32_t>\
    \ a){\n    std::uint64_t expected=1;\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=i+1;j<a.size();++j)\n            expected=expected*((a[i]+q-a[j])%q)%q;\n\
    \    std::vector<Ring> v;\n    for(auto x:a)v.emplace_back(x);\n    using namespace\
    \ eez::daily;\n    const auto z=Ring(0), one=Ring(1);\n    // Both entry points;\
    \ std::vector and span overload paths.\n    const auto ans=difference_product(v,z,one,conv).value;\n\
    \    auto tree=PolynomialPointTree<Ring,decltype(&conv)>(v,z,one,conv);\n    if(ans!=expected||tree.difference_product().value!=expected||\n\
    \       difference_product(std::span<const Ring>(v),z,one,conv).value!=expected)\
    \ {\n        std::cerr<<\"case \"<<cases<<\" length \"<<v.size()<<\" expected\
    \ \"<<expected<<\" but got \"<<ans<<\"\\n\";\n        std::exit(1);\n    }\n \
    \   const auto before=tree.product();\n    const auto expected_roots=tree.evaluate(before);\n\
    \    if(tree.difference_product().value!=expected||tree.product()!=before||\n\
    \       std::any_of(expected_roots.begin(),expected_roots.end(),[z](auto x){return\
    \ x!=z;}))\n        std::exit(2);\n    ++cases;\n}\n}\nint main(){\n    check({});check({1});check({0,1});check({0,101});check({0,101,103});check({4,4});\n\
    \    std::mt19937 rng(9503);\n    for(std::size_t n : {31,32,33,63,64,65,66,69,81,91,97,99,101}){\n\
    \        std::vector<std::uint32_t> v(n);\n        for(std::size_t i=0;i<n;++i)v[i]=static_cast<std::uint32_t>(i);\n\
    \        check(v);\n        if(n>70) {\n            v[70]=102; // zero divisor\
    \ enters only in cross pairs at root\n            check(v);\n        }\n     \
    \   for(int i=0;i<12;++i){\n            std::shuffle(v.begin(),v.end(),rng);\n\
    \            check(v);\n        }\n    }\n    if(!calls)return 3;\n    std::cout<<\"\
    PASS \"<<cases<<\" ring oracle cases, \"<<calls<<\" custom convolution calls\\\
    n\";\n}\n"
  dependsOn:
  - daily/fps/DifferenceProduct.hpp
  - daily/convolution/ntt998.hpp
  - daily/fps/PolynomialPointTree.hpp
  isVerificationFile: false
  path: tests/difference_product_ring.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/difference_product_ring.cpp
layout: document
redirect_from:
- /library/tests/difference_product_ring.cpp
- /library/tests/difference_product_ring.cpp.html
title: tests/difference_product_ring.cpp
---
