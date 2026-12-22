---
title: 非負整数係数の疎な畳み込み
documentation_of: ../../fast/convolution/SparseNonnegativeConvolution.hpp
---

<!-- eez:problem-statement -->
## 問題

非負整数係数の多項式 $$A(x),B(x)$$ が、零でない項の「指数・係数」の組として与えられる。積 $$A(x)B(x)$$ の零でない項を、指数の昇順で求める。

指数が大きくても、入力の共通の刻みや、大きい桁で分かれた塊を詰めて処理できる場合がある。たとえば度数を係数にすると、二つの多重集合から一つずつ選んだときの和ごとの組数を得られる。

## 制約（適用条件）

- 指数・係数は非負の `uint64_t`。同じ指数は合算し、係数 0 は無視する。入力は未整列でもよい。
- 非空な二入力について、最大指数の和と全出力係数の総和 $$\left(\sum_i A_i\right)\left(\sum_j B_j\right)$$ はそれぞれ `UINT64_MAX` 以下。制約を満たさないと `std::overflow_error`。各係数が収まっていても総和が超える入力は対象外。
- 剰余を返す演算ではない。負の係数や任意の法での畳み込みには使わない。

## API

`eez::fast::sparse_nonnegative_convolution(a,b,options={})` に `SparseNonnegativeTerm{exponent,coefficient}` の列を渡す。C++20、GCC または Clang の 128 ビット整数を使う。AVX2 を有効にしてコンパイルできる場合は、折り畳みの NTT に SIMD 経路を使う。無効でも同じ正確な結果を返す。

| 結果 | 意味 |
|---|---|
| `status == exact` | `terms` は全項の正確な昇順列。空入力の積は空列 |
| `status == output_limit` | 出力の非零項数が `max_output` を超えると確認できた |
| `status == work_limit` | 指定された計算上限内では完了しなかった。出力が大きいとは限らない |

どちらの上限エラーも部分結果を返さない。実際に選んだ `method` と、折り畳み使用時の `folds`・`largest_transform` を診断に使える。

- `method` は既定で `automatic`。比較・検証用に `direct`、`dense`、`folded` を指定できる。
- `max_output`・`max_pair_products` はそれぞれ既定 100 万。片側 1 項の単純な平行移動は直接法の積演算上限を適用しない。
- `max_dense_span`・`max_transform` は既定 $$2^{21}$$、実装上限は $$2^{23}$$。`max_folds` の既定は 16。折り畳みは `seed` で再現できる。seed は成功までの時間・試行数に影響し、成功した結果の正しさには影響しない。

~~~cpp
#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::fast;
    const std::vector<SparseNonnegativeTerm> a{ {0,2},{10,1},{10,3} };
    const std::vector<SparseNonnegativeTerm> b{ {5,3},{7,4} };
    const auto r=sparse_nonnegative_convolution(a,b);
    assert(r.status==SparseNonnegativeStatus::exact);
    assert((r.terms==std::vector<SparseNonnegativeTerm>{ {5,6},{7,8},{15,12},{17,16} }));
}
~~~

## 計算量

統合後の入力項数を $$n_a,n_b$$、出力項数を $$T$$ とする。入力が未整列なら整列費用を加える。

| 経路 | 時間・追加領域 |
|---|---|
| 片側 1 項 | $$O(n_a+n_b)$$ |
| 直接 | 積が二つ以上なら $O(n_a n_b\log(n_a n_b))$ 時間・$$O(n_a n_b)$$ 領域。積の個数を制限する |
| 密 | 圧縮後の指数幅 $$D$$ で $$O(D\log D)$$ 時間・$$O(D)$$ 領域 |
| 折り畳み | 各回の変換長 $$L$$ につき $$O(L\log L+n_a+n_b+T)$$ 時間・$$O(L+n_a+n_b+T)$$ 領域。NTT の法の個数は定数。最後に出力を整列する |

係数に共通因子があれば先に除き、最後に戻す。密経路は、二入力に共通な指数の刻みを取り除く。さらに、共通の大きな桁で区切れ、下位桁の和が桁上がりしない場合は、下位桁の共通の刻みも取り除いて詰める。出力係数の上界が 998244353 未満なら単一 NTT、それ以外は既存の [Convolution64](https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html) のラップ演算を使う。総和の制約により、後者も整数として正確。

折り畳みでは指数を小さな素数で割った余りに集め、係数の総和・指数の一次および二次モーメントを計算する。非負係数では加重分散が零のときだけ、零でない項が一つの指数に集まる。バケットの整数平均が分かった後は、その平均からの加重二乗偏差を確認する。整数上界を覆うだけの異なる NTT の法で零と確認し、復元済みの項は次の回から差し引く。非零項をすべて回収するまで、正確な全結果としては返さない。

$$T$$ は $$n_a n_b$$ になることがあり、全項を出すだけで $$\Omega(T)$$ 時間が必要。圧縮できる入力では約 20 万項を短時間で処理できるが、広い指数域に散って折り畳みを要する場合には同じ保証はない。本実装は試行上限付きで、研究上の期待 $$O(T\log T)$$ を主張しない。

## 実測・検証

Xeon Platinum 8573C の 1 コア、GCC 14、`-O3 -march=native` の一例。整列・圧縮・復元を含む。

| 入力の形 | 非零出力 | 所要時間 |
|---|---:|---:|
| 連続した指数・係数 1 | 199,999 | 0.070〜0.097 秒（既存の 64 ビット剰余版は 0.191〜0.257 秒） |
| 大きく離れた二桁の格子 | 198,801 | 0.089 秒 |
| 一方が 1 項・他方が広い指数域 | 200,000 | 0.042 秒 |
| 広い指数域の独立した乱数揺らぎ、400 項 × 500 項 | 200,000 | 0.00093 秒（直接法） |
| 二桁では圧縮できない三桁の格子 | 197,823 | 2.25 秒（AVX2）、同じ入力でスカラー版は 6.38 秒 |
| 二桁の格子で折り畳みを強制 | 198,801 | 1.04 秒（AVX2）、同じ入力でスカラー版は 3.80 秒 |

三桁の格子の AVX2 計測プロセスの最大 RSS は約 35 MiB。折り畳みの結果を返すまで一般に 1 秒以内とは限らない。

専用の疎畳み込みの Library Checker 問題ではなく、独立な愚直解との比較を主検証とする。公開されている通常畳み込みの入力のうち、総和制約を満たす 19 ケースも、3 経路すべてで公式出力のハッシュと一致した。法での折り返しを要し、総和制約を超えるケースは対象外。

## 参考

- [Bringmann, Fischer, Nakos: Deterministic and Las Vegas Algorithms for Sparse Nonnegative Convolution](https://arxiv.org/abs/2107.07625) のモーメントによる 1 項の判定。
- [Jin, Xu: Shaving Logs via Large Sieve Inequality](https://arxiv.org/abs/2403.20326) は別の理論上のアルゴリズムで、word RAM における期待 $$O(T\log T)$$ を示す。
