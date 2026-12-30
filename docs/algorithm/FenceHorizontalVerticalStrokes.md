---
title: 区間加算1と一点の目標値代入による最小変換回数
documentation_of: ../../daily/algorithm/FenceHorizontalVerticalStrokes.hpp
---

高さ列 $P,Q$ に対し、区間一段の積み増しか、単独一列を目標高まで仕上げる操作で一致させる最小手数を求める。

## API

`eez::daily::fence_horizontal_vertical_strokes(p,q)`

横は任意の区間で各要素に +1 し、目標を越えてはいけない。縦は一点を一手で目標高にする。batches は (kind,left,right,times)。長さ違い・既に目標を越えた位置があるときは `std::nullopt`。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。単調列でも再帰しない。

## 使用例

~~~cpp
#include "daily/algorithm/FenceHorizontalVerticalStrokes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0}, q{2,2,1,2};
    auto a=fence_horizontal_vertical_strokes(p,q);
    assert(a && a->moves==3);
}
~~~

## 成立する理由

不足高を $h_i=Q_i-P_i$ とする。各列に使う横の回数を $x_i$ と固定すると、各高さ $k$ について $x_i\ge k$ の連続区間を一回ずつ塗ればよい。この横回数は最小である：左端と各境界の正の増分だけ新しい区間を始める必要がある。$x_i<h_i$ の列だけ最後に縦で仕上げる。

区間で全列を縦にする解は、区間長と同じ手数で済む。それ以外では横だけで仕上がる列が少なくとも一本ある。したがって区間の最小不足高 $m$ 以下の各段には横が少なくとも一本存在する。その段を区間全体に広げても、横の本数も縦が必要な列数も増えない。よってまず $m$ 段を通し、左右の残りを独立に解いてよい。この二択を最小 Cartesian 木で下から計算し、選んだ手を根から復元する。

元問題：[Codeforces 448C: Painting Fence](https://codeforces.com/problemset/problem/448/C)。初期高はすべて 0。公式の 3 例をローカルテストに含む。
