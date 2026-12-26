#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalGrowthPopulation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalGrowthPopulation.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class DecimalGrowthPopulation{
    std::vector<std::uint32_t> f_;std::uint32_t mod_;
public:
    explicit DecimalGrowthPopulation(std::size_t max_steps,std::uint32_t mod=1000000007):mod_(mod){
        if(!mod)throw std::invalid_argument("positive modulus");
        if(max_steps>f_.max_size()-10)throw std::length_error("growth table");
        f_.assign(max_steps+10,1%mod);for(std::size_t t=10;t<f_.size();++t)f_[t]=std::uint32_t((std::uint64_t(f_[t-9])+f_[t-10])%mod);
    }
    std::uint32_t total(std::span<const std::uint8_t> digits,std::size_t steps)const{
        if(steps>f_.size()-10)throw std::out_of_range("generation");
        std::uint64_t count=0;for(auto d:digits){if(d>9)throw std::invalid_argument("decimal digit");count=(count+f_[steps+d])%mod_;}return std::uint32_t(count);
    }
};
} // namespace eez::daily
