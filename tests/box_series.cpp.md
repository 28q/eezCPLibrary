---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/BoxSeries.hpp
    title: "\u591A\u5909\u6570 FPS \u306E\u5909\u6570\u5225\u6253\u3061\u5207\u308A\
      \u4ED8\u304D\u7A4D\u30FB\u9006\u5143\u30FB\u8EE2\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/BoxSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Mixed-radix\
    \ truncation modulo x_i^shape[i]. The first axis varies fastest.\n// Transform(v,\
    \ false) turns cyclic convolution into pointwise product;\n// Transform(v, true)\
    \ is its normalized inverse. Exact commutative ring.\ntemplate<class F, class\
    \ Transform>\nclass BoxSeries {\n    using Vec = std::vector<F>;\n    using Shape\
    \ = std::vector<int>;\n    Shape shape_;\n    int n_ = 1;\n    Transform transform_;\n\
    \n    void check(const Vec& a) const {\n        if (a.size() != std::size_t(n_))\
    \ throw std::invalid_argument(\"box volume mismatch\");\n    }\n    void run(Vec&\
    \ a, bool inverse) {\n        const auto n = a.size();\n        transform_(a,\
    \ inverse);\n        if (a.size() != n) throw std::invalid_argument(\"transform\
    \ resized vector\");\n    }\n\n    // For i+j=s < volume, chi(s)-chi(i)-chi(j)\
    \ counts carries\n    // across the k-1 internal radix boundaries, modulo k.\n\
    \    Vec product(const Shape& shape, const Vec& a, const Vec& b, int n) {\n  \
    \      if (n == 1) return {a[0]*b[0]};\n        const int k = int(shape.size());\n\
    \        const int length = int(std::bit_ceil(unsigned(2*n-1)));\n        std::vector<unsigned\
    \ char> chi(n, 0);\n        int stride = 1;\n        for (int t = 1; t < k; ++t)\
    \ {\n            stride *= shape[t-1];\n            for (int block = 1, i = stride;\
    \ i < n; ++block, i += stride) {\n                const int delta = block % k;\n\
    \                for (int j = i; j < i+stride; ++j) {\n                    int\
    \ c = chi[j] + delta;\n                    chi[j] = static_cast<unsigned char>(c\
    \ < k ? c : c-k);\n                }\n            }\n        }\n        std::vector<Vec>\
    \ x(k, Vec(length, F(0))), y(k, Vec(length, F(0)));\n        for (int i = 0; i\
    \ < n; ++i) x[chi[i]][i] = a[i], y[chi[i]][i] = b[i];\n        for (int c = 0;\
    \ c < k; ++c) {\n            run(x[c], false);\n            run(y[c], false);\n\
    \        }\n        // Form the cyclic product in the carry coordinate at each\
    \ frequency.\n        Vec z(k, F(0));\n        for (int f = 0; f < length; ++f)\
    \ {\n            std::fill(z.begin(), z.end(), F(0));\n            for (int i\
    \ = 0; i < k; ++i) {\n                const F u = x[i][f];\n                for\
    \ (int j = 0; j < k-i; ++j) z[i+j] = z[i+j] + u*y[j][f];\n                for\
    \ (int j = k-i; j < k; ++j) z[i+j-k] = z[i+j-k] + u*y[j][f];\n            }\n\
    \            for (int i = 0; i < k; ++i) x[i][f] = z[i];\n        }\n        for\
    \ (auto& row : x) run(row, true);\n        Vec out;\n        out.reserve(n);\n\
    \        for (int i = 0; i < n; ++i) out.push_back(x[chi[i]][i]);\n        return\
    \ out;\n    }\n\n    // Lift along the last axis over the smaller quotient ring.\n\
    \    // If a*g = 1 + X^h r, extend by appending -g*r mod X^(d-h).\n    Vec invert(Shape\
    \ shape, const Vec& a, const F& unit, int n) {\n        if (n == 1) return {unit};\n\
    \        const int d = shape.back(), h = (d+1)/2, slice = n/d;\n        const\
    \ int low = h*slice;\n        Shape half = shape;\n        if (h == 1) half.pop_back();\n\
    \        else half.back() = h;\n        Vec g = invert(std::move(half), a, unit,\
    \ low);\n        g.resize(n, F(0));\n        Vec r = product(shape, a, g, n);\n\
    \        r.erase(r.begin(), r.begin()+low);\n        if (d-h == 1) shape.pop_back();\n\
    \        else shape.back() = d-h;\n        Vec extra = product(shape, g, r, n-low);\n\
    \        for (int i = low; i < n; ++i) g[i] = F(0) - extra[i-low];\n        return\
    \ g;\n    }\n\npublic:\n    BoxSeries(const Shape& dimensions, Transform transform)\n\
    \        : transform_(std::move(transform)) {\n        for (int d : dimensions)\
    \ {\n            if (d <= 0) throw std::invalid_argument(\"nonpositive radix\"\
    );\n            if (d > (1 << 29)/n_) throw std::length_error(\"box volume\");\n\
    \            if (d != 1) shape_.push_back(d);\n            n_ *= d;\n        }\n\
    \    }\n    int size() const { return n_; }\n\n    Vec multiply(const Vec& a,\
    \ const Vec& b) {\n        check(a); check(b);\n        return product(shape_,\
    \ a, b, n_);\n    }\n    Vec transpose(const Vec& a, const Vec& weights) {\n \
    \       check(a); check(weights);\n        Vec out = product(shape_, a, Vec(weights.rbegin(),\
    \ weights.rend()), n_);\n        std::reverse(out.begin(), out.end());\n     \
    \   return out;\n    }\n    Vec inverse(const Vec& a, const F& inv_constant) {\n\
    \        check(a);\n        if (!(a[0]*inv_constant == F(1))) throw std::invalid_argument(\"\
    invalid inverse\");\n        return invert(shape_, a, inv_constant, n_);\n   \
    \ }\n};\n} // namespace eez::fast\n#line 2 \"tests/box_series.cpp\"\n#include\
    \ <cassert>\n#include <random>\nstruct F{\n int v;\n explicit F(int x):v((x%289+289)%289){}\n\
    \ bool operator==(const F&)const=default;\n F operator+(F x)const{return F(v+x.v);}\n\
    \ F operator-(F x)const{return F(v-x.v);}\n F operator*(F x)const{return F(v*x.v);}\n\
    };\nF pow(F a,int p){F z(1);for(;p;p>>=1,a=a*a)if(p&1)z=z*a;return z;}\nusing\
    \ V=std::vector<F>;\nvoid transform(V& a,bool inverse){\n int n=a.size();assert(272%n==0);\n\
    \ auto r=pow(F(3),272/n);if(inverse)r=pow(r,271);\n V b(n,F(0));\n for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)b[i]=b[i]+a[j]*pow(r,i*j);\n if(inverse)for(auto& x:b)x=x*pow(F(n),271);\n\
    \ a.swap(b);\n}\nV direct(const std::vector<int>&s,const V&a,const V&b){\n int\
    \ n=a.size();V c(n,F(0));\n for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n  int x=i,y=j;bool\
    \ keep=true;\n  for(int d:s){keep=keep&&(x%d+y%d<d);x/=d;y/=d;}\n  if(keep)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \ }\n return c;\n}\nF dot(const V&a,const V&b){F x(0);for(size_t i=0;i<a.size();++i)x=x+a[i]*b[i];return\
    \ x;}\nint main(){\n std::mt19937 rng(51377);\n for(auto s:std::vector<std::vector<int>>{{},{1,1},{7},{2,3},{2,2,2},{1,2,2,1,2}}){\n\
    \  eez::fast::BoxSeries<F,decltype(&transform)> box(s,transform);\n  int n=box.size();\n\
    \  for(int tc=0;tc<220;++tc){\n   V a(n,F(0)),b=a,w=a;\n   for(int i=0;i<n;++i){a[i]=F(int(rng()%289));b[i]=F(int(rng()%289));w[i]=F(int(rng()%289));}\n\
    \   if(n>1&&tc%2)a[1]=F(17);\n   if(a[0].v%17==0)a[0]=F(1);\n   assert(box.multiply(a,b)==direct(s,a,b));\n\
    \   auto t=box.transpose(a,w);\n   for(int j=0;j<n;++j){V u(n,F(0));u[j]=F(1);assert(t[j]==dot(direct(s,a,u),w));}\n\
    \   V z(n,F(0));z[0]=pow(a[0],271);\n   for(int j=1;j<n;++j)z[j]=F(0)-direct(s,a,z)[j]*z[0];\n\
    \   assert(box.inverse(a,z[0])==z&&direct(s,a,z)[0]==F(1));\n  }\n }\n int bad=0;\n\
    \ try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({0},transform);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({1<<29,2},transform);}catch(const\
    \ std::length_error&){++bad;}\n eez::fast::BoxSeries<F,decltype(&transform)> box({2},transform);\n\
    \ try{(void)box.inverse({F(17),F(2)},F(1));}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)box.multiply({},{});}catch(const std::invalid_argument&){++bad;}\n\
    \ auto change=[](V& a,bool){a.pop_back();};\n eez::fast::BoxSeries<F,decltype(change)>\
    \ malformed({2},change);\n try{(void)malformed.transpose({F(1),F(0)},{F(0),F(0)});}catch(const\
    \ std::invalid_argument&){++bad;}\n assert(bad==5);\n}\n"
  code: "#include \"../fast/fps/BoxSeries.hpp\"\n#include <cassert>\n#include <random>\n\
    struct F{\n int v;\n explicit F(int x):v((x%289+289)%289){}\n bool operator==(const\
    \ F&)const=default;\n F operator+(F x)const{return F(v+x.v);}\n F operator-(F\
    \ x)const{return F(v-x.v);}\n F operator*(F x)const{return F(v*x.v);}\n};\nF pow(F\
    \ a,int p){F z(1);for(;p;p>>=1,a=a*a)if(p&1)z=z*a;return z;}\nusing V=std::vector<F>;\n\
    void transform(V& a,bool inverse){\n int n=a.size();assert(272%n==0);\n auto r=pow(F(3),272/n);if(inverse)r=pow(r,271);\n\
    \ V b(n,F(0));\n for(int i=0;i<n;++i)for(int j=0;j<n;++j)b[i]=b[i]+a[j]*pow(r,i*j);\n\
    \ if(inverse)for(auto& x:b)x=x*pow(F(n),271);\n a.swap(b);\n}\nV direct(const\
    \ std::vector<int>&s,const V&a,const V&b){\n int n=a.size();V c(n,F(0));\n for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j){\n  int x=i,y=j;bool keep=true;\n  for(int\
    \ d:s){keep=keep&&(x%d+y%d<d);x/=d;y/=d;}\n  if(keep)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \ }\n return c;\n}\nF dot(const V&a,const V&b){F x(0);for(size_t i=0;i<a.size();++i)x=x+a[i]*b[i];return\
    \ x;}\nint main(){\n std::mt19937 rng(51377);\n for(auto s:std::vector<std::vector<int>>{{},{1,1},{7},{2,3},{2,2,2},{1,2,2,1,2}}){\n\
    \  eez::fast::BoxSeries<F,decltype(&transform)> box(s,transform);\n  int n=box.size();\n\
    \  for(int tc=0;tc<220;++tc){\n   V a(n,F(0)),b=a,w=a;\n   for(int i=0;i<n;++i){a[i]=F(int(rng()%289));b[i]=F(int(rng()%289));w[i]=F(int(rng()%289));}\n\
    \   if(n>1&&tc%2)a[1]=F(17);\n   if(a[0].v%17==0)a[0]=F(1);\n   assert(box.multiply(a,b)==direct(s,a,b));\n\
    \   auto t=box.transpose(a,w);\n   for(int j=0;j<n;++j){V u(n,F(0));u[j]=F(1);assert(t[j]==dot(direct(s,a,u),w));}\n\
    \   V z(n,F(0));z[0]=pow(a[0],271);\n   for(int j=1;j<n;++j)z[j]=F(0)-direct(s,a,z)[j]*z[0];\n\
    \   assert(box.inverse(a,z[0])==z&&direct(s,a,z)[0]==F(1));\n  }\n }\n int bad=0;\n\
    \ try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({0},transform);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({1<<29,2},transform);}catch(const\
    \ std::length_error&){++bad;}\n eez::fast::BoxSeries<F,decltype(&transform)> box({2},transform);\n\
    \ try{(void)box.inverse({F(17),F(2)},F(1));}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)box.multiply({},{});}catch(const std::invalid_argument&){++bad;}\n\
    \ auto change=[](V& a,bool){a.pop_back();};\n eez::fast::BoxSeries<F,decltype(change)>\
    \ malformed({2},change);\n try{(void)malformed.transpose({F(1),F(0)},{F(0),F(0)});}catch(const\
    \ std::invalid_argument&){++bad;}\n assert(bad==5);\n}\n"
  dependsOn:
  - fast/fps/BoxSeries.hpp
  isVerificationFile: false
  path: tests/box_series.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/box_series.cpp
layout: document
redirect_from:
- /library/tests/box_series.cpp
- /library/tests/box_series.cpp.html
title: tests/box_series.cpp
---
