#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/RectangularAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct RectangularAssignmentResult {
    std::int64_t cost = 0;
    std::vector<std::size_t> column;
    std::vector<std::int64_t> row_dual, column_dual;
};

// Complete N×M cost matrix (N<=M): choose distinct columns, one per row.
inline RectangularAssignmentResult rectangular_assignment(
    const std::vector<std::vector<std::int64_t>>& cost) {
    using I = std::int64_t;
    const auto n=cost.size();
    if (!n) return {};
    const auto m=cost.front().size();
    if (n>m) throw std::invalid_argument("assignment has more rows than columns");
    constexpr auto inf = std::numeric_limits<I>::max();
    const auto lim = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1) : 0;
    std::vector<I> u(n+1),v(m+1);
    for (std::size_t i=0;i<n;++i) {
        if (cost[i].size()!=m) throw std::invalid_argument("ragged cost matrix");
        for (auto x:cost[i]) if (x < -lim || x > lim)
            throw std::overflow_error("assignment cost bound");
        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());
    }
    std::vector<std::size_t> owner(m+1),from(m+1);
    for (std::size_t i=1;i<=n;++i) {
        owner[0]=i;
        std::size_t j=0;
        std::vector<I> slack(m+1,inf);
        std::vector<bool> seen(m+1);
        do {
            seen[j]=true;
            const auto row=owner[j];
            auto delta=inf;
            std::size_t k=0;
            for (std::size_t b=1;b<=m;++b) if (!seen[b]) {
                const I d=cost[row-1][b-1]-u[row]-v[b];
                if (d<slack[b]) {slack[b]=d;from[b]=j;}
                if (slack[b]<delta) {delta=slack[b];k=b;}
            }
            for (std::size_t b=0;b<=m;++b) {
                if (seen[b]) {
                    u[owner[b]]+=delta;
                    if (b) v[b]-=delta;
                } else slack[b]-=delta;
            }
            j=k;
        } while (owner[j]);
        while (j) {
            const auto k=from[j];
            owner[j]=owner[k];
            j=k;
        }
    }
    RectangularAssignmentResult result;
    result.column.resize(n);
    for (std::size_t j=1;j<=m;++j) if (owner[j]) {
        const auto i=owner[j]-1;
        result.column[i]=j-1;
        result.cost+=cost[i][j-1];
    }
    result.row_dual.assign(u.begin()+1,u.end());
    result.column_dual.assign(v.begin()+1,v.end());
    return result;
}

} // namespace eez::daily
