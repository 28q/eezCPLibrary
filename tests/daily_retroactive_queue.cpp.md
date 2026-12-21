---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RetroactiveQueue.hpp
    title: "\u904E\u53BB\u306E\u64CD\u4F5C\u3092\u7DE8\u96C6\u3059\u308B\u30AD\u30E5\
      \u30FC"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RetroactiveQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveQueue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass RetroactiveQueue {\npublic:\n    enum class Event\
    \ { empty, enqueue, dequeue };\n\nprivate:\n    struct Summary {\n        std::size_t\
    \ pushes = 0, pops = 0, need = 0;\n    };\n    std::size_t n_, base_ = 1;\n  \
    \  std::vector<std::optional<T>> values_;\n    std::vector<Summary> tree_;\n\n\
    \    static Summary join(Summary a, Summary b) {\n        // Apart from a's own\
    \ requirements, the queue after a must have b.need items.\n        const auto\
    \ want = a.pops + b.need;\n        return {a.pushes + b.pushes, a.pops + b.pops,\n\
    \                std::max(a.need, want > a.pushes ? want - a.pushes : 0)};\n \
    \   }\n    void edit(std::size_t i, Summary s) {\n        auto p = base_ + i;\n\
    \        tree_[p] = s;\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],\
    \ tree_[2*p+1]);\n    }\n    Summary prefix(std::size_t t) const {\n        if\
    \ (t > n_) throw std::out_of_range(\"queue prefix\");\n        Summary left, right;\n\
    \        for (auto l = base_, r = base_ + t; l < r; l /= 2, r /= 2) {\n      \
    \      if (l % 2 != 0) left = join(left, tree_[l++]);\n            if (r % 2 !=\
    \ 0) right = join(tree_[--r], right);\n        }\n        return join(left, right);\n\
    \    }\n    std::size_t select_event(std::size_t k, bool push) const {\n     \
    \   std::size_t p = 1;\n        while (p < base_) {\n            p *= 2;\n   \
    \         const auto left = push ? tree_[p].pushes : tree_[p].pops;\n        \
    \    if (k >= left) {\n                k -= left;\n                ++p;\n    \
    \        }\n        }\n        return p - base_;\n    }\n\npublic:\n    explicit\
    \ RetroactiveQueue(std::size_t slots) : n_(slots), values_(slots) {\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/2) throw std::length_error(\"\
    queue slots\");\n            base_ *= 2;\n        }\n        if (base_ > tree_.max_size()/2)\
    \ throw std::length_error(\"queue slots\");\n        tree_.resize(2*base_);\n\
    \    }\n\n    std::size_t slots() const { return n_; }\n    Event event(std::size_t\
    \ i) const {\n        if (i >= n_) throw std::out_of_range(\"queue slot\");\n\
    \        const auto s = tree_[base_+i];\n        return s.pushes ? Event::enqueue\
    \ : s.pops ? Event::dequeue : Event::empty;\n    }\n    const T* pushed_value(std::size_t\
    \ i) const {\n        return event(i) == Event::enqueue ? std::addressof(*values_[i])\
    \ : nullptr;\n    }\n\n    template<class... Args>\n    bool emplace_enqueue(std::size_t\
    \ i, Args&&... args) {\n        if (event(i) != Event::empty) return false;\n\
    \        values_[i].emplace(std::forward<Args>(args)...);\n        edit(i, {1,\
    \ 0, 0});\n        return true;\n    }\n    bool insert_dequeue(std::size_t i)\
    \ {\n        if (event(i) != Event::empty) return false;\n        edit(i, {0,\
    \ 1, 1});\n        if (!tree_[1].need) return true;\n        edit(i, {});\n  \
    \      return false;\n    }\n    bool erase(std::size_t i) {\n        const auto\
    \ e = event(i);\n        if (e == Event::empty) return false;\n        edit(i,\
    \ {});\n        if (tree_[1].need) {\n            edit(i, {1, 0, 0});  // Removing\
    \ a dequeue can never increase need.\n            return false;\n        }\n \
    \       values_[i].reset();\n        return true;\n    }\n\n    std::optional<std::size_t>\
    \ matching_slot(std::size_t i) const {\n        const auto e = event(i);\n   \
    \     if (e == Event::empty) return std::nullopt;\n        const auto s = prefix(i);\n\
    \        if (e == Event::dequeue) return select_event(s.pops, true);\n       \
    \ if (s.pushes >= tree_[1].pops) return std::nullopt;\n        return select_event(s.pushes,\
    \ false);\n    }\n\n    std::size_t size(std::size_t t) const {\n        const\
    \ auto s = prefix(t);\n        return s.pushes - s.pops;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t, std::size_t k) const {\n        const auto s = prefix(t);\n\
    \        if (k >= s.pushes - s.pops) return std::nullopt;\n        return select_event(s.pops\
    \ + k, true);\n    }\n    std::optional<std::size_t> front_slot(std::size_t t)\
    \ const { return kth_slot(t, 0); }\n    std::optional<std::size_t> back_slot(std::size_t\
    \ t) const {\n        const auto s = prefix(t);\n        if (s.pushes == s.pops)\
    \ return std::nullopt;\n        return select_event(s.pushes - 1, true);\n   \
    \ }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_retroactive_queue.cpp\"\
    \n\n#include <cassert>\n#include <deque>\n#include <limits>\n#line 8 \"tests/daily_retroactive_queue.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_retroactive_queue.cpp\"\n\nusing Queue\
    \ = eez::daily::RetroactiveQueue<int>;\nstruct Edit { int kind = 0, value = 0;\
    \ };\n\nstatic bool valid(const std::vector<Edit>& a) {\n    std::deque<int> q;\n\
    \    for (const auto& e : a) {\n        if (e.kind == 1) q.push_back(e.value);\n\
    \        if (e.kind == -1) {\n            if (q.empty()) return false;\n     \
    \       q.pop_front();\n        }\n    }\n    return true;\n}\nstatic void check(const\
    \ Queue& q, const std::vector<Edit>& a) {\n    std::deque<std::size_t> slots;\n\
    \    std::vector<std::optional<std::size_t>> matches(a.size());\n    for (std::size_t\
    \ t = 0; t <= a.size(); ++t) {\n        assert(q.size(t) == slots.size());\n \
    \       assert(!q.kth_slot(t, slots.size()));\n        assert(!q.kth_slot(t, std::numeric_limits<std::size_t>::max()));\n\
    \        if (slots.empty()) {\n            assert(!q.front_slot(t) && !q.back_slot(t));\n\
    \        } else {\n            assert(q.front_slot(t) == slots.front());\n   \
    \         assert(q.back_slot(t) == slots.back());\n            for (std::size_t\
    \ k = 0; k < slots.size(); ++k) assert(q.kth_slot(t,k) == slots[k]);\n       \
    \ }\n        if (t == a.size()) break;\n        assert(q.event(t) == (a[t].kind\
    \ == 1 ? Queue::Event::enqueue :\n            a[t].kind == -1 ? Queue::Event::dequeue\
    \ : Queue::Event::empty));\n        if (a[t].kind == 1) {\n            assert(q.pushed_value(t)\
    \ && *q.pushed_value(t) == a[t].value);\n            slots.push_back(t);\n   \
    \     } else {\n            assert(!q.pushed_value(t));\n            if (a[t].kind\
    \ == -1) {\n                matches[t] = slots.front();\n                matches[slots.front()]\
    \ = t;\n                slots.pop_front();\n            }\n        }\n    }\n\
    \    for (std::size_t t = 0; t < a.size(); ++t) assert(q.matching_slot(t) == matches[t]);\n\
    }\nstatic void try_edit(Queue& q, std::vector<Edit>& a, std::size_t i, Edit e)\
    \ {\n    const auto old = a[i];\n    const bool compatible = e.kind == 0 ? old.kind\
    \ != 0 : old.kind == 0;\n    a[i] = e;\n    const bool accept = compatible &&\
    \ valid(a);\n    const bool actual = e.kind == 0 ? q.erase(i) :\n        e.kind\
    \ == 1 ? q.emplace_enqueue(i, e.value) : q.insert_dequeue(i);\n    assert(actual\
    \ == accept);\n    if (!accept) a[i] = old;\n}\nint main() {\n    check(Queue(0),\
    \ {});\n    bool bad = false;\n    try { Queue(0).insert_dequeue(0); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  try { (void)Queue(0).size(1); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n\n    constexpr int n = 8;\n    for (int code = 0; code\
    \ < 6561; ++code) {\n        std::vector<Edit> a(n);\n        int x = code;\n\
    \        for (int i = 0; i < n; ++i, x /= 3) a[i] = {x % 3 - 1, i % 2};\n    \
    \    if (!valid(a)) continue;\n        Queue q(n);\n        for (int i = 0; i\
    \ < n; ++i) {\n            if (a[i].kind == 1) assert(q.emplace_enqueue(i,a[i].value));\n\
    \            if (a[i].kind == -1) assert(q.insert_dequeue(i));\n        }\n  \
    \      check(q,a);\n        for (int i = 0; i < n; ++i) for (int kind = -1; kind\
    \ <= 1; ++kind) {\n            auto copyq = q;\n            auto copya = a;\n\
    \            try_edit(copyq,copya,i,{kind,42});\n            check(copyq,copya);\n\
    \        }\n    }\n    std::mt19937 rng(601987);\n    for (int trial = 0; trial\
    \ < 180; ++trial) {\n        const int m = 1 + rng()%61;\n        Queue q(m);\n\
    \        std::vector<Edit> a(m);\n        for (int s = 0; s < 1800; ++s) {\n \
    \           try_edit(q,a,rng()%m,{int(rng()%3)-1,int(rng()%5)});\n           \
    \ if (s%19 == 0) check(q,a);\n        }\n        check(q,a);\n    }\n    constexpr\
    \ std::size_t m = 100001;\n    Queue q(m);\n    for (std::size_t i = 0; i < m;\
    \ i += 2) assert(q.emplace_enqueue(i, 9));\n    for (std::size_t i = 1; i < m;\
    \ i += 2) assert(q.insert_dequeue(i));\n    for (std::size_t i = 0; i < m; ++i)\
    \ {\n        assert(q.size(i) == i%2);\n        if (i % 2 != 0) assert(q.front_slot(i)\
    \ == i-1);\n        else if (i+1 < m) assert(!q.erase(i));\n    }\n    assert(q.size(m)\
    \ == 1 && q.back_slot(m) == m-1);\n    eez::daily::RetroactiveQueue<std::unique_ptr<int>>\
    \ movable(2);\n    assert(movable.emplace_enqueue(0,std::make_unique<int>(33)));\n\
    \    const auto* p = movable.pushed_value(0);\n    assert(p && **p == 33 && movable.insert_dequeue(1)\
    \ && !movable.erase(0));\n    assert(movable.pushed_value(0) == p && movable.erase(1)\
    \ && movable.erase(0));\n}\n"
  code: "#include \"../daily/data-structure/RetroactiveQueue.hpp\"\n\n#include <cassert>\n\
    #include <deque>\n#include <limits>\n#include <memory>\n#include <optional>\n\
    #include <random>\n#include <vector>\n\nusing Queue = eez::daily::RetroactiveQueue<int>;\n\
    struct Edit { int kind = 0, value = 0; };\n\nstatic bool valid(const std::vector<Edit>&\
    \ a) {\n    std::deque<int> q;\n    for (const auto& e : a) {\n        if (e.kind\
    \ == 1) q.push_back(e.value);\n        if (e.kind == -1) {\n            if (q.empty())\
    \ return false;\n            q.pop_front();\n        }\n    }\n    return true;\n\
    }\nstatic void check(const Queue& q, const std::vector<Edit>& a) {\n    std::deque<std::size_t>\
    \ slots;\n    std::vector<std::optional<std::size_t>> matches(a.size());\n   \
    \ for (std::size_t t = 0; t <= a.size(); ++t) {\n        assert(q.size(t) == slots.size());\n\
    \        assert(!q.kth_slot(t, slots.size()));\n        assert(!q.kth_slot(t,\
    \ std::numeric_limits<std::size_t>::max()));\n        if (slots.empty()) {\n \
    \           assert(!q.front_slot(t) && !q.back_slot(t));\n        } else {\n \
    \           assert(q.front_slot(t) == slots.front());\n            assert(q.back_slot(t)\
    \ == slots.back());\n            for (std::size_t k = 0; k < slots.size(); ++k)\
    \ assert(q.kth_slot(t,k) == slots[k]);\n        }\n        if (t == a.size())\
    \ break;\n        assert(q.event(t) == (a[t].kind == 1 ? Queue::Event::enqueue\
    \ :\n            a[t].kind == -1 ? Queue::Event::dequeue : Queue::Event::empty));\n\
    \        if (a[t].kind == 1) {\n            assert(q.pushed_value(t) && *q.pushed_value(t)\
    \ == a[t].value);\n            slots.push_back(t);\n        } else {\n       \
    \     assert(!q.pushed_value(t));\n            if (a[t].kind == -1) {\n      \
    \          matches[t] = slots.front();\n                matches[slots.front()]\
    \ = t;\n                slots.pop_front();\n            }\n        }\n    }\n\
    \    for (std::size_t t = 0; t < a.size(); ++t) assert(q.matching_slot(t) == matches[t]);\n\
    }\nstatic void try_edit(Queue& q, std::vector<Edit>& a, std::size_t i, Edit e)\
    \ {\n    const auto old = a[i];\n    const bool compatible = e.kind == 0 ? old.kind\
    \ != 0 : old.kind == 0;\n    a[i] = e;\n    const bool accept = compatible &&\
    \ valid(a);\n    const bool actual = e.kind == 0 ? q.erase(i) :\n        e.kind\
    \ == 1 ? q.emplace_enqueue(i, e.value) : q.insert_dequeue(i);\n    assert(actual\
    \ == accept);\n    if (!accept) a[i] = old;\n}\nint main() {\n    check(Queue(0),\
    \ {});\n    bool bad = false;\n    try { Queue(0).insert_dequeue(0); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  try { (void)Queue(0).size(1); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n\n    constexpr int n = 8;\n    for (int code = 0; code\
    \ < 6561; ++code) {\n        std::vector<Edit> a(n);\n        int x = code;\n\
    \        for (int i = 0; i < n; ++i, x /= 3) a[i] = {x % 3 - 1, i % 2};\n    \
    \    if (!valid(a)) continue;\n        Queue q(n);\n        for (int i = 0; i\
    \ < n; ++i) {\n            if (a[i].kind == 1) assert(q.emplace_enqueue(i,a[i].value));\n\
    \            if (a[i].kind == -1) assert(q.insert_dequeue(i));\n        }\n  \
    \      check(q,a);\n        for (int i = 0; i < n; ++i) for (int kind = -1; kind\
    \ <= 1; ++kind) {\n            auto copyq = q;\n            auto copya = a;\n\
    \            try_edit(copyq,copya,i,{kind,42});\n            check(copyq,copya);\n\
    \        }\n    }\n    std::mt19937 rng(601987);\n    for (int trial = 0; trial\
    \ < 180; ++trial) {\n        const int m = 1 + rng()%61;\n        Queue q(m);\n\
    \        std::vector<Edit> a(m);\n        for (int s = 0; s < 1800; ++s) {\n \
    \           try_edit(q,a,rng()%m,{int(rng()%3)-1,int(rng()%5)});\n           \
    \ if (s%19 == 0) check(q,a);\n        }\n        check(q,a);\n    }\n    constexpr\
    \ std::size_t m = 100001;\n    Queue q(m);\n    for (std::size_t i = 0; i < m;\
    \ i += 2) assert(q.emplace_enqueue(i, 9));\n    for (std::size_t i = 1; i < m;\
    \ i += 2) assert(q.insert_dequeue(i));\n    for (std::size_t i = 0; i < m; ++i)\
    \ {\n        assert(q.size(i) == i%2);\n        if (i % 2 != 0) assert(q.front_slot(i)\
    \ == i-1);\n        else if (i+1 < m) assert(!q.erase(i));\n    }\n    assert(q.size(m)\
    \ == 1 && q.back_slot(m) == m-1);\n    eez::daily::RetroactiveQueue<std::unique_ptr<int>>\
    \ movable(2);\n    assert(movable.emplace_enqueue(0,std::make_unique<int>(33)));\n\
    \    const auto* p = movable.pushed_value(0);\n    assert(p && **p == 33 && movable.insert_dequeue(1)\
    \ && !movable.erase(0));\n    assert(movable.pushed_value(0) == p && movable.erase(1)\
    \ && movable.erase(0));\n}\n"
  dependsOn:
  - daily/data-structure/RetroactiveQueue.hpp
  isVerificationFile: false
  path: tests/daily_retroactive_queue.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_retroactive_queue.cpp
layout: document
redirect_from:
- /library/tests/daily_retroactive_queue.cpp
- /library/tests/daily_retroactive_queue.cpp.html
title: tests/daily_retroactive_queue.cpp
---
