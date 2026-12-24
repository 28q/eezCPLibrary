#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnSwapDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html
#include "InversionCount.hpp"
#include <algorithm>
#include <chrono>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class RowColumnSwapDistance {
    static std::vector<int> identity(int n) {
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0);
        return p;
    }
public:
    static constexpr int max_small_axis = 8;
    static constexpr std::size_t default_order_limit = 40320;
    enum class State { optimal, impossible, unknown };
    enum class Axis { row, column };
    struct Plan {
        std::uint64_t count = 0;
        // Element at destination i comes from original row_order[i] / column_order[i].
        std::vector<int> row_order, column_order;
        template<class Emit> void for_each_swap(Emit emit) const {
            auto axis = [&](Axis kind,const std::vector<int>& target) {
                auto cur=identity(static_cast<int>(target.size())), pos=cur;
                for (int i=0; i<static_cast<int>(target.size()); ++i) {
                    for (int j=pos[target[i]]; j>i; --j) {
                        emit(kind,j-1); // swap current positions j-1 and j of this axis
                        const int u=cur[j-1],v=cur[j];
                        std::swap(cur[j-1],cur[j]); pos[u]=j; pos[v]=j-1;
                    }
                }
            };
            axis(Axis::row,row_order); axis(Axis::column,column_order);
        }
    };
    struct Result {
        State state;
        std::size_t examined; // complete small-axis orders, not arbitrary search nodes
        std::optional<Plan> best; // valid whenever present; minimal iff state==optimal
    };

    // Rectangular integral/character grids. All cell values of equal value are interchangeable.
    template<class Grid>
    static Result solve(const Grid& p,const Grid& q,std::size_t order_limit=default_order_limit) {
        return solve_impl(p,q,order_limit,nullptr);
    }

    // A soft deadline: preprocessing and a candidate already in progress are not interrupted.
    template<class Grid>
    static Result solve_until(const Grid& p,const Grid& q,std::chrono::steady_clock::time_point deadline,
                              std::size_t order_limit=default_order_limit) {
        return solve_impl(p,q,order_limit,&deadline);
    }

private:
    template<class Grid>
    static Result solve_impl(const Grid& p,const Grid& q,std::size_t order_limit,
                             const std::chrono::steady_clock::time_point* deadline) {
        using Value=typename Grid::value_type::value_type;
        static_assert(std::integral<Value> && sizeof(Value)<=8);
        auto width = [](const Grid& grid) {
            const std::size_t w=grid.empty()?0:grid.front().size();
            for (const auto& row:grid)
                if (row.size()!=w) throw std::invalid_argument("ragged grid");
            return w;
        };
        const auto wp=width(p),wq=width(q);
        if (p.size()!=q.size() || wp!=wq) return {State::impossible,0,{}};
        const std::size_t maxint = static_cast<std::size_t>(std::numeric_limits<int>::max());
        if (wp>maxint || p.size()>maxint) throw std::length_error("row/column index limit");
        const int h=static_cast<int>(p.size()),w=static_cast<int>(wp);
        bool same=true;
        for (int i=0;i<h && same;++i) for (int j=0;j<w;++j)
            if (p[i][j]!=q[i][j]) { same=false; break; }
        if (same) return {State::optimal,0,Plan{0,identity(h),identity(w)}};
        const bool transposed=h>w;
        const int k=std::min(h,w), n=std::max(h,w);
        const auto expired=[&]{ return deadline && std::chrono::steady_clock::now()>=*deadline; };
        if (k>max_small_axis || !order_limit || expired()) return {State::unknown,0,{}};
        auto at = [&](const Grid& g,int i,int j)->Value {
            return transposed ? g[j][i] : g[i][j];
        };
        std::vector<std::vector<int>> groups;
        std::vector<int> labels;
        for (int i=0;i<k;++i) {
            int group=0;
            for (;group<static_cast<int>(groups.size());++group) {
                int j=0, rep=groups[group][0];
                while(j<n && at(p,i,j)==at(p,rep,j)) ++j;
                if(j==n) break;
            }
            if(group==static_cast<int>(groups.size())) groups.emplace_back();
            groups[group].push_back(i); labels.push_back(group);
        }
        const auto start=labels, id=identity(k);
        auto profile_order = [&](const Grid& g,const std::vector<int>& perm) {
            auto sorted=identity(n);
            std::sort(sorted.begin(),sorted.end(),[&](int x,int y) {
                for(int i:perm) {
                    const Value a=at(g,i,x), b=at(g,i,y);
                    if(a!=b) return a<b;
                }
                return x<y; // stable matching of equal profiles
            });
            return sorted;
        };
        const auto targets=profile_order(q,id);
        Result result{State::unknown,0,{}};
        do {
            if(result.examined==order_limit || expired()) return result;
            ++result.examined;
            std::vector<int> used(groups.size()), a(k), b(n);
            for(int i=0;i<k;++i) a[i]=groups[labels[i]][used[labels[i]]++];
            const auto sources=profile_order(p,a);
            bool ok=true;
            for(int j=0;j<n && ok;++j) {
                const int s=sources[j],t=targets[j];
                for(int i=0;i<k;++i) if(at(p,a[i],s)!=at(q,i,t)) { ok=false; break; }
                b[t]=s;
            }
            if(ok) {
                const auto count=inversion_count(a)+inversion_count(b);
                if(!result.best || count<result.best->count) {
                    if(transposed) a.swap(b);
                    result.best=Plan{count,std::move(a),std::move(b)};
                }
            }
            std::next_permutation(labels.begin(),labels.end()); // wraps to sorted labels
        } while(labels!=start);
        result.state=result.best?State::optimal:State::impossible;
        return result;
    }
};
} // namespace eez::daily
