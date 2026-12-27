#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeDecimalProductPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WholeDecimalProductPairs.hpp.html
#include <array>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>

namespace eez::daily {
inline std::uint64_t whole_decimal_product_pairs(std::span<const std::string> decimal){
    using U=std::uint64_t;if(decimal.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("bag size");
    std::array<std::array<U,19>,19> freq{};U out=0;
    for(auto const&s:decimal){bool dot=false;unsigned frac=0;U x=0;auto push=[&](unsigned v){if(x>(std::numeric_limits<U>::max()-v)/10)throw std::overflow_error("scaled decimal");x=10*x+v;};
        if(s.empty()||s.front()=='.')throw std::invalid_argument("decimal string");
        for(char c:s){if(c=='.'&&!dot){dot=true;continue;}if(c<'0'||c>'9'||(dot&&++frac>9))throw std::invalid_argument("decimal digits");push(unsigned(c-'0'));}
        while(frac++<9)push(0);
        unsigned p=0,q=0;if(!x){p=q=18;}else{while(p<18&&x%2==0){x/=2;++p;}while(q<18&&x%5==0){x/=5;++q;}}
        for(unsigned i=18-p;i<=18;++i)for(unsigned j=18-q;j<=18;++j)out+=freq[i][j];
        ++freq[p][q];}
    return out;
}
} // namespace eez::daily
