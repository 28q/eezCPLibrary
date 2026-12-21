---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_closest_equal_pair.cpp
    title: tests/daily_online_closest_equal_pair.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineClosestEqualPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineClosestEqualPair.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineClosestEqualPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineClosestEqualPair.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Online point replacement and closest\
    \ pair of equal keys in a range.\n// Only edges between consecutive occurrences\
    \ of a key are needed.\ntemplate<class Key,class Less=std::less<Key>>\nclass OnlineClosestEqualPair\
    \ {\n    struct Block { std::vector<int> order,best; };\n    std::vector<Key>\
    \ values_;\n    std::map<Key,std::set<int>,Less> positions_;\n    int width_;\n\
    \    std::vector<int> prev_,next_;\n    std::vector<Block> blocks_;\n\n    static\
    \ std::vector<Key> input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"closest equal length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int b) {\n        if (b<0) throw std::invalid_argument(\"\
    closest equal block width\");\n        return b?b:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    void check(int i) const {\n        if (i<0 || i>=size()) throw std::out_of_range(\"\
    closest equal position\");\n    }\n    bool order(int i,int j) const { return\
    \ std::pair{next_[i],i}<std::pair{next_[j],j}; }\n    int better(int i,int j)\
    \ const {\n        if (i<0) return j;\n        if (j<0) return i;\n        const\
    \ auto a=next_[i]-i,b=next_[j]-j;\n        return a<b || (a==b && i<j)?i:j;\n\
    \    }\n    void rebuild(Block& b) const {\n        b.best.resize(b.order.size());\n\
    \        int p=-1;\n        for (std::size_t i=0;i<b.order.size();++i) b.best[i]=p=better(p,b.order[i]);\n\
    \    }\n    void change_next(int i,int j) {\n        if (i<0 || next_[i]==j) return;\n\
    \        auto& b=blocks_[i/width_];\n        auto less=[&](int a,int c){return\
    \ order(a,c);};\n        if (next_[i]>=0) b.order.erase(std::lower_bound(b.order.begin(),b.order.end(),i,less));\n\
    \        next_[i]=j;\n        if (j>=0) b.order.insert(std::lower_bound(b.order.begin(),b.order.end(),i,less),i);\n\
    \        rebuild(b);\n    }\npublic:\n    struct Hit {\n        int distance,first,second;\n\
    \        bool operator==(const Hit&) const=default;\n    };\n    explicit OnlineClosestEqualPair(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),positions_(std::move(less)),width_(block_width(size(),width)),\n\
    \         prev_(a.size(),-1),next_(a.size(),-1),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for(int i=0;i<size();++i) {\n            auto& p=positions_[values_[i]];\n\
    \            if(!p.empty()) { const int j=*p.rbegin(); prev_[i]=j; next_[j]=i;\
    \ }\n            p.emplace_hint(p.end(),i);\n        }\n        for (std::size_t\
    \ k=0;k<blocks_.size();++k) {\n            auto& b=blocks_[k];\n            const\
    \ int l=static_cast<int>(k)*width_,len=std::min(width_,size()-l);\n          \
    \  b.order.reserve(len);\n            b.best.reserve(len);\n            for(int\
    \ i=l;i<l+len;++i) if(next_[i]>=0) b.order.push_back(i);\n            std::sort(b.order.begin(),b.order.end(),[&](int\
    \ a,int c){return order(a,c);});\n            rebuild(b);\n        }\n    }\n\
    \    int size() const { return static_cast<int>(values_.size()); }\n    Key get(int\
    \ i) const { check(i); return values_[i]; }\n    std::optional<int> previous_equal(int\
    \ i) const {\n        check(i);\n        return prev_[i]>=0?std::optional<int>(prev_[i]):std::nullopt;\n\
    \    }\n    std::optional<int> next_equal(int i) const {\n        check(i);\n\
    \        return next_[i]>=0?std::optional<int>(next_[i]):std::nullopt;\n    }\n\
    \    bool set(int i,const Key& x) {\n        check(i);\n        auto old=positions_.find(values_[i]),added=positions_.try_emplace(x).first;\n\
    \        if (old==added) return false;\n\n        const int p=prev_[i],q=next_[i];\n\
    \        auto& dst=added->second;\n        const auto it=dst.insert(i).first,after=std::next(it);\n\
    \        const int a=it==dst.begin()?-1:*std::prev(it),b=after==dst.end()?-1:*after;\n\
    \        auto& src=old->second;\n        src.erase(i);\n        if(src.empty())\
    \ positions_.erase(old);\n\n        change_next(p,q);\n        change_next(a,i);\n\
    \        change_next(i,b);\n        if(q>=0) prev_[q]=p;\n        if(b>=0) prev_[b]=i;\n\
    \        prev_[i]=a;\n        values_[i]=x;\n        return true;\n    }\n   \
    \ std::optional<Hit> query(int l,int r) const {\n        if(l<0 || l>r || r>size())\
    \ throw std::out_of_range(\"closest equal range\");\n        int i=l,best=-1;\n\
    \        auto one=[&](int p) {\n            if(next_[p]>=0 && next_[p]<r) best=better(best,p);\n\
    \        };\n        auto hit=[&]() -> Hit { return {next_[best]-best,best,next_[best]};\
    \ };\n        auto optimal=[&]() { return best>=0 && next_[best]-best==1; };\n\
    \        while(i<r && i%width_) { one(i++); if(optimal()) return hit(); }\n  \
    \      while(r-i>=width_) {\n            const auto& block=blocks_[i/width_];\n\
    \            const auto a=std::lower_bound(block.order.begin(),block.order.end(),r,\n\
    \                                          [&](int p,int x){return next_[p]<x;});\n\
    \            if(a!=block.order.begin()) best=better(best,block.best[a-block.order.begin()-1]);\n\
    \            if(optimal()) return hit();\n            i+=width_;\n        }\n\
    \        while(i<r) { one(i++); if(optimal()) return hit(); }\n        return\
    \ best<0?std::nullopt:std::optional<Hit>(hit());\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineClosestEqualPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineClosestEqualPair.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Online point replacement and closest\
    \ pair of equal keys in a range.\n// Only edges between consecutive occurrences\
    \ of a key are needed.\ntemplate<class Key,class Less=std::less<Key>>\nclass OnlineClosestEqualPair\
    \ {\n    struct Block { std::vector<int> order,best; };\n    std::vector<Key>\
    \ values_;\n    std::map<Key,std::set<int>,Less> positions_;\n    int width_;\n\
    \    std::vector<int> prev_,next_;\n    std::vector<Block> blocks_;\n\n    static\
    \ std::vector<Key> input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"closest equal length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int b) {\n        if (b<0) throw std::invalid_argument(\"\
    closest equal block width\");\n        return b?b:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    void check(int i) const {\n        if (i<0 || i>=size()) throw std::out_of_range(\"\
    closest equal position\");\n    }\n    bool order(int i,int j) const { return\
    \ std::pair{next_[i],i}<std::pair{next_[j],j}; }\n    int better(int i,int j)\
    \ const {\n        if (i<0) return j;\n        if (j<0) return i;\n        const\
    \ auto a=next_[i]-i,b=next_[j]-j;\n        return a<b || (a==b && i<j)?i:j;\n\
    \    }\n    void rebuild(Block& b) const {\n        b.best.resize(b.order.size());\n\
    \        int p=-1;\n        for (std::size_t i=0;i<b.order.size();++i) b.best[i]=p=better(p,b.order[i]);\n\
    \    }\n    void change_next(int i,int j) {\n        if (i<0 || next_[i]==j) return;\n\
    \        auto& b=blocks_[i/width_];\n        auto less=[&](int a,int c){return\
    \ order(a,c);};\n        if (next_[i]>=0) b.order.erase(std::lower_bound(b.order.begin(),b.order.end(),i,less));\n\
    \        next_[i]=j;\n        if (j>=0) b.order.insert(std::lower_bound(b.order.begin(),b.order.end(),i,less),i);\n\
    \        rebuild(b);\n    }\npublic:\n    struct Hit {\n        int distance,first,second;\n\
    \        bool operator==(const Hit&) const=default;\n    };\n    explicit OnlineClosestEqualPair(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),positions_(std::move(less)),width_(block_width(size(),width)),\n\
    \         prev_(a.size(),-1),next_(a.size(),-1),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for(int i=0;i<size();++i) {\n            auto& p=positions_[values_[i]];\n\
    \            if(!p.empty()) { const int j=*p.rbegin(); prev_[i]=j; next_[j]=i;\
    \ }\n            p.emplace_hint(p.end(),i);\n        }\n        for (std::size_t\
    \ k=0;k<blocks_.size();++k) {\n            auto& b=blocks_[k];\n            const\
    \ int l=static_cast<int>(k)*width_,len=std::min(width_,size()-l);\n          \
    \  b.order.reserve(len);\n            b.best.reserve(len);\n            for(int\
    \ i=l;i<l+len;++i) if(next_[i]>=0) b.order.push_back(i);\n            std::sort(b.order.begin(),b.order.end(),[&](int\
    \ a,int c){return order(a,c);});\n            rebuild(b);\n        }\n    }\n\
    \    int size() const { return static_cast<int>(values_.size()); }\n    Key get(int\
    \ i) const { check(i); return values_[i]; }\n    std::optional<int> previous_equal(int\
    \ i) const {\n        check(i);\n        return prev_[i]>=0?std::optional<int>(prev_[i]):std::nullopt;\n\
    \    }\n    std::optional<int> next_equal(int i) const {\n        check(i);\n\
    \        return next_[i]>=0?std::optional<int>(next_[i]):std::nullopt;\n    }\n\
    \    bool set(int i,const Key& x) {\n        check(i);\n        auto old=positions_.find(values_[i]),added=positions_.try_emplace(x).first;\n\
    \        if (old==added) return false;\n\n        const int p=prev_[i],q=next_[i];\n\
    \        auto& dst=added->second;\n        const auto it=dst.insert(i).first,after=std::next(it);\n\
    \        const int a=it==dst.begin()?-1:*std::prev(it),b=after==dst.end()?-1:*after;\n\
    \        auto& src=old->second;\n        src.erase(i);\n        if(src.empty())\
    \ positions_.erase(old);\n\n        change_next(p,q);\n        change_next(a,i);\n\
    \        change_next(i,b);\n        if(q>=0) prev_[q]=p;\n        if(b>=0) prev_[b]=i;\n\
    \        prev_[i]=a;\n        values_[i]=x;\n        return true;\n    }\n   \
    \ std::optional<Hit> query(int l,int r) const {\n        if(l<0 || l>r || r>size())\
    \ throw std::out_of_range(\"closest equal range\");\n        int i=l,best=-1;\n\
    \        auto one=[&](int p) {\n            if(next_[p]>=0 && next_[p]<r) best=better(best,p);\n\
    \        };\n        auto hit=[&]() -> Hit { return {next_[best]-best,best,next_[best]};\
    \ };\n        auto optimal=[&]() { return best>=0 && next_[best]-best==1; };\n\
    \        while(i<r && i%width_) { one(i++); if(optimal()) return hit(); }\n  \
    \      while(r-i>=width_) {\n            const auto& block=blocks_[i/width_];\n\
    \            const auto a=std::lower_bound(block.order.begin(),block.order.end(),r,\n\
    \                                          [&](int p,int x){return next_[p]<x;});\n\
    \            if(a!=block.order.begin()) best=better(best,block.best[a-block.order.begin()-1]);\n\
    \            if(optimal()) return hit();\n            i+=width_;\n        }\n\
    \        while(i<r) { one(i++); if(optimal()) return hit(); }\n        return\
    \ best<0?std::nullopt:std::optional<Hit>(hit());\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineClosestEqualPair.hpp
  requiredBy:
  - tests/daily_online_closest_equal_pair.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineClosestEqualPair.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u5185\u3067\u6700\u3082\u8FD1\
  \u3044\u540C\u5024\u30DA\u30A2"
---

ラベル列に点代入と区間照会が与えられる。
照会範囲 $[l,r)$ の中で等しい値を持つ二つの位置のうち、
位置の差が最小のものを求める。

## API

- `OnlineClosestEqualPair<Key,Less>(a,width,less)`：初期列を渡す。ブロック幅 `width=0` は平方根程度の既定値。
- `set(i,x)`、`get(i)`：位置の値を代入・参照する。同値なラベルへの代入は `false` を返し、`get(i)` が返す元の値も変わりません。
- `query(l,r)`：`{distance,first,second}`。両端は $0$ 始まりで、区間は半開。
  距離が最小の組が複数なら左の位置が小さいもの。該当しない場合は `nullopt`。
- `previous_equal(i)`、`next_equal(i)`：同じラベルが前後で最も近くに現れる位置。なければ `nullopt`。
- `size()`：列の長さ。

同値性は `Less` の両方向で比較が偽になることです。`Less` には狭義弱順序を渡します。
距離はラベルの値の差ではなく、二つの位置の差です。
オンラインで更新・照会でき、代入されるラベルを事前に知る必要はない。
[Codeforces 522D](https://codeforces.com/problemset/problem/522/D) は更新がない場合の例。
大きな静的入力では、右端の昇順で処理する掃き出しとセグメント木の方が軽い。

## 計算量

$N$ 要素、幅 $B$ のブロックについて構築 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。
点代入 $O(B+\log(N+1))$、長さ $L$ の区間照会 $O(B+(1+L/B)\log(B+1))$。
前後の同値位置の照会は $O(1)$。ラベルの比較・コピー・代入を $O(1)$ とした計算量です。

最短距離の候補は、同じラベルの連続する出現だけでよい。
各ブロックで候補を次の出現位置の順に並べ、接頭辞ごとの最短候補を記録する。
点代入で変わる後続位置は三つ以下なので、そのブロックだけを更新する。
