---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_inversion_edits.cpp
    title: benchmarks/sparse_inversion_edits.cpp
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  - icon: ':warning:'
    path: tests/fast_sparse_inversion_edit_index.cpp
    title: tests/fast_sparse_inversion_edit_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicInversionCount.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicInversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/data-structure/DynamicInversionCount.hpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#line 13 \"daily/data-structure/DynamicInversionCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Key,class Less = std::less<Key>>\n\
    class DynamicInversionCount {\n    using S=std::size_t;\n    using I=long long;\n\
    \    using Table=RegisteredFenwick2D<I>;\n    std::vector<Key> keys_;\n    std::vector<I>\
    \ current_;\n    std::vector<std::vector<I>> allowed_;\n    std::optional<Table>\
    \ table_;\n    I total_=0;\n    [[no_unique_address]] Less less_;\n\n    I rank(const\
    \ Key& x) const {\n        return static_cast<I>(std::lower_bound(keys_.begin(),keys_.end(),x,less_)-keys_.begin());\n\
    \    }\n    void index(S i) const { if(i>=current_.size())throw std::out_of_range(\"\
    DynamicInversionCount index\"); }\n    // Earlier keys strictly greater, and later\
    \ keys strictly less.\n    I contribution(S i,I key) const {\n        const auto\
    \ x=static_cast<I>(i), n=static_cast<I>(current_.size()), k=static_cast<I>(keys_.size());\n\
    \        return (table_->prefix(x,k)-table_->prefix(x,key+1))\n              +(table_->prefix(n,key)-table_->prefix(x+1,key));\n\
    \    }\n\npublic:\n    using Candidate=std::pair<S,Key>;\n    DynamicInversionCount(const\
    \ std::vector<Key>& initial,const std::vector<Candidate>& candidates,\n      \
    \                    Less less={})\n        : keys_(initial), current_(initial.size()),\
    \ allowed_(initial.size()), less_(std::move(less)) {\n        if (initial.size()>static_cast<S>(std::numeric_limits<int>::max())\
    \ ||\n            candidates.size()>static_cast<S>(std::numeric_limits<int>::max())-initial.size())\n\
    \            throw std::length_error(\"DynamicInversionCount size\");\n      \
    \  for(const auto& [i,key]:candidates){index(i);keys_.push_back(key);}\n     \
    \   std::stable_sort(keys_.begin(),keys_.end(),less_);\n        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const\
    \ Key& a,const Key& b){\n            return !less_(a,b)&&!less_(b,a);\n      \
    \  }),keys_.end());\n        for(S i=0;i<initial.size();++i) allowed_[i].push_back(current_[i]=rank(initial[i]));\n\
    \        for(const auto& [i,key]:candidates)allowed_[i].push_back(rank(key));\n\
    \        std::vector<typename Table::Point> points;\n        points.reserve(initial.size()+candidates.size());\n\
    \        for(S i=0;i<allowed_.size();++i){\n            auto& row=allowed_[i];\n\
    \            std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \            for(auto x:row)points.emplace_back(static_cast<I>(i),x);\n      \
    \  }\n        table_.emplace(points);\n        for(S i=0;i<current_.size();++i){\n\
    \            total_+=contribution(i,current_[i]);\n            table_->add(static_cast<I>(i),current_[i],1);\n\
    \        }\n    }\n    S size() const { return current_.size(); }\n    std::int64_t\
    \ count() const { return total_; }\n    std::int64_t incident(S i) const { index(i);return\
    \ contribution(i,current_[i]); }\n    typename std::vector<Key>::const_reference\
    \ get(S i) const { index(i);return keys_[current_[i]]; }\n    bool set(S i,const\
    \ Key& value) {\n        index(i);\n        const auto k=rank(value);\n      \
    \  if (static_cast<S>(k)==keys_.size() || less_(value,keys_[k]) ||\n         \
    \   !std::binary_search(allowed_[i].begin(),allowed_[i].end(),k)) return false;\n\
    \        const I old=current_[i],x=static_cast<I>(i);\n        if(old==k)return\
    \ true;\n        total_-=contribution(i,old);\n        table_->add(x,old,-1);\n\
    \        total_+=contribution(i,k);\n        table_->add(x,k,1);\n        current_[i]=k;\n\
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicInversionCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html\n\
    #include \"RegisteredFenwick2D.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key,class Less = std::less<Key>>\nclass DynamicInversionCount\
    \ {\n    using S=std::size_t;\n    using I=long long;\n    using Table=RegisteredFenwick2D<I>;\n\
    \    std::vector<Key> keys_;\n    std::vector<I> current_;\n    std::vector<std::vector<I>>\
    \ allowed_;\n    std::optional<Table> table_;\n    I total_=0;\n    [[no_unique_address]]\
    \ Less less_;\n\n    I rank(const Key& x) const {\n        return static_cast<I>(std::lower_bound(keys_.begin(),keys_.end(),x,less_)-keys_.begin());\n\
    \    }\n    void index(S i) const { if(i>=current_.size())throw std::out_of_range(\"\
    DynamicInversionCount index\"); }\n    // Earlier keys strictly greater, and later\
    \ keys strictly less.\n    I contribution(S i,I key) const {\n        const auto\
    \ x=static_cast<I>(i), n=static_cast<I>(current_.size()), k=static_cast<I>(keys_.size());\n\
    \        return (table_->prefix(x,k)-table_->prefix(x,key+1))\n              +(table_->prefix(n,key)-table_->prefix(x+1,key));\n\
    \    }\n\npublic:\n    using Candidate=std::pair<S,Key>;\n    DynamicInversionCount(const\
    \ std::vector<Key>& initial,const std::vector<Candidate>& candidates,\n      \
    \                    Less less={})\n        : keys_(initial), current_(initial.size()),\
    \ allowed_(initial.size()), less_(std::move(less)) {\n        if (initial.size()>static_cast<S>(std::numeric_limits<int>::max())\
    \ ||\n            candidates.size()>static_cast<S>(std::numeric_limits<int>::max())-initial.size())\n\
    \            throw std::length_error(\"DynamicInversionCount size\");\n      \
    \  for(const auto& [i,key]:candidates){index(i);keys_.push_back(key);}\n     \
    \   std::stable_sort(keys_.begin(),keys_.end(),less_);\n        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const\
    \ Key& a,const Key& b){\n            return !less_(a,b)&&!less_(b,a);\n      \
    \  }),keys_.end());\n        for(S i=0;i<initial.size();++i) allowed_[i].push_back(current_[i]=rank(initial[i]));\n\
    \        for(const auto& [i,key]:candidates)allowed_[i].push_back(rank(key));\n\
    \        std::vector<typename Table::Point> points;\n        points.reserve(initial.size()+candidates.size());\n\
    \        for(S i=0;i<allowed_.size();++i){\n            auto& row=allowed_[i];\n\
    \            std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \            for(auto x:row)points.emplace_back(static_cast<I>(i),x);\n      \
    \  }\n        table_.emplace(points);\n        for(S i=0;i<current_.size();++i){\n\
    \            total_+=contribution(i,current_[i]);\n            table_->add(static_cast<I>(i),current_[i],1);\n\
    \        }\n    }\n    S size() const { return current_.size(); }\n    std::int64_t\
    \ count() const { return total_; }\n    std::int64_t incident(S i) const { index(i);return\
    \ contribution(i,current_[i]); }\n    typename std::vector<Key>::const_reference\
    \ get(S i) const { index(i);return keys_[current_[i]]; }\n    bool set(S i,const\
    \ Key& value) {\n        index(i);\n        const auto k=rank(value);\n      \
    \  if (static_cast<S>(k)==keys_.size() || less_(value,keys_[k]) ||\n         \
    \   !std::binary_search(allowed_[i].begin(),allowed_[i].end(),k)) return false;\n\
    \        const I old=current_[i],x=static_cast<I>(i);\n        if(old==k)return\
    \ true;\n        total_-=contribution(i,old);\n        table_->add(x,old,-1);\n\
    \        total_+=contribution(i,k);\n        table_->add(x,k,1);\n        current_[i]=k;\n\
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: daily/data-structure/DynamicInversionCount.hpp
  requiredBy:
  - benchmarks/sparse_inversion_edits.cpp
  - tests/daily_rank_inversion_rectangle.cpp
  - tests/fast_sparse_inversion_edit_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicInversionCount.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u5168\u8EE2\u5012\u6570"
---

初期数列と各位置で代入され得る値の候補が与えられる。点代入と照会に対し、全体の転倒数や指定位置を端点とする転倒数を求める。

## API

- `DynamicInversionCount(initial,candidates,less)`：初期配列と `{index,key}` の追加候補列を渡す。初期値は各位置に自動登録する。
- `set(i,x)`：位置 $i$ に $x$ を代入する。その位置に比較同値な値が登録されていなければ、変更なしで `false`。同じ値の再代入は `true`。
- `count()`：全転倒数。`incident(i)`：端点が $i$ の転倒数。
- `get(i)`：現在キーの比較同値類の代表。初期配列を候補列より先に並べ、各同値類で最初の値を使う。
  返るのは内部の値への読み取り専用の参照（`vector<bool>` は値）。代入したオブジェクトそのものではない。
- `size()`：配列長。添字は 0 始まり。不正な候補や操作の添字は `std::out_of_range`。

前の値より後ろの値が `less` の順序で厳密に小さい位置対だけを数える。比較器は狭義弱順序とし、同値は数えない。
更新・照会を到着順で処理する。入力の初期値数と候補数の合計が `INT_MAX` を超えると `std::length_error`。転倒数は `int64_t` で返す。

## 計算量

重複を含む初期値と候補の総数を $P$、$L=\log(P+2)$ とする。構築 $O(PL^2)$、点代入と端点寄与の取得 $O(L^2)$、全体と点取得 $O(1)$、領域 $O(PL)$。未登録または比較同値への点代入では二次元 Fenwick 木を更新せず $O(L)$。$P=0$ の構築・領域は定数。
