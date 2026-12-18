---
title: 重み付き非復元リザーバサンプリング
documentation_of: ../../daily/math/WeightedReservoir.hpp
---

## 問題

相異なる ID と非負の重みを持つ要素が一つずつ与えられる。
残っている要素の重みに比例して一つずつ選ぶ非復元抽選を、
全要素を保存せずに行う。抽選は高々 \\(K\\) 個とする。

## API

- `WeightedReservoir(K)`：最大 \\(K\\) 個を保持する。
- `sample(id,weight,engine)`: 乱数生成器から標本用の一様乱数を取り、候補を追加する。
- `consider(id,weight,u)`: \\(0<u<1\\) の乱数を呼び出し側で与える版。
  ID は `uint64_t`。どちらも候補がその時点で採用された場合だけ `true`（あとで追い出されることはある）。
  ゼロ重みや容量0では不採用。`consider` はその場合も `u` を検査し、`sample` は乱数を消費しない。不正な値は `std::invalid_argument`。
- `capacity()` / `size()`：指定容量と現在保持する件数。
- `merge(other)`: 同じ容量で、ID の重ならない集合を一つにする。
  相手の集計を変更しない。同一オブジェクトや異なる容量なら `std::invalid_argument`。ID の重複は検査しない。
- `ordered_ids()`: 抽選順の ID 列を返す。同じ優先度の比較は ID の昇順。
  全体の正重み要素数が容量未満なら、それらすべてを返す。

重みは有限の非負 long double とする。各要素の乱数は異なるグループ間も含めて独立であること。
sample は 52 ビットの整数一様乱数を使い、実装は浮動小数点なので連続分布の近似。
復元抽選を何度も行う場合や 64 ビット整数比率が厳密に必要な場合は IntegerAliasSampler と用途が異なる。

## 計算量

容量 \\(K\\) として、追加 \\(O(1+\log(K+1))\\)、結合と順序付き取得は
\\(O(K(1+\log(K+1)))\\)、保存 \\(O(K)\\)。

重み \\(w_i>0\\) の要素に \\(-\log(u_i)/w_i\\) を割り当て、最小の \\(K\\) 個を残す。
独立な指数分布の競争により、次の要素は残りの重みに比例して選ばれる。
比較は \\(\log(-\log(u_i))-\log(w_i)\\) で行い、極端な重みでの商の桁あふれを防ぐ。
各群で落ちた候補の前にはすでに同じ群の \\(K\\) 個があるため、結合時に再考する必要はない。

## 使用例

~~~cpp
#include "daily/math/WeightedReservoir.hpp"
#include <cassert>
int main() {
    eez::daily::WeightedReservoir a(1),b(1);
    a.consider(10,1,0.5L);
    b.consider(20,2,0.5L);
    a.merge(b);
    assert((a.ordered_ids()==std::vector<std::uint64_t>{20}));
}
~~~
