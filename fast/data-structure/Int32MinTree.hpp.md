---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/point_segment_trees.cpp
    title: benchmarks/point_segment_trees.cpp
  - icon: ':warning:'
    path: tests/int32_min_tree.cpp
    title: tests/int32_min_tree.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
    title: verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/Int32MinTree.hpp
  bundledCode: "#line 2 \"fast/data-structure/Int32MinTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html\n\
    #ifndef __AVX2__\n#error \"Int32MinTree requires AVX2 (-mavx2).\"\n#endif\n#include\
    \ <bit>\n#include <cassert>\n#include <climits>\n#include <stdexcept>\n#include\
    \ <immintrin.h>\n#include <utility>\n#include <vector>\nnamespace eez::fast {\n\
    class Int32MinTree {\n    static_assert(sizeof(int)==4);\n    struct alignas(32)\
    \ Group { int x[8]; };\n    using V=__m256i;\n    int n_;\n    std::vector<std::vector<Group>>\
    \ a_;\n    static V inf(){return _mm256_set1_epi32(INT_MAX);}\n    static V load(const\
    \ Group& g){return _mm256_load_si256(reinterpret_cast<const V*>(&g));}\n    static\
    \ int horizontal(V x){\n        __m128i v=_mm_min_epi32(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));\n\
    \        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0x4e));\n        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0xb1));\n\
    \        return _mm_cvtsi128_si32(v);\n    }\n    static V clip(V x,int lo,int\
    \ hi){\n        const auto i=_mm256_setr_epi32(0,1,2,3,4,5,6,7);\n        auto\
    \ ok=_mm256_and_si256(_mm256_cmpgt_epi32(i,_mm256_set1_epi32(lo-1)),\n       \
    \                         _mm256_cmpgt_epi32(_mm256_set1_epi32(hi),i));\n    \
    \    return _mm256_blendv_epi8(inf(),x,ok);\n    }\n    static unsigned less(V\
    \ x,V threshold){return static_cast<unsigned>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(threshold,x))));}\n\
    \    static std::vector<Group> filled(unsigned n){\n        Group g{};\n     \
    \   _mm256_store_si256(reinterpret_cast<V*>(&g),inf());\n        return std::vector<Group>(n,g);\n\
    \    }\n    int descend(unsigned h,unsigned node,V bound,bool left)const {\n \
    \       while(h){\n            const unsigned b=less(load(a_[--h][node]),bound);\n\
    \            node=node*8+(left?std::countr_zero(b):std::bit_width(b)-1);\n   \
    \     }\n        return static_cast<int>(node);\n    }\npublic:\n    explicit\
    \ Int32MinTree(const std::vector<int>& v={}):n_(0){\n        if(v.size()>static_cast<unsigned>(INT_MAX))\
    \ throw std::length_error(\"Int32MinTree size\");\n        n_=static_cast<int>(v.size());\n\
    \        unsigned g=(v.size()+7)/8;\n        if(!g)return;\n        a_.push_back(filled(g));\n\
    \        for(unsigned i=0;i<v.size();++i)a_[0][i/8].x[i%8]=v[i];\n        while(g>1){\n\
    \            auto next=filled((g+7)/8);\n            for(unsigned i=0;i<g;++i)next[i/8].x[i%8]=horizontal(load(a_.back()[i]));\n\
    \            g=(g+7)/8;\n            a_.push_back(std::move(next));\n        }\n\
    \        top_=horizontal(load(a_.back()[0]));\n    }\n    int get(int i)const\
    \ {assert(0<=i&&i<n_);return a_[0][i/8].x[i%8];}\n    int all_prod()const{return\
    \ top_;}\n    void set(int i,int x){\n        assert(0<=i&&i<n_);\n        unsigned\
    \ p=i;\n        for(unsigned h=0;h<a_.size();++h){\n            auto& g=a_[h][p/8];\n\
    \            const int old=g.x[p%8];\n            if(old==x)return;\n        \
    \    g.x[p%8]=x;p/=8;\n            const bool last=h+1==a_.size();\n         \
    \   const int mn=last?top_:a_[h+1][p/8].x[p%8];\n            // If neither value\
    \ contributes to the minimum, no ancestor changes.\n            if(x>=mn&&old>mn)return;\n\
    \            x=x<mn?x:horizontal(load(g));\n        }\n        top_=x;\n    }\n\
    \    int prod(int l,int r)const {\n        assert(0<=l&&l<=r&&r<=n_);\n      \
    \  if(l==r)return INT_MAX;\n        if(l+1==r)return get(l);\n        V v=inf();\n\
    \        unsigned x=l,y=r;\n        // Carry only complete groups up; accumulate\
    \ fringe lanes in one vector.\n        for(unsigned h=0;x<y;++h){\n          \
    \  const auto& a=a_[h];\n            if(x/8==(y-1)/8){\n                v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,(y-1)%8+1));\n\
    \                break;\n            }\n            if(x%8)v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,8));\n\
    \            if(y%8)v=_mm256_min_epi32(v,clip(load(a[y/8]),0,y%8));\n        \
    \    x=(x+7)/8;y/=8;\n        }\n        return horizontal(v);\n    }\n    //\
    \ Smallest i>=l with a[i]<bound, n if none.\n    int first_less(int l,int bound)const{\n\
    \        assert(0<=l&&l<=n_);\n        if(l==n_)return n_;\n        auto b=_mm256_set1_epi32(bound);\n\
    \        unsigned x=l;\n        for(unsigned h=0;h<a_.size();++h){\n         \
    \   auto& a=a_[h];\n            if(x/8>=a.size())break;\n            if(unsigned\
    \ mask=less(load(a[x/8]),b)&(255u<<(x%8)))return descend(h,(x&~7u)+std::countr_zero(mask),b,true);\n\
    \            x=x/8+1;\n        }\n        return n_;\n    }\n    // Largest i<r\
    \ with a[i]<bound, -1 if none.\n    int last_less(int r,int bound)const{\n   \
    \     assert(0<=r&&r<=n_);\n        auto b=_mm256_set1_epi32(bound);\n       \
    \ unsigned x=r;\n        for(unsigned h=0;x;++h){\n            auto& a=a_[h];\n\
    \            const unsigned p=(x-1)/8, k=(x-1)%8+1;\n            if(unsigned mask=less(load(a[p]),b)&((1u<<k)-1))return\
    \ descend(h,p*8+std::bit_width(mask)-1,b,false);\n            x=p;\n        }\n\
    \        return -1;\n    }\nprivate:\n    int top_=INT_MAX;\n};\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/Int32MinTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html\n\
    #ifndef __AVX2__\n#error \"Int32MinTree requires AVX2 (-mavx2).\"\n#endif\n#include\
    \ <bit>\n#include <cassert>\n#include <climits>\n#include <stdexcept>\n#include\
    \ <immintrin.h>\n#include <utility>\n#include <vector>\nnamespace eez::fast {\n\
    class Int32MinTree {\n    static_assert(sizeof(int)==4);\n    struct alignas(32)\
    \ Group { int x[8]; };\n    using V=__m256i;\n    int n_;\n    std::vector<std::vector<Group>>\
    \ a_;\n    static V inf(){return _mm256_set1_epi32(INT_MAX);}\n    static V load(const\
    \ Group& g){return _mm256_load_si256(reinterpret_cast<const V*>(&g));}\n    static\
    \ int horizontal(V x){\n        __m128i v=_mm_min_epi32(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));\n\
    \        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0x4e));\n        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0xb1));\n\
    \        return _mm_cvtsi128_si32(v);\n    }\n    static V clip(V x,int lo,int\
    \ hi){\n        const auto i=_mm256_setr_epi32(0,1,2,3,4,5,6,7);\n        auto\
    \ ok=_mm256_and_si256(_mm256_cmpgt_epi32(i,_mm256_set1_epi32(lo-1)),\n       \
    \                         _mm256_cmpgt_epi32(_mm256_set1_epi32(hi),i));\n    \
    \    return _mm256_blendv_epi8(inf(),x,ok);\n    }\n    static unsigned less(V\
    \ x,V threshold){return static_cast<unsigned>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(threshold,x))));}\n\
    \    static std::vector<Group> filled(unsigned n){\n        Group g{};\n     \
    \   _mm256_store_si256(reinterpret_cast<V*>(&g),inf());\n        return std::vector<Group>(n,g);\n\
    \    }\n    int descend(unsigned h,unsigned node,V bound,bool left)const {\n \
    \       while(h){\n            const unsigned b=less(load(a_[--h][node]),bound);\n\
    \            node=node*8+(left?std::countr_zero(b):std::bit_width(b)-1);\n   \
    \     }\n        return static_cast<int>(node);\n    }\npublic:\n    explicit\
    \ Int32MinTree(const std::vector<int>& v={}):n_(0){\n        if(v.size()>static_cast<unsigned>(INT_MAX))\
    \ throw std::length_error(\"Int32MinTree size\");\n        n_=static_cast<int>(v.size());\n\
    \        unsigned g=(v.size()+7)/8;\n        if(!g)return;\n        a_.push_back(filled(g));\n\
    \        for(unsigned i=0;i<v.size();++i)a_[0][i/8].x[i%8]=v[i];\n        while(g>1){\n\
    \            auto next=filled((g+7)/8);\n            for(unsigned i=0;i<g;++i)next[i/8].x[i%8]=horizontal(load(a_.back()[i]));\n\
    \            g=(g+7)/8;\n            a_.push_back(std::move(next));\n        }\n\
    \        top_=horizontal(load(a_.back()[0]));\n    }\n    int get(int i)const\
    \ {assert(0<=i&&i<n_);return a_[0][i/8].x[i%8];}\n    int all_prod()const{return\
    \ top_;}\n    void set(int i,int x){\n        assert(0<=i&&i<n_);\n        unsigned\
    \ p=i;\n        for(unsigned h=0;h<a_.size();++h){\n            auto& g=a_[h][p/8];\n\
    \            const int old=g.x[p%8];\n            if(old==x)return;\n        \
    \    g.x[p%8]=x;p/=8;\n            const bool last=h+1==a_.size();\n         \
    \   const int mn=last?top_:a_[h+1][p/8].x[p%8];\n            // If neither value\
    \ contributes to the minimum, no ancestor changes.\n            if(x>=mn&&old>mn)return;\n\
    \            x=x<mn?x:horizontal(load(g));\n        }\n        top_=x;\n    }\n\
    \    int prod(int l,int r)const {\n        assert(0<=l&&l<=r&&r<=n_);\n      \
    \  if(l==r)return INT_MAX;\n        if(l+1==r)return get(l);\n        V v=inf();\n\
    \        unsigned x=l,y=r;\n        // Carry only complete groups up; accumulate\
    \ fringe lanes in one vector.\n        for(unsigned h=0;x<y;++h){\n          \
    \  const auto& a=a_[h];\n            if(x/8==(y-1)/8){\n                v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,(y-1)%8+1));\n\
    \                break;\n            }\n            if(x%8)v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,8));\n\
    \            if(y%8)v=_mm256_min_epi32(v,clip(load(a[y/8]),0,y%8));\n        \
    \    x=(x+7)/8;y/=8;\n        }\n        return horizontal(v);\n    }\n    //\
    \ Smallest i>=l with a[i]<bound, n if none.\n    int first_less(int l,int bound)const{\n\
    \        assert(0<=l&&l<=n_);\n        if(l==n_)return n_;\n        auto b=_mm256_set1_epi32(bound);\n\
    \        unsigned x=l;\n        for(unsigned h=0;h<a_.size();++h){\n         \
    \   auto& a=a_[h];\n            if(x/8>=a.size())break;\n            if(unsigned\
    \ mask=less(load(a[x/8]),b)&(255u<<(x%8)))return descend(h,(x&~7u)+std::countr_zero(mask),b,true);\n\
    \            x=x/8+1;\n        }\n        return n_;\n    }\n    // Largest i<r\
    \ with a[i]<bound, -1 if none.\n    int last_less(int r,int bound)const{\n   \
    \     assert(0<=r&&r<=n_);\n        auto b=_mm256_set1_epi32(bound);\n       \
    \ unsigned x=r;\n        for(unsigned h=0;x;++h){\n            auto& a=a_[h];\n\
    \            const unsigned p=(x-1)/8, k=(x-1)%8+1;\n            if(unsigned mask=less(load(a[p]),b)&((1u<<k)-1))return\
    \ descend(h,p*8+std::bit_width(mask)-1,b,false);\n            x=p;\n        }\n\
    \        return -1;\n    }\nprivate:\n    int top_=INT_MAX;\n};\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/Int32MinTree.hpp
  requiredBy:
  - tests/int32_min_tree.cpp
  - benchmarks/point_segment_trees.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
documentation_of: fast/data-structure/Int32MinTree.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D32\u30D3\u30C3\u30C8\u5217\u306E\u70B9\u4EE3\u5165\
  \u30FB\u533A\u9593\u6700\u5C0F\u5024\u30FB\u95BE\u5024\u63A2\u7D22\uFF08AVX2\uFF09"
---

## 問題

**入力**：符号付き 32 ビット整数列 $a$。位置と新しい値、半開区間 $[l,r)$、または端点と閾値 $b$。

**求めるもの**：点代入を反映した区間最小値。
また、指定左端 $l$ 以降で $a_i<b$ となる最小の $i$、または指定右端 $r$ 未満で $a_i<b$ となる最大の $i$。

## API

- `Int32MinTree t(a)`：`std::vector<int>` から初期化。C++20、AVX2 対応 x86 と `-mavx2` が必要。
- `set(i,x)` で点代入。 `get(i)` で点取得、`prod(l,r)` で最小、`all_prod()` で全体の最小。空区間・空列の最小は `INT_MAX`。実値の `INT_MAX` も使用できる。
- `first_less(l,b)`：$i\ge l$ で $a_i<b$ の最小 $i$、なければ $N$。
- `last_less(r,b)`：$i<r$ で $a_i<b$ の最大 $i$、なければ $-1$。ACL の `min_left(r, x >= b)` と比較する場合は戻り値に $1$ を足す。
- 符号付き32ビットの最小値専用。更新は点代入のみ。汎用モノイド、非可換積、任意の探索述語は [BitSegmentTree](https://28q.github.io/eezCPLibrary/fast/data-structure/BitSegmentTree.hpp.html) を使う。区間加算・遅延伝播は非対応。添字・区間は呼び出し側が保証。

~~~cpp
#include "fast/data-structure/Int32MinTree.hpp"
#include <cassert>
int main(){
    eez::fast::Int32MinTree t({8,3,9,4});
    t.set(1,10);
    assert(t.prod(0,3)==8);
    assert(t.first_less(0,5)==3 && t.last_less(3,5)==-1);
}
~~~

## 原理と計算量

8 個の兄弟を 32 バイトずつ並べ、1 回のベクトル比較で扱う。
区間の端の端数をマスクで絞り、完全なグループは上の段へ送る。
端数の最小をベクトルのまま集約し、最後に水平最小を取る。
点代入でグループの最小が変わらなければそこで伝播が止まる。
閾値探索は最初に条件を満たすグループを見つけ、比較マスクから該当レーンを選ぶ。
構築・領域 $O(N)$、点代入・区間最小・閾値探索は最悪 $O(\log_8 N)$、点取得・全最小は $O(1)$。 $N\le1$ の構築・操作は定数時間。
格納領域は $N>0$ で、$N_j=\lceil N/8^j\rceil$ が $1$ になる段までの $32\sum_{j\ge 1} N_j$ バイト
（$N=1$ でも $j=1$ の32バイトを格納。管理情報と構築中の入力を除く）。

## 検証とベンチマーク

Library Checker の [Static RMQ](https://judge.yosupo.jp/problem/staticrmq) 27件で区間最小のみを、固定版のハッシュと公式 checker でローカル照合。
更新、両方向の閾値探索、8冪の前後と `INT_MIN`・`INT_MAX` は独立な直接走査でも確認した。
[共通ベンチマーク](https://28q.github.io/eezCPLibrary/fast/data-structure/BitSegmentTree.hpp.html#再現)の同じ整数列を ACL の通常の最小値セグ木と比較。
AMD EPYC 9V74、GCC 14.2、C++20、`-O3 -DNDEBUG -march=native`、1コア固定。
$Q=400{,}000$、5シードの中央値。構築を除く、単位は ms。

| $N$ | 代入率 | 区間・条件 | ACL / Int32MinTree |
|---|---:|---|---:|
| 16 | 50% | 幅 1–32、末尾で切り詰め | 5.57 / 4.60 |
| 4,093 | 0% | 一様ランダム端点 | 28.94 / 7.02 |
| 200,000 | 10% | 一様ランダム端点 | 38.95 / 9.78 |
| 200,000 | 50% | 一様ランダム端点 | 29.53 / 8.13 |
| 200,000 | 95% | 一様ランダム端点 | 14.19 / 3.38 |
| 200,000 | 10% | 幅 1–32、末尾で切り詰め | 12.71 / 5.19 |
| 200,000 | 10% | 閾値探索、該当がまれ | 32.84 / 7.48 |
| 200,000 | 10% | 閾値探索、ランダム閾値 | 14.03 / 4.61 |
| 200,000 | 95% | 同一点に $0$ と負値を繰り返し代入 | 10.68 / 12.27 |
| 2,000,000 | 50% | 一様ランダム端点 | 41.28 / 9.71 |

$N=200{,}000$ の広区間・代入率10%で構築は ACL 0.39 ms、本実装 0.33 ms、ノード領域は ACL 2 MiB、本実装 0.87 MiB。
$N=2{,}000{,}000$ では構築 5.56 / 1.72 ms、領域 16 / 8.72 MiB。
全要素を $0$ から始め同一点へ $0$ と新しい負値を繰り返すと、変化が根まで伝わりやすく ACL に負ける。
また、小さい列や二冪整列を多用する場合は汎用版が有利なことがある。
