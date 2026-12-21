#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeRadiusCount.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeRadiusCount.hpp.html
#include "CentroidDecomposition.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicTreeRadiusCount {
    using Id=std::size_t;
    CentroidDecomposition tree_;
    std::vector<bool> active_;
    std::vector<FenwickTree<int>> all_,branch_;

    void check(int v) const {
        if(v<0 || static_cast<Id>(v)>=active_.size()) throw std::out_of_range("tree radius vertex");
    }
    static int prefix(const FenwickTree<int>& tree,int radius) {
        return tree.prefix_sum(std::min(tree.size(),static_cast<Id>(radius)+1));
    }
    int count_checked(int v,int radius) const {
        if(radius<0) return 0;
        int answer=0;
        for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c]) {
            const int need=radius-tree_.dist[v][tree_.level[c]];
            if(need>=0)
                answer+=prefix(all_[c],need)-(child<0?0:prefix(branch_[child],need));
        }
        return answer;
    }

public:
    DynamicTreeRadiusCount(int n,std::span<const std::pair<int,int>> edges)
        :tree_(n,edges,true),active_(n) {
        std::vector<int> max_all(n),max_branch(n,-1);
        for(int v=0;v<n;++v) for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c]) {
            const int d=tree_.dist[v][tree_.level[c]];
            max_all[c]=std::max(max_all[c],d);
            if(child>=0) max_branch[child]=std::max(max_branch[child],d);
        }
        all_.reserve(n);branch_.reserve(n);
        for(int c=0;c<n;++c) {
            all_.emplace_back(static_cast<Id>(max_all[c])+1);
            branch_.emplace_back(static_cast<Id>(max_branch[c]+1));
        }
    }

    bool active(int v) const {check(v);return active_[v];}
    bool set_active(int v,bool on=true) {
        check(v);
        if(active_[v]==on) return false;
        active_[v]=on;
        const int delta=on?1:-1;
        for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c]) {
            const int d=tree_.dist[v][tree_.level[c]];
            all_[c].add(d,delta);
            // This branch's histogram is measured from its parent centroid c.
            if(child>=0) branch_[child].add(d,delta);
        }
        return true;
    }

    int count_within(int v,int radius) const {check(v);return count_checked(v,radius);}
    int count_between(int v,int low,int high) const {
        check(v);
        if(low>high) return 0;
        return count_checked(v,high)-(low<=0?0:count_checked(v,low-1));
    }

    std::optional<int> kth_distance(int v,Id k) const {
        check(v);
        int lo=0,hi=static_cast<int>(active_.size())-1;
        if(k>=static_cast<Id>(count_checked(v,hi))) return std::nullopt;
        while(lo<hi) {
            const int mid=lo+(hi-lo)/2;
            if(k<static_cast<Id>(count_checked(v,mid))) hi=mid;
            else lo=mid+1;
        }
        return lo;
    }
};

}  // namespace eez::daily
