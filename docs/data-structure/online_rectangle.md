---
title: 完全オンライン二次元矩形集約
documentation_of: ../../fast/data-structure/OnlineRectangle.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 最初は点がありません。点 (x,y) に値を代入する操作と、点を削除する操作が与えられます。

### 求めるもの

- 照会ごとに、閉長方形 [xl,xr] × [yl,yr] 内に存在する点の値を集約します。たとえば総和を求めます。

## 制約（適用条件）

- 座標は符号付き 64 ビット。x・y とも事前登録は不要です。
- 集約は可換モノイド（和・最小値など）。空なら単位元を返します。
- 計算量は内部乱数への非適応を仮定した期待値です。最悪時の高速性は保証しません。

## API

- ヘッダー: `fast/data-structure/OnlineRectangle.hpp`
- 型: `eez::fast::OnlineRectangle<Monoid>`
- `OnlineRectangle(monoid)`: 空の集合を作ります。優先度生成のシードを内部で選びます。
  `OnlineRectangle(monoid, seed)` とすると `std::uint64_t` の固定シードで再現できます。
- `assign(x, y, value)`: 点を追加、または既存の点の値を置換します。
  単位元を代入しても点は存在し続けます。
- `erase(x, y) -> bool`: 点を削除します。存在しなければ `false` です。
- `get(x, y) -> std::optional<T>`: 現在の値を返します。存在しない点は `nullopt` です。
- `fold(xl, xr, yl, yr) -> T`: **閉区間** `[xl,xr] × [yl,yr]` 内の点を集約します。
  条件を満たす点がない場合や端点が逆順の場合は単位元です。
- `size() -> std::size_t`: 存在する点の数を返します。

`Monoid` は `value_type`、const で呼べる `identity()` と
`combine(const T&, const T&)` を提供してください。演算は結合的かつ可換で、
`identity()` は両側単位元です。逆元は必要ありません。
単位元・演算結果を含むすべての値は取り扱う型で正確に表現できるものとします。
値はコピー・ムーブ構築および代入ができる必要があります。
更新中の `combine` と値のコピー・ムーブ・代入は例外を送出しない前提です。
プールのページは新規挿入の変更前に確保しますが、値や演算が例外を送出した後に
壊れた更新状態から復帰する保証はありません。

最小値など、`combine(a,a)==a` を満たす場合だけ
`static constexpr bool idempotent = true` を指定できます。
この場合に限り `==` が必要で、現在の結果が部分木全体の集約を吸収するなら、
その部分集合を加えても結果が変わらないため、部分木を飛ばせます。
和などではこの指定をしないでください。

## 使用例

閉矩形内の点の値の和です。単位元と、点が存在しないことを区別できます。

```cpp
#include "fast/data-structure/OnlineRectangle.hpp"
#include <cassert>
#include <cstdint>

struct Sum {
    using value_type = std::int64_t;
    value_type identity() const { return 0; }
    value_type combine(value_type a, value_type b) const { return a + b; }
};

int main() {
    eez::fast::OnlineRectangle rect(Sum(), 42);
    rect.assign(-3, 8, 5);
    rect.assign(4, -2, 7);
    rect.assign(4, 8, 0);
    assert(rect.fold(-3, 4, -2, 8) == 12);
    assert(rect.get(4, 8) == 0 && !rect.get(0, 0));

    const bool removed = rect.erase(-3, 8);
    assert(removed && rect.fold(-3, 4, 8, 8) == 0);
    assert(rect.size() == 2);
}
```

## 仕組みと計算量

符号付き x を順序を保つビット表現に変換し、上位 16 bit は 4 分木、残りは 16 分木で管理します。
疎な子・兄弟リンクを使い、各 x 接頭辞の内部は `(y,x)` 順の treap です。
1 点は 21 個の内部セルに登録しますが、座標・値・優先度は 1 個の点レコードに共有します。
矩形分解で得た互いに素な x 区間ごとに y 範囲の集約を取り、`combine` でまとめます。
問い合わせは構造自体のセルを確保・変更しません。

接頭辞の深さを D（ここでは 20）、最大の分岐数を R（同 16）、点数を P とします。
優先度に対して入力が非適応的であるとき、代入・削除は期待 `O(DR + D log P)`、
点取得は期待 `O(DR + log P)`、矩形集約は期待 `O(DR log P)` です。
偏った treap では対数部分が線形になり、再帰の深さも線形になり得ます。
優先度は乱数で選ぶため、利用者が選べる固定シードに対して最悪時間を保証しません。

点レコードと内部セル、不要になった接頭辞はプール内で再利用します。
使用中セルは `O(PD)` ですが、ページは以前に必要になった容量を保持し、削除時に
OS へ返しません。セル番号が表現範囲を超える場合は `std::length_error` です。

両座標を事前に登録できる和の集約なら、登録座標を使う疎な二次元 Fenwick 木のほうが
実用的な場合があります。この型を採用する理由は、未知の座標と逆元不要の集約にあります。

## ローカル計測

20 万点を維持し、座標ペアの移動 2.5 万回（削除と挿入）、代入 2.5 万回、
広い x 範囲・狭い x 範囲の矩形問い合わせを各 2.5 万回実行しました。
値は符号付き 64 bit の最小値で、Linux の GCC C++20、`-O3 -mno-avx -mno-avx2` です。
枝刈りありは 3 シードの中央値、枝刈りなしは 1 回の実測です。

| 点・問い合わせの分布 | 枝刈り | ピーク RSS | 混合操作の合計 | 広い x の p50 / p95 |
| --- | --- | ---: | ---: | ---: |
| ランダムな x,y を移動 | あり | 約 151 MiB | 約 2.85 秒 | 32 / 63 µs |
| ランダムな x,y を移動 | なし | 約 151 MiB | 約 4.44 秒 | 72 / 153 µs |
| 対角線付近、y 範囲は細い | あり | 約 146 MiB | 約 1.61 秒 | 20 / 33 µs |
| 対角線付近、y 範囲は細い | なし | 約 146 MiB | 約 1.80 秒 | 21 / 36 µs |

枝刈りの効果は点・値・問い合わせの分布に依存します。
競技サイトの制限時間や最悪時の速度を保証するものではありません。

## 検証

自作テストでは単位元の代入・削除・再挿入、64 bit の端点、
枝刈りの有無を含む集約結果を確認しています。
別途 [Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum)
の公式生成データ 18 ケースを、加算を `get` と `assign` に置き換えて
ローカルで照合し、すべての出力が一致しました。
ただし、汎用の和で 9 秒を超えるケースもあり、問題の 5 秒制限内での通過は確認していません。
