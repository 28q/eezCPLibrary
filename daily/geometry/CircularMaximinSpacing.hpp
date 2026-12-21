#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircularMaximinSpacing.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CircularMaximinSpacing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class CircularMaximinSpacing {
public:
    using U=std::uint64_t;
    struct Result { U gap; std::vector<std::size_t> indices; };
private:
    using Z=std::size_t;
    U circumference_;
    std::vector<std::pair<U,Z>> order_;

    // i<j<=i+n, i,j in the doubled index space, without doubling coordinates.
    U distance(Z i,Z j) const {
        const auto n=order_.size();
        const auto a=order_[i%n].first,b=order_[j%n].first;
        return i/n==j/n?b-a:(circumference_-a)+b;
    }
    std::vector<Z> successors(U gap) const {
        const auto n=order_.size(),m=2*n;
        std::vector<Z> next(m,m);
        for (Z i=0,j=0;i<m;++i) {
            j=std::max(j,i+1);
            while (j<m && j-i<n && distance(i,j)<gap) ++j;
            next[i]=j;
        }
        return next;
    }
    std::optional<Z> feasible(const std::vector<Z>& next,Z k,U gap) const {
        const auto n=order_.size(),m=next.size();
        std::vector<Z> first(m+1,m),sibling(m,m);
        for (Z i=0;i<m;++i) {
            sibling[i]=first[next[i]];
            first[next[i]]=i;
        }
        std::vector<Z> path{m};
        for (auto v=first[m];v!=m;) {
            path.push_back(v);
            if (v<n && path.size()>k) {
                const auto last=path[path.size()-k];
                if (last<v+n && circumference_-distance(v,last)>=gap) return v;
            }
            if (first[v]!=m) { v=first[v]; continue; }
            v=m;
            while (path.size()>1) {
                const auto u=path.back();
                path.pop_back();
                if (sibling[u]!=m) { v=sibling[u]; break; }
            }
        }
        return std::nullopt;
    }
public:
    CircularMaximinSpacing(U circumference,std::span<const U> positions)
        : circumference_(circumference) {
        if (!circumference) throw std::invalid_argument("zero circumference");
        if (positions.size()>(std::numeric_limits<Z>::max()-1)/2)
            throw std::length_error("too many circular positions");
        order_.reserve(positions.size());
        for (Z i=0;i<positions.size();++i) {
            if (positions[i]>=circumference) throw std::out_of_range("circular position outside track");
            order_.emplace_back(positions[i],i);
        }
        std::sort(order_.begin(),order_.end());
    }

    std::optional<Result> solve(Z k) const {
        if (!k) throw std::invalid_argument("choose at least one circular position");
        if (k>order_.size()) return std::nullopt;
        if (k==1) return Result{circumference_,{order_.front().second}};
        U l=0,r=circumference_/k;
        while (l<r) {
            const auto d=r-l,mid=l+d/2+d%2;
            if (feasible(successors(mid),k,mid)) l=mid;
            else r=mid-1;
        }
        const auto next=successors(l);
        auto v=*feasible(next,k,l);
        Result out{l,{}};
        out.indices.reserve(k);
        for (Z i=0;i<k;++i) {
            out.indices.push_back(order_[v%order_.size()].second);
            if (i+1<k) v=next[v];
        }
        return out;
    }
};

} // namespace eez::daily
