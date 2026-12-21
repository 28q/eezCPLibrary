---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_global_relabel.cpp
    title: tests/daily_global_relabel.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/GlobalRelabelArray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/GlobalRelabelArray.hpp
  bundledCode: "#line 2 \"daily/data-structure/GlobalRelabelArray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/GlobalRelabelArray.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Array with both point assignment and position-independent label changes.\n\
    template<class Label,class Less=std::less<Label>>\nclass GlobalRelabelArray {\n\
    \    using I=std::size_t;\n    struct Group {\n        I parent,nodes=1,active=0;\n\
    \        std::optional<Label> label;\n    };\n    using Labels=std::map<Label,I,Less>;\n\
    \    Labels active_;\n    std::vector<I> token_;\n    mutable std::vector<Group>\
    \ groups_; // find compresses historical group IDs\n\n    I root(I p) const {\n\
    \        auto q=p;\n        while (groups_[q].parent!=q) q=groups_[q].parent;\n\
    \        while (p!=q) {\n            const auto next=groups_[p].parent;\n    \
    \        groups_[p].parent=q;\n            p=next;\n        }\n        return\
    \ q;\n    }\n    I ensure(const Label& label) {\n        const auto p=groups_.size();\n\
    \        const auto [it,is_new]=active_.try_emplace(label,p);\n        if (is_new)\
    \ groups_.push_back({p,1,0,it->first});\n        return it->second;\n    }\n \
    \   void rename(typename Labels::iterator src,const Label& label) {\n        const\
    \ auto p=src->second;\n        auto it=active_.emplace(label,p).first;\n     \
    \   groups_[p].label=it->first;\n        active_.erase(src);\n    }\npublic:\n\
    \    explicit GlobalRelabelArray(std::span<const Label> values,Less less=Less{})\n\
    \        :active_(std::move(less)) {\n        token_.reserve(values.size());\n\
    \        for (const auto& x:values) {\n            auto p=ensure(x);\n       \
    \     token_.push_back(p);\n            ++groups_[p].active;\n        }\n    }\n\
    \    I size() const { return token_.size(); }\n    I distinct() const { return\
    \ active_.size(); }\n    I allocated_groups() const { return groups_.size(); }\n\
    \    Label get(I i) const { return *groups_[root(token_.at(i))].label; }\n   \
    \ I count(const Label& x) const {\n        const auto it=active_.find(x);\n  \
    \      return it==active_.end()?0:groups_[it->second].active;\n    }\n    bool\
    \ set(I i,const Label& x) {\n        auto& where=token_.at(i);\n        const\
    \ auto from=root(where);\n        auto to=active_.find(x);\n        if (to!=active_.end()\
    \ && to->second==from) return false;\n        if (to==active_.end() && groups_[from].active==1)\
    \ {\n            rename(active_.find(*groups_[from].label),x);\n            return\
    \ true;\n        }\n        const auto p=to==active_.end()?ensure(x):to->second;\n\
    \        where=p;\n        ++groups_[p].active;\n        if (--groups_[from].active==0)\
    \ {\n            active_.erase(*groups_[from].label);\n            groups_[from].label.reset();\n\
    \        }\n        return true;\n    }\n    // Returns the number of positions\
    \ whose label actually changes.\n    I replace_all(const Label& x,const Label&\
    \ y) {\n        const auto src=active_.find(x),dst=active_.find(y);\n        if\
    \ (src==active_.end() || src==dst) return 0;\n        auto a=src->second;\n  \
    \      const auto changed=groups_[a].active;\n        if (dst==active_.end())\
    \ rename(src,y);\n        else {\n            auto b=dst->second;\n          \
    \  if (groups_[a].nodes<groups_[b].nodes) std::swap(a,b);\n            groups_[b].parent=a;\n\
    \            groups_[a].nodes+=groups_[b].nodes;\n            groups_[a].active+=groups_[b].active;\n\
    \            groups_[a].label=dst->first;\n            groups_[b].active=0;\n\
    \            groups_[b].label.reset();\n            dst->second=a;\n         \
    \   active_.erase(src);\n        }\n        return changed;\n    }\n    void swap_labels(const\
    \ Label& x,const Label& y) {\n        const auto a=active_.find(x),b=active_.find(y);\n\
    \        if (a==b) return;\n        if (a==active_.end()) rename(b,x);\n     \
    \   else if (b==active_.end()) rename(a,y);\n        else {\n            std::swap(a->second,b->second);\n\
    \            groups_[a->second].label=a->first;\n            groups_[b->second].label=b->first;\n\
    \        }\n    }\n    std::vector<Label> materialize() const {\n        std::vector<Label>\
    \ result;\n        result.reserve(size());\n        for (auto p:token_) result.push_back(*groups_[root(p)].label);\n\
    \        return result;\n    }\n    template<class Emit>\n    void for_each_label(Emit\
    \ emit) const {\n        for (const auto& [label,p]:active_) emit(label,groups_[p].active);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/GlobalRelabelArray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/GlobalRelabelArray.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Array with both point assignment and position-independent label changes.\n\
    template<class Label,class Less=std::less<Label>>\nclass GlobalRelabelArray {\n\
    \    using I=std::size_t;\n    struct Group {\n        I parent,nodes=1,active=0;\n\
    \        std::optional<Label> label;\n    };\n    using Labels=std::map<Label,I,Less>;\n\
    \    Labels active_;\n    std::vector<I> token_;\n    mutable std::vector<Group>\
    \ groups_; // find compresses historical group IDs\n\n    I root(I p) const {\n\
    \        auto q=p;\n        while (groups_[q].parent!=q) q=groups_[q].parent;\n\
    \        while (p!=q) {\n            const auto next=groups_[p].parent;\n    \
    \        groups_[p].parent=q;\n            p=next;\n        }\n        return\
    \ q;\n    }\n    I ensure(const Label& label) {\n        const auto p=groups_.size();\n\
    \        const auto [it,is_new]=active_.try_emplace(label,p);\n        if (is_new)\
    \ groups_.push_back({p,1,0,it->first});\n        return it->second;\n    }\n \
    \   void rename(typename Labels::iterator src,const Label& label) {\n        const\
    \ auto p=src->second;\n        auto it=active_.emplace(label,p).first;\n     \
    \   groups_[p].label=it->first;\n        active_.erase(src);\n    }\npublic:\n\
    \    explicit GlobalRelabelArray(std::span<const Label> values,Less less=Less{})\n\
    \        :active_(std::move(less)) {\n        token_.reserve(values.size());\n\
    \        for (const auto& x:values) {\n            auto p=ensure(x);\n       \
    \     token_.push_back(p);\n            ++groups_[p].active;\n        }\n    }\n\
    \    I size() const { return token_.size(); }\n    I distinct() const { return\
    \ active_.size(); }\n    I allocated_groups() const { return groups_.size(); }\n\
    \    Label get(I i) const { return *groups_[root(token_.at(i))].label; }\n   \
    \ I count(const Label& x) const {\n        const auto it=active_.find(x);\n  \
    \      return it==active_.end()?0:groups_[it->second].active;\n    }\n    bool\
    \ set(I i,const Label& x) {\n        auto& where=token_.at(i);\n        const\
    \ auto from=root(where);\n        auto to=active_.find(x);\n        if (to!=active_.end()\
    \ && to->second==from) return false;\n        if (to==active_.end() && groups_[from].active==1)\
    \ {\n            rename(active_.find(*groups_[from].label),x);\n            return\
    \ true;\n        }\n        const auto p=to==active_.end()?ensure(x):to->second;\n\
    \        where=p;\n        ++groups_[p].active;\n        if (--groups_[from].active==0)\
    \ {\n            active_.erase(*groups_[from].label);\n            groups_[from].label.reset();\n\
    \        }\n        return true;\n    }\n    // Returns the number of positions\
    \ whose label actually changes.\n    I replace_all(const Label& x,const Label&\
    \ y) {\n        const auto src=active_.find(x),dst=active_.find(y);\n        if\
    \ (src==active_.end() || src==dst) return 0;\n        auto a=src->second;\n  \
    \      const auto changed=groups_[a].active;\n        if (dst==active_.end())\
    \ rename(src,y);\n        else {\n            auto b=dst->second;\n          \
    \  if (groups_[a].nodes<groups_[b].nodes) std::swap(a,b);\n            groups_[b].parent=a;\n\
    \            groups_[a].nodes+=groups_[b].nodes;\n            groups_[a].active+=groups_[b].active;\n\
    \            groups_[a].label=dst->first;\n            groups_[b].active=0;\n\
    \            groups_[b].label.reset();\n            dst->second=a;\n         \
    \   active_.erase(src);\n        }\n        return changed;\n    }\n    void swap_labels(const\
    \ Label& x,const Label& y) {\n        const auto a=active_.find(x),b=active_.find(y);\n\
    \        if (a==b) return;\n        if (a==active_.end()) rename(b,x);\n     \
    \   else if (b==active_.end()) rename(a,y);\n        else {\n            std::swap(a->second,b->second);\n\
    \            groups_[a->second].label=a->first;\n            groups_[b->second].label=b->first;\n\
    \        }\n    }\n    std::vector<Label> materialize() const {\n        std::vector<Label>\
    \ result;\n        result.reserve(size());\n        for (auto p:token_) result.push_back(*groups_[root(p)].label);\n\
    \        return result;\n    }\n    template<class Emit>\n    void for_each_label(Emit\
    \ emit) const {\n        for (const auto& [label,p]:active_) emit(label,groups_[p].active);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/GlobalRelabelArray.hpp
  requiredBy:
  - tests/daily_global_relabel.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/GlobalRelabelArray.hpp
layout: document
title: "\u914D\u5217\u5168\u4F53\u306E\u540C\u5024\u7F6E\u63DB\u3068\u70B9\u4EE3\u5165"
---

ラベル付き配列に、一つのラベルを全て別のラベルに置き換える操作や、二つのラベルを全体で交換する操作が与えられる。
点への直接の代入も行いながら、各位置のラベルや各ラベルの個数を求める。

## API

- `GlobalRelabelArray<Label,Less>(a,less)`：初期ラベル列と比較関数から構築する。
- `replace_all(x,y)`：全ての $x$ を $y$ に変更し、実際に変わった個数を返す。元ラベルがなければ 0、比較上同じ二つのラベル間でも 0。
- `swap_labels(x,y)`：全ての $x$ を $y$、全ての $y$ を $x$ に同時に置き換える。
- `set(i,x)`、`get(i)`：位置 $i$ のラベルを代入・取得する。i は 0 始まりで範囲外は `std::out_of_range`。
  取得は格納したラベル表現のコピー。同値な別表現への代入は変更なしで `false`。
- `count(x)`、`distinct()`、`size()`：指定ラベルの個数、異なるラベルの個数、配列長。
- `materialize()`：その時点のラベル列を復元する。
- `for_each_label(emit)`：現在出現する各ラベルと群の個数を比較順に渡す。列挙中に配列を変更しない。
- `allocated_groups()`：これまでに割り当てた、併合済み・消滅済みのものを含む内部グループの個数。

比較器は狭義弱順序とし、どちらも相手より前でない値は同じラベルとして扱う。全体置換で既存ラベルへ統合したときは統合先の表現を使う。一方のラベルがない交換は、もう一方をそのラベルへ置き換える。
位置は固定で、区間だけを塗り替える操作や配列長の変更には対応しない。
[ABC342 C](https://atcoder.jp/contests/abc342/tasks/abc342_c) は、全体の置換のみを行って最後に復元する場合。

## 計算量

$N$ を配列長、$D$ を現在のラベル種類数、$G$ を累積して生成されたグループ数とする。
全体置換・交換・個数照会は $O(\log(D+2))$。点代入はこれに $O(\alpha(G))$ の償却時間を加える。
点取得は償却 $O(\alpha(G))$、復元は償却 $O(N\alpha(G))$。
領域は $O(N+G)$。比較と値コピーは定数時間とする。

同じラベルの出現はグループを参照する。全体の置換はグループの改名または併合で済み、
各位置を列挙しない。点代入で別グループへ移っても、以前のグループは分割しない。
