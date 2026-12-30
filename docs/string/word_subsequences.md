---
title: DFA が受理する異なる部分列の個数と辞書順順位
documentation_of: ../../fast/string/WordSubsequences.hpp
---

固定した整数列の各接尾区間で、決定性オートマトンが受理する**異なる非空の部分列の値列**を索引化する。位置の選び方の個数ではない。辞書順は整数の昇順で、狭義の接頭辞はそれを延ばした列より前。

## API

`eez::fast::WordSubsequences<S>(text, final, next, limit=16000000, ops={})`。 `text` は `std::vector<int>`。 `final` は状態ごとの `std::optional<T>`（`nullopt` は不受理、零重みでも値があれば受理）。純粋な `next(state,symbol)` は `Step{to,weight}`（遷移なしは −1、その他は状態 ID）。 `ops` の const な `zero,one,add,mul` が半環をなし、値型は `zero()` から決まる。積の可換性は不要。遷移順で重みを掛け、最後に終端重みを右から掛ける。

- `all(pos,q)`：`text[pos..]`、開始状態 `q` の受理部分列の `Profile{count,total}`。
- `prefix(pos,q,pattern)`：指定接頭辞を持つ同じ集計。非空なら接頭辞そのものも受理時は含む。空接頭辞は `all` と同じ。
- `less(pos,q,pattern)`：パターンより辞書順で真に小さい受理列数。
- `kth(pos,q,k)`：0 始まりの辞書順第 `k` 列を、入力での**貪欲最早**の位置列として返す。不在は `std::nullopt`。

件数の型は `__uint128_t`、$2^{64}$ で飽和。重み和には飽和しない。状態数は正が必要。遷移先・位置・状態の範囲違反は `std::out_of_range`。予算不足は `std::length_error`。予算は $(n+1)Q$ 個のルート枠と、番兵 1 個を含む実際の木節点数を**別々に**制限し、上限は `INT_MAX` で丸める。節点数あたりの実メモリは重み型にも依存する。

```cpp
#include "fast/string/WordSubsequences.hpp"
#include <cassert>
struct Semiring {
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return a+b; }
    int mul(int a,int b) const { return a*b; }
};
int main() {
    using W=eez::fast::WordSubsequences<Semiring>;
    W w({1,2,1}, {1}, [](int,int) { return W::Step{0,1}; });
    assert(w.all(0,0).count==6);
    assert((w.kth(0,0,0)==std::vector<int>{0}));
}
```

## 原理と計算量

先頭記号ごとに、その最早出現を選ぶ。後の同記号を選んで作れる継続は最早位置からも作れ、状態遷移・重みは同じなので、埋め込みの重複を数えずに済む。位置を逆順に処理し、各状態で今回現れた記号の枝だけを永続セグメント木で置き換える。枝は遷移後の全継続を持ち、遷移後が受理状態なら空継続も足す。辞書順では短い受理接頭辞を先に数え、その後は木で記号の順に移動する。飽和は非負な件数の加算・順位比較にのみ使い、重みとは独立。

アルファベットサイズ $σ$、実ノード数 $G$ とすると、構築は $O(n\log(n+1)+(n+σ)Q+G)$、空間は $O(n+σ+(n+1)Q+G)$。 `all` は $O(1)$、`prefix`、`less`、`kth` は読む記号数・返す位置数に対し $O((1+\log(σ+1)))$ 倍の時間（早期終了あり）。

## 検証・計測

独立 1,100 例で辞書順・最早埋め込み・終端重み・飽和を照合。Library Checker の Number of Subsequences の公式 16 ケースは、全列を受理する 1 状態で非空部分列のスカラー件数だけをローカルで検証した。オンライン提出は行っていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。疎な 2,500 記号・4 状態、5,000 要素・15,000 問い合わせは構築 1.03 ms＋処理 12.42 ms、全記号を毎回見る方法は 52.31 ms＋606 ms。10 万要素・4,000 記号・3 状態は構築 22.6 ms、5,000 問い合わせ 3.75 ms、メモリ約 9.3 MiB（独立照合は末尾の標本）。一方、10 万要素で総数を一度だけ求めるなら、専用の最終出現漸化式 0.57 ms 対、索引構築 31.1 ms。
