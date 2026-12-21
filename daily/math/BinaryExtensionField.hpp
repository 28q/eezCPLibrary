#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryExtensionField.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html
#include <array>
#include <bit>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {

// Polynomial-basis GF(2^degree); the leading monomial of the modulus is implicit.
class BinaryExtensionField {
public:
    using Word=std::uint64_t;
private:
    unsigned degree_;
    Word lower_,mask_,top_;
    std::array<Word,64> artin_basis_{},artin_witness_{};

    static Word rem(Word a,Word b) {
        const auto db=std::bit_width(b);
        for(auto da=std::bit_width(a);da>=db;da=std::bit_width(a))
            a^=b<<(da-db);
        return a;
    }
    static Word gcd(Word a,Word b) {
        while(b) { const auto r=rem(a,b);a=b;b=r; }
        return a;
    }

    Word modulus_remainder(Word b) const {
        if(b==1) return 0;
        const auto lead=Word{1}<<(std::bit_width(b)-1);
        Word x=1;
        for(unsigned i=0;i<degree_;++i) {
            x<<=1;
            if(x&lead) x^=b;
        }
        return x^rem(lower_,b);
    }

    Word times(Word a,Word b) const {
        Word c=0;
        while(b) {
            if(b&1) c^=a;
            b>>=1;
            const bool reduce=(a&top_)!=0;
            a=(a<<1)&mask_;
            if(reduce) a^=lower_;
        }
        return c;
    }

    bool irreducible() const {
        const Word x=degree_==1?lower_:2;
        Word f=x;
        for(unsigned i=1;i<=degree_;++i) {
            f=times(f,f);
            if(i<=degree_/2) {
                const auto d=f^x;
                if(!d || gcd(d,modulus_remainder(d))!=1) return false;
            }
        }
        return f==x;
    }

    void check(Word a) const {
        if(a&~mask_) throw std::invalid_argument("noncanonical binary field element");
    }

public:
    BinaryExtensionField(unsigned degree,Word lower) : degree_(degree),lower_(lower) {
        if(!degree || degree>64) throw std::invalid_argument("invalid binary field degree");
        mask_=degree==64?~Word{0}:(Word{1}<<degree)-1;
        top_=Word{1}<<(degree-1);
        if((lower&~mask_) || !irreducible()) throw std::invalid_argument("reducible binary field polynomial");
        for(unsigned j=0;j<degree;++j) {
            Word w=Word{1}<<j, z=times(w,w)^w;
            while(z) {
                const auto k=std::bit_width(z)-1;
                if(!artin_basis_[k]) {
                    artin_basis_[k]=z;
                    artin_witness_[k]=w;
                    break;
                }
                z^=artin_basis_[k];
                w^=artin_witness_[k];
            }
        }
    }

    unsigned degree() const { return degree_; }
    Word add(Word a,Word b) const { check(a);check(b);return a^b; }
    Word multiply(Word a,Word b) const { check(a);check(b);return times(a,b); }
    Word power(Word a,Word e) const {
        check(a);
        Word r=1;
        while(e) {
            if(e&1) r=times(r,a);
            e>>=1;
            if(e) a=times(a,a);
        }
        return r;
    }
    Word inverse(Word a) const {
        check(a);
        if(!a) throw std::domain_error("zero has no field inverse");
        return power(a,mask_-1);
    }
    Word trace(Word a) const {
        check(a);
        Word tr=a;
        for(unsigned i=1;i<degree_;++i) { a=times(a,a);tr^=a; }
        return tr;
    }
    std::optional<Word> solve_artin_schreier(Word a) const {
        check(a);
        Word x=0;
        while(a) {
            const auto j=std::bit_width(a)-1;
            if(!artin_basis_[j]) return std::nullopt;
            a^=artin_basis_[j];
            x^=artin_witness_[j];
        }
        return x;
    }
};
}  // namespace eez::daily
