#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicDistinctCount.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicDistinctCount.hpp.html
#include "RegisteredFenwick2D.hpp"
#include <cstddef>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace eez::daily {

// Replace array cells and count different values in half-open ranges.
template<class T>
class OfflineDynamicDistinctCount {
    using Index=long long;
    struct Set { Index i; T value; };
    struct Query { Index l,r; };
    struct Change { Index i,prev; int delta; };
    using Point=std::pair<Index,Index>;
    std::vector<T> initial_;
    std::vector<std::variant<Set,Query>> events_;
    Index n_;
    std::size_t queries_=0;
    void check(Index l,Index r) const {
        if (l<0 || l>r || r>n_) throw std::out_of_range("OfflineDynamicDistinctCount range");
    }
public:
    explicit OfflineDynamicDistinctCount(std::vector<T> values):initial_(std::move(values)),n_(0) {
        if (!std::in_range<Index>(initial_.size())) throw std::length_error("array length");
        n_=static_cast<Index>(initial_.size());
    }
    void set(Index i,const T& value) {
        if (i<0 || i>=n_) throw std::out_of_range("OfflineDynamicDistinctCount index");
        events_.emplace_back(Set{i,value});
    }
    std::size_t query(Index l,Index r) {
        check(l,r);
        events_.emplace_back(Query{l,r});
        return queries_++;
    }
    std::vector<Index> solve() const {
        if (!queries_) return {};
        std::vector<Point> points;
        std::vector<std::variant<Change,Query>> timeline;
        auto change=[&](Index i,Index prev,int d) {
            if (d>0) points.emplace_back(i,prev);
            timeline.emplace_back(Change{i,prev,d});
        };
        {
            std::map<T,std::set<Index>> positions;
            std::vector<typename decltype(positions)::iterator> group;
            group.reserve(initial_.size());
            for (Index i=0;i<n_;++i) {
                auto g=positions.try_emplace(initial_[i]).first;
                auto& p=g->second;
                change(i,p.empty()?-1:*p.rbegin(),1);
                p.emplace_hint(p.end(),i);
                group.push_back(g);
            }
            for (const auto& e:events_) {
                if (const auto* q=std::get_if<Query>(&e)) { timeline.emplace_back(*q); continue; }
                const auto& [i,value]=std::get<Set>(e);
                auto from=group[i];
                auto to=positions.try_emplace(value).first;
                if (from==to) continue;
                auto& old=from->second;
                auto it=old.find(i),next=std::next(it);
                Index prev=it==old.begin()?-1:*std::prev(it);
                change(i,prev,-1);
                if (next!=old.end()) { change(*next,i,-1); change(*next,prev,1); }
                old.erase(it);
                if (old.empty()) positions.erase(from);
                auto& dst=to->second;
                next=dst.lower_bound(i);
                prev=next==dst.begin()?-1:*std::prev(next);
                if (next!=dst.end()) { change(*next,prev,-1); change(*next,i,1); }
                change(i,prev,1);
                dst.emplace_hint(next,i);
                group[i]=to;
            }
        }
        RegisteredFenwick2D<Index> bit(points);
        std::vector<Point>().swap(points);
        std::vector<Index> ans;
        ans.reserve(queries_);
        for (const auto& e:timeline)
            if (const auto* p=std::get_if<Change>(&e)) bit.add(p->i,p->prev,p->delta);
            else {
                const auto [l,r]=std::get<Query>(e);
                ans.push_back(bit.rectangle(l,r,-1,l));
            }
        return ans;
    }
};

} // namespace eez::daily
