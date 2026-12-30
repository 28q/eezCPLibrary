---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/EulerEquation.hpp
    title: "Euler\u4F5C\u7528\u7D20\u306B\u3088\u308B\u758E\u306A FPS \u7DDA\u5F62\
      \u5FAE\u5206\u65B9\u7A0B\u5F0F\u3068\u4FC2\u6570\u56FA\u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/EulerEquation.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html\n\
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
    };\n} // namespace eez::fast\n#line 3 \"tests/euler_equation.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#line 8 \"tests/euler_equation.cpp\"\n\
    using namespace std;\ntemplate<int p>struct Z{\n int x;Z()=delete;Z(int a):x((a%p+p)%p){}\n\
    \ Z operator+(Z b)const{return x+b.x;}Z operator-(Z b)const{return x-b.x;}Z operator*(Z\
    \ b)const{return x*b.x;}\n bool operator==(Z b)const{return x==b.x;}\n Z inv()const{assert(x);for(int\
    \ j=1;j<p;++j)if(j*x%p==1)return j;abort();}\n};\ntemplate<class F>using V=vector<F>;\n\
    template<class F>using M=vector<V<F>>;\ntemplate<class F>int dense_rank(M<F> a,int\
    \ n){\n int m=a.size(),r=0;\n for(int j=0;j<n&&r<m;++j){\n  int i=r;while(i<m&&a[i][j]==F(0))++i;if(i==m)continue;swap(a[r],a[i]);\n\
    \  auto w=a[r][j].inv();for(i=r+1;i<m;++i){auto s=a[i][j]*w;for(int k=j;k<n;++k)a[i][k]=a[i][k]-a[r][k]*s;}++r;\n\
    \ }return r;\n}\ntemplate<class F>V<F> mul(const M<F>&a,const V<F>& b){\n V<F>\
    \ c(a.size(),F(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i]=c[i]+a[i][j]*b[j];return\
    \ c;\n}\ntemplate<class F>void check(const vector<typename eez::fast::EulerEquation<F>::Term>&\
    \ terms,V<F> b,const vector<typename eez::fast::EulerEquation<F>::Pin>& pins){\n\
    \ using E=eez::fast::EulerEquation<F>;int n=b.size(),m=n+pins.size();\n M<F>a(m,V<F>(n,F(0)));vector<bool>\
    \ pinned(n);\n for(const auto&[d,p]:terms)for(int j=0;d<n&&j<n-d;++j){\n  F v(0),pow(1);for(F\
    \ f:p){v=v+f*pow;pow=pow*F(j);}a[j+d][j]=a[j+d][j]+v;\n }\n for(size_t j=0;j<pins.size();++j){const\
    \ auto&[i,v]=pins[j];a[n+j][i]=F(1);b.push_back(v);pinned[i]=true;}\n int cap=0;for(int\
    \ i=0;i<n;++i)if(!pinned[i]&&a[i][i]==F(0))++cap;\n auto aug=a;for(int i=0;i<m;++i)aug[i].push_back(b[i]);\n\
    \ int ra=dense_rank(a,n),rb=dense_rank(aug,n+1);\n auto z=E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap);\n\
    \ assert(z.feasible==(ra==rb));\n if(z.feasible){\n  assert(z.particular.size()==size_t(n)&&mul(a,z.particular)==b&&z.kernel.size()==size_t(n-ra)&&z.obstruction.empty());\n\
    \  for(const auto& x:z.kernel)assert(x.size()==size_t(n)&&mul(a,x)==V<F>(m,F(0)));\n\
    \  assert(dense_rank(z.kernel,n)==n-ra);\n }else{\n  assert(z.particular.empty()&&z.kernel.empty()&&z.obstruction.size()==size_t(m));\n\
    \  V<F>w(n,F(0));F wb(0);\n  for(int i=0;i<m;++i){for(int j=0;j<n;++j)w[j]=w[j]+z.obstruction[i]*a[i][j];wb=wb+z.obstruction[i]*b[i];}\n\
    \  assert(w==V<F>(n,F(0))&&!(wb==F(0)));\n }\n if(cap){try{(void)E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap-1);assert(false);}catch(const\
    \ length_error&){}}\n}\ntemplate<int p>void series(mt19937&g){\n using F=Z<p>;using\
    \ E=eez::fast::EulerEquation<F>;\n for(int q=0;q<2000;++q){\n  int n=g()%31,k=g()%11;vector<typename\
    \ E::Term>ts;\n  if(q%3==0)ts.push_back({0,{F(0),F(1)}});\n  for(int i=0;i<k;++i){\n\
    \   int d=q%4?g()%(n+4):n+1;V<F> f(g()%8,F(0));for(F& x:f)x=F(g()%p);ts.push_back({d,f});\n\
    \  }\n  V<F> b(n,F(0)),hyp(n,F(0));vector<typename E::Pin> ps;for(F& x:hyp)x=F(g()%p);\n\
    \  if(q%2==0){\n   for(const auto& [d,poly]:ts)for(int i=d;i<n;++i){F v(0);for(auto\
    \ a=poly.rbegin();a!=poly.rend();++a)v=v*F(i-d)+*a;b[i]=b[i]+v*hyp[i-d];}\n  }else\
    \ for(F& x:b)x=F(g()%p);\n  if(n)for(int i=g()%8;i>0;--i){int j=g()%n;ps.push_back({j,q%2==0?hyp[j]:F(g()%p)});}\n\
    \  check<F>(ts,b,ps);\n }\n for(int j=0;j<60;++j){int n=45+j;V<F>b(n,F(0));vector<typename\
    \ E::Pin> ps;for(int i=0;i<n;i+=2)ps.push_back({i,F(0)});if(j%2)ps.push_back({0,F(1)});check<F>({{0,{F(0),F(1)}},{2,{F(0),F(0),F(1)}}},b,ps);}\n\
    }\nint main(){\n mt19937 g(5846351);\n series<2>(g);series<3>(g);series<11>(g);\n\
    \ using F=Z<3>;using E=eez::fast::EulerEquation<F>;\n auto fail=[]<class Err>(auto\
    \ f){try{f();assert(false);}catch(const Err&){}};\n fail.operator()<invalid_argument>([]{(void)E::solve({},\
    \ {}, {}, -1);});\n fail.operator()<invalid_argument>([]{(void)E::solve({{-1,{F(1)}}},\
    \ {F(0)});});\n fail.operator()<out_of_range>([]{(void)E::solve({}, {F(0)},{{1,F(0)}});});\n\
    \ cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/fps/EulerEquation.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <stdexcept>\n#include\
    \ <vector>\nusing namespace std;\ntemplate<int p>struct Z{\n int x;Z()=delete;Z(int\
    \ a):x((a%p+p)%p){}\n Z operator+(Z b)const{return x+b.x;}Z operator-(Z b)const{return\
    \ x-b.x;}Z operator*(Z b)const{return x*b.x;}\n bool operator==(Z b)const{return\
    \ x==b.x;}\n Z inv()const{assert(x);for(int j=1;j<p;++j)if(j*x%p==1)return j;abort();}\n\
    };\ntemplate<class F>using V=vector<F>;\ntemplate<class F>using M=vector<V<F>>;\n\
    template<class F>int dense_rank(M<F> a,int n){\n int m=a.size(),r=0;\n for(int\
    \ j=0;j<n&&r<m;++j){\n  int i=r;while(i<m&&a[i][j]==F(0))++i;if(i==m)continue;swap(a[r],a[i]);\n\
    \  auto w=a[r][j].inv();for(i=r+1;i<m;++i){auto s=a[i][j]*w;for(int k=j;k<n;++k)a[i][k]=a[i][k]-a[r][k]*s;}++r;\n\
    \ }return r;\n}\ntemplate<class F>V<F> mul(const M<F>&a,const V<F>& b){\n V<F>\
    \ c(a.size(),F(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i]=c[i]+a[i][j]*b[j];return\
    \ c;\n}\ntemplate<class F>void check(const vector<typename eez::fast::EulerEquation<F>::Term>&\
    \ terms,V<F> b,const vector<typename eez::fast::EulerEquation<F>::Pin>& pins){\n\
    \ using E=eez::fast::EulerEquation<F>;int n=b.size(),m=n+pins.size();\n M<F>a(m,V<F>(n,F(0)));vector<bool>\
    \ pinned(n);\n for(const auto&[d,p]:terms)for(int j=0;d<n&&j<n-d;++j){\n  F v(0),pow(1);for(F\
    \ f:p){v=v+f*pow;pow=pow*F(j);}a[j+d][j]=a[j+d][j]+v;\n }\n for(size_t j=0;j<pins.size();++j){const\
    \ auto&[i,v]=pins[j];a[n+j][i]=F(1);b.push_back(v);pinned[i]=true;}\n int cap=0;for(int\
    \ i=0;i<n;++i)if(!pinned[i]&&a[i][i]==F(0))++cap;\n auto aug=a;for(int i=0;i<m;++i)aug[i].push_back(b[i]);\n\
    \ int ra=dense_rank(a,n),rb=dense_rank(aug,n+1);\n auto z=E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap);\n\
    \ assert(z.feasible==(ra==rb));\n if(z.feasible){\n  assert(z.particular.size()==size_t(n)&&mul(a,z.particular)==b&&z.kernel.size()==size_t(n-ra)&&z.obstruction.empty());\n\
    \  for(const auto& x:z.kernel)assert(x.size()==size_t(n)&&mul(a,x)==V<F>(m,F(0)));\n\
    \  assert(dense_rank(z.kernel,n)==n-ra);\n }else{\n  assert(z.particular.empty()&&z.kernel.empty()&&z.obstruction.size()==size_t(m));\n\
    \  V<F>w(n,F(0));F wb(0);\n  for(int i=0;i<m;++i){for(int j=0;j<n;++j)w[j]=w[j]+z.obstruction[i]*a[i][j];wb=wb+z.obstruction[i]*b[i];}\n\
    \  assert(w==V<F>(n,F(0))&&!(wb==F(0)));\n }\n if(cap){try{(void)E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap-1);assert(false);}catch(const\
    \ length_error&){}}\n}\ntemplate<int p>void series(mt19937&g){\n using F=Z<p>;using\
    \ E=eez::fast::EulerEquation<F>;\n for(int q=0;q<2000;++q){\n  int n=g()%31,k=g()%11;vector<typename\
    \ E::Term>ts;\n  if(q%3==0)ts.push_back({0,{F(0),F(1)}});\n  for(int i=0;i<k;++i){\n\
    \   int d=q%4?g()%(n+4):n+1;V<F> f(g()%8,F(0));for(F& x:f)x=F(g()%p);ts.push_back({d,f});\n\
    \  }\n  V<F> b(n,F(0)),hyp(n,F(0));vector<typename E::Pin> ps;for(F& x:hyp)x=F(g()%p);\n\
    \  if(q%2==0){\n   for(const auto& [d,poly]:ts)for(int i=d;i<n;++i){F v(0);for(auto\
    \ a=poly.rbegin();a!=poly.rend();++a)v=v*F(i-d)+*a;b[i]=b[i]+v*hyp[i-d];}\n  }else\
    \ for(F& x:b)x=F(g()%p);\n  if(n)for(int i=g()%8;i>0;--i){int j=g()%n;ps.push_back({j,q%2==0?hyp[j]:F(g()%p)});}\n\
    \  check<F>(ts,b,ps);\n }\n for(int j=0;j<60;++j){int n=45+j;V<F>b(n,F(0));vector<typename\
    \ E::Pin> ps;for(int i=0;i<n;i+=2)ps.push_back({i,F(0)});if(j%2)ps.push_back({0,F(1)});check<F>({{0,{F(0),F(1)}},{2,{F(0),F(0),F(1)}}},b,ps);}\n\
    }\nint main(){\n mt19937 g(5846351);\n series<2>(g);series<3>(g);series<11>(g);\n\
    \ using F=Z<3>;using E=eez::fast::EulerEquation<F>;\n auto fail=[]<class Err>(auto\
    \ f){try{f();assert(false);}catch(const Err&){}};\n fail.operator()<invalid_argument>([]{(void)E::solve({},\
    \ {}, {}, -1);});\n fail.operator()<invalid_argument>([]{(void)E::solve({{-1,{F(1)}}},\
    \ {F(0)});});\n fail.operator()<out_of_range>([]{(void)E::solve({}, {F(0)},{{1,F(0)}});});\n\
    \ cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/fps/EulerEquation.hpp
  isVerificationFile: false
  path: tests/euler_equation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/euler_equation.cpp
layout: document
redirect_from:
- /library/tests/euler_equation.cpp
- /library/tests/euler_equation.cpp.html
title: tests/euler_equation.cpp
---
