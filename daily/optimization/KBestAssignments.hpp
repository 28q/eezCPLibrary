#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestAssignments.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/KBestAssignments.hpp.html
#include "RectangularAssignment.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RankedAssignment {
    std::int64_t cost;
    std::vector<std::size_t> column;
};

// Murty partitioning: the child reuses the fixed prefix and excludes one
// more column on its first free row.
inline std::vector<RankedAssignment> k_best_assignments(
    const std::vector<std::vector<std::optional<std::int64_t>>>& cost,std::size_t k) {
    using I=std::int64_t;
    const auto n=cost.size(), m=n?cost.front().size():0;
    constexpr I max=std::numeric_limits<I>::max();
    if(n>std::size_t(max/8-1))throw std::length_error("ranked assignment row count");
    const I limit=(max/8/(I(n)+1)-1)/(2*I(n)+1);
    for(const auto& row:cost){
        if(row.size()!=m)throw std::invalid_argument("ragged ranked assignment");
        for(auto x:row)if(x&&(*x<-limit||*x>limit))throw std::out_of_range("ranked assignment cost");
    }
    if(!k || n>m)return {};
    if(!n)return {{0,{}}};
    const auto barrier=(2*I(n)+1)*limit+1;
    struct Node { RankedAssignment best;std::size_t prefix;std::vector<std::size_t> forbidden; };
    const auto solve=[&](const std::vector<std::size_t>& reference,
                         std::size_t p,std::vector<std::size_t> banned)->std::optional<Node>{
        std::vector<bool> used(m),blocked(m);
        RankedAssignment out{0,{}};
        for(std::size_t i=0;i<p;++i){
            const auto j=reference[i];
            out.column.push_back(j);out.cost+=*cost[i][j];used[j]=true;
        }
        for(auto j:banned)blocked[j]=true;
        std::vector<std::size_t> columns;
        for(std::size_t j=0;j<m;++j)if(!used[j])columns.push_back(j);
        std::vector<std::vector<I>> a(n-p,std::vector<I>(columns.size(),barrier));
        for(std::size_t i=p;i<n;++i)for(std::size_t j=0;j<columns.size();++j){
            const auto c=columns[j];
            if((i!=p||!blocked[c])&&cost[i][c])a[i-p][j]=*cost[i][c];
        }
        const auto sub=rectangular_assignment(a);
        for(std::size_t i=0;i<sub.column.size();++i){
            const auto j=sub.column[i];
            if(a[i][j]==barrier)return std::nullopt;
            out.cost+=a[i][j];out.column.push_back(columns[j]);
        }
        return Node{std::move(out),p,std::move(banned)};
    };
    auto root=solve({},0,{});
    if(!root)return {};
    const auto cmp=[](const Node& a,const Node& b){return a.best.cost>b.best.cost;};
    std::priority_queue<Node,std::vector<Node>,decltype(cmp)> q(cmp);
    q.push(std::move(*root));
    std::vector<RankedAssignment> result;
    while(!q.empty()){
        auto node=q.top();q.pop();
        if(result.size()+1<k){
            for(auto p=node.prefix;p<n;++p){
                auto banned=p==node.prefix?node.forbidden:std::vector<std::size_t>{};
                banned.push_back(node.best.column[p]);
                if(auto child=solve(node.best.column,p,std::move(banned)))q.push(std::move(*child));
            }
        }
        result.push_back(std::move(node.best));
        if(result.size()==k)break;
    }
    return result;
}

} // namespace eez::daily
