---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/SetPartitions.hpp
    title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\u30FB\
      \u5408\u6210\u3068\u96C6\u5408\u5206\u5272"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/convolution/SetPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::set_partitions\
    \ {\nnamespace detail {\nusing Size = std::size_t;\n\ntemplate<class T>\nint dimension(const\
    \ std::vector<T>& f) {\n    static_assert(!std::is_same_v<T,bool>);\n    if (!std::has_single_bit(f.size()))\n\
    \        throw std::invalid_argument(\"expected power-of-two table\");\n    return\
    \ int(std::bit_width(f.size()))-1;\n}\n\n// Subset convolution by one fixed highest-bit\
    \ slice, shared by the\n// different coefficient shifts at this level. Reversing\
    \ both input and\n// output (complementing masks) gives the transpose of the same\
    \ map.\ntemplate<class T>\nclass Layer {\n    int n_, stride_;\n    Size h_;\n\
    \    const T* slice_;\n    std::vector<unsigned char> rank_;\n    std::vector<T>\
    \ fixed_, work_;\n    static constexpr int direct = 6;\n\n    void lift(std::vector<T>&\
    \ a,const T* f,Size flip) {\n        std::fill(a.begin(),a.end(),T(0));\n    \
    \    for (Size s = 0; s < h_; ++s)\n            a[s*stride_+rank_[s]] = f[s^flip];\n\
    \        for (Size bit = 1; bit < h_; bit *= 2)\n            for (Size lo = 0;\
    \ lo < h_; lo += 2*bit)\n                for (Size s = lo; s < lo+bit; ++s) {\n\
    \                    auto* v = a.data()+s*stride_;\n                    auto*\
    \ u = v+bit*stride_;\n                    for (int i = 0; i <= rank_[s]; ++i)\
    \ u[i] += v[i];\n                }\n    }\n\npublic:\n    Layer(int n,const T*\
    \ slice): n_(n),stride_(n+1),h_(Size(1)<<n),slice_(slice) {\n        if (n_ <=\
    \ direct) return;\n        if (h_ > work_.max_size()/stride_) throw std::length_error(\"\
    rank table\");\n        rank_.resize(h_);\n        for (Size s = 0; s < h_; ++s)\
    \ rank_[s] = std::popcount(s);\n        fixed_.assign(h_*stride_,T(0));\n    \
    \    work_.assign(h_*stride_,T(0));\n        lift(fixed_,slice_,0);\n    }\n\n\
    \    // Add the product into out. src and out are disjoint h_-element ranges.\n\
    \    void accumulate(const T* src,T* out,bool transpose = false) {\n        Size\
    \ flip = transpose ? h_-1 : 0;\n        if (n_ <= direct) {\n            for (Size\
    \ s = 0; s < h_; ++s) {\n                Size t = s;\n                for (;;)\
    \ {\n                    out[s^flip] += slice_[s^t]*src[t^flip];\n           \
    \         if (!t) break;\n                    t = (t-1)&s;\n                }\n\
    \            }\n            return;\n        }\n        lift(work_,src,flip);\n\
    \        // At mask s only ranks >= |s| can contribute to the final\n        //\
    \ diagonal at a superset. Multiply high to low to reuse work_.\n        for (Size\
    \ s = 0; s < h_; ++s) {\n            int k = rank_[s];\n            const T* x\
    \ = fixed_.data()+s*stride_;\n            T* y = work_.data()+s*stride_;\n   \
    \         for (int r = std::min(2*k,n_); r >= k; --r) {\n                T sum(0);\n\
    \                for (int j = r-k; j <= k; ++j) sum += x[j]*y[r-j];\n        \
    \        y[r] = sum;\n            }\n        }\n        for (Size bit = 1; bit\
    \ < h_; bit *= 2)\n            for (Size lo = 0; lo < h_; lo += 2*bit)\n     \
    \           for (Size s = lo; s < lo+bit; ++s) {\n                    int k =\
    \ rank_[s];\n                    auto* v = work_.data()+s*stride_;\n         \
    \           auto* u = v+bit*stride_;\n                    for (int i = k+1; i\
    \ <= std::min(n_,2*k); ++i) u[i] -= v[i];\n                }\n        for (Size\
    \ s = 0; s < h_; ++s)\n            out[s^flip] += work_[s*stride_+rank_[s]];\n\
    \    }\n};\n\ntemplate<class T>\nstd::vector<T> forward(const std::vector<T>&\
    \ f,const std::vector<T>& c,int n) {\n    std::vector<std::vector<T>> rows;\n\
    \    for (const auto& x : c) rows.push_back({x});\n    for (int i = 0; i < n;\
    \ ++i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        // A new mask partitions uniquely by the block containing bit i.\n  \
    \      // Its remaining blocks use the next coefficient shift.\n        for (int\
    \ j = 0; j < n-i; ++j) {\n            rows[j].resize(2*h,T(0));\n            layer.accumulate(rows[j+1].data(),rows[j].data()+h);\n\
    \        }\n        rows.pop_back();\n    }\n    return std::move(rows[0]);\n\
    }\n\ntemplate<class T>\nstd::vector<T> backward(const std::vector<T>& f,const\
    \ std::vector<T>& w,int n) {\n    if (w.size() != f.size()) throw std::invalid_argument(\"\
    weight length\");\n    std::vector<std::vector<T>> rows{w};\n    for (int i =\
    \ n-1; i >= 0; --i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        std::vector<std::vector<T>> next(n-i+1,std::vector<T>(h,T(0)));\n   \
    \     for (int j = 0; j < n-i; ++j) {\n            for (Size s = 0; s < h; ++s)\
    \ next[j][s] += rows[j][s];\n            layer.accumulate(rows[j].data()+h,next[j+1].data(),true);\n\
    \        }\n        rows.swap(next);\n    }\n    std::vector<T> ans;\n    for\
    \ (const auto& a : rows) ans.push_back(a[0]);\n    return ans;\n}\n} // namespace\
    \ detail\n\n// For each mask S sum c[|partition|] * product f[block] over all\n\
    // unordered partitions of S. No factorial inverses, even in small characteristic.\n\
    template<class T>\nstd::vector<T> transform(const std::vector<T>& f,const std::vector<T>&\
    \ c) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0)) || detail::Size(n+1)\
    \ != c.size())\n        throw std::invalid_argument(\"block table or coefficients\"\
    );\n    return detail::forward(f,c,n);\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ project(const std::vector<T>& f,const std::vector<T>& w) {\n    int n = detail::dimension(f);\n\
    \    if (!(f[0] == T(0))) throw std::invalid_argument(\"empty block\");\n    return\
    \ detail::backward(f,w,n);\n}\n\ntemplate<class T>\nstd::vector<T> exp(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0))) throw std::invalid_argument(\"\
    exp constant\");\n    std::vector<T> a(f.size(),T(0));\n    a[0] = T(1);\n   \
    \ for (int i = 0; i < n; ++i) {\n        auto h = detail::Size(1)<<i;\n      \
    \  detail::Layer<T>(i,f.data()+h).accumulate(a.data(),a.data()+h);\n    }\n  \
    \  return a;\n}\n\ntemplate<class T>\nstd::vector<T> log(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(1))) throw std::invalid_argument(\"\
    log constant\");\n    std::vector<T> c(n+1,T(0));\n    if (n) c[1] = T(1);\n \
    \   for (int k = 1; k < n; ++k) c[k+1] = T(-k)*c[k];\n    return detail::forward(f,c,n);\n\
    }\n\n// Ordinary polynomial coefficients in ascending order. The empty-set\n//\
    \ coefficient of the series f is unrestricted.\ntemplate<class T>\nstd::vector<T>\
    \ compose(const std::vector<T>& f,const std::vector<T>& coeff) {\n    int n =\
    \ detail::dimension(f);\n    std::vector<T> c(n+1,T(0));\n    for (auto p = coeff.rbegin();\
    \ p != coeff.rend(); ++p) {\n        for (int k = n; k > 0; --k) {\n         \
    \   c[k] = f[0]*c[k];\n            c[k] += T(k)*c[k-1];\n        }\n        c[0]\
    \ = f[0]*c[0];\n        c[0] += *p;\n    }\n    return detail::forward(f,c,n);\n\
    }\n\ntemplate<class T>\nstd::vector<T> power_projection(const std::vector<T>&\
    \ f,const std::vector<T>& w,int count) {\n    int n = detail::dimension(f);\n\
    \    if (count < 0 || f.size() != w.size()) throw std::invalid_argument(\"weight\
    \ length or count\");\n    if (!count) return {};\n    auto z = detail::backward(f,w,n);\n\
    \    std::vector<T> result;\n    result.reserve(count);\n    for (int i = 0; i\
    \ < count; ++i) {\n        result.push_back(z[0]);\n        // Transpose the derivative\
    \ recurrence of one Horner step.\n        for (int k = 0; k < n; ++k) {\n    \
    \        z[k] = f[0]*z[k];\n            z[k] += T(k+1)*z[k+1];\n        }\n  \
    \      z[n] = f[0]*z[n];\n    }\n    return result;\n}\n} // namespace eez::fast::set_partitions\n\
    #line 2 \"tests/set_partitions.cpp\"\n#include <cassert>\n#include <random>\n\n\
    namespace sp = eez::fast::set_partitions;\ntemplate<int M> struct R {\n    int\
    \ x;\n    R(int v = 0) : x((v%M+M)%M) {}\n    R& operator+=(R b) { x = (x+b.x)%M;\
    \ return *this; }\n    R& operator-=(R b) { x = (x-b.x+M)%M; return *this; }\n\
    \    friend R operator*(R a,R b) { return a.x*b.x; }\n    friend bool operator==(R,R)\
    \ = default;\n};\n\ntemplate<class T> static void test(std::mt19937& rng,int n)\
    \ {\n    using V = std::vector<T>;\n    int count = 1<<n;\n    V f(count),w(count),c(n+1);\n\
    \    for (int s = 1; s < count; ++s) f[s] = int(rng()%120)-60;\n    for (auto&\
    \ x : w) x = int(rng()%120)-60;\n    for (auto& x : c) x = int(rng()%120)-60;\n\
    \    V ans(count),projection(n+1);\n    std::vector<V> partitions(count,V(n+1));\n\
    \    partitions[0][0] = 1;\n    for (int s = 1; s < count; ++s) {\n        int\
    \ bit = s&-s, rest = s^bit;\n        for (int z = rest;; z = (z-1)&rest) {\n \
    \           for (int k = 1; k <= n; ++k)\n                partitions[s][k] +=\
    \ f[z|bit]*partitions[rest^z][k-1];\n            if (!z) break;\n        }\n \
    \   }\n    for (int s = 0; s < count; ++s)\n        for (int k = 0; k <= n; ++k)\
    \ {\n            ans[s] += c[k]*partitions[s][k];\n            projection[k] +=\
    \ w[s]*partitions[s][k];\n        }\n    assert(sp::transform(f,c) == ans && sp::project(f,w)\
    \ == projection);\n    V e = sp::exp(f);\n    assert(sp::log(e) == f && e == sp::transform(f,V(n+1,1)));\n\
    \    f[0] = int(rng()%120)-60;\n    V coeff(int(rng()%14)),actual(count);\n  \
    \  for (auto& x : coeff) x = int(rng()%120)-60;\n    V p(count);p[0] = 1;\n  \
    \  auto powers = sp::power_projection(f,w,int(coeff.size()));\n    for (std::size_t\
    \ j = 0; j < coeff.size(); ++j) {\n        T oracle(0);\n        for (int s =\
    \ 0; s < count; ++s) {\n            actual[s] += coeff[j]*p[s];\n            oracle\
    \ += w[s]*p[s];\n        }\n        assert(oracle == powers[j]);\n        V q(count);\n\
    \        for (int s = 0; s < count; ++s)\n            for (int t = s;; t = (t-1)&s)\
    \ {\n                q[s] += p[t]*f[s^t];\n                if (!t) break;\n  \
    \          }\n        p.swap(q);\n    }\n    assert(actual == sp::compose(f,coeff));\n\
    }\n\ntemplate<class F> static void rejects(F f) {\n    try { f(); } catch (const\
    \ std::invalid_argument&) { return; }\n    assert(false);\n}\nint main() {\n \
    \   std::mt19937 rng(33035);\n    for (int i = 0; i < 300; ++i) {test<R<2>>(rng,i%7);test<R<12>>(rng,i%8);}\n\
    \    for (int i = 0; i < 4; ++i) test<R<101>>(rng,10);\n    using V = std::vector<R<12>>;\n\
    \    rejects([]{sp::exp(V{});});\n    rejects([]{sp::exp(V{0,0,0});});\n    rejects([]{sp::exp(V{1});});\n\
    \    rejects([]{sp::log(V{2});});\n    rejects([]{sp::transform(V{0,1},V{5});});\n\
    \    rejects([]{sp::project(V{1},V{0});});\n    rejects([]{sp::project(V{0,0},V{0});});\n\
    \    rejects([]{sp::power_projection(V{0},V{1},-1);});\n    assert(sp::power_projection(V{7},V{1},0).empty());\n\
    }\n"
  code: "#include \"../fast/convolution/SetPartitions.hpp\"\n#include <cassert>\n\
    #include <random>\n\nnamespace sp = eez::fast::set_partitions;\ntemplate<int M>\
    \ struct R {\n    int x;\n    R(int v = 0) : x((v%M+M)%M) {}\n    R& operator+=(R\
    \ b) { x = (x+b.x)%M; return *this; }\n    R& operator-=(R b) { x = (x-b.x+M)%M;\
    \ return *this; }\n    friend R operator*(R a,R b) { return a.x*b.x; }\n    friend\
    \ bool operator==(R,R) = default;\n};\n\ntemplate<class T> static void test(std::mt19937&\
    \ rng,int n) {\n    using V = std::vector<T>;\n    int count = 1<<n;\n    V f(count),w(count),c(n+1);\n\
    \    for (int s = 1; s < count; ++s) f[s] = int(rng()%120)-60;\n    for (auto&\
    \ x : w) x = int(rng()%120)-60;\n    for (auto& x : c) x = int(rng()%120)-60;\n\
    \    V ans(count),projection(n+1);\n    std::vector<V> partitions(count,V(n+1));\n\
    \    partitions[0][0] = 1;\n    for (int s = 1; s < count; ++s) {\n        int\
    \ bit = s&-s, rest = s^bit;\n        for (int z = rest;; z = (z-1)&rest) {\n \
    \           for (int k = 1; k <= n; ++k)\n                partitions[s][k] +=\
    \ f[z|bit]*partitions[rest^z][k-1];\n            if (!z) break;\n        }\n \
    \   }\n    for (int s = 0; s < count; ++s)\n        for (int k = 0; k <= n; ++k)\
    \ {\n            ans[s] += c[k]*partitions[s][k];\n            projection[k] +=\
    \ w[s]*partitions[s][k];\n        }\n    assert(sp::transform(f,c) == ans && sp::project(f,w)\
    \ == projection);\n    V e = sp::exp(f);\n    assert(sp::log(e) == f && e == sp::transform(f,V(n+1,1)));\n\
    \    f[0] = int(rng()%120)-60;\n    V coeff(int(rng()%14)),actual(count);\n  \
    \  for (auto& x : coeff) x = int(rng()%120)-60;\n    V p(count);p[0] = 1;\n  \
    \  auto powers = sp::power_projection(f,w,int(coeff.size()));\n    for (std::size_t\
    \ j = 0; j < coeff.size(); ++j) {\n        T oracle(0);\n        for (int s =\
    \ 0; s < count; ++s) {\n            actual[s] += coeff[j]*p[s];\n            oracle\
    \ += w[s]*p[s];\n        }\n        assert(oracle == powers[j]);\n        V q(count);\n\
    \        for (int s = 0; s < count; ++s)\n            for (int t = s;; t = (t-1)&s)\
    \ {\n                q[s] += p[t]*f[s^t];\n                if (!t) break;\n  \
    \          }\n        p.swap(q);\n    }\n    assert(actual == sp::compose(f,coeff));\n\
    }\n\ntemplate<class F> static void rejects(F f) {\n    try { f(); } catch (const\
    \ std::invalid_argument&) { return; }\n    assert(false);\n}\nint main() {\n \
    \   std::mt19937 rng(33035);\n    for (int i = 0; i < 300; ++i) {test<R<2>>(rng,i%7);test<R<12>>(rng,i%8);}\n\
    \    for (int i = 0; i < 4; ++i) test<R<101>>(rng,10);\n    using V = std::vector<R<12>>;\n\
    \    rejects([]{sp::exp(V{});});\n    rejects([]{sp::exp(V{0,0,0});});\n    rejects([]{sp::exp(V{1});});\n\
    \    rejects([]{sp::log(V{2});});\n    rejects([]{sp::transform(V{0,1},V{5});});\n\
    \    rejects([]{sp::project(V{1},V{0});});\n    rejects([]{sp::project(V{0,0},V{0});});\n\
    \    rejects([]{sp::power_projection(V{0},V{1},-1);});\n    assert(sp::power_projection(V{7},V{1},0).empty());\n\
    }\n"
  dependsOn:
  - fast/convolution/SetPartitions.hpp
  isVerificationFile: false
  path: tests/set_partitions.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/set_partitions.cpp
layout: document
redirect_from:
- /library/tests/set_partitions.cpp
- /library/tests/set_partitions.cpp.html
title: tests/set_partitions.cpp
---
