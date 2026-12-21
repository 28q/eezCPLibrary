#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DeletableIndexSet.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DeletableIndexSet.hpp.html
#include <cstddef>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class DeletableIndexSet {
    using S=std::size_t;
    std::vector<S> parent_,weight_,first_,last_;
    std::vector<bool> dead_;
    S alive_;
    S root(S i) {
        S p=i;while(parent_[p]!=p)p=parent_[p];
        while(i!=p){S next=parent_[i];parent_[i]=p;i=next;}
        return p;
    }
    void join(S a,S b){
        a=root(a);b=root(b);if(a==b)return;
        if(weight_[a]<weight_[b]){S c=a;a=b;b=c;}
        parent_[b]=a;weight_[a]+=weight_[b];
        if(first_[b]<first_[a])first_[a]=first_[b];
        if(last_[a]<last_[b])last_[a]=last_[b];
    }

public:
    explicit DeletableIndexSet(S n):parent_(n),weight_(n,1),first_(n),last_(n),dead_(n),alive_(n){
        std::iota(parent_.begin(),parent_.end(),S(0));first_=last_=parent_;
    }
    S size() const{return dead_.size();}
    S remaining() const{return alive_;}
    bool contains(S i) const{return i<size()&&!dead_[i];}
    bool erase(S i){
        if(i>=size())throw std::out_of_range("DeletableIndexSet point");
        if(dead_[i])return false;
        dead_[i]=true;--alive_;
        if(i&&dead_[i-1])join(i,i-1);
        if(i+1<size()&&dead_[i+1])join(i,i+1);
        return true;
    }
    // Least live index >= i, or size().
    S next(S i) {
        if(i>size())throw std::out_of_range("DeletableIndexSet boundary");
        return i<size()&&dead_[i] ? last_[root(i)]+1 : i;
    }
    // Greatest live index < r, or nullopt.
    std::optional<S> previous(S r){
        if(r>size())throw std::out_of_range("DeletableIndexSet boundary");
        if(!r)return std::nullopt;
        --r;
        if(dead_[r]){
            r=first_[root(r)];
            if(!r)return std::nullopt;
            --r;
        }
        return r;
    }
    template<class Visit>
    S erase_each(S l,S r,Visit visit){
        if(l>r||r>size())throw std::out_of_range("DeletableIndexSet range");
        S count=0;
        for(S i=next(l);i<r;i=next(i)){erase(i);visit(i);++count;}
        return count;
    }
    S erase_range(S l,S r){return erase_each(l,r,[](S){});}
};

} // namespace eez::daily
