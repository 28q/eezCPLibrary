#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissGestureTournament.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissGestureTournament.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::size_t,std::size_t>> swiss_gesture_tournament(std::span<const std::string> moves){
    auto n=moves.size();if(n%2)throw std::invalid_argument("even player count");auto r=n?moves[0].size():0;
    std::vector<std::pair<std::size_t,std::size_t>> rank;for(std::size_t i=0;i<n;++i){if(moves[i].size()!=r||moves[i].find_first_not_of("GCP")!=std::string::npos)throw std::invalid_argument("equal rounds of GCP");rank.emplace_back(i,0);}
    auto wins=[](char a,char b){return (a=='G'&&b=='C')||(a=='C'&&b=='P')||(a=='P'&&b=='G');};
    for(std::size_t j=0;j<r;++j){for(std::size_t i=0;i<n;i+=2){auto& x=rank[i];auto& y=rank[i+1];char a=moves[x.first][j],b=moves[y.first][j];x.second+=wins(a,b);y.second+=wins(b,a);}
        std::sort(rank.begin(),rank.end(),[](auto x,auto y){return x.second!=y.second?x.second>y.second:x.first<y.first;});}return rank;
}
} // namespace eez::daily
