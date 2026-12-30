---
title: 両端追加・削除付き最長回文部分文字列（回文木）
documentation_of: ../../fast/string/PalindromeDeque.hpp
---

編集中の列の両端から文字を追加・削除し、現在の回文を集計する。例えば両端を動かす窓で、異なる回文の個数や端から始まる回文の個数を逐次管理できる。

## API

`eez::fast::PalindromeDeque<Sigma>`（既定 `Sigma=26`、コンパイル時に 1〜256）を空で構築する。文字は `[0,Sigma)` の整数に変換して渡す。

- `push_front(c)`, `push_back(c)`: 文字を追加。不正な文字は `std::out_of_range`、長さがすでに `INT_MAX-2` なら `std::length_error`。
- `pop_front()`, `pop_back()`: 文字を削除。空なら `std::out_of_range`。
- `size()`, `distinct()`: 長さ、異なる非空回文の個数。
- `prefix()`, `suffix()`, `longest()`: それぞれ最長の回文接頭辞、回文接尾辞、任意の回文部分文字列の長さ。
- `prefix_count()`, `suffix_count()`: 非空回文接頭辞・接尾辞の個数。
- `occurrences()`: 非空回文の出現総数。同じ文字列も異なる区間なら数える。型は `long long`、長さ上限から最大でも `n(n+1)/2 < 2^61`。

空の統計はすべて 0。中間位置の編集、文字列復元、各回文の個別頻度は扱わない。

```cpp
#include "fast/string/PalindromeDeque.hpp"
#include <cassert>
int main() {
    eez::fast::PalindromeDeque<2> s;
    s.push_back(1);
    s.push_front(0);
    s.push_back(0); // aba
    assert(s.distinct() == 3 && s.occurrences() == 4);
    assert(s.prefix_count() == 2 && s.longest() == 3);
    s.pop_front(); // ba
    assert(s.prefix() == 1 && s.suffix() == 1);
}
```

## 仕組みと計算量

Qisheng Wang, Ming Yang, Xinrui Zhu, [Double-Ended Palindromic Trees in Linear Time](https://arxiv.org/abs/2210.02292v3) §5.2 の surface 記録法を使う。surface は、同じ端点を共有するより長い回文に接頭辞・接尾辞として含まれない回文の**出現区間**。各位置に左・右端としての surface を高々一つずつ記録する。

追加後の最長の端回文を $$x$$、最長の真回文境界（suffix link）を $$p$$ とする。新しくできる他の端回文は $$x$$ に含まれるため surface ではない。反対側の端で隠れ得る既存の surface は $$p$$ の出現だけである。それより短い境界は既に $$p$$ に含まれている。追加では $$x$$ の両端を登録し、もう一方の重なる記録を必要な場合だけ消す。削除では $$p$$ が非空で、残る区間のその始点・終点（追加に使った向き）に代わりの surface がなければ $$p$$ を両端に復元する。競合記録がある場合は消えた端の記録だけを除去し、空の境界は復元しない。

文字ごとの direct link は「延長に必要な文字を直前に持つ最長の真回文接尾辞」を記録し、候補がなければ長さ −1 の仮想根を指す。suffix link 先の表をコピーし、その先自身に対応する一文字だけ上書きする。これで延長候補を定数回の参照で得られる。

片方向を固定すると、各端点で最長回文を一度数え、その suffix link の祖先がその端点の全回文になる。各頂点の出現数から直下の suffix link 子の出現数を引いた値が `heads`（最長として数えられた出現数）である。この差分は左右どちらで端点を数えても同じ。したがって `heads` と生存する link 子の個数がともに 0 になった頂点だけを削除する。各編集で総出現数は最長端回文の link 深さ分だけ増減し、異なる非空回文の増減は高々一つ。最長回文が消える場合も内部の長さ $$L-2$$ の回文は残るので、長さ表の後退は高々 2。

新規頂点の文字表コピーがあるため追加 $$O(\Sigma)$$、削除・参照 $$O(1)$$（deque の端操作・ランダムアクセスを定数とみなす）。削除済み頂点の枠は再利用するが、頂点表と長さ表は縮めない。過去の最大長を $$H$$ として記憶量 $$O((H+1)\Sigma)$$。

## 実測・verify

Linux / GCC 14.2 / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。ランダムな 1.5 万回編集で 8 統計を毎回検証した。初期長 128・2 文字では 1.72 ms（中心展開で再集計 105 ms）、初期長 256・26 文字では 1.14 ms（106 ms）。一方、長さを 1〜4 に保つ 20 万編集では固定長作業領域の中心展開 11.5 ms、この実装 40.6 ms。

同一文字・長さ 20 万・26 文字設定では、構築 47.1 ms・反対側からの取り出しと追加 20 万組 45.4 ms、ピーク RSS 約 52 MiB。256 文字設定では、2 種類の交互列でも長さ 10 万で約 203 MiB。大きなアルファベットを指定すると実際に使う文字が少なくても表が大きくなる。時間とメモリは測定環境・入力による。

[Library Checker: Palindromes in Deque](https://judge.yosupo.jp/problem/palindromes_in_deque) の公式 24 ケースをローカルで確認（異なる回文数・最長回文接頭辞と接尾辞）。他の統計は独立の全区間照合で検証する。
