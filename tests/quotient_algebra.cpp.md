---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/math/QuotientAlgebra.hpp
    title: "\u5546\u96C6\u5408\u4E0A\u306E Dirichlet \u7573\u307F\u8FBC\u307F\u30FB\
      \u9664\u7B97\u3068\u7D2F\u7A4D\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/math/QuotientAlgebra.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Prefix tables indexed by the\
    \ increasing distinct positive quotients of n.\n// Multiplication is Dirichlet\
    \ convolution, not entrywise multiplication.\n// The coefficient ring may be noncommutative.\n\
    template<class T>\nclass QuotientAlgebra {\n    using U = std::uint64_t;\n   \
    \ using Vec = std::vector<T>;\n    U n_;\n    int low_, high_;\n    std::vector<U>\
    \ reciprocal_;\n\n    void check(const Vec& a) const {\n        if (a.size() !=\
    \ std::size_t(size()))\n            throw std::invalid_argument(\"QuotientAlgebra:\
    \ shape\");\n    }\n    template<bool Reverse>\n    static T mul(const T& a,const\
    \ T& b) {\n        if constexpr (Reverse) return b*a;\n        else return a*b;\n\
    \    }\nprotected:\n    // g is either the other operand or the output currently\
    \ being solved.\n    template<bool Solve, bool Reverse, class SmallProduct = std::nullptr_t>\n\
    \    Vec run(const Vec& f,const Vec& rhs,const T& unit,SmallProduct small = nullptr)\
    \ const {\n        check(f);\n        check(rhs);\n        if constexpr (Solve)\
    \ {\n            if (!(unit*f[0] == T(1)) || !(f[0]*unit == T(1)))\n         \
    \       throw std::invalid_argument(\"QuotientAlgebra: inverse\");\n        }\n\
    \        Vec a(low_+1,T(0)), b(low_+1,T(0)), out(size(),T(0));\n        for (int\
    \ i = 1; i <= low_; ++i) {\n            a[i] = i == 1 ? f[0] : f[i-1]-f[i-2];\n\
    \            b[i] = i == 1 ? rhs[0] : rhs[i-1]-rhs[i-2];\n        }\n        //\
    \ Sieve small coefficients. For division, b[i] first holds\n        // the unaccounted\
    \ part of the right hand side, then becomes g(i).\n        for (int i = 1; i <=\
    \ low_; ++i) {\n            int end = low_/i;\n            if constexpr (Solve)\
    \ {\n                b[i] = mul<Reverse>(unit,b[i]);\n                out[i-1]\
    \ = b[i];\n                for (int j = 2; j <= end; ++j)\n                  \
    \  b[i*j] = b[i*j]-mul<Reverse>(a[j],b[i]);\n            } else {\n          \
    \      for (int j = 1; j <= end; ++j)\n                    out[i*j-1] = out[i*j-1]+a[j]*b[i];\n\
    \            }\n        }\n        for (int i = 1; i < low_; ++i) out[i] = out[i]+out[i-1];\n\
    \n        const Vec& g = Solve ? out : rhs;\n        if constexpr (!std::is_same_v<SmallProduct,std::nullptr_t>)\
    \ {\n            // small supplies the i,j <= low_ rectangle at all remaining\
    \ points.\n            if constexpr (Reverse) small(b,a,out);\n            else\
    \ small(a,b,out);\n            for (int d = high_; d > 0; --d) {\n           \
    \     int row = size()-d;\n                // At most one index can exceed low_.\
    \ Isolate a[1]*g[row].\n                T z = out[row]+mul<Reverse>(f[row]-f[low_-1],b[1])\n\
    \                              -mul<Reverse>(a[1],g[low_-1]);\n              \
    \  for (int i = 2; i <= high_/d; ++i) {\n                    int j = size()-i*d;\n\
    \                    z = z+mul<Reverse>(a[i],g[j]-g[low_-1])\n               \
    \          +mul<Reverse>(f[j]-f[low_-1],b[i]);\n                }\n          \
    \      if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n      \
    \          else out[row] = z+a[1]*g[row];\n            }\n            return out;\n\
    \        }\n        int root = 1;\n        for (int d = high_; d > 0; --d) {\n\
    \            U x = n_/d;\n            while (U(root+1)*(root+1) <= x) ++root;\n\
    \            int row = size()-d;\n            // Hyperbola split at floor(sqrt(x));\
    \ keep the term\n            // f(1)*G(x) separate, since G(x) may still be unknown.\n\
    \            T z = mul<Reverse>(f[row],b[1])-mul<Reverse>(f[root-1],g[root-1]);\n\
    \            int split = high_/d;\n            for (int i = 2; i <= split; ++i)\
    \ {\n                int j = size()-i*d;\n                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n\
    \            }\n            for (int i = split+1; i <= root; ++i) {\n        \
    \        // x*i < 2^63, so the rounded-up reciprocal is exact here.\n        \
    \        int j = int((__uint128_t(x)*reciprocal_[i])>>64)-1;\n               \
    \ z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n            }\n    \
    \        if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n    \
    \        else out[row] = z+a[1]*g[row];\n        }\n        return out;\n    }\n\
    \npublic:\n    explicit QuotientAlgebra(U n) : n_(n), low_(1) {\n        if (!n)\
    \ throw std::invalid_argument(\"QuotientAlgebra: zero\");\n        if (n >= (U(1)<<42))\
    \ throw std::length_error(\"QuotientAlgebra: size\");\n        while (U(low_+1)*(low_+1)\
    \ <= n) ++low_;\n        high_ = int(n/(low_+1));\n        reciprocal_.resize(low_+1);\n\
    \        for (int i = 2; i <= low_; ++i) reciprocal_[i] = ~U(0)/i+1;\n    }\n\n\
    \    int size() const { return low_+high_; }\n    U point(int i) const {\n   \
    \     if (i < 0 || i >= size()) throw std::out_of_range(\"QuotientAlgebra: index\"\
    );\n        return i < low_ ? U(i+1) : n_/(size()-i);\n    }\n    int index(U\
    \ x) const {\n        if (x > 0 && x <= U(low_)) return int(x)-1;\n        if\
    \ (x > U(low_) && x <= n_) {\n            U d = n_/x;\n            if (n_/d ==\
    \ x) return size()-int(d);\n        }\n        throw std::out_of_range(\"QuotientAlgebra:\
    \ not a quotient\");\n    }\n\n    Vec product(const Vec& f,const Vec& g) const\
    \ {\n        return run<false,false>(f,g,T(1));\n    }\n    // Return g such that\
    \ f*g=h. Supply the two-sided inverse of f(1).\n    Vec solve_left(const Vec&\
    \ f,const Vec& h,const T& unit) const {\n        return run<true,false>(f,h,unit);\n\
    \    }\n    // Return g such that g*f=h.\n    Vec solve_right(const Vec& f,const\
    \ Vec& h,const T& unit) const {\n        return run<true,true>(f,h,unit);\n  \
    \  }\n    Vec inverse(const Vec& f,const T& unit) const {\n        return solve_left(f,Vec(size(),T(1)),unit);\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/quotient_algebra.cpp\"\n\
    #include <array>\n#include <cassert>\n#line 5 \"tests/quotient_algebra.cpp\"\n\
    #include <iostream>\n#include <random>\n#include <set>\n#line 10 \"tests/quotient_algebra.cpp\"\
    \nusing namespace std;using eez::fast::QuotientAlgebra;\nstruct R{\n array<int,4>a;R()=delete;R(int\
    \ d):a{d,0,0,d}{}explicit R(array<int,4> b):a(b){}\n R operator+(const R& b)const{R\
    \ r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]+b.a[i])%6;return r;}\n R operator-(const\
    \ R& b)const{R r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]-b.a[i]+6)%6;return r;}\n\
    \ R operator*(const R& b)const{R r(0);for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int\
    \ k=0;k<2;++k)r.a[i*2+j]=(r.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%6;return r;}\n bool\
    \ operator==(const R&)const=default;\n};\nusing V=vector<R>;\nV conv(const V&a,const\
    \ V&b){\n int n=a.size()-1;V v(n+1,R(0));\n for(int i=1;i<=n;++i)for(int j=1;j<=n/i;++j)v[i*j]=v[i*j]+a[i]*b[j];\n\
    \ return v;\n}\nV prefix(const V& a,const QuotientAlgebra<R>& q){\n V s(a.size(),R(0));for(size_t\
    \ i=1;i<a.size();++i)s[i]=s[i-1]+a[i];\n V p;for(int i=0;i<q.size();++i)p.push_back(s[q.point(i)]);return\
    \ p;\n}\nvoid test(mt19937& g,int n){\n QuotientAlgebra<R> q(n);\n set<uint64_t>\
    \ vals;for(int i=1;i<=n;++i)vals.insert(n/i);\n assert((int)vals.size()==q.size());\n\
    \ int idx=0;for(auto x:vals){assert(q.point(idx)==x&&q.index(x)==idx);++idx;}\n\
    \ V a(n+1,R(0)),b(n+1,R(0)),h(n+1,R(0));for(auto* v:{&a,&b,&h})for(int j=1;j<=n;++j)for(int\
    \ i=0;i<4;++i)(*v)[j].a[i]=g()%6;\n R unit(0);\n switch(g()%3){\n  case 0:a[1]=R(1);unit=R(1);break;\n\
    \  case 1:a[1]=R({1,2,0,1});unit=R({1,4,0,1});break;\n  default:a[1]=R({0,1,5,0});unit=R({0,5,1,0});break;\n\
    \ }\n auto A=prefix(a,q),B=prefix(b,q),H=prefix(h,q);\n auto AB=prefix(conv(a,b),q),BA=prefix(conv(b,a),q);\n\
    \ assert(q.product(A,B)==AB&&q.product(B,A)==BA);\n assert(q.solve_left(A,AB,unit)==B&&q.solve_right(A,BA,unit)==B);\n\
    \ assert(q.product(A,q.solve_left(A,H,unit))==H&&q.product(q.solve_right(A,H,unit),A)==H);\n\
    \ V id(q.size(),R(1)),I=q.inverse(A,unit);\n assert(q.product(A,I)==id&&q.product(I,A)==id);\n\
    \ V check(n+1,R(0));check[1]=unit;\n for(int i=2;i<=n;++i){\n  R s(0);for(int\
    \ j=2;j<=i;++j)if(i%j==0)s=s+a[j]*check[i/j];\n  check[i]=R(0)-unit*s;\n }\n assert(I==prefix(check,q));\n\
    }\nint main(){\n mt19937 g(628719);\n for(int n=1;n<=310;++n)test(g,n);\n for(int\
    \ i=0;i<1520;++i)test(g,1+g()%400);\n for(int n:{999,1000,1023,1024,1025,4225})test(g,n);\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<invalid_argument>([]{QuotientAlgebra<R>\
    \ q(0);});\n fail.operator()<length_error>([]{QuotientAlgebra<R> q(uint64_t(1)<<42);});\n\
    \ QuotientAlgebra<R> q(39);V a(q.size(),R(1));\n fail.operator()<out_of_range>([&]{q.point(-1);});fail.operator()<out_of_range>([&]{q.point(q.size());});\n\
    \ fail.operator()<out_of_range>([&]{q.index(0);});fail.operator()<out_of_range>([&]{q.index(10);});\n\
    \ fail.operator()<invalid_argument>([&]{q.product(a,{});});fail.operator()<invalid_argument>([&]{q.inverse(a,R(0));});\n\
    \ a[0]=R(2);fail.operator()<invalid_argument>([&]{q.solve_left(a,a,R(2));});\n\
    \ cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/math/QuotientAlgebra.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <iostream>\n#include <random>\n#include\
    \ <set>\n#include <stdexcept>\n#include <vector>\nusing namespace std;using eez::fast::QuotientAlgebra;\n\
    struct R{\n array<int,4>a;R()=delete;R(int d):a{d,0,0,d}{}explicit R(array<int,4>\
    \ b):a(b){}\n R operator+(const R& b)const{R r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]+b.a[i])%6;return\
    \ r;}\n R operator-(const R& b)const{R r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]-b.a[i]+6)%6;return\
    \ r;}\n R operator*(const R& b)const{R r(0);for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int\
    \ k=0;k<2;++k)r.a[i*2+j]=(r.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%6;return r;}\n bool\
    \ operator==(const R&)const=default;\n};\nusing V=vector<R>;\nV conv(const V&a,const\
    \ V&b){\n int n=a.size()-1;V v(n+1,R(0));\n for(int i=1;i<=n;++i)for(int j=1;j<=n/i;++j)v[i*j]=v[i*j]+a[i]*b[j];\n\
    \ return v;\n}\nV prefix(const V& a,const QuotientAlgebra<R>& q){\n V s(a.size(),R(0));for(size_t\
    \ i=1;i<a.size();++i)s[i]=s[i-1]+a[i];\n V p;for(int i=0;i<q.size();++i)p.push_back(s[q.point(i)]);return\
    \ p;\n}\nvoid test(mt19937& g,int n){\n QuotientAlgebra<R> q(n);\n set<uint64_t>\
    \ vals;for(int i=1;i<=n;++i)vals.insert(n/i);\n assert((int)vals.size()==q.size());\n\
    \ int idx=0;for(auto x:vals){assert(q.point(idx)==x&&q.index(x)==idx);++idx;}\n\
    \ V a(n+1,R(0)),b(n+1,R(0)),h(n+1,R(0));for(auto* v:{&a,&b,&h})for(int j=1;j<=n;++j)for(int\
    \ i=0;i<4;++i)(*v)[j].a[i]=g()%6;\n R unit(0);\n switch(g()%3){\n  case 0:a[1]=R(1);unit=R(1);break;\n\
    \  case 1:a[1]=R({1,2,0,1});unit=R({1,4,0,1});break;\n  default:a[1]=R({0,1,5,0});unit=R({0,5,1,0});break;\n\
    \ }\n auto A=prefix(a,q),B=prefix(b,q),H=prefix(h,q);\n auto AB=prefix(conv(a,b),q),BA=prefix(conv(b,a),q);\n\
    \ assert(q.product(A,B)==AB&&q.product(B,A)==BA);\n assert(q.solve_left(A,AB,unit)==B&&q.solve_right(A,BA,unit)==B);\n\
    \ assert(q.product(A,q.solve_left(A,H,unit))==H&&q.product(q.solve_right(A,H,unit),A)==H);\n\
    \ V id(q.size(),R(1)),I=q.inverse(A,unit);\n assert(q.product(A,I)==id&&q.product(I,A)==id);\n\
    \ V check(n+1,R(0));check[1]=unit;\n for(int i=2;i<=n;++i){\n  R s(0);for(int\
    \ j=2;j<=i;++j)if(i%j==0)s=s+a[j]*check[i/j];\n  check[i]=R(0)-unit*s;\n }\n assert(I==prefix(check,q));\n\
    }\nint main(){\n mt19937 g(628719);\n for(int n=1;n<=310;++n)test(g,n);\n for(int\
    \ i=0;i<1520;++i)test(g,1+g()%400);\n for(int n:{999,1000,1023,1024,1025,4225})test(g,n);\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<invalid_argument>([]{QuotientAlgebra<R>\
    \ q(0);});\n fail.operator()<length_error>([]{QuotientAlgebra<R> q(uint64_t(1)<<42);});\n\
    \ QuotientAlgebra<R> q(39);V a(q.size(),R(1));\n fail.operator()<out_of_range>([&]{q.point(-1);});fail.operator()<out_of_range>([&]{q.point(q.size());});\n\
    \ fail.operator()<out_of_range>([&]{q.index(0);});fail.operator()<out_of_range>([&]{q.index(10);});\n\
    \ fail.operator()<invalid_argument>([&]{q.product(a,{});});fail.operator()<invalid_argument>([&]{q.inverse(a,R(0));});\n\
    \ a[0]=R(2);fail.operator()<invalid_argument>([&]{q.solve_left(a,a,R(2));});\n\
    \ cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/math/QuotientAlgebra.hpp
  isVerificationFile: false
  path: tests/quotient_algebra.cpp
  requiredBy: []
  timestamp: '2026-12-30 19:08:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/quotient_algebra.cpp
layout: document
redirect_from:
- /library/tests/quotient_algebra.cpp
- /library/tests/quotient_algebra.cpp.html
title: tests/quotient_algebra.cpp
---
