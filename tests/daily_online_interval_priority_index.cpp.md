---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineIntervalPriorityIndex.hpp
    title: "\u70B9\u3092\u542B\u3080\u533A\u9593\u306E\u512A\u5148\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineIntervalPriorityIndex.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalPriorityIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <memory>\n#include <numeric>\n#include <optional>\n#include\
    \ <queue>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<bool Maximize = false>\nclass\
    \ OnlineIntervalPriorityIndex {\npublic:\n    using Coord = std::int64_t;\n  \
    \  using Priority = std::int64_t;\n    using Id = std::size_t;\n    struct Interval\
    \ { Coord left,right; Priority priority; };\n    struct Hit {\n        Priority\
    \ priority;\n        Id id;\n        friend bool operator==(const Hit&,const Hit&)\
    \ = default;\n    };\n\nprivate:\n    using U = std::uint64_t;\n    static constexpr\
    \ auto last_ = std::numeric_limits<U>::max();\n    struct Order {\n        bool\
    \ operator()(Hit a,Hit b) const noexcept {\n            if (a.priority != b.priority)\n\
    \                return Maximize ? a.priority > b.priority : a.priority < b.priority;\n\
    \            return a.id < b.id;\n        }\n    };\n    using Items = std::set<Hit,Order>;\n\
    \    struct Node {\n        std::unique_ptr<Node> left,right;\n        Items items;\n\
    \    };\n    using Ptr = std::unique_ptr<Node>;\n    Ptr root_;\n    std::map<Id,Interval>\
    \ active_;\n    Id next_ = 0;\n\n    static U encode(Coord x) { return U(x)^(U{1}<<63);\
    \ }\n    static void add(Ptr& p,U l,U r,U x,U y,Hit h) {\n        if (!p) p =\
    \ std::make_unique<Node>();\n        if (x <= l && r <= y) {\n            p->items.insert(h);\n\
    \            return;\n        }\n        const auto m = std::midpoint(l,r);\n\
    \        if (x <= m) add(p->left,l,m,x,y,h);\n        if (m < y) add(p->right,m+1,r,x,y,h);\n\
    \    }\n    static void remove(Ptr& p,U l,U r,U x,U y,Hit h) {\n        if (!p)\
    \ return;\n        if (x <= l && r <= y) p->items.erase(h);\n        else {\n\
    \            const auto m = std::midpoint(l,r);\n            if (x <= m) remove(p->left,l,m,x,y,h);\n\
    \            if (m < y) remove(p->right,m+1,r,x,y,h);\n        }\n        if (p->items.empty()\
    \ && !p->left && !p->right) p.reset();\n    }\n    template<class Visit>\n   \
    \ void path(Coord x,Visit visit) const {\n        const auto k = encode(x);\n\
    \        U l = 0,r = last_;\n        const Node* p = root_.get();\n        while\
    \ (p) {\n            if (!p->items.empty()) visit(p->items);\n            if (l\
    \ == r) return;\n            const auto m = std::midpoint(l,r);\n            if\
    \ (k <= m) { p = p->left.get(); r = m; }\n            else { p = p->right.get();\
    \ l = m+1; }\n        }\n    }\n    void add_interval(Interval a,Hit h) {\n  \
    \      const auto l = encode(a.left), r = encode(a.right);\n        try { add(root_,0,last_,l,r,h);\
    \ }\n        catch (...) {\n            remove(root_,0,last_,l,r,h);\n       \
    \     throw;\n        }\n    }\n    void remove_interval(Interval a,Hit h) {\n\
    \        remove(root_,0,last_,encode(a.left),encode(a.right),h);\n    }\n\npublic:\n\
    \    std::size_t size() const { return active_.size(); }\n    Id insert(Coord\
    \ l,Coord r,Priority p) {\n        if (l > r) throw std::invalid_argument(\"reversed\
    \ priority interval\");\n        if (next_ == std::numeric_limits<Id>::max())\n\
    \            throw std::length_error(\"priority interval IDs\");\n        const\
    \ Interval a{l,r,p};\n        const auto it = active_.emplace(next_,a).first;\n\
    \        try { add_interval(a,{p,next_}); }\n        catch (...) { active_.erase(it);\
    \ throw; }\n        return next_++;\n    }\n    bool erase(Id id) {\n        const\
    \ auto it = active_.find(id);\n        if (it == active_.end()) return false;\n\
    \        remove_interval(it->second,{it->second.priority,id});\n        active_.erase(it);\n\
    \        return true;\n    }\n    bool set_priority(Id id,Priority p) {\n    \
    \    const auto it = active_.find(id);\n        if (it == active_.end()) return\
    \ false;\n        const auto before = it->second;\n        if (before.priority\
    \ == p) return true;\n        add_interval(before,{p,id});\n        remove_interval(before,{before.priority,id});\n\
    \        it->second.priority = p;\n        return true;\n    }\n    std::optional<Interval>\
    \ interval(Id id) const {\n        const auto it = active_.find(id);\n       \
    \ if (it == active_.end()) return std::nullopt;\n        return it->second;\n\
    \    }\n\n    std::size_t count(Coord x) const {\n        std::size_t n = 0;\n\
    \        path(x,[&](const Items& a) { n += a.size(); });\n        return n;\n\
    \    }\n    std::optional<Hit> best(Coord x) const {\n        std::optional<Hit>\
    \ result;\n        path(x,[&](const Items& a) {\n            if (!result || Order{}(*a.begin(),*result))\
    \ result = *a.begin();\n        });\n        return result;\n    }\n    std::vector<Hit>\
    \ top(Coord x,std::size_t k) const {\n        if (k == 0) return {};\n       \
    \ struct Cursor { typename Items::const_iterator it, end; };\n        std::vector<Cursor>\
    \ lists;\n        path(x,[&](const Items& a) { lists.push_back({a.begin(),a.end()});\
    \ });\n        const auto later = [](const Cursor& a,const Cursor& b) { return\
    \ Order{}(*b.it,*a.it); };\n        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)>\
    \ heap(later,std::move(lists));\n        std::vector<Hit> out;\n        while\
    \ (out.size() < k && !heap.empty()) {\n            auto h = heap.top();\n    \
    \        heap.pop();\n            out.push_back(*h.it);\n            ++h.it;\n\
    \            if (h.it != h.end) heap.push(h);\n        }\n        return out;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_online_interval_priority_index.cpp\"\
    \n\n#line 4 \"tests/daily_online_interval_priority_index.cpp\"\n#include <cassert>\n\
    #line 7 \"tests/daily_online_interval_priority_index.cpp\"\n#include <random>\n\
    #line 9 \"tests/daily_online_interval_priority_index.cpp\"\n\nusing V = std::int64_t;\n\
    constexpr auto high = std::numeric_limits<V>::max(), low = std::numeric_limits<V>::min();\n\
    template<bool Max>\nstatic void query(const eez::daily::OnlineIntervalPriorityIndex<Max>&\
    \ d,\n                  const std::map<std::size_t,std::vector<V>>& m,V x,std::size_t\
    \ k) {\n    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;\n    std::vector<typename\
    \ D::Hit> want;\n    for (const auto& [id,a] : m) if (a[0] <= x && x <= a[1])\
    \ want.push_back({a[2],id});\n    std::sort(want.begin(),want.end(),[](auto a,\
    \ auto b) {\n        if (a.priority != b.priority) return Max ? a.priority > b.priority\
    \ : a.priority < b.priority;\n        return a.id < b.id;\n    });\n    assert(d.size()\
    \ == m.size() && d.count(x) == want.size());\n    if (want.empty()) assert(!d.best(x));\n\
    \    else assert(d.best(x) == want.front());\n    want.resize(std::min(k,want.size()));\n\
    \    assert(d.top(x,k) == want);\n}\n\ntemplate<bool Max>\nstatic void randomized()\
    \ {\n    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;\n    const V\
    \ special[] = {low,low+1,-41,-17,-1,0,0,1,9,348,high-1,high};\n    std::mt19937_64\
    \ rng(98745);\n    const auto coord = [&](int t) {\n        if (t%3) return special[rng()%12];\n\
    \        return static_cast<V>(rng());\n    };\n    for (int t = 0; t < 160; ++t)\
    \ {\n        D d;\n        std::map<std::size_t,std::vector<V>> m;\n        std::size_t\
    \ next = 0;\n        for (int step = 0; step < 420; ++step) {\n            if\
    \ (rng()%3 == 0) {\n                auto l = coord(t), r = coord(t);\n       \
    \         if (l > r) std::swap(l,r);\n                const auto p = special[rng()%12];\n\
    \                assert(d.insert(l,r,p) == next);\n                m.emplace(next++,std::vector<V>{l,r,p});\n\
    \            } else {\n                const auto id = rng()%(next+2);\n     \
    \           const auto iter = m.find(id);\n                if (rng()%2 == 0) {\n\
    \                    assert(d.erase(id) == (iter != m.end()));\n             \
    \       if (iter != m.end()) m.erase(iter);\n                } else {\n      \
    \              const auto p = special[rng()%12];\n                    assert(d.set_priority(id,p)\
    \ == (iter != m.end()));\n                    if (iter != m.end()) {\n       \
    \                 iter->second[2] = p;\n                        assert(d.interval(id)->priority\
    \ == p);\n                    } else assert(!d.interval(id));\n              \
    \  }\n            }\n            query(d,m,coord(t),rng()%15);\n            query(d,m,special[rng()%12],20);\n\
    \        }\n    }\n}\nint main() {\n    using D = eez::daily::OnlineIntervalPriorityIndex<>;\n\
    \    D d;\n    assert(d.insert(low,high,0) == 0);\n    assert(d.insert(low,low,low)\
    \ == 1);\n    assert(d.insert(high,high,high) == 2);\n    assert(d.count(low)\
    \ == 2 && d.count(high) == 2 && d.count(0) == 1);\n    assert(d.best(low)->id\
    \ == 1 && d.best(high)->id == 0);\n    assert(d.set_priority(2,low) && d.best(high)->id\
    \ == 2);\n    assert(d.erase(0) && d.erase(1) && d.erase(2) && !d.best(low) &&\
    \ d.top(high,100).empty());\n    bool bad = false;\n    try { d.insert(1,0,4);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad && d.size()\
    \ == 0);\n    D roadwork;\n    for (const auto& row : {std::vector<V>{1,3,2},{7,13,10},{18,20,13},{3,4,2}})\n\
    \        roadwork.insert(row[0]-row[2],row[1]-row[2]-1,row[2]);\n    const std::vector<V>\
    \ starts{0,1,2,3,5,8}, output{2,2,10,-1,13,-1};\n    for (std::size_t i = 0; i\
    \ < starts.size(); ++i) {\n        const auto b = roadwork.best(starts[i]);\n\
    \        assert((b ? b->priority : -1) == output[i]);\n    }\n    randomized<false>();\n\
    \    randomized<true>();\n    for (int i = 0; i < 65000; ++i) d.insert(-i,i,i%7);\n\
    \    assert(d.count(0) == 65000 && d.count(-64999) == 1);\n    auto ranked = d.top(0,1000);\n\
    \    assert(ranked.size() == 1000);\n    for (std::size_t i = 0; i < ranked.size();\
    \ ++i)\n        assert((ranked[i] == D::Hit{0,3+7*i}));\n    while (d.size())\
    \ assert(d.erase(d.size()+2));\n    assert(!d.best(0) && d.count(0) == 0);\n}\n"
  code: "#include \"../daily/data-structure/OnlineIntervalPriorityIndex.hpp\"\n\n\
    #include <algorithm>\n#include <cassert>\n#include <limits>\n#include <map>\n\
    #include <random>\n#include <vector>\n\nusing V = std::int64_t;\nconstexpr auto\
    \ high = std::numeric_limits<V>::max(), low = std::numeric_limits<V>::min();\n\
    template<bool Max>\nstatic void query(const eez::daily::OnlineIntervalPriorityIndex<Max>&\
    \ d,\n                  const std::map<std::size_t,std::vector<V>>& m,V x,std::size_t\
    \ k) {\n    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;\n    std::vector<typename\
    \ D::Hit> want;\n    for (const auto& [id,a] : m) if (a[0] <= x && x <= a[1])\
    \ want.push_back({a[2],id});\n    std::sort(want.begin(),want.end(),[](auto a,\
    \ auto b) {\n        if (a.priority != b.priority) return Max ? a.priority > b.priority\
    \ : a.priority < b.priority;\n        return a.id < b.id;\n    });\n    assert(d.size()\
    \ == m.size() && d.count(x) == want.size());\n    if (want.empty()) assert(!d.best(x));\n\
    \    else assert(d.best(x) == want.front());\n    want.resize(std::min(k,want.size()));\n\
    \    assert(d.top(x,k) == want);\n}\n\ntemplate<bool Max>\nstatic void randomized()\
    \ {\n    using D = eez::daily::OnlineIntervalPriorityIndex<Max>;\n    const V\
    \ special[] = {low,low+1,-41,-17,-1,0,0,1,9,348,high-1,high};\n    std::mt19937_64\
    \ rng(98745);\n    const auto coord = [&](int t) {\n        if (t%3) return special[rng()%12];\n\
    \        return static_cast<V>(rng());\n    };\n    for (int t = 0; t < 160; ++t)\
    \ {\n        D d;\n        std::map<std::size_t,std::vector<V>> m;\n        std::size_t\
    \ next = 0;\n        for (int step = 0; step < 420; ++step) {\n            if\
    \ (rng()%3 == 0) {\n                auto l = coord(t), r = coord(t);\n       \
    \         if (l > r) std::swap(l,r);\n                const auto p = special[rng()%12];\n\
    \                assert(d.insert(l,r,p) == next);\n                m.emplace(next++,std::vector<V>{l,r,p});\n\
    \            } else {\n                const auto id = rng()%(next+2);\n     \
    \           const auto iter = m.find(id);\n                if (rng()%2 == 0) {\n\
    \                    assert(d.erase(id) == (iter != m.end()));\n             \
    \       if (iter != m.end()) m.erase(iter);\n                } else {\n      \
    \              const auto p = special[rng()%12];\n                    assert(d.set_priority(id,p)\
    \ == (iter != m.end()));\n                    if (iter != m.end()) {\n       \
    \                 iter->second[2] = p;\n                        assert(d.interval(id)->priority\
    \ == p);\n                    } else assert(!d.interval(id));\n              \
    \  }\n            }\n            query(d,m,coord(t),rng()%15);\n            query(d,m,special[rng()%12],20);\n\
    \        }\n    }\n}\nint main() {\n    using D = eez::daily::OnlineIntervalPriorityIndex<>;\n\
    \    D d;\n    assert(d.insert(low,high,0) == 0);\n    assert(d.insert(low,low,low)\
    \ == 1);\n    assert(d.insert(high,high,high) == 2);\n    assert(d.count(low)\
    \ == 2 && d.count(high) == 2 && d.count(0) == 1);\n    assert(d.best(low)->id\
    \ == 1 && d.best(high)->id == 0);\n    assert(d.set_priority(2,low) && d.best(high)->id\
    \ == 2);\n    assert(d.erase(0) && d.erase(1) && d.erase(2) && !d.best(low) &&\
    \ d.top(high,100).empty());\n    bool bad = false;\n    try { d.insert(1,0,4);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad && d.size()\
    \ == 0);\n    D roadwork;\n    for (const auto& row : {std::vector<V>{1,3,2},{7,13,10},{18,20,13},{3,4,2}})\n\
    \        roadwork.insert(row[0]-row[2],row[1]-row[2]-1,row[2]);\n    const std::vector<V>\
    \ starts{0,1,2,3,5,8}, output{2,2,10,-1,13,-1};\n    for (std::size_t i = 0; i\
    \ < starts.size(); ++i) {\n        const auto b = roadwork.best(starts[i]);\n\
    \        assert((b ? b->priority : -1) == output[i]);\n    }\n    randomized<false>();\n\
    \    randomized<true>();\n    for (int i = 0; i < 65000; ++i) d.insert(-i,i,i%7);\n\
    \    assert(d.count(0) == 65000 && d.count(-64999) == 1);\n    auto ranked = d.top(0,1000);\n\
    \    assert(ranked.size() == 1000);\n    for (std::size_t i = 0; i < ranked.size();\
    \ ++i)\n        assert((ranked[i] == D::Hit{0,3+7*i}));\n    while (d.size())\
    \ assert(d.erase(d.size()+2));\n    assert(!d.best(0) && d.count(0) == 0);\n}\n"
  dependsOn:
  - daily/data-structure/OnlineIntervalPriorityIndex.hpp
  isVerificationFile: false
  path: tests/daily_online_interval_priority_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_interval_priority_index.cpp
layout: document
redirect_from:
- /library/tests/daily_online_interval_priority_index.cpp
- /library/tests/daily_online_interval_priority_index.cpp.html
title: tests/daily_online_interval_priority_index.cpp
---
