---
title: バックスペース付き列の一点更新と非可換モノイドの区間積 (BackspaceSegTree)
documentation_of: ../../fast/data-structure/BackspaceSegTree.hpp
---

固定長の操作列で、各位置に値またはバックスペース `B` を置く。
区間ごとに空のスタックから始め、左から順に値を積み、`B` で末尾を一つ消す。
空のときの `B` は無視する。最後に残った要素の個数と、底から頂上への順序を保った積を求める。

例えば `abBBc` の全体を読むと `c` だけが残る。区間 `[1,4)` は `bBB` なので空になる。
積が単位元と等しくても、スタックが空とは限らない。空判定には `length` を使う。

## 使用例

一次関数を左から適用する。区間の積で、先に読む関数を $f$、次を $g$ とすると、結合結果は $g \circ f$。

```cpp
#include "fast/data-structure/BackspaceSegTree.hpp"
#include <cassert>

struct F {
    long long a, b;
    long long operator()(long long x) const { return a*x+b; }
};

int main() {
    auto compose=[](F f, F g) { return F{g.a*f.a, g.a*f.b+g.b}; };
    std::vector<std::optional<F>> a{F{2,1}, F{5,0}, std::nullopt, F{3,4}};
    eez::fast::BackspaceSegTree<F,decltype(compose)> t(a, F{1,0}, compose);
    assert(t.prod(0,4)(1)==13);  // 1 -> 3 -> 13
    t.set_backspace(3);
    assert(t.length(0,4)==0);    // 2 回続けて消す
    t.set(2, F{1,0});            // 恒等関数も 1 要素として積む
    assert(t.length(0,4)==2 && t.prod(0,4)(1)==15);
}
```

## API と計算量

C++20。型は `eez::fast::BackspaceSegTree<T, Combine>`。
`Combine` は `const` で呼び出せる結合的な演算とし、両側単位元を渡す。逆元や可換性は不要。
以下では要素のコピーと結合を定数時間とする。使用領域は $O(N)$。

| 操作 | 内容 | 時間 |
| --- | --- | --- |
| `BackspaceSegTree(input, id, combine)` | `std::span<const std::optional<T>>` を受け取り、`std::nullopt` を `B` とする | $O(N)$ |
| `size()` | 元の操作列の長さ | $O(1)$ |
| `set(i, x)` | 位置 $i$ を値 $x$ に変更 | 償却 $O(\log N)$ |
| `set_backspace(i)` | 位置 $i$ を `B` に変更 | 償却 $O(\log N)$ |
| `length(l, r)` | 半開区間 $[l,r)$ を読んで残る要素数 | 最悪 $O(\log N)$ |
| `prod(l, r)` | 残る要素の順序付き積。空なら `id` | 最悪 $O(\log N)$ |

添字は 0 始まり。$0\le i<N$、$0\le l\le r\le N$ を満たさなければ `std::out_of_range`。
実装上の長さの上限は $2^{29}$。長さや内部のノード番号が上限を超えると `std::length_error`。
文字列の連結など、結合やコピーが定数時間でない場合はその費用もかかる。

## 仕組み

値とそれを消す操作の位置の最近共通祖先に、その値を入力順に保存する。
最後まで残る値は仮想の親にまとめる。各値はちょうど一つの列に属する。

切れ目 $r$ をまたぐ対応は、仮想の親から位置 $r-1$ に至る経路上の各列の先頭部分をなす。
区間 $[l,r)$ の答えは、これらを上から連結した列の末尾 `length(l,r)` 個である。
経路を下からたどり、各部分を答えの左側に掛ける。先頭以外から取り始める列は高々一つ。

値同士の変更は対応を変えないため、その値が属する AVL 木の積だけを更新する。
値と `B` の切り替えは、一度何もしない操作に置き換えてから新しい操作を入れる。
各段階で経路上の各列に必要な削除と挿入はそれぞれ高々一つである。

次に寄与する子孫までの距離が $d$ なら、必要な先頭部分の長さは両者の開始深さの差になる。
距離 $d$ 以下の子孫による候補は $O(2^d)$ 個。階層 $h=1,2,4,\ldots$ では
距離 $h$ 以下の候補の周囲を AVL 木に直接持ち、残りを下の階層への参照にする。
$16^h$ 回の変更ごとにその階層までを再構築する。候補と既存要素の相対位置の変化は
一段階あたり高々 2 なので、再構築時に半径 $4\cdot16^h$ を確保すれば足りる。
再構築費用 $O(h2^h)$ を周期で割った和は定数となる。
各候補へのアクセスは $O(d)$ で、経路に沿った距離の和は $O(\log N)$。
最後に寄与する列と、途中から取り始める列にはそれぞれ $O(\log N)$ を使える。

## 参考

- [ABC434 G - Keyboard](https://atcoder.jp/contests/abc434/tasks/abc434_g)
- [kumjin3141 さんのオンライン解法、第 2〜5 節](https://atcoder.jp/contests/abc434/editorial/30423?lang=ja)（Not_Leonian さんの解法と tatyam さんのコメントに基づく）
