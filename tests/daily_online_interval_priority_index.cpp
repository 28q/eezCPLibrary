#include "../daily/data-structure/OnlineIntervalPriorityIndex.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <random>
#include <vector>

using V = std::int64_t;
constexpr auto high = std::numeric_limits<V>::max(), low = std::numeric_limits<V>::min();
template<bool Max>
static void query(const eez::daily::OnlineIntervalPriorityIndex<Max>& d,
                  const std::map<std::size_t,std::vector<V>>& m,V x,std::size_t k) {
    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;
    std::vector<typename D::Hit> want;
    for (const auto& [id,a] : m) if (a[0] <= x && x <= a[1]) want.push_back({a[2],id});
    std::sort(want.begin(),want.end(),[](auto a, auto b) {
        if (a.priority != b.priority) return Max ? a.priority > b.priority : a.priority < b.priority;
        return a.id < b.id;
    });
    assert(d.size() == m.size() && d.count(x) == want.size());
    if (want.empty()) assert(!d.best(x));
    else assert(d.best(x) == want.front());
    want.resize(std::min(k,want.size()));
    assert(d.top(x,k) == want);
}

template<bool Max>
static void randomized() {
    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;
    const V special[] = {low,low+1,-41,-17,-1,0,0,1,9,348,high-1,high};
    std::mt19937_64 rng(98745);
    const auto coord = [&](int t) {
        if (t%3) return special[rng()%12];
        return static_cast<V>(rng());
    };
    for (int t = 0; t < 160; ++t) {
        D d;
        std::map<std::size_t,std::vector<V>> m;
        std::size_t next = 0;
        for (int step = 0; step < 420; ++step) {
            if (rng()%3 == 0) {
                auto l = coord(t), r = coord(t);
                if (l > r) std::swap(l,r);
                const auto p = special[rng()%12];
                assert(d.insert(l,r,p) == next);
                m.emplace(next++,std::vector<V>{l,r,p});
            } else {
                const auto id = rng()%(next+2);
                const auto iter = m.find(id);
                if (rng()%2 == 0) {
                    assert(d.erase(id) == (iter != m.end()));
                    if (iter != m.end()) m.erase(iter);
                } else {
                    const auto p = special[rng()%12];
                    assert(d.set_priority(id,p) == (iter != m.end()));
                    if (iter != m.end()) {
                        iter->second[2] = p;
                        assert(d.interval(id)->priority == p);
                    } else assert(!d.interval(id));
                }
            }
            query(d,m,coord(t),rng()%15);
            query(d,m,special[rng()%12],20);
        }
    }
}
int main() {
    using D = eez::daily::OnlineIntervalPriorityIndex<>;
    D d;
    assert(d.insert(low,high,0) == 0);
    assert(d.insert(low,low,low) == 1);
    assert(d.insert(high,high,high) == 2);
    assert(d.count(low) == 2 && d.count(high) == 2 && d.count(0) == 1);
    assert(d.best(low)->id == 1 && d.best(high)->id == 0);
    assert(d.set_priority(2,low) && d.best(high)->id == 2);
    assert(d.erase(0) && d.erase(1) && d.erase(2) && !d.best(low) && d.top(high,100).empty());
    bool bad = false;
    try { d.insert(1,0,4); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad && d.size() == 0);
    D roadwork;
    for (const auto& row : {std::vector<V>{1,3,2},{7,13,10},{18,20,13},{3,4,2}})
        roadwork.insert(row[0]-row[2],row[1]-row[2]-1,row[2]);
    const std::vector<V> starts{0,1,2,3,5,8}, output{2,2,10,-1,13,-1};
    for (std::size_t i = 0; i < starts.size(); ++i) {
        const auto b = roadwork.best(starts[i]);
        assert((b ? b->priority : -1) == output[i]);
    }
    randomized<false>();
    randomized<true>();
    for (int i = 0; i < 65000; ++i) d.insert(-i,i,i%7);
    assert(d.count(0) == 65000 && d.count(-64999) == 1);
    auto ranked = d.top(0,1000);
    assert(ranked.size() == 1000);
    for (std::size_t i = 0; i < ranked.size(); ++i)
        assert((ranked[i] == D::Hit{0,3+7*i}));
    while (d.size()) assert(d.erase(d.size()+2));
    assert(!d.best(0) && d.count(0) == 0);
}
