---
title: 区間内の部分配列の最小値和・最大値和
documentation_of: ../../fast/data-structure/OfflineSubarrayExtremaRanges.hpp
---

## 問題

整数列 $A$ と位置区間 $[l,r)$ のクエリが与えられる。
各クエリについて、区間内に完全に含まれる**連続な**非空部分配列をすべて取り、
それぞれの最小値の総和と最大値の総和を求める。

すべてのクエリに共通して、部分配列の長さを $K$ 以上 $U$ 以下に限定できる。
$A$ に同じ値が複数あっても、異なる添字区間は別々に数える。

## API

| API | 内容 |
| --- | --- |
| `solve(a, queries)` | 長さ制限なし。クエリ順の `vector<Result>` を返す。 |
| `solve(a, queries, {K,U,backend})` | 範囲 $[K,U]$ の長さだけ含める。方式は省略時 `Automatic`。 |
| `Query{l,r}` | 半開区間。空区間も指定できる。 |
| `result.sum_minimum`, `result.sum_maximum` | 符号付き128ビットの総和。該当する部分配列がないときはともに0。 |
| `result.sum_spread()` | 各部分配列の「最大値−最小値」の総和。 |

値の型は `std::int64_t`。$0\le l\le r\le |A|$、$1\le K\le U$ が必要。
クエリと列のサイズ上限はそれぞれ $2^{26}$ だが、
広い区間の強制 Sweep はそれよりかなり早くメモリ制限に達しうる。
`Direct` と `Sweep` は検証・比較用にも使える。

~~~cpp
#include <cassert>
#include <vector>
#include "fast/data-structure/OfflineSubarrayExtremaRanges.hpp"

int main() {
    using S = eez::fast::OfflineSubarrayExtremaRanges;
    const std::vector<S::Value> a{2,-1,3};
    const std::vector<S::Query> q{ {0,3},{1,2},{2,2}};
    const auto ans = S::solve(a,q,{2,3});
    assert(ans[0].sum_minimum == -3 && ans[0].sum_maximum == 8);
    assert(ans[0].sum_spread() == 11 && ans[1].sum_spread() == 0);
}
~~~

## 計算量

$Q$ をクエリ数、$N$ を長さ条件を満たすクエリ全体の左右端で切り出した列の長さとする。
$W$ は同じクエリの幅の総和。$N\le1$ なら照会あたり定数時間（$Q=0$ なら定数時間）。

| 経路 | 時間 | 領域 |
| --- | --- | --- |
| 直接法 | $O(Q+W)$ | $O(Q+\max(r-l))$ |
| 固定長、または長さ制限なし・共通左端／右端 | $O(N+Q)$ | $O(N+Q)$ |
| 一般の半開区間 | $O((N+Q)\log N)$ | $O(N+Q)$ |

固定長は単調キュー、共通端点は単調スタック。
一般の場合は右端 $e$ を順に進め、単調スタックで最小値・最大値が同一に変わる左端の区間を得る。
長さ条件を満たす左端だけ、現在の値を累積値に加える。
長さ制限なしなら、閉じた単調スタックのランの寄与を Fenwick 木に一括登録できる。

## 実測と使い分け

GCC C++20、ビルド処理込みの3回中央値。
$|A|=24{,}000$、広い区間5,200件で、長さ12〜950の直接法 2,245 ms → 自動 40.3 ms。
長さ制限なしでは 1,854 ms → 4.68 ms。
幅12以下では 1.33 ms → 1.62 ms で、短いクエリだけなら集計方法の選択自体が負担になる。
列全体に対する長さ別の集計だけでよければ `SubarrayExtremaProfile` が別にある。
