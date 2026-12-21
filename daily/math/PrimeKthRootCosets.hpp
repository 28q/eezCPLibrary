#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeKthRootCosets.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeKthRootCosets.hpp.html
// Compressed exact k-th-root solution sets in a 64-bit prime field.

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Factor64.hpp"

namespace eez::daily {

class PrimeKthRootCosets {
public:
    using Word=std::uint64_t;

    class Coset {
        friend class PrimeKthRootCosets;
        Word p_, rep_, step_, count_;
        bool all_;
        Coset(Word p,Word rep,Word step,Word count,bool all=false)
            : p_(p),rep_(rep),step_(step),count_(count),all_(all) {}

    public:
        Word representative() const { return rep_; }
        Word step() const { return step_; }
        Word count() const { return count_; }
        bool all_residues() const { return all_; }
        [[nodiscard]] std::optional<Word> at(Word i) const {
            if (i>=count_) return std::nullopt;
            if (all_) return i;
            return mul(rep_,power(step_,i,p_),p_);
        }
    };

    explicit PrimeKthRootCosets(Word prime) : p_(prime) {
        if (!is_prime_64(prime)) throw std::invalid_argument("k-th root modulus must be prime");
        const Word order=p_-1;
        const auto factors=factorize_64(order);
        for (std::size_t i=0;i<factors.size();) {
            const Word ell=factors[i];
            Word q=1;
            do { q*=ell; } while (++i<factors.size() && factors[i]==ell);
            const Word other=order/q;
            parts_.push_back({ell,q,other*inverse(other%q,q)});
        }

        if (p_==2) return;
        for (g_=2;g_<p_;++g_) {
            bool primitive=true;
            for (const auto& part:parts_)
                if (power(g_,order/part.ell,p_)==1) { primitive=false; break; }
            if (primitive) return;
        }
        throw std::logic_error("no primitive root found in prime field");
    }

    Word modulus() const { return p_; }

    [[nodiscard]] std::optional<Coset> roots(Word k,Word a) const {
        a%=p_;
        if (k==0) {
            if (a!=1) return std::nullopt;
            return Coset(p_,0,1,p_,true);
        }
        if (a==0) return Coset(p_,0,1,1);
        const Word order=p_-1, d=std::gcd(k,order);
        if (power(a,order/d,p_)!=1) return std::nullopt;
        Word root=1;
        for (const auto& [ell,q,projector]:parts_) {
            const Word f=std::gcd(k,q);
            if (f==q) continue;
            const Word target=power(a,projector,p_);
            if (f==1) {
                root=mul(root,power(target,inverse(k%q,q),p_),p_);
            } else if (target!=1) {
                const Word Q=q/f, h=power(g_,order/q,p_), z=power(h,f,p_);
                const Word log=prime_power_log(target,z,Q,ell);
                const Word exp=mul(log,inverse((k/f)%Q,Q),Q);
                root=mul(root,power(h,exp,p_),p_);
            }
        }
        return Coset(p_,root,power(g_,order/d,p_),d);
    }

private:
    using Wide=__uint128_t;
    struct Part { Word ell,q,projector; };
    Word p_, g_=1;
    std::vector<Part> parts_;

    static Word mul(Word a,Word b,Word m) { return Word(Wide(a)*b%m); }

    static Word power(Word a,Word n,Word m) {
        Word r=1;
        while (n) {
            if (n&1) r=mul(r,a,m);
            n>>=1;
            if (n) a=mul(a,a,m);
        }
        return r;
    }

    static Word inverse(Word a,Word m) {
        Word r=m,s=a,u=0,v=1;
        while (s) {
            const Word w=mul(r/s,v,m);
            const Word next=u>=w ? u-w : m-(w-u);
            r%=s;
            std::swap(r,s);
            u=v;
            v=next;
        }
        return u;
    }

    Word prime_power_log(Word target,Word z,Word Q,Word ell) const {
        // Mixed case only: ell^2 <= q <= p-1, hence width <= 65536.
        Word lo=0,hi=65536;
        while (hi-lo>1) {
            const Word mid=lo+(hi-lo)/2;
            if (mid*mid>=ell) hi=mid;
            else lo=mid;
        }
        const Word width=hi, gamma=power(z,Q/ell,p_);
        std::vector<std::pair<Word,Word>> baby;
        baby.reserve(width);
        Word v=1;
        for (Word j=0;j<width;++j) {
            baby.emplace_back(v,j);
            v=mul(v,gamma,p_);
        }
        std::sort(baby.begin(),baby.end());
        const Word giant=power(gamma,ell-(width%ell),p_);
        const auto digit=[&](Word x) {
            for (Word b=0;b*width<ell;++b,x=mul(x,giant,p_)) {
                const auto it=std::lower_bound(baby.begin(),baby.end(),std::pair<Word,Word>{x,0});
                if (it!=baby.end() && it->first==x && b*width+it->second<ell)
                    return b*width+it->second;
            }
            throw std::logic_error("missing discrete-log digit in k-th root");
        };

        Word result=0;
        for (Word place=1;place<Q;place*=ell) {
            const Word a=digit(power(target,Q/(place*ell),p_))*place;
            result+=a;
            if (a) target=mul(target,power(z,Q-a,p_),p_);
        }
        if (target!=1) throw std::logic_error("incorrect discrete-log lift in k-th root");
        return result;
    }
};

} // namespace eez::daily
