---
title: 拡張 Hamming 符号
documentation_of: ../../daily/math/ExtendedHammingCode.hpp
---

## 問題

固定長のビット列を符号化し、受信した符号語から 1 ビット誤りを訂正し、2 ビット誤りを検出する。

## API

- `ExtendedHammingCode(data_bits)`: データ幅は 1 から 57 ビット。word_bits() は符号語幅を返す。
- `encode(data)`: uint64_t の下位データ幅を使って一つの符号語を返す。
- `decode(word)`: 結果は clean、corrected、または uncorrectable。
  成功時に data と修正済み word が入る。訂正した場合 corrected_bit に最下位を 0 としたビット番号が入る。
- 範囲外の幅や、規定の幅を越える入力は std::invalid_argument。

誤りが高々 2 ビットの場合の設計。3 ビット以上では誤訂正や見逃しがありうる。
検査ビットは 1-indexed の 2 の冪の位置、全体パリティは最上位ビット。
余った上位位置は含めない短縮符号を作る。

## 計算量

符号語幅を \\(B\\) とすると符号化・復号ともに時間 \\(O(B)\\)、追加空間 \\(O(1)\\)。
1 ビット誤りではその位置がシンドロームとして現れる。全体パリティで奇数・偶数を区別するため、
2 ビット誤りを 1 ビットと取り違えない。

## 使用例

~~~cpp
#include "daily/math/ExtendedHammingCode.hpp"
#include <cassert>
int main() {
    const eez::daily::ExtendedHammingCode code(4);
    const auto word=code.encode(11);
    auto corrected=code.decode(word^4);
    assert(corrected.data==11&&corrected.corrected_bit==2);
    assert(!code.decode(word^5).data);
}
~~~
