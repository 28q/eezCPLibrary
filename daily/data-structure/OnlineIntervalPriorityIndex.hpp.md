---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_interval_priority_index.cpp
    title: tests/daily_online_interval_priority_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalPriorityIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalPriorityIndex.hpp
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
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalPriorityIndex.hpp\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineIntervalPriorityIndex.hpp
  requiredBy:
  - tests/daily_online_interval_priority_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineIntervalPriorityIndex.hpp
layout: document
title: "\u70B9\u3092\u542B\u3080\u533A\u9593\u306E\u512A\u5148\u9806\u4F4D"
---

優先度を持つ整数座標上の閉区間に対して、追加・削除・優先度の変更が与えられる。
各照会では、指定した点を含む区間の個数、最優先の区間、または優先順の先頭 $k$ 件を求める。

将来現れる端点や照会点を事前に登録する必要はない。

## API

- `OnlineIntervalPriorityIndex<Maximize>`：空の状態を構築する。既定は優先度が小さい順。 `true` なら大きい順。
- `insert(l,r,p)`：優先度 $p$ の閉区間 $[l,r]$ を登録し、$0$ からの連番 ID を返す。
- `erase(id)`：区間を削除する。存在しなければ `false`。
- `set_priority(id,p)`：同じ ID・座標で優先度を変更する。存在しなければ `false`。同じ優先度の指定は変更せず `true`。
- `interval(id)`、`size()`：現在の区間の端点・優先度と、登録中の区間数。存在しない ID は `nullopt`。
- `count(x)`：点 $x$ を含む区間の個数。
- `best(x)`：その中の最優先区間の `{priority,id}`。なければ `nullopt`。
- `top(x,k)`：その中の先頭 $k$ 件を優先順で返す。区間数が $k$ 件未満ならある分だけ返す。

優先度が等しければ ID が小さい方を先に返す。
座標・優先度は符号付き64ビットで、閉区間の両端を含む。
一点だけの区間や同じ端点を持つ別々の区間も扱える。
左端が右端より大きい場合は例外。削除した ID は再利用しない。

## 計算量

更新前後の登録区間数の最大を $N$、座標木の根から葉までの節点数を $H$（高々 $65$）とする。

- 成功する追加・削除・優先度変更：$O(H\log(N+1))$。ID 検索、存在しない ID の指定、変更不要の優先度更新は $O(\log(N+2))$。
- 個数と最優先の照会：$O(H)$。
- 先頭 $k$ 件の取得：$O(H+k\log(H+1))$。ここで $k$ は実際の出力件数。要求件数が $0$ なら木を探索せず $O(1)$。
- 領域：$O(NH)$。各区間は複数の節点に登録されるため、区間数が多く座標範囲も広い場合はメモリに注意。

疎セグメント木で各区間を互いに交わらない基本区間へ分解し、各節点で優先順の集合を保持する。
一点を含む各区間は、その点への経路上にちょうど一度現れる。
先頭 $k$ 件は、経路に沿った優先順の列をヒープで併合して得る。

[ABC128 E](https://atcoder.jp/contests/abc128/tasks/abc128_e) では、工事 $(S,T,X)$ を閉区間 $[S-X,T-X-1]$、優先度 $X$ として登録し、各出発時刻で `best` を求める。
全区間が最初から分かる場合は、オフラインのイベント走査でメモリを抑えられる。
