#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BoundedOutdegreeOrientation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BoundedOutdegreeOrientation.hpp.html
#include "MaxFlow.hpp"
#include "OutdegreeParityOrientation.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct OutdegreeBoundResult {
    bool feasible;
    std::vector<bool> reversed;
    std::vector<int> obstruction;
};
struct MinimaxOutdegreeResult {
    int maximum_outdegree;
    std::vector<bool> reversed;
    std::vector<int> obstruction_below;
};

class BoundedOutdegreeOrientation {
    using Id=std::size_t;
    int n_;
    std::vector<std::pair<int,int>> edges_;
    std::vector<EdgeOrientation> fixed_;
    std::vector<int> initial_;
    std::vector<bool> initial_reversed_;

public:
    BoundedOutdegreeOrientation(int n,std::span<const std::pair<int,int>> edges,
                                std::span<const EdgeOrientation> fixed={}):n_(n) {
        if(n<0 || (!fixed.empty() && fixed.size()!=edges.size()))
            throw std::invalid_argument("invalid bounded orientation size");
        if(n>std::numeric_limits<int>::max()-2 || edges.size()>Id(std::numeric_limits<int>::max()))
            throw std::length_error("bounded orientation size");
        edges_.assign(edges.begin(),edges.end());
        fixed_.assign(edges.size(),EdgeOrientation::Free);
        if(!fixed.empty()) std::copy(fixed.begin(),fixed.end(),fixed_.begin());
        initial_.resize(n);initial_reversed_.resize(edges.size());
        for(Id i=0;i<edges.size();++i) {
            const auto [u,v]=edges_[i];
            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("bounded orientation endpoint");
            const auto f=fixed_[i];
            if(f!=EdgeOrientation::Free && f!=EdgeOrientation::Forward && f!=EdgeOrientation::Backward)
                throw std::invalid_argument("invalid bounded orientation flag");
            const bool reverse=f==EdgeOrientation::Backward;
            initial_reversed_[i]=reverse;
            ++initial_[reverse?v:u];
        }
    }

    OutdegreeBoundResult orient(std::span<const int> upper) const {
        if(upper.size()!=initial_.size()) throw std::invalid_argument("wrong outdegree bound count");
        for(int x:upper) if(x<0) throw std::invalid_argument("negative outdegree bound");
        const int s=n_,t=s+1;
        MaxFlow flow(t+1);
        long long need=0;
        for(int u=0;u<n_;++u) {
            const int surplus=initial_[u]-upper[u];
            if(surplus>0) {flow.add_edge(s,u,surplus);need+=surplus;}
            else if(surplus<0) flow.add_edge(u,t,-surplus);
        }
        if(!need) return {true,initial_reversed_,{}};
        std::vector<Id> slot(edges_.size(),std::numeric_limits<Id>::max());
        for(Id i=0;i<edges_.size();++i) if(fixed_[i]==EdgeOrientation::Free) {
            const auto [u,v]=edges_[i];
            if(u!=v) slot[i]=flow.add_edge(u,v,1);
        }
        if(flow.flow(s,t,need)!=need) {
            // The min-cut side forces more outgoing edges than its vertex capacity sum.
            const auto inside=flow.min_cut(s);
            std::vector<int> obstruction;
            for(int u=0;u<n_;++u) if(inside[u]) obstruction.push_back(u);
            return {false,{},std::move(obstruction)};
        }
        auto orientation=initial_reversed_;
        for(Id i=0;i<edges_.size();++i)
            if(slot[i]!=std::numeric_limits<Id>::max() && flow.edge(slot[i]).flow) orientation[i]=true;
        return {true,std::move(orientation),{}};
    }

    MinimaxOutdegreeResult minimize_maximum() const {
        if(!n_) return {0,{},{}};
        int low=0,high=*std::max_element(initial_.begin(),initial_.end());
        std::vector<int> caps(n_);
        while(low<high) {
            const int mid=low+(high-low)/2;
            std::fill(caps.begin(),caps.end(),mid);
            if(orient(caps).feasible) high=mid;
            else low=mid+1;
        }
        std::fill(caps.begin(),caps.end(),low);
        auto result=orient(caps);
        std::vector<int> cert;
        if(low>0) {
            std::fill(caps.begin(),caps.end(),low-1);
            cert=orient(caps).obstruction;
        }
        return {low,std::move(result.reversed),std::move(cert)};
    }
};

}  // namespace eez::daily
