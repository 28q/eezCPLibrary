---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/EulerEquation.hpp
    title: "Euler\u4F5C\u7528\u7D20\u306B\u3088\u308B\u758E\u306A FPS \u7DDA\u5F62\
      \u5FAE\u5206\u65B9\u7A0B\u5F0F\u3068\u4FC2\u6570\u56FA\u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse
    links:
    - https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse\"\
    \n#define LOG\n#line 2 \"fast/fps/EulerEquation.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// E=x*d/dx. Solve sum x^d P_d(E)y=f\
    \ modulo x^n over an exact field,\n// optionally fixing individual coefficients\
    \ of y (repeated pins allowed).\ntemplate<class F>\nclass EulerEquation {\n  \
    \  using Vec = std::vector<F>;\npublic:\n    struct Term { int shift; Vec polynomial;\
    \ }; // low coefficient first\n    struct Pin { int index; F value; };\n    struct\
    \ Result {\n        bool feasible;\n        Vec particular;\n        std::vector<Vec>\
    \ kernel;\n        Vec obstruction; // left null-vector, equations first then\
    \ pins\n    };\nprivate:\n    static F eval(const Vec& p, int j) {\n        if\
    \ (p.empty()) return F(0);\n        F y = p.back();\n        for (auto it = p.rbegin()+1;\
    \ it != p.rend(); ++it) y = y*F(j)+*it;\n        return y;\n    }\npublic:\n \
    \   // limit bounds the number of zero diagonal entries with no pin.\n    static\
    \ Result solve(const std::vector<Term>& terms, const Vec& rhs,\n             \
    \           const std::vector<Pin>& pins = {}, int limit = 128) {\n        if\
    \ (limit < 0) throw std::invalid_argument(\"EulerEquation: limit\");\n       \
    \ if (rhs.size() > INT_MAX || pins.size() > INT_MAX-rhs.size())\n            throw\
    \ std::length_error(\"EulerEquation: size\");\n        const int n = int(rhs.size()),\
    \ p = int(pins.size());\n        std::vector<int> fixed(n,-1), free_id(n,-1),\
    \ singular;\n        for (int j = 0; j < p; ++j) {\n            int i = pins[j].index;\n\
    \            if (i < 0 || i >= n) throw std::out_of_range(\"EulerEquation: pin\"\
    );\n            if (fixed[i] < 0) fixed[i] = j;\n        }\n\n        Vec inv(n,F(0));\n\
    \        std::vector<const Term*> lower;\n        for (const auto& t : terms)\
    \ {\n            if (t.shift < 0) throw std::invalid_argument(\"EulerEquation:\
    \ negative shift\");\n            if (t.shift == 0) {\n                for (int\
    \ i = 0; i < n; ++i) inv[i] = inv[i]+eval(t.polynomial,i);\n            } else\
    \ if (t.shift < n && !t.polynomial.empty()) lower.push_back(&t);\n        }\n\
    \        int r = 0;\n        // Batch invert nonzero diagonal entries.\n     \
    \   F product(1);\n        Vec prefix(n,F(1));\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (inv[i] == F(0)) {\n                singular.push_back(i);\n\
    \                if (fixed[i] < 0) free_id[i] = r++;\n            } else {\n \
    \               prefix[i] = product;\n                product = product*inv[i];\n\
    \            }\n        }\n        const int s = int(singular.size()), m = s+p;\n\
    \        if (r > limit || r >= INT_MAX-m) throw std::length_error(\"EulerEquation:\
    \ parameters\");\n        product = product.inv();\n        for (int i = n; i--\
    \ > 0;) if (!(inv[i] == F(0))) {\n            F value = prefix[i]*product;\n \
    \           product = product*inv[i];\n            inv[i] = value;\n        }\n\
    \n        Vec y(n,F(0));\n        // The column holds the residual on singular\
    \ equations and pins,\n        // followed by coordinates at unpinned singular\
    \ indices.\n        auto sweep = [&](Vec& column, bool affine) {\n           \
    \ int row = 0;\n            for (int i = 0; i < n; ++i) {\n                F v\
    \ = affine ? rhs[i] : F(0);\n                for (auto t : lower) if (t->shift\
    \ <= i) {\n                    int j = i-t->shift;\n                    v = v-eval(t->polynomial,j)*y[j];\n\
    \                }\n                if (inv[i] == F(0)) {\n                  \
    \  column[row++] = v;\n                    y[i] = fixed[i] < 0 ? column[m+free_id[i]]\n\
    \                         : (affine ? pins[fixed[i]].value : F(0));\n        \
    \        } else y[i] = inv[i]*v;\n            }\n            for (int j = 0; j\
    \ < p; ++j)\n                column[s+j] = (affine ? pins[j].value : F(0))-y[pins[j].index];\n\
    \        };\n\n        Vec base(m+r,F(0));\n        sweep(base,true);\n      \
    \  std::vector<Vec> cols;\n        std::vector<int> pivots;\n        // Column\
    \ Gauss-Jordan: the chosen residual rows form an identity\n        // on pivot\
    \ columns; all other columns have zero residual.\n        for (int k = 0; k <\
    \ r; ++k) {\n            Vec c(m+r,F(0));\n            c[m+k] = F(1);\n      \
    \      sweep(c,false);\n            auto remove = [&](Vec& a, const Vec& b, int\
    \ row) {\n                F z = a[row];\n                if (!(z == F(0))) for\
    \ (int j = 0; j < m+r; ++j) a[j] = a[j]-z*b[j];\n            };\n            int\
    \ rank = int(pivots.size());\n            for (int j = 0; j < rank; ++j) remove(c,cols[j],pivots[j]);\n\
    \            int i = 0;\n            while (i < m && c[i] == F(0)) ++i;\n    \
    \        if (i < m) {\n                F z = c[i].inv();\n                for\
    \ (auto& a : c) a = a*z;\n                remove(base,c,i);\n                for\
    \ (int j = 0; j < rank; ++j) remove(cols[j],c,i);\n                pivots.push_back(i);\n\
    \            }\n            cols.push_back(std::move(c));\n            if (i <\
    \ m) cols[rank].swap(cols.back());\n        }\n\n        const int rank = int(pivots.size());\n\
    \        for (int i = 0; i < m; ++i) if (!(base[i] == F(0))) {\n            //\
    \ Undo pivot rows, then transpose the triangular forward\n            // sweep.\
    \ This lifts the failed constraint to all n+p rows.\n            Vec w(n+p,F(0)),\
    \ adj(n,F(0));\n            auto original = [&](int row) { return row < s ? singular[row]\
    \ : n+(row-s); };\n            w[original(i)] = F(1);\n            for (int j\
    \ = 0; j < rank; ++j)\n                w[original(pivots[j])] = F(0)-cols[j][i];\n\
    \            for (int j = 0; j < p; ++j) {\n                int a = pins[j].index;\n\
    \                adj[a] = adj[a]-w[n+j];\n            }\n            for (int\
    \ a = n; a-- > 0;) {\n                if (!(inv[a] == F(0))) w[a] = adj[a]*inv[a];\n\
    \                else if (fixed[a] >= 0) w[n+fixed[a]] = w[n+fixed[a]]+adj[a];\n\
    \                for (auto t : lower) if (t->shift <= a) {\n                 \
    \   int b = a-t->shift;\n                    adj[b] = adj[b]-w[a]*eval(t->polynomial,b);\n\
    \                }\n            }\n            return {false,{},{},std::move(w)};\n\
    \        }\n\n        if (r) sweep(base,true);\n        Result ans{true,y,{},{}};\n\
    \        for (int j = rank; j < r; ++j) {\n            sweep(cols[j],false);\n\
    \            ans.kernel.push_back(y);\n        }\n        return ans;\n    }\n\
    };\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using F=eez::daily::ntt998::mint;using E=eez::fast::EulerEquation<F>;\n int\
    \ n,k;std::cin>>n>>k;std::vector<E::Term> t{{0,{F(0),F(1)}}};std::vector<F> b(n,F(0));\n\
    \ for(int j=0;j<k;++j){int d,a;std::cin>>d>>a;\n#ifdef LOG\n   if(d){t.push_back({d,{F(0),F(a)}});b[d]=F(d)*F(a);}\n\
    #else\n   if(d)t.push_back({d,{F(0)-F(d)*F(a)}});\n#endif\n }\n#ifdef LOG\n auto\
    \ r=E::solve(t,b,{{0,F(0)}},0);\n#else\n auto r=E::solve(t,b,{{0,F(1)}},0);\n\
    #endif\n if(!r.feasible)return 1;\n for(int i=0;i<n;++i)std::cout<<r.particular[i].val()<<(i+1==n?'\\\
    n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse\"\
    \n#define LOG\n#include \"../../fast/fps/EulerEquation.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using F=eez::daily::ntt998::mint;using E=eez::fast::EulerEquation<F>;\n int\
    \ n,k;std::cin>>n>>k;std::vector<E::Term> t{{0,{F(0),F(1)}}};std::vector<F> b(n,F(0));\n\
    \ for(int j=0;j<k;++j){int d,a;std::cin>>d>>a;\n#ifdef LOG\n   if(d){t.push_back({d,{F(0),F(a)}});b[d]=F(d)*F(a);}\n\
    #else\n   if(d)t.push_back({d,{F(0)-F(d)*F(a)}});\n#endif\n }\n#ifdef LOG\n auto\
    \ r=E::solve(t,b,{{0,F(0)}},0);\n#else\n auto r=E::solve(t,b,{{0,F(1)}},0);\n\
    #endif\n if(!r.feasible)return 1;\n for(int i=0;i<n;++i)std::cout<<r.particular[i].val()<<(i+1==n?'\\\
    n':' ');\n}\n"
  dependsOn:
  - fast/fps/EulerEquation.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
---
