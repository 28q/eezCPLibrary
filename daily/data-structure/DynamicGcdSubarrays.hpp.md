---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_subarray_fold_counts.cpp
    title: benchmarks/offline_subarray_fold_counts.cpp
  - icon: ':warning:'
    path: tests/daily_pair_ranks_and_dynamic_gcd.cpp
    title: tests/daily_pair_ranks_and_dynamic_gcd.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicGcdSubarrays.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicGcdSubarrays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Nonempty subarrays whose GCD\
    \ equals one fixed target.\nclass DynamicGcdSubarrays {\npublic:\n    using Value=std::uint64_t;\n\
    \    struct Stats { std::uint64_t count=0; std::size_t longest=0; bool operator==(const\
    \ Stats&) const=default; };\nprivate:\n    struct Bucket { Value gcd; std::size_t\
    \ count; };\n    struct Node {\n        std::vector<Bucket> pre,suf;\n       \
    \ bool all=true;\n        Value whole=0;\n        Stats stats{};\n    };\n   \
    \ Value target_;\n    std::size_t n_,base_=1;\n    std::vector<Node> tree_;\n\n\
    \    static void push(std::vector<Bucket>& runs,Value x,std::size_t count) {\n\
    \        if (!runs.empty() && runs.back().gcd==x) runs.back().count+=count;\n\
    \        else runs.push_back({x,count});\n    }\n    Node leaf(Value x) const\
    \ {\n        Node out;\n        if (target_?x%target_!=0:x!=0) { out.all=false;\
    \ return out; }\n        const Value v=target_?x/target_:0;\n        out.pre.push_back({v,1});\n\
    \        out.suf.push_back({v,1});\n        out.whole=v;\n        if (v==wanted())\
    \ out.stats={1,1};\n        return out;\n    }\n    Value wanted() const { return\
    \ target_?1:0; }\n\n    Node merge(const Node& a,const Node& b) const {\n    \
    \    Node out;\n        out.stats={a.stats.count+b.stats.count,std::max(a.stats.longest,b.stats.longest)};\n\
    \        std::size_t x=0;\n        for (const auto& left:a.suf) {\n          \
    \  x+=left.count;\n            std::size_t y=0;\n            for (const auto&\
    \ right:b.pre) {\n                y+=right.count;\n                if (std::gcd(left.gcd,right.gcd)!=wanted())\
    \ continue;\n                out.stats.count+=std::uint64_t(left.count)*right.count;\n\
    \                out.stats.longest=std::max(out.stats.longest,x+y);\n        \
    \    }\n        }\n        out.all=a.all && b.all;\n        if (out.all) out.whole=std::gcd(a.whole,b.whole);\n\
    \        out.pre=a.pre;\n        out.suf=b.suf;\n        if (a.all)\n        \
    \    for (const auto& e:b.pre) push(out.pre,std::gcd(a.whole,e.gcd),e.count);\n\
    \        if (b.all)\n            for (const auto& e:a.suf) push(out.suf,std::gcd(b.whole,e.gcd),e.count);\n\
    \        return out;\n    }\npublic:\n    explicit DynamicGcdSubarrays(std::span<const\
    \ Value> values,Value target)\n        :target_(target),n_(values.size()) {\n\
    \        // n(n+1)/2 is then always representable in uint64_t.\n        if (n_>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"GCD array length\");\n        while (base_<n_) {\n\
    \            if (base_>tree_.max_size()/2) throw std::length_error(\"GCD array\
    \ length\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"GCD array length\");\n        tree_.resize(base_*2);\n\
    \        for (std::size_t i=0;i<n_;++i) tree_[base_+i]=leaf(values[i]);\n    \
    \    for (auto p=base_;--p;) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    std::size_t size() const { return n_; }\n    Stats all() const { return tree_[1].stats;\
    \ }\n    void set(std::size_t i,Value x) {\n        if (i>=n_) throw std::out_of_range(\"\
    GCD array position\");\n        auto p=base_+i;\n        tree_[p]=leaf(x);\n \
    \       while ((p/=2)!=0) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n  \
    \  Stats query(std::size_t l,std::size_t r) const {\n        if (l>r || r>n_)\
    \ throw std::out_of_range(\"GCD array range\");\n        Node left,right;\n  \
    \      for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n            if (l%2) left=merge(left,tree_[l++]);\n\
    \            if (r%2) right=merge(tree_[--r],right);\n        }\n        return\
    \ merge(left,right).stats;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicGcdSubarrays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Nonempty subarrays whose GCD\
    \ equals one fixed target.\nclass DynamicGcdSubarrays {\npublic:\n    using Value=std::uint64_t;\n\
    \    struct Stats { std::uint64_t count=0; std::size_t longest=0; bool operator==(const\
    \ Stats&) const=default; };\nprivate:\n    struct Bucket { Value gcd; std::size_t\
    \ count; };\n    struct Node {\n        std::vector<Bucket> pre,suf;\n       \
    \ bool all=true;\n        Value whole=0;\n        Stats stats{};\n    };\n   \
    \ Value target_;\n    std::size_t n_,base_=1;\n    std::vector<Node> tree_;\n\n\
    \    static void push(std::vector<Bucket>& runs,Value x,std::size_t count) {\n\
    \        if (!runs.empty() && runs.back().gcd==x) runs.back().count+=count;\n\
    \        else runs.push_back({x,count});\n    }\n    Node leaf(Value x) const\
    \ {\n        Node out;\n        if (target_?x%target_!=0:x!=0) { out.all=false;\
    \ return out; }\n        const Value v=target_?x/target_:0;\n        out.pre.push_back({v,1});\n\
    \        out.suf.push_back({v,1});\n        out.whole=v;\n        if (v==wanted())\
    \ out.stats={1,1};\n        return out;\n    }\n    Value wanted() const { return\
    \ target_?1:0; }\n\n    Node merge(const Node& a,const Node& b) const {\n    \
    \    Node out;\n        out.stats={a.stats.count+b.stats.count,std::max(a.stats.longest,b.stats.longest)};\n\
    \        std::size_t x=0;\n        for (const auto& left:a.suf) {\n          \
    \  x+=left.count;\n            std::size_t y=0;\n            for (const auto&\
    \ right:b.pre) {\n                y+=right.count;\n                if (std::gcd(left.gcd,right.gcd)!=wanted())\
    \ continue;\n                out.stats.count+=std::uint64_t(left.count)*right.count;\n\
    \                out.stats.longest=std::max(out.stats.longest,x+y);\n        \
    \    }\n        }\n        out.all=a.all && b.all;\n        if (out.all) out.whole=std::gcd(a.whole,b.whole);\n\
    \        out.pre=a.pre;\n        out.suf=b.suf;\n        if (a.all)\n        \
    \    for (const auto& e:b.pre) push(out.pre,std::gcd(a.whole,e.gcd),e.count);\n\
    \        if (b.all)\n            for (const auto& e:a.suf) push(out.suf,std::gcd(b.whole,e.gcd),e.count);\n\
    \        return out;\n    }\npublic:\n    explicit DynamicGcdSubarrays(std::span<const\
    \ Value> values,Value target)\n        :target_(target),n_(values.size()) {\n\
    \        // n(n+1)/2 is then always representable in uint64_t.\n        if (n_>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"GCD array length\");\n        while (base_<n_) {\n\
    \            if (base_>tree_.max_size()/2) throw std::length_error(\"GCD array\
    \ length\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"GCD array length\");\n        tree_.resize(base_*2);\n\
    \        for (std::size_t i=0;i<n_;++i) tree_[base_+i]=leaf(values[i]);\n    \
    \    for (auto p=base_;--p;) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    std::size_t size() const { return n_; }\n    Stats all() const { return tree_[1].stats;\
    \ }\n    void set(std::size_t i,Value x) {\n        if (i>=n_) throw std::out_of_range(\"\
    GCD array position\");\n        auto p=base_+i;\n        tree_[p]=leaf(x);\n \
    \       while ((p/=2)!=0) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n  \
    \  Stats query(std::size_t l,std::size_t r) const {\n        if (l>r || r>n_)\
    \ throw std::out_of_range(\"GCD array range\");\n        Node left,right;\n  \
    \      for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n            if (l%2) left=merge(left,tree_[l++]);\n\
    \            if (r%2) right=merge(tree_[--r],right);\n        }\n        return\
    \ merge(left,right).stats;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicGcdSubarrays.hpp
  requiredBy:
  - tests/daily_pair_ranks_and_dynamic_gcd.cpp
  - benchmarks/offline_subarray_fold_counts.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicGcdSubarrays.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u4ED8\u304D\u30FBGCD \u304C\u6307\u5B9A\u5024\u306E\u9023\
  \u7D9A\u533A\u9593\u306E\u500B\u6570\u3068\u6700\u9577\u9577"
---

非負整数列、固定の目標値 $g$、および点代入と区間照会が与えられる。
各照会の範囲 $[l,r)$ に完全に含まれる非空部分配列のうち、
GCD がちょうど $g$ のものについて、個数と最長長を求める。

## API

- `DynamicGcdSubarrays(values,target)`：初期値と固定の目標 GCD を渡す。
- `set(i,x)`：位置 $i$ の値を代入する。
- `query(l,r)`：半開区間の `{count,longest}` を返す。空区間など該当する部分配列がなければ両方 $0$。空配列の all() も両方 $0$。
- `all()`、`size()`：全区間の同じ統計、配列の長さ。

値と目標値は符号なし 64 ビット。全ての要素が $0$ である非空部分配列の GCD は $0$。
各照会は区間全体の一つの GCD ではなく、そこに含まれる全ての部分配列を対象とする。
配列の長さは $2^{32}-1$ 以下で、上限超過は `std::length_error`。返す `longest` は `size_t`、`count` は `uint64_t`。最長長は常に $2^{32}-1$ 以下。
逆転・範囲外の区間や範囲外の位置指定は `std::out_of_range`。目標値は構築後に変更できない。

## 計算量

$W$ を値のビット幅とする。節点ごとに、同じ GCD になる接頭辞・接尾辞の長さを圧縮する。
長さ $s$ の節点には $O(\min(s,W))$ 個ずつのグループがある。$g>0$ なら $g$ で割れない要素をまたぐ区間を除き、残りは $g$ で割った値の GCD が $1$ か調べる。$g=0$ はすべての値が $0$ の区間に限られる。
全構築 $O(NW)$ 回、点代入と区間照会は $O(W^2\log N)$ 回の GCD 計算・加算（$N\ge2$）。$N=1$ では定数時間。
領域は $O(N\log(W+2))$。全体の集計、空区間の照会、空列の構築は $O(1)$。
