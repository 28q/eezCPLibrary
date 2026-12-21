#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RealRootIsolation.hpp
// https://28q.github.io/eezCPLibrary/daily/math/RealRootIsolation.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class Int>
class RealRootIsolation {
public:
    struct Rational { Int numerator,denominator; };
    // An exact singleton or a half-open interval (left,right].
    struct Root { Rational left,right; std::size_t multiplicity; bool exact; };
private:
    using Poly=std::vector<Int>;
    using Sequence=std::vector<Poly>;
    struct Factor { Sequence sturm; std::size_t multiplicity; };
    Poly original_;
    Sequence sturm_;
    std::vector<Factor> factors_;
    Int bound_=1;

    static Int absval(Int a){if(a<0)a=-a;return a;}
    static Int gcd_int(Int a,Int b){
        a=absval(std::move(a));b=absval(std::move(b));
        while(b!=0){Int r=a%b;a=std::move(b);b=std::move(r);}
        return a;
    }
    static void trim(Poly& p){while(!p.empty() && p.back()==0)p.pop_back();}
    static void primitive(Poly& p,bool positive=false){
        trim(p);
        if(p.empty())return;
        Int c=0;
        for(const auto& x:p){c=gcd_int(c,x);if(c==1)break;}
        if(positive && p.back()<0)c=-c;
        if(c!=1)for(auto& x:p)x/=c;
    }
    static Poly derivative(const Poly& p){
        Poly q;
        for(std::size_t j=1;j<p.size();++j)q.push_back(p[j]*Int(j));
        return q;
    }
    static Poly prem(Poly a,const Poly& b){
        const Int scale=absval(b.back());
        while(!a.empty() && a.size()>=b.size()){
            const std::size_t shift=a.size()-b.size();
            Int lead=a.back();
            if(b.back()<0)lead=-lead;
            for(auto& x:a)x*=scale;
            for(std::size_t i=0;i<b.size();++i)a[i+shift]-=lead*b[i];
            primitive(a);
        }
        return a;
    }
    static Poly gcd_poly(Poly a,Poly b){
        primitive(a,true);primitive(b,true);
        while(!b.empty()){
            auto r=prem(std::move(a),b);
            a=std::move(b);b=std::move(r);
            if(!b.empty() && b.back()<0)for(auto& x:b)x=-x;
        }
        return a;
    }
    static Poly divide_exact(Poly a,const Poly& b){
        if(b.empty() || a.size()<b.size())throw std::logic_error("invalid exact polynomial quotient");
        Poly q(a.size()-b.size()+1,Int(0));
        for(std::size_t k=q.size();k--!=0;){
            const Int lead=a[k+b.size()-1];
            if(lead%b.back()!=0)throw std::logic_error("nonintegral polynomial quotient");
            q[k]=lead/b.back();
            for(std::size_t j=0;j<b.size();++j)a[k+j]-=q[k]*b[j];
        }
        trim(a);
        if(!a.empty())throw std::logic_error("nonzero exact polynomial remainder");
        trim(q);
        return q;
    }
    static Sequence sturm(Poly p){
        Sequence seq;
        seq.push_back(std::move(p));
        if(seq.front().size()<=1)return seq;
        seq.push_back(derivative(seq.front()));
        primitive(seq.back());
        while(seq.back().size()>1){
            Poly r=prem(seq[seq.size()-2],seq.back());
            if(r.empty())break;
            for(auto& x:r)x=-x;
            seq.push_back(std::move(r));
        }
        return seq;
    }
    static int sign(const Poly& p,const Rational& x){
        Int h=p.back(),scale=1;
        for(std::size_t k=p.size()-1;k--!=0;){
            scale*=x.denominator;
            h=h*x.numerator+p[k]*scale;
        }
        return (h>0)-(h<0);
    }
    static std::size_t variation(const Sequence& seq,const Rational& x){
        std::size_t n=0;
        int last=0;
        for(const auto& p:seq)if(int v=sign(p,x);v){
            n+=last!=0 && last!=v;
            last=v;
        }
        return n;
    }
    static Rational normalize(Rational x){
        if(x.denominator<=0)throw std::invalid_argument("nonpositive root endpoint denominator");
        const Int g=gcd_int(x.numerator,x.denominator);
        x.numerator/=g;x.denominator/=g;
        return x;
    }
    static Rational midpoint(const Rational& a,const Rational& b){
        const Int g=gcd_int(a.denominator,b.denominator);
        const Int x=a.denominator/g,y=b.denominator/g;
        return normalize({a.numerator*y+b.numerator*x,2*a.denominator*y});
    }
    std::size_t multiplicity(const Rational& a,const Rational& b,bool exact) const {
        for(const auto& f:factors_){
            if(exact ? sign(f.sturm.front(),b)==0 : variation(f.sturm,a)>variation(f.sturm,b))
                return f.multiplicity;
        }
        throw std::logic_error("missing root multiplicity");
    }
public:
    explicit RealRootIsolation(std::span<const Int> coefficients,std::size_t degree_budget=256){
        std::size_t n=coefficients.size();
        while(n && coefficients[n-1]==0)--n;
        if(!n)throw std::invalid_argument("zero polynomial has infinitely many roots");
        if(n-1>degree_budget)throw std::length_error("root degree budget exceeded");
        original_.assign(coefficients.begin(),coefficients.begin()+n);
        primitive(original_);
        if(n==1){sturm_=sturm(original_);return;}
        const Int lead=absval(original_.back());
        for(std::size_t i=0;i+1<n;++i){
            const Int t=(absval(original_[i])+lead-1)/lead+1;
            if(t>bound_)bound_=t;
        }
        Poly positive=original_;
        primitive(positive,true);
        Poly c=gcd_poly(positive,derivative(positive));
        Poly w=divide_exact(positive,c);
        sturm_=sturm(w);
        for(std::size_t multiplicity=1;w.size()>1;++multiplicity){
            auto y=gcd_poly(w,c);
            auto z=divide_exact(w,y);
            if(z.size()>1)factors_.push_back({sturm(std::move(z)),multiplicity});
            c=divide_exact(std::move(c),y);
            w=std::move(y);
        }
    }
    int sign_at(const Rational& x) const {return sign(original_,normalize(x));}
    std::size_t count(const Rational& a,const Rational& b) const {
        const auto x=normalize(a),y=normalize(b);
        if(x.numerator*y.denominator>y.numerator*x.denominator)
            throw std::invalid_argument("inverted root interval");
        return variation(sturm_,x)-variation(sturm_,y);
    }
    std::vector<Root> isolate(std::size_t precision=0,std::size_t probe_budget=1'000'000,
                              std::size_t precision_budget=4096) const {
        if(precision>precision_budget)throw std::length_error("root precision budget exceeded");
        if(original_.size()==1)return {};
        const Int scale=Int(1)<<precision;
        struct Frame{Rational a,b;std::size_t va,vb;};
        Rational a{-bound_,1},b{bound_,1};
        std::vector<Frame> pending{{a,b,variation(sturm_,a),variation(sturm_,b)}};
        std::vector<Root> out;
        while(!pending.empty()){
            auto [l,r,vl,vr]=std::move(pending.back());pending.pop_back();
            if(vl==vr)continue;
            if(vl-vr==1){
                const bool exact=sign(sturm_.front(),r)==0;
                if(exact || (r.numerator*l.denominator-l.numerator*r.denominator)*scale
                             <= l.denominator*r.denominator){
                    const auto mult=multiplicity(l,r,exact);
                    out.push_back({exact?r:l,r,mult,exact});
                    continue;
                }
            }
            if(!probe_budget)throw std::length_error("root bisection probe budget exceeded");
            --probe_budget;
            auto mid=midpoint(l,r);
            const auto vm=variation(sturm_,mid);
            if(vm!=vr)pending.push_back({mid,std::move(r),vm,vr});
            if(vl!=vm)pending.push_back({std::move(l),std::move(mid),vl,vm});
        }
        return out;
    }
};
} // namespace eez::daily
