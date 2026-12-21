#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExactBinary64Sum.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ExactBinary64Sum.hpp.html
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {

// Exact integer sum in units of 2^-1074, rounded just once on value().
class ExactBinary64Sum {
    using U=std::uint64_t;
    using W=std::uint32_t;
    using Magnitude=std::array<W,68>;
    static_assert(sizeof(double)==sizeof(U)&&std::numeric_limits<double>::is_iec559&&
                  std::numeric_limits<double>::digits==53&&std::numeric_limits<double>::max_exponent==1024);
    static constexpr U sign=U{1}<<63,lead=U{1}<<52,frac=lead-1;
    Magnitude plus_{},minus_{};
    U size_=0;

    static void add_block(Magnitude& a,std::size_t pos,U value) {
        for (;value;++pos) {
            const U sum=static_cast<U>(a[pos])+static_cast<W>(value);
            a[pos]=static_cast<W>(sum);
            value=(value>>32)+(sum>>32);
        }
    }

    static void add_array(Magnitude& a,const Magnitude& b) {
        U carry=0;
        for (std::size_t i=0;i<a.size();++i) {
            const U sum=static_cast<U>(a[i])+b[i]+carry;
            a[i]=static_cast<W>(sum);
            carry=sum>>32;
        }
    }

public:
    U size() const noexcept { return size_; }

    void add(double x) {
        const U raw=std::bit_cast<U>(x),exp=(raw>>52)&2047;
        if (exp==2047) throw std::invalid_argument("exact sum needs finite input");
        if (size_==std::numeric_limits<U>::max()) throw std::overflow_error("exact sum term count");
        ++size_;
        auto& a=(raw&sign)?minus_:plus_;
        const U mantissa=(raw&frac)|(exp?lead:0);
        const U shift=exp?exp-1:0,off=shift%32,pos=shift/32;
        add_block(a,pos,static_cast<U>(static_cast<W>(mantissa))<<off);
        add_block(a,pos+1,(mantissa>>32)<<off);
    }

    void merge(const ExactBinary64Sum& other) {
        if (other.size_>std::numeric_limits<U>::max()-size_)
            throw std::overflow_error("exact sum term count");
        size_+=other.size_;
        add_array(plus_,other.plus_);
        add_array(minus_,other.minus_);
    }

    double value() const noexcept {
        auto last=plus_.size();
        while (last&&plus_[last-1]==minus_[last-1]) --last;
        if (!last) return 0.0;
        const bool negative=plus_[last-1]<minus_[last-1];
        const auto& a=negative?minus_:plus_;
        const auto& b=negative?plus_:minus_;
        Magnitude d{};
        U borrow=0;
        for (std::size_t i=0;i<last;++i) {
            const U sub=static_cast<U>(b[i])+borrow;
            d[i]=static_cast<W>(static_cast<U>(a[i])-sub);
            borrow=a[i]<sub;
        }
        // Borrow cancellation can make the top difference limb zero.
        while (last&&!d[last-1]) --last;
        const U top=32*(last-1)+std::bit_width(d[last-1])-1;
        const U raw_sign=negative?sign:0;
        if (top<=52) return std::bit_cast<double>(raw_sign|(static_cast<U>(d[1])<<32)|d[0]);
        const auto bit=[&](U i){return (d[i/32]>>(i%32))&1U;};
        const U drop=top-52;
        U mantissa=0;
        for (U k=top+1;k-->drop;) mantissa=(mantissa<<1)|bit(k);
        U exponent=top-51;
        if (bit(drop-1)) {
            bool sticky=false;
            const U lower=drop-1;
            for (U i=0;i<lower/32;++i) sticky=sticky||d[i]!=0;
            const W mask=(W{1}<<(lower%32))-1;
            sticky=sticky||(d[lower/32]&mask)!=0;
            if (sticky||(mantissa&1)) {
                ++mantissa;
                if (mantissa==2*lead) { mantissa=lead; ++exponent; }
            }
        }
        if (exponent>=2047) return std::bit_cast<double>(raw_sign|(U{2047}<<52));
        return std::bit_cast<double>(raw_sign|(exponent<<52)|(mantissa&frac));
    }
};

} // namespace eez::daily
