---
title: 距離・長さ制約付き LZ 型列分割の最小費用
documentation_of: ../../fast/string/MinCostBackcopyParse.hpp
---

## 問題

長さ $N$ の列 $A$ を、左から順に次の操作で復元する。列全体を復元する費用の最小値を求める。

- **文字を書く**：位置 $i$ の値を1個書く。費用は $c_i$。
- **後方コピー**：現在位置 $i$ に、先に現れた位置 $j<i$ から $\ell$ 個コピーする。コピー方式ごとに距離 $i-j$ と長さ $\ell$ の許容範囲があり、費用は $b+s\ell$。元区間と先区間の重なりを許すかも方式ごとに指定する。

重なりを許した場合は、範囲を左から1個ずつコピーする。例えば先頭に `a` を書いた後、距離1で3個コピーすると `aaaa` を作れる。費用は負でもよい。どの操作も進むため、負費用があっても答えは有限。

これはトークン費用を固定した列分割の最適化であり、ビット列の生成や費用の推定は行わない。最長一致を貪欲に選ぶ通常のLZ分解は [LZFactorization](https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html) を使う。

## API

`S = eez::fast::MinCostBackcopyParse` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S::solve(sequence, literal_costs, tiers)` | 最小費用と操作列を返す。方式を省略すると1個ずつ書く。 |
| `S::Tier{min_distance,max_distance,min_length,max_length,base,per_symbol,allow_overlap}` | 両範囲は両端を含み、距離・長さとも1以上。費用は `base + length × per_symbol`。重なりは既定で許す。 |
| `result.cost` | 最小費用。符号付き128ビット整数。 |
| `result.tokens` | 順番に `Token{start,length,source,tier}`。すべて0始まり。1個書く操作は `length=1, source=tier=-1`。コピー元は条件を満たすものの1つ。 |

列は `std::string_view`（バイト単位）または `std::span<const std::int64_t>`。文字を書く費用は列と同じ長さの `std::span<const std::int64_t>`、コピー方式は `std::span<const S::Tier>`。各費用の入力は `int64_t`。

最後に `S::Options` を渡し、`restore=false` で操作列を省略できる。長さ・距離の範囲や費用列の長さが不正なら `std::invalid_argument`。C++20 と、128ビット整数を扱える GCC/Clang が必要。列長・方式数は `INT_MAX` 未満。各方式について、幾何的に可能な開始位置数の合計は既定で800万まで。超えたら `std::length_error` を投げる。`max_tier_starts` で変更可。これはバイト数の上限ではない。

## 計算量と仕組み

幾何的に使える方式の個数を $T$、そのうち距離候補が16個以下のものを $T_s$、残りを $T_b$ とする。入力の検査（列長と指定された方式数に線形）を除いた時間は、方式がなければ $O(N)$、狭い方式だけなら $O(NT_s)$、広い方式があれば $O(N\log N+NT_b\log N+NT_s)$。距離候補が少ない方式だけなら、接尾辞配列を構築しない。追加領域は $O(N+NT)$。全方式が狭い場合は接尾辞配列の領域が不要。広い方式がある場合、既存の `SuffixIndex` の LCP 補助表 $O((N/64)\log(N/64))$ が別途必要（ブロック数が2以上の場合）。

1. **コピーできる最大長**：距離範囲内から最大長を求める。距離候補が狭い場合は一定距離を保った一致長を後ろから数える。広い場合は接尾辞配列上で所定長以上一致する順位区間を取り、距離範囲に入る最も古い位置を区間最小値で探す。重なりを禁止する場合、最も古い位置で重なるなら他の候補でも重なる。
2. **右端の単調性**：開始位置を1つ進めても、元位置も1つ進めれば同じ距離のまま一致の末尾を引き継げる。結果の右端は後退しない。成功した試行は右端を進め、失敗は各開始位置で高々1回。
3. **最小費用**：開始位置 $i$ から終了位置 $r$ へのコピーの費用は、開始側の $dp[i]+b-si$ と終了側の $sr$ に分離できる。開始位置ごとの有効な終了位置も単調なので、方式ごとに単調キューで開始側の最小値を保つ。全ての長さを試す必要はない。

## 使用例

~~~cpp
#include "fast/string/MinCostBackcopyParse.hpp"
#include <cassert>
int main() {
    using S = eez::fast::MinCostBackcopyParse;
    std::vector<std::int64_t> literal(4,3);
    std::vector<S::Tier> copies{ {1,1,2,3,2,0,true} };
    auto r=S::solve("aaaa", literal, copies);
    assert(r.cost==5 && r.tokens.size()==2);
    assert(r.tokens[1].source==0 && r.tokens[1].length==3);
}
~~~

## 実測

範囲内の元位置を全探索してコピー可能長を求め、その長さまで全候補を試す独立の64ビットDPと比較した。接尾辞配列の構築を含め、復元なし、GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。`benchmarks/min_cost_backcopy_parse.cpp` で再現できる。

| 入力長・記号数・距離 | 全探索DP | 本実装 |
| --- | ---: | ---: |
| 7,500・4記号・1〜7,500、重なり不可 | 331 ms | 2.88 ms |
| 12,000・4記号・1〜12,000、重なり可 | 853 ms | 5.16 ms |
| 12,000・単一記号・1〜12,000、重なり不可 | 52.6 ms | 6.53 ms |
| 12,000・4記号・8〜14、重なり不可 | 0.650 ms | 0.528 ms |
| 12,000・4記号・8固定、重なり不可 | 0.117 ms | 0.124 ms |

元位置がごく少なく、長さも短い場合は、全探索との差は小さく、上表のように増速しないこともある。
