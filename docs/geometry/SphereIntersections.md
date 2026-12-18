---
title: 球面と直線・平面・別の球面の交差
documentation_of: ../../daily/geometry/SphereIntersections.hpp
---

3次元の球面と直線・平面・別の球面に対して、共通部分の種類と幾何情報を求める。

## API

名前空間は `eez::daily::geo3d`。球面は `Sphere{center,radius}`。

- `intersect_sphere_line(s,line,eps)`：交差なし、1点、2点。座標は `points` に入り、2点は直線の方向順。
- `intersect_sphere_plane(s,plane,eps)`：交差なし、1点、円。点や円の中心は `center`、円なら `normal,radius` も返す。
- `intersect_spheres(a,b,eps)`：交差なし、1点、円、同じ正半径の球面。円の法線は `a` から `b` への単位方向。同じ位置の半径0同士は1点。
- `kind` の列挙値は `none, point, two_points, circle, coincident`。

各操作は時間・領域 $O(1)$。座標・半径・長さ許容値は有限。半径と許容値は非負、方向と法線は非零。
`eps` は長さ単位で既定0。特にほぼ接する場合は近似判定で、接点の代表は誤差を含む。

## 適用例

「球状の物体を平面で切った断面円や、2球面が交わる円の半径を求める」。
