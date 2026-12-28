#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNetworkRelabelingEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNetworkRelabelingEdits.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
struct WeightedNetworkRelabelingEdits {
    struct Result{std::uint64_t cost;std::vector<int> mapping;std::vector<std::pair<int,int>> edits;};
    static Result solve(const std::vector<std::vector<int>>& target,const std::vector<std::vector<int>>& editable,
                        const std::vector<std::vector<std::uint32_t>>& cost){
        using transport_detail::check;int n=transport_detail::size(target.size());check(n<=10&&editable.size()==target.size()&&cost.size()==target.size());
        for(int i=0;i<n;++i){check(target[i].size()==target.size()&&editable[i].size()==target.size()&&cost[i].size()==target.size());
            transport_detail::bits(target[i]);transport_detail::bits(editable[i]);check(target[i][i]==0&&editable[i][i]==0);}
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)check(target[i][j]==target[j][i]&&editable[i][j]==editable[j][i]&&cost[i][j]==cost[j][i]);
        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);Result best{std::numeric_limits<std::uint64_t>::max(),{},{}};
        do{std::uint64_t sum=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[a[i]][a[j]])sum+=cost[a[i]][a[j]];
            if(sum<best.cost){best.cost=sum;best.mapping=a;}}while(std::next_permutation(a.begin(),a.end()));
        auto& p=best.mapping;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[p[i]][p[j]])best.edits.emplace_back(p[i],p[j]);
        return best;
    }
};
} // namespace eez::daily
