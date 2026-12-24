#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedRangeChminPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedRangeChminPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily {

// An interval [l,r) needs one tool of value Q[l]. These intervals commute.
struct RangeClampRequirement { std::size_t l, r; };
struct StockedRangeClampStep { std::size_t l, r, tool_id; };
struct RangeClampStockLevel {
    std::size_t target_index; // Q[target_index] is this required value
    std::size_t required, available;
};
enum class RangeClampStatus { reachable, length_mismatch, wrong_direction, insufficient_stock };
struct StockedRangeClampPlan {
    RangeClampStatus status = RangeClampStatus::reachable;
    std::optional<std::size_t> wrong_index;
    std::vector<RangeClampStockLevel> levels; // required thresholds only
    std::vector<StockedRangeClampStep> steps; // complete optimum or empty
    bool reachable() const { return status == RangeClampStatus::reachable; }
    std::optional<std::size_t> minimum_operations() const {
        if (!reachable()) return std::nullopt;
        return steps.size();
    }
};

namespace stocked_range_clamp_detail {
template<class P, class Q, class Less>
RangeClampStatus demand(const P& p, const Q& q, Less less,
                        std::vector<RangeClampRequirement>& out, std::optional<std::size_t>& bad) {
    if (p.size() != q.size()) return RangeClampStatus::length_mismatch;
    std::vector<std::size_t> open;
    for (std::size_t i=0; i<p.size(); ++i) {
        if (less(p[i],q[i])) { bad=i; out.clear(); return RangeClampStatus::wrong_direction; }
        // If Q[i] is above a tool's threshold, that tool cannot cross position i.
        while (!open.empty() && less(q[out[open.back()].l],q[i])) open.pop_back();
        if (!less(q[i],p[i])) continue;
        if (!open.empty() && !less(q[i],q[out[open.back()].l])) out[open.back()].r=i+1;
        else {
            open.push_back(out.size());
            out.push_back({i,i+1});
        }
    }
    return RangeClampStatus::reachable;
}
template<class P, class Q, class Less>
std::optional<std::vector<RangeClampRequirement>> requirements(const P& p,const Q& q,Less less) {
    std::vector<RangeClampRequirement> r; std::optional<std::size_t> bad;
    if (demand(p,q,less,r,bad) != RangeClampStatus::reachable) return std::nullopt;
    return r;
}
template<class P, class Q, class Stock, class Less>
StockedRangeClampPlan solve(const P& p, const Q& q, const Stock& stock, Less less) {
    StockedRangeClampPlan h;
    std::vector<RangeClampRequirement> req;
    h.status=demand(p,q,less,req,h.wrong_index);
    if (!h.reachable() || req.empty()) return h;

    std::vector<std::size_t> rid(req.size()), sid(stock.size()), chosen(req.size());
    std::iota(rid.begin(),rid.end(),std::size_t(0));
    std::iota(sid.begin(),sid.end(),std::size_t(0));
    auto order = [&](const auto& a,const auto& b,std::size_t i,std::size_t j) {
        return less(a,b) || (!less(b,a) && i<j);
    };
    std::sort(rid.begin(),rid.end(),[&](auto i,auto j) {
        return order(q[req[i].l],q[req[j].l],i,j);
    });
    std::sort(sid.begin(),sid.end(),[&](auto i,auto j) {
        return order(stock[i],stock[j],i,j);
    });

    std::size_t s=0;
    for (std::size_t i=0; i<rid.size();) {
        const auto target=req[rid[i]].l;
        std::size_t j=i+1;
        while (j<rid.size() && !less(q[target],q[req[rid[j]].l])) ++j;
        while (s<sid.size() && less(stock[sid[s]],q[target])) ++s;
        const auto start=s;
        while (s<sid.size() && !less(q[target],stock[sid[s]])) ++s;
        h.levels.push_back({target,j-i,s-start});
        if (s-start<j-i) h.status=RangeClampStatus::insufficient_stock;
        else for (std::size_t k=0; k<j-i; ++k) chosen[rid[i+k]]=sid[start+k];
        i=j;
    }
    if (h.reachable()) {
        h.steps.reserve(req.size());
        for (std::size_t i=0; i<req.size(); ++i) h.steps.push_back({req[i].l,req[i].r,chosen[i]});
    }
    return h;
}
} // namespace stocked_range_clamp_detail

// Requirements without a supplied stock; nullopt for a length or direction mismatch.
template<class P, class Q>
auto range_chmin_requirements(const P& p,const Q& q) {
    return stocked_range_clamp_detail::requirements(p,q,std::less<>{});
}
template<class P, class Q>
auto range_chmax_requirements(const P& p,const Q& q) {
    return stocked_range_clamp_detail::requirements(p,q,std::greater<>{});
}
template<class P, class Q, class Stock>
auto stocked_range_chmin_plan(const P& p,const Q& q,const Stock& stock) {
    return stocked_range_clamp_detail::solve(p,q,stock,std::less<>{});
}
template<class P, class Q, class Stock>
auto stocked_range_chmax_plan(const P& p,const Q& q,const Stock& stock) {
    return stocked_range_clamp_detail::solve(p,q,stock,std::greater<>{});
}

} // namespace eez::daily
