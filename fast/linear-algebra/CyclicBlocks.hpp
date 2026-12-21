#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CyclicBlocks.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CyclicBlocks.hpp.html
#include <algorithm>
#include <climits>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
// Deterministic decomposition over an exact field. No factorization and
// no assumption that the matrix is cyclic or that the field is large.
template<class F>
class CyclicBlocks {
public:
    using Vector = std::vector<F>;
    using Matrix = std::vector<Vector>;

private:
    int n_ = 0;
    Matrix s_, inv_, blocks_;
    Vector minimum_{F(1)};

    static Vector zero(int n) { return Vector(n,F(0)); }
    static Matrix zeros(int n,int m) { return Matrix(n,zero(m)); }
    static Matrix identity(int n) {
        Matrix a = zeros(n,n);
        for (int i=0; i<n; ++i) a[i][i]=F(1);
        return a;
    }
    static void axpy(Vector& v, const Vector& a, F c) {
        if (c == F(0)) return;
        for (std::size_t i=0; i<a.size(); ++i) v[i]=v[i]+c*a[i];
    }
    static Vector times(const Matrix& a, const Vector& v) {
        Vector y = zero(int(a.size()));
        for (std::size_t i=0; i<a.size(); ++i)
            for (std::size_t j=0; j<v.size(); ++j) y[i]=y[i]+a[i][j]*v[j];
        return y;
    }
    static Matrix product(const Matrix& a, const Matrix& b) {
        if (a.empty()) return {};
        Matrix c = zeros(int(a.size()),int(b[0].size()));
        for (std::size_t i=0; i<a.size(); ++i)
            for (std::size_t j=0; j<b.size(); ++j) axpy(c[i],b[j],a[i][j]);
        return c;
    }
    static Matrix inverse(Matrix a) {
        int n=int(a.size());
        Matrix b=identity(n);
        for (int i=0; i<n; ++i) {
            int j=i;
            while (j<n && a[j][i]==F(0)) ++j;
            if (j==n) throw std::logic_error("not a field or invalid inverse");
            std::swap(a[j],a[i]);
            std::swap(b[j],b[i]);
            F x=a[i][i].inv();
            for (F& y:a[i]) y=y*x;
            for (F& y:b[i]) y=y*x;
            for (j=0; j<n; ++j) if (j!=i) {
                F q=F(0)-a[j][i];
                axpy(a[j],a[i],q);
                axpy(b[j],b[i],q);
            }
        }
        return b;
    }

    static void trim(Vector& a) {
        while (!a.empty() && a.back()==F(0)) a.pop_back();
    }
    // Monic divisor. Quotient is used only for exact divisions.
    static Vector divide(Vector a, const Vector& b, bool quotient=false) {
        int n=int(a.size()), m=int(b.size());
        Vector q=zero(std::max(0,n-m+1));
        for (int i=n-m; i>=0; --i) {
            F c=a[i+m-1];
            q[i]=c;
            for (int j=0; j<m; ++j) a[i+j]=a[i+j]-c*b[j];
        }
        if (quotient) return q;
        trim(a);
        return a;
    }
    static Vector gcd(Vector a, Vector b) {
        while (!b.empty()) {
            F x=b.back().inv();
            for (F& y:b) y=y*x;
            Vector r=divide(std::move(a),b);
            a=std::move(b);
            b=std::move(r);
        }
        return a;
    }
    static Vector multiply(const Vector& a,const Vector& b) {
        if (a.empty() || b.empty()) return {};
        Vector c=zero(int(a.size()+b.size()-1));
        for (std::size_t i=0; i<a.size(); ++i)
            for (std::size_t j=0; j<b.size(); ++j)
                c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    }

    struct Orbit {
        Matrix columns; // Transposed Krylov basis W.
        std::vector<int> pivots;
        Vector polynomial;
    };
    static Orbit orbit(const Matrix& a,Vector v) {
        Orbit z;
        int n=int(v.size());
        Matrix rows, expressions;
        for (int i=0;; ++i) {
            Vector y=v, f=zero(i+1);
            f[i]=F(1);
            for (int j=0; j<i; ++j) {
                F c=F(0)-y[z.pivots[j]];
                axpy(y,rows[j],c);
                axpy(f,expressions[j],c);
            }
            int j=0;
            while (j<n && y[j]==F(0)) ++j;
            if (j==n) {
                z.polynomial=std::move(f);
                return z;
            }
            F x=y[j].inv();
            for (F& b:y) b=b*x;
            for (F& b:f) b=b*x;
            rows.push_back(std::move(y));
            expressions.push_back(std::move(f));
            z.pivots.push_back(j);
            z.columns.push_back(v);
            v=times(a,v);
        }
    }
    static Vector apply_poly(const Orbit& z,const Vector& f) {
        Vector y=zero(int(z.columns.front().size()));
        if (f!=z.polynomial)
            for (std::size_t j=0; j<f.size(); ++j) axpy(y,z.columns[j],f[j]);
        return y;
    }
    // If g does not divide f, extract from g the complete prime powers
    // with higher exponent than in f. Combining coprime components yields
    // a vector with annihilator lcm(f,g), strictly increasing the degree.
    static Vector grow(const Orbit& a,const Orbit& b) {
        const auto& f=a.polynomial;
        const auto& g=b.polynomial;
        Vector h=divide(g,gcd(f,g),true), left=g;
        if (h.size()<=1) throw std::logic_error("field arithmetic");
        for (;;) {
            Vector shared=gcd(left,h);
            if (shared.size()==1) break;
            left=divide(std::move(left),shared,true);
        }
        Vector v=apply_poly(a,gcd(f,divide(g,left,true)));
        axpy(v,apply_poly(b,left),F(1));
        return v;
    }

    // Extract one invariant direct summand in the current basis E.
    void peel(Matrix& a, Matrix& e) {
        int n=int(a.size()), offset=n_-n;
        Vector seed=zero(n);
        seed[0]=F(1);
        for (;;) {
            Orbit z=orbit(a,std::move(seed));
            const auto& f=z.polynomial;
            int d=int(f.size())-1;
            Matrix w=zeros(n,d);
            for (int i=0;i<n;++i)
                for (int j=0;j<d;++j) w[i][j]=z.columns[j][i];
            Matrix left, r;
            if (d<n) {
                Matrix pivot;
                for (int i:z.pivots) pivot.push_back(w[i]);
                r=inverse(std::move(pivot));
                // u W = (0,...,0,1). Then K W has a unit antidiagonal.
                Vector u=zero(n), check=zero(n);
                for (int i=0;i<d;++i) u[z.pivots[i]]=r.back()[i];
                Matrix k;
                for (int i=0;i<d;++i) {
                    axpy(check,u,f[i]);
                    Vector next=zero(n);
                    for (int j=0;j<n;++j) axpy(next,a[j],u[j]);
                    k.push_back(std::move(u));
                    u=std::move(next);
                }
                axpy(check,u,F(1));
                int j=0;
                while (j<n && check[j]==F(0)) ++j;
                if (j<n) {
                    // u f(A) e_j != 0 witnesses f(A) e_j != 0.
                    Vector unit=zero(n);
                    unit[j]=F(1);
                    seed=grow(z,orbit(a,std::move(unit)));
                    continue;
                }
                left=product(inverse(product(k,w)),k);
            }
            minimum_=multiply(divide(minimum_,gcd(minimum_,f),true),f);
            blocks_.push_back(f);
            Matrix global=product(e,w);
            for (int i=0;i<n_;++i)
                std::copy(global[i].begin(),global[i].end(),s_[i].begin()+offset);
            if (d==n) {
                a.clear();
                return;
            }

            // ker(K) is invariant and complementary to W. Nonpivot
            // coordinate vectors projected by I-W*left form its basis.
            std::vector<bool> used(n);
            for (int i:z.pivots) used[i]=true;
            std::vector<int> keep;
            for (int i=0;i<n;++i) if (!used[i]) keep.push_back(i);
            int m=n-d;
            Matrix next_e=zeros(n_,m), next_a=zeros(m,m);
            for (int i=0;i<n_;++i) for (int j=0;j<m;++j) {
                F x=e[i][keep[j]];
                for (int t=0;t<d;++t) x=x-global[i][t]*left[t][keep[j]];
                next_e[i][j]=x;
            }
            // Quotient coordinates of x: x_N - W_N W_P^{-1} x_P.
            Matrix wr=product(w,r);
            for (int i=0;i<m;++i) for (int j=0;j<m;++j) {
                F x=a[keep[i]][keep[j]];
                for (int t=0;t<d;++t) x=x-wr[keep[i]][t]*a[z.pivots[t]][keep[j]];
                next_a[i][j]=x;
            }
            a=std::move(next_a);
            e=std::move(next_e);
            return;
        }
    }

    static Vector remainder(std::uint64_t k,const Vector& f) {
        Vector b{F(1)}, x=divide({F(0),F(1)},f);
        while (k) {
            if (k&1) b=divide(multiply(b,x),f);
            k>>=1;
            if (k) x=divide(multiply(x,x),f);
        }
        b.resize(f.size()-1,F(0));
        return b;
    }
public:
    explicit CyclicBlocks(Matrix a) {
        if (a.size()>INT_MAX/4) throw std::length_error("matrix size");
        for (const auto& row:a) if (row.size()!=a.size())
            throw std::invalid_argument("square matrix required");
        n_=int(a.size());
        Matrix e=identity(n_);
        s_=zeros(n_,n_);
        while (!a.empty()) peel(a,e);
        inv_=inverse(s_);
    }
    const Matrix& basis() const { return s_; }
    const Matrix& inverse_basis() const { return inv_; }
    // Monic polynomials, low coefficient first. Not a divisibility chain.
    const Matrix& blocks() const { return blocks_; }
    const Vector& minimal_polynomial() const { return minimum_; }

    Vector apply(std::uint64_t k, const Vector& v) const {
        if (v.size()!=std::size_t(n_)) throw std::invalid_argument("vector length");
        Vector x=times(inv_,v);
        int pos=0;
        for (const auto& f:blocks_) {
            int d=int(f.size())-1;
            Vector y(x.begin()+pos,x.begin()+pos+d);
            y=divide(multiply(y,remainder(k,f)),f);
            y.resize(d,F(0));
            std::copy(y.begin(),y.end(),x.begin()+pos);
            pos+=d;
        }
        return times(s_,x);
    }
    Matrix power(std::uint64_t k) const {
        Matrix a=zeros(n_,n_);
        int pos=0;
        for (const auto& f:blocks_) {
            int d=int(f.size())-1;
            auto x=remainder(k,f);
            for (int j=0; j<d; ++j) {
                for (int i=0; i<d; ++i) axpy(a[pos+i],inv_[pos+j],x[i]);
                F last=x.back();
                for (int i=d-1;i>0;--i) x[i]=x[i-1]-last*f[i];
                x[0]=F(0)-last*f[0];
            }
            pos+=d;
        }
        return product(s_,a);
    }
};
} // namespace eez::fast
