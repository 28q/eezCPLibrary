#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticIntervalStabbingIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticIntervalStabbingIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Persistent sweep of active intervals, ordered by priority, then input id.
template<class Coord,class Priority,class PosLess=std::less<Coord>,class PriLess=std::less<Priority>>
class StaticIntervalStabbingIndex {
public:
    struct Interval { Coord l,r; Priority priority; };
private:
    using Id=std::uint32_t;
    struct Node { Id left=0,right=0,count=0; };
    [[no_unique_address]] PosLess pos_less_;
    [[no_unique_address]] PriLess pri_less_;
    std::vector<Interval> input_;
    std::vector<Id> order_,rank_;
    std::vector<Coord> times_;
    std::vector<Id> versions_;
    std::vector<Node> nodes_{Node{}};
    Id save(Node n) {
        if (nodes_.size()==std::numeric_limits<Id>::max()) throw std::length_error("stabbing tree nodes");
        const auto id=static_cast<Id>(nodes_.size());
        nodes_.push_back(n);
        return id;
    }
    Id put(Id p,Id l,Id r,Id k,bool on) {
        if (r-l==1) return on?save({0,0,1}):0;
        auto n=nodes_[p];
        const auto m=l+(r-l)/2;
        if (k<m) n.left=put(n.left,l,m,k,on);
        else n.right=put(n.right,m,r,k,on);
        n.count=nodes_[n.left].count+nodes_[n.right].count;
        return n.count?save(n):0;
    }
    Id at(const Coord& x) const {
        const auto it=std::upper_bound(times_.begin(),times_.end(),x,pos_less_);
        if (it==times_.begin()) return 0;
        return versions_[it-times_.begin()-1];
    }
    Id prefix(Id p,Id l,Id r,Id k) const {
        if (!p || k<=l) return 0;
        if (r<=k) return nodes_[p].count;
        const auto m=l+(r-l)/2;
        return prefix(nodes_[p].left,l,m,k)+prefix(nodes_[p].right,m,r,k);
    }
public:
    explicit StaticIntervalStabbingIndex(std::vector<Interval> intervals,
                                         PosLess pl=PosLess{},PriLess pr=PriLess{})
        :pos_less_(std::move(pl)),pri_less_(std::move(pr)),input_(std::move(intervals)) {
        if (!std::in_range<Id>(input_.size())) throw std::length_error("stabbing interval count");
        struct Event { Id interval; bool on; };
        auto time=[&](Event e) -> const Coord& { return e.on?input_[e.interval].l:input_[e.interval].r; };
        std::vector<Event> events;
        for (std::size_t i=0;i<input_.size();++i) {
            const auto& [l,r,priority]=input_[i];
            if (pos_less_(r,l)) throw std::invalid_argument("stabbing interval endpoints");
            if (!pos_less_(l,r)) continue;
            events.push_back({static_cast<Id>(i),true});
            events.push_back({static_cast<Id>(i),false});
            order_.push_back(static_cast<Id>(i));
        }
        std::sort(order_.begin(),order_.end(),[&](Id i,Id j) {
            const auto& a=input_[i].priority;
            const auto& b=input_[j].priority;
            if (pri_less_(a,b)) return true;
            if (pri_less_(b,a)) return false;
            return i<j;
        });
        rank_.assign(input_.size(),std::numeric_limits<Id>::max());
        for (std::size_t i=0;i<order_.size();++i) rank_[order_[i]]=static_cast<Id>(i);
        std::sort(events.begin(),events.end(),[&](Event a,Event b) { return pos_less_(time(a),time(b)); });
        const auto n=static_cast<Id>(order_.size());
        Id root=0;
        for (std::size_t i=0;i<events.size();) {
            const auto& x=time(events[i]);
            do {
                const auto [id,on]=events[i++];
                root=put(root,0,n,rank_[id],on);
            } while (i<events.size() && !pos_less_(x,time(events[i])));
            times_.push_back(x);
            versions_.push_back(root);
        }
    }
    std::size_t size() const { return input_.size(); }
    const Interval& interval(std::size_t id) const & { return input_.at(id); }
    const Interval& interval(std::size_t) const &&=delete;
    std::uint32_t count(const Coord& x) const { return nodes_[at(x)].count; }
    std::uint32_t count_better(const Coord& x,const Priority& value) const {
        const auto p=std::lower_bound(order_.begin(),order_.end(),value,[&](Id a,const auto& b) {
            return pri_less_(input_[a].priority,b);
        });
        return prefix(at(x),0,static_cast<Id>(order_.size()),static_cast<Id>(p-order_.begin()));
    }
    std::optional<std::size_t> kth(const Coord& x,std::uint32_t k) const {
        auto p=at(x);
        if (k>=nodes_[p].count) return std::nullopt;
        Id l=0,r=static_cast<Id>(order_.size());
        while (r-l>1) {
            const auto& q=nodes_[p];
            const auto m=l+(r-l)/2;
            const auto a=nodes_[q.left].count;
            if (k<a) { p=q.left; r=m; }
            else { k-=a; p=q.right; l=m; }
        }
        return order_[l];
    }
    std::optional<std::uint32_t> active_rank(const Coord& x,std::size_t id) const {
        const auto k=rank_.at(id);
        if (k==std::numeric_limits<Id>::max()) return std::nullopt;
        const auto p=at(x),n=static_cast<Id>(order_.size());
        const auto a=prefix(p,0,n,k);
        if (prefix(p,0,n,k+1)==a) return std::nullopt;
        return a;
    }
};

} // namespace eez::daily
