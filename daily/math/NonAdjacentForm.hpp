#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/NonAdjacentForm.hpp
// https://28q.github.io/eezCPLibrary/daily/math/NonAdjacentForm.hpp.html
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SignedBinaryDigit {
    unsigned bit;
    std::int64_t digit;
};

// n=sum(digit*2^bit), nonzero digits separated by at least width positions.
inline std::vector<SignedBinaryDigit> non_adjacent_form(std::uint64_t n,unsigned width=2) {
    using U=std::uint64_t;
    using I=std::int64_t;
    if(width<2 || width>64) throw std::invalid_argument("invalid signed binary window width");
    const auto mask=width==64?~U{0}:(U{1}<<width)-1,half=U{1}<<(width-1);
    std::vector<SignedBinaryDigit> out;
    for(unsigned bit=0;n;++bit) {
        if(!(n&1)) { n>>=1;continue; }
        const auto r=n&mask;
        if(r<half) {
            out.push_back({bit,static_cast<I>(r)});
            n=(n-r)>>1;
        } else {
            const auto magnitude=(U{0}-r)&mask;
            out.push_back({bit,-static_cast<I>(magnitude)});
            // n and magnitude are odd; their sum may require a 65th bit.
            n=(n>>1)+(magnitude>>1)+1;
        }
    }
    return out;
}
}  // namespace eez::daily
