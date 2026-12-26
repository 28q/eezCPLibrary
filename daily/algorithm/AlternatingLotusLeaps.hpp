#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingLotusLeaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingLotusLeaps.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct LotusLeaps{std::int64_t score;int forward,backward;};
inline LotusLeaps alternating_lotus_leaps(std::span<const std::int32_t>score){
    using namespace transport_detail;int n=size(score.size());check(n>=2);int z=n-1;LotusLeaps ans{0,z,1};
    for(int c=1;c<z;++c){int cap=(z-1)/c-1;if(z%c==0)cap=std::min(cap,(z/c-1)/2);std::int64_t sum=0;
        for(int k=1;k<=cap;++k){int off=k*c;sum+=std::int64_t(score[off])+score[z-off];if(sum>ans.score)ans={sum,z-off,z-off-c};}}
    return ans;
}
} // namespace eez::daily
