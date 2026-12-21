---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_allocation_and_retro.cpp
    title: tests/daily_allocation_and_retro.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveStack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveStack.hpp
  bundledCode: "#line 2 \"daily/data-structure/RetroactiveStack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveStack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One push/pop/no-op per slot.\
    \ A pop on an empty stack does nothing.\ntemplate<class T>\nclass RetroactiveStack\
    \ {\n    struct Summary { std::size_t pops=0,pushes=0; };\n    std::size_t n_,base_=1;\n\
    \    std::vector<std::optional<T>> value_;\n    std::vector<Summary> tree_;\n\
    \    static Summary join(Summary a,Summary b) {\n        auto canceled=std::min(a.pushes,b.pops);\n\
    \        return {a.pops+(b.pops-canceled),(a.pushes-canceled)+b.pushes};\n   \
    \ }\n    void check_slot(std::size_t i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    stack slot\");\n    }\n    void check_prefix(std::size_t t) const {\n        if\
    \ (t>n_) throw std::out_of_range(\"stack prefix\");\n    }\n    void edit(std::size_t\
    \ i,Summary x) {\n        auto p=base_+i;\n        tree_[p]=x;\n        while\
    \ ((p/=2)!=0) tree_[p]=join(tree_[p*2],tree_[p*2+1]);\n    }\n    // Process right\
    \ to left. 'need' is pops from already visited slots\n    // still looking for\
    \ a push; 'k' skips surviving pushes from the top.\n    std::size_t find(std::size_t\
    \ p,std::size_t l,std::size_t r,std::size_t t,\n                     std::size_t&\
    \ need,std::size_t& k) const {\n        if (l>=t) return n_;\n        if (r<=t)\
    \ {\n            const auto [pops,pushes]=tree_[p];\n            const auto live=pushes-std::min(need,pushes);\n\
    \            if (k>=live) {\n                k-=live;\n                need=pops+(need-std::min(need,pushes));\n\
    \                return n_;\n            }\n            if (r-l==1) return l;\n\
    \        }\n        const auto m=l+(r-l)/2;\n        const auto i=find(p*2+1,m,r,t,need,k);\n\
    \        return i!=n_?i:find(p*2,l,m,t,need,k);\n    }\npublic:\n    explicit\
    \ RetroactiveStack(std::size_t slots):n_(slots),value_(slots) {\n        while\
    \ (base_<n_) {\n            if (base_>tree_.max_size()/2) throw std::length_error(\"\
    stack slots\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"stack slots\");\n        tree_.resize(base_*2);\n\
    \    }\n    void set_push(std::size_t i,const T& x) {\n        check_slot(i);\n\
    \        value_[i]=x;\n        edit(i,{0,1});\n    }\n    void set_pop(std::size_t\
    \ i) {\n        check_slot(i);\n        value_[i].reset();\n        edit(i,{1,0});\n\
    \    }\n    void clear(std::size_t i) {\n        check_slot(i);\n        value_[i].reset();\n\
    \        edit(i,{});\n    }\n    std::size_t size(std::size_t t) const {\n   \
    \     check_prefix(t);\n        Summary left,right;\n        for (auto l=base_,r=base_+t;l<r;l/=2,r/=2)\
    \ {\n            if (l%2) left=join(left,tree_[l++]);\n            if (r%2) right=join(tree_[--r],right);\n\
    \        }\n        return join(left,right).pushes;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t,std::size_t k) const {\n        check_prefix(t);\n  \
    \      std::size_t need=0;\n        auto i=find(1,0,base_,t,need,k);\n       \
    \ if (i==n_) return std::nullopt;\n        return i;\n    }\n    std::optional<T>\
    \ kth(std::size_t t,std::size_t k=0) const {\n        auto i=kth_slot(t,k);\n\
    \        return i?value_[*i]:std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveStack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveStack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One push/pop/no-op per slot.\
    \ A pop on an empty stack does nothing.\ntemplate<class T>\nclass RetroactiveStack\
    \ {\n    struct Summary { std::size_t pops=0,pushes=0; };\n    std::size_t n_,base_=1;\n\
    \    std::vector<std::optional<T>> value_;\n    std::vector<Summary> tree_;\n\
    \    static Summary join(Summary a,Summary b) {\n        auto canceled=std::min(a.pushes,b.pops);\n\
    \        return {a.pops+(b.pops-canceled),(a.pushes-canceled)+b.pushes};\n   \
    \ }\n    void check_slot(std::size_t i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    stack slot\");\n    }\n    void check_prefix(std::size_t t) const {\n        if\
    \ (t>n_) throw std::out_of_range(\"stack prefix\");\n    }\n    void edit(std::size_t\
    \ i,Summary x) {\n        auto p=base_+i;\n        tree_[p]=x;\n        while\
    \ ((p/=2)!=0) tree_[p]=join(tree_[p*2],tree_[p*2+1]);\n    }\n    // Process right\
    \ to left. 'need' is pops from already visited slots\n    // still looking for\
    \ a push; 'k' skips surviving pushes from the top.\n    std::size_t find(std::size_t\
    \ p,std::size_t l,std::size_t r,std::size_t t,\n                     std::size_t&\
    \ need,std::size_t& k) const {\n        if (l>=t) return n_;\n        if (r<=t)\
    \ {\n            const auto [pops,pushes]=tree_[p];\n            const auto live=pushes-std::min(need,pushes);\n\
    \            if (k>=live) {\n                k-=live;\n                need=pops+(need-std::min(need,pushes));\n\
    \                return n_;\n            }\n            if (r-l==1) return l;\n\
    \        }\n        const auto m=l+(r-l)/2;\n        const auto i=find(p*2+1,m,r,t,need,k);\n\
    \        return i!=n_?i:find(p*2,l,m,t,need,k);\n    }\npublic:\n    explicit\
    \ RetroactiveStack(std::size_t slots):n_(slots),value_(slots) {\n        while\
    \ (base_<n_) {\n            if (base_>tree_.max_size()/2) throw std::length_error(\"\
    stack slots\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"stack slots\");\n        tree_.resize(base_*2);\n\
    \    }\n    void set_push(std::size_t i,const T& x) {\n        check_slot(i);\n\
    \        value_[i]=x;\n        edit(i,{0,1});\n    }\n    void set_pop(std::size_t\
    \ i) {\n        check_slot(i);\n        value_[i].reset();\n        edit(i,{1,0});\n\
    \    }\n    void clear(std::size_t i) {\n        check_slot(i);\n        value_[i].reset();\n\
    \        edit(i,{});\n    }\n    std::size_t size(std::size_t t) const {\n   \
    \     check_prefix(t);\n        Summary left,right;\n        for (auto l=base_,r=base_+t;l<r;l/=2,r/=2)\
    \ {\n            if (l%2) left=join(left,tree_[l++]);\n            if (r%2) right=join(tree_[--r],right);\n\
    \        }\n        return join(left,right).pushes;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t,std::size_t k) const {\n        check_prefix(t);\n  \
    \      std::size_t need=0;\n        auto i=find(1,0,base_,t,need,k);\n       \
    \ if (i==n_) return std::nullopt;\n        return i;\n    }\n    std::optional<T>\
    \ kth(std::size_t t,std::size_t k=0) const {\n        auto i=kth_slot(t,k);\n\
    \        return i?value_[*i]:std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RetroactiveStack.hpp
  requiredBy:
  - tests/daily_allocation_and_retro.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RetroactiveStack.hpp
layout: document
title: "\u904E\u53BB\u306E\u64CD\u4F5C\u3092\u5909\u66F4\u3067\u304D\u308B\u30B9\u30BF\
  \u30C3\u30AF"
---

固定長の操作列の各時刻に push、pop、または何もしない操作が置かれる。
過去の操作を書き換えながら、任意の時刻まで実行した後に残る要素数と
上から $k$ 番目の要素を求める。

## API

- `RetroactiveStack<T>(slots)`：すべての時刻を何もしない操作として初期化。
- `set_push(i,x)`、`set_pop(i)`、`clear(i)`：時刻 $i$ の操作を置き換える。再生時にスタックが空なら、その時点の pop は効果がありません。
  pop の操作自体は残るので、後からそれより前に push を追加すると有効になることがあります。
- `size(t)`：操作 $[0,t)$ を順番に適用した後のサイズ。時刻 $t$ の操作はまだ含みません。`t=slots` なら全操作を適用します。
- `kth(t,k=0)`：上から $k$ 番目の値。上端を $0$ とし、存在しない場合は `nullopt`。
- `kth_slot(t,k)`：同じ要素を push した時刻を `optional<size_t>` で返します。該当なしは `nullopt`。
  更新時刻は $0$ 以上 `slots` 未満、照会境界は `slots` 以下で、範囲外は `std::out_of_range`。

途中の push や pop の訂正によって、その後に残る要素が変わる場合に使える。
各区間は内部で打ち消せなかった pop と残りの push の個数だけで要約できる。
過去の関係を変更する機能で、編集そのものの版は保存しない。

## 計算量

$N$ 時刻について初期化・領域 $O(N)$、各操作 $O(\log N)$（$N\le1$ では定数時間）。
値のコピーを定数時間とする。
