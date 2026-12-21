---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/PolyEuclid.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9AD8\u901F\u9664\u7B97\u30FB\u62E1\u5F35 gcd\u30FB\
      \u6709\u7406\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/PolyEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html\n\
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
    \ eez::fast\n#line 3 \"tests/poly_euclid.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #line 7 \"tests/poly_euclid.cpp\"\n#include <random>\n#line 9 \"tests/poly_euclid.cpp\"\
    \nusing namespace std;\ntemplate<int p>struct Z{\n int v;Z(int x):v((x%p+p)%p){}\n\
    \ Z operator+(Z x)const{return v+x.v;}Z operator-(Z x)const{return v-x.v;}Z operator*(Z\
    \ x)const{return v*x.v;}bool operator==(Z x)const{return v==x.v;}\n Z inv()const{assert(v);for(int\
    \ i=1;i<p;++i)if(v*i%p==1)return i;abort();}\n};\ntemplate<class F>using P=vector<F>;\n\
    template<class F>void trim(P<F>& a){while(!a.empty()&&a.back()==F(0))a.pop_back();}\n\
    template<class F>P<F> raw(const P<F>& a,const P<F>& b){if(a.empty()||b.empty())return{};P<F>c(a.size()+b.size()-1,F(0));for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return\
    \ c;}\ntemplate<class F>P<F> sub(P<F>a,const P<F>&b){if(a.size()<b.size())a.resize(b.size(),F(0));for(size_t\
    \ i=0;i<b.size();++i)a[i]=a[i]-b[i];trim(a);return a;}\ntemplate<class F>pair<P<F>,P<F>>\
    \ divide(P<F>a,P<F>b){\n trim(a);trim(b);assert(!b.empty());if(a.size()<b.size())return{{},a};\n\
    \ int k=a.size()-b.size();P<F> q(k+1,F(0));auto kappa=b.back().inv();\n for(int\
    \ i=k;i>=0;--i){\n  q[i]=a.back()*kappa;for(size_t j=0;j<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];a.pop_back();\n\
    \ }\n trim(a);trim(q);return{q,a};\n}\ntemplate<class F>struct EG{P<F>gcd,x,y;};\n\
    template<class F>EG<F> euclid(P<F>a,P<F>b){\n trim(a);trim(b);if(a.empty()&&b.empty())return\
    \ {};\n P<F>x{F(1)},y{},u{},v{F(1)};\n while(!b.empty()){auto [q,r]=divide(a,b);a=b;b=r;auto\
    \ A=sub(x,raw(q,u)),B=sub(y,raw(q,v));x=u;y=v;u=A;v=B;}\n auto d=a.back().inv();for(auto*\
    \ w:{&a,&x,&y})for(auto& z:*w)z=z*d;return{a,x,y};\n}\ntemplate<int p>void run(mt19937&\
    \ rng){\n using F=Z<p>;auto conv=[](const P<F>& a,const P<F>&b){return raw(a,b);};eez::fast::PolyEuclid<F,decltype(conv)>\
    \ d(conv);\n auto create=[&](int n){P<F>a(n,F(0));for(auto& x:a)x=F(rng()%p);return\
    \ a;};\n for(int trial=0;trial<1200;++trial){\n  auto a=create(trial<1080?rng()%23+1:rng()%240+80),b=create(trial<1080?rng()%23+1:rng()%230+80);\n\
    \  if(trial%9==0){auto z=create(3);z[2]=F(1);a=raw(a,z);b=raw(b,z);}\n  auto m=b;trim(m);\n\
    \  if(!m.empty())assert(d.divide(a,b)==divide(a,b));\n  auto s=d.extended(a,b);auto\
    \ g=euclid(a,b).gcd;\n  assert(s.gcd==g&&sub(raw(a,s.x),sub(g,raw(b,s.y))).empty());auto\
    \ x=s.x,y=s.y;trim(x);trim(y);assert(s.x==x&&s.y==y);\n  if(!m.empty()){\n   auto\
    \ v=d.inverse(a,b);assert(bool(v)==(g==P<F>{F(1)}));\n   if(v){assert(v->size()<m.size());assert(divide(sub(raw(a,*v),P<F>{F(1)}),m).second.empty());}\n\
    \  }\n }\n for(int trial=0;trial<3200;++trial){\n  int n=1+rng()%8,u=rng()%n,v=rng()%(n-u);v=min(v,3);\n\
    \  auto a=create(2*n+1),m=create(n+1);m[n]=F(1);\n  if(trial%3==0){m.assign(n+1,F(0));m[n]=F(1);}\n\
    \  optional<pair<P<F>,P<F>>> want;int cap=1;\n  for(int i=0;i<=v;++i){\n   for(int\
    \ k=0;k<cap;++k){\n    P<F>q(i+1,F(1));int j=k;for(int h=0;h<i;++h){q[h]=F(j%p);j/=p;}\n\
    \    if(euclid(m,q).gcd!=P<F>{F(1)})continue;\n    auto r=divide(raw(a,q),m).second;\n\
    \    if(r.size()>size_t(u+1)||euclid(r,q).gcd!=P<F>{F(1)})continue;\n    assert(!want);want=pair{r,q};\n\
    \   }\n   cap*=p;\n  }\n  assert(d.reconstruct(a,m,u,v)==want);\n }\n for(int\
    \ j=0;j<110;++j){\n  auto m=create(180+j%29),a=create(40+j%13),q=create(47+j%23);\n\
    \  m.back()=q.back()=F(1);trim(a);\n  auto z=euclid(q,m);\n  if(z.gcd!=P<F>{F(1)}||euclid(a,q).gcd!=P<F>{F(1)})continue;\n\
    \  auto v=divide(raw(a,z.x),m).second;\n  auto got=d.reconstruct(v,m,54,70);assert(got&&got->first==a&&got->second==q);\n\
    \ }\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n\
    \ fail.template operator()<invalid_argument>([&]{d.divide({F(1)},{});});\n fail.template\
    \ operator()<invalid_argument>([&]{d.inverse({F(0)},{});});\n fail.template operator()<invalid_argument>([&]{d.reconstruct({F(0)},{F(1),F(1)},1,1);});\n\
    }\nint main(){mt19937 g(67108855);run<2>(g);run<3>(g);run<7>(g);cout<<\"passed\\\
    n\";}\n"
  code: "#include \"../fast/fps/PolyEuclid.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <iostream>\n#include <optional>\n#include <stdexcept>\n#include <random>\n\
    #include <vector>\nusing namespace std;\ntemplate<int p>struct Z{\n int v;Z(int\
    \ x):v((x%p+p)%p){}\n Z operator+(Z x)const{return v+x.v;}Z operator-(Z x)const{return\
    \ v-x.v;}Z operator*(Z x)const{return v*x.v;}bool operator==(Z x)const{return\
    \ v==x.v;}\n Z inv()const{assert(v);for(int i=1;i<p;++i)if(v*i%p==1)return i;abort();}\n\
    };\ntemplate<class F>using P=vector<F>;\ntemplate<class F>void trim(P<F>& a){while(!a.empty()&&a.back()==F(0))a.pop_back();}\n\
    template<class F>P<F> raw(const P<F>& a,const P<F>& b){if(a.empty()||b.empty())return{};P<F>c(a.size()+b.size()-1,F(0));for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return\
    \ c;}\ntemplate<class F>P<F> sub(P<F>a,const P<F>&b){if(a.size()<b.size())a.resize(b.size(),F(0));for(size_t\
    \ i=0;i<b.size();++i)a[i]=a[i]-b[i];trim(a);return a;}\ntemplate<class F>pair<P<F>,P<F>>\
    \ divide(P<F>a,P<F>b){\n trim(a);trim(b);assert(!b.empty());if(a.size()<b.size())return{{},a};\n\
    \ int k=a.size()-b.size();P<F> q(k+1,F(0));auto kappa=b.back().inv();\n for(int\
    \ i=k;i>=0;--i){\n  q[i]=a.back()*kappa;for(size_t j=0;j<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];a.pop_back();\n\
    \ }\n trim(a);trim(q);return{q,a};\n}\ntemplate<class F>struct EG{P<F>gcd,x,y;};\n\
    template<class F>EG<F> euclid(P<F>a,P<F>b){\n trim(a);trim(b);if(a.empty()&&b.empty())return\
    \ {};\n P<F>x{F(1)},y{},u{},v{F(1)};\n while(!b.empty()){auto [q,r]=divide(a,b);a=b;b=r;auto\
    \ A=sub(x,raw(q,u)),B=sub(y,raw(q,v));x=u;y=v;u=A;v=B;}\n auto d=a.back().inv();for(auto*\
    \ w:{&a,&x,&y})for(auto& z:*w)z=z*d;return{a,x,y};\n}\ntemplate<int p>void run(mt19937&\
    \ rng){\n using F=Z<p>;auto conv=[](const P<F>& a,const P<F>&b){return raw(a,b);};eez::fast::PolyEuclid<F,decltype(conv)>\
    \ d(conv);\n auto create=[&](int n){P<F>a(n,F(0));for(auto& x:a)x=F(rng()%p);return\
    \ a;};\n for(int trial=0;trial<1200;++trial){\n  auto a=create(trial<1080?rng()%23+1:rng()%240+80),b=create(trial<1080?rng()%23+1:rng()%230+80);\n\
    \  if(trial%9==0){auto z=create(3);z[2]=F(1);a=raw(a,z);b=raw(b,z);}\n  auto m=b;trim(m);\n\
    \  if(!m.empty())assert(d.divide(a,b)==divide(a,b));\n  auto s=d.extended(a,b);auto\
    \ g=euclid(a,b).gcd;\n  assert(s.gcd==g&&sub(raw(a,s.x),sub(g,raw(b,s.y))).empty());auto\
    \ x=s.x,y=s.y;trim(x);trim(y);assert(s.x==x&&s.y==y);\n  if(!m.empty()){\n   auto\
    \ v=d.inverse(a,b);assert(bool(v)==(g==P<F>{F(1)}));\n   if(v){assert(v->size()<m.size());assert(divide(sub(raw(a,*v),P<F>{F(1)}),m).second.empty());}\n\
    \  }\n }\n for(int trial=0;trial<3200;++trial){\n  int n=1+rng()%8,u=rng()%n,v=rng()%(n-u);v=min(v,3);\n\
    \  auto a=create(2*n+1),m=create(n+1);m[n]=F(1);\n  if(trial%3==0){m.assign(n+1,F(0));m[n]=F(1);}\n\
    \  optional<pair<P<F>,P<F>>> want;int cap=1;\n  for(int i=0;i<=v;++i){\n   for(int\
    \ k=0;k<cap;++k){\n    P<F>q(i+1,F(1));int j=k;for(int h=0;h<i;++h){q[h]=F(j%p);j/=p;}\n\
    \    if(euclid(m,q).gcd!=P<F>{F(1)})continue;\n    auto r=divide(raw(a,q),m).second;\n\
    \    if(r.size()>size_t(u+1)||euclid(r,q).gcd!=P<F>{F(1)})continue;\n    assert(!want);want=pair{r,q};\n\
    \   }\n   cap*=p;\n  }\n  assert(d.reconstruct(a,m,u,v)==want);\n }\n for(int\
    \ j=0;j<110;++j){\n  auto m=create(180+j%29),a=create(40+j%13),q=create(47+j%23);\n\
    \  m.back()=q.back()=F(1);trim(a);\n  auto z=euclid(q,m);\n  if(z.gcd!=P<F>{F(1)}||euclid(a,q).gcd!=P<F>{F(1)})continue;\n\
    \  auto v=divide(raw(a,z.x),m).second;\n  auto got=d.reconstruct(v,m,54,70);assert(got&&got->first==a&&got->second==q);\n\
    \ }\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n\
    \ fail.template operator()<invalid_argument>([&]{d.divide({F(1)},{});});\n fail.template\
    \ operator()<invalid_argument>([&]{d.inverse({F(0)},{});});\n fail.template operator()<invalid_argument>([&]{d.reconstruct({F(0)},{F(1),F(1)},1,1);});\n\
    }\nint main(){mt19937 g(67108855);run<2>(g);run<3>(g);run<7>(g);cout<<\"passed\\\
    n\";}\n"
  dependsOn:
  - fast/fps/PolyEuclid.hpp
  isVerificationFile: false
  path: tests/poly_euclid.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/poly_euclid.cpp
layout: document
redirect_from:
- /library/tests/poly_euclid.cpp
- /library/tests/poly_euclid.cpp.html
title: tests/poly_euclid.cpp
---
