---
title: 左右の最近傍とヒストグラムの最大長方形
documentation_of: ../../daily/algorithm/MonotoneNeighbors.hpp
---

数列に対して、各位置より小さい要素のうち左または右の最近傍を求める。
また、幅 $1$ の柱を並べたヒストグラムに対して、内接する最大面積の長方形を求める。

## API

名前空間は `eez::daily`。

- `nearest_better(a, side, order=NeighborOrder::strict, better={})`：既定は各位置より真に小さい最も近い位置。`NeighborSide::left` / `right` で方向を選ぶ。`size_t` の添字を入力と同じ順で返す。存在しなければ $N$。`or_equal` でも位置自身は候補にしない。
- `NeighborOrder::or_equal` は同値も候補に含める（`better` がどちら向きにも偽となる値を同値とする）。大きい側を探すときは `std::greater<>{}`。比較は狭義弱順序とします。
- `largest_histogram_rectangle(h)`：幅 $1$ の非負整数の柱について、長方形の半開区間 `[left,right)`、高さ `height`、面積 `area` を返す。最適解が複数なら一つ。空の入力を含め、最大面積が $0$ なら区間・高さ・面積はすべて $0$。
- 列は `size()` と $0$ 始まり添字で読み出せること。高さは 64 ビット以下の整数、出力の高さと面積は `uint64_t`。負なら `std::invalid_argument`、最大面積が `uint64_t` の上限を超えると `std::overflow_error`。

~~~cpp
#include "daily/algorithm/MonotoneNeighbors.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> h{2,1,5,6,2,3};
    auto r=largest_histogram_rectangle(h);
    assert(r.left==2 && r.right==4 && r.height==5 && r.area==10);
    auto p=nearest_better(h,NeighborSide::left);
    assert(p[1]==h.size() && p[3]==2);
}
~~~

## 計算量

単調スタックでは各添字を一度ずつ積み、最大一度だけ捨てる。長方形では高さが下がる位置で候補の右端を確定する。各関数の時間・空間はいずれも $O(N)$。

## 検証

長さ 0〜8 の 3 値列を全列挙。左右・大小・同値の全組合せを直接探索と、最大長方形を全区間列挙と照合した。空、負の高さ、64 ビット面積の境界も確認した。
