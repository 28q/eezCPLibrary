---
title: 障害物付き格子の水平・垂直直線移動の最小回数
documentation_of: ../../daily/geometry/RookGridShortestPaths.hpp
---

障害物付き格子と始点に対し、障害物を越えず同じ行または列を任意の正距離進む操作の最小回数と各移動の端点列を求める。

## API

- `eez::daily::RookGridShortestPaths(free,row,column)`：`free` は空でない長方形の `vector<vector<bool>>`、真が通行可。座標は0始まり。1回で同じ行・列を正の距離だけ進めるが、途中を含めてすべてのマスが通行可能でなければならない。
- `distance(r,c)`：最小移動回数を `int32_t` で返す。始点なら0、障害物または到達不能なら `-1`。
- `path(r,c)`：最短経路の端点を0始まりの `(行,列)` で返す。1回の移動で通過した中間マスは含めず、結果の長さは「移動回数+1」。始点への経路は始点だけ、障害物や到達不能なら空。

総マス数 $S$ は $2^{31}-1$ 以下。始点または照会点が範囲外なら `out_of_range`。空グリッド・列幅0・サイズ上限超過・不揃いな行幅・始点が障害物の場合は `invalid_argument`。
未発見のマスを行・列ごとに飛ばしながら BFS する。
構築時間 $O(S\log S)$、領域 $O(S)$、距離照会 $O(1)$、経路復元は出力長に比例する。

マスが $1$ 個以下なら構築は定数時間。

## 適用例

「迷路の飛車を障害物を越えずに動かし、ゴールまでの最小手数を求める」。

## 使用例

~~~cpp
#include "daily/geometry/RookGridShortestPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false, true}, {true, true, true}};
    const RookGridShortestPaths paths(a, 0, 0);
    assert(paths.distance(0, 2) == 3 && paths.path(0, 2).size() == 4);
    assert(paths.distance(0, 1) == -1 && paths.path(0, 1).empty());
}
~~~
