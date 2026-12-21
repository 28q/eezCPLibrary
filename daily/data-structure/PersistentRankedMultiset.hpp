#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRankedMultiset.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRankedMultiset.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key,class Less=std::less<Key>>
class PersistentRankedMultiset {
    using S=std::size_t;
    using I=std::uint32_t;
    using U=std::uint64_t;
    struct Node{U count=0;I left=0,right=0;};
    std::vector<Key> keys_;
    std::vector<Node> nodes_{Node{}};
    std::vector<I> roots_{0};
    [[no_unique_address]] Less less_;

    S rank(const Key& key)const{return static_cast<S>(std::lower_bound(keys_.begin(),keys_.end(),key,less_)-keys_.begin());}
    bool registered(S i,const Key& key)const{return i<keys_.size()&&!less_(key,keys_[i]);}
    I save(Node a){
        if(nodes_.size()>std::numeric_limits<I>::max())throw std::length_error("PersistentRankedMultiset nodes");
        nodes_.push_back(a);return static_cast<I>(nodes_.size()-1);
    }
    I update(I p,S l,S r,S i,U amount,bool less){
        Node a=nodes_[p];a.count=less?a.count-amount:a.count+amount;
        if(!a.count)return 0;
        if(r-l>1){
            S m=l+(r-l)/2;
            if(i<m)a.left=update(a.left,l,m,i,amount,less);
            else a.right=update(a.right,m,r,i,amount,less);
        }
        return save(a);
    }
    U before(I p,S l,S r,S end)const{
        if(!p||end<=l)return 0;
        if(r<=end)return nodes_[p].count;
        S m=l+(r-l)/2;
        return before(nodes_[p].left,l,m,end)+before(nodes_[p].right,m,r,end);
    }
    U point(I p,S i)const{
        for(S l=0,r=keys_.size();p&&r-l>1;){
            S m=l+(r-l)/2;
            if(i<m){p=nodes_[p].left;r=m;}else{p=nodes_[p].right;l=m;}
        }
        return nodes_[p].count;
    }

public:
    using Version=S;
    explicit PersistentRankedMultiset(std::vector<Key> keys,Less less={})
        :keys_(std::move(keys)),less_(std::move(less)){
        std::sort(keys_.begin(),keys_.end(),less_);
        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key&a,const Key&b){
            return !less_(a,b)&&!less_(b,a);
        }),keys_.end());
    }
    S versions()const{return roots_.size();}
    U size(Version v)const{return nodes_[roots_.at(v)].count;}
    Version insert(Version v,const Key&key,U amount=1){
        I p=roots_.at(v);
        auto i=rank(key);
        if(!registered(i,key))throw std::invalid_argument("PersistentRankedMultiset key");
        if(amount>std::numeric_limits<U>::max()-nodes_[p].count)
            throw std::overflow_error("PersistentRankedMultiset multiplicities");
        if(amount)p=update(p,0,keys_.size(),i,amount,false);
        roots_.push_back(p);return roots_.size()-1;
    }
    std::optional<Version> erase(Version v,const Key&key,U amount=1){
        I p=roots_.at(v);
        auto i=rank(key);
        if(!registered(i,key)||point(p,i)<amount)return std::nullopt;
        if(amount)p=update(p,0,keys_.size(),i,amount,true);
        roots_.push_back(p);return roots_.size()-1;
    }
    U order_of_key(Version v,const Key&key)const{return before(roots_.at(v),0,keys_.size(),rank(key));}
    U count(Version v,const Key&key)const{
        I p=roots_.at(v);auto i=rank(key);
        return registered(i,key)?point(p,i):0;
    }
    std::optional<Key> kth(Version v,U k)const{
        I p=roots_.at(v);
        if(k>=nodes_[p].count)return std::nullopt;
        S l=0,r=keys_.size();
        while(r-l>1){
            S m=l+(r-l)/2;auto x=nodes_[p].left;U c=nodes_[x].count;
            if(k<c){p=x;r=m;}else{k-=c;p=nodes_[p].right;l=m;}
        }
        return keys_[l];
    }
};

} // namespace eez::daily
