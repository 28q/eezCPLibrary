---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_canonical_persistent_array.cpp
    title: tests/daily_canonical_persistent_array.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/CanonicalPersistentArray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CanonicalPersistentArray.hpp
  bundledCode: "#line 2 \"daily/data-structure/CanonicalPersistentArray.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/CanonicalPersistentArray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Exact hash-free\
    \ interning of immutable, fixed-coordinate arrays.\ntemplate<class T,class Less\
    \ = std::less<>>\nclass CanonicalPersistentArray {\npublic:\n    using Index =\
    \ std::uint64_t;\n\nprivate:\n    using Id = std::size_t;\n\npublic:\n    class\
    \ Version {\n        friend CanonicalPersistentArray;\n        const CanonicalPersistentArray*\
    \ owner_ = nullptr;\n        Id root_ = 0;\n        Version(const CanonicalPersistentArray*\
    \ owner,Id root) : owner_(owner),root_(root) {}\n    public:\n        Version()\
    \ = default;\n        friend bool operator==(const Version&,const Version&) =\
    \ default;\n    };\n    struct MergeResult {\n        std::optional<Version> version;\n\
    \        std::optional<Index> conflict;\n    };\n\nprivate:\n    struct Node {\n\
    \        const T* uniform = nullptr;\n        Id left = 0,right = 0;\n    };\n\
    \    Index n_;\n    std::map<T,Id,Less> leaves_;\n    std::map<std::pair<Id,Id>,Id>\
    \ forks_;\n    std::vector<Node> nodes_;\n    Id initial_;\n\n    Id leaf(const\
    \ T& value) {\n        auto [it,created] = leaves_.try_emplace(value,nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({std::addressof(it->first),0,0});\
    \ }\n            catch (...) { leaves_.erase(it); throw; }\n        }\n      \
    \  return it->second;\n    }\n    Id branch(Id l,Id r) {\n        if (l == r &&\
    \ nodes_[l].uniform) return l;\n        auto [it,created] = forks_.try_emplace(std::pair{l,r},nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({nullptr,l,r}); }\n\
    \            catch (...) { forks_.erase(it); throw; }\n        }\n        return\
    \ it->second;\n    }\n    Id child(Id v,bool right) const {\n        return nodes_[v].uniform\
    \ ? v : right ? nodes_[v].right : nodes_[v].left;\n    }\n    void check(Version\
    \ v) const {\n        if (v.owner_ != this) throw std::invalid_argument(\"foreign\
    \ canonical array version\");\n    }\n    void bounds(Index l,Index r) const {\n\
    \        if (l > r || r > n_) throw std::out_of_range(\"canonical array range\"\
    );\n    }\n    Id overlay(Id dst,Id src,Index a,Index b,Index l,Index r) {\n \
    \       if (dst == src || b <= l || r <= a) return dst;\n        if (l <= a &&\
    \ b <= r) return src;\n        const auto m = a+(b-a)/2;\n        const auto lower\
    \ = overlay(child(dst,false),child(src,false),a,m,l,r);\n        const auto upper\
    \ = overlay(child(dst,true),child(src,true),m,b,l,r);\n        return branch(lower,upper);\n\
    \    }\n    std::optional<Index> first(Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (x == y || b <= l || r <= a) return std::nullopt;\n \
    \       if (nodes_[x].uniform && nodes_[y].uniform) return std::max(a,l);\n  \
    \      const auto m = a+(b-a)/2;\n        if (auto p = first(child(x,false),child(y,false),a,m,l,r))\
    \ return p;\n        return first(child(x,true),child(y,true),m,b,l,r);\n    }\n\
    \    std::optional<Index> conflict(Id o,Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (o == x || o == y || x == y || b <= l || r <= a) return\
    \ std::nullopt;\n        if (nodes_[o].uniform && nodes_[x].uniform && nodes_[y].uniform)\
    \ return std::max(a,l);\n        const auto m = a+(b-a)/2;\n        if (auto p\
    \ = conflict(child(o,false),child(x,false),child(y,false),a,m,l,r)) return p;\n\
    \        return conflict(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \    }\n    Id meld(Id o,Id x,Id y,Index a,Index b,Index l,Index r) {\n      \
    \  if (b <= l || r <= a) return o;\n        if (o == x) return overlay(o,y,a,b,l,r);\n\
    \        if (o == y || x == y) return overlay(o,x,a,b,l,r);\n        const auto\
    \ m = a+(b-a)/2;\n        const auto lower = meld(child(o,false),child(x,false),child(y,false),a,m,l,r);\n\
    \        const auto upper = meld(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \        return branch(lower,upper);\n    }\n\npublic:\n    explicit CanonicalPersistentArray(Index\
    \ n,const T& value,Less less = {})\n        : n_(n),leaves_(std::move(less)),initial_(leaf(value))\
    \ {}\n    CanonicalPersistentArray(const CanonicalPersistentArray&) = delete;\n\
    \    CanonicalPersistentArray& operator=(const CanonicalPersistentArray&) = delete;\n\
    \n    Index size() const { return n_; }\n    std::size_t nodes() const { return\
    \ nodes_.size(); }\n    Version initial() const { return Version(this,initial_);\
    \ }\n    const T& get(Version v,Index i) const {\n        check(v);\n        if\
    \ (i >= n_) throw std::out_of_range(\"canonical array index\");\n        Index\
    \ a = 0,b = n_;\n        auto p = v.root_;\n        while (!nodes_[p].uniform)\
    \ {\n            const auto m = a+(b-a)/2;\n            if (i < m) { p = nodes_[p].left;\
    \ b = m; }\n            else { p = nodes_[p].right; a = m; }\n        }\n    \
    \    return *nodes_[p].uniform;\n    }\n    Version fill(Version v,Index l,Index\
    \ r,const T& value) {\n        check(v);\n        bounds(l,r);\n        return\
    \ l == r ? v : Version(this,overlay(v.root_,leaf(value),0,n_,l,r));\n    }\n \
    \   Version set(Version v,Index i,const T& value) {\n        if (i >= n_) throw\
    \ std::out_of_range(\"canonical array index\");\n        return fill(v,i,i+1,value);\n\
    \    }\n    Version copy(Version dst,Version src,Index l,Index r) {\n        check(dst);\n\
    \        check(src);\n        bounds(l,r);\n        return l == r ? dst : Version(this,overlay(dst.root_,src.root_,0,n_,l,r));\n\
    \    }\n    std::optional<Index> first_difference(Version x,Version y,Index l,Index\
    \ r) const {\n        check(x);\n        check(y);\n        bounds(l,r);\n   \
    \     if (l == r) return std::nullopt;\n        return first(x.root_,y.root_,0,n_,l,r);\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right,Index l,Index\
    \ r) {\n        check(base);\n        check(left);\n        check(right);\n  \
    \      bounds(l,r);\n        if (l == r) return {base,std::nullopt};\n       \
    \ if (auto p = conflict(base.root_,left.root_,right.root_,0,n_,l,r)) return {std::nullopt,p};\n\
    \        return {Version(this,meld(base.root_,left.root_,right.root_,0,n_,l,r)),std::nullopt};\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right) {\n   \
    \     return merge(base,left,right,0,n_);\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CanonicalPersistentArray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/CanonicalPersistentArray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Exact hash-free\
    \ interning of immutable, fixed-coordinate arrays.\ntemplate<class T,class Less\
    \ = std::less<>>\nclass CanonicalPersistentArray {\npublic:\n    using Index =\
    \ std::uint64_t;\n\nprivate:\n    using Id = std::size_t;\n\npublic:\n    class\
    \ Version {\n        friend CanonicalPersistentArray;\n        const CanonicalPersistentArray*\
    \ owner_ = nullptr;\n        Id root_ = 0;\n        Version(const CanonicalPersistentArray*\
    \ owner,Id root) : owner_(owner),root_(root) {}\n    public:\n        Version()\
    \ = default;\n        friend bool operator==(const Version&,const Version&) =\
    \ default;\n    };\n    struct MergeResult {\n        std::optional<Version> version;\n\
    \        std::optional<Index> conflict;\n    };\n\nprivate:\n    struct Node {\n\
    \        const T* uniform = nullptr;\n        Id left = 0,right = 0;\n    };\n\
    \    Index n_;\n    std::map<T,Id,Less> leaves_;\n    std::map<std::pair<Id,Id>,Id>\
    \ forks_;\n    std::vector<Node> nodes_;\n    Id initial_;\n\n    Id leaf(const\
    \ T& value) {\n        auto [it,created] = leaves_.try_emplace(value,nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({std::addressof(it->first),0,0});\
    \ }\n            catch (...) { leaves_.erase(it); throw; }\n        }\n      \
    \  return it->second;\n    }\n    Id branch(Id l,Id r) {\n        if (l == r &&\
    \ nodes_[l].uniform) return l;\n        auto [it,created] = forks_.try_emplace(std::pair{l,r},nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({nullptr,l,r}); }\n\
    \            catch (...) { forks_.erase(it); throw; }\n        }\n        return\
    \ it->second;\n    }\n    Id child(Id v,bool right) const {\n        return nodes_[v].uniform\
    \ ? v : right ? nodes_[v].right : nodes_[v].left;\n    }\n    void check(Version\
    \ v) const {\n        if (v.owner_ != this) throw std::invalid_argument(\"foreign\
    \ canonical array version\");\n    }\n    void bounds(Index l,Index r) const {\n\
    \        if (l > r || r > n_) throw std::out_of_range(\"canonical array range\"\
    );\n    }\n    Id overlay(Id dst,Id src,Index a,Index b,Index l,Index r) {\n \
    \       if (dst == src || b <= l || r <= a) return dst;\n        if (l <= a &&\
    \ b <= r) return src;\n        const auto m = a+(b-a)/2;\n        const auto lower\
    \ = overlay(child(dst,false),child(src,false),a,m,l,r);\n        const auto upper\
    \ = overlay(child(dst,true),child(src,true),m,b,l,r);\n        return branch(lower,upper);\n\
    \    }\n    std::optional<Index> first(Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (x == y || b <= l || r <= a) return std::nullopt;\n \
    \       if (nodes_[x].uniform && nodes_[y].uniform) return std::max(a,l);\n  \
    \      const auto m = a+(b-a)/2;\n        if (auto p = first(child(x,false),child(y,false),a,m,l,r))\
    \ return p;\n        return first(child(x,true),child(y,true),m,b,l,r);\n    }\n\
    \    std::optional<Index> conflict(Id o,Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (o == x || o == y || x == y || b <= l || r <= a) return\
    \ std::nullopt;\n        if (nodes_[o].uniform && nodes_[x].uniform && nodes_[y].uniform)\
    \ return std::max(a,l);\n        const auto m = a+(b-a)/2;\n        if (auto p\
    \ = conflict(child(o,false),child(x,false),child(y,false),a,m,l,r)) return p;\n\
    \        return conflict(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \    }\n    Id meld(Id o,Id x,Id y,Index a,Index b,Index l,Index r) {\n      \
    \  if (b <= l || r <= a) return o;\n        if (o == x) return overlay(o,y,a,b,l,r);\n\
    \        if (o == y || x == y) return overlay(o,x,a,b,l,r);\n        const auto\
    \ m = a+(b-a)/2;\n        const auto lower = meld(child(o,false),child(x,false),child(y,false),a,m,l,r);\n\
    \        const auto upper = meld(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \        return branch(lower,upper);\n    }\n\npublic:\n    explicit CanonicalPersistentArray(Index\
    \ n,const T& value,Less less = {})\n        : n_(n),leaves_(std::move(less)),initial_(leaf(value))\
    \ {}\n    CanonicalPersistentArray(const CanonicalPersistentArray&) = delete;\n\
    \    CanonicalPersistentArray& operator=(const CanonicalPersistentArray&) = delete;\n\
    \n    Index size() const { return n_; }\n    std::size_t nodes() const { return\
    \ nodes_.size(); }\n    Version initial() const { return Version(this,initial_);\
    \ }\n    const T& get(Version v,Index i) const {\n        check(v);\n        if\
    \ (i >= n_) throw std::out_of_range(\"canonical array index\");\n        Index\
    \ a = 0,b = n_;\n        auto p = v.root_;\n        while (!nodes_[p].uniform)\
    \ {\n            const auto m = a+(b-a)/2;\n            if (i < m) { p = nodes_[p].left;\
    \ b = m; }\n            else { p = nodes_[p].right; a = m; }\n        }\n    \
    \    return *nodes_[p].uniform;\n    }\n    Version fill(Version v,Index l,Index\
    \ r,const T& value) {\n        check(v);\n        bounds(l,r);\n        return\
    \ l == r ? v : Version(this,overlay(v.root_,leaf(value),0,n_,l,r));\n    }\n \
    \   Version set(Version v,Index i,const T& value) {\n        if (i >= n_) throw\
    \ std::out_of_range(\"canonical array index\");\n        return fill(v,i,i+1,value);\n\
    \    }\n    Version copy(Version dst,Version src,Index l,Index r) {\n        check(dst);\n\
    \        check(src);\n        bounds(l,r);\n        return l == r ? dst : Version(this,overlay(dst.root_,src.root_,0,n_,l,r));\n\
    \    }\n    std::optional<Index> first_difference(Version x,Version y,Index l,Index\
    \ r) const {\n        check(x);\n        check(y);\n        bounds(l,r);\n   \
    \     if (l == r) return std::nullopt;\n        return first(x.root_,y.root_,0,n_,l,r);\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right,Index l,Index\
    \ r) {\n        check(base);\n        check(left);\n        check(right);\n  \
    \      bounds(l,r);\n        if (l == r) return {base,std::nullopt};\n       \
    \ if (auto p = conflict(base.root_,left.root_,right.root_,0,n_,l,r)) return {std::nullopt,p};\n\
    \        return {Version(this,meld(base.root_,left.root_,right.root_,0,n_,l,r)),std::nullopt};\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right) {\n   \
    \     return merge(base,left,right,0,n_);\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/CanonicalPersistentArray.hpp
  requiredBy:
  - tests/daily_canonical_persistent_array.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/CanonicalPersistentArray.hpp
layout: document
title: "\u5185\u5BB9\u306E\u7B49\u4FA1\u5224\u5B9A\u3068\u4E09\u8005\u30DE\u30FC\u30B8\
  \u304C\u3067\u304D\u308B\u6C38\u7D9A\u914D\u5217"
---

一つの固定長配列に対して、任意の版から区間上書きや別の版の区間コピーを行う。
更新前の版はそのまま残る。別々の操作で作った版についても、配列全体が等しいか、最初に異なる位置はどこかを求める。

共通の基準版から二方向に編集した配列を合成し、同じ位置への両立しない編集があれば、最初の衝突位置を求められる。

## API

- `CanonicalPersistentArray<T>(n,value,less)`：長さ $N$、全要素が `value` の管理器を作る。添字と長さは `uint64_t`。`initial()` が初期版で、長さ $0$ も可。
- `size()`、`nodes()`：配列長と現在の節点数。
- `get(v,i)`：版 $v$ の位置 $i$ の値への `const T&`。比較同値の値では、最初に管理器に保存された代表値を返す。
- `set(v,i,x)`、`fill(v,l,r,x)`：一点または半開区間 $[l,r)$ を上書きした新しい版。
- `copy(dst,src,l,r)`：版 `src` の区間を、版 `dst` の**同じ添字**へコピーした新しい版。
- `x == y`：同じ管理器の版が、全位置で同じ内容かを判定する。
- `first_difference(x,y,l,r)`：指定区間で最初の相違位置。相違がなければ `nullopt`。
- `merge(base,left,right)`、`merge(base,left,right,l,r)`：三者マージ。成功なら `version`、衝突なら `conflict` に最初の衝突位置を返す。区間版では指定区間外を `base` のまま残す。

片側だけが基準版から変わった位置は、その変更を取り込む。
両側が同じ値に変えた場合も取り込む。両側が異なる値へ変えた場合だけ衝突し、版は生成しない。
衝突した三者マージは節点も追加しない。

比較の既定は `std::less<>`。狭義弱順序で比較同値なら同じ内容とみなす。
ハッシュ照合の誤判定はない。同じ管理器の版を渡すこと。デフォルト構築した版や別の管理器の版は `std::invalid_argument`、添字・区間の範囲外は `std::out_of_range`。
管理器はコピー・移動できない。破棄するまで版と値参照は後続の更新で無効にならない。

## 計算量

$H=O(\log(N+2))$ を木の高さ、$M$ を現在までに保存した節点数とする。
版全体の等価判定は $O(1)$。一点取得・区間での最初の相違は $O(H)$。
一点更新・区間上書き・区間コピーは償却 $O(H\log(M+1))$、追加節点は $O(H)$。空の区間では節点を追加しない。

三者マージは衝突検査と合成で訪れた節点の延べ数（部分コピーも含む）を $V$ として、衝突時は $O(V)$、成功時は償却 $O(V\log(M+1))$。辞書操作を数え、比較と値のコピーは定数時間とする。$M$ には当該操作で追加した節点を含む。
内容が同じ部分木はまとめて飛ばすが、変更が全体に散らばる場合は $V$ が $O(N)$ になりうる。
保持領域は $O(M)$、再帰スタックは最悪 $O(H)$。見えなくなった旧版の節点も管理器が存続する間は保持する。
