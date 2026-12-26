#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingFacePairGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingFacePairGame.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MatchingFaceGame{bool first_wins;std::optional<std::pair<std::size_t,std::size_t>> opening;};
inline MatchingFaceGame matching_face_pair_game(std::span<const std::pair<std::int32_t,std::int32_t>> cards){
    if(cards.size()>22)throw std::length_error("at most 22 cards");
    using M=std::uint32_t;M n=M(cards.size()),end=M(1)<<n;std::vector<M> partner(n);for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)if(cards[i].first==cards[j].first||cards[i].second==cards[j].second)partner[i]|=M(1)<<j;
    std::vector<std::uint8_t> win(end);std::optional<std::pair<std::size_t,std::size_t>> opening;
    for(M mask=1;mask<end;++mask){for(M x=mask;x&&!win[mask];x&=x-1){M i=M(std::countr_zero(x));
        for(M y=mask&partner[i];y;y&=y-1){M j=M(std::countr_zero(y));if(!win[mask^(M(1)<<i)^(M(1)<<j)]){win[mask]=1;if(mask==end-1)opening=std::pair<std::size_t,std::size_t>{i,j};break;}}}}
    return {win.back()!=0,opening};
}
} // namespace eez::daily
