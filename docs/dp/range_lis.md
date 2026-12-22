---
title: 静的な区間 LIS / LNDS 長のオンライン問い合わせ
documentation_of: ../../fast/dp/RangeLIS.hpp
---

固定列の任意の区間について、最長増加部分列の**長さ**を求めます。
クエリを事前にまとめたり、順序を変更したりする必要はありません。
列の変更や、部分列そのものの復元には対応しません。

## API

ヘッダー: `fast/dp/RangeLIS.hpp`。型: `eez::fast::RangeLIS`。

- `RangeLIS(values, nondecreasing = false, less = std::less<>())`:
  `std::vector<T>` の現在の列を前処理します。入力列は保持しないため、
  構築後に元のベクトルを破棄しても構いません。
  既定は狭義単調増加 (LIS) です。`nondecreasing=true` で広義単調増加 (LNDS) になります。
  比較器 `less` は strict weak ordering を満たすものとします。
  両方向とも小さくない値は同値として扱います。
- `query(l,r) -> int`: 0 始まりの半開区間 `[l,r)` にある最長部分列の長さです。
  空区間は 0。範囲外や `l > r` は `std::out_of_range` です。

空列も構築できます。列長が `INT_MAX` を超える場合は `std::length_error`。
比較器で順序を変えた場合、増加・同値の定義もそれに従います。
オンラインなのは問い合わせ順だけで、列自体は静的です。

## 使用例

```cpp
#include "fast/dp/RangeLIS.hpp"
#include <cassert>

int main() {
    const std::vector<int> values = {3, 1, 3, 2, 2, 4};
    const eez::fast::RangeLIS strict(values), weak(values, true);

    assert(strict.query(2, 5) == 1); // {3,2,2}
    assert(strict.query(1, 6) == 3); // {1,2,4}
    assert(weak.query(1, 6) == 4);   // {1,2,2,4}
    assert(strict.query(0, 0) == 0);
}
```

## 仕組みと計算量

値を順位に置き換えます。同値のとき、狭義版は元の位置が**後ろ**の項目を先に順位付けし、
同値の 2 点を狭義増加列へ同時に取れないようにします。
広義版は位置が**前**の項目を先に順位付けし、同値の項目も位置の順に取れるようにします。
これでどちらも、重複のない順位の狭義 LIS に帰着します。

`i <= j` で `D(i,j) = j-i-LIS(i,j)` を不足数とし、`i > j` なら 0 とします。
小さい順位群と大きい順位群へ分け、群ごとの不足数を再帰で計算します。
群から除いた位置は密度の恒等点として元の座標に戻します。
これにより、列全体での長さから、その群だけでの LIS 長を引いた値を表せます。
低順位の部分列と高順位の部分列は、位置の切断 x を境に順序を壊さず連結できます。
したがって不足数は左右の不足数行列の min-plus 積です。
`x < i` または `x > j` の分割は、行列の単調性から `[i,j]` に寄せても悪化しません。

不足数の密度ベクトルを [部分置換の Monge 積](https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html) で合成し、
最後にビット詰めした wavelet matrix に格納します。
点のない行は、どの問い合わせにも数えられない列 n として扱います。
各問い合わせでは行 `>= l`、列 `< r` の密度点を数えて `r-l` から引きます。

比較器の 1 呼び出しを定数時間とすると、前処理は `O(n log² n)`、
問い合わせは `O(log n)` です。
構築の作業領域は線形です。保持する索引は
`O(n log n)` ワードです。64 bit ブロックと prefix カウンターで表現し、
元の列や密な行列は保持しません。

[Library Checker: Static Range LIS Query](https://judge.yosupo.jp/problem/static_range_lis_query)
のアダプターは重複なしの狭義版を検証します。
重複と広義版・独自比較器は別に素朴な部分列 DP と照合します。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。

| 列 / クエリ数 | 構築 | 問い合わせ | ピーク RSS |
| --- | ---: | ---: | ---: |
| 無作為な置換 1 万要素 / 2,000 件 | 約 0.0175 秒 | 約 0.28 ms | 約 2.5 MiB |
| 無作為な置換 20 万要素 / 20 万件 | 約 0.56 秒 | 約 0.056 秒 | 約 21 MiB |
| 512 種類の値、広義版 20 万要素 / 20 万件 | 約 0.47 秒 | 約 0.061 秒 | 約 21 MiB |

1 万要素のケースはクエリごとに二分探索を使う通常の LIS と全結果が一致し、
その比較実装は約 0.174 秒でした。20 万要素のケースでは一部を比較しています。
クエリが少ない場合は前処理をしない方が有利なことがあります。
