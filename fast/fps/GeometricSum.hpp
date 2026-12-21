#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/GeometricSum.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Weighted discrete antiderivatives over an exact field, in sample or
// coefficient form. A table of m consecutive samples needs m! nonzero.
template<class F>
class GeometricSum {
    using V = std::vector<F>;
    F ratio_, constant_ = F(0);
    V partial_, weight_;

    static F pow(F x,std::uint64_t k) {
        F v(1);
        for (;k;k>>=1,x=x*x) if (k&1) v=v*x;
        return v;
    }
    static F integer(std::uint64_t n) {
        F v(0),b(1);
        for (;n;n>>=1,b=b+b) if (n&1) v=v+b;
        return v;
    }
    static int size(std::size_t m) {
        if (!m) throw std::invalid_argument("GeometricSum samples");
        if (m>INT_MAX/2) throw std::length_error("GeometricSum degree");
        return int(m);
    }
    static V invfact(int m,F& fact) {
        fact=F(1);
        for (int i=1;i<=m;++i) fact=fact*F(i);
        if (fact==F(0)) throw std::domain_error("GeometricSum characteristic");
        V t(m+1,F(0));
        t[m]=fact.inv();
        for (int i=m;i>0;--i) t[i-1]=t[i]*F(i);
        return t;
    }

public:
    // f(0),...,f(m-1), deg f < m. The scaled Lagrange table at 0,...,m
    // interpolates ratio^(m-i)*(S(i)-constant), even for zero ratio.
    GeometricSum(F ratio,const V& samples):ratio_(ratio) {
        int m=size(samples.size());
        F fact(1),mult(1);
        weight_=invfact(m,fact);
        for (int i=0;i<=m/2;++i) {
            F w=weight_[i]*weight_[m-i];
            weight_[i]=w;
            weight_[m-i]=w;
        }
        partial_.assign(m+1,F(0));
        for (int i=0;i<m;++i) {
            partial_[i+1]=partial_[i]+mult*samples[i];
            mult=mult*ratio;
        }
        mult=F(1);
        F acc(0);
        for (int i=m;i>=0;--i) {
            F w=mult*weight_[i];
            acc=acc+w*partial_[i];
            weight_[i]=w;
            mult=mult*(F(0)-ratio);
        }
        if (!(ratio==F(1))) constant_=fact*acc*pow(F(1)-ratio,m).inv();
        for (int i=0;i<=m;++i) weight_[i]=weight_[i]*(partial_[i]-constant_);
    }

    // Power samples i^degree by a multiplicative linear sieve. 0^0=1.
    static GeometricSum power(F r,int degree) {
        if (degree<0) throw std::invalid_argument("GeometricSum negative exponent");
        int m=size(std::size_t(degree)+1);
        V samples(m,F(1));
        if (degree) samples[0]=F(0);
        {
            std::vector<int> primes;
            std::vector<unsigned char> composite(m,0);
            for (int i=2;i<m;++i) {
                if (!composite[i]) {
                    primes.push_back(i);
                    samples[i]=pow(F(i),degree);
                }
                int top=(m-1)/i;
                for (int p : primes) {
                    if (p>top) break;
                    composite[i*p]=1;
                    samples[i*p]=samples[i]*samples[p];
                    if (i%p==0) break;
                }
            }
        }
        return GeometricSum(r,samples);
    }

    // Sum_{0<=i<n} ratio^i f(i). No divisions depending on the query,
    // including when n reduces to one of the sample nodes.
    F prefix(std::uint64_t n) const {
        if (n<partial_.size()) return partial_[std::size_t(n)];
        int m=int(partial_.size())-1;
        F x=integer(n), value(0), product(1);
        for (int i=0;i<=m;++i) {
            F t=x-F(i);
            value=value*t+product*weight_[i];
            product=product*t;
        }
        return constant_+pow(ratio_,n-m)*value;
    }
    // Rational generating function evaluated at ratio (not convergence).
    F limit() const {
        if (ratio_==F(1)) throw std::domain_error("GeometricSum ratio one");
        return constant_;
    }

    // Ascending coefficients of g such that r*g(X+h)-g(X)=f(X).
    // Return m+1 entries; normalize g(0)=0 for r=1. The convolution
    // callback returns the full linear product of nonempty vectors.
    template<class Conv>
    static V antidifference(F r,F h,const V& coeff,Conv conv) {
        int m=size(coeff.size());
        bool integrate=r==F(1);
        if (integrate && h==F(0)) throw std::domain_error("GeometricSum zero step");
        F fact(1);
        V inv=invfact(m,fact);
        V a(m,F(0)),b(m,F(0));
        F power=integrate ? h : r;
        fact=F(1);
        for (int i=0;i<m;++i) {
            // a is the symbol of r exp(h D) - 1 (divided by D for r=1).
            a[i]=power*inv[i+int(integrate)];
            power=power*h;
            b[m-1-i]=coeff[i]*fact;
            fact=fact*F(i+1);
        }
        if (!integrate) a[0]=a[0]-F(1);
        auto multiply=[&](const V& x,const V& y) {
            V z=conv(x,y);
            if (z.size()!=x.size()+y.size()-1)
                throw std::invalid_argument("GeometricSum convolution length");
            return z;
        };
        V inverse(1,a[0].inv());
        for (int k=1;k<m;) {
            int s=std::min(2*k,m);
            V error=multiply(V(a.begin(),a.begin()+s),inverse);
            // The first k coefficients of a*inverse are 1,0,...,0.
            V tail=multiply(V(error.begin()+k,error.begin()+s),inverse);
            for (int i=0;i<s-k;++i) inverse.push_back(F(0)-tail[i]);
            k=s;
        }
        b=multiply(inverse,b);
        V answer(m+1,F(0));
        for (int i=0;i<m;++i) {
            int j=i+int(integrate);
            answer[j]=b[m-1-i]*inv[j];
        }
        return answer;
    }
};

} // namespace eez::fast
