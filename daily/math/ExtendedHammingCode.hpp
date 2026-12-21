#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExtendedHammingCode.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ExtendedHammingCode.hpp.html
#include <bit>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {

class ExtendedHammingCode {
    using U=std::uint64_t;
    unsigned data_bits_,body_bits_;

    static unsigned syndrome(U word) noexcept {
        unsigned s=0;
        for (;word;word&=word-1) s^=static_cast<unsigned>(std::countr_zero(word))+1;
        return s;
    }

public:
    enum class Status { clean, corrected, uncorrectable };
    struct Decoded {
        Status status;
        std::optional<U> data,word;
        std::optional<unsigned> corrected_bit;
    };

    explicit ExtendedHammingCode(unsigned data_bits):data_bits_(data_bits),body_bits_(0) {
        if (data_bits==0||data_bits>57) throw std::invalid_argument("Hamming data width");
        unsigned checks=0;
        while ((1U<<checks)<data_bits+checks+1) ++checks;
        body_bits_=data_bits+checks;
    }

    unsigned data_bits() const noexcept { return data_bits_; }
    unsigned word_bits() const noexcept { return body_bits_+1; }

    U encode(U data) const {
        if (data>>data_bits_) throw std::invalid_argument("Hamming data does not fit");
        U word=0;
        for (unsigned p=1;p<=body_bits_;++p)
            if (!std::has_single_bit(p)) {
                word|=(data&1)<<(p-1);
                data>>=1;
            }
        const auto s=syndrome(word);
        for (unsigned check=1;check<=body_bits_;check<<=1)
            if (s&check) word|=U{1}<<(check-1);
        if (std::popcount(word)%2) word|=U{1}<<body_bits_;
        return word;
    }

    Decoded decode(U word) const {
        if (word_bits()<64&&(word>>word_bits()))
            throw std::invalid_argument("Hamming word does not fit");
        const auto s=syndrome(word&((U{1}<<body_bits_)-1));
        const bool odd=std::popcount(word)%2;
        if ((s&&!odd)||s>body_bits_)
            return {Status::uncorrectable,std::nullopt,std::nullopt,std::nullopt};
        std::optional<unsigned> corrected;
        if (odd) {
            corrected=s?s-1:body_bits_;
            word^=U{1}<<*corrected;
        }
        U data=0;
        unsigned bit=0;
        for (unsigned p=1;p<=body_bits_;++p)
            if (!std::has_single_bit(p)) {
                data|=((word>>(p-1))&1)<<bit;
                ++bit;
            }
        return {odd?Status::corrected:Status::clean,data,word,corrected};
    }
};

} // namespace eez::daily
