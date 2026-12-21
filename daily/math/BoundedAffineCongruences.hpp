#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedAffineCongruences.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BoundedAffineCongruences.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class BoundedAffineCongruences {
public:
    using Count=__uint128_t;
    using Word=std::uint64_t;
    using Signed=std::int64_t;
    using Token=std::size_t;
    struct Progression {Signed first;Word period;Count count;};
private:
    using W=__int128_t;
    Progression current_{0,0,0};
    std::vector<Progression> history_;

    static Word norm(Signed x,Word m){
        const W r=W(x)%W(m);
        return Word(r<0?r+m:r);
    }
    static Word mul(Word x,Word y,Word m){return Word(Count(x)*y%m);}
    static Word sub(Word x,Word y,Word m){return x>=y?x-y:m-(y-x);}
    static Word inverse(Word a,Word m){
        Word r=m,s=a,u=0,v=1;
        while(s){
            const Word t=sub(u,mul(r/s,v,m),m);
            r%=s;std::swap(r,s);u=v;v=t;
        }
        return u;
    }
    void set(Progression p){history_.push_back(current_);current_=p;}
    Signed at(Count i)const{
        return Signed(W(current_.first)+W(Count(current_.period)*i));
    }

public:
    BoundedAffineCongruences(Signed lower,Signed upper){
        if(lower<=upper){
            const Count n=Count(W(upper)-lower)+1;
            current_={lower,n>1?Word(1):Word(0),n};
        }
    }
    Count count()const{return current_.count;}
    std::optional<Progression> progression()const{
        if(!count())return std::nullopt;
        return current_;
    }
    std::optional<Signed> first()const{return kth(0);}
    std::optional<Signed> kth(Count i)const{
        if(i>=count())return std::nullopt;
        return at(i);
    }
    bool contains(Signed x)const{
        if(!count() || x<current_.first)return false;
        if(count()==1)return x==current_.first;
        const Count d=Count(W(x)-current_.first);
        return d%current_.period==0 && d/current_.period<count();
    }

    Token snapshot()const{return history_.size();}
    void rollback(Token t){
        if(t>history_.size())throw std::out_of_range("affine congruence rollback token");
        if(t==history_.size())return;
        current_=history_[t];history_.resize(t);
    }

    void clip(Signed lower,Signed upper){
        if(lower>upper || !count() || current_.first>upper || at(count()-1)<lower){
            set({0,0,0});return;
        }
        if(count()==1){set(current_);return;}
        const W d=W(lower)-current_.first;
        const Count from=d<=0?0:(Count(d)+current_.period-1)/current_.period;
        const Count last=(Count(W(upper)-current_.first))/current_.period;
        const Count to=std::min(count()-1,last);
        if(from>to){set({0,0,0});return;}
        set({at(from),to==from?0:current_.period,to-from+1});
    }

    void intersect(Signed a,Signed b,Word modulus){
        if(!modulus)throw std::invalid_argument("zero affine congruence modulus");
        intersect_residues(norm(a,modulus),norm(b,modulus),modulus);
    }
    void intersect_residues(Word a,Word b,Word m){
        if(!m)throw std::invalid_argument("zero affine congruence modulus");
        if(!count() || m==1){set(current_);return;}
        const Word A=mul(a,current_.period,m),B=sub(b%m,mul(a,norm(current_.first,m),m),m);
        const Word g=std::gcd(A,m);
        if(B%g){set({0,0,0});return;}
        const Word q=m/g, j=q==1?0:mul(B/g,inverse(A/g,q),q);
        if(j>=count()){set({0,0,0});return;}
        const Count n=1+(count()-1-j)/q;
        // Two surviving values certify their spacing fits in uint64_t.
        const Word period=n>1?Word(Count(current_.period)*q):0;
        set({at(j),period,n});
    }
};

} // namespace eez::daily
