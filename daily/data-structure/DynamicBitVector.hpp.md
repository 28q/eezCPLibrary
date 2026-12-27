---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_select.cpp
    title: benchmarks/dynamic_wavelet_select.cpp
  - icon: ':warning:'
    path: tests/daily_version_bits_and_intervals.cpp
    title: tests/daily_version_bits_and_intervals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitVector.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitVector.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitVector.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicBitVector\
    \ {\n    using S=std::size_t;\n    struct Node {std::uint64_t priority=0;S a=0,b=0,len=0,ones=0;bool\
    \ bit=false,flip=false;};\n    std::vector<Node> nodes_{Node{}};\n    std::vector<S>\
    \ free_;\n    S root_=0;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n\
    \        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    S make(bool bit){\n        Node node{priority(),0,0,1,S(bit),bit,false};\n\
    \        if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}\n \
    \       S p=free_.back();free_.pop_back();nodes_[p]=node;return p;\n    }\n  \
    \  void invert(S p){\n        if(!p)return;\n        auto& n=nodes_[p];n.bit=!n.bit;n.flip=!n.flip;n.ones=n.len-n.ones;\n\
    \    }\n    void push(S p){auto& n=nodes_[p];if(n.flip){invert(n.a);invert(n.b);n.flip=false;}}\n\
    \    void pull(S p){auto& n=nodes_[p];n.len=1+nodes_[n.a].len+nodes_[n.b].len;n.ones=S(n.bit)+nodes_[n.a].ones+nodes_[n.b].ones;}\n\
    \    S merge(S a,S b){\n        if(!a||!b)return a?a:b;\n        if(nodes_[a].priority<nodes_[b].priority){\n\
    \            push(a);nodes_[a].b=merge(nodes_[a].b,b);pull(a);return a;\n    \
    \    }\n        push(b);nodes_[b].a=merge(a,nodes_[b].a);pull(b);return b;\n \
    \   }\n    std::pair<S,S> split(S p,S k){\n        if(!p)return {0,0};\n     \
    \   push(p);auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        if(k<=left){auto\
    \ [a,b]=split(n.a,k);n.a=b;pull(p);return {a,p};}\n        auto [a,b]=split(n.b,k-left-1);n.b=a;pull(p);return\
    \ {p,b};\n    }\n    S count(S p,bool effective_one) const{return effective_one?nodes_[p].ones:nodes_[p].len-nodes_[p].ones;}\n\
    \    S prefix(S p,S r,bool bit,bool inv) const{\n        if(!r)return 0;\n   \
    \     const auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        const bool\
    \ child_inv=inv!=n.flip;\n        if(r<=left)return prefix(n.a,r,bit,child_inv);\n\
    \        return count(n.a,bit!=child_inv)+((n.bit!=inv)==bit)+prefix(n.b,r-left-1,bit,child_inv);\n\
    \    }\n    S select(S p,S k,bool bit,bool inv) const {\n        const auto& n=nodes_[p];\n\
    \        const bool child_inv=inv!=n.flip;\n        const S good=count(n.a,bit!=child_inv);\n\
    \        if(k<good)return select(n.a,k,bit,child_inv);\n        k-=good;\n   \
    \     const bool own=(n.bit!=inv)==bit;\n        const S left=nodes_[n.a].len;\n\
    \        if(own&&!k)return left;\n        return left+1+select(n.b,k-own,bit,child_inv);\n\
    \    }\n\npublic:\n    explicit DynamicBitVector(std::uint64_t seed=0x85bbcb1206ac784fULL):seed_(seed){}\n\
    \    explicit DynamicBitVector(const std::vector<bool>& bits,std::uint64_t seed=0x85bbcb1206ac784fULL)\n\
    \        :DynamicBitVector(seed){\n        if(bits.size()>=nodes_.max_size())throw\
    \ std::length_error(\"DynamicBitVector size\");\n        nodes_.reserve(bits.size()+1);\n\
    \        for(bool x:bits)root_=merge(root_,make(x));\n    }\n    S size() const{return\
    \ nodes_[root_].len;}\n    S rank(S r,bool bit=true) const {\n        if(r>size())throw\
    \ std::out_of_range(\"DynamicBitVector rank\");\n        return prefix(root_,r,bit,false);\n\
    \    }\n    std::optional<S> select(S k,bool bit=true) const{\n        if(k>=count(root_,bit))return\
    \ std::nullopt;\n        return select(root_,k,bit,false);\n    }\n    bool get(S\
    \ i) const{\n        if(i>=size())throw std::out_of_range(\"DynamicBitVector point\"\
    );\n        return rank(i+1)!=rank(i);\n    }\n    void insert(S i,bool bit){\n\
    \        if(i>size())throw std::out_of_range(\"DynamicBitVector insert\");\n \
    \       S point=make(bit);\n        auto [a,b]=split(root_,i);\n        root_=merge(merge(a,point),b);\n\
    \    }\n    bool erase(S i){\n        if(i>=size())throw std::out_of_range(\"\
    DynamicBitVector erase\");\n        auto [a,b]=split(root_,i);auto [point,c]=split(b,1);\n\
    \        const auto bit=nodes_[point].bit;free_.push_back(point);root_=merge(a,c);return\
    \ bit;\n    }\n    void flip(S l,S r){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DynamicBitVector range\");\n        if(l==r)return;\n        auto [a,b]=split(root_,l);auto\
    \ [mid,c]=split(b,r-l);\n        invert(mid);root_=merge(merge(a,mid),c);\n  \
    \  }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitVector.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitVector.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicBitVector\
    \ {\n    using S=std::size_t;\n    struct Node {std::uint64_t priority=0;S a=0,b=0,len=0,ones=0;bool\
    \ bit=false,flip=false;};\n    std::vector<Node> nodes_{Node{}};\n    std::vector<S>\
    \ free_;\n    S root_=0;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n\
    \        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    S make(bool bit){\n        Node node{priority(),0,0,1,S(bit),bit,false};\n\
    \        if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}\n \
    \       S p=free_.back();free_.pop_back();nodes_[p]=node;return p;\n    }\n  \
    \  void invert(S p){\n        if(!p)return;\n        auto& n=nodes_[p];n.bit=!n.bit;n.flip=!n.flip;n.ones=n.len-n.ones;\n\
    \    }\n    void push(S p){auto& n=nodes_[p];if(n.flip){invert(n.a);invert(n.b);n.flip=false;}}\n\
    \    void pull(S p){auto& n=nodes_[p];n.len=1+nodes_[n.a].len+nodes_[n.b].len;n.ones=S(n.bit)+nodes_[n.a].ones+nodes_[n.b].ones;}\n\
    \    S merge(S a,S b){\n        if(!a||!b)return a?a:b;\n        if(nodes_[a].priority<nodes_[b].priority){\n\
    \            push(a);nodes_[a].b=merge(nodes_[a].b,b);pull(a);return a;\n    \
    \    }\n        push(b);nodes_[b].a=merge(a,nodes_[b].a);pull(b);return b;\n \
    \   }\n    std::pair<S,S> split(S p,S k){\n        if(!p)return {0,0};\n     \
    \   push(p);auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        if(k<=left){auto\
    \ [a,b]=split(n.a,k);n.a=b;pull(p);return {a,p};}\n        auto [a,b]=split(n.b,k-left-1);n.b=a;pull(p);return\
    \ {p,b};\n    }\n    S count(S p,bool effective_one) const{return effective_one?nodes_[p].ones:nodes_[p].len-nodes_[p].ones;}\n\
    \    S prefix(S p,S r,bool bit,bool inv) const{\n        if(!r)return 0;\n   \
    \     const auto& n=nodes_[p];const S left=nodes_[n.a].len;\n        const bool\
    \ child_inv=inv!=n.flip;\n        if(r<=left)return prefix(n.a,r,bit,child_inv);\n\
    \        return count(n.a,bit!=child_inv)+((n.bit!=inv)==bit)+prefix(n.b,r-left-1,bit,child_inv);\n\
    \    }\n    S select(S p,S k,bool bit,bool inv) const {\n        const auto& n=nodes_[p];\n\
    \        const bool child_inv=inv!=n.flip;\n        const S good=count(n.a,bit!=child_inv);\n\
    \        if(k<good)return select(n.a,k,bit,child_inv);\n        k-=good;\n   \
    \     const bool own=(n.bit!=inv)==bit;\n        const S left=nodes_[n.a].len;\n\
    \        if(own&&!k)return left;\n        return left+1+select(n.b,k-own,bit,child_inv);\n\
    \    }\n\npublic:\n    explicit DynamicBitVector(std::uint64_t seed=0x85bbcb1206ac784fULL):seed_(seed){}\n\
    \    explicit DynamicBitVector(const std::vector<bool>& bits,std::uint64_t seed=0x85bbcb1206ac784fULL)\n\
    \        :DynamicBitVector(seed){\n        if(bits.size()>=nodes_.max_size())throw\
    \ std::length_error(\"DynamicBitVector size\");\n        nodes_.reserve(bits.size()+1);\n\
    \        for(bool x:bits)root_=merge(root_,make(x));\n    }\n    S size() const{return\
    \ nodes_[root_].len;}\n    S rank(S r,bool bit=true) const {\n        if(r>size())throw\
    \ std::out_of_range(\"DynamicBitVector rank\");\n        return prefix(root_,r,bit,false);\n\
    \    }\n    std::optional<S> select(S k,bool bit=true) const{\n        if(k>=count(root_,bit))return\
    \ std::nullopt;\n        return select(root_,k,bit,false);\n    }\n    bool get(S\
    \ i) const{\n        if(i>=size())throw std::out_of_range(\"DynamicBitVector point\"\
    );\n        return rank(i+1)!=rank(i);\n    }\n    void insert(S i,bool bit){\n\
    \        if(i>size())throw std::out_of_range(\"DynamicBitVector insert\");\n \
    \       S point=make(bit);\n        auto [a,b]=split(root_,i);\n        root_=merge(merge(a,point),b);\n\
    \    }\n    bool erase(S i){\n        if(i>=size())throw std::out_of_range(\"\
    DynamicBitVector erase\");\n        auto [a,b]=split(root_,i);auto [point,c]=split(b,1);\n\
    \        const auto bit=nodes_[point].bit;free_.push_back(point);root_=merge(a,c);return\
    \ bit;\n    }\n    void flip(S l,S r){\n        if(l>r||r>size())throw std::out_of_range(\"\
    DynamicBitVector range\");\n        if(l==r)return;\n        auto [a,b]=split(root_,l);auto\
    \ [mid,c]=split(b,r-l);\n        invert(mid);root_=merge(merge(a,mid),c);\n  \
    \  }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicBitVector.hpp
  requiredBy:
  - benchmarks/dynamic_wavelet_select.cpp
  - tests/daily_version_bits_and_intervals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicBitVector.hpp
layout: document
title: "\u633F\u5165\u524A\u9664\u3064\u304D\u30D3\u30C3\u30C8\u5217\u306E rank\u30FB\
  select"
---

ビット列に対してビットの挿入・削除や区間反転を行い、指定ビットの個数や $k$ 番目の出現位置を求める。

## API

- `DynamicBitVector(seed)` または `DynamicBitVector(bits,seed)`：空または `std::vector<bool>` から構築する。seed は省略可能。
- `insert(i,bit)`：現在の位置 $i$ の前にビットを挿入して後ろをずらします。$i=N$ なら末尾追加。
  `erase(i)`：現在の位置のビットを削除し、その値を返します。`size()` は現在の長さ。
- `flip(l,r)`：$[l,r)$ を反転。`get(i)`：点の値。
- `rank(r,bit)`：$[0,r)$ 内の指定ビット数。`select(k,bit)`：指定ビットの $0$ 始まりで $k$ 番目の位置。
  指定ビットの既定は $1$。`rank(0,bit)` は $0$、`rank(size(),bit)` は列全体の個数。
  指定順位が存在しない `select` は `nullopt` で、範囲外の位置・区間の指定は `std::out_of_range`。添字は $0$ 始まりで、挿入以外の点操作は $[0,N)$。`erase` の返り値は反転後の現在のビット。

## 計算量

現在の長さを $N$ とすると、ランダムな優先度のモデルで木をたどる操作は期待 $O(\log N)$（$N\le1$ では定数時間）。挿入時の節点配列と削除時の再利用リストの拡張は償却。初期構築は期待 $O(N\log N)$。$N\le1$ の構築は定数時間。
領域 $O(P)$（$P$ は過去の最大長）。木が偏った場合の一操作は最悪 $O(N)$。空の反転、`rank(0,bit)`、存在しない順位の `select` は定数時間。固定 seed を知る相手に対する均衡は保証しません。
