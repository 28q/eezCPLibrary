---
title: 学校別の成績から、指定チーム人数ごとの有効得点を一括で求める
documentation_of: ../../daily/algorithm/SchoolTeamSizeScoreProfile.hpp
---

同じ学校の学生を強い順に $k$ 人ずつチームにする。学校ごとの最後の不足チームは参加できない。 全 $k=1,\ldots,N$ に対する参加学生の得点総和を返す。

## API

`school_team_size_score_profile(students)`。各人は(学校ID,非負32ビット得点)。返り値の添字 $k-1$ が人数 $k$。100万件以下。

~~~cpp
#include "daily/algorithm/SchoolTeamSizeScoreProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,std::uint32_t>>a{ {3,4},{4,9},{3,2} };auto z=school_team_size_score_profile(a);assert(z[0]==15&&z[1]==6&&z[2]==0);
}
~~~

## 正当性と計算量

各学校を降順にし、完全チームの人数 $m-(m\bmod k)$ までの累積和を加える。一校で検討する人数は $1$ からその学校の学生数までで、全校を合わせると $N$ 通りだけである。

時間 $O(N\log N)$、空間 $O(N)$。
