---
title: 回文木と回文分割 (Eertree)
documentation_of: ../../daily/string/Eertree.hpp
---

英小文字を末尾に1文字ずつ追加する列に対して、現在の最長回文接尾辞と、異なる非空回文の個数を求める。各接頭辞を非空の回文で分割するとき、偶数個・奇数個それぞれの最小個数と、ちょうど $k$ 個に分けられるかも求める。

```cpp
#include "daily/string/Eertree.hpp"

int main() {
    eez::daily::Eertree e(3);
    e.append('a');
    e.append('b');
    e.append('a');
    if (e.min_parts(3, 1) != 1 || e.factorable(3, 2)) return 1;
    return !e.factorable(3, 3);
}
```

## API

型名は `eez::daily::Eertree` です。対象は英小文字 `a`〜`z` で、
登録できない文字は `std::invalid_argument` を送出します。

- `Eertree(std::size_t expected=0)`: 空文字列で初期化します。
  文字数の見積もりを渡すと内部領域を予約します。
  見積もりは容量の予約だけで、予約を超える追加もできる。ただし、見積もりと追加後の長さは `INT_MAX - 2` 以下（超過は `std::length_error`）。
- `int append(char c)`: 末尾に c を加え、最長回文接尾辞の ID を返します。
- `int size() const` / `int distinct_count() const`:
  現在の文字数 / 空でない異なる回文部分文字列の個数です。
- `int longest_suffix() const`: 現在の最長回文接尾辞の ID。
  空文字列では `even_root` です。
- `int length(int id) const` / `int parent(int id) const` /
  `int suffix_link(int id) const`: ID に対応する長さ、両端を取り除いた親、
  真に短い最長回文接尾辞へのリンクです。長さ 1 の親は `odd_root` です。
- `std::optional<int> min_parts(int prefix, int parity) const`:
  長さ prefix の接頭辞を非空回文に分割するとき、
  偶数（0）または奇数（1）個に限定した最小個数です。
  不可能なら `std::nullopt` を返します。
- `bool factorable(int prefix, int k) const`: 指定の接頭辞を
  ちょうど $k$ 個の非空回文に分割できるかを返す。正しい接頭辞長に対して $k<0$ または $k>\mathrm{prefix}$ は偽。分割位置を復元する API ではない。

特殊ノードは長さ -1 の `odd_root = 0`、長さ 0 の `even_root = 1` です。
各根の親は自身で、リンクはどちらも奇数根です。
通常の ID は最初の出現順に 2 から割り当て、一度決まると変更しません。
空接頭辞は 0 個にだけ分割できます。不正な ID・接頭辞長・偶奇は
`std::out_of_range` を送出します。

同じ長さ差の接尾辞リンクを series link でまとめ、
各グループの分割遷移の最小値を再利用します。
系列リンクについては [Rubinchik・Shur の論文 §4.1](https://arxiv.org/abs/1506.04862) を参照してください。
長さ 3 以上の回文から両端を外すと、分割数を 2 増やせます。
長さ 1 と 2 だけになっても、長さ 2 の回文を二つ選んで割れば 2 増やせます。
そのため同じ偶奇の最小個数以上、接頭辞長以下の個数はすべて実現できます。

最終長 $N\ge2$ まで末尾追加する全体の時間は $O(N\log N)$（各追加の最悪上界ではない）、使用要素数は $O(N)$。予約の見積もりが大きければ確保容量にも反映される。構築済み接頭辞の照会は $O(1)$。
C++20 で動作し、SIMD は不要です。
