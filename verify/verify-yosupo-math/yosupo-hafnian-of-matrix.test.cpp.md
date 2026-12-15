---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/HafnianMinors.hpp
    title: "\u30CF\u30D5\u30CB\u30A2\u30F3\u3068\u51682\u9802\u70B9\u524A\u9664"
  - icon: ':heavy_check_mark:'
    path: fast/math/modint998.hpp
    title: modint998
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/hafnian_of_matrix
    links:
    - https://judge.yosupo.jp/problem/hafnian_of_matrix
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/hafnian_of_matrix\"\n#line\
    \ 2 \"fast/linear-algebra/HafnianMinors.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\ntemplate<class T>\nstruct HafnianResult\
    \ {\n    T value;\n    std::vector<std::vector<T>> minors; // [i][j] = hafnian\
    \ without i,j, or 0 if i=j\n};\n\nnamespace hafnian_detail {\ntemplate<class T,bool\
    \ Differentiate>\nclass Solver {\n    using Row = std::vector<T>;\n    struct\
    \ Level { Row edge, adjoint; };\n    const int n, stride; // highest needed degree\
    \ n/2-1\n    std::vector<Level> stack;\n\n    // Slot 0 is the prefactor. Deleting\
    \ the last pair leaves a prefix.\n    static int id(int i,int j) { return 1 +\
    \ j*(j-1)/2 + i; } // i < j\n    static int slots(int r) { return 1 + r*(r-1)/2;\
    \ }\n\n    T recurse(int depth) {\n        Level& cur = stack[depth];\n      \
    \  T* a = cur.edge.data();\n        T* grad = cur.adjoint.data();\n        const\
    \ int r = n-2*depth;\n        if constexpr (Differentiate) std::fill(cur.adjoint.begin(),cur.adjoint.end(),T(0));\n\
    \        if (r == 2) {\n            T answer(0);\n            for (int j = 0;\
    \ j <= depth; ++j) {\n                int k = stride+depth-j;\n              \
    \  answer = answer+a[j]*a[k];\n                if constexpr (Differentiate) {\n\
    \                    grad[j] = a[k];\n                    grad[k] = a[j];\n  \
    \              }\n            }\n            return answer;\n        }\n\n   \
    \     const int x = r-2, y = r-1;\n        Level& child = stack[depth+1];\n  \
    \      T* b = child.edge.data();\n        const int kept = slots(x)*stride;\n\
    \        auto reset = [&]() { std::copy_n(a,kept,b); };\n        reset();\n  \
    \      // Positive branch: mark this pair with t. Multiply the prefactor\n   \
    \     // by (1+t*Axy) and add t*(Aix*Ajy+Aiy*Ajx) to each remaining edge.\n  \
    \      // Only coefficients through depth+1 can survive later cancellation.\n\
    \        auto product = [&](int out,int u,int v) {\n            T* dst = b+out*stride;\n\
    \            const T* l = a+u*stride;\n            const T* h = a+v*stride;\n\
    \            for (int i = 0; i <= depth; ++i)\n                for (int j = 0;\
    \ j <= depth-i; ++j)\n                    dst[i+j+1] = dst[i+j+1]+l[i]*h[j];\n\
    \        };\n        auto visit_products = [&](auto&& f) {\n            f(0,0,id(x,y));\n\
    \            for (int j = 1; j < x; ++j) for (int i = 0; i < j; ++i) {\n     \
    \           f(id(i,j),id(i,x),id(j,y));\n                f(id(i,j),id(i,y),id(j,x));\n\
    \            }\n        };\n        visit_products(product);\n        T positive\
    \ = recurse(depth+1);\n        if constexpr (Differentiate) {\n            const\
    \ T* db = child.adjoint.data();\n            std::copy_n(db,kept,grad);\n    \
    \        // Transpose the same truncated products, before reusing the child.\n\
    \            visit_products([&](int out,int u,int v) {\n                const\
    \ T* dq = db+out*stride;\n                const T* l = a+u*stride;\n         \
    \       const T* h = a+v*stride;\n                T* dl = grad+u*stride;\n   \
    \             T* dh = grad+v*stride;\n                for (int i = 0; i <= depth;\
    \ ++i) {\n                    T t = dl[i];\n                    for (int j = 0;\
    \ j <= depth-i; ++j) {\n                        t = t+dq[i+j+1]*h[j];\n      \
    \                  dh[j] = dh[j]+dq[i+j+1]*l[i];\n                    }\n    \
    \                dl[i] = t;\n                }\n            });\n        }\n\n\
    \        reset(); // Negative branch: suppress this marking variable.\n      \
    \  T negative = recurse(depth+1);\n        if constexpr (Differentiate)\n    \
    \        for (int i = 0; i < kept; ++i) grad[i] = grad[i]-child.adjoint[i];\n\
    \        return positive-negative;\n    }\n\npublic:\n    explicit Solver(const\
    \ std::vector<Row>& a) : n(int(a.size())), stride(n/2), stack(stride) {\n    \
    \    static_assert(!std::is_same_v<T,bool>, \"use a ring value type\");\n    \
    \    if (n%2) throw std::invalid_argument(\"odd matrix size\");\n        for (int\
    \ i = 0; i < n; ++i) {\n            if (a[i].size() != a.size() || !(a[i][i] ==\
    \ T(0)))\n                throw std::invalid_argument(\"expected zero-diagonal\
    \ square matrix\");\n            for (int j = 0; j < i; ++j) if (!(a[i][j] ==\
    \ a[j][i]))\n                throw std::invalid_argument(\"matrix not symmetric\"\
    );\n        }\n        if (!n) return;\n        for (int d = 0; d < stride; ++d)\
    \ {\n            stack[d].edge.assign(slots(n-2*d)*stride,T(0));\n           \
    \ if constexpr (Differentiate) stack[d].adjoint.assign(stack[d].edge.size(),T(0));\n\
    \        }\n        stack[0].edge[0] = T(1);\n        for (int j = 1; j < n; ++j)\
    \ for (int i = 0; i < j; ++i)\n            stack[0].edge[id(i,j)*stride] = a[i][j];\n\
    \    }\n    auto run() {\n        const T value = n ? recurse(0) : T(1);\n   \
    \     if constexpr (!Differentiate) return value;\n        else {\n          \
    \  HafnianResult<T> result{value,std::vector<Row>(n,Row(n,T(0)))};\n         \
    \   for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i)\n                result.minors[i][j]\
    \ = result.minors[j][i] = stack[0].adjoint[id(i,j)*stride];\n            return\
    \ result;\n        }\n    }\n};\n} // namespace hafnian_detail\n\ntemplate<class\
    \ T>\nT hafnian(const std::vector<std::vector<T>>& a) {\n    if (a.size() > 60)\
    \ throw std::length_error(\"matrix too large\");\n    return hafnian_detail::Solver<T,false>(a).run();\n\
    }\n\ntemplate<class T>\nHafnianResult<T> hafnian_minors(const std::vector<std::vector<T>>&\
    \ a) {\n    if (a.size() > 60) throw std::length_error(\"matrix too large\");\n\
    \    return hafnian_detail::Solver<T,true>(a).run();\n}\n} // namespace eez::fast\n\
    #line 1 \"fast/math/modint998.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\r\
    \n#ifndef EEZCP_MATH_MODINT998_HPP\r\n#define EEZCP_MATH_MODINT998_HPP\r\n\r\n\
    #include <bit>\r\n#include <cassert>\r\n#include <cstdint>\r\n#include <iostream>\r\
    \n#line 10 \"fast/math/modint998.hpp\"\n\r\nstruct modint998 {\r\n    using u32\
    \ = std::uint32_t;\r\n    using i32 = std::int32_t;\r\n    using u64 = std::uint64_t;\r\
    \n\r\n    static constexpr u32 MOD = 998244353u;\r\n    static constexpr u32 MOD2\
    \ = MOD * 2;\r\n    static constexpr u32 primitive_root = 3;\r\n    static constexpr\
    \ int max_power_of_two = 23;\r\n\r\nprivate:\r\n    static constexpr u32 R = 3296722945u;\r\
    \n    static constexpr u32 N2 = 932051910u;\r\n\r\n    struct montgomery_tag {};\r\
    \n\r\n    constexpr modint998(u32 x, montgomery_tag) : a(x) {}\r\n\r\n    static\
    \ constexpr u32 reduce(u64 x) {\r\n        return static_cast<u32>(\r\n      \
    \      (x + u64(static_cast<u32>(x) * u32(-R)) * MOD) >> 32\r\n        );\r\n\
    \    }\r\n\r\npublic:\r\n    u32 a;\r\n\r\n    static_assert(MOD < (u32(1) <<\
    \ 30));\r\n    static_assert((MOD & 1) != 0);\r\n    static_assert(R * MOD ==\
    \ 1);\r\n\r\n    constexpr modint998() : a(0) {}\r\n\r\n    template <class T,\
    \ std::enable_if_t<std::is_integral_v<T> &&\r\n                              \
    \          std::is_signed_v<T>, int> = 0>\r\n    constexpr modint998(T x) : a(0)\
    \ {\r\n        const std::int64_t y =\r\n            static_cast<std::int64_t>(x)\
    \ % std::int64_t(MOD) + MOD;\r\n        a = reduce(u64(y) * N2);\r\n    }\r\n\r\
    \n    template <class T, std::enable_if_t<std::is_integral_v<T> &&\r\n       \
    \                                 std::is_unsigned_v<T>, int> = 0>\r\n    constexpr\
    \ modint998(T x)\r\n        : a(reduce(((u64(x) % MOD) + MOD) * N2)) {}\r\n\r\n\
    \    static constexpr modint998 raw(u32 x) {\r\n        return modint998(reduce(u64(x)\
    \ * N2), montgomery_tag{});\r\n    }\r\n\r\n    static constexpr modint998 montgomery_raw(u32\
    \ x) {\r\n        return modint998(x, montgomery_tag{});\r\n    }\r\n\r\n    static\
    \ constexpr u32 mod() { return MOD; }\r\n    static constexpr u32 get_mod() {\
    \ return MOD; }\r\n\r\n    constexpr u32 val() const {\r\n        const u32 x\
    \ = reduce(a);\r\n        return x >= MOD ? x - MOD : x;\r\n    }\r\n\r\n    constexpr\
    \ u32 get() const { return val(); }\r\n\r\n    constexpr modint998& operator+=(const\
    \ modint998& rhs) {\r\n        a += rhs.a - MOD2;\r\n        if (i32(a) < 0) a\
    \ += MOD2;\r\n        return *this;\r\n    }\r\n\r\n    constexpr modint998& operator-=(const\
    \ modint998& rhs) {\r\n        a -= rhs.a;\r\n        if (i32(a) < 0) a += MOD2;\r\
    \n        return *this;\r\n    }\r\n\r\n    constexpr modint998& operator*=(const\
    \ modint998& rhs) {\r\n        a = reduce(u64(a) * rhs.a);\r\n        return *this;\r\
    \n    }\r\n\r\n    constexpr modint998& operator/=(const modint998& rhs) {\r\n\
    \        return *this *= rhs.inv();\r\n    }\r\n\r\n    constexpr modint998 operator+()\
    \ const { return *this; }\r\n    constexpr modint998 operator-() const { return\
    \ modint998() - *this; }\r\n\r\n    friend constexpr modint998 operator+(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs += rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator-(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs -= rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator*(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs *= rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator/(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs /= rhs;\r\n    }\r\n\r\n    friend constexpr bool operator==(const\
    \ modint998& lhs,\r\n                                     const modint998& rhs)\
    \ {\r\n        const u32 x = lhs.a >= MOD ? lhs.a - MOD : lhs.a;\r\n        const\
    \ u32 y = rhs.a >= MOD ? rhs.a - MOD : rhs.a;\r\n        return x == y;\r\n  \
    \  }\r\n\r\n    friend constexpr bool operator!=(const modint998& lhs,\r\n   \
    \                                  const modint998& rhs) {\r\n        return !(lhs\
    \ == rhs);\r\n    }\r\n\r\n    constexpr modint998& operator++() {\r\n       \
    \ return *this += raw(1);\r\n    }\r\n\r\n    constexpr modint998 operator++(int)\
    \ {\r\n        modint998 old = *this;\r\n        ++*this;\r\n        return old;\r\
    \n    }\r\n\r\n    constexpr modint998& operator--() {\r\n        return *this\
    \ -= raw(1);\r\n    }\r\n\r\n    constexpr modint998 operator--(int) {\r\n   \
    \     modint998 old = *this;\r\n        --*this;\r\n        return old;\r\n  \
    \  }\r\n\r\n    constexpr modint998 pow(u64 e) const {\r\n        if (e == 0)\
    \ return raw(1);\r\n        if (a == 0) return raw(0);\r\n    \r\n        if (e\
    \ >= MOD - 1) e %= MOD - 1;\r\n        if (e == 0) return raw(1);\r\n    \r\n\
    \        const u32 n = static_cast<u32>(e);\r\n    \r\n        if (n == 1) return\
    \ *this;\r\n    \r\n        const modint998 x = *this;\r\n        const modint998\
    \ p2 = x * x;\r\n    \r\n        if (n == 2) return p2;\r\n    \r\n        const\
    \ modint998 p3 = p2 * x;\r\n    \r\n        if (n == 3) return p3;\r\n    \r\n\
    \        const modint998 p4 = p2 * p2;\r\n        const modint998 p5 = p4 * x;\r\
    \n        const modint998 p6 = p3 * p3;\r\n        const modint998 p7 = p4 * p3;\r\
    \n    \r\n        const modint998 t[8] = {\r\n            raw(1), x, p2, p3, p4,\
    \ p5, p6, p7\r\n        };\r\n    \r\n        const unsigned s = ((std::bit_width(n)\
    \ - 1) / 3) * 3;\r\n        modint998 r = t[(n >> s) & 7];\r\n    \r\n       \
    \ auto step = [&](unsigned k) constexpr {\r\n            r *= r;\r\n         \
    \   r *= r;\r\n            r *= r;\r\n            const u32 d = (n >> k) & 7;\r\
    \n            if (d) r *= t[d];\r\n        };\r\n        switch (s) {\r\n    \
    \        case 27: step(24); [[fallthrough]];\r\n            case 24: step(21);\
    \ [[fallthrough]];\r\n            case 21: step(18); [[fallthrough]];\r\n    \
    \        case 18: step(15); [[fallthrough]];\r\n            case 15: step(12);\
    \ [[fallthrough]];\r\n            case 12: step(9);  [[fallthrough]];\r\n    \
    \        case 9:  step(6);  [[fallthrough]];\r\n            case 6:  step(3);\
    \  [[fallthrough]];\r\n            case 3:  step(0);  [[fallthrough]];\r\n   \
    \         default: break;\r\n        }\r\n        return r;\r\n    }\r\n\r\n \
    \   constexpr modint998 inv() const {\r\n        assert(val() != 0);\r\n\r\n \
    \       const modint998 x = *this;\r\n        const modint998 a2 = x * x;\r\n\
    \        const modint998 a4 = a2 * a2;\r\n        const modint998 a5 = a4 * x;\r\
    \n        const modint998 a9 = a5 * a4;\r\n        const modint998 a18 = a9 *\
    \ a9;\r\n        const modint998 a36 = a18 * a18;\r\n        const modint998 a72\
    \ = a36 * a36;\r\n        const modint998 a144 = a72 * a72;\r\n        const modint998\
    \ a288 = a144 * a144;\r\n        const modint998 a293 = a288 * a5;\r\n       \
    \ const modint998 a586 = a293 * a293;\r\n        const modint998 a879 = a586 *\
    \ a293;\r\n        const modint998 a1023 = a879 * a144;\r\n\r\n        modint998\
    \ r = a1023 * a879;  // x^1902\r\n\r\n        // x^(1902 * 2^9) = x^973824\r\n\
    \        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\
    \        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\
    \        r *= r;\r\n\r\n        r *= a1023;  // x^974847\r\n\r\n        // x^(974847\
    \ * 2^10) = x^998243328\r\n        r *= r;\r\n        r *= r;\r\n        r *=\
    \ r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *=\
    \ r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\r\n        return\
    \ r * a1023;  // x^(MOD - 2)\r\n    }\r\n\r\n    constexpr modint998 inverse()\
    \ const { return inv(); }\r\n\r\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const modint998& x) {\r\n        return os << x.val();\r\n    }\r\n\r\n\
    \    friend std::istream& operator>>(std::istream& is, modint998& x) {\r\n   \
    \     std::int64_t value;\r\n        is >> value;\r\n        x = modint998(value);\r\
    \n        return is;\r\n    }\r\n};\r\n\r\nstatic_assert(sizeof(modint998) ==\
    \ 4);\r\nstatic_assert(std::is_trivially_copyable_v<modint998>);\r\n\r\nusing\
    \ mint998 = modint998;\r\n\r\n#endif  // EEZCP_MATH_MODINT998_HPP\r\n#line 5 \"\
    verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp\"\n#include <iostream>\n\
    int main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n int n;if(!(std::cin>>n))return\
    \ 0;\n std::vector a(n,std::vector<modint998>(n));\n for(auto& row:a)for(auto&\
    \ x:row){int y;std::cin>>y;x=y;}\n std::cout<<eez::fast::hafnian(a).val()<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/hafnian_of_matrix\"\n#include\
    \ \"../../fast/linear-algebra/HafnianMinors.hpp\"\n#include \"../../fast/math/modint998.hpp\"\
    \n#include <vector>\n#include <iostream>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n;if(!(std::cin>>n))return 0;\n std::vector a(n,std::vector<modint998>(n));\n\
    \ for(auto& row:a)for(auto& x:row){int y;std::cin>>y;x=y;}\n std::cout<<eez::fast::hafnian(a).val()<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/linear-algebra/HafnianMinors.hpp
  - fast/math/modint998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
  requiredBy: []
  timestamp: '2026-12-16 00:40:36+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp.html
title: verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
---
