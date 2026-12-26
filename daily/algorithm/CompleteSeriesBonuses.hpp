#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteSeriesBonuses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteSeriesBonuses.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BonusSeries{std::uint32_t count,points,bonus;};
struct BonusSeriesPlan{std::uint64_t problems;std::vector<std::uint32_t> solved;};
inline std::optional<BonusSeriesPlan> complete_series_bonuses(std::span<const BonusSeries> tasks,std::uint64_t goal){
    using U=std::uint64_t;using M=std::uint32_t;if(tasks.size()>22)throw std::length_error("at most 22 series");for(auto s:tasks)if(!s.count)throw std::invalid_argument("nonempty series");
    M n=M(tasks.size()),end=M(1)<<n,bmask=0,partial=n;U best=std::numeric_limits<U>::max();M bnum=0;auto add=[&](U x,U y){return x>=goal || y>=goal-x?goal:x+y;};
    for(M mask=0;mask<end;++mask){U base=0,count=0;M top=n;for(M i=0;i<n;++i){auto s=tasks[i];if(mask>>i&1){base=add(add(base,U(s.count)*s.points),s.bonus);count+=s.count;}
            else if(top==n || s.points>tasks[top].points || (s.points==tasks[top].points && s.count>tasks[top].count))top=i;}
        M take=0;if(base<goal){if(top==n||!tasks[top].points)continue;U needed=(goal-base-1)/tasks[top].points+1;if(needed>=tasks[top].count)continue;take=M(needed);count+=take;}
        if(count<best){best=count;bmask=mask;partial=top;bnum=take;}}
    if(best==std::numeric_limits<U>::max())return std::nullopt;
    BonusSeriesPlan out{best,std::vector<M>(n)};for(M i=0;i<n;++i)if(bmask>>i&1)out.solved[i]=tasks[i].count;
    if(partial<n)out.solved[partial]=bnum;
    return out;
}
} // namespace eez::daily
