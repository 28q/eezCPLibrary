---
title: 形式的冪級数の指数・対数・冪・平方根（fast）
documentation_of: ../../fast/fps/Analytic998.hpp
---

法 $p=998244353$ の係数列 $f$ と精度 $N$ に対して、
$\exp(f),\log(f),f^k,\sqrt f$ のいずれかを $x^N$ で打ち切って求める。

## API

名前空間は `eez::fps998`。入力は低次から並べた `std::span<const mint>`。
不足する係数は 0 とみなし、結果は常に長さ $N$ とする。

| 関数 | 条件・返り値 |
|:--|:--|
| `exp(f,N)` | $f(0)=0$。指数の係数列を返す。 |
| `log(f,N)` | $f(0)=1$。定数項が $0$ の対数を返す。 |
| `pow(f,k,N)` | `std::uint64_t` の指数 $k$。$k=0$ なら零級数に対しても $1$。 |
| `sqrt(f,N,root)` | $g^2\equiv f\pmod{x^N}$ の解を `std::optional<poly>` で返す。零級数の解には零級数を選ぶ。 |

`root(c)` は最初の非零係数 $c$ の希望する平方根を `std::optional<mint>` で返す関数。根の符号はその指定に従う。先頭次数が奇数、またはスカラーの根を取得・検証できない場合、`sqrt` は `std::nullopt` を返す。不定な高次係数は 0 とする。

$0\le N\le2^{23}$。長さ 0 は定数項を検査せず空の結果を返す。非零長での `exp` / `log` の定数項違反は `std::invalid_argument`、長さ上限を超えると `std::length_error`。
C++20、x86 の AVX2・BMI・BMI2・LZCNT・POPCNT など [fast NTT](../../fast/convolution/ntt998.hpp.html) と同じ命令セット・ビルド条件が必要。移植性が必要なら [daily の FPS](../../daily/fps/FPS.hpp.html) を使う。

~~~cpp
#include "fast/fps/Analytic998.hpp"
using namespace eez::fps998;
auto e = exp(poly{0, 1}, 4);     // [1, 1, 1/2, 1/6] (mod p)
auto l = log(poly{1, 1}, 4);     // [0, 1, -1/2, 1/3]
auto p = pow(poly{0, 1}, 3, 5);  // [0, 0, 0, 1, 0]
auto s = eez::fps998::sqrt(poly{1, 2, 1}, 3, [](mint c) -> std::optional<mint> {
    if (c == mint(1)) return mint(1); // この例では定数項 1 の枝 [1, 1, 0]
    return std::nullopt;
});
~~~

## 計算量と使い分け

$N\ge2$ の密な入力は時間 $O(N\log N)$、領域 $O(N)$。`pow` はさらにスカラー冪の $O(\log k)$（$k\ge2$）、`sqrt` はスカラー平方根 1 回を要する。スカラー冪が不要な場合や零級数は早期に返す。

- `exp` / `log` / `pow`：短い級数と非定数の非零項数 $s\le24$ は係数漸化式で計算する。時間は $s>0$ で $O(Ns)$、$s=0$ で $O(N)$。正の先頭次数をもつ `pow` は、まず次数のずれを取り除く。正規化後の疎な `sqrt` も $2^{-1}$ 乗用の同じ係数漸化式で計算する。
- 密な `exp` は $$D=x\,d/dx$$ として、既知の $g\equiv\exp(f)\pmod{x^m}$ から高次部の $gDf-Dg$ を長さ $2m$ の巡回積で取り出す。$g$ で割って積分し、得られた補正に $g$ を掛ける。倍精度への更新では $g$ の変換結果をこの二つの積で再利用する。
- `sqrt` は $(f-g^2)/(2g)$ の新しい係数だけを計算する。最後の段で追加する係数が 16 個以下なら必要な区間を直接走査し、不要な全長変換を避ける。

## 実測

Xeon Platinum 8573C、GCC 14.2、`-O3 -mavx2`。密な乱数入力、`pow` は $k=117$・定数項 1。3 実装を同じコアで交互に測定し、ウォームアップ後 7 回の中央値を採った。各出力は計測外で全係数を照合した。以下は $N=262144$、単位 ms。

| | fast | 同じ AVX 畳み込みを渡した汎用 FPS | portable daily |
|:--|--:|--:|--:|
| exp | 60.2 | 71.1 | 911.1 |
| log | 35.6 | 57.7 | 752.6 |
| pow | 82.6 | 111.1 | 1491.2 |
| sqrt | 36.4 | 71.4 | 1016.4 |

すべての長さで最速とは限らない。同じ条件の $N=65536$ の `pow` は fast 42.3 ms、同じ AVX 畳み込みの汎用版 34.2 ms、portable daily 539.3 ms だった。この一点を根拠にサイズ専用の分岐は設けていない。[測定コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/fps_analytic998.cpp)・[他の長さの測定値](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/results/fps_analytic998_xeon8573c.csv)。

疎入力は非零項の配置でも変わる。$N=4096$、定数項 1、非定数項 13 個・$k=117$ の交互測定では、密な経路を使った初版に対して、疎な冪の漸化式は 1036 → 162 µs（次数 1～13）、879 → 140 µs（等間隔に配置）。平方根はそれぞれ 393 → 142 µs、309 → 114 µs。疎な経路では、出力次数が一つ増えるごとに各項の重みを減算一回で更新する。測定コードには精度・反復回数・非定数項数・配置を渡せる（例：`./bench 4096 7 13 spread`）。

## Verify

Library Checker の [exp](https://judge.yosupo.jp/problem/exp_of_formal_power_series)、[log](https://judge.yosupo.jp/problem/log_of_formal_power_series)、[pow](https://judge.yosupo.jp/problem/pow_of_formal_power_series)、[sqrt](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) に対応する。平方根には符号の異なる正解がありうるため、例の出力と文字列を比べる代わりに公式 checker で検証できる。
