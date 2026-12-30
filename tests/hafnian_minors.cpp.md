---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/HafnianMinors.hpp
    title: "\u30CF\u30D5\u30CB\u30A2\u30F3\u30FB\u4EFB\u610F\u306E2\u9802\u70B9\u524A\
      \u9664\u5F8C\u306E\u5B8C\u5168\u30DE\u30C3\u30C1\u30F3\u30B0\u91CD\u307F\u7A4D\
      \u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/HafnianMinors.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/HafnianMinors.hpp.html\n\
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
    #line 2 \"tests/hafnian_minors.cpp\"\n#include <bit>\n#include <cassert>\n#include\
    \ <random>\n\nstruct Two {\n    int v;\n    explicit Two(int x) : v(x&1) {}\n\
    \    friend bool operator==(Two a,Two b) = default;\n    friend Two operator+(Two\
    \ a,Two b) { return Two(a.v^b.v); }\n    friend Two operator-(Two a,Two b) { return\
    \ a+b; }\n    friend Two operator*(Two a,Two b) { return Two(a.v&b.v); }\n};\n\
    \ntemplate<class T>\nstatic T brute(const std::vector<std::vector<T>>& a,unsigned\
    \ live) {\n    if (!live) return T(1);\n    const int v = std::countr_zero(live);\n\
    \    live &= live-1;\n    T ans(0);\n    for (unsigned b = live; b; b &= b-1)\
    \ {\n        const int u = std::countr_zero(b);\n        ans = ans+a[v][u]*brute(a,live^(1u<<u));\n\
    \    }\n    return ans;\n}\n\ntemplate<class T>\nstatic void run(const std::vector<std::vector<T>>&\
    \ a) {\n    const int n = int(a.size());\n    const auto full = (1u<<n)-1;\n \
    \   const auto r = eez::fast::hafnian_minors(a);\n    assert(int(r.minors.size())\
    \ == n && r.value == brute(a,full) && r.value == eez::fast::hafnian(a));\n   \
    \ for (int i = 0; i < n; ++i) {\n        assert(int(r.minors[i].size()) == n &&\
    \ r.minors[i][i] == T(0));\n        T sum(0);\n        for (int j = 0; j < n;\
    \ ++j) if (i != j) {\n            assert(r.minors[i][j] == brute(a,full^(1u<<i)^(1u<<j)));\n\
    \            sum = sum+a[i][j]*r.minors[i][j];\n        }\n        assert(sum\
    \ == r.value);\n    }\n}\n\ntemplate<class E,class F> static void rejects(F f)\
    \ {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\n\
    int main() {\n    run(std::vector<std::vector<long long>>{});\n    run(std::vector<std::vector<long\
    \ long>>(2,std::vector<long long>(2)));\n    // All simple unweighted labelled\
    \ graphs on four vertices.\n    for (int mask = 0; mask < 64; ++mask) {\n    \
    \    std::vector a(4,std::vector<long long>(4));\n        int k = 0;\n       \
    \ for (int j = 1; j < 4; ++j) for (int i = 0; i < j; ++i)\n            a[i][j]\
    \ = a[j][i] = (mask>>k++)&1;\n        run(a);\n    }\n    std::mt19937 r(507);\n\
    \    for (int t = 0; t < 440; ++t) {\n        int n = 2*int(r()%6);\n        std::vector\
    \ a(n,std::vector<long long>(n));\n        std::vector b(n,std::vector<Two>(n,Two(0)));\n\
    \        for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i) {\n         \
    \   const int w = int(r()%9)-4;\n            a[i][j] = a[j][i] = w;\n        \
    \    b[i][j] = b[j][i] = Two(w);\n        }\n        run(a);\n        run(b);\n\
    \    }\n    std::vector a(16,std::vector<long long>(16,1));\n    for (int i =\
    \ 0; i < 16; ++i) a[i][i] = 0;\n    auto z = eez::fast::hafnian_minors(a);\n \
    \   assert(z.value == 2027025 && z.minors[2][3] == 135135);\n    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0,1},{0,0}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0,0},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0},{0,0}});});\n\
    \    rejects<std::length_error>([]{eez::fast::hafnian(std::vector<std::vector<int>>(62));});\n\
    }\n"
  code: "#include \"../fast/linear-algebra/HafnianMinors.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <random>\n\nstruct Two {\n    int v;\n    explicit Two(int\
    \ x) : v(x&1) {}\n    friend bool operator==(Two a,Two b) = default;\n    friend\
    \ Two operator+(Two a,Two b) { return Two(a.v^b.v); }\n    friend Two operator-(Two\
    \ a,Two b) { return a+b; }\n    friend Two operator*(Two a,Two b) { return Two(a.v&b.v);\
    \ }\n};\n\ntemplate<class T>\nstatic T brute(const std::vector<std::vector<T>>&\
    \ a,unsigned live) {\n    if (!live) return T(1);\n    const int v = std::countr_zero(live);\n\
    \    live &= live-1;\n    T ans(0);\n    for (unsigned b = live; b; b &= b-1)\
    \ {\n        const int u = std::countr_zero(b);\n        ans = ans+a[v][u]*brute(a,live^(1u<<u));\n\
    \    }\n    return ans;\n}\n\ntemplate<class T>\nstatic void run(const std::vector<std::vector<T>>&\
    \ a) {\n    const int n = int(a.size());\n    const auto full = (1u<<n)-1;\n \
    \   const auto r = eez::fast::hafnian_minors(a);\n    assert(int(r.minors.size())\
    \ == n && r.value == brute(a,full) && r.value == eez::fast::hafnian(a));\n   \
    \ for (int i = 0; i < n; ++i) {\n        assert(int(r.minors[i].size()) == n &&\
    \ r.minors[i][i] == T(0));\n        T sum(0);\n        for (int j = 0; j < n;\
    \ ++j) if (i != j) {\n            assert(r.minors[i][j] == brute(a,full^(1u<<i)^(1u<<j)));\n\
    \            sum = sum+a[i][j]*r.minors[i][j];\n        }\n        assert(sum\
    \ == r.value);\n    }\n}\n\ntemplate<class E,class F> static void rejects(F f)\
    \ {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\n\
    int main() {\n    run(std::vector<std::vector<long long>>{});\n    run(std::vector<std::vector<long\
    \ long>>(2,std::vector<long long>(2)));\n    // All simple unweighted labelled\
    \ graphs on four vertices.\n    for (int mask = 0; mask < 64; ++mask) {\n    \
    \    std::vector a(4,std::vector<long long>(4));\n        int k = 0;\n       \
    \ for (int j = 1; j < 4; ++j) for (int i = 0; i < j; ++i)\n            a[i][j]\
    \ = a[j][i] = (mask>>k++)&1;\n        run(a);\n    }\n    std::mt19937 r(507);\n\
    \    for (int t = 0; t < 440; ++t) {\n        int n = 2*int(r()%6);\n        std::vector\
    \ a(n,std::vector<long long>(n));\n        std::vector b(n,std::vector<Two>(n,Two(0)));\n\
    \        for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i) {\n         \
    \   const int w = int(r()%9)-4;\n            a[i][j] = a[j][i] = w;\n        \
    \    b[i][j] = b[j][i] = Two(w);\n        }\n        run(a);\n        run(b);\n\
    \    }\n    std::vector a(16,std::vector<long long>(16,1));\n    for (int i =\
    \ 0; i < 16; ++i) a[i][i] = 0;\n    auto z = eez::fast::hafnian_minors(a);\n \
    \   assert(z.value == 2027025 && z.minors[2][3] == 135135);\n    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0,1},{0,0}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0,0},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0},{0,0}});});\n\
    \    rejects<std::length_error>([]{eez::fast::hafnian(std::vector<std::vector<int>>(62));});\n\
    }\n"
  dependsOn:
  - fast/linear-algebra/HafnianMinors.hpp
  isVerificationFile: false
  path: tests/hafnian_minors.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/hafnian_minors.cpp
layout: document
redirect_from:
- /library/tests/hafnian_minors.cpp
- /library/tests/hafnian_minors.cpp.html
title: tests/hafnian_minors.cpp
---
