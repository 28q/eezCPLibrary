#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalPriorityIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalPriorityIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<bool Maximize = false>
class OnlineIntervalPriorityIndex {
public:
    using Coord = std::int64_t;
    using Priority = std::int64_t;
    using Id = std::size_t;
    struct Interval { Coord left,right; Priority priority; };
    struct Hit {
        Priority priority;
        Id id;
        friend bool operator==(const Hit&,const Hit&) = default;
    };

private:
    using U = std::uint64_t;
    static constexpr auto last_ = std::numeric_limits<U>::max();
    struct Order {
        bool operator()(Hit a,Hit b) const noexcept {
            if (a.priority != b.priority)
                return Maximize ? a.priority > b.priority : a.priority < b.priority;
            return a.id < b.id;
        }
    };
    using Items = std::set<Hit,Order>;
    struct Node {
        std::unique_ptr<Node> left,right;
        Items items;
    };
    using Ptr = std::unique_ptr<Node>;
    Ptr root_;
    std::map<Id,Interval> active_;
    Id next_ = 0;

    static U encode(Coord x) { return U(x)^(U{1}<<63); }
    static void add(Ptr& p,U l,U r,U x,U y,Hit h) {
        if (!p) p = std::make_unique<Node>();
        if (x <= l && r <= y) {
            p->items.insert(h);
            return;
        }
        const auto m = std::midpoint(l,r);
        if (x <= m) add(p->left,l,m,x,y,h);
        if (m < y) add(p->right,m+1,r,x,y,h);
    }
    static void remove(Ptr& p,U l,U r,U x,U y,Hit h) {
        if (!p) return;
        if (x <= l && r <= y) p->items.erase(h);
        else {
            const auto m = std::midpoint(l,r);
            if (x <= m) remove(p->left,l,m,x,y,h);
            if (m < y) remove(p->right,m+1,r,x,y,h);
        }
        if (p->items.empty() && !p->left && !p->right) p.reset();
    }
    template<class Visit>
    void path(Coord x,Visit visit) const {
        const auto k = encode(x);
        U l = 0,r = last_;
        const Node* p = root_.get();
        while (p) {
            if (!p->items.empty()) visit(p->items);
            if (l == r) return;
            const auto m = std::midpoint(l,r);
            if (k <= m) { p = p->left.get(); r = m; }
            else { p = p->right.get(); l = m+1; }
        }
    }
    void add_interval(Interval a,Hit h) {
        const auto l = encode(a.left), r = encode(a.right);
        try { add(root_,0,last_,l,r,h); }
        catch (...) {
            remove(root_,0,last_,l,r,h);
            throw;
        }
    }
    void remove_interval(Interval a,Hit h) {
        remove(root_,0,last_,encode(a.left),encode(a.right),h);
    }

public:
    std::size_t size() const { return active_.size(); }
    Id insert(Coord l,Coord r,Priority p) {
        if (l > r) throw std::invalid_argument("reversed priority interval");
        if (next_ == std::numeric_limits<Id>::max())
            throw std::length_error("priority interval IDs");
        const Interval a{l,r,p};
        const auto it = active_.emplace(next_,a).first;
        try { add_interval(a,{p,next_}); }
        catch (...) { active_.erase(it); throw; }
        return next_++;
    }
    bool erase(Id id) {
        const auto it = active_.find(id);
        if (it == active_.end()) return false;
        remove_interval(it->second,{it->second.priority,id});
        active_.erase(it);
        return true;
    }
    bool set_priority(Id id,Priority p) {
        const auto it = active_.find(id);
        if (it == active_.end()) return false;
        const auto before = it->second;
        if (before.priority == p) return true;
        add_interval(before,{p,id});
        remove_interval(before,{before.priority,id});
        it->second.priority = p;
        return true;
    }
    std::optional<Interval> interval(Id id) const {
        const auto it = active_.find(id);
        if (it == active_.end()) return std::nullopt;
        return it->second;
    }

    std::size_t count(Coord x) const {
        std::size_t n = 0;
        path(x,[&](const Items& a) { n += a.size(); });
        return n;
    }
    std::optional<Hit> best(Coord x) const {
        std::optional<Hit> result;
        path(x,[&](const Items& a) {
            if (!result || Order{}(*a.begin(),*result)) result = *a.begin();
        });
        return result;
    }
    std::vector<Hit> top(Coord x,std::size_t k) const {
        if (k == 0) return {};
        struct Cursor { typename Items::const_iterator it, end; };
        std::vector<Cursor> lists;
        path(x,[&](const Items& a) { lists.push_back({a.begin(),a.end()}); });
        const auto later = [](const Cursor& a,const Cursor& b) { return Order{}(*b.it,*a.it); };
        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)> heap(later,std::move(lists));
        std::vector<Hit> out;
        while (out.size() < k && !heap.empty()) {
            auto h = heap.top();
            heap.pop();
            out.push_back(*h.it);
            ++h.it;
            if (h.it != h.end) heap.push(h);
        }
        return out;
    }
};

}  // namespace eez::daily
