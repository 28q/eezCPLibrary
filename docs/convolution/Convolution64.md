---
title: 任意の64ビット法・mod 2⁶⁴ の多項式畳み込み
documentation_of: ../../fast/convolution/Convolution64.hpp
---

## API

- `convolution_mod_u64(a,b,modulus,memory_budget=512MiB)`：
  任意の正の符号なし64ビット法で畳み込みます。入力係数は関数内で正規化し、出力は法未満です。
  法0は例外、法1は全係数が0です。
- `convolution_wrap_u64(a,b,memory_budget=512MiB)`：符号なし64ビットの桁あふれ、
  すなわち法 2^64 の畳み込みです。入力・出力は符号なし64ビット。
- 空の入力があれば空を返します。その他では出力長 `n+m-1` は最大 2^23。
  内部バッファ（返値を含む、呼び出し側の入力を除く）の予算超過は例外です。
  予算は要素バッファのバイト数のみで、呼び出し側の入力や実行時のオーバーヘッドは含みません。
  超過は `length_error`。全体の RSS を512 MiB 以下に制限するものではありません。
  最大変換長 2^23、64ビット一般法の3対角成分を使う測定では、
  2本の入力を含めたピーク RSS は525,696 KiB（約513 MiB）でした。

固定の3素数で NTT し、CRT の積より前の整数係数が小さい場合はそのまま復元します。
上限が大きい場合は上下32ビットに分け、低×低・低×高+高×低・高×高を別々に復元します。
2^64 の場合は高×高を計算しません。比較・復元・剰余は全て整数で行います。

長い入力は変換長 L に対し O(L log L) 時間、O(L) 領域で、L は出力長以上の最小の2冪です。
短い方が16要素以下なら直接積を使います。AVX2 は必要ありません。

```cpp
#include <cassert>
#include "fast/convolution/Convolution64.hpp"
int main() {
    const std::uint64_t a[] = {2,3}, b[] = {5,7};
    const auto c=eez::fast::convolution_mod_u64(a,b,11);
    assert(c[0]==10 && c[1]==7 && c[2]==10);
}
```
