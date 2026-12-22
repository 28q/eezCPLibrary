---
title: 更新できる列の DFA 受理部分文字列
documentation_of: ../../fast/string/DynamicRegularSubstringIndex.hpp
---

## 問題

決定性有限オートマトン（DFA）と記号列が与えられる。
記号 1 個の置き換えを処理しながら、指定区間 $[l,r)$ に含まれる
空でない部分文字列のうち、DFA が受理するものを数える。
受理される最短・最長の区間も求める。

## API

`#include "fast/string/DynamicRegularSubstringIndex.hpp"`、名前空間は `eez::fast`。

- `DynamicRegularSubstringIndex(text, states, alphabet, initial, transitions, accepting, options)`：
  記号・状態は $0$ 始まり。記号 $c$ で状態 $q$ からの遷移先を
  `transitions[c * states + q]` に入れる。遷移なしは `-1`。
  `accepting` は受理状態の番号の列。空や重複も許す。
- `set(i,c)`：位置 $i$ の記号を $c$ に置き換える。`symbol(i)` は現在の記号。
- `query(l,r)`：`{count,shortest,longest}` を返す。最短・最長の区間はともに元の列の座標で、
  同じ長さなら左端が最も小さいもの。受理する非空区間がなければ両方とも `nullopt`。
- `all()`：列全体の答え。`size()` は列の長さ。
- `DynamicRegularSubstringOptions{block_size,max_tree_state_cells}`：
  既定はブロック長 24、木の状態セル上限 500 万。長さやメモリに応じて調整できる。

入力の表と記号列はコピーする。DFA の遷移・受理状態は構築後に変えない。
開始状態が受理状態でも、空文字列は数えない。答えは異なる文字列の種類数ではなく出現数。
位置・記号・遷移先・受理状態が範囲外なら `out_of_range`、DFA のサイズ・初期状態・表の長さや
ブロック長が不正なら `invalid_argument`。列長が 32 ビット符号なし整数に収まらないか、
木が予算を超えれば `length_error`。個数は `uint64_t` に正確に収まる。

~~~cpp
#include "fast/string/DynamicRegularSubstringIndex.hpp"
#include <cassert>

int main() {
    // 1 が奇数個の部分文字列を受理する DFA。
    const int bits[]{0,1,0};
    const int transition[]{0,1, 1,0}; // 0 では保持、1 では反転
    const int accepted[]{1};
    eez::fast::DynamicRegularSubstringIndex index(bits,2,2,0,transition,accepted);
    const auto a=index.query(0,3);
    assert(a.count==4 && a.shortest->first==1 && a.shortest->second==2);
    assert(a.longest->first==0 && a.longest->second==3);
    index.set(1,0);
    assert(index.all().count==0);
}
~~~

## 仕組み

各ブロックや木の区間で、状態ごとの全区間の遷移先、受理される非空接頭辞の個数・長さの両極値、
および開始状態から読んだ非空接尾辞の到達状態ごとの個数・長さの両極値を持つ。

左右にまたがる部分文字列は、左の非空接尾辞の後に右の非空接頭辞を読むもの。
左の接尾辞の到達状態ごとに右の受理接頭辞と組み合わせるので、積の和で個数が得られる。
最短・最長もそれぞれの長さの両極値を組み合わせる。内部の確定済みの答えと比較し、
同じ長さならより早い左端を残す。DFA の遷移先は各状態で高々 1 つなので、結合は状態数に比例する。

## 計算量

列長 $N$、DFA の状態数 $K$、アルファベット数 $\Sigma$、受理状態リストの長さ $A$、
ブロック長 $B$、ブロック数 $H=\lceil N/B\rceil$ とする。小さい入力でも対数項は少なくとも定数時間とする。

- 構築 $O(NK+K\Sigma+A)$。リストの重複も読み込むため $A$ を含む。
- 1 文字変更と任意区間照会は $O(K(B+\log H))$。短区間は実際に含まれる文字数に比例して走査する。
- `all()` は $O(1)$。領域は $O(N+K(\Sigma+H))$。

更新なしで列全体の結果を 1 回だけ求める場合や、各右端・各最終状態の出現数が必要な場合は、
[RegularSubstringProfile](https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html)
による静的走査が使える。

## 実測

`benchmarks/dynamic_regular_substrings.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。各ケースは 4 操作に 1 回が文字変更で、残りが照会。
比較先は照会ごとに状態別の接尾辞を左から計算し直す方法で、同じ個数と最短・最長を返す。

| 列長・状態数・操作数・条件 | 構築 | 更新と照会 | 合計 | 状態別の再走査 |
| --- | ---: | ---: | ---: | ---: |
| 90,000・8・4,200、広い区間 | 9.64 | 15.11 | 24.75 | 3,904 |
| 50,000・36・2,100、広い区間 | 29.68 | 28.49 | 58.16 | 5,382 |
| 90,000・3・14,000、長さ 0〜7 の区間 | 5.37 | 6.97 | 13.76 | 2.68 |
| 90,000・36・80、長さ 0〜7 の区間 | 51.56 | 0.33 | 51.83 | 0.05 |

短い区間ばかりなら再走査が速い。状態数が大きい場合は前処理と木の使用領域も増える。

検索例：動的 DFA、文字の更新、正規言語に属する部分文字列、regular substring count。
