---
title: 長方形のドミノ敷き詰めを最短の 2×2 回転で一致させる
documentation_of: ../../daily/algorithm/DominoTilingFlips.hpp
---

穴のない $H\times W$ 長方形を $1\times2$ ドミノで敷き詰めた二つの盤面 $P,Q$ が与えられる。一手で、$2\times2$ に並ぶ横向きの二枚を縦向きの二枚に替えるか、その逆を行う。$P$ を $Q$ にする最小手数を求め、必要なら最短手順を先頭から出力する。

~~~text
LR      UU
LR  →   DD    1 手。2×2 の左上を指定する。
~~~

**入力。** 一行を一つの `std::string` とする。横一枚は左から `LR`、縦一枚は上から `U,D`。すべてのマスの相手が正しく対応していなければならない。正しい同形の長方形どうしは常に変換できる。穴・障害物・円筒状の盤面を扱う API ではない。

## API

名前空間は `eez::daily`。入力型 `DominoTilingView` は `std::span<const std::string>` で、`std::vector<std::string>` などをそのまま渡せる。

| 呼び出し | 結果 |
|---|---|
| `is_domino_tiling(p)` | 長方形で、全文字が有効かつ正しくペアになっていれば真 |
| `domino_tiling_flip_distance(p,q)` | 最小手数を `std::optional<std::uint64_t>` で返す。手順は生成しない |
| `for_each_domino_tiling_flip(p,q,emit[,limit])` | 最短手順を最大 `limit` 手まで順に `emit(DominoTilingFlip{row,col})` に渡し、`{minimum,emitted}` を `optional` で返す |

- 座標は回す $2\times2$ の**左上マス**、0 始まり。`minimum` は打ち切っても全体の最小手数、`emitted` は実際に渡した手数。上限の既定値は全手順。盤面は変更しない。次の手だけ見たければ `limit=1` を渡す。
- 不正な文字、ペアの欠け、行長の不一致、二盤面の形の違いでは、距離と手順は `std::nullopt`、コールバックは 0 回。行なしの盤面は $0\times0$、空文字列 $H$ 行は $H\times0$ として区別する。同形の空盤面どうしは 0 手。
- 各辺は符号付き 32 bit の上限まで。寸法の上限超過や手順用配列を添字で表せない場合は `std::length_error`、手数が `uint64_t` に収まらない場合は `std::overflow_error`。これらは手順の出力前に検出する。

~~~cpp
#include "daily/algorithm/DominoTilingFlips.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> p{"LRLR","LRLR"}, q{"UUUU","DDDD"};
    assert(domino_tiling_flip_distance(p,q) == 2);
    std::vector<DominoTilingFlip> first;
    auto r = for_each_domino_tiling_flip(p,q,[&](auto f){ first.push_back(f); },1);
    assert(r && r->minimum == 2 && r->emitted == 1);
    assert(first.front().row == 0 && (first.front().col == 0 || first.front().col == 2));
}
~~~

## 最小手数と構成

マスを市松模様に塗り、黒マスの周を時計回りに進む向きに格子辺を向ける。左上の高さを 0 とし、辺の向きに進むとき、その辺をドミノがまたげば $-3$、またがなければ $+1$。逆向きでは符号を反転する。各マスの周ではまたぐ辺がちょうど一本なので合計は 0。穴のない長方形では高さ $h$ が経路によらず定まり、境界上ではどの敷き詰めも同じ高さになる。

一回の回転で変化するのは $2\times2$ の中心の格子点一つだけで、その変化量は $\pm4$。よってすべての格子点 $v$ を用いた次式が最小手数の下界になる。

$$
D(P,Q)=\frac{1}{4}\sum_v \lvert h_P(v)-h_Q(v)\rvert .
$$

**この下界は常に達成できる。** 現在の高さが目標より高い点を一つ選ぶ。高さの差は 4 の倍数で、隣接点間の高さの差は大きくても 3。現在の高さがさらに高い隣接点へ進むと、そこでも現在は目標より高い。有限回で局所最大に着き、境界上ではない。この点では二枚が平行に並び、回転で高さを 4 下げられる（四辺の増分の $+1,-3$ が入れ替わる）。現在が目標より低い点からは、対称に局所最小で 4 上げられる。どちらの手も $D$ をちょうど 1 減らし、$D=0$ なら各辺をまたぐかどうかが全て等しく、敷き詰めも一致する。

距離は左端から各行を走査して足し合わせ、格子全体の高さを保存しない。手順を出すときだけ現在・目標の高さと回転候補を保存する。回転後に候補が変わり得るのは中心とその四近傍だけ。古くなった候補を取り出したときは飛ばし、同一候補は重複登録しない。

## 計算量・検証

$H,W>0$ とし、実際に出力する手数を $K$ とする。妥当性判定と距離は $O(HW)$ 時間・追加 $O(1)$ 空間。手順は $O(HW+K)$ 時間・追加 $O(HW)$ 空間（コールバック自体の処理を除く）。距離 0 または上限 0 では手順用配列も不要。幅 0 では行長確認に $O(H)$ 時間。

独立の小規模検証では $2\times3$ に入る 15,625 個の文字列盤面を独立の完全敷き詰めリストと突き合わせた上で、敷き詰めを列挙し、実際に二枚を回せる場合だけ辺を張ったグラフで全点対 BFS を行う。$4\times5,5\times4$ など計 24,370 組の最短距離と手順の合法性を照合。同心リングの大盤面では $4096\times4096$ で最短 11,453,245,440 手を、手順を展開せず照合する。

高さによる距離公式の出典：[Saldanha・Tomei, *An Overview of Domino and Lozenge Tilings*, Theorem 11](https://revistas.usp.br/resenhasimeusp/en/article/download/74805/78373/100913#page=12)。
