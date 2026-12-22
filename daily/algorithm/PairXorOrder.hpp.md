---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_pair_xor_order.cpp
    title: tests/daily_pair_xor_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairXorOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairXorOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairXorOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairXorOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Order statistics on XORs of unordered pairs of distinct input positions.\n\
    template<std::unsigned_integral UInt=std::uint64_t>\nrequires (!std::same_as<UInt,bool>\
    \ && std::numeric_limits<UInt>::digits<=64)\nclass PairXorOrder {\n    using I=std::size_t;\n\
    public:\n    using Count=std::uint64_t;\n    struct Witness {\n        UInt xor_value;\n\
    \        I first,second;\n        bool operator==(const Witness&) const=default;\n\
    \    };\nprivate:\n    struct Node {\n        UInt first=0,bit=0;\n        I l=0,r=0,left=0,right=0;\n\
    \    };\n    struct Pair { I a,b; };\n    struct Selection { UInt value=0; Count\
    \ rank=0; std::vector<Pair> groups; };\n    std::vector<std::pair<UInt,I>> sorted_;\n\
    \    std::vector<Node> nodes_{Node{}};\n    I root_=0;\n\n    static Count unordered_pairs(Count\
    \ n) { return n?n*(n-1)/2:0; }\n    I build(I l,I r) {\n        auto first=sorted_[l].first;\n\
    \        auto bit=std::bit_floor(static_cast<UInt>(first^sorted_[r-1].first));\n\
    \        const I p=nodes_.size();\n        nodes_.push_back({first,bit,l,r,0,0});\n\
    \        if (bit) {\n            auto it=std::partition_point(sorted_.begin()+l,sorted_.begin()+r,[&](auto\
    \ v) { return !(v.first&bit); });\n            const auto mid=static_cast<I>(it-sorted_.begin());\n\
    \            const auto a=build(l,mid),b=build(mid,r);\n            nodes_[p].left=a;\n\
    \            nodes_[p].right=b;\n        }\n        return p;\n    }\n    Count\
    \ count(I a) const { return nodes_[a].r-nodes_[a].l; }\n    Count mass(Pair p)\
    \ const {\n        return p.a==p.b?unordered_pairs(count(p.a)):count(p.a)*count(p.b);\n\
    \    }\n    std::pair<I,I> split(I a,UInt bit) const {\n        const auto& n=nodes_[a];\n\
    \        if (n.bit==bit) return {n.left,n.right};\n        return n.first&bit?std::pair{I{0},a}:std::pair{a,I{0}};\n\
    \    }\n    template<class Emit>\n    void expand(const std::vector<Pair>& a,UInt\
    \ bit,bool one,Emit emit) const {\n        for (const auto p:a) {\n          \
    \  const auto [a0,a1]=split(p.a,bit);\n            const auto [b0,b1]=split(p.b,bit);\n\
    \            auto send=[&](I x,I y) {\n                if (x && y && (x!=y ||\
    \ count(x)>1)) emit(Pair{x,y});\n            };\n            if (!one) { send(a0,b0);\
    \ send(a1,b1); }\n            else { send(a0,b1); if (p.a!=p.b) send(a1,b0); }\n\
    \        }\n    }\n    Count zeros(const std::vector<Pair>& groups,UInt bit) const\
    \ {\n        Count sum=0;\n        expand(groups,bit,false,[&](Pair p){sum+=mass(p);});\n\
    \        return sum;\n    }\n    void proceed(std::vector<Pair>& groups,std::vector<Pair>&\
    \ next,UInt bit,bool one) const {\n        next.clear();\n        expand(groups,bit,one,[&](Pair\
    \ p){next.push_back(p);});\n        groups.swap(next);\n    }\n    Selection select(Count\
    \ k) const {\n        Selection out{0,k,{{root_,root_}}};\n        std::vector<Pair>\
    \ next;\n        for (auto bit=nodes_[root_].bit;bit;bit=static_cast<UInt>(bit>>1))\
    \ {\n            const auto z=zeros(out.groups,bit);\n            const bool one=out.rank>=z;\n\
    \            if (one) { out.value|=bit; out.rank-=z; }\n            proceed(out.groups,next,bit,one);\n\
    \        }\n        return out;\n    }\npublic:\n    explicit PairXorOrder(std::span<const\
    \ UInt> values) {\n        if (values.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"pair XOR array size\");\n        sorted_.reserve(values.size());\n\
    \        for (I i=0;i<values.size();++i) sorted_.emplace_back(values[i],i);\n\
    \        std::sort(sorted_.begin(),sorted_.end());\n        if (!sorted_.empty())\
    \ root_=build(0,sorted_.size());\n    }\n    Count size() const { return unordered_pairs(sorted_.size());\
    \ }\n    Count count_below(UInt x) const {\n        if (!x || !size()) return\
    \ 0;\n        const auto top=nodes_[root_].bit;\n        if (std::bit_floor(x)>top)\
    \ return size();\n        std::vector<Pair> groups{{root_,root_}},next;\n    \
    \    Count ans=0;\n        for (auto bit=top;bit && !groups.empty();bit=static_cast<UInt>(bit>>1))\
    \ {\n            const bool one=(x&bit)!=0;\n            if (one) ans+=zeros(groups,bit);\n\
    \            proceed(groups,next,bit,one);\n        }\n        return ans;\n \
    \   }\n    Count count_at_most(UInt x) const {\n        return x==std::numeric_limits<UInt>::max()?size():count_below(static_cast<UInt>(x+1));\n\
    \    }\n    Count count_between(UInt l,UInt r) const { return l<=r?count_at_most(r)-count_below(l):0;\
    \ }\n    std::optional<UInt> kth(Count k) const {\n        if (k>=size()) return\
    \ std::nullopt;\n        return select(k).value;\n    }\n    // Ties: operand\
    \ values lexicographically, then original IDs in the\n    // corresponding operand\
    \ order (ascending IDs for equal operands).\n    std::optional<Witness> kth_pair(Count\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        auto out=select(k);\n\
    \        k=out.rank;\n        for (const auto p:out.groups) {\n            const\
    \ auto m=mass(p);\n            if (k>=m) { k-=m; continue; }\n            const\
    \ auto a=nodes_[p.a].l,b=nodes_[p.b].l;\n            if (p.a!=p.b) {\n       \
    \         const auto right=count(p.b);\n                return Witness{out.value,sorted_[a+k/right].second,sorted_[b+k%right].second};\n\
    \            }\n            const auto n=count(p.a);\n            auto before=[&](Count\
    \ i) { return m-unordered_pairs(n-i); };\n            Count l=0,r=n-1;\n     \
    \       while (r-l>1) {\n                const auto i=l+(r-l)/2;\n           \
    \     if (before(i)<=k) l=i; else r=i;\n            }\n            return Witness{out.value,sorted_[a+l].second,sorted_[a+l+1+k-before(l)].second};\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairXorOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairXorOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Order statistics on XORs of unordered pairs of distinct input positions.\n\
    template<std::unsigned_integral UInt=std::uint64_t>\nrequires (!std::same_as<UInt,bool>\
    \ && std::numeric_limits<UInt>::digits<=64)\nclass PairXorOrder {\n    using I=std::size_t;\n\
    public:\n    using Count=std::uint64_t;\n    struct Witness {\n        UInt xor_value;\n\
    \        I first,second;\n        bool operator==(const Witness&) const=default;\n\
    \    };\nprivate:\n    struct Node {\n        UInt first=0,bit=0;\n        I l=0,r=0,left=0,right=0;\n\
    \    };\n    struct Pair { I a,b; };\n    struct Selection { UInt value=0; Count\
    \ rank=0; std::vector<Pair> groups; };\n    std::vector<std::pair<UInt,I>> sorted_;\n\
    \    std::vector<Node> nodes_{Node{}};\n    I root_=0;\n\n    static Count unordered_pairs(Count\
    \ n) { return n?n*(n-1)/2:0; }\n    I build(I l,I r) {\n        auto first=sorted_[l].first;\n\
    \        auto bit=std::bit_floor(static_cast<UInt>(first^sorted_[r-1].first));\n\
    \        const I p=nodes_.size();\n        nodes_.push_back({first,bit,l,r,0,0});\n\
    \        if (bit) {\n            auto it=std::partition_point(sorted_.begin()+l,sorted_.begin()+r,[&](auto\
    \ v) { return !(v.first&bit); });\n            const auto mid=static_cast<I>(it-sorted_.begin());\n\
    \            const auto a=build(l,mid),b=build(mid,r);\n            nodes_[p].left=a;\n\
    \            nodes_[p].right=b;\n        }\n        return p;\n    }\n    Count\
    \ count(I a) const { return nodes_[a].r-nodes_[a].l; }\n    Count mass(Pair p)\
    \ const {\n        return p.a==p.b?unordered_pairs(count(p.a)):count(p.a)*count(p.b);\n\
    \    }\n    std::pair<I,I> split(I a,UInt bit) const {\n        const auto& n=nodes_[a];\n\
    \        if (n.bit==bit) return {n.left,n.right};\n        return n.first&bit?std::pair{I{0},a}:std::pair{a,I{0}};\n\
    \    }\n    template<class Emit>\n    void expand(const std::vector<Pair>& a,UInt\
    \ bit,bool one,Emit emit) const {\n        for (const auto p:a) {\n          \
    \  const auto [a0,a1]=split(p.a,bit);\n            const auto [b0,b1]=split(p.b,bit);\n\
    \            auto send=[&](I x,I y) {\n                if (x && y && (x!=y ||\
    \ count(x)>1)) emit(Pair{x,y});\n            };\n            if (!one) { send(a0,b0);\
    \ send(a1,b1); }\n            else { send(a0,b1); if (p.a!=p.b) send(a1,b0); }\n\
    \        }\n    }\n    Count zeros(const std::vector<Pair>& groups,UInt bit) const\
    \ {\n        Count sum=0;\n        expand(groups,bit,false,[&](Pair p){sum+=mass(p);});\n\
    \        return sum;\n    }\n    void proceed(std::vector<Pair>& groups,std::vector<Pair>&\
    \ next,UInt bit,bool one) const {\n        next.clear();\n        expand(groups,bit,one,[&](Pair\
    \ p){next.push_back(p);});\n        groups.swap(next);\n    }\n    Selection select(Count\
    \ k) const {\n        Selection out{0,k,{{root_,root_}}};\n        std::vector<Pair>\
    \ next;\n        for (auto bit=nodes_[root_].bit;bit;bit=static_cast<UInt>(bit>>1))\
    \ {\n            const auto z=zeros(out.groups,bit);\n            const bool one=out.rank>=z;\n\
    \            if (one) { out.value|=bit; out.rank-=z; }\n            proceed(out.groups,next,bit,one);\n\
    \        }\n        return out;\n    }\npublic:\n    explicit PairXorOrder(std::span<const\
    \ UInt> values) {\n        if (values.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"pair XOR array size\");\n        sorted_.reserve(values.size());\n\
    \        for (I i=0;i<values.size();++i) sorted_.emplace_back(values[i],i);\n\
    \        std::sort(sorted_.begin(),sorted_.end());\n        if (!sorted_.empty())\
    \ root_=build(0,sorted_.size());\n    }\n    Count size() const { return unordered_pairs(sorted_.size());\
    \ }\n    Count count_below(UInt x) const {\n        if (!x || !size()) return\
    \ 0;\n        const auto top=nodes_[root_].bit;\n        if (std::bit_floor(x)>top)\
    \ return size();\n        std::vector<Pair> groups{{root_,root_}},next;\n    \
    \    Count ans=0;\n        for (auto bit=top;bit && !groups.empty();bit=static_cast<UInt>(bit>>1))\
    \ {\n            const bool one=(x&bit)!=0;\n            if (one) ans+=zeros(groups,bit);\n\
    \            proceed(groups,next,bit,one);\n        }\n        return ans;\n \
    \   }\n    Count count_at_most(UInt x) const {\n        return x==std::numeric_limits<UInt>::max()?size():count_below(static_cast<UInt>(x+1));\n\
    \    }\n    Count count_between(UInt l,UInt r) const { return l<=r?count_at_most(r)-count_below(l):0;\
    \ }\n    std::optional<UInt> kth(Count k) const {\n        if (k>=size()) return\
    \ std::nullopt;\n        return select(k).value;\n    }\n    // Ties: operand\
    \ values lexicographically, then original IDs in the\n    // corresponding operand\
    \ order (ascending IDs for equal operands).\n    std::optional<Witness> kth_pair(Count\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        auto out=select(k);\n\
    \        k=out.rank;\n        for (const auto p:out.groups) {\n            const\
    \ auto m=mass(p);\n            if (k>=m) { k-=m; continue; }\n            const\
    \ auto a=nodes_[p.a].l,b=nodes_[p.b].l;\n            if (p.a!=p.b) {\n       \
    \         const auto right=count(p.b);\n                return Witness{out.value,sorted_[a+k/right].second,sorted_[b+k%right].second};\n\
    \            }\n            const auto n=count(p.a);\n            auto before=[&](Count\
    \ i) { return m-unordered_pairs(n-i); };\n            Count l=0,r=n-1;\n     \
    \       while (r-l>1) {\n                const auto i=l+(r-l)/2;\n           \
    \     if (before(i)<=k) l=i; else r=i;\n            }\n            return Witness{out.value,sorted_[a+l].second,sorted_[a+l+1+k-before(l)].second};\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairXorOrder.hpp
  requiredBy:
  - tests/daily_pair_xor_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairXorOrder.hpp
layout: document
title: "\u5168\u4F4D\u7F6E\u30DA\u30A2\u306E XOR \u306E\u9806\u4F4D\u30FB\u7D44\u6570\
  \u30FB\u7AEF\u70B9"
---

符号なし整数列が与えられる。
異なる二つの位置からなる順不同の組をすべて考え、
XOR が指定値以下になる組の個数や、小さい方から $k$ 番目の XOR とその二位置を求める。

## API

- `PairXorOrder<UInt>(a)`：入力配列を索引化する。`UInt` は bool を除く 64 ビット以下の符号なし整数。
- `size()`：全ての順不同ペアの個数。
- `count_below(x)`、`count_at_most(x)`、`count_between(lo,hi)`：XOR が指定値未満、以下、または閉区間内の組数。閉区間の下限が上限を超えれば 0。型の最大値を上限にしても折り返さない。
- `kth(k)`：XOR の昇順で $0$ 始まりの $k$ 番目の値。範囲外なら `nullopt`。
- `kth_pair(k)`：同じ順位の `{xor_value,first,second}`。二つの位置は元の入力の $0$ 始まり。順位が組数以上なら kth と同様に nullopt。

同じ値でも位置が異なれば別々に数える。同じ XOR では、小さい値・大きい値の順に並べたオペランドの組で辞書順。
同じオペランドの組なら対応する元の位置で辞書順なので、返される二位置が位置順になるとは限らない（同値のオペランド同士は位置順）。
空列や一要素では組数0。要素数は $2^{32}-1$ 以下で、超過は std::length_error。指定した固定値との XOR を問い合わせるのではなく、全ての位置ペアの分布を対象とする。

## 計算量

$N$ 要素、$D$ 種類、$W$ ビットについて構築 $O(N\log N)$、領域 $O(N)$。$N\le1$ の構築は定数時間。
$N\ge2$ なら、閾値・順位照会は最悪 $O(WD)$。等しい値の組内で位置を特定する処理に $O(\log N)$ を加える。$N\le1$ の照会は定数時間。
圧縮二分トライを上位ビットから同時にたどる。選んだ XOR の上位ビットが固定されると、
各値の上位ビット列に対応する相手は一意なので、候補の部分木の組を二次元に列挙する必要はない。
