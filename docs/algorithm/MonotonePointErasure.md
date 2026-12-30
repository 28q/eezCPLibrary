---
title: 両隣の値の間にある要素の削除による列変換
documentation_of: ../../daily/algorithm/MonotonePointErasure.hpp
---

両隣の値で挟まれた内部の点だけを取り除き、元の順序を保ちながら目標列にする。 消す元添字の合法な順番。

## API

`eez::daily::monotone_point_erasure(p,q)`

等号を認める。先頭と末尾は消せず、谷や山を直接は消せない。不能なら `std::nullopt`。

**計算量：** $O(N+M)$ 時間、出力を含め $O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotonePointErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,2,0},q{1,3,0};
    auto a=monotone_point_erasure(p,q);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

操作前後で隣接差の絶対値の総和（全変動）は変化しない。よって端点を残す部分列 Q であることに加えて、対応する各区間で P が単調であることが必要。Q の貪欲な埋め込みで十分である：もし一つでも可能な埋め込みがあれば P,Q の全変動が等しく、どの埋め込みでも三角不等式に余分がなく各隙間が単調になる。単調な区間の中間点は左から消してよい。
