#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransferableRunoffBallots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TransferableRunoffBallots.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RunoffResult{std::vector<std::size_t> winners;std::vector<std::vector<std::size_t>> eliminated;};
inline RunoffResult transferable_runoff(std::size_t candidates,const std::vector<std::vector<std::size_t>>& ballots){
    const auto n=candidates,b=ballots.size();std::vector<std::size_t> mark(n,b),cursor(b);std::vector<bool> alive(n,true);
    std::vector<std::vector<std::size_t>> voters(n);RunoffResult out;
    for(std::size_t j=0;j<b;++j){const auto& row=ballots[j];if(row.size()!=n)throw std::invalid_argument("full ballot required");
        for(auto v:row){if(v>=n||mark[v]==j)throw std::invalid_argument("ballot must be a permutation");mark[v]=j;}if(n)voters[row[0]].push_back(j);}
    while(n){
        std::size_t low=std::numeric_limits<std::size_t>::max(),high=0;
        for(std::size_t i=0;i<n;++i)if(alive[i]){low=std::min(low,voters[i].size());high=std::max(high,voters[i].size());}
        if(low==high || high>b/2){for(std::size_t i=0;i<n;++i)if(alive[i]&&voters[i].size()==high)out.winners.push_back(i);break;}
        auto& gone=out.eliminated.emplace_back();
        for(std::size_t i=0;i<n;++i)if(alive[i] && voters[i].size()==low){alive[i]=false;gone.push_back(i);}
        for(auto i:gone){for(auto j:voters[i]){auto& p=cursor[j];while(!alive[ballots[j][p]])++p;voters[ballots[j][p]].push_back(j);}
            std::vector<std::size_t>().swap(voters[i]);}
    }return out;
}
} // namespace eez::daily
