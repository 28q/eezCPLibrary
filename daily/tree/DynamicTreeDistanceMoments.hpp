#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeDistanceMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeDistanceMoments.hpp.html
#include "CentroidDecomposition.hpp"
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class T>
struct TreeDistanceMomentQuery { T weight=T(0),distance=T(0),squared_distance=T(0); };

template<class T>
class DynamicTreeDistanceMoments {
    using Moment=TreeDistanceMomentQuery<T>;
    CentroidDecomposition decomposition_;
    std::vector<T> weight_;
    std::vector<Moment> all_,branch_;

    void check(int v) const {
        if(v<0 || static_cast<std::size_t>(v)>=weight_.size())
            throw std::out_of_range("dynamic tree distance moment vertex");
    }
    static void accumulate(Moment& a,const Moment& x) {
        a.weight=a.weight+x.weight;
        a.distance=a.distance+x.distance;
        a.squared_distance=a.squared_distance+x.squared_distance;
    }
    void apply(int v,const T& delta) {
        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c]) {
            const T d(decomposition_.dist[v][decomposition_.level[c]]);
            const T first=delta*d;
            const Moment x{delta,first,first*d};
            accumulate(all_[c],x);
            // Store this branch's moments measured from its parent's centroid.
            if(child>=0) accumulate(branch_[child],x);
        }
    }

public:
    DynamicTreeDistanceMoments(int n,std::span<const std::pair<int,int>> edges,
                               std::span<const T> initial={})
        :decomposition_(n,edges,true),weight_(n,T(0)),all_(n),branch_(n) {
        if(!initial.empty() && initial.size()!=weight_.size())
            throw std::invalid_argument("dynamic tree distance moment initial size");
        if(!initial.empty()) for(int v=0;v<n;++v) {weight_[v]=initial[v];apply(v,initial[v]);}
    }

    T weight(int v) const {check(v);return weight_[v];}
    void add_weight(int v,T delta) {
        check(v);weight_[v]=weight_[v]+delta;apply(v,delta);
    }
    void set_weight(int v,T next) {
        check(v);add_weight(v,next-weight_[v]);
    }

    Moment query(int v) const {
        check(v);
        Moment answer;
        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c]) {
            const T d(decomposition_.dist[v][decomposition_.level[c]]);
            auto [w,first,second]=all_[c];
            if(child>=0) {
                w=w-branch_[child].weight;
                first=first-branch_[child].distance;
                second=second-branch_[child].squared_distance;
            }
            // Remaining vertices are separated by c, so their distance is d + d(c,u).
            answer.weight=answer.weight+w;
            answer.distance=answer.distance+first+d*w;
            answer.squared_distance=answer.squared_distance+second+T(2)*d*first+d*d*w;
        }
        return answer;
    }
};
}  // namespace eez::daily
