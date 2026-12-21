---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/PolyEuclid.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9AD8\u901F\u9664\u7B97\u30FB\u62E1\u5F35 gcd\u30FB\
      \u6709\u7406\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/division_of_polynomials
    links:
    - https://judge.yosupo.jp/problem/division_of_polynomials
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/division_of_polynomials\"\n\
    #line 2 \"fast/fps/PolyEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Exact field,\
    \ low coefficient first, empty zero. Conv(a,b) is an ordinary\n// full linear\
    \ convolution (not a cyclic or truncated product).\ntemplate<class F, class Conv>\n\
    class PolyEuclid {\npublic:\n    using Poly = std::vector<F>;\n    struct Bezout\
    \ { Poly gcd, x, y; };\nprivate:\n    struct Mat { Poly a, b, c, d; };\n    Conv\
    \ conv_;\n\n    static int len(const Poly& a) { return int(a.size()); }\n    static\
    \ void trim(Poly& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n    static void normalize(Poly& a) {\n        if (a.size() > INT_MAX/16)\
    \ throw std::length_error(\"PolyEuclid: size\");\n        trim(a);\n    }\n  \
    \  static void scale(Poly& a, F k) {\n        for (auto& x : a) x = x*k;\n   \
    \ }\n    static Poly sub(Poly a, const Poly& b) {\n        if (a.size() < b.size())\
    \ a.resize(b.size(), F(0));\n        for (int i = 0; i < len(b); ++i) a[i] = a[i]\
    \ - b[i];\n        trim(a);\n        return a;\n    }\n    static Poly add(Poly\
    \ a, const Poly& b) {\n        if (a.size() < b.size()) a.resize(b.size(), F(0));\n\
    \        for (int i = 0; i < len(b); ++i) a[i] = a[i] + b[i];\n        trim(a);\n\
    \        return a;\n    }\n    Poly product(const Poly& a, const Poly& b) const\
    \ {\n        if (a.empty() || b.empty()) return {};\n        if (std::min(len(a),\
    \ len(b)) <= 24) {\n            Poly c(a.size()+b.size()-1,F(0));\n          \
    \  for (int i = 0; i < len(a); ++i)\n                for (int j = 0; j < len(b);\
    \ ++j)\n                    c[i+j] = c[i+j] + a[i]*b[j];\n            return c;\n\
    \        }\n        Poly c = conv_(a,b);\n        if (c.size() != a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"PolyEuclid: convolution length\");\n\
    \        return c;\n    }\n    Poly reciprocal(const Poly& a, int count) const\
    \ {\n        Poly b{a[0].inv()};\n        for (int k = 1; k < count; k *= 2) {\n\
    \            int l = std::min(2*k,count);\n            Poly part(a.begin(),a.begin()+std::min(len(a),l));\n\
    \            Poly t = product(part,b);\n            t.resize(l,F(0));\n      \
    \      t.erase(t.begin(),t.begin()+k);\n            t = product(b,t);\n      \
    \      b.resize(l,F(0));\n            for (int i = k; i < l; ++i) b[i] = F(0)\
    \ - t[i-k];\n        }\n        return b;\n    }\n    std::pair<Poly,Poly> divmod(Poly\
    \ a, const Poly& b) const {\n        if (len(a) < len(b)) return {Poly{},std::move(a)};\n\
    \        int m = len(a)-len(b)+1;\n        Poly q;\n        if (std::min(m,len(b))\
    \ <= 48) {\n            F z = b.back().inv();\n            q.resize(m,F(0));\n\
    \            for (int i = m-1; i >= 0; --i) {\n                F k = a[i+len(b)-1]*z;\n\
    \                q[i] = k;\n                for (int j = 0; j < len(b); ++j) a[i+j]\
    \ = a[i+j] - b[j]*k;\n            }\n        } else {\n            Poly x(a.rbegin(),a.rbegin()+m);\n\
    \            Poly y(b.rbegin(),b.rbegin()+std::min(m,len(b)));\n            q\
    \ = product(x,reciprocal(y,m));\n            q.resize(m,F(0));\n            std::reverse(q.begin(),q.end());\n\
    \            Poly t = product(q,b);\n            for (int i = 0; i < len(b)-1;\
    \ ++i) a[i] = a[i] - t[i];\n        }\n        a.resize(b.size()-1,F(0));\n  \
    \      trim(a);\n        return {std::move(q),std::move(a)};\n    }\n\n    static\
    \ Mat identity() { return {Poly{F(1)}, {}, {}, Poly{F(1)}}; }\n    Poly dot(const\
    \ Poly& a, const Poly& b, const Poly& u, const Poly& v) const {\n        return\
    \ add(product(a,u),product(b,v));\n    }\n    void step(Mat& h, const Poly& q)\
    \ const {\n        h.a = sub(std::move(h.a),product(q,h.c));\n        h.b = sub(std::move(h.b),product(q,h.d));\n\
    \        h.a.swap(h.c);\n        h.b.swap(h.d);\n    }\n    Mat compose(const\
    \ Mat& l, const Mat& r) const {\n        return {dot(l.a,l.b,r.a,r.c),dot(l.a,l.b,r.b,r.d),\n\
    \                dot(l.c,l.d,r.a,r.c),dot(l.c,l.d,r.b,r.d)};\n    }\n    // Product\
    \ of Euclidean steps up to the first second remainder below h.\n    // While its\
    \ divisor has degree >= h the accumulated row degrees\n    // are <= n-h, so coefficients\
    \ of degree < 2h-n cannot affect a step.\n    Mat reduce(const Poly& a, const\
    \ Poly& b, int h) const {\n        if (len(b) <= h) return identity();\n     \
    \   int n = len(a)-1, discard = 2*h-n;\n        if (discard > 0) {\n         \
    \   Poly u(a.begin()+discard,a.end()), v(b.begin()+discard,b.end());\n       \
    \     return reduce(u,v,h-discard);\n        }\n        if (n <= 96) {\n     \
    \       Mat t = identity();\n            Poly u = a, v = b;\n            while\
    \ (len(v) > h) {\n                auto [q,r] = divmod(std::move(u),v);\n     \
    \           step(t,q);\n                u = std::move(v);\n                v =\
    \ std::move(r);\n            }\n            return t;\n        }\n        int\
    \ mid = (n+h+1)/2;\n        Mat t = reduce(a,b,mid);\n        Poly u = dot(t.a,t.b,a,b),\
    \ v = dot(t.c,t.d,a,b);\n        if (len(v) <= h) return t;\n        auto [q,r]\
    \ = divmod(std::move(u),v);\n        step(t,q);\n        if (len(r) <= h) return\
    \ t;\n        return compose(reduce(v,r,h),t);\n    }\n\npublic:\n    explicit\
    \ PolyEuclid(Conv conv) : conv_(std::move(conv)) {}\n    std::pair<Poly,Poly>\
    \ divide(Poly a, Poly b) const {\n        normalize(a);\n        normalize(b);\n\
    \        if (b.empty()) throw std::invalid_argument(\"PolyEuclid: zero divisor\"\
    );\n        return divmod(std::move(a),b);\n    }\n    Bezout extended(Poly a,\
    \ Poly b) const {\n        normalize(a);\n        normalize(b);\n        bool\
    \ swapped = len(a) < len(b);\n        if (swapped) a.swap(b);\n        if (a.empty())\
    \ return {};\n        Mat t = reduce(a,b,0);\n        Poly g = dot(t.a,t.b,a,b);\n\
    \        F z = g.back().inv();\n        scale(g,z);\n        scale(t.a,z);\n \
    \       scale(t.b,z);\n        if (swapped) t.a.swap(t.b);\n        return {std::move(g),std::move(t.a),std::move(t.b)};\n\
    \    }\n    std::optional<Poly> inverse(Poly a, Poly m) const {\n        normalize(a);\n\
    \        normalize(m);\n        if (m.empty()) throw std::invalid_argument(\"\
    PolyEuclid: zero modulus\");\n        if (m.size() == 1) return Poly{};\n    \
    \    auto eg = extended(std::move(a),m);\n        if (eg.gcd.size() != 1) return\
    \ std::nullopt;\n        return divmod(std::move(eg.x),m).second;\n    }\n   \
    \ // Reduced P/Q, Q monic, A*Q = P mod m; return nullopt if impossible.\n    std::optional<std::pair<Poly,Poly>>\
    \ reconstruct(Poly a, Poly m, int u, int v) const {\n        normalize(a);\n \
    \       normalize(m);\n        if (u < 0 || v < 0 || u >= len(m)-1 || v >= len(m)-1-u)\n\
    \            throw std::invalid_argument(\"PolyEuclid: reconstruction degrees\"\
    );\n        a = divmod(std::move(a),m).second;\n        Mat t = reduce(m,a,u+1);\n\
    \        Poly num = dot(t.c,t.d,m,a), den = std::move(t.d);\n        // Every\
    \ admissible answer is the same fraction by the degree bound.\n        // Cancellation\
    \ can lose the congruence, hence check it again.\n        Poly g = extended(num,den).gcd;\n\
    \        num = divmod(std::move(num),g).first;\n        den = divmod(std::move(den),g).first;\n\
    \        if (len(num) > u+1 || len(den) > v+1) return std::nullopt;\n        if\
    \ (!divmod(sub(product(a,den),num),m).second.empty()) return std::nullopt;\n \
    \       F z = den.back().inv();\n        scale(num,z);\n        scale(den,z);\n\
    \        return std::pair{std::move(num),std::move(den)};\n    }\n};\n} // namespace\
    \ eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ n,m;std::cin>>n>>m;\n using F=eez::daily::ntt998::mint;using P=std::vector<F>;\n\
    \ P a(n),b(m);for(auto* v:{&a,&b})for(auto& x:*v){int z;std::cin>>z;x=F(z);}\n\
    \ auto conv=[](const P& x,const P& y){return eez::daily::ntt998::convolution(x,y);};\n\
    \ eez::fast::PolyEuclid<F,decltype(conv)> euclid(conv);\n auto write=[](const\
    \ P& v){for(size_t i=0;i<v.size();++i){if(i)std::cout<<' ';std::cout<<v[i].val();}std::cout<<'\\\
    n';};\n#ifdef INVERSE\n auto z=euclid.inverse(a,b);if(!z){std::cout<<\"-1\\n\"\
    ;return 0;}std::cout<<z->size()<<'\\n';write(*z);\n#else\n auto [q,r]=euclid.divide(a,b);std::cout<<q.size()<<'\
    \ '<<r.size()<<'\\n';write(q);write(r);\n#endif\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/division_of_polynomials\"\
    \n#include \"../../fast/fps/PolyEuclid.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ n,m;std::cin>>n>>m;\n using F=eez::daily::ntt998::mint;using P=std::vector<F>;\n\
    \ P a(n),b(m);for(auto* v:{&a,&b})for(auto& x:*v){int z;std::cin>>z;x=F(z);}\n\
    \ auto conv=[](const P& x,const P& y){return eez::daily::ntt998::convolution(x,y);};\n\
    \ eez::fast::PolyEuclid<F,decltype(conv)> euclid(conv);\n auto write=[](const\
    \ P& v){for(size_t i=0;i<v.size();++i){if(i)std::cout<<' ';std::cout<<v[i].val();}std::cout<<'\\\
    n';};\n#ifdef INVERSE\n auto z=euclid.inverse(a,b);if(!z){std::cout<<\"-1\\n\"\
    ;return 0;}std::cout<<z->size()<<'\\n';write(*z);\n#else\n auto [q,r]=euclid.divide(a,b);std::cout<<q.size()<<'\
    \ '<<r.size()<<'\\n';write(q);write(r);\n#endif\n}\n"
  dependsOn:
  - fast/fps/PolyEuclid.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
---
