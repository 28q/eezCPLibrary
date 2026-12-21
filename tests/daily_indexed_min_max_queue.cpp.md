---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IndexedMinMaxQueue.hpp
    title: "ID \u3067\u66F4\u65B0\u3067\u304D\u308B\u4E21\u7AEF\u512A\u5148\u5EA6\u30AD\
      \u30E5\u30FC"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/IndexedMinMaxQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedMinMaxQueue.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class Less = std::less<>>\nclass IndexedMinMaxQueue {\npublic:\n    using\
    \ Id = std::size_t;\n\nprivate:\n    static constexpr Id missing_ = Id(-1);\n\
    \    struct Heap {\n        std::vector<Id> ids,pos;\n    };\n    std::vector<std::optional<Key>>\
    \ keys_;\n    [[no_unique_address]] Less less_;\n    std::array<Heap,2> heaps_;\n\
    \n    bool earlier(Id a,Id b,int side) const {\n        const auto& x = *keys_[a];\n\
    \        const auto& y = *keys_[b];\n        if (less_(x,y)) return side == 0;\n\
    \        if (less_(y,x)) return side == 1;\n        return a < b;\n    }\n   \
    \ static void swap_at(Heap& h,std::size_t a,std::size_t b) {\n        std::swap(h.ids[a],h.ids[b]);\n\
    \        h.pos[h.ids[a]] = a;\n        h.pos[h.ids[b]] = b;\n    }\n    void sink(Heap&\
    \ h,std::size_t i,int side) {\n        while (i < h.ids.size()/2) {\n        \
    \    auto c = 2*i+1;\n            if (c+1 < h.ids.size() && earlier(h.ids[c+1],h.ids[c],side))\
    \ ++c;\n            if (!earlier(h.ids[c],h.ids[i],side)) break;\n           \
    \ swap_at(h,c,i);\n            i = c;\n        }\n    }\n    void fix(Heap& h,std::size_t\
    \ i,int side) {\n        if (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side))\
    \ {\n            do {\n                const auto p = (i-1)/2;\n             \
    \   swap_at(h,i,p);\n                i = p;\n            } while (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side));\n\
    \        } else sink(h,i,side);\n    }\n    void initialize(bool build) {\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            h.ids.reserve(keys_.size());\n            h.pos.resize(keys_.size(),missing_);\n\
    \            if (!build) continue;\n            for (Id id = 0; id < keys_.size();\
    \ ++id) if (keys_[id]) {\n                h.pos[id] = h.ids.size();\n        \
    \        h.ids.push_back(id);\n            }\n            for (auto i = h.ids.size()/2;\
    \ i != 0;) sink(h,--i,side);\n        }\n    }\n    void unlink(Id id) {\n   \
    \     for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            const auto i = h.pos[id];\n            swap_at(h,i,h.ids.size()-1);\n\
    \            h.ids.pop_back();\n            h.pos[id] = missing_;\n          \
    \  if (i < h.ids.size()) fix(h,i,side);\n        }\n    }\n    std::optional<std::pair<Id,Key>>\
    \ pop(int side) {\n        if (empty()) return std::nullopt;\n        const auto\
    \ id = heaps_[side].ids.front();\n        unlink(id);\n        std::optional<std::pair<Id,Key>>\
    \ result(std::in_place,id,std::move(*keys_[id]));\n        keys_[id].reset();\n\
    \        return result;\n    }\n\npublic:\n    explicit IndexedMinMaxQueue(std::size_t\
    \ capacity,Less less = {})\n        : keys_(capacity),less_(std::move(less)) {\
    \ initialize(false); }\n    explicit IndexedMinMaxQueue(std::vector<std::optional<Key>>\
    \ items,Less less = {})\n        : keys_(std::move(items)),less_(std::move(less))\
    \ { initialize(true); }\n\n    std::size_t capacity() const { return keys_.size();\
    \ }\n    std::size_t size() const { return heaps_[0].ids.size(); }\n    bool empty()\
    \ const { return size() == 0; }\n    const std::optional<Key>& get(Id id) const\
    \ { return keys_.at(id); }\n    bool contains(Id id) const { return get(id).has_value();\
    \ }\n\n    void set(Id id,Key key) {\n        auto& old = keys_.at(id);\n    \
    \    const bool present = old.has_value();\n        old = std::move(key);\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            if (!present) {\n                h.pos[id] = h.ids.size();\n    \
    \            h.ids.push_back(id);\n            }\n            fix(h,h.pos[id],side);\n\
    \        }\n    }\n    bool erase(Id id) {\n        if (!contains(id)) return\
    \ false;\n        unlink(id);\n        keys_[id].reset();\n        return true;\n\
    \    }\n    std::optional<Key> extract(Id id) {\n        if (!contains(id)) return\
    \ std::nullopt;\n        unlink(id);\n        auto key = std::move(keys_[id]);\n\
    \        keys_[id].reset();\n        return key;\n    }\n    std::optional<Id>\
    \ min_id() const {\n        if (empty()) return std::nullopt;\n        return\
    \ heaps_[0].ids.front();\n    }\n    std::optional<Id> max_id() const {\n    \
    \    if (empty()) return std::nullopt;\n        return heaps_[1].ids.front();\n\
    \    }\n    std::optional<std::pair<Id,Key>> pop_min() { return pop(0); }\n  \
    \  std::optional<std::pair<Id,Key>> pop_max() { return pop(1); }\n};\n\n}  //\
    \ namespace eez::daily\n#line 2 \"tests/daily_indexed_min_max_queue.cpp\"\n\n\
    #include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <memory>\n#line 10 \"tests/daily_indexed_min_max_queue.cpp\"\
    \n#include <stdexcept>\n#include <random>\n#line 13 \"tests/daily_indexed_min_max_queue.cpp\"\
    \n\nusing V = std::int64_t;\ntemplate<class Less>\nstatic void random_case(Less\
    \ less,unsigned seed) {\n    using Q = eez::daily::IndexedMinMaxQueue<V,Less>;\n\
    \    std::mt19937_64 rng(seed);\n    const V specials[] = {std::numeric_limits<V>::min(),-2,0,0,0,1,2,std::numeric_limits<V>::max()};\n\
    \    for (int t = 0; t < 185; ++t) {\n        const auto n = 1+rng()%170;\n  \
    \      std::vector<std::optional<V>> init(n);\n        std::map<std::size_t,V>\
    \ a;\n        for (std::size_t i = 0; i < n; ++i) {\n            if (rng()%3)\
    \ init[i] = a[i] = specials[rng()%8];\n        }\n        Q q(init,less);\n  \
    \      assert(q.capacity() == n);\n        for (int step = 0; step < 1300; ++step)\
    \ {\n            std::optional<std::size_t> mn,mx;\n            for (auto [i,x]\
    \ : a) {\n                if (!mn || less(x,a.at(*mn))) mn = i;\n            \
    \    if (!mx || less(a.at(*mx),x)) mx = i;\n            }\n            assert(q.min_id()\
    \ == mn && q.max_id() == mx && q.size() == a.size());\n            assert(q.empty()\
    \ == a.empty());\n            const auto id = rng()%n;\n            const auto\
    \ p = a.find(id);\n            assert(q.contains(id) == (p != a.end()));\n   \
    \         if (p != a.end()) assert(q.get(id) == p->second);\n            switch\
    \ (rng()%7) {\n            case 0:\n            case 1:\n            case 2: {\n\
    \                const auto x = specials[rng()%8];\n                q.set(id,x);\n\
    \                a[id] = x;\n                break;\n            }\n         \
    \   case 3:\n                assert(q.erase(id) == (a.erase(id) != 0));\n    \
    \            break;\n            case 4: {\n                const auto v = q.extract(id);\n\
    \                if (p == a.end()) assert(!v);\n                else { assert(v\
    \ == p->second); a.erase(p); }\n                break;\n            }\n      \
    \      case 5: {\n                const auto v = q.pop_min();\n              \
    \  if (!mn) assert(!v);\n                else { assert(v && v->first == mn &&\
    \ v->second == a.at(*mn)); a.erase(*mn); }\n                break;\n         \
    \   }\n            case 6: {\n                const auto v = q.pop_max();\n  \
    \              if (!mx) assert(!v);\n                else { assert(v && v->first\
    \ == mx && v->second == a.at(*mx)); a.erase(*mx); }\n                break;\n\
    \            }\n            }\n        }\n    }\n}\nint main() {\n    using Q\
    \ = eez::daily::IndexedMinMaxQueue<int>;\n    Q empty(0);\n    assert(empty.empty()\
    \ && !empty.min_id() && !empty.max_id() && !empty.pop_min() && !empty.pop_max());\n\
    \    bool bad = false;\n    try { empty.set(0,1); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    random_case(std::less<>{},13);\n    random_case(std::greater<>{},8119);\n\
    \    random_case([](V a,V b){return (a>0)<(b>0);},40398);\n    const auto cmp=[](const\
    \ std::unique_ptr<int>& a,const std::unique_ptr<int>& b){return *a<*b;};\n   \
    \ eez::daily::IndexedMinMaxQueue<std::unique_ptr<int>,decltype(cmp)> move_only(4,cmp);\n\
    \    move_only.set(3,std::make_unique<int>(1));\n    move_only.set(1,std::make_unique<int>(2));\n\
    \    move_only.set(1,std::make_unique<int>(1));\n    assert(move_only.min_id()==1\
    \ && move_only.max_id()==1);\n    auto got=move_only.pop_min();\n    assert(got\
    \ && got->first==1 && *got->second==1);\n    auto last=move_only.extract(3);\n\
    \    assert(last && **last==1 && move_only.empty());\n\n    constexpr std::size_t\
    \ n=250000;\n    std::vector<std::optional<int>> init(n);\n    for (std::size_t\
    \ i=0;i<n;++i) init[i]=n-i;\n    Q big(std::move(init));\n    assert(big.min_id()==n-1\
    \ && big.max_id()==0);\n    for (std::size_t i=0;i<n/2;++i) {\n        assert(big.pop_min()->first==n-1-i);\n\
    \        assert(big.pop_max()->first==i);\n    }\n    assert(big.empty());\n}\n"
  code: "#include \"../daily/data-structure/IndexedMinMaxQueue.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <memory>\n#include <optional>\n#include <stdexcept>\n#include <random>\n#include\
    \ <vector>\n\nusing V = std::int64_t;\ntemplate<class Less>\nstatic void random_case(Less\
    \ less,unsigned seed) {\n    using Q = eez::daily::IndexedMinMaxQueue<V,Less>;\n\
    \    std::mt19937_64 rng(seed);\n    const V specials[] = {std::numeric_limits<V>::min(),-2,0,0,0,1,2,std::numeric_limits<V>::max()};\n\
    \    for (int t = 0; t < 185; ++t) {\n        const auto n = 1+rng()%170;\n  \
    \      std::vector<std::optional<V>> init(n);\n        std::map<std::size_t,V>\
    \ a;\n        for (std::size_t i = 0; i < n; ++i) {\n            if (rng()%3)\
    \ init[i] = a[i] = specials[rng()%8];\n        }\n        Q q(init,less);\n  \
    \      assert(q.capacity() == n);\n        for (int step = 0; step < 1300; ++step)\
    \ {\n            std::optional<std::size_t> mn,mx;\n            for (auto [i,x]\
    \ : a) {\n                if (!mn || less(x,a.at(*mn))) mn = i;\n            \
    \    if (!mx || less(a.at(*mx),x)) mx = i;\n            }\n            assert(q.min_id()\
    \ == mn && q.max_id() == mx && q.size() == a.size());\n            assert(q.empty()\
    \ == a.empty());\n            const auto id = rng()%n;\n            const auto\
    \ p = a.find(id);\n            assert(q.contains(id) == (p != a.end()));\n   \
    \         if (p != a.end()) assert(q.get(id) == p->second);\n            switch\
    \ (rng()%7) {\n            case 0:\n            case 1:\n            case 2: {\n\
    \                const auto x = specials[rng()%8];\n                q.set(id,x);\n\
    \                a[id] = x;\n                break;\n            }\n         \
    \   case 3:\n                assert(q.erase(id) == (a.erase(id) != 0));\n    \
    \            break;\n            case 4: {\n                const auto v = q.extract(id);\n\
    \                if (p == a.end()) assert(!v);\n                else { assert(v\
    \ == p->second); a.erase(p); }\n                break;\n            }\n      \
    \      case 5: {\n                const auto v = q.pop_min();\n              \
    \  if (!mn) assert(!v);\n                else { assert(v && v->first == mn &&\
    \ v->second == a.at(*mn)); a.erase(*mn); }\n                break;\n         \
    \   }\n            case 6: {\n                const auto v = q.pop_max();\n  \
    \              if (!mx) assert(!v);\n                else { assert(v && v->first\
    \ == mx && v->second == a.at(*mx)); a.erase(*mx); }\n                break;\n\
    \            }\n            }\n        }\n    }\n}\nint main() {\n    using Q\
    \ = eez::daily::IndexedMinMaxQueue<int>;\n    Q empty(0);\n    assert(empty.empty()\
    \ && !empty.min_id() && !empty.max_id() && !empty.pop_min() && !empty.pop_max());\n\
    \    bool bad = false;\n    try { empty.set(0,1); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    random_case(std::less<>{},13);\n    random_case(std::greater<>{},8119);\n\
    \    random_case([](V a,V b){return (a>0)<(b>0);},40398);\n    const auto cmp=[](const\
    \ std::unique_ptr<int>& a,const std::unique_ptr<int>& b){return *a<*b;};\n   \
    \ eez::daily::IndexedMinMaxQueue<std::unique_ptr<int>,decltype(cmp)> move_only(4,cmp);\n\
    \    move_only.set(3,std::make_unique<int>(1));\n    move_only.set(1,std::make_unique<int>(2));\n\
    \    move_only.set(1,std::make_unique<int>(1));\n    assert(move_only.min_id()==1\
    \ && move_only.max_id()==1);\n    auto got=move_only.pop_min();\n    assert(got\
    \ && got->first==1 && *got->second==1);\n    auto last=move_only.extract(3);\n\
    \    assert(last && **last==1 && move_only.empty());\n\n    constexpr std::size_t\
    \ n=250000;\n    std::vector<std::optional<int>> init(n);\n    for (std::size_t\
    \ i=0;i<n;++i) init[i]=n-i;\n    Q big(std::move(init));\n    assert(big.min_id()==n-1\
    \ && big.max_id()==0);\n    for (std::size_t i=0;i<n/2;++i) {\n        assert(big.pop_min()->first==n-1-i);\n\
    \        assert(big.pop_max()->first==i);\n    }\n    assert(big.empty());\n}\n"
  dependsOn:
  - daily/data-structure/IndexedMinMaxQueue.hpp
  isVerificationFile: false
  path: tests/daily_indexed_min_max_queue.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_indexed_min_max_queue.cpp
layout: document
redirect_from:
- /library/tests/daily_indexed_min_max_queue.cpp
- /library/tests/daily_indexed_min_max_queue.cpp.html
title: tests/daily_indexed_min_max_queue.cpp
---
