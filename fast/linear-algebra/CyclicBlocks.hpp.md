---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/cyclic_blocks.cpp
    title: tests/cyclic_blocks.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
    title: verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/CyclicBlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CyclicBlocks.hpp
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
    \      }\n        return product(s_,a);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CyclicBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/CyclicBlocks.hpp.html\n\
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
    \      }\n        return product(s_,a);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/CyclicBlocks.hpp
  requiredBy:
  - tests/cyclic_blocks.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-pow-of-matrix.test.cpp
documentation_of: fast/linear-algebra/CyclicBlocks.hpp
layout: document
title: "\u884C\u5217\u306E\u5DE1\u56DE\u30D6\u30ED\u30C3\u30AF\u5206\u89E3\u30FB\u7D2F\
  \u4E57\u30FB\u7D2F\u4E57\u30D9\u30AF\u30C8\u30EB\u7A4D"
---

体上の固定正方行列を、不変な巡回部分空間の直和へ決定的に分解する。多項式の因数分解、乱数、体の大きさの仮定は不要。分解を保存して、異なる指数の行列累乗やベクトルへの適用に再利用できる。

## API

- `eez::fast::CyclicBlocks<F>(Matrix a)`：行優先の正方行列（`Matrix = std::vector<Vector>`、`Vector = std::vector<F>`）。空行列も可。非正方なら `std::invalid_argument`、サイズが `INT_MAX/4` を超えれば `std::length_error`。後者は表現限界であって実用上限ではない。
- `basis()` と `inverse_basis()`：列に新基底を並べた行列 $S$ とその逆行列への const 参照。$S^{-1}AS$ はブロック対角で、各ブロックは下副対角に 1、最後の列に多項式の非最高次係数の符号反転を置く companion matrix。
- `blocks()`：ブロックごとのモニック多項式への const 参照。各行の係数は低次順。整除順は保証しないので、不変因子の列としては扱えない。
- `minimal_polynomial()`：最小多項式（各ブロック多項式のモニックな最小公倍多項式）。空行列では定数 1。
- `power(std::uint64_t k)`：$A^k$。 `apply(std::uint64_t k, const Vector& v)`：$A^kv$。長さが違うベクトルは `std::invalid_argument`。0 乗は恒等、`UINT64_MAX` まで使える。

`F` は正確な体の型で、0・1 の構築、加減乗算・等値比較、0 でない元の `.inv()` が必要。浮動小数点の近似判定や零因子のある剰余環には使えない。演算の中間値も呼び出し側の型で正確に表すこと。

体演算で、前処理は最悪 $O(n^4)$（種の取り直しなしなら $O(n^3)$）、領域 $O(n^2)$。分解後は `apply` が $O(n^2\log k)$、`power` が $O(n^3+n^2\log k)$。各ブロックで $x^k$ を多項式で割った余りを二乗法で求め、元の基底へ戻す。

```cpp
#include "fast/linear-algebra/CyclicBlocks.hpp"
#include <cassert>

struct Bit {
    int v;
    Bit(int n) : v(n & 1) {}
    Bit operator+(Bit b) const { return v ^ b.v; }
    Bit operator-(Bit b) const { return *this + b; }
    Bit operator*(Bit b) const { return v & b.v; }
    bool operator==(Bit b) const { return v == b.v; }
    Bit inv() const { assert(v); return *this; }
};

int main() {
    using Plan = eez::fast::CyclicBlocks<Bit>;
    Plan p(Plan::Matrix{ {0, 1}, {1, 1} });
    assert((p.minimal_polynomial() == Plan::Vector{1,1,1}));
    assert((p.apply(3, {1,0}) == Plan::Vector{1,0}));
}
```

## 原理

種 $v$ から $W=(v,Av,\ldots,A^{d-1}v)$ を並べ、最初の一次従属でモニックな消去多項式 $f$ を得る。独立な $d$ 行 $P$ を選び、$uW=(0,\ldots,0,1)$ となる、$P$ に台を持つ行 $u$ を作る。$K$ の行を $u,uA,\ldots,uA^{d-1}$ とすると $KW$ は反対角が 1、反対角の手前が 0 で可逆。$\ker K$ が $A$ 不変であることと $u f(A)=0$ は同値。前者なら $uA^d$ は $K$ の行空間に属し、独立な $KW$ 上で比較するとその係数は $-f$ の低次係数に固定される。逆向きは $K$ の各行を右から $A$ 倍して確認できる。

条件を満たせば $I-W(KW)^{-1}K$ で補空間に射影する。非ピボット行を $N$ とすると商空間の座標は $y_N-W_NW_P^{-1}y_P$ で、その上で同じ手順を繰り返せる。満たさなければ $u f(A)e_j\ne0$ となる座標 $j$ を選ぶ。その軌道の多項式 $g$ は $f$ を割り切らない。$h=g/\gcd(f,g)$ として、$h$ と共通の因子を反復 gcd で $g$ から全て除く。除いた側の完全な素因子冪を第 2 の軌道から、残りを第 1 の軌道から取り出すと、互いに素な消去多項式の積が $\operatorname{lcm}(f,g)$。二成分の和を次の種にすると次数が真に増える。個々の因子を求める必要はない。

作業中の残り次元を $m$、軌道次数を $d$ とすると、軌道・双対・補空間の計算は主に $O(n^2d)$。接頭辞の失敗で使う追加軌道の次数も、次の消去多項式の次数以下。再試行の次数は狭義増加し、抽出したブロック次数の和は $n$ なので、最悪で全体 $O(n^4)$、成功のみなら $O(n^3)$。既出の倍乗を保存する実装ではない。

## 検証・計測

Library Checker の Pow of Matrix を公式データ 43 件でローカル照合（行列の累乗のみ）。体・基底・最小性・ベクトルへの適用は 7,610 ケースの独立照合などで確認。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。法 998244353 の密行列 $n=200$ では前処理 47 ms、累乗行列 8 個が 0.378 s。通常の二乗法で 63 個の二乗行列を先に作ると前処理 0.838 s、同じ 8 個を 2.81 s。逆に前処理済みのベクトル適用 20 回は 0.510 s 対 0.187 s で、二乗行列を保存する方法が速い。$n=128$ の対角行列のベクトル 20 回も 4.30 ms 対、成分ごとの専用法 0.521 ms。上副対角の冪零 Jordan 行列 $n=200$ は種の次数が 1 ずつ伸びる例で、前処理だけで 2.60 s（専用のシフトなら前処理不要）。小さい指数だけなら、元の行列を直接使う方が軽い。
