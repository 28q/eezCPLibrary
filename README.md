# eez CP Library

C++ の競技プログラミングライブラリ。**普段使いの短い実装**と**速度特化の実装**は別ファイルです。必要な方だけを取り込めます。

| 用途 | 普段使い（`eez::daily`） | 速度特化（従来のAPI） |
| --- | --- | --- |
| 998244353 の畳み込み | [`daily/ntt998.hpp`](daily/ntt998.hpp) | [`convolution/ntt998.hpp`](convolution/ntt998.hpp) |
| FPS 逆元・線形漸化式 | [`daily/fps998.hpp`](daily/fps998.hpp) | [`fps/fps998.hpp`](fps/fps998.hpp)・[`fps/BostanMori.hpp`](fps/BostanMori.hpp) |
| バッファ付き入出力 | [`daily/fastio.hpp`](daily/fastio.hpp) | [`IO/fastio_unsafe.hpp`](IO/fastio_unsafe.hpp) |

## 普段使い

C++20。AVX2 や特別なコンパイルフラグは不要です。NTT と入出力は各1枚で完結し、FPS は普段使いの NTT だけを読み込みます。速度特化版を内部で呼び出すことはありません。

```cpp
#include "daily/ntt998.hpp"
#include "daily/fastio.hpp"

int main() {
    eez::daily::fastio io;
    int n, m;
    if (!io.read(n, m)) return 0;
    std::vector<int> a(n), b(m);
    for (auto& x : a) if (!io.read(x)) return 0;
    for (auto& x : b) if (!io.read(x)) return 0;
    const auto c = eez::daily::ntt998::convolution_mod(a, b);
    for (std::size_t i = 0; i < c.size(); ++i) {
        if (i) io.write(' ');
        io.write(c[i]);
    }
    io.write('\n');
}
```

- **畳み込み:** 整数 vector なら `convolution_mod(a, b)`、専用の `mint` 列なら `convolution(a, b)` / `square(a)`。結果長は最大 \(2^{23}\)。空入力なら空を返します。
- **FPS:** `eez::daily::fps998::inv(f, n)` は逆数の先頭 `n` 項（最大 \(2^{22}\)）。`linear_recurrence(a, c, k)` は初期値 `a` と係数 `c` から 0-index の第 `k` 項を返します。`c[0]` が直前の項に掛かる係数です。
- **入出力:** `read(x, y)` は64ビット以下の整数型（`bool` や `char` を除く）と `std::string` の空白区切り入力に対応します。EOF・不正な値・範囲外では `false`。 `print(x, y)` は空白区切り＋改行。バッチ実行向けです。対話問題には使わないでください。
- 単純な提出ならこの版から。より広い型の入出力が必要なら [`IO/fastio_safe.hpp`](IO/fastio_safe.hpp) もあります。

## 速度特化

従来のヘッダ・型・API は変更していません。SIMD版は対応する x86 CPU とリポジトリの [verify 用フラグ](.verify-helper/config.toml) を使ってください。巨大な畳み込み、アライン済みバッファの再利用、入出力をまとめた処理には [従来の NTT API](docs/convolution/ntt998.md) を使います。普段使いの `mint` と従来の Montgomery 型は別型です。意図して併用する場合は `val()` を通して値を変換してください。

## 幾何

- [格子点の数え上げ](docs/geometry/lattice.md)：有限ボックス内で、半平面・二次曲線・有理式の論理条件を満たす整数点の個数と座標和を厳密に計算する。C++20、AVX2不要の独立ヘッダです。

## ローカルテスト

```sh
g++ -std=c++20 -O2 tests/daily.cpp -o /tmp/eez-daily && /tmp/eez-daily
```
