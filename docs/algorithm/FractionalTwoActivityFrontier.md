---
title: 時間枠を二活動に連続的に分け、目標成果の組が同時に実現できるか判定する
documentation_of: ../../daily/algorithm/FractionalTwoActivityFrontier.hpp
---

各枠を100%一方に使うとそれぞれ $C_i,E_i$ の成果があり、実数割合でどちらへも分割できる。複数の目標 $(C,E)$ を照会する。 全枠で両方の成果を指定以上にできるか、浮動小数の丸めなしで答える。

## API

`FractionalTwoActivityFrontier(slots)`、`feasible(c,e)`。枠の成果各100万以下、枠数100万以下。目標は非負64ビット。

~~~cpp
#include "daily/algorithm/FractionalTwoActivityFrontier.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{ {3,8},{6,10} }; FractionalTwoActivityFrontier f(s); assert(f.feasible(3,13) && !f.feasible(10,0));
}
~~~

## 正当性と計算量

まず全てを第2活動へ使う。第1活動の単位当たり第2活動の損失 $E_i/C_i$ が小さい枠から振り替えれば、所要の第1成果に対して残る第2成果が最大。整列済みの累積から最後に一部使う枠を二分探索し、ここだけ交差積で比較する。

構築時間 $O(N\log N)$・空間 $O(N)$、照会時間 $O(\log(N+2))$。
