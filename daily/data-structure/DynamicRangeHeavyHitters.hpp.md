---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_range_heavy_hitters.cpp
    title: tests/daily_dynamic_range_heavy_hitters.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeHeavyHitters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeHeavyHitters.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeHeavyHitters.hpp.html\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#line 9 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n#include <stdexcept>\n#line 12 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n\nnamespace eez::daily {\n\nclass DynamicRangeHeavyHitters {\npublic:\n    using\
    \ Key = std::int64_t;\n    using Mass = std::uint64_t;\n    struct Item {\n  \
    \      Key key;\n        Mass weight = 1;\n        friend bool operator==(const\
    \ Item&,const Item&) = default;\n    };\n    using Registration = std::pair<std::size_t,Key>;\n\
    \nprivate:\n    using Pos = RegisteredFenwick2D<Mass>;\n    using Id = Pos::Coord;\n\
    \    using Entry = std::pair<Id,Mass>;\n    struct Summary {\n        Mass total\
    \ = 0;\n        std::vector<Entry> votes;  // sorted by compressed key\n    };\n\
    \    std::vector<Item> items_;\n    std::vector<Key> keys_;\n    std::size_t limit_,\
    \ base_;\n    Pos positions_;\n    std::vector<Summary> tree_;\n\n    static std::size_t\
    \ capacity(std::size_t d) {\n        if (d < 2) throw std::invalid_argument(\"\
    heavy hitter denominator\");\n        return d-1;\n    }\n    static std::size_t\
    \ tree_base(std::size_t n) {\n        constexpr auto id_max = std::numeric_limits<Id>::max();\n\
    \        if (n > id_max) throw std::length_error(\"heavy hitter positions\");\n\
    \        std::size_t base = 1;\n        const auto max_base = std::vector<Summary>().max_size()/2;\n\
    \        while (base < n) {\n            if (base > max_base/2) throw std::length_error(\"\
    heavy hitter tree\");\n            base *= 2;\n        }\n        return base;\n\
    \    }\n    static std::vector<Key> make_keys(std::span<const Item> a,\n     \
    \                                 std::span<const Registration> allowed) {\n \
    \       std::vector<Key> keys;\n        for (const auto& x : a) keys.push_back(x.key);\n\
    \        for (auto [i,k] : allowed) {\n            if (i >= a.size()) throw std::out_of_range(\"\
    heavy hitter registered position\");\n            keys.push_back(k);\n       \
    \ }\n        std::sort(keys.begin(),keys.end());\n        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \        if (keys.size() > std::numeric_limits<Id>::max()) throw std::length_error(\"\
    heavy hitter keys\");\n        return keys;\n    }\n    Id code(Key key) const\
    \ {\n        return Id(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin());\n\
    \    }\n    std::vector<Pos::Point> support(std::span<const Registration> allowed)\
    \ const {\n        std::vector<Pos::Point> p;\n        for (std::size_t i = 0;\
    \ i < items_.size(); ++i) p.emplace_back(Id(i),code(items_[i].key));\n       \
    \ for (auto [i,k] : allowed) p.emplace_back(Id(i),code(k));\n        return p;\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"heavy hitter range\");\n    }\n \
    \   Mass frequency_id(std::size_t l,std::size_t r,Id key) const {\n        return\
    \ positions_.rectangle(Id(l),Id(r),key,key+1);\n    }\n    static Summary single(Id\
    \ key,Mass weight) {\n        if (!weight) return {};\n        return {weight,{{key,weight}}};\n\
    \    }\n    Summary combine(const Summary& a,const Summary& b) const {\n     \
    \   Summary s{a.total+b.total,{}};\n        s.votes.reserve(a.votes.size()+b.votes.size());\n\
    \        auto i = a.votes.begin(), j = b.votes.begin();\n        while (i != a.votes.end()\
    \ || j != b.votes.end()) {\n            if (j == b.votes.end() || (i != a.votes.end()\
    \ && i->first < j->first)) {\n                s.votes.push_back(*i++);\n     \
    \       } else if (i == a.votes.end() || j->first < i->first) {\n            \
    \    s.votes.push_back(*j++);\n            } else {\n                s.votes.emplace_back(i->first,i->second+j->second);\n\
    \                ++i; ++j;\n            }\n        }\n        if (s.votes.size()\
    \ > limit_) {\n            std::vector<Mass> sorted;\n            sorted.reserve(s.votes.size());\n\
    \            for (auto x : s.votes) sorted.push_back(x.second);\n            std::sort(sorted.begin(),sorted.end());\n\
    \            const auto cut = sorted[sorted.size()-limit_-1];\n            for\
    \ (auto& [k,w] : s.votes) w -= std::min(w,cut);\n            std::erase_if(s.votes,[](Entry\
    \ x) { return x.second == 0; });\n        }\n        return s;\n    }\n\npublic:\n\
    \    explicit DynamicRangeHeavyHitters(std::vector<Item> a,std::size_t max_denominator\
    \ = 2,\n                                      std::span<const Registration> allowed\
    \ = {})\n        : items_(std::move(a)), keys_(make_keys(items_,allowed)), limit_(capacity(max_denominator)),\n\
    \          base_(tree_base(items_.size())), positions_(support(allowed)), tree_(2*base_)\
    \ {\n        Mass total = 0;\n        for (std::size_t i = 0; i < items_.size();\
    \ ++i) {\n            const auto [key,w] = items_[i];\n            if (w > std::numeric_limits<Mass>::max()-total)\n\
    \                throw std::overflow_error(\"heavy hitter total mass\");\n   \
    \         total += w;\n            const auto k = code(key);\n            tree_[base_+i]\
    \ = single(k,w);\n            (void)positions_.add(Id(i),k,w);\n        }\n  \
    \      for (auto i = base_; i > 1;) { --i; tree_[i] = combine(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return items_.size(); }\n    Item get(std::size_t\
    \ i) const { return items_.at(i); }\n    Mass total(std::size_t l,std::size_t\
    \ r) const {\n        bounds(l,r);\n        return positions_.rectangle(Id(l),Id(r),0,Id(keys_.size()));\n\
    \    }\n    Mass frequency(std::size_t l,std::size_t r,Key key) const {\n    \
    \    bounds(l,r);\n        const auto k = code(key);\n        return k == Id(keys_.size())\
    \ || keys_[k] != key ? 0 : frequency_id(l,r,k);\n    }\n    bool set(std::size_t\
    \ i,Item item) {\n        const auto old = items_.at(i);\n        if (old == item)\
    \ return true;\n        if (item.weight > std::numeric_limits<Mass>::max()-(tree_[1].total-old.weight))\
    \ return false;\n        const auto k = code(item.key), j = code(old.key);\n \
    \       if (k == Id(keys_.size()) || keys_[k] != item.key) return false;\n   \
    \     if (!positions_.add(Id(i),k,0)) return false;\n\n        // Build the replacement\
    \ path before changing either index.\n        std::vector<std::pair<std::size_t,Summary>>\
    \ edits;\n        edits.emplace_back(base_+i,single(k,item.weight));\n       \
    \ for (auto p = (base_+i); p > 1; p /= 2) {\n            auto s = p%2 == 0 ? combine(edits.back().second,tree_[p+1])\n\
    \                               : combine(tree_[p-1],edits.back().second);\n \
    \           edits.emplace_back(p/2,std::move(s));\n        }\n        (void)positions_.add(Id(i),j,Mass{0}-old.weight);\n\
    \        (void)positions_.add(Id(i),k,item.weight);\n        for (auto& [p,s]\
    \ : edits) tree_[p] = std::move(s);\n        items_[i] = item;\n        return\
    \ true;\n    }\n    // Return keys with weight strictly greater than total(l,r)\
    \ / denominator.\n    std::vector<Item> frequent(std::size_t l,std::size_t r,std::size_t\
    \ denominator = 2) const {\n        bounds(l,r);\n        if (denominator < 2\
    \ || denominator-1 > limit_)\n            throw std::invalid_argument(\"heavy\
    \ hitter query denominator\");\n        const auto a = l,b = r;\n        Summary\
    \ s;\n        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {\n          \
    \  if (l%2) s = combine(s,tree_[l++]);\n            if (r%2) s = combine(s,tree_[--r]);\n\
    \        }\n        std::vector<Item> ans;\n        const auto floor = s.total/denominator;\n\
    \        for (auto [key,_] : s.votes) {\n            const auto actual = frequency_id(a,b,key);\n\
    \            if (actual > floor) ans.push_back({keys_[key],actual});\n       \
    \ }\n        return ans;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeHeavyHitters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeHeavyHitters.hpp.html\n\
    #include \"RegisteredFenwick2D.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicRangeHeavyHitters\
    \ {\npublic:\n    using Key = std::int64_t;\n    using Mass = std::uint64_t;\n\
    \    struct Item {\n        Key key;\n        Mass weight = 1;\n        friend\
    \ bool operator==(const Item&,const Item&) = default;\n    };\n    using Registration\
    \ = std::pair<std::size_t,Key>;\n\nprivate:\n    using Pos = RegisteredFenwick2D<Mass>;\n\
    \    using Id = Pos::Coord;\n    using Entry = std::pair<Id,Mass>;\n    struct\
    \ Summary {\n        Mass total = 0;\n        std::vector<Entry> votes;  // sorted\
    \ by compressed key\n    };\n    std::vector<Item> items_;\n    std::vector<Key>\
    \ keys_;\n    std::size_t limit_, base_;\n    Pos positions_;\n    std::vector<Summary>\
    \ tree_;\n\n    static std::size_t capacity(std::size_t d) {\n        if (d <\
    \ 2) throw std::invalid_argument(\"heavy hitter denominator\");\n        return\
    \ d-1;\n    }\n    static std::size_t tree_base(std::size_t n) {\n        constexpr\
    \ auto id_max = std::numeric_limits<Id>::max();\n        if (n > id_max) throw\
    \ std::length_error(\"heavy hitter positions\");\n        std::size_t base = 1;\n\
    \        const auto max_base = std::vector<Summary>().max_size()/2;\n        while\
    \ (base < n) {\n            if (base > max_base/2) throw std::length_error(\"\
    heavy hitter tree\");\n            base *= 2;\n        }\n        return base;\n\
    \    }\n    static std::vector<Key> make_keys(std::span<const Item> a,\n     \
    \                                 std::span<const Registration> allowed) {\n \
    \       std::vector<Key> keys;\n        for (const auto& x : a) keys.push_back(x.key);\n\
    \        for (auto [i,k] : allowed) {\n            if (i >= a.size()) throw std::out_of_range(\"\
    heavy hitter registered position\");\n            keys.push_back(k);\n       \
    \ }\n        std::sort(keys.begin(),keys.end());\n        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \        if (keys.size() > std::numeric_limits<Id>::max()) throw std::length_error(\"\
    heavy hitter keys\");\n        return keys;\n    }\n    Id code(Key key) const\
    \ {\n        return Id(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin());\n\
    \    }\n    std::vector<Pos::Point> support(std::span<const Registration> allowed)\
    \ const {\n        std::vector<Pos::Point> p;\n        for (std::size_t i = 0;\
    \ i < items_.size(); ++i) p.emplace_back(Id(i),code(items_[i].key));\n       \
    \ for (auto [i,k] : allowed) p.emplace_back(Id(i),code(k));\n        return p;\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"heavy hitter range\");\n    }\n \
    \   Mass frequency_id(std::size_t l,std::size_t r,Id key) const {\n        return\
    \ positions_.rectangle(Id(l),Id(r),key,key+1);\n    }\n    static Summary single(Id\
    \ key,Mass weight) {\n        if (!weight) return {};\n        return {weight,{{key,weight}}};\n\
    \    }\n    Summary combine(const Summary& a,const Summary& b) const {\n     \
    \   Summary s{a.total+b.total,{}};\n        s.votes.reserve(a.votes.size()+b.votes.size());\n\
    \        auto i = a.votes.begin(), j = b.votes.begin();\n        while (i != a.votes.end()\
    \ || j != b.votes.end()) {\n            if (j == b.votes.end() || (i != a.votes.end()\
    \ && i->first < j->first)) {\n                s.votes.push_back(*i++);\n     \
    \       } else if (i == a.votes.end() || j->first < i->first) {\n            \
    \    s.votes.push_back(*j++);\n            } else {\n                s.votes.emplace_back(i->first,i->second+j->second);\n\
    \                ++i; ++j;\n            }\n        }\n        if (s.votes.size()\
    \ > limit_) {\n            std::vector<Mass> sorted;\n            sorted.reserve(s.votes.size());\n\
    \            for (auto x : s.votes) sorted.push_back(x.second);\n            std::sort(sorted.begin(),sorted.end());\n\
    \            const auto cut = sorted[sorted.size()-limit_-1];\n            for\
    \ (auto& [k,w] : s.votes) w -= std::min(w,cut);\n            std::erase_if(s.votes,[](Entry\
    \ x) { return x.second == 0; });\n        }\n        return s;\n    }\n\npublic:\n\
    \    explicit DynamicRangeHeavyHitters(std::vector<Item> a,std::size_t max_denominator\
    \ = 2,\n                                      std::span<const Registration> allowed\
    \ = {})\n        : items_(std::move(a)), keys_(make_keys(items_,allowed)), limit_(capacity(max_denominator)),\n\
    \          base_(tree_base(items_.size())), positions_(support(allowed)), tree_(2*base_)\
    \ {\n        Mass total = 0;\n        for (std::size_t i = 0; i < items_.size();\
    \ ++i) {\n            const auto [key,w] = items_[i];\n            if (w > std::numeric_limits<Mass>::max()-total)\n\
    \                throw std::overflow_error(\"heavy hitter total mass\");\n   \
    \         total += w;\n            const auto k = code(key);\n            tree_[base_+i]\
    \ = single(k,w);\n            (void)positions_.add(Id(i),k,w);\n        }\n  \
    \      for (auto i = base_; i > 1;) { --i; tree_[i] = combine(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return items_.size(); }\n    Item get(std::size_t\
    \ i) const { return items_.at(i); }\n    Mass total(std::size_t l,std::size_t\
    \ r) const {\n        bounds(l,r);\n        return positions_.rectangle(Id(l),Id(r),0,Id(keys_.size()));\n\
    \    }\n    Mass frequency(std::size_t l,std::size_t r,Key key) const {\n    \
    \    bounds(l,r);\n        const auto k = code(key);\n        return k == Id(keys_.size())\
    \ || keys_[k] != key ? 0 : frequency_id(l,r,k);\n    }\n    bool set(std::size_t\
    \ i,Item item) {\n        const auto old = items_.at(i);\n        if (old == item)\
    \ return true;\n        if (item.weight > std::numeric_limits<Mass>::max()-(tree_[1].total-old.weight))\
    \ return false;\n        const auto k = code(item.key), j = code(old.key);\n \
    \       if (k == Id(keys_.size()) || keys_[k] != item.key) return false;\n   \
    \     if (!positions_.add(Id(i),k,0)) return false;\n\n        // Build the replacement\
    \ path before changing either index.\n        std::vector<std::pair<std::size_t,Summary>>\
    \ edits;\n        edits.emplace_back(base_+i,single(k,item.weight));\n       \
    \ for (auto p = (base_+i); p > 1; p /= 2) {\n            auto s = p%2 == 0 ? combine(edits.back().second,tree_[p+1])\n\
    \                               : combine(tree_[p-1],edits.back().second);\n \
    \           edits.emplace_back(p/2,std::move(s));\n        }\n        (void)positions_.add(Id(i),j,Mass{0}-old.weight);\n\
    \        (void)positions_.add(Id(i),k,item.weight);\n        for (auto& [p,s]\
    \ : edits) tree_[p] = std::move(s);\n        items_[i] = item;\n        return\
    \ true;\n    }\n    // Return keys with weight strictly greater than total(l,r)\
    \ / denominator.\n    std::vector<Item> frequent(std::size_t l,std::size_t r,std::size_t\
    \ denominator = 2) const {\n        bounds(l,r);\n        if (denominator < 2\
    \ || denominator-1 > limit_)\n            throw std::invalid_argument(\"heavy\
    \ hitter query denominator\");\n        const auto a = l,b = r;\n        Summary\
    \ s;\n        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {\n          \
    \  if (l%2) s = combine(s,tree_[l++]);\n            if (r%2) s = combine(s,tree_[--r]);\n\
    \        }\n        std::vector<Item> ans;\n        const auto floor = s.total/denominator;\n\
    \        for (auto [key,_] : s.votes) {\n            const auto actual = frequency_id(a,b,key);\n\
    \            if (actual > floor) ans.push_back({keys_[key],actual});\n       \
    \ }\n        return ans;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: daily/data-structure/DynamicRangeHeavyHitters.hpp
  requiredBy:
  - tests/daily_dynamic_range_heavy_hitters.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicRangeHeavyHitters.hpp
layout: document
title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\u983B\
  \u51FA\u5024"
---

各位置に値と非負の重みを持つ列が与えられる。
一点の値・重みの置換を処理しながら、区間 $[l,r)$ の総重みを $S$ としたとき、
区間内の重みの合計が $S/d$ を厳密に超える値をすべて求める。

各値の重みの合計も正確に返す。すべての重みが $1$ で $d=2$ なら、区間の過半数要素を求める。

## API

- `DynamicRangeHeavyHitters(items,max_denominator,allowed)`：初期列 `Item{key,weight}`、分母の上限 $D$、将来使う `{position,key}` を登録。重みの既定値は $1$、 $D$ の既定値は $2$。初期値は登録済み。
- `set(i,item)`：値と重みを置換する。未登録の位置・値の組、または列全体の総重みが型に収まらなくなる置換は、変更なしで `false`。
- `get(i)`、`size()`：現在の値・重みと列長。
- `total(l,r)`：区間の総重み。
- `frequency(l,r,key)`：指定値の重みの合計。区間内に存在しなければ $0$。
- `frequent(l,r,d)`：重みが総重みの $1/d$ を厳密に超える値と、その正確な合計重みを値の昇順で返す。分母を省略した場合は $d=2$。

$2\le d\le D$。区間の総重みが $0$ の場合、頻出値はない。
値は符号付き64ビット、重みは `uint64_t`。初期総重みも `uint64_t` に収まること。
位置・値の組だけを事前登録する。照会の区間や操作順、各重みは事前に登録しなくてよい。
同じ値・重みへの置換は成功として `true` を返す。範囲外の位置・不正な半開区間・分母範囲外は例外。

## 計算量

列長を $N$、初期値も含む登録組の入力件数（重複を含む）を $P$ とし、
$L_N=\log(N+1)$、$L_P=\log(P+1)$ とする。

- 構築：$O(ND\log(D+1)+P(L_N+L_P)+NL_NL_P)$。
- 一点置換：$O(D\log(D+1)L_N+L_NL_P)$。
- 重み合計・値別重み：$O(L_NL_P)$。
- 頻出値照会：$O(D\log(D+1)L_N+DL_NL_P)$。
- 領域：$O(ND+PL_N)$。

空列では構築・有効な照会ともに定数時間。非空列でも `frequent(l,l,d)` は定数時間。 $D$ が小さい場合向け。更新なし・重みなしで過半数だけを調べる場合は `RangeMajorityIndex` の方が簡潔。

## 仕組み

各節点で最多 $D-1$ 種の候補を保持する。二つの候補表を合成して種類数が超過すると、頻度の最も小さい側から削る。
一回の削減で、同じ値が失う重みの $D$ 倍以上の重みを表全体から捨てるため、真の重みが総重みの $1/D$ を超える値は候補から漏れない。
二次元 Fenwick 木で候補の真の重みを調べ、指定しきい値以下の候補を取り除く。

[LeetCode 1157](https://leetcode.com/problems/online-majority-element-in-subarray/) の過半数照会は、重みを $1$ とし、得られた過半数が指定回数以上か確認する場合に対応する。
