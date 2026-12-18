---
title: 混合基数の Gray 順列挙・順位
documentation_of: ../../daily/math/MixedRadixGrayCode.hpp
---

## 問題

各座標の基数 \\(r_i>0\\) に対して、\\(0\le a_i<r_i\\) を満たす全タプルを列挙する。
隣り合うタプルでは一つの座標だけを 1 増減する。
同じ順序で、順位と指定順位のタプルも求める。

## API

- `MixedRadixGrayCode(radices)`: 基数列は uint64_t。ゼロ基数は std::invalid_argument。
  基数 1 の座標は常にゼロ。空の基数列には空タプル一つが対応する。
- `cursor()`: 全ゼロのタプルから始まる。`digits()` は内部の現在タプルへの const 参照。各タプルを保存するには、`next()` 前にコピーする。
  next() は次へ進み、変化した 0-indexed 座標 index と before/after を返す。
  完走後の `next()` は `std::nullopt` で、最後のタプルを保持する。
- `kth(k)` / `rank_of(digits)`: 0-indexed の反射 Gray 順の相互変換。
  不正なタプル・範囲外・uint64_t に収まらない順位なら std::nullopt。
  総個数が `uint64_t` を超えても、表現できる順位の `kth` は使用できる。総個数がちょうど $2^{64}$ のとき、`size()` は空でも $0$ から $2^{64}-1$ の全順位を指定できる。
- `size()`: 総個数が uint64_t に収まるなら返し、収まらなければ std::nullopt。
  カーソルの列挙は総個数を必要としない。`radices()` は構築に使った基数列への const 参照。

座標 0 が最も速く変化する。遅い座標を増やすたびに、それより速い座標の走査順が反転する。

## 計算量

座標数を \\(N\\) として、初期化と各順位変換は \\(O(N)\\)、保存領域は \\(O(N)\\)。
カーソルの next は、次に動く座標のポインタを端点で更新するため最悪 \\(O(1)\\)。
タプル全体のコピーには別に \\(O(N)\\) かかる。

## 使用例

~~~cpp
#include "daily/math/MixedRadixGrayCode.hpp"
#include <cassert>
int main() {
    const eez::daily::MixedRadixGrayCode code({2,3});
    auto cur=code.cursor();
    const auto s=cur.next();
    assert(s&&s->index==0&&s->before==0&&s->after==1);
    assert(code.kth(1)==cur.digits());
}
~~~
