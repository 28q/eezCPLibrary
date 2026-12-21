---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_interval_threshold_index.cpp
    title: tests/daily_online_interval_threshold_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalThresholdIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalThresholdIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineIntervalThresholdIndex.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalThresholdIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dynamic\
    \ multiset of half-open intervals in [0,n), with no coordinate\n// registration.\
    \ Removal matches previously inserted endpoints.\nclass OnlineIntervalThresholdIndex\
    \ {\npublic:\n    using Index=std::uint64_t;\n    using Count=std::uint64_t;\n\
    \    struct Stats {\n        Index covered=0;\n        Count minimum=0,maximum=0;\n\
    \        bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using\
    \ Id=std::uint32_t;\n    struct Node {\n        Count own=0,min=0,max=0;\n   \
    \     Index covered=0;\n        Id left=0,right=0;\n    };\n    Index n_;\n  \
    \  Count size_=0;\n    Id root_=0;\n    std::map<std::pair<Index,Index>,Count>\
    \ active_;\n    std::deque<Node> pool_{Node{}};\n    std::vector<Id> free_;\n\n\
    \    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    interval threshold range\");\n    }\n    Id take() {\n        if (!free_.empty())\
    \ {\n            auto p=free_.back();\n            free_.pop_back();\n       \
    \     pool_[p]=Node{};\n            return p;\n        }\n        if (pool_.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"interval threshold arena\");\n        const auto p=static_cast<Id>(pool_.size());\n\
    \        pool_.emplace_back();\n        return p;\n    }\n    Id update(Id p,Index\
    \ a,Index b,Index l,Index r,Count amount,bool add) {\n        if (!p) p=take();\n\
    \        auto& node=pool_[p];\n        if (l<=a && b<=r) {\n            if (add)\
    \ node.own+=amount; else node.own-=amount;\n        } else {\n            const\
    \ auto m=a+(b-a)/2;\n            if (l<m) node.left=update(node.left,a,m,l,r,amount,add);\n\
    \            if (m<r) node.right=update(node.right,m,b,l,r,amount,add);\n    \
    \    }\n        if (!node.own && !node.left && !node.right) { free_.push_back(p);\
    \ return 0; }\n        const auto& x=pool_[node.left];\n        const auto& y=pool_[node.right];\n\
    \        node.min=node.own+std::min(x.min,y.min);\n        node.max=node.own+std::max(x.max,y.max);\n\
    \        node.covered=node.own?b-a:x.covered+y.covered;\n        return p;\n \
    \   }\n    Stats query(Id p,Index a,Index b,Index l,Index r,Count inherited) const\
    \ {\n        const auto& n=pool_[p];\n        if (l<=a && b<=r) return {inherited?b-a:n.covered,inherited+n.min,inherited+n.max};\n\
    \        if (n.min==n.max) {\n            const auto v=inherited+n.min;\n    \
    \        return {v?std::min(b,r)-std::max(a,l):0,v,v};\n        }\n        const\
    \ auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (r<=m) return query(n.left,a,m,l,r,inherited);\n\
    \        if (m<=l) return query(n.right,m,b,l,r,inherited);\n        const auto\
    \ x=query(n.left,a,m,l,m,inherited),y=query(n.right,m,b,m,r,inherited);\n    \
    \    return {x.covered+y.covered,std::min(x.minimum,y.minimum),std::max(x.maximum,y.maximum)};\n\
    \    }\n    std::optional<Index> first(Id p,Index a,Index b,Index l,Index r,Count\
    \ inherited,Count threshold,bool high) const {\n        if (r<=a || b<=l) return\
    \ std::nullopt;\n        const auto& n=pool_[p];\n        if (high?inherited+n.max<threshold:inherited+n.min>=threshold)\
    \ return std::nullopt;\n        if (n.min==n.max) return std::max(a,l);\n    \
    \    const auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (auto x=first(n.left,a,m,l,r,inherited,threshold,high))\
    \ return x;\n        return first(n.right,m,b,l,r,inherited,threshold,high);\n\
    \    }\npublic:\n    explicit OnlineIntervalThresholdIndex(Index n):n_(n) {}\n\
    \    Index domain_size() const { return n_; }\n    Count size() const { return\
    \ size_; }\n    std::size_t live_nodes() const { return pool_.size()-1-free_.size();\
    \ }\n    std::size_t allocated_nodes() const { return pool_.size()-1; }\n\n  \
    \  void insert(Index l,Index r,Count amount=1) {\n        check(l,r);\n      \
    \  if (l==r || !amount) return;\n        if (amount>std::numeric_limits<Count>::max()-size_)\
    \ throw std::overflow_error(\"interval multiplicity\");\n        root_=update(root_,0,n_,l,r,amount,true);\n\
    \        active_[{l,r}]+=amount;\n        size_+=amount;\n    }\n    bool erase(Index\
    \ l,Index r,Count amount=1) {\n        check(l,r);\n        if (!amount) return\
    \ true;\n        auto it=active_.find({l,r});\n        if (it==active_.end() ||\
    \ it->second<amount) return false;\n        root_=update(root_,0,n_,l,r,amount,false);\n\
    \        if (!(it->second-=amount)) active_.erase(it);\n        size_-=amount;\n\
    \        return true;\n    }\n    Count multiplicity(Index l,Index r) const {\n\
    \        check(l,r);\n        const auto it=active_.find({l,r});\n        return\
    \ it==active_.end()?0:it->second;\n    }\n    Stats all() const {\n        const\
    \ auto& n=pool_[root_];\n        return {n.covered,n.min,n.max};\n    }\n    Stats\
    \ query(Index l,Index r) const {\n        check(l,r);\n        return l==r?Stats{}:query(root_,0,n_,l,r,0);\n\
    \    }\n    Count coverage(Index x) const {\n        if (x>=n_) throw std::out_of_range(\"\
    interval threshold point\");\n        return query(root_,0,n_,x,x+1,0).maximum;\n\
    \    }\n    std::optional<Index> first_at_least(Index l,Index r,Count x) const\
    \ {\n        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,true);\n\
    \    }\n    std::optional<Index> first_below(Index l,Index r,Count x) const {\n\
    \        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,false);\n\
    \    }\n    std::optional<Index> kth_covered(Index k) const {\n        auto p=root_;\n\
    \        if (k>=pool_[p].covered) return std::nullopt;\n        Index a=0,b=n_;\n\
    \        for (;;) {\n            const auto& node=pool_[p];\n            if (node.own)\
    \ return a+k;\n            const auto m=a+(b-a)/2,left=pool_[node.left].covered;\n\
    \            if (k<left) { b=m; p=node.left; }\n            else { a=m; k-=left;\
    \ p=node.right; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineIntervalThresholdIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalThresholdIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dynamic\
    \ multiset of half-open intervals in [0,n), with no coordinate\n// registration.\
    \ Removal matches previously inserted endpoints.\nclass OnlineIntervalThresholdIndex\
    \ {\npublic:\n    using Index=std::uint64_t;\n    using Count=std::uint64_t;\n\
    \    struct Stats {\n        Index covered=0;\n        Count minimum=0,maximum=0;\n\
    \        bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using\
    \ Id=std::uint32_t;\n    struct Node {\n        Count own=0,min=0,max=0;\n   \
    \     Index covered=0;\n        Id left=0,right=0;\n    };\n    Index n_;\n  \
    \  Count size_=0;\n    Id root_=0;\n    std::map<std::pair<Index,Index>,Count>\
    \ active_;\n    std::deque<Node> pool_{Node{}};\n    std::vector<Id> free_;\n\n\
    \    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    interval threshold range\");\n    }\n    Id take() {\n        if (!free_.empty())\
    \ {\n            auto p=free_.back();\n            free_.pop_back();\n       \
    \     pool_[p]=Node{};\n            return p;\n        }\n        if (pool_.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"interval threshold arena\");\n        const auto p=static_cast<Id>(pool_.size());\n\
    \        pool_.emplace_back();\n        return p;\n    }\n    Id update(Id p,Index\
    \ a,Index b,Index l,Index r,Count amount,bool add) {\n        if (!p) p=take();\n\
    \        auto& node=pool_[p];\n        if (l<=a && b<=r) {\n            if (add)\
    \ node.own+=amount; else node.own-=amount;\n        } else {\n            const\
    \ auto m=a+(b-a)/2;\n            if (l<m) node.left=update(node.left,a,m,l,r,amount,add);\n\
    \            if (m<r) node.right=update(node.right,m,b,l,r,amount,add);\n    \
    \    }\n        if (!node.own && !node.left && !node.right) { free_.push_back(p);\
    \ return 0; }\n        const auto& x=pool_[node.left];\n        const auto& y=pool_[node.right];\n\
    \        node.min=node.own+std::min(x.min,y.min);\n        node.max=node.own+std::max(x.max,y.max);\n\
    \        node.covered=node.own?b-a:x.covered+y.covered;\n        return p;\n \
    \   }\n    Stats query(Id p,Index a,Index b,Index l,Index r,Count inherited) const\
    \ {\n        const auto& n=pool_[p];\n        if (l<=a && b<=r) return {inherited?b-a:n.covered,inherited+n.min,inherited+n.max};\n\
    \        if (n.min==n.max) {\n            const auto v=inherited+n.min;\n    \
    \        return {v?std::min(b,r)-std::max(a,l):0,v,v};\n        }\n        const\
    \ auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (r<=m) return query(n.left,a,m,l,r,inherited);\n\
    \        if (m<=l) return query(n.right,m,b,l,r,inherited);\n        const auto\
    \ x=query(n.left,a,m,l,m,inherited),y=query(n.right,m,b,m,r,inherited);\n    \
    \    return {x.covered+y.covered,std::min(x.minimum,y.minimum),std::max(x.maximum,y.maximum)};\n\
    \    }\n    std::optional<Index> first(Id p,Index a,Index b,Index l,Index r,Count\
    \ inherited,Count threshold,bool high) const {\n        if (r<=a || b<=l) return\
    \ std::nullopt;\n        const auto& n=pool_[p];\n        if (high?inherited+n.max<threshold:inherited+n.min>=threshold)\
    \ return std::nullopt;\n        if (n.min==n.max) return std::max(a,l);\n    \
    \    const auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (auto x=first(n.left,a,m,l,r,inherited,threshold,high))\
    \ return x;\n        return first(n.right,m,b,l,r,inherited,threshold,high);\n\
    \    }\npublic:\n    explicit OnlineIntervalThresholdIndex(Index n):n_(n) {}\n\
    \    Index domain_size() const { return n_; }\n    Count size() const { return\
    \ size_; }\n    std::size_t live_nodes() const { return pool_.size()-1-free_.size();\
    \ }\n    std::size_t allocated_nodes() const { return pool_.size()-1; }\n\n  \
    \  void insert(Index l,Index r,Count amount=1) {\n        check(l,r);\n      \
    \  if (l==r || !amount) return;\n        if (amount>std::numeric_limits<Count>::max()-size_)\
    \ throw std::overflow_error(\"interval multiplicity\");\n        root_=update(root_,0,n_,l,r,amount,true);\n\
    \        active_[{l,r}]+=amount;\n        size_+=amount;\n    }\n    bool erase(Index\
    \ l,Index r,Count amount=1) {\n        check(l,r);\n        if (!amount) return\
    \ true;\n        auto it=active_.find({l,r});\n        if (it==active_.end() ||\
    \ it->second<amount) return false;\n        root_=update(root_,0,n_,l,r,amount,false);\n\
    \        if (!(it->second-=amount)) active_.erase(it);\n        size_-=amount;\n\
    \        return true;\n    }\n    Count multiplicity(Index l,Index r) const {\n\
    \        check(l,r);\n        const auto it=active_.find({l,r});\n        return\
    \ it==active_.end()?0:it->second;\n    }\n    Stats all() const {\n        const\
    \ auto& n=pool_[root_];\n        return {n.covered,n.min,n.max};\n    }\n    Stats\
    \ query(Index l,Index r) const {\n        check(l,r);\n        return l==r?Stats{}:query(root_,0,n_,l,r,0);\n\
    \    }\n    Count coverage(Index x) const {\n        if (x>=n_) throw std::out_of_range(\"\
    interval threshold point\");\n        return query(root_,0,n_,x,x+1,0).maximum;\n\
    \    }\n    std::optional<Index> first_at_least(Index l,Index r,Count x) const\
    \ {\n        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,true);\n\
    \    }\n    std::optional<Index> first_below(Index l,Index r,Count x) const {\n\
    \        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,false);\n\
    \    }\n    std::optional<Index> kth_covered(Index k) const {\n        auto p=root_;\n\
    \        if (k>=pool_[p].covered) return std::nullopt;\n        Index a=0,b=n_;\n\
    \        for (;;) {\n            const auto& node=pool_[p];\n            if (node.own)\
    \ return a+k;\n            const auto m=a+(b-a)/2,left=pool_[node.left].covered;\n\
    \            if (k<left) { b=m; p=node.left; }\n            else { a=m; k-=left;\
    \ p=node.right; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineIntervalThresholdIndex.hpp
  requiredBy:
  - tests/daily_online_interval_threshold_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineIntervalThresholdIndex.hpp
layout: document
title: "\u672A\u767B\u9332\u5EA7\u6A19\u3067\u306E\u533A\u9593\u88AB\u8986\u3068\u91CD\
  \u306A\u308A\u95BE\u5024\u63A2\u7D22"
---

整数位置 $0,\dots,N-1$ を覆う区間の追加と削除が与えられる。
各照会時点で、指定範囲内の被覆個数・重なりの最小と最大、重なりが指定した閾値を満たす最初の位置を求める。

## API

- `OnlineIntervalThresholdIndex(n)`：空の区間多重集合。区間端点の事前登録は不要。
- `insert(l,r,k=1)`、`erase(l,r,k=1)`：半開区間を $k$ 個入れる・取り除く。
  削除は、同じ両端を持つ既存区間が必要数あるときだけ行う。それ以外は変更せず `false`。
- `multiplicity(l,r)`、`size()`：同じ両端の区間の多重度と、非空区間の多重度の総和。`domain_size()` は座標域の長さ $N$。空区間や追加個数 0 は登録せず、空区間の多重度は 0。削除個数 0 は成功するが、空区間の正の個数の削除は false。
- `coverage(x)`：位置 $x$ を覆う区間の個数。
- `query(l,r)`、`all()`：範囲または全体の `{covered,minimum,maximum}`。それぞれ被覆された整数位置の個数、重なりの最小と最大。空範囲はすべて $0$。
- `first_at_least(l,r,k)`、`first_below(l,r,k)`：重なりが $k$ 以上・未満の最も左の位置。
- `kth_covered(k)`：少なくとも一度覆われる座標を重複なく昇順に並べたときの $0$ 始まりの位置。同じ座標の重なりは順位を増やさない。探索・選択で該当がなければ `nullopt`。
- `live_nodes()`、`allocated_nodes()`：現在使うノード数、再利用できる空き分も含めた確保済みノード数。

座標と個数は `uint64_t`。例えば、複数の予約が重なるとき、一件だけ撤回して他の予約の被覆を残せる。
区間の総個数が型を超える追加は状態を変えず `std::overflow_error`。内部ノード ID は 32 ビットで、枠不足は `std::length_error`。逆転した区間・範囲外の境界や位置は std::out_of_range。
閾値 0 の first_at_least は非空区間なら左端を返し、first_below は該当なし。部分的な使用中領域をまとめて削除する集合の差ではない。

## 計算量

座標のビット幅を $W$（高々 $64$）、現時点の異なる非空区間数を $M$ とする。
追加・削除は償却 $O(W+\log(M+2))$（空き枠リストの再確保を含む）。不在または個数不足による削除失敗は木を更新せず $O(\log(M+2))$。範囲照会・閾値探索・順位選択は最悪 $O(W)$（$W=0$ なら定数時間）。
全体照会は $O(1)$、同じ両端の区間数の取得は $O(\log(M+2))$。
生きている木のノード数は $O(M(W+1))$。不要ノードは再利用するが、領域は過去の最大ノード数まで保持する。
端点がすべて既知で全体の被覆長・最大重なりだけでよければ、`IntervalCoverage` の方が少ない領域で済む場合がある。
