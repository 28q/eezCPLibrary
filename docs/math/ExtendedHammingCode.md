---
title: 拡張 Hamming 符号
documentation_of: ../../daily/math/ExtendedHammingCode.hpp
---

## 問題

固定長のビット列を符号化し、受信した符号語から 1 ビット誤りを訂正し、2 ビット誤りを検出する。

## API

- `ExtendedHammingCode(data_bits)`: データ幅は1〜57ビット。`data_bits()` はデータ幅、`word_bits()` は全体パリティを含む符号語幅を返す。57ビットのデータでは符号語は64ビット。
- `encode(data)`: `std::uint64_t` に収めたデータを一つの符号語にする。上位の余分なビットを切り捨てず、不正として拒否する。
- `decode(word)`: `Decoded::status` は `ExtendedHammingCode::Status::{clean,corrected,uncorrectable}` のいずれか。
  前二者では `data` と修正後の `word` が有効。訂正時のみ `corrected_bit` に最下位から0始まりの番号が入り、全体パリティの訂正も含む。訂正不能では3つの optional は全て空。
- 範囲外の幅や、規定の幅を超える入力は `std::invalid_argument`（受信データの訂正不能とは別）。

誤りが高々 2 ビットの場合の設計。3 ビット以上では誤訂正や見逃しがありうる。
検査ビットは 1-indexed の 2 の冪の位置、全体パリティは最上位ビット。
余った上位位置は含めない短縮符号を作る。

## 計算量

符号語幅を $B$ とすると符号化・復号ともに時間 $O(B)$、追加空間 $O(1)$。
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
