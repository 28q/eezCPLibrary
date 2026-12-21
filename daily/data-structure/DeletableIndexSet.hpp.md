---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_version_bits_and_intervals.cpp
    title: tests/daily_version_bits_and_intervals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DeletableIndexSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DeletableIndexSet.hpp
  bundledCode: "#line 2 \"daily/data-structure/DeletableIndexSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DeletableIndexSet.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DeletableIndexSet {\n   \
    \ using S=std::size_t;\n    std::vector<S> parent_,weight_,first_,last_;\n   \
    \ std::vector<bool> dead_;\n    S alive_;\n    S root(S i) {\n        S p=i;while(parent_[p]!=p)p=parent_[p];\n\
    \        while(i!=p){S next=parent_[i];parent_[i]=p;i=next;}\n        return p;\n\
    \    }\n    void join(S a,S b){\n        a=root(a);b=root(b);if(a==b)return;\n\
    \        if(weight_[a]<weight_[b]){S c=a;a=b;b=c;}\n        parent_[b]=a;weight_[a]+=weight_[b];\n\
    \        if(first_[b]<first_[a])first_[a]=first_[b];\n        if(last_[a]<last_[b])last_[a]=last_[b];\n\
    \    }\n\npublic:\n    explicit DeletableIndexSet(S n):parent_(n),weight_(n,1),first_(n),last_(n),dead_(n),alive_(n){\n\
    \        std::iota(parent_.begin(),parent_.end(),S(0));first_=last_=parent_;\n\
    \    }\n    S size() const{return dead_.size();}\n    S remaining() const{return\
    \ alive_;}\n    bool contains(S i) const{return i<size()&&!dead_[i];}\n    bool\
    \ erase(S i){\n        if(i>=size())throw std::out_of_range(\"DeletableIndexSet\
    \ point\");\n        if(dead_[i])return false;\n        dead_[i]=true;--alive_;\n\
    \        if(i&&dead_[i-1])join(i,i-1);\n        if(i+1<size()&&dead_[i+1])join(i,i+1);\n\
    \        return true;\n    }\n    // Least live index >= i, or size().\n    S\
    \ next(S i) {\n        if(i>size())throw std::out_of_range(\"DeletableIndexSet\
    \ boundary\");\n        return i<size()&&dead_[i] ? last_[root(i)]+1 : i;\n  \
    \  }\n    // Greatest live index < r, or nullopt.\n    std::optional<S> previous(S\
    \ r){\n        if(r>size())throw std::out_of_range(\"DeletableIndexSet boundary\"\
    );\n        if(!r)return std::nullopt;\n        --r;\n        if(dead_[r]){\n\
    \            r=first_[root(r)];\n            if(!r)return std::nullopt;\n    \
    \        --r;\n        }\n        return r;\n    }\n    template<class Visit>\n\
    \    S erase_each(S l,S r,Visit visit){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DeletableIndexSet range\");\n        S count=0;\n        for(S i=next(l);i<r;i=next(i)){erase(i);visit(i);++count;}\n\
    \        return count;\n    }\n    S erase_range(S l,S r){return erase_each(l,r,[](S){});}\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DeletableIndexSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DeletableIndexSet.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DeletableIndexSet {\n   \
    \ using S=std::size_t;\n    std::vector<S> parent_,weight_,first_,last_;\n   \
    \ std::vector<bool> dead_;\n    S alive_;\n    S root(S i) {\n        S p=i;while(parent_[p]!=p)p=parent_[p];\n\
    \        while(i!=p){S next=parent_[i];parent_[i]=p;i=next;}\n        return p;\n\
    \    }\n    void join(S a,S b){\n        a=root(a);b=root(b);if(a==b)return;\n\
    \        if(weight_[a]<weight_[b]){S c=a;a=b;b=c;}\n        parent_[b]=a;weight_[a]+=weight_[b];\n\
    \        if(first_[b]<first_[a])first_[a]=first_[b];\n        if(last_[a]<last_[b])last_[a]=last_[b];\n\
    \    }\n\npublic:\n    explicit DeletableIndexSet(S n):parent_(n),weight_(n,1),first_(n),last_(n),dead_(n),alive_(n){\n\
    \        std::iota(parent_.begin(),parent_.end(),S(0));first_=last_=parent_;\n\
    \    }\n    S size() const{return dead_.size();}\n    S remaining() const{return\
    \ alive_;}\n    bool contains(S i) const{return i<size()&&!dead_[i];}\n    bool\
    \ erase(S i){\n        if(i>=size())throw std::out_of_range(\"DeletableIndexSet\
    \ point\");\n        if(dead_[i])return false;\n        dead_[i]=true;--alive_;\n\
    \        if(i&&dead_[i-1])join(i,i-1);\n        if(i+1<size()&&dead_[i+1])join(i,i+1);\n\
    \        return true;\n    }\n    // Least live index >= i, or size().\n    S\
    \ next(S i) {\n        if(i>size())throw std::out_of_range(\"DeletableIndexSet\
    \ boundary\");\n        return i<size()&&dead_[i] ? last_[root(i)]+1 : i;\n  \
    \  }\n    // Greatest live index < r, or nullopt.\n    std::optional<S> previous(S\
    \ r){\n        if(r>size())throw std::out_of_range(\"DeletableIndexSet boundary\"\
    );\n        if(!r)return std::nullopt;\n        --r;\n        if(dead_[r]){\n\
    \            r=first_[root(r)];\n            if(!r)return std::nullopt;\n    \
    \        --r;\n        }\n        return r;\n    }\n    template<class Visit>\n\
    \    S erase_each(S l,S r,Visit visit){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DeletableIndexSet range\");\n        S count=0;\n        for(S i=next(l);i<r;i=next(i)){erase(i);visit(i);++count;}\n\
    \        return count;\n    }\n    S erase_range(S l,S r){return erase_each(l,r,[](S){});}\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DeletableIndexSet.hpp
  requiredBy:
  - tests/daily_version_bits_and_intervals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DeletableIndexSet.hpp
layout: document
title: "\u524A\u9664\u3060\u3051\u306E\u96C6\u5408\u306E\u524D\u5F8C\u63A2\u7D22\u3068\
  \u7BC4\u56F2\u30B9\u30AD\u30C3\u30D7"
---

初めに全て存在する添字を削除しながら、指定境界の前後に残る添字や、指定区間で新たに削除される添字を求める。

## API

- `DeletableIndexSet(n)`：添字 $0,\ldots,N-1$ がすべて存在する状態を作る。
- `erase(i)`：新たに削除したときのみ真。二重削除は偽、範囲外なら `std::out_of_range`。
  `contains(i)` は存在判定で、範囲外なら偽。`size()` は当初の長さ、`remaining()` は残存数。
- `next(i)`：$i$ 以上の最初の生存添字。なければ $N$。`previous(r)`：$r$ より前の最後の生存添字。なければ `nullopt`。境界として `next(N)` や `previous(0)` を指定でき、$N$ を超える境界は `std::out_of_range`。
- `erase_range(l,r)` / `erase_each(l,r,visit)`：$[l,r)$ 内の残存添字を削除し、新たな削除数を返す。
  `visit` は各位置を削除した直後に昇順で呼ばれます。コールバックの返り値で停止はできない。コールバック中にこの集合を更新しないこと。逆順や範囲外の区間はコールバックより前に `std::out_of_range`。
  コールバックが例外を送出しても、それまでに済ませた削除は元に戻りません。

一度削除した位置は戻せない。前後探索は経路圧縮を行うので非 `const`。

## 計算量

構築・領域 $O(N)$。$N\ge1$ の削除と前後探索は償却 $O(\alpha(N))$。新たに $K$ 個削除する範囲操作は償却 $O((K+1)\alpha(N))$（コールバック自体の費用は別）。空の範囲でも最初の `next(l)` は行う。
