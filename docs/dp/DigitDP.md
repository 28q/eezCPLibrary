---
title: 桁列条件を満たす整数の個数
documentation_of: ../../daily/dp/DigitDP.hpp
---

基数・非負整数の上限・桁を処理する有限状態機械に対して、0から上限までの整数のうち受理される数を求める。

## API

- `eez::daily::digit_dp<Count>(bound,base,states,initial,next,accept)`：最上位から並べた上限の桁列と、基数 $B$、状態数 $S$、初期状態を渡す。
- `next(state, digit)` は次状態を返す。$-1$ はその遷移を禁止。先頭の非ゼロ桁が出る前のパディングゼロは `next` に渡さない。開始後のゼロは通常の桁として渡す。
- `accept(state, begun)` は受理判定。整数 $0$ は初期状態・`begun=false` の寄与として数え、桁 `0` の遷移は行わない。空の上限桁列は上限0を表す。

## 制約（適用条件）

- $B\ge2$、$S>0$、桁は $[0,B)$、初期状態は $[0,S)$。`next` の戻り値は $-1$ または有効な状態。範囲はデバッグ時の `assert` で検査するため、公開APIの例外処理に頼らない。
- `next`・`accept` は到達不能な状態にも呼ばれる。有効な全状態・桁で定義し、呼び出しを実際に受理した整数の列挙には使わない。
- `Count{}` は0、`Count{1}` は1で、`+=` が必要。厳密な個数が必要なら途中の個数も表せる型を指定する。
- 桁数 $L\geq1$、コールバックが $O(1)$ なら時間 $O(LSB)$、追加空間 $O(S)$。$L=0$ でも状態ごとの初期化と受理判定があるため $O(S)$ 時間。

## 使用例

~~~cpp
#include "daily/dp/DigitDP.hpp"
#include <cassert>
int main() {
    const auto answer = eez::daily::digit_dp<int>({2, 0}, 10, 2, 0,
        [](int state, int digit) { return (state + digit) % 2; },
        [](int state, bool begun) { return begun && state == 0; });
    assert(answer == 10); // 0 is excluded. Of 1..19, nine have even digit sum; 20 adds one.
}
~~~
