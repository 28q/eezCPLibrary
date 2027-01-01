---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/DisjointConstantWindowRepairs.hpp
    title: "\u6307\u5B9A\u5E45\u306E\u975E\u4EA4\u5DEE\u533A\u9593\u3092\u305D\u308C\
      \u305E\u308C\u4E00\u5B9A\u5024\u306B\u3059\u308B\u6700\u5C11\u5909\u66F4\u91CF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: tests/daily_dynamic_weighted_quantile.cpp
    title: tests/daily_dynamic_weighted_quantile.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicWeightedQuantile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicWeightedQuantile.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicWeightedQuantile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicWeightedQuantile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <compare>\n#include\
    \ <cstdint>\n#include <limits>\n#include <memory>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n\nnamespace eez::daily {\n\
    \n// Arbitrary signed 64-bit keys, positive integer masses, exact L1 cost.\nclass\
    \ DynamicWeightedQuantile {\npublic:\n    using Key=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    struct Cost {\n        std::uint64_t hi=0,lo=0;\n        auto operator<=>(const\
    \ Cost&) const=default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool nonzero;\n            do {\n                std::uint64_t\
    \ carry=0;\n                nonzero=false;\n                for (auto i=words.size();i--;)\
    \ {\n                    const auto v=(carry<<32)|words[i];\n                \
    \    words[i]=static_cast<std::uint32_t>(v/10);\n                    carry=v%10;\n\
    \                    nonzero=nonzero || words[i]!=0;\n                }\n    \
    \            out.push_back(static_cast<char>('0'+carry));\n            } while\
    \ (nonzero);\n            std::reverse(out.begin(),out.end());\n            return\
    \ out;\n        }\n    };\nprivate:\n    using U=std::uint64_t;\n    static constexpr\
    \ U cap=std::numeric_limits<U>::max(),sign=U{1}<<63;\n    static U encode(Key\
    \ x) { return U(x)^sign; }\n    static Key decode(U x) {\n        return x<sign?std::numeric_limits<Key>::min()+static_cast<Key>(x):static_cast<Key>(x-sign);\n\
    \    }\n    static Cost plus(Cost a,Cost b) {\n        const auto lo=a.lo+b.lo;\n\
    \        return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Cost minus(Cost a,Cost\
    \ b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n    }\n    static Cost\
    \ multiply(U a,U b) {\n        constexpr U mask=(U{1}<<32)-1;\n        const U\
    \ u=a&mask,v=a>>32,x=b&mask,y=b>>32;\n        const U p=u*x,q=u*y,r=v*x,s=v*y;\n\
    \        const U m=(p>>32)+(q&mask)+(r&mask);\n        return {s+(q>>32)+(r>>32)+(m>>32),(m<<32)|(p&mask)};\n\
    \    }\n    struct Summary {\n        Weight mass=0;\n        Cost area{};\n \
    \   };\n    static Summary merge(Summary a,Summary b) { return {a.mass+b.mass,plus(a.area,b.area)};\
    \ }\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n\
    \        U key,bit;\n        Summary info{};\n        Ptr left,right;\n      \
    \  Node(U k,Weight w):key(k),bit(0),info{w,multiply(k,w)} {}\n        Node(U b,Ptr\
    \ l,Ptr r):key(0),bit(b),left(std::move(l)),right(std::move(r)) { pull(); }\n\
    \        void pull() {\n            key=left->key;\n            info=merge(left->info,right->info);\n\
    \        }\n    };\n    Ptr root_;\n    static void write(Ptr& p,U key,Weight\
    \ w) {\n        if (!p) { if(w) p=std::make_unique<Node>(key,w); return; }\n \
    \       const auto diff=std::bit_floor(p->key^key);\n        if (diff>p->bit)\
    \ {\n            if (!w) return;\n            auto leaf=std::make_unique<Node>(key,w);\n\
    \            if (key&diff) p=std::make_unique<Node>(diff,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(diff,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!w) p.reset();\n            else\
    \ p->info={w,multiply(key,w)};\n        } else {\n            write(key&p->bit?p->right:p->left,key,w);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    Summary prefix(U key) const {\n        const auto* p=root_.get();\n\
    \        Summary out;\n        while (p) {\n            if (key<=p->key) break;\n\
    \            if (!p->bit || std::bit_floor(p->key^key)>p->bit) return merge(out,p->info);\n\
    \            if (key&p->bit) { out=merge(out,p->left->info); p=p->right.get();\
    \ }\n            else p=p->left.get();\n        }\n        return out;\n    }\n\
    public:\n    Weight total_weight() const { return root_?root_->info.mass:0; }\n\
    \    Weight weight(Key value) const {\n        auto key=encode(value);\n     \
    \   const auto* p=root_.get();\n        while (p) {\n            if (!p->bit)\
    \ return p->key==key?p->info.mass:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_weight(Key x,Weight w) {\n      \
    \  if (w>cap-(total_weight()-weight(x))) throw std::overflow_error(\"total quantile\
    \ weight\");\n        write(root_,encode(x),w);\n    }\n    void add_weight(Key\
    \ x,Weight w=1) {\n        if (w>cap-total_weight()) throw std::overflow_error(\"\
    total quantile weight\");\n        write(root_,encode(x),weight(x)+w);\n    }\n\
    \    bool erase_weight(Key x,Weight w=1) {\n        const auto old=weight(x);\n\
    \        if (old<w) return false;\n        write(root_,encode(x),old-w);\n   \
    \     return true;\n    }\n    Weight weight_below(Key x) const { return prefix(encode(x)).mass;\
    \ }\n    Weight weight_at_most(Key x) const { return weight_below(x)+weight(x);\
    \ }\n    std::optional<Key> kth(Weight k) const {\n        if (k>=total_weight())\
    \ return std::nullopt;\n        const auto* p=root_.get();\n        while(p->bit)\
    \ {\n            const auto w=p->left->info.mass;\n            if (k<w) p=p->left.get();\n\
    \            else { k-=w; p=p->right.get(); }\n        }\n        return decode(p->key);\n\
    \    }\n    std::optional<std::pair<Key,Key>> median_interval() const {\n    \
    \    const auto w=total_weight();\n        if (!w) return std::nullopt;\n    \
    \    return std::pair{*kth((w-1)/2),*kth(w/2)};\n    }\n    Cost absolute_cost(Key\
    \ x) const {\n        if (!root_) return {};\n        const auto key=encode(x);\n\
    \        const auto all=root_->info,before=prefix(key);\n        const auto left=minus(multiply(before.mass,key),before.area);\n\
    \        const auto right=minus(minus(all.area,before.area),multiply(all.mass-before.mass,key));\n\
    \        return plus(left,right);\n    }\n    Cost minimum_cost() const {\n  \
    \      const auto m=median_interval();\n        return m?absolute_cost(m->first):Cost{};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicWeightedQuantile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicWeightedQuantile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <compare>\n#include\
    \ <cstdint>\n#include <limits>\n#include <memory>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n\nnamespace eez::daily {\n\
    \n// Arbitrary signed 64-bit keys, positive integer masses, exact L1 cost.\nclass\
    \ DynamicWeightedQuantile {\npublic:\n    using Key=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    struct Cost {\n        std::uint64_t hi=0,lo=0;\n        auto operator<=>(const\
    \ Cost&) const=default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool nonzero;\n            do {\n                std::uint64_t\
    \ carry=0;\n                nonzero=false;\n                for (auto i=words.size();i--;)\
    \ {\n                    const auto v=(carry<<32)|words[i];\n                \
    \    words[i]=static_cast<std::uint32_t>(v/10);\n                    carry=v%10;\n\
    \                    nonzero=nonzero || words[i]!=0;\n                }\n    \
    \            out.push_back(static_cast<char>('0'+carry));\n            } while\
    \ (nonzero);\n            std::reverse(out.begin(),out.end());\n            return\
    \ out;\n        }\n    };\nprivate:\n    using U=std::uint64_t;\n    static constexpr\
    \ U cap=std::numeric_limits<U>::max(),sign=U{1}<<63;\n    static U encode(Key\
    \ x) { return U(x)^sign; }\n    static Key decode(U x) {\n        return x<sign?std::numeric_limits<Key>::min()+static_cast<Key>(x):static_cast<Key>(x-sign);\n\
    \    }\n    static Cost plus(Cost a,Cost b) {\n        const auto lo=a.lo+b.lo;\n\
    \        return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Cost minus(Cost a,Cost\
    \ b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n    }\n    static Cost\
    \ multiply(U a,U b) {\n        constexpr U mask=(U{1}<<32)-1;\n        const U\
    \ u=a&mask,v=a>>32,x=b&mask,y=b>>32;\n        const U p=u*x,q=u*y,r=v*x,s=v*y;\n\
    \        const U m=(p>>32)+(q&mask)+(r&mask);\n        return {s+(q>>32)+(r>>32)+(m>>32),(m<<32)|(p&mask)};\n\
    \    }\n    struct Summary {\n        Weight mass=0;\n        Cost area{};\n \
    \   };\n    static Summary merge(Summary a,Summary b) { return {a.mass+b.mass,plus(a.area,b.area)};\
    \ }\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n\
    \        U key,bit;\n        Summary info{};\n        Ptr left,right;\n      \
    \  Node(U k,Weight w):key(k),bit(0),info{w,multiply(k,w)} {}\n        Node(U b,Ptr\
    \ l,Ptr r):key(0),bit(b),left(std::move(l)),right(std::move(r)) { pull(); }\n\
    \        void pull() {\n            key=left->key;\n            info=merge(left->info,right->info);\n\
    \        }\n    };\n    Ptr root_;\n    static void write(Ptr& p,U key,Weight\
    \ w) {\n        if (!p) { if(w) p=std::make_unique<Node>(key,w); return; }\n \
    \       const auto diff=std::bit_floor(p->key^key);\n        if (diff>p->bit)\
    \ {\n            if (!w) return;\n            auto leaf=std::make_unique<Node>(key,w);\n\
    \            if (key&diff) p=std::make_unique<Node>(diff,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(diff,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!w) p.reset();\n            else\
    \ p->info={w,multiply(key,w)};\n        } else {\n            write(key&p->bit?p->right:p->left,key,w);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    Summary prefix(U key) const {\n        const auto* p=root_.get();\n\
    \        Summary out;\n        while (p) {\n            if (key<=p->key) break;\n\
    \            if (!p->bit || std::bit_floor(p->key^key)>p->bit) return merge(out,p->info);\n\
    \            if (key&p->bit) { out=merge(out,p->left->info); p=p->right.get();\
    \ }\n            else p=p->left.get();\n        }\n        return out;\n    }\n\
    public:\n    Weight total_weight() const { return root_?root_->info.mass:0; }\n\
    \    Weight weight(Key value) const {\n        auto key=encode(value);\n     \
    \   const auto* p=root_.get();\n        while (p) {\n            if (!p->bit)\
    \ return p->key==key?p->info.mass:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_weight(Key x,Weight w) {\n      \
    \  if (w>cap-(total_weight()-weight(x))) throw std::overflow_error(\"total quantile\
    \ weight\");\n        write(root_,encode(x),w);\n    }\n    void add_weight(Key\
    \ x,Weight w=1) {\n        if (w>cap-total_weight()) throw std::overflow_error(\"\
    total quantile weight\");\n        write(root_,encode(x),weight(x)+w);\n    }\n\
    \    bool erase_weight(Key x,Weight w=1) {\n        const auto old=weight(x);\n\
    \        if (old<w) return false;\n        write(root_,encode(x),old-w);\n   \
    \     return true;\n    }\n    Weight weight_below(Key x) const { return prefix(encode(x)).mass;\
    \ }\n    Weight weight_at_most(Key x) const { return weight_below(x)+weight(x);\
    \ }\n    std::optional<Key> kth(Weight k) const {\n        if (k>=total_weight())\
    \ return std::nullopt;\n        const auto* p=root_.get();\n        while(p->bit)\
    \ {\n            const auto w=p->left->info.mass;\n            if (k<w) p=p->left.get();\n\
    \            else { k-=w; p=p->right.get(); }\n        }\n        return decode(p->key);\n\
    \    }\n    std::optional<std::pair<Key,Key>> median_interval() const {\n    \
    \    const auto w=total_weight();\n        if (!w) return std::nullopt;\n    \
    \    return std::pair{*kth((w-1)/2),*kth(w/2)};\n    }\n    Cost absolute_cost(Key\
    \ x) const {\n        if (!root_) return {};\n        const auto key=encode(x);\n\
    \        const auto all=root_->info,before=prefix(key);\n        const auto left=minus(multiply(before.mass,key),before.area);\n\
    \        const auto right=minus(minus(all.area,before.area),multiply(all.mass-before.mass,key));\n\
    \        return plus(left,right);\n    }\n    Cost minimum_cost() const {\n  \
    \      const auto m=median_interval();\n        return m?absolute_cost(m->first):Cost{};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicWeightedQuantile.hpp
  requiredBy:
  - tests/daily_dynamic_weighted_quantile.cpp
  - tests/sequence_transforms/range2_57.cpp
  - daily/algorithm/DisjointConstantWindowRepairs.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicWeightedQuantile.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u9806\u4F4D\u30FB\u4E2D\u592E\u5024\u3068\u7D76\u5BFE\
  \u504F\u5DEE\u306E\u52D5\u7684\u7BA1\u7406"
---

整数座標とその重みへの変更が与えられる。
各照会時点で、重み付き順位で指定された座標や、絶対偏差の重み付き総和を求める。

## API

- `DynamicWeightedQuantile()`：空の状態に初期化する。
- `set_weight(x,w)`、`add_weight(x,w=1)`、`erase_weight(x,w=1)`：座標の重みを指定・加算・減算する。減算量が現在の重みを超える場合、変更せず `false`。重みが 0 になれば座標を取り除く。登録のない座標の重みは 0。
- `weight(x)`、`total_weight()`：指定座標の重みと総重み。
- `weight_below(x)`、`weight_at_most(x)`：座標が $x$ 未満・以下の重みの総和。
- `kth(k)`：各座標を重みの回数だけ並べたときの $0$ 始まりの $k$ 番目。範囲外は `nullopt`。
- `absolute_cost(x)`：$\sum_i w_i\lvert x-a_i\rvert$。
- `median_interval()`：上式を最小化する符号付き 64 ビット座標すべてを表す閉区間。総重み $T>0$ なら両端は順位 $\lfloor(T-1)/2\rfloor$ と $\lfloor T/2\rfloor$。
  総重みが $0$ の場合、全座標で費用は 0 だが代表区間としては `nullopt`。
- `minimum_cost()`：最小費用。総重みが $0$ の場合は $0$。

座標は符号付き 64 ビットで、事前登録不要。重みとその総和は符号なし 64 ビット。
総重みが `UINT64_MAX` を超える変更は、元の状態を保ったまま `std::overflow_error`。上限ちょうどの重みは有効。
費用は $hi\cdot 2^{64}+lo$ を表す符号なし 128 ビット相当の `Cost{hi,lo}`。二つの費用を直接比較でき、`decimal()` で十進文字列を取得可能。

[ABC127 F](https://atcoder.jp/contests/abc127/tasks/abc127_f) は、単位重みを加える場合に定数項を別管理して解ける。
このデータ構造では重みの一括変更・削除、中央値の最小・最大と任意点の費用も扱える。

## 計算量

座標のビット幅を $W$、正の重みを持つ座標数を $D$ とすると、各変更・照会は $O(\min(W,D))$、領域 $O(D)$。変更では前後の大きい方の $D$ を使う。$D=0$ では定数時間。
総重みの取得、空集合への中央値・費用照会、範囲外の順位指定はいずれも $O(1)$。
圧縮二分トライの各節点に重みと重み付き座標和を持たせる。
距離は高々 $2^{64}-1$ なので、費用は総重みとの積の上界 $\left(2^{64}-1\right)^2$ を超えない。
