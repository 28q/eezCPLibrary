#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalThresholdIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalThresholdIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Dynamic multiset of half-open intervals in [0,n), with no coordinate
// registration. Removal matches previously inserted endpoints.
class OnlineIntervalThresholdIndex {
public:
    using Index=std::uint64_t;
    using Count=std::uint64_t;
    struct Stats {
        Index covered=0;
        Count minimum=0,maximum=0;
        bool operator==(const Stats&) const=default;
    };
private:
    using Id=std::uint32_t;
    struct Node {
        Count own=0,min=0,max=0;
        Index covered=0;
        Id left=0,right=0;
    };
    Index n_;
    Count size_=0;
    Id root_=0;
    std::map<std::pair<Index,Index>,Count> active_;
    std::deque<Node> pool_{Node{}};
    std::vector<Id> free_;

    void check(Index l,Index r) const {
        if (l>r || r>n_) throw std::out_of_range("interval threshold range");
    }
    Id take() {
        if (!free_.empty()) {
            auto p=free_.back();
            free_.pop_back();
            pool_[p]=Node{};
            return p;
        }
        if (pool_.size()==std::numeric_limits<Id>::max()) throw std::length_error("interval threshold arena");
        const auto p=static_cast<Id>(pool_.size());
        pool_.emplace_back();
        return p;
    }
    Id update(Id p,Index a,Index b,Index l,Index r,Count amount,bool add) {
        if (!p) p=take();
        auto& node=pool_[p];
        if (l<=a && b<=r) {
            if (add) node.own+=amount; else node.own-=amount;
        } else {
            const auto m=a+(b-a)/2;
            if (l<m) node.left=update(node.left,a,m,l,r,amount,add);
            if (m<r) node.right=update(node.right,m,b,l,r,amount,add);
        }
        if (!node.own && !node.left && !node.right) { free_.push_back(p); return 0; }
        const auto& x=pool_[node.left];
        const auto& y=pool_[node.right];
        node.min=node.own+std::min(x.min,y.min);
        node.max=node.own+std::max(x.max,y.max);
        node.covered=node.own?b-a:x.covered+y.covered;
        return p;
    }
    Stats query(Id p,Index a,Index b,Index l,Index r,Count inherited) const {
        const auto& n=pool_[p];
        if (l<=a && b<=r) return {inherited?b-a:n.covered,inherited+n.min,inherited+n.max};
        if (n.min==n.max) {
            const auto v=inherited+n.min;
            return {v?std::min(b,r)-std::max(a,l):0,v,v};
        }
        const auto m=a+(b-a)/2;
        inherited+=n.own;
        if (r<=m) return query(n.left,a,m,l,r,inherited);
        if (m<=l) return query(n.right,m,b,l,r,inherited);
        const auto x=query(n.left,a,m,l,m,inherited),y=query(n.right,m,b,m,r,inherited);
        return {x.covered+y.covered,std::min(x.minimum,y.minimum),std::max(x.maximum,y.maximum)};
    }
    std::optional<Index> first(Id p,Index a,Index b,Index l,Index r,Count inherited,Count threshold,bool high) const {
        if (r<=a || b<=l) return std::nullopt;
        const auto& n=pool_[p];
        if (high?inherited+n.max<threshold:inherited+n.min>=threshold) return std::nullopt;
        if (n.min==n.max) return std::max(a,l);
        const auto m=a+(b-a)/2;
        inherited+=n.own;
        if (auto x=first(n.left,a,m,l,r,inherited,threshold,high)) return x;
        return first(n.right,m,b,l,r,inherited,threshold,high);
    }
public:
    explicit OnlineIntervalThresholdIndex(Index n):n_(n) {}
    Index domain_size() const { return n_; }
    Count size() const { return size_; }
    std::size_t live_nodes() const { return pool_.size()-1-free_.size(); }
    std::size_t allocated_nodes() const { return pool_.size()-1; }

    void insert(Index l,Index r,Count amount=1) {
        check(l,r);
        if (l==r || !amount) return;
        if (amount>std::numeric_limits<Count>::max()-size_) throw std::overflow_error("interval multiplicity");
        root_=update(root_,0,n_,l,r,amount,true);
        active_[{l,r}]+=amount;
        size_+=amount;
    }
    bool erase(Index l,Index r,Count amount=1) {
        check(l,r);
        if (!amount) return true;
        auto it=active_.find({l,r});
        if (it==active_.end() || it->second<amount) return false;
        root_=update(root_,0,n_,l,r,amount,false);
        if (!(it->second-=amount)) active_.erase(it);
        size_-=amount;
        return true;
    }
    Count multiplicity(Index l,Index r) const {
        check(l,r);
        const auto it=active_.find({l,r});
        return it==active_.end()?0:it->second;
    }
    Stats all() const {
        const auto& n=pool_[root_];
        return {n.covered,n.min,n.max};
    }
    Stats query(Index l,Index r) const {
        check(l,r);
        return l==r?Stats{}:query(root_,0,n_,l,r,0);
    }
    Count coverage(Index x) const {
        if (x>=n_) throw std::out_of_range("interval threshold point");
        return query(root_,0,n_,x,x+1,0).maximum;
    }
    std::optional<Index> first_at_least(Index l,Index r,Count x) const {
        check(l,r);
        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,true);
    }
    std::optional<Index> first_below(Index l,Index r,Count x) const {
        check(l,r);
        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,false);
    }
    std::optional<Index> kth_covered(Index k) const {
        auto p=root_;
        if (k>=pool_[p].covered) return std::nullopt;
        Index a=0,b=n_;
        for (;;) {
            const auto& node=pool_[p];
            if (node.own) return a+k;
            const auto m=a+(b-a)/2,left=pool_[node.left].covered;
            if (k<left) { b=m; p=node.left; }
            else { a=m; k-=left; p=node.right; }
        }
    }
};

} // namespace eez::daily
