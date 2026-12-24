---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/tight_height_alphabetic_tree.cpp
    title: benchmarks/tight_height_alphabetic_tree.cpp
  - icon: ':warning:'
    path: tests/tight_height_alphabetic_tree.cpp
    title: tests/tight_height_alphabetic_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/TightHeightAlphabeticTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/TightHeightAlphabeticTree.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/dp/TightHeightAlphabeticTree.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/dp/TightHeightAlphabeticTree.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/dp/TightHeightAlphabeticTree.hpp\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cstdint>\n#include <cstddef>\n#include <functional>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Exact full ordered binary tree of tightly\
    \ bounded height, with potentially\n// different costs and admissible depths for\
    \ every leaf in the given order.\nstruct TightHeightAlphabeticTree {\n    using\
    \ I64=std::int64_t;\n    using Wide=__int128_t;\n    using Cost=std::optional<I64>;\n\
    \    struct Result { Wide cost; std::vector<int> depths; };\n    struct Options\
    \ {\n        bool restore=true;\n        std::uint64_t max_slack=1'000'000;\n\
    \        std::uint64_t max_state_cells=40'000'000;\n    };\n\nprivate:\n    using\
    \ U=std::uint64_t;\n    static constexpr Wide infinity=Wide(1)<<120;\n\n    template<class\
    \ F> struct Solver {\n        const F& cost;\n        int h;\n        std::vector<int>\
    \ answer;\n\n        std::vector<Wide> sweep(int a,int b,U lo,U hi,bool reverse)\
    \ const {\n            const U d=hi-lo;\n            std::vector<Wide> dp(d+1,infinity),next(d+1);\n\
    \            dp[reverse?d:0]=0;\n            const int max_exp=std::bit_width(d+1)-1;\n\
    \            for(int p=0;p<b-a;++p){\n                const int i=reverse?b-1-p:a+p;\n\
    \                std::array<Wide,63> c;\n                for(int k=0;k<=max_exp;++k)c[k]=cost(i,h-k);\n\
    \                std::fill(next.begin(),next.end(),infinity);\n              \
    \  for(U j=0;j<=d;++j){\n                    const Wide current=dp[j];\n     \
    \               if(current==infinity)continue;\n                    const U pos=U(i)+lo+j+unsigned(reverse);\n\
    \                    const U free=1+(reverse?j:d-j);\n                    const\
    \ int max_k=std::min(int(std::bit_width(free))-1,std::countr_zero(pos));\n   \
    \                 for(int k=0;k<=max_k;++k){\n                        if(c[k]==infinity)continue;\n\
    \                        const U gain=(U(1)<<k)-1,t=reverse?j-gain:j+gain;\n \
    \                       next[t]=std::min(next[t],current+c[k]);\n            \
    \        }\n                }\n                dp.swap(next);\n            }\n\
    \            return dp;\n        }\n\n        Wide trace(int l,int r,U lo,U hi)\
    \ {\n            if(lo==hi){\n                Wide total=0;\n                for(int\
    \ i=l;i<r;++i){\n                    Wide w=cost(i,h);\n                    if(w==infinity)return\
    \ infinity;\n                    total+=w;answer[i]=h;\n                }\n  \
    \              return total;\n            }\n            if(r-l==1){\n       \
    \         U len=hi-lo+1,p=U(l)+lo;\n                if(!std::has_single_bit(len)\
    \ || p%len!=0)return infinity;\n                int d=h-int(std::bit_width(len))+1;\n\
    \                answer[l]=d;return cost(l,d);\n            }\n            const\
    \ int mid=l+(r-l)/2;\n            U cut=lo;Wide best=infinity;\n            {\n\
    \                auto left=sweep(l,mid,lo,hi,false),right=sweep(mid,r,lo,hi,true);\n\
    \                for(U j=0;j<=hi-lo;++j){\n                    if(left[j]==infinity\
    \ || right[j]==infinity)continue;\n                    if(left[j]+right[j]<best){best=left[j]+right[j];cut=lo+j;}\n\
    \                }\n            }\n            if(best==infinity)return infinity;\n\
    \            // Vectors from the two sweeps are gone before descending.\n    \
    \        if(trace(l,mid,lo,cut)==infinity || trace(mid,r,cut,hi)==infinity)return\
    \ infinity;\n            return best;\n        }\n    };\n\n    template<class\
    \ F> static std::optional<Result> run(std::size_t n,int h,const F& cost,Options\
    \ o){\n        if(h<0 || h>62)throw std::invalid_argument(\"alphabetic height\
    \ must be in [0,62]\");\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many alphabetic leaves\");\n      \
    \  if(!n)return Result{0,{}};\n        h=std::min(h,int(n)-1); // No full tree\
    \ reaches depth n or larger.\n        const U capacity=U(1)<<h;\n        if(n>capacity)return\
    \ std::nullopt;\n        const U slack=capacity-n;\n        if(!slack){\n    \
    \        Wide total=0;\n            for(std::size_t i=0;i<n;++i){\n          \
    \      const Wide w=cost(int(i),h);\n                if(w==infinity)return std::nullopt;\n\
    \                total+=w;\n            }\n            return Result{total,std::vector<int>(o.restore?n:0,h)};\n\
    \        }\n        if(slack>o.max_slack || (slack+1)>o.max_state_cells/n ||\n\
    \           (slack+1)>U(std::numeric_limits<std::ptrdiff_t>::max())/sizeof(Wide))\n\
    \            throw std::length_error(\"alphabetic tight-height budget exceeded\"\
    );\n        Solver<F> s{cost,h,{}};\n        if(!o.restore){\n            Wide\
    \ w=s.sweep(0,int(n),0,slack,false).back();\n            if(w==infinity)return\
    \ std::nullopt;\n            return Result{w,{}};\n        }\n        s.answer.resize(n);\n\
    \        Wide w=s.trace(0,int(n),0,slack);\n        if(w==infinity)return std::nullopt;\n\
    \        return Result{w,std::move(s.answer)};\n    }\n\npublic:\n    // cost(leaf_index,\
    \ depth) returns int64_t or optional<int64_t> (forbidden\n    // if empty). It\
    \ must be deterministic for repeated calls.\n    template<class F>\n    static\
    \ std::optional<Result> solve(std::size_t n,int h,F&& cost,Options o) {\n    \
    \    return run(n,h,[&](int i,int d)->Wide{\n            Cost v=std::invoke(cost,i,d);\n\
    \            return v?Wide(*v):infinity;\n        },o);\n    }\n    template<class\
    \ F>\n    static std::optional<Result> solve(std::size_t n,int h,F&& cost) {\n\
    \        return solve(n,h,std::forward<F>(cost),Options{});\n    }\n    static\
    \ std::optional<Result> weighted(std::span<const I64> weights,int h,Options o)\
    \ {\n        return run(weights.size(),h,[&](int i,int d){return Wide(weights[i])*d;},o);\n\
    \    }\n    static std::optional<Result> weighted(std::span<const I64> weights,int\
    \ h) {\n        return weighted(weights,h,Options{});\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/TightHeightAlphabeticTree.hpp
  requiredBy:
  - tests/tight_height_alphabetic_tree.cpp
  - benchmarks/tight_height_alphabetic_tree.cpp
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/TightHeightAlphabeticTree.hpp
layout: document
title: "\u9806\u5E8F\u3064\u304D\u8449\u306E\u9AD8\u3055\u5236\u9650\u4E8C\u5206\u6728\
  \uFF08\u6DF1\u3055\u5225\u306E\u8CBB\u7528\uFF09"
---

## 問題

順番の決まった $N$ 枚の葉と高さ上限 $H$ が与えられる。葉を左から $0,1,\dots,N-1$ の順に置き、高さが $H$ 以下の二分木を作る。葉 $i$ の深さが $d_i$ のときの費用 $c(i,d_i)$ が与えられるので、費用の総和の最小値を求める。葉ごとに使用できない深さを指定してもよい。

根の深さを0とし、**全ての内部節点がちょうど2つの子を持つ**木を対象とする。順序を無視できる [LengthLimitedPrefixCode](https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html) とは別の問題。通常の重み付き目的で高さ上限がなければ [AlphabeticPrefixTree](https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html) も使える。

## API

`S = eez::fast::TightHeightAlphabeticTree` とする。

| 呼び出し・項目 | 意味 |
| --- | --- |
| `S::solve(n,h,cost)` | `cost(i,d)` に深さごとの費用を渡す。列の長さは `n`。 |
| `S::weighted(weights,h)` | $c(i,d)=w_i d$ を最小化する。重みは `span<const int64_t>`。 |
| `S::Result::cost` | 最小費用（符号付き128ビット）。 |
| `S::Result::depths` | 入力順の葉の深さ。 |
| `S::Options{restore,max_slack,max_state_cells}` | 復元の有無と探索規模の上限。最後の引数に渡す。 |

`cost(i,d)` は符号付き64ビット整数、または許さない深さを `std::nullopt` で表した `std::optional<int64_t>`。費用は負でもよい。同じ組を繰り返し評価する場合があるため、同じ引数には同じ値を返す。解が存在しなければ `std::nullopt`、`restore=false` で解がある場合は得点だけを返す。

$H$ は0〜62、$$N<\texttt{INT\_MAX}$$。葉が0枚なら空木で費用0、1枚なら深さ0に固定。$H>N-1$ の場合、解に影響しないので高さ上限を $N-1$ に丸める。範囲外の高さは `std::invalid_argument`。

## 計算量と制限

有効な高さを $h$、深さ $h$ の葉で埋めた完全二分木との差を $D=2^h-N$ とする。$D\ge0$ なら時間 $O(N(D+1))$。追加領域は得点だけなら $O(D+1)$、復元ありなら $O(N+D)$。$D=0$ なら深さが一意に決まるので時間 $O(N)$。

**葉の数が容量に近い、高さ制限の厳しい入力向け。** 既定では $D\le10^6$、かつ $N(D+1)\le4\times10^7$ が探索上限。いずれかを超える場合は、DPの配列を確保する前に `std::length_error` を投げる。上限は `Options` で変更できる。$D=0$ の一意なケースと空木はこの探索上限の対象外。値が禁止されているために解がない場合と、探索規模が大きすぎる場合は区別する。

## 仕組み

深さ $d$ の葉は、深さ $h$ にある長さ $2^{h-d}$ の整列した連続ブロックに対応する。全てのブロックが順番に並び、長さ $2^h$ の領域を隙間なく埋めると、条件を満たす木になる。

先頭の $i$ 葉が使った領域の長さを $i+s$ とすると、余分に使った長さ $s$ は常に $0\le s\le D$。次の葉のブロックが長さ $b$ なら、現在位置 $i+s$ が $b$ の倍数のときだけ置ける。長いブロックほど開始可能位置が少ないため、1葉の処理で試す遷移は合計 $O(D+1)$。

復元では葉の列を二分し、前半・後半の費用を両側から求めて境界の $s$ を決める。中間のDP表を残さず、以後は左右に分かれた狭い範囲で復元する。

## 使用例

~~~cpp
#include "fast/dp/TightHeightAlphabeticTree.hpp"
#include <cassert>
int main() {
    using S=eez::fast::TightHeightAlphabeticTree;
    std::vector<std::int64_t> weights{10,1,1};
    auto r=S::weighted(weights,2);
    assert(r && r->cost==14 && r->depths==std::vector<int>({1,2,2}));

    // 深さ 2,1,2 の並びは、葉の順序を固定すると作れない。
    std::vector<int> only{2,1,2};
    auto no=S::solve(only.size(),2,[&](int i,int d)->S::Cost {
        return d==only[i]?S::Cost{0}:S::Cost{};
    });
    assert(!no);
}
~~~

## 実測

`benchmarks/tight_height_alphabetic_tree.cpp` で、容量を超える部分木を除外し、容量いっぱいの部分木を直接計算する独立の区間DPと最小費用を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、符号付きの深さ別費用、固定シード、5回の中央値。比較側は費用のみ。

| 葉数・高さ・余り枠 | 区間DP | 本実装（費用のみ） | 本実装（復元あり） |
| --- | ---: | ---: | ---: |
| 1,000・10・24 | 10.7 ms | 0.152 ms | 0.374 ms |
| 1,904・11・144 | 954 ms | 1.91 ms | 4.57 ms |
| 8,183・13・9 | 29.1 ms | 0.586 ms | 1.28 ms |
| 40・14・16,344 | 2.07 ms | 3.84 ms | 6.10 ms |

余り枠が大きい場合、この方法は区間DPより遅くなることがある。
