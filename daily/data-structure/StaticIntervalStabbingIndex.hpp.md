---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_key_versions_and_stabbing.cpp
    title: tests/daily_key_versions_and_stabbing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/StaticIntervalStabbingIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticIntervalStabbingIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/StaticIntervalStabbingIndex.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StaticIntervalStabbingIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Persistent\
    \ sweep of active intervals, ordered by priority, then input id.\ntemplate<class\
    \ Coord,class Priority,class PosLess=std::less<Coord>,class PriLess=std::less<Priority>>\n\
    class StaticIntervalStabbingIndex {\npublic:\n    struct Interval { Coord l,r;\
    \ Priority priority; };\nprivate:\n    using Id=std::uint32_t;\n    struct Node\
    \ { Id left=0,right=0,count=0; };\n    [[no_unique_address]] PosLess pos_less_;\n\
    \    [[no_unique_address]] PriLess pri_less_;\n    std::vector<Interval> input_;\n\
    \    std::vector<Id> order_,rank_;\n    std::vector<Coord> times_;\n    std::vector<Id>\
    \ versions_;\n    std::vector<Node> nodes_{Node{}};\n    Id save(Node n) {\n \
    \       if (nodes_.size()==std::numeric_limits<Id>::max()) throw std::length_error(\"\
    stabbing tree nodes\");\n        const auto id=static_cast<Id>(nodes_.size());\n\
    \        nodes_.push_back(n);\n        return id;\n    }\n    Id put(Id p,Id l,Id\
    \ r,Id k,bool on) {\n        if (r-l==1) return on?save({0,0,1}):0;\n        auto\
    \ n=nodes_[p];\n        const auto m=l+(r-l)/2;\n        if (k<m) n.left=put(n.left,l,m,k,on);\n\
    \        else n.right=put(n.right,m,r,k,on);\n        n.count=nodes_[n.left].count+nodes_[n.right].count;\n\
    \        return n.count?save(n):0;\n    }\n    Id at(const Coord& x) const {\n\
    \        const auto it=std::upper_bound(times_.begin(),times_.end(),x,pos_less_);\n\
    \        if (it==times_.begin()) return 0;\n        return versions_[it-times_.begin()-1];\n\
    \    }\n    Id prefix(Id p,Id l,Id r,Id k) const {\n        if (!p || k<=l) return\
    \ 0;\n        if (r<=k) return nodes_[p].count;\n        const auto m=l+(r-l)/2;\n\
    \        return prefix(nodes_[p].left,l,m,k)+prefix(nodes_[p].right,m,r,k);\n\
    \    }\npublic:\n    explicit StaticIntervalStabbingIndex(std::vector<Interval>\
    \ intervals,\n                                         PosLess pl=PosLess{},PriLess\
    \ pr=PriLess{})\n        :pos_less_(std::move(pl)),pri_less_(std::move(pr)),input_(std::move(intervals))\
    \ {\n        if (!std::in_range<Id>(input_.size())) throw std::length_error(\"\
    stabbing interval count\");\n        struct Event { Id interval; bool on; };\n\
    \        auto time=[&](Event e) -> const Coord& { return e.on?input_[e.interval].l:input_[e.interval].r;\
    \ };\n        std::vector<Event> events;\n        for (std::size_t i=0;i<input_.size();++i)\
    \ {\n            const auto& [l,r,priority]=input_[i];\n            if (pos_less_(r,l))\
    \ throw std::invalid_argument(\"stabbing interval endpoints\");\n            if\
    \ (!pos_less_(l,r)) continue;\n            events.push_back({static_cast<Id>(i),true});\n\
    \            events.push_back({static_cast<Id>(i),false});\n            order_.push_back(static_cast<Id>(i));\n\
    \        }\n        std::sort(order_.begin(),order_.end(),[&](Id i,Id j) {\n \
    \           const auto& a=input_[i].priority;\n            const auto& b=input_[j].priority;\n\
    \            if (pri_less_(a,b)) return true;\n            if (pri_less_(b,a))\
    \ return false;\n            return i<j;\n        });\n        rank_.assign(input_.size(),std::numeric_limits<Id>::max());\n\
    \        for (std::size_t i=0;i<order_.size();++i) rank_[order_[i]]=static_cast<Id>(i);\n\
    \        std::sort(events.begin(),events.end(),[&](Event a,Event b) { return pos_less_(time(a),time(b));\
    \ });\n        const auto n=static_cast<Id>(order_.size());\n        Id root=0;\n\
    \        for (std::size_t i=0;i<events.size();) {\n            const auto& x=time(events[i]);\n\
    \            do {\n                const auto [id,on]=events[i++];\n         \
    \       root=put(root,0,n,rank_[id],on);\n            } while (i<events.size()\
    \ && !pos_less_(x,time(events[i])));\n            times_.push_back(x);\n     \
    \       versions_.push_back(root);\n        }\n    }\n    std::size_t size() const\
    \ { return input_.size(); }\n    const Interval& interval(std::size_t id) const\
    \ & { return input_.at(id); }\n    const Interval& interval(std::size_t) const\
    \ &&=delete;\n    std::uint32_t count(const Coord& x) const { return nodes_[at(x)].count;\
    \ }\n    std::uint32_t count_better(const Coord& x,const Priority& value) const\
    \ {\n        const auto p=std::lower_bound(order_.begin(),order_.end(),value,[&](Id\
    \ a,const auto& b) {\n            return pri_less_(input_[a].priority,b);\n  \
    \      });\n        return prefix(at(x),0,static_cast<Id>(order_.size()),static_cast<Id>(p-order_.begin()));\n\
    \    }\n    std::optional<std::size_t> kth(const Coord& x,std::uint32_t k) const\
    \ {\n        auto p=at(x);\n        if (k>=nodes_[p].count) return std::nullopt;\n\
    \        Id l=0,r=static_cast<Id>(order_.size());\n        while (r-l>1) {\n \
    \           const auto& q=nodes_[p];\n            const auto m=l+(r-l)/2;\n  \
    \          const auto a=nodes_[q.left].count;\n            if (k<a) { p=q.left;\
    \ r=m; }\n            else { k-=a; p=q.right; l=m; }\n        }\n        return\
    \ order_[l];\n    }\n    std::optional<std::uint32_t> active_rank(const Coord&\
    \ x,std::size_t id) const {\n        const auto k=rank_.at(id);\n        if (k==std::numeric_limits<Id>::max())\
    \ return std::nullopt;\n        const auto p=at(x),n=static_cast<Id>(order_.size());\n\
    \        const auto a=prefix(p,0,n,k);\n        if (prefix(p,0,n,k+1)==a) return\
    \ std::nullopt;\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticIntervalStabbingIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StaticIntervalStabbingIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Persistent\
    \ sweep of active intervals, ordered by priority, then input id.\ntemplate<class\
    \ Coord,class Priority,class PosLess=std::less<Coord>,class PriLess=std::less<Priority>>\n\
    class StaticIntervalStabbingIndex {\npublic:\n    struct Interval { Coord l,r;\
    \ Priority priority; };\nprivate:\n    using Id=std::uint32_t;\n    struct Node\
    \ { Id left=0,right=0,count=0; };\n    [[no_unique_address]] PosLess pos_less_;\n\
    \    [[no_unique_address]] PriLess pri_less_;\n    std::vector<Interval> input_;\n\
    \    std::vector<Id> order_,rank_;\n    std::vector<Coord> times_;\n    std::vector<Id>\
    \ versions_;\n    std::vector<Node> nodes_{Node{}};\n    Id save(Node n) {\n \
    \       if (nodes_.size()==std::numeric_limits<Id>::max()) throw std::length_error(\"\
    stabbing tree nodes\");\n        const auto id=static_cast<Id>(nodes_.size());\n\
    \        nodes_.push_back(n);\n        return id;\n    }\n    Id put(Id p,Id l,Id\
    \ r,Id k,bool on) {\n        if (r-l==1) return on?save({0,0,1}):0;\n        auto\
    \ n=nodes_[p];\n        const auto m=l+(r-l)/2;\n        if (k<m) n.left=put(n.left,l,m,k,on);\n\
    \        else n.right=put(n.right,m,r,k,on);\n        n.count=nodes_[n.left].count+nodes_[n.right].count;\n\
    \        return n.count?save(n):0;\n    }\n    Id at(const Coord& x) const {\n\
    \        const auto it=std::upper_bound(times_.begin(),times_.end(),x,pos_less_);\n\
    \        if (it==times_.begin()) return 0;\n        return versions_[it-times_.begin()-1];\n\
    \    }\n    Id prefix(Id p,Id l,Id r,Id k) const {\n        if (!p || k<=l) return\
    \ 0;\n        if (r<=k) return nodes_[p].count;\n        const auto m=l+(r-l)/2;\n\
    \        return prefix(nodes_[p].left,l,m,k)+prefix(nodes_[p].right,m,r,k);\n\
    \    }\npublic:\n    explicit StaticIntervalStabbingIndex(std::vector<Interval>\
    \ intervals,\n                                         PosLess pl=PosLess{},PriLess\
    \ pr=PriLess{})\n        :pos_less_(std::move(pl)),pri_less_(std::move(pr)),input_(std::move(intervals))\
    \ {\n        if (!std::in_range<Id>(input_.size())) throw std::length_error(\"\
    stabbing interval count\");\n        struct Event { Id interval; bool on; };\n\
    \        auto time=[&](Event e) -> const Coord& { return e.on?input_[e.interval].l:input_[e.interval].r;\
    \ };\n        std::vector<Event> events;\n        for (std::size_t i=0;i<input_.size();++i)\
    \ {\n            const auto& [l,r,priority]=input_[i];\n            if (pos_less_(r,l))\
    \ throw std::invalid_argument(\"stabbing interval endpoints\");\n            if\
    \ (!pos_less_(l,r)) continue;\n            events.push_back({static_cast<Id>(i),true});\n\
    \            events.push_back({static_cast<Id>(i),false});\n            order_.push_back(static_cast<Id>(i));\n\
    \        }\n        std::sort(order_.begin(),order_.end(),[&](Id i,Id j) {\n \
    \           const auto& a=input_[i].priority;\n            const auto& b=input_[j].priority;\n\
    \            if (pri_less_(a,b)) return true;\n            if (pri_less_(b,a))\
    \ return false;\n            return i<j;\n        });\n        rank_.assign(input_.size(),std::numeric_limits<Id>::max());\n\
    \        for (std::size_t i=0;i<order_.size();++i) rank_[order_[i]]=static_cast<Id>(i);\n\
    \        std::sort(events.begin(),events.end(),[&](Event a,Event b) { return pos_less_(time(a),time(b));\
    \ });\n        const auto n=static_cast<Id>(order_.size());\n        Id root=0;\n\
    \        for (std::size_t i=0;i<events.size();) {\n            const auto& x=time(events[i]);\n\
    \            do {\n                const auto [id,on]=events[i++];\n         \
    \       root=put(root,0,n,rank_[id],on);\n            } while (i<events.size()\
    \ && !pos_less_(x,time(events[i])));\n            times_.push_back(x);\n     \
    \       versions_.push_back(root);\n        }\n    }\n    std::size_t size() const\
    \ { return input_.size(); }\n    const Interval& interval(std::size_t id) const\
    \ & { return input_.at(id); }\n    const Interval& interval(std::size_t) const\
    \ &&=delete;\n    std::uint32_t count(const Coord& x) const { return nodes_[at(x)].count;\
    \ }\n    std::uint32_t count_better(const Coord& x,const Priority& value) const\
    \ {\n        const auto p=std::lower_bound(order_.begin(),order_.end(),value,[&](Id\
    \ a,const auto& b) {\n            return pri_less_(input_[a].priority,b);\n  \
    \      });\n        return prefix(at(x),0,static_cast<Id>(order_.size()),static_cast<Id>(p-order_.begin()));\n\
    \    }\n    std::optional<std::size_t> kth(const Coord& x,std::uint32_t k) const\
    \ {\n        auto p=at(x);\n        if (k>=nodes_[p].count) return std::nullopt;\n\
    \        Id l=0,r=static_cast<Id>(order_.size());\n        while (r-l>1) {\n \
    \           const auto& q=nodes_[p];\n            const auto m=l+(r-l)/2;\n  \
    \          const auto a=nodes_[q.left].count;\n            if (k<a) { p=q.left;\
    \ r=m; }\n            else { k-=a; p=q.right; l=m; }\n        }\n        return\
    \ order_[l];\n    }\n    std::optional<std::uint32_t> active_rank(const Coord&\
    \ x,std::size_t id) const {\n        const auto k=rank_.at(id);\n        if (k==std::numeric_limits<Id>::max())\
    \ return std::nullopt;\n        const auto p=at(x),n=static_cast<Id>(order_.size());\n\
    \        const auto a=prefix(p,0,n,k);\n        if (prefix(p,0,n,k+1)==a) return\
    \ std::nullopt;\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/StaticIntervalStabbingIndex.hpp
  requiredBy:
  - tests/daily_key_versions_and_stabbing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/StaticIntervalStabbingIndex.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u533A\u9593\u306E\u512A\u5148\u5EA6\u9806\
  \u4F4D"
---

区間とそれぞれの優先度が与えられる。
照会点 $x$ を含む区間について、個数や優先度順で $k$ 番目の区間番号を求める。

## API

- `StaticIntervalStabbingIndex<Coord,Priority,PosLess,PriLess>(intervals,pos_less,pri_less)`：各要素は `{l,r,priority}`。区間は座標の比較順で $[l,r)$。照会点は左端を含み、右端を含まない。比較順が逆の端点は std::invalid_argument。
- `count(x)`：点を含む区間数。
- `count_better(x,p)`：点を含み、比較関数 `pri_less` で優先度 $p$ より前になる区間数。
- `kth(x,k)`：点を含む区間の順位 $k$ の入力番号。順位は $0$ 始まりで、範囲外は `nullopt`。
- `active_rank(x,id)`：区間番号の順位。点を含まない場合（空区間も含む）は `nullopt`。存在しない入力番号なら std::out_of_range。
- `interval(id)`、`size()`：入力の区間と区間数。区間は内部の `const Interval&`。存在しない番号は `std::out_of_range`。一時オブジェクトから取得できず、本体の破棄・移動・代入後には使用しない。

優先度が比較上同値なら入力番号が小さい区間から並べる。count_better は厳密に前の優先度だけを数える。
空区間も interval と size の対象だが、順位・個数には含めない。
比較器にはそれぞれ狭義弱順序を指定し、照会で `const` から呼び出せること。座標の差や長さは使わない。
上下関係の既定値は両方とも昇順。区間は更新せず、照会点の事前登録は不要。

## 計算量

登録入力 $N$ 件のうち非空の区間が $P$ 件なら、$P\ge2$ では構築・領域 $O(N+P\log P)$、照会 $O(\log P)$。$P\le1$ なら構築・領域 $O(N)$（空入力は定数）、照会は定数時間。`interval(id)` と `size()` は定数時間。登録入力が空なら定数時間・領域。
端点で区間を追加・削除して永続セグメント木の版を作り、各照会では、比較順で照会点以前の最後の端点の版を使う。同じ座標なら、その座標での追加と削除をすべて終えた版を参照する。
入力区間数は `UINT32_MAX` 以下。保存ノード番号も 32 ビットで、区間数またはノード数の許容範囲を超えると `std::length_error`。比較や座標のコピーを定数時間とする。
