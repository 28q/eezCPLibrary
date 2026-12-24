#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookRoundDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RookRoundDecomposition.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
struct RookRun{std::int32_t repeat;std::vector<int> column;};
struct RookRoundPlan{std::int64_t rounds;std::vector<RookRun> runs;};
// Add one to one cell per row and column in each round. Compress equal consecutive rounds.
inline std::optional<RookRoundPlan> rook_round_decomposition(const Matrix& target){
    auto [h,n]=detail::shape(target);if(h!=n)return {};
    if(!n)return RookRoundPlan{0,{}};
    Matrix left=target;std::vector<std::int64_t> row(n),col(n);
    for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(left[i][j]<0)throw std::invalid_argument("negative stock");row[i]+=left[i][j];col[j]+=left[i][j];}
    const auto rounds=row[0];for(int i=0;i<n;++i)if(row[i]!=rounds||col[i]!=rounds)return {};
    RookRoundPlan out{rounds,{}};std::int64_t rem=rounds;
    while(rem){std::vector<std::pair<int,int>> e;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(left[i][j])e.emplace_back(i,j);
        auto m=eez::daily::bipartite_matching(n,n,e);if(m.edge_ids.size()!=static_cast<std::size_t>(n))throw std::logic_error("regular support lost matching");
        RookRun run{INT32_MAX,std::vector<int>(n)};for(auto k:m.edge_ids){auto [i,j]=e[k];run.column[i]=j;run.repeat=std::min(run.repeat,left[i][j]);}
        for(int i=0;i<n;++i)left[i][run.column[i]]-=run.repeat;
        rem-=run.repeat;out.runs.push_back(std::move(run));}
    return out;
}
}
