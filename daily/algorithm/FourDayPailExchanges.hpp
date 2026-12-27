#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDayPailExchanges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourDayPailExchanges.hpp.html
#include <algorithm>
#include <bit>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> four_day_pail_exchanges(std::span<const std::uint32_t> a,std::span<const std::uint32_t>b){
    if(a.size()>30||b.size()>30||a.size()+b.size()>30)throw std::length_error("at most thirty buckets");
    std::vector<std::uint32_t>w(a.begin(),a.end());w.insert(w.end(),b.begin(),b.end());unsigned all=(1u<<w.size())-1;std::vector<std::int64_t> out;
    auto visit=[&](auto&&self,unsigned step,unsigned loc,std::int64_t val)->void{if(step==4){out.push_back(val);return;}for(auto bits=step%2?all^loc:loc;bits;bits&=bits-1){auto j=std::countr_zero(bits);self(self,step+1,loc^(1u<<j),val+(step%2?std::int64_t(w[j]):-std::int64_t(w[j])));}};
    visit(visit,0,(1u<<a.size())-1,0);std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());return out;
}
} // namespace eez::daily
