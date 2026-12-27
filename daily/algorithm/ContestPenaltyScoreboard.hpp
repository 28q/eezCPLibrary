#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPenaltyScoreboard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPenaltyScoreboard.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct ContestSubmission{unsigned team,problem;std::uint32_t time;char verdict;};
struct ContestStanding{unsigned team;std::size_t solved=0;std::uint64_t penalty=0;};
inline std::vector<ContestStanding> contest_penalty_scoreboard(std::span<const ContestSubmission> log,std::uint32_t penalty=20){
    using U=std::uint64_t;std::map<unsigned,ContestStanding> teams;std::map<std::pair<unsigned,unsigned>,std::pair<bool,U>> seen;
    std::uint32_t previous=0;
    for(auto [t,p,time,v]:log){if(time<previous)throw std::invalid_argument("chronological submissions");previous=time;
        auto &row=teams[t];row.team=t;auto& [done,bad]=seen[{t,p}];if(done)continue;
        if(v=='I'){if(bad==std::numeric_limits<U>::max())throw std::overflow_error("wrong attempts");++bad;}
        if(v=='C'){U room=std::numeric_limits<U>::max()-row.penalty;if(time>room||(penalty&&bad>(room-time)/penalty))throw std::overflow_error("penalty");
            row.penalty+=time+bad*penalty;++row.solved;done=true;}}
    std::vector<ContestStanding> out;for(auto const&[id,row]:teams)out.push_back(row);
    std::sort(out.begin(),out.end(),[](auto a,auto b){if(a.solved!=b.solved)return a.solved>b.solved;return std::tie(a.penalty,a.team)<std::tie(b.penalty,b.team);});return out;
}
} // namespace eez::daily
