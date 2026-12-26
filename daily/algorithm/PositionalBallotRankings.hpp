#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositionalBallotRankings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PositionalBallotRankings.hpp.html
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
struct PositionalRanking{std::vector<std::size_t> order;std::vector<std::vector<std::size_t>> frequency;};
inline PositionalRanking positional_ballot_rankings(std::size_t n,std::span<const std::vector<std::size_t>> ballots){
    PositionalRanking out{std::vector<std::size_t>(n),std::vector<std::vector<std::size_t>>(n,std::vector<std::size_t>(n))};std::iota(out.order.begin(),out.order.end(),std::size_t(0));
    for(auto const& b:ballots){if(b.size()!=n)throw std::invalid_argument("complete ballot");std::vector<bool> seen(n);for(std::size_t i=0;i<n;++i){auto v=b[i];if(v>=n||seen[v])throw std::invalid_argument("ballot permutation");seen[v]=true;++out.frequency[v][i];}}
    std::sort(out.order.begin(),out.order.end(),[&](auto i,auto j){return out.frequency[i]!=out.frequency[j]?out.frequency[i]>out.frequency[j]:i<j;});return out;
}
} // namespace eez::daily
