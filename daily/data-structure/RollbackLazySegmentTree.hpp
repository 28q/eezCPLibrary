#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLazySegmentTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLazySegmentTree.hpp.html
#include "SegmentTree.hpp"
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T,class Action,class Op,class Map,class Compose>
class RollbackLazySegmentTree {
    using S=std::size_t;
    using Tag=std::optional<Action>;
    struct Node {T value;Tag pending;};
    struct Change {S p;Node old;};
    S n_,base_;
    T id_;
    [[no_unique_address]] Op op_;
    [[no_unique_address]] Map map_;
    [[no_unique_address]] Compose compose_;
    std::vector<Node> tree_;
    std::vector<Change> log_;

    void check(S l,S r) const {if(l>r||r>n_)throw std::out_of_range("RollbackLazySegmentTree range");}
    Tag join(const Tag& newer,const Tag& older) const {
        return newer&&older ? Tag(compose_(*newer,*older)) : (newer?newer:older);
    }
    void save(S p){log_.push_back({p,tree_[p]});}
    void cover(S p,S len,const Action& f) {
        auto& a=tree_[p];save(p);
        a.value=map_(f,a.value,len);
        if(len>1)a.pending=join(Tag(f),a.pending);
    }
    void push(S p,S left,S right) {
        if(!tree_[p].pending)return;
        const auto f=*tree_[p].pending;
        cover(p*2,left,f);cover(p*2+1,right,f);
        save(p);tree_[p].pending.reset();
    }
    void pull(S p){save(p);tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);}
    void edit(S p,S l,S r,S a,S b,const Action& f){
        if(r<=a||b<=l)return;
        if(a<=l&&r<=b){cover(p,r-l,f);return;}
        S m=l+(r-l)/2;push(p,m-l,r-m);
        edit(p*2,l,m,a,b,f);edit(p*2+1,m,r,a,b,f);pull(p);
    }
    void assign(S p,S l,S r,S i,const T& value){
        if(r-l==1){save(p);tree_[p].value=value;return;}
        S m=l+(r-l)/2;push(p,m-l,r-m);
        if(i<m)assign(p*2,l,m,i,value);
        else assign(p*2+1,m,r,i,value);
        pull(p);
    }
    T read(S p,S l,S r,S a,S b,const Tag& carry) const {
        if(r<=a||b<=l)return id_;
        const auto& x=tree_[p];
        if(a<=l&&r<=b)return carry?map_(*carry,x.value,r-l):x.value;
        auto tag=join(carry,x.pending);
        S m=l+(r-l)/2;
        return op_(read(p*2,l,m,a,b,tag),read(p*2+1,m,r,a,b,tag));
    }

public:
    using Snapshot=S;
    RollbackLazySegmentTree(const std::vector<T>& a,T id,Op op,Map map,Compose compose)
        :n_(a.size()),base_(segment_tree_detail::leaves(n_)),id_(std::move(id)),
         op_(std::move(op)),map_(std::move(map)),compose_(std::move(compose)),tree_(2*base_,Node{id_,std::nullopt}){
        for(S i=0;i<n_;++i)tree_[base_+i].value=a[i];
        for(S p=base_;--p;)tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);
    }
    S size() const{return n_;}
    Snapshot snapshot() const{return log_.size();}
    void rollback(Snapshot s){
        if(s>log_.size())throw std::out_of_range("RollbackLazySegmentTree snapshot");
        while(log_.size()>s){
            auto& u=log_.back();tree_[u.p]=std::move(u.old);log_.pop_back();
        }
    }
    void discard_history(){std::vector<Change>().swap(log_);}
    void apply(S l,S r,const Action& f){check(l,r);if(l<r)edit(1,0,base_,l,r,f);}
    void set(S i,const T& value){
        if(i>=n_)throw std::out_of_range("RollbackLazySegmentTree point");
        assign(1,0,base_,i,value);
    }
    T fold(S l,S r) const {check(l,r);return l==r?id_:read(1,0,base_,l,r,std::nullopt);}
    T all_fold() const {return tree_[1].value;}
};

} // namespace eez::daily
