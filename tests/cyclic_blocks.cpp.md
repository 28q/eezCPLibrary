---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/CyclicBlocks.hpp
    title: "\u884C\u5217\u306E\u5DE1\u56DE\u30D6\u30ED\u30C3\u30AF\u5206\u89E3\u30FB\
      \u7D2F\u4E57\u30FB\u7D2F\u4E57\u30D9\u30AF\u30C8\u30EB\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/CyclicBlocks.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CyclicBlocks.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n// Deterministic\
    \ decomposition over an exact field. No factorization and\n// no assumption that\
    \ the matrix is cyclic or that the field is large.\ntemplate<class F>\nclass CyclicBlocks\
    \ {\npublic:\n    using Vector = std::vector<F>;\n    using Matrix = std::vector<Vector>;\n\
    \nprivate:\n    int n_ = 0;\n    Matrix s_, inv_, blocks_;\n    Vector minimum_{F(1)};\n\
    \n    static Vector zero(int n) { return Vector(n,F(0)); }\n    static Matrix\
    \ zeros(int n,int m) { return Matrix(n,zero(m)); }\n    static Matrix identity(int\
    \ n) {\n        Matrix a = zeros(n,n);\n        for (int i=0; i<n; ++i) a[i][i]=F(1);\n\
    \        return a;\n    }\n    static void axpy(Vector& v, const Vector& a, F\
    \ c) {\n        if (c == F(0)) return;\n        for (std::size_t i=0; i<a.size();\
    \ ++i) v[i]=v[i]+c*a[i];\n    }\n    static Vector times(const Matrix& a, const\
    \ Vector& v) {\n        Vector y = zero(int(a.size()));\n        for (std::size_t\
    \ i=0; i<a.size(); ++i)\n            for (std::size_t j=0; j<v.size(); ++j) y[i]=y[i]+a[i][j]*v[j];\n\
    \        return y;\n    }\n    static Matrix product(const Matrix& a, const Matrix&\
    \ b) {\n        if (a.empty()) return {};\n        Matrix c = zeros(int(a.size()),int(b[0].size()));\n\
    \        for (std::size_t i=0; i<a.size(); ++i)\n            for (std::size_t\
    \ j=0; j<b.size(); ++j) axpy(c[i],b[j],a[i][j]);\n        return c;\n    }\n \
    \   static Matrix inverse(Matrix a) {\n        int n=int(a.size());\n        Matrix\
    \ b=identity(n);\n        for (int i=0; i<n; ++i) {\n            int j=i;\n  \
    \          while (j<n && a[j][i]==F(0)) ++j;\n            if (j==n) throw std::logic_error(\"\
    not a field or invalid inverse\");\n            std::swap(a[j],a[i]);\n      \
    \      std::swap(b[j],b[i]);\n            F x=a[i][i].inv();\n            for\
    \ (F& y:a[i]) y=y*x;\n            for (F& y:b[i]) y=y*x;\n            for (j=0;\
    \ j<n; ++j) if (j!=i) {\n                F q=F(0)-a[j][i];\n                axpy(a[j],a[i],q);\n\
    \                axpy(b[j],b[i],q);\n            }\n        }\n        return\
    \ b;\n    }\n\n    static void trim(Vector& a) {\n        while (!a.empty() &&\
    \ a.back()==F(0)) a.pop_back();\n    }\n    // Monic divisor. Quotient is used\
    \ only for exact divisions.\n    static Vector divide(Vector a, const Vector&\
    \ b, bool quotient=false) {\n        int n=int(a.size()), m=int(b.size());\n \
    \       Vector q=zero(std::max(0,n-m+1));\n        for (int i=n-m; i>=0; --i)\
    \ {\n            F c=a[i+m-1];\n            q[i]=c;\n            for (int j=0;\
    \ j<m; ++j) a[i+j]=a[i+j]-c*b[j];\n        }\n        if (quotient) return q;\n\
    \        trim(a);\n        return a;\n    }\n    static Vector gcd(Vector a, Vector\
    \ b) {\n        while (!b.empty()) {\n            F x=b.back().inv();\n      \
    \      for (F& y:b) y=y*x;\n            Vector r=divide(std::move(a),b);\n   \
    \         a=std::move(b);\n            b=std::move(r);\n        }\n        return\
    \ a;\n    }\n    static Vector multiply(const Vector& a,const Vector& b) {\n \
    \       if (a.empty() || b.empty()) return {};\n        Vector c=zero(int(a.size()+b.size()-1));\n\
    \        for (std::size_t i=0; i<a.size(); ++i)\n            for (std::size_t\
    \ j=0; j<b.size(); ++j)\n                c[i+j]=c[i+j]+a[i]*b[j];\n        return\
    \ c;\n    }\n\n    struct Orbit {\n        Matrix columns; // Transposed Krylov\
    \ basis W.\n        std::vector<int> pivots;\n        Vector polynomial;\n   \
    \ };\n    static Orbit orbit(const Matrix& a,Vector v) {\n        Orbit z;\n \
    \       int n=int(v.size());\n        Matrix rows, expressions;\n        for (int\
    \ i=0;; ++i) {\n            Vector y=v, f=zero(i+1);\n            f[i]=F(1);\n\
    \            for (int j=0; j<i; ++j) {\n                F c=F(0)-y[z.pivots[j]];\n\
    \                axpy(y,rows[j],c);\n                axpy(f,expressions[j],c);\n\
    \            }\n            int j=0;\n            while (j<n && y[j]==F(0)) ++j;\n\
    \            if (j==n) {\n                z.polynomial=std::move(f);\n       \
    \         return z;\n            }\n            F x=y[j].inv();\n            for\
    \ (F& b:y) b=b*x;\n            for (F& b:f) b=b*x;\n            rows.push_back(std::move(y));\n\
    \            expressions.push_back(std::move(f));\n            z.pivots.push_back(j);\n\
    \            z.columns.push_back(v);\n            v=times(a,v);\n        }\n \
    \   }\n    static Vector apply_poly(const Orbit& z,const Vector& f) {\n      \
    \  Vector y=zero(int(z.columns.front().size()));\n        if (f!=z.polynomial)\n\
    \            for (std::size_t j=0; j<f.size(); ++j) axpy(y,z.columns[j],f[j]);\n\
    \        return y;\n    }\n    // If g does not divide f, extract from g the complete\
    \ prime powers\n    // with higher exponent than in f. Combining coprime components\
    \ yields\n    // a vector with annihilator lcm(f,g), strictly increasing the degree.\n\
    \    static Vector grow(const Orbit& a,const Orbit& b) {\n        const auto&\
    \ f=a.polynomial;\n        const auto& g=b.polynomial;\n        Vector h=divide(g,gcd(f,g),true),\
    \ left=g;\n        if (h.size()<=1) throw std::logic_error(\"field arithmetic\"\
    );\n        for (;;) {\n            Vector shared=gcd(left,h);\n            if\
    \ (shared.size()==1) break;\n            left=divide(std::move(left),shared,true);\n\
    \        }\n        Vector v=apply_poly(a,gcd(f,divide(g,left,true)));\n     \
    \   axpy(v,apply_poly(b,left),F(1));\n        return v;\n    }\n\n    // Extract\
    \ one invariant direct summand in the current basis E.\n    void peel(Matrix&\
    \ a, Matrix& e) {\n        int n=int(a.size()), offset=n_-n;\n        Vector seed=zero(n);\n\
    \        seed[0]=F(1);\n        for (;;) {\n            Orbit z=orbit(a,std::move(seed));\n\
    \            const auto& f=z.polynomial;\n            int d=int(f.size())-1;\n\
    \            Matrix w=zeros(n,d);\n            for (int i=0;i<n;++i)\n       \
    \         for (int j=0;j<d;++j) w[i][j]=z.columns[j][i];\n            Matrix left,\
    \ r;\n            if (d<n) {\n                Matrix pivot;\n                for\
    \ (int i:z.pivots) pivot.push_back(w[i]);\n                r=inverse(std::move(pivot));\n\
    \                // u W = (0,...,0,1). Then K W has a unit antidiagonal.\n   \
    \             Vector u=zero(n), check=zero(n);\n                for (int i=0;i<d;++i)\
    \ u[z.pivots[i]]=r.back()[i];\n                Matrix k;\n                for\
    \ (int i=0;i<d;++i) {\n                    axpy(check,u,f[i]);\n             \
    \       Vector next=zero(n);\n                    for (int j=0;j<n;++j) axpy(next,a[j],u[j]);\n\
    \                    k.push_back(std::move(u));\n                    u=std::move(next);\n\
    \                }\n                axpy(check,u,F(1));\n                int j=0;\n\
    \                while (j<n && check[j]==F(0)) ++j;\n                if (j<n)\
    \ {\n                    // u f(A) e_j != 0 witnesses f(A) e_j != 0.\n       \
    \             Vector unit=zero(n);\n                    unit[j]=F(1);\n      \
    \              seed=grow(z,orbit(a,std::move(unit)));\n                    continue;\n\
    \                }\n                left=product(inverse(product(k,w)),k);\n \
    \           }\n            minimum_=multiply(divide(minimum_,gcd(minimum_,f),true),f);\n\
    \            blocks_.push_back(f);\n            Matrix global=product(e,w);\n\
    \            for (int i=0;i<n_;++i)\n                std::copy(global[i].begin(),global[i].end(),s_[i].begin()+offset);\n\
    \            if (d==n) {\n                a.clear();\n                return;\n\
    \            }\n\n            // ker(K) is invariant and complementary to W. Nonpivot\n\
    \            // coordinate vectors projected by I-W*left form its basis.\n   \
    \         std::vector<bool> used(n);\n            for (int i:z.pivots) used[i]=true;\n\
    \            std::vector<int> keep;\n            for (int i=0;i<n;++i) if (!used[i])\
    \ keep.push_back(i);\n            int m=n-d;\n            Matrix next_e=zeros(n_,m),\
    \ next_a=zeros(m,m);\n            for (int i=0;i<n_;++i) for (int j=0;j<m;++j)\
    \ {\n                F x=e[i][keep[j]];\n                for (int t=0;t<d;++t)\
    \ x=x-global[i][t]*left[t][keep[j]];\n                next_e[i][j]=x;\n      \
    \      }\n            // Quotient coordinates of x: x_N - W_N W_P^{-1} x_P.\n\
    \            Matrix wr=product(w,r);\n            for (int i=0;i<m;++i) for (int\
    \ j=0;j<m;++j) {\n                F x=a[keep[i]][keep[j]];\n                for\
    \ (int t=0;t<d;++t) x=x-wr[keep[i]][t]*a[z.pivots[t]][keep[j]];\n            \
    \    next_a[i][j]=x;\n            }\n            a=std::move(next_a);\n      \
    \      e=std::move(next_e);\n            return;\n        }\n    }\n\n    static\
    \ Vector remainder(std::uint64_t k,const Vector& f) {\n        Vector b{F(1)},\
    \ x=divide({F(0),F(1)},f);\n        while (k) {\n            if (k&1) b=divide(multiply(b,x),f);\n\
    \            k>>=1;\n            if (k) x=divide(multiply(x,x),f);\n        }\n\
    \        b.resize(f.size()-1,F(0));\n        return b;\n    }\npublic:\n    explicit\
    \ CyclicBlocks(Matrix a) {\n        if (a.size()>INT_MAX/4) throw std::length_error(\"\
    matrix size\");\n        for (const auto& row:a) if (row.size()!=a.size())\n \
    \           throw std::invalid_argument(\"square matrix required\");\n       \
    \ n_=int(a.size());\n        Matrix e=identity(n_);\n        s_=zeros(n_,n_);\n\
    \        while (!a.empty()) peel(a,e);\n        inv_=inverse(s_);\n    }\n   \
    \ const Matrix& basis() const { return s_; }\n    const Matrix& inverse_basis()\
    \ const { return inv_; }\n    // Monic polynomials, low coefficient first. Not\
    \ a divisibility chain.\n    const Matrix& blocks() const { return blocks_; }\n\
    \    const Vector& minimal_polynomial() const { return minimum_; }\n\n    Vector\
    \ apply(std::uint64_t k, const Vector& v) const {\n        if (v.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"vector length\");\n        Vector x=times(inv_,v);\n\
    \        int pos=0;\n        for (const auto& f:blocks_) {\n            int d=int(f.size())-1;\n\
    \            Vector y(x.begin()+pos,x.begin()+pos+d);\n            y=divide(multiply(y,remainder(k,f)),f);\n\
    \            y.resize(d,F(0));\n            std::copy(y.begin(),y.end(),x.begin()+pos);\n\
    \            pos+=d;\n        }\n        return times(s_,x);\n    }\n    Matrix\
    \ power(std::uint64_t k) const {\n        Matrix a=zeros(n_,n_);\n        int\
    \ pos=0;\n        for (const auto& f:blocks_) {\n            int d=int(f.size())-1;\n\
    \            auto x=remainder(k,f);\n            for (int j=0; j<d; ++j) {\n \
    \               for (int i=0; i<d; ++i) axpy(a[pos+i],inv_[pos+j],x[i]);\n   \
    \             F last=x.back();\n                for (int i=d-1;i>0;--i) x[i]=x[i-1]-last*f[i];\n\
    \                x[0]=F(0)-last*f[0];\n            }\n            pos+=d;\n  \
    \      }\n        return product(s_,a);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/cyclic_blocks.cpp\"\n#include <cassert>\n#include <cstdlib>\n\
    #include <random>\n\ntemplate<int p> struct Field {\n    int x;\n    Field(int\
    \ v=0):x((v%p+p)%p){}\n    Field operator+(Field y) const { return x+y.x; }\n\
    \    Field operator-(Field y) const { return x-y.x; }\n    Field operator*(Field\
    \ y) const { return x*y.x; }\n    bool operator==(Field y) const { return x==y.x;\
    \ }\n    Field inv() const {\n        for(int y=1;y<p;++y) if(x*y%p==1)return\
    \ y;\n        std::abort();\n    }\n};\ntemplate<class F>\nauto mul(const std::vector<std::vector<F>>&\
    \ a,const std::vector<std::vector<F>>& b) {\n    std::vector<std::vector<F>> ret(a.size(),std::vector<F>(a.size()));\n\
    \    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<a.size();++j)\n\
    \        for(std::size_t k=0;k<a.size();++k)ret[i][j]=ret[i][j]+a[i][k]*b[k][j];\n\
    \    return ret;\n}\ntemplate<int p>\nvoid check(typename eez::fast::CyclicBlocks<Field<p>>::Matrix\
    \ a, std::uint64_t k) {\n    using F=Field<p>;\n    using Plan=eez::fast::CyclicBlocks<F>;\n\
    \    using M=typename Plan::Matrix;\n    using V=typename Plan::Vector;\n    Plan\
    \ plan(a);\n    int n=int(a.size()), offset=0;\n    M id(n,V(n)),b=id;\n    for(int\
    \ i=0;i<n;++i)id[i][i]=1;\n    assert(mul(plan.basis(),plan.inverse_basis())==id);\n\
    \    for(const auto& f:plan.blocks()) {\n        int d=int(f.size())-1;\n    \
    \    assert(d>0&&d+offset<=n&&f.back()==F(1));\n        for(int i=0;i+1<d;++i)b[offset+i+1][offset+i]=1;\n\
    \        for(int j=0;j<d;++j)b[offset+j][offset+d-1]=F(0)-f[j];\n        offset+=d;\n\
    \    }\n    assert(offset==n&&mul(a,plan.basis())==mul(plan.basis(),b));\n   \
    \ M pow=id, cur=a;\n    for(auto e=k;e;e>>=1,cur=mul(cur,cur))if(e&1)pow=mul(pow,cur);\n\
    \    assert(plan.power(k)==pow);\n    V v(n), want(n);\n    for(int i=0;i<n;++i)v[i]=i*i+1;\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<n;++j)want[i]=want[i]+pow[i][j]*v[j];\n\
    \    assert(plan.apply(k,v)==want);\n    auto f=plan.minimal_polynomial();\n \
    \   assert(!f.empty()&&f.back()==F(1));\n    M h(n,V(n)), zero=h;\n    for(auto\
    \ it=f.rbegin();it!=f.rend();++it) {\n        h=mul(h,a);\n        for(int i=0;i<n;++i)h[i][i]=h[i][i]+*it;\n\
    \    }\n    assert(h==zero);\n}\ntemplate<int p>\nvoid run(std::mt19937_64& rng)\
    \ {\n    using F=Field<p>;\n    using Plan=eez::fast::CyclicBlocks<F>;\n    for(int\
    \ t=0;t<400;++t) {\n        int n=rng()%11;\n        typename Plan::Matrix a(n,typename\
    \ Plan::Vector(n));\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j)\n      \
    \      if(t%3==0||i<j)a[i][j]=F(rng()%p);\n        check<p>(a,t%11==0?UINT64_MAX:t%5==0?0:rng());\n\
    \    }\n    for(int n=0;n<=20;++n) {\n        typename Plan::Matrix a(n,typename\
    \ Plan::Vector(n));\n        for(int i=0;i+1<n;++i)a[i][i+1]=1;\n        check<p>(a,n/2);\n\
    \        auto f=Plan(a).minimal_polynomial();\n        assert((f.size()==std::size_t(n+1)&&f.back()==F(1)));\n\
    \        for(int i=0;i<n;++i)assert(f[i]==F(0));\n    }\n}\nint main() {\n   \
    \ std::mt19937_64 rng(611167);\n    run<2>(rng);run<3>(rng);run<7>(rng);\n   \
    \ using Plan=eez::fast::CyclicBlocks<Field<2>>;\n    bool threw=false;\n    try\
    \ { Plan p(Plan::Matrix{ {1,0} }); } catch(const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n    threw=false;\n    try { Plan(Plan::Matrix{}).apply(1,{0});\
    \ } catch(const std::invalid_argument&) { threw=true; }\n    assert(threw);\n\
    }\n"
  code: "#include \"../fast/linear-algebra/CyclicBlocks.hpp\"\n#include <cassert>\n\
    #include <cstdlib>\n#include <random>\n\ntemplate<int p> struct Field {\n    int\
    \ x;\n    Field(int v=0):x((v%p+p)%p){}\n    Field operator+(Field y) const {\
    \ return x+y.x; }\n    Field operator-(Field y) const { return x-y.x; }\n    Field\
    \ operator*(Field y) const { return x*y.x; }\n    bool operator==(Field y) const\
    \ { return x==y.x; }\n    Field inv() const {\n        for(int y=1;y<p;++y) if(x*y%p==1)return\
    \ y;\n        std::abort();\n    }\n};\ntemplate<class F>\nauto mul(const std::vector<std::vector<F>>&\
    \ a,const std::vector<std::vector<F>>& b) {\n    std::vector<std::vector<F>> ret(a.size(),std::vector<F>(a.size()));\n\
    \    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<a.size();++j)\n\
    \        for(std::size_t k=0;k<a.size();++k)ret[i][j]=ret[i][j]+a[i][k]*b[k][j];\n\
    \    return ret;\n}\ntemplate<int p>\nvoid check(typename eez::fast::CyclicBlocks<Field<p>>::Matrix\
    \ a, std::uint64_t k) {\n    using F=Field<p>;\n    using Plan=eez::fast::CyclicBlocks<F>;\n\
    \    using M=typename Plan::Matrix;\n    using V=typename Plan::Vector;\n    Plan\
    \ plan(a);\n    int n=int(a.size()), offset=0;\n    M id(n,V(n)),b=id;\n    for(int\
    \ i=0;i<n;++i)id[i][i]=1;\n    assert(mul(plan.basis(),plan.inverse_basis())==id);\n\
    \    for(const auto& f:plan.blocks()) {\n        int d=int(f.size())-1;\n    \
    \    assert(d>0&&d+offset<=n&&f.back()==F(1));\n        for(int i=0;i+1<d;++i)b[offset+i+1][offset+i]=1;\n\
    \        for(int j=0;j<d;++j)b[offset+j][offset+d-1]=F(0)-f[j];\n        offset+=d;\n\
    \    }\n    assert(offset==n&&mul(a,plan.basis())==mul(plan.basis(),b));\n   \
    \ M pow=id, cur=a;\n    for(auto e=k;e;e>>=1,cur=mul(cur,cur))if(e&1)pow=mul(pow,cur);\n\
    \    assert(plan.power(k)==pow);\n    V v(n), want(n);\n    for(int i=0;i<n;++i)v[i]=i*i+1;\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<n;++j)want[i]=want[i]+pow[i][j]*v[j];\n\
    \    assert(plan.apply(k,v)==want);\n    auto f=plan.minimal_polynomial();\n \
    \   assert(!f.empty()&&f.back()==F(1));\n    M h(n,V(n)), zero=h;\n    for(auto\
    \ it=f.rbegin();it!=f.rend();++it) {\n        h=mul(h,a);\n        for(int i=0;i<n;++i)h[i][i]=h[i][i]+*it;\n\
    \    }\n    assert(h==zero);\n}\ntemplate<int p>\nvoid run(std::mt19937_64& rng)\
    \ {\n    using F=Field<p>;\n    using Plan=eez::fast::CyclicBlocks<F>;\n    for(int\
    \ t=0;t<400;++t) {\n        int n=rng()%11;\n        typename Plan::Matrix a(n,typename\
    \ Plan::Vector(n));\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j)\n      \
    \      if(t%3==0||i<j)a[i][j]=F(rng()%p);\n        check<p>(a,t%11==0?UINT64_MAX:t%5==0?0:rng());\n\
    \    }\n    for(int n=0;n<=20;++n) {\n        typename Plan::Matrix a(n,typename\
    \ Plan::Vector(n));\n        for(int i=0;i+1<n;++i)a[i][i+1]=1;\n        check<p>(a,n/2);\n\
    \        auto f=Plan(a).minimal_polynomial();\n        assert((f.size()==std::size_t(n+1)&&f.back()==F(1)));\n\
    \        for(int i=0;i<n;++i)assert(f[i]==F(0));\n    }\n}\nint main() {\n   \
    \ std::mt19937_64 rng(611167);\n    run<2>(rng);run<3>(rng);run<7>(rng);\n   \
    \ using Plan=eez::fast::CyclicBlocks<Field<2>>;\n    bool threw=false;\n    try\
    \ { Plan p(Plan::Matrix{ {1,0} }); } catch(const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n    threw=false;\n    try { Plan(Plan::Matrix{}).apply(1,{0});\
    \ } catch(const std::invalid_argument&) { threw=true; }\n    assert(threw);\n\
    }\n"
  dependsOn:
  - fast/linear-algebra/CyclicBlocks.hpp
  isVerificationFile: false
  path: tests/cyclic_blocks.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cyclic_blocks.cpp
layout: document
redirect_from:
- /library/tests/cyclic_blocks.cpp
- /library/tests/cyclic_blocks.cpp.html
title: tests/cyclic_blocks.cpp
---
