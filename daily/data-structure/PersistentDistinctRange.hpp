#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentDistinctRange.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class PersistentDistinctRange {
    using S=std::size_t;
    using I=std::uint32_t;
    struct Node { I left=0,right=0,total=0; };
    std::vector<Node> nodes_{Node{}};
    std::vector<I> roots_{0};
    S n_;

    I write(I p,S l,S r,S i,bool add) {
        Node a=nodes_[p];
        if(r-l==1)a.total=add;
        else {
            S m=l+(r-l)/2;
            if(i<m)a.left=write(a.left,l,m,i,add);
            else a.right=write(a.right,m,r,i,add);
            a.total=nodes_[a.left].total+nodes_[a.right].total;
        }
        if(!a.total)return 0;
        if(nodes_.size()>std::numeric_limits<I>::max())throw std::length_error("PersistentDistinctRange node index");
        nodes_.push_back(a);return static_cast<I>(nodes_.size()-1);
    }
    I suffix(I p,S l,S r,S cut) const {
        if(!p||r<=cut)return 0;
        if(cut<=l)return nodes_[p].total;
        S m=l+(r-l)/2;
        return suffix(nodes_[p].left,l,m,cut)+suffix(nodes_[p].right,m,r,cut);
    }

public:
    template<class Seq,class Less=std::less<>>
    explicit PersistentDistinctRange(const Seq& a,Less less={}):n_(a.size()) {
        if(n_>=std::numeric_limits<I>::max())throw std::length_error("PersistentDistinctRange size");
        std::vector<S> order(n_),old(n_,n_);
        std::iota(order.begin(),order.end(),S(0));
        std::sort(order.begin(),order.end(),[&](S i,S j){
            if(less(a[i],a[j]))return true;
            if(less(a[j],a[i]))return false;
            return i<j;
        });
        for(S k=1;k<n_;++k){
            S i=order[k-1],j=order[k];
            if(!less(a[i],a[j]))old[j]=i;
        }
        roots_.reserve(n_+1);
        for(S i=0;i<n_;++i){
            I p=roots_.back();
            if(old[i]!=n_)p=write(p,0,n_,old[i],false);
            roots_.push_back(write(p,0,n_,i,true));
        }
    }
    S size() const { return n_; }
    S count(S l,S r) const {
        if(l>r||r>n_)throw std::out_of_range("PersistentDistinctRange range");
        return l==r ? 0 : suffix(roots_[r],0,n_,l);
    }
};

} // namespace eez::daily
