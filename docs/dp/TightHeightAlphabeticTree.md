---
title: 順序つき葉の高さ制限二分木（深さ別の費用）
documentation_of: ../../fast/dp/TightHeightAlphabeticTree.hpp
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
