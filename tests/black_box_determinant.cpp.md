---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/BlackBoxDeterminant.hpp
    title: "\u884C\u5217\u30D9\u30AF\u30C8\u30EB\u7A4D\u306B\u3088\u308B\u30D6\u30E9\
      \u30C3\u30AF\u30DC\u30C3\u30AF\u30B9\u884C\u5217\u5F0F\uFF08\u691C\u8A3C\u4ED8\
      \u304D\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/BlackBoxDeterminant.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::black_box {\n//\
    \ The random stream only affects whether a certificate is found.\n// apply must\
    \ be one fixed linear map over the exact field F.\nenum class Status { invertible,\
    \ singular, unknown };\ntemplate<class F> struct Certificate {\n    int n;\n \
    \   Status status;\n    F determinant;\n    std::vector<F> kernel, diagonal, row,\
    \ column, relation;\n};\n\nnamespace detail {\ntemplate<class F> using Vec = std::vector<F>;\n\
    template<class F, class Apply>\nVec<F> product(Apply& apply, const Vec<F>& x)\
    \ {\n    Vec<F> y = apply(x);\n    if (y.size() != x.size()) throw std::invalid_argument(\"\
    matrix-vector dimension\");\n    return y;\n}\ntemplate<class F>\nvoid scale(Vec<F>&\
    \ x, const Vec<F>& d) {\n    for (std::size_t i = 0; i < x.size(); ++i) x[i] =\
    \ x[i] * d[i];\n}\ntemplate<class F>\nbool zero(const Vec<F>& x) {\n    return\
    \ std::all_of(x.begin(), x.end(), [](const F& a) { return a == F(0); });\n}\n\n\
    // Berlekamp--Massey. Keep the order separately: trailing zero\n// feedback coefficients\
    \ are meaningful for an initial transient.\ntemplate<class F>\nVec<F> minimal(const\
    \ Vec<F>& s) {\n    Vec<F> c{F(1)}, backup{F(1)};\n    F prev(1);\n    int len\
    \ = 0, shift = 1;\n    for (int r = 0; r < int(s.size()); ++r) {\n        F delta\
    \ = s[r];\n        for (int j = 1; j <= len; ++j) delta = delta + c[j] * s[r-j];\n\
    \        if (delta == F(0)) { ++shift; continue; }\n        const F coeff = delta\
    \ * prev.inv();\n        const bool grow = 2 * len <= r;\n        Vec<F> old;\n\
    \        if (grow) old = c;\n        if (c.size() < backup.size() + shift)\n \
    \           c.resize(backup.size() + shift, F(0));\n        for (int j = 0; j\
    \ < int(backup.size()); ++j)\n            c[j+shift] = c[j+shift] - coeff * backup[j];\n\
    \        if (grow) {\n            len = r + 1 - len;\n            backup = std::move(old);\n\
    \            prev = delta;\n            shift = 1;\n        } else ++shift;\n\
    \    }\n    c.resize(len + 1, F(0));\n    std::reverse(c.begin(), c.end());\n\
    \    return c;\n}\ntemplate<class F, class Apply>\nVec<F> polynomial(const Certificate<F>&\
    \ c, Apply& apply) {\n    Vec<F> s(2*c.n, F(0)), x = c.column;\n    for (int k\
    \ = 0; k < 2*c.n; ++k) {\n        F t(0);\n        for (int i = 0; i < c.n; ++i)\
    \ t = t + c.row[i] * x[i];\n        s[k] = t;\n        if (k + 1 != 2*c.n) {\n\
    \            scale(x, c.diagonal);\n            x = product(apply, x);\n     \
    \   }\n    }\n    return minimal(s);\n}\ntemplate<class F>\nF det(const Certificate<F>&\
    \ c) {\n    F d(1);\n    for (const F& a : c.diagonal) d = d * a;\n    if (c.n\
    \ % 2) d = F(0) - d;\n    return c.relation[0] * d.inv();\n}\n// D * ((p(x) -\
    \ p(0))/x)(A D) * rhs, p monic of positive degree.\ntemplate<class F, class Apply>\n\
    Vec<F> quotient(const Certificate<F>& c, Apply& apply, const Vec<F>& rhs) {\n\
    \    Vec<F> x = rhs;\n    for (int j = int(c.relation.size())-2; j >= 1; --j)\
    \ {\n        scale(x, c.diagonal);\n        x = product(apply, x);\n        for\
    \ (int i = 0; i < c.n; ++i) x[i] = x[i] + c.relation[j] * rhs[i];\n    }\n   \
    \ scale(x, c.diagonal);\n    return x;\n}\ntemplate<class F>\nbool shape(const\
    \ Certificate<F>& c) {\n    const auto n = std::size_t(c.n);\n    return c.status\
    \ == Status::invertible && c.kernel.empty() &&\n           c.diagonal.size() ==\
    \ n && c.row.size() == n && c.column.size() == n &&\n           c.relation.size()\
    \ == n+1 && c.relation.back() == F(1) &&\n           !(c.relation.front() == F(0))\
    \ &&\n           std::none_of(c.diagonal.begin(), c.diagonal.end(),\n        \
    \                [](const F& a) { return a == F(0); });\n}\n} // namespace detail\n\
    \ntemplate<class F, class Apply, class Draw>\nCertificate<F> analyze(int n, Apply\
    \ apply, Draw draw, int trials = 3) {\n    if (n < 0 || trials < 0) throw std::invalid_argument(\"\
    negative size or trials\");\n    if (n > INT_MAX/4) throw std::length_error(\"\
    matrix dimension\");\n    if (!n) return {0, Status::invertible, F(1), {}, {},\
    \ {}, {}, {F(1)}};\n    for (int round = 0; round < trials; ++round) {\n     \
    \   Certificate<F> c{n, Status::unknown, F(0), {}, {}, {}, {}, {}};\n        for\
    \ (auto* w : {&c.diagonal, &c.row, &c.column}) {\n            w->reserve(n);\n\
    \            for (int i = 0; i < n; ++i) w->push_back(draw());\n        }\n  \
    \      for (F& a : c.diagonal) if (a == F(0)) a = F(1);\n        c.relation =\
    \ detail::polynomial(c, apply);\n        if (c.relation.front() == F(0)) {\n \
    \           auto z = detail::quotient(c, apply, c.column);\n            if (!detail::zero(z)\
    \ && detail::zero(detail::product(apply, z)))\n                return {n, Status::singular,\
    \ F(0), std::move(z), {}, {}, {}, {}};\n        } else if (int(c.relation.size())\
    \ == n+1) {\n            c.determinant = detail::det(c);\n            c.status\
    \ = Status::invertible;\n            return c;\n        }\n    }\n    return {n,\
    \ Status::unknown, F(0), {}, {}, {}, {}, {}};\n}\n\ntemplate<class F, class Apply>\n\
    bool verify(const Certificate<F>& c, Apply apply) {\n    if (c.n < 0 || c.n >\
    \ INT_MAX/4) return false;\n    if (c.status == Status::singular)\n        return\
    \ c.determinant == F(0) && c.kernel.size() == std::size_t(c.n) &&\n          \
    \     c.diagonal.empty() && c.row.empty() && c.column.empty() && c.relation.empty()\
    \ &&\n               !detail::zero(c.kernel) && detail::zero(detail::product(apply,\
    \ c.kernel));\n    return detail::shape(c) && detail::det(c) == c.determinant\
    \ &&\n           detail::polynomial(c, apply) == c.relation;\n}\n\n// Use a verified\
    \ invertible certificate for the same operator.\n// Re-evaluate only the residual,\
    \ not the full scalar recurrence.\ntemplate<class F, class Apply>\nstd::vector<F>\
    \ solve(const Certificate<F>& c, Apply apply, const std::vector<F>& rhs) {\n \
    \   if (c.n < 0 || c.n > INT_MAX/4 || rhs.size() != std::size_t(c.n))\n      \
    \  throw std::invalid_argument(\"right-hand side dimension\");\n    if (!detail::shape(c)\
    \ || !(detail::det(c) == c.determinant))\n        throw std::logic_error(\"invertible\
    \ certificate required\");\n    if (!c.n) return {};\n    auto x = detail::quotient(c,\
    \ apply, rhs);\n    const F a = F(0) - c.relation.front().inv();\n    for (auto&\
    \ t : x) t = t * a;\n    if (!(detail::product(apply, x) == rhs)) throw std::logic_error(\"\
    nonzero residual\");\n    return x;\n}\n} // namespace eez::fast::black_box\n\
    #line 2 \"tests/black_box_determinant.cpp\"\n#include <cassert>\n#include <random>\n\
    using namespace eez::fast::black_box;\nstruct K{\n int x;static constexpr int\
    \ m=998244353; explicit K(int s):x(s<0?s+m:s%m){}\n K operator+(K y)const{return\
    \ K(x+y.x);}K operator-(K y)const{return K(x-y.x);}\n K operator*(K y)const{return\
    \ K(int(1LL*x*y.x%m));}\n bool operator==(const K&)const=default;\n K inv()const{K\
    \ r(1),a=*this;for(int k=m-2;k;k>>=1){if(k&1)r=r*a;a=a*a;}return r;}\n};\nusing\
    \ F=K; using V=std::vector<F>;\nstruct E{int u,v;F a;};\nF gauss(int n,const std::vector<E>&e){\n\
    \ std::vector<V>a(n,V(n,F(0)));for(auto [u,v,x]:e)a[u][v]=a[u][v]+x;F d(1);\n\
    \ for(int i=0;i<n;++i){\n  int j=i;while(j<n&&a[j][i]==F(0))++j;if(j==n)return\
    \ F(0);\n  if(j!=i){std::swap(a[i],a[j]);d=F(0)-d;}\n  d=d*a[i][i];F iv=a[i][i].inv();\n\
    \  for(int z=i+1;z<n;++z)if(a[z][i]!=F(0)){F c=a[z][i]*iv;for(int k=i+1;k<n;++k)a[z][k]=a[z][k]-c*a[i][k];}\n\
    \ }\n return d;\n}\nstruct GF2{\n unsigned x;\n GF2(int a):x(unsigned(a)&1){}\n\
    \ GF2 operator+(GF2 b)const{return GF2(x^b.x);}\n GF2 operator-(GF2 b)const{return\
    \ GF2(x^b.x);}\n GF2 operator*(GF2 b)const{return GF2(x&b.x);}\n GF2 inv()const{assert(x);return\
    \ *this;}\n bool operator==(const GF2&)const=default;\n};\n\nint main(){\n std::mt19937\
    \ rng(49173);\n auto draw=[&]{return F(rng()%K::m);};\n int done=0, singular=0;\n\
    \ for(int it=0;it<600;++it){\n  int n=1+rng()%23;\n  std::vector<E> e;\n  for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)\n   if(i!=n-1||it%2)e.push_back({i,j,draw()});\n\
    \  auto apply=[&](const V& a){\n   V r(n,F(0));for(auto [u,v,x]:e)r[u]=r[u]+x*a[v];return\
    \ r;\n  };\n  auto w=gauss(n,e);auto c=analyze<F>(n,apply,draw,6);\n  if(c.status==Status::unknown){assert(!verify(c,apply));continue;}\n\
    \  ++done;assert(verify(c,apply)&&c.determinant==w);\n  if(c.status==Status::invertible){\n\
    \   V x(n,F(0));for(auto& a:x)a=draw();\n   assert(solve(c,apply,apply(x))==x);\n\
    \   c.determinant=c.determinant+F(1);\n   assert(!verify(c,apply));\n  }else{\n\
    \   ++singular;assert(w==F(0)&&apply(c.kernel)==V(n,F(0)));\n   c.kernel.assign(n,F(0));assert(!verify(c,apply));\n\
    \  }\n }\n assert(done>=595&&singular>=298);\n auto id=[](const std::vector<GF2>&\
    \ x){return x;};\n auto one=[](){return GF2(1);};\n auto c=analyze<GF2>(15,id,one,3);\n\
    \ assert(c.status==Status::unknown&&!verify(c,id));\n auto empty=analyze<GF2>(0,id,one,0);\n\
    \ assert(empty.status==Status::invertible&&verify(empty,id)&&solve(empty,id,{}).empty());\n\
    \ int bad=0;\n try{(void)analyze<GF2>(-1,id,one);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)analyze<GF2>(2,[](const auto&){return std::vector<GF2>{};},one);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==2);\n}\n"
  code: "#include \"../fast/linear-algebra/BlackBoxDeterminant.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::fast::black_box;\nstruct K{\n int x;static\
    \ constexpr int m=998244353; explicit K(int s):x(s<0?s+m:s%m){}\n K operator+(K\
    \ y)const{return K(x+y.x);}K operator-(K y)const{return K(x-y.x);}\n K operator*(K\
    \ y)const{return K(int(1LL*x*y.x%m));}\n bool operator==(const K&)const=default;\n\
    \ K inv()const{K r(1),a=*this;for(int k=m-2;k;k>>=1){if(k&1)r=r*a;a=a*a;}return\
    \ r;}\n};\nusing F=K; using V=std::vector<F>;\nstruct E{int u,v;F a;};\nF gauss(int\
    \ n,const std::vector<E>&e){\n std::vector<V>a(n,V(n,F(0)));for(auto [u,v,x]:e)a[u][v]=a[u][v]+x;F\
    \ d(1);\n for(int i=0;i<n;++i){\n  int j=i;while(j<n&&a[j][i]==F(0))++j;if(j==n)return\
    \ F(0);\n  if(j!=i){std::swap(a[i],a[j]);d=F(0)-d;}\n  d=d*a[i][i];F iv=a[i][i].inv();\n\
    \  for(int z=i+1;z<n;++z)if(a[z][i]!=F(0)){F c=a[z][i]*iv;for(int k=i+1;k<n;++k)a[z][k]=a[z][k]-c*a[i][k];}\n\
    \ }\n return d;\n}\nstruct GF2{\n unsigned x;\n GF2(int a):x(unsigned(a)&1){}\n\
    \ GF2 operator+(GF2 b)const{return GF2(x^b.x);}\n GF2 operator-(GF2 b)const{return\
    \ GF2(x^b.x);}\n GF2 operator*(GF2 b)const{return GF2(x&b.x);}\n GF2 inv()const{assert(x);return\
    \ *this;}\n bool operator==(const GF2&)const=default;\n};\n\nint main(){\n std::mt19937\
    \ rng(49173);\n auto draw=[&]{return F(rng()%K::m);};\n int done=0, singular=0;\n\
    \ for(int it=0;it<600;++it){\n  int n=1+rng()%23;\n  std::vector<E> e;\n  for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)\n   if(i!=n-1||it%2)e.push_back({i,j,draw()});\n\
    \  auto apply=[&](const V& a){\n   V r(n,F(0));for(auto [u,v,x]:e)r[u]=r[u]+x*a[v];return\
    \ r;\n  };\n  auto w=gauss(n,e);auto c=analyze<F>(n,apply,draw,6);\n  if(c.status==Status::unknown){assert(!verify(c,apply));continue;}\n\
    \  ++done;assert(verify(c,apply)&&c.determinant==w);\n  if(c.status==Status::invertible){\n\
    \   V x(n,F(0));for(auto& a:x)a=draw();\n   assert(solve(c,apply,apply(x))==x);\n\
    \   c.determinant=c.determinant+F(1);\n   assert(!verify(c,apply));\n  }else{\n\
    \   ++singular;assert(w==F(0)&&apply(c.kernel)==V(n,F(0)));\n   c.kernel.assign(n,F(0));assert(!verify(c,apply));\n\
    \  }\n }\n assert(done>=595&&singular>=298);\n auto id=[](const std::vector<GF2>&\
    \ x){return x;};\n auto one=[](){return GF2(1);};\n auto c=analyze<GF2>(15,id,one,3);\n\
    \ assert(c.status==Status::unknown&&!verify(c,id));\n auto empty=analyze<GF2>(0,id,one,0);\n\
    \ assert(empty.status==Status::invertible&&verify(empty,id)&&solve(empty,id,{}).empty());\n\
    \ int bad=0;\n try{(void)analyze<GF2>(-1,id,one);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)analyze<GF2>(2,[](const auto&){return std::vector<GF2>{};},one);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==2);\n}\n"
  dependsOn:
  - fast/linear-algebra/BlackBoxDeterminant.hpp
  isVerificationFile: false
  path: tests/black_box_determinant.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/black_box_determinant.cpp
layout: document
redirect_from:
- /library/tests/black_box_determinant.cpp
- /library/tests/black_box_determinant.cpp.html
title: tests/black_box_determinant.cpp
---
