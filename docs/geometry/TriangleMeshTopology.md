---
title: 三角形メッシュの辺・面隣接と境界輪郭
documentation_of: ../../daily/geometry/TriangleMeshTopology.hpp
---

頂点番号で指定した三角形面の列に対して、辺の接続面、各面の隣接面、境界の向き付き頂点列を求める。

## API

- `triangle_mesh_topology(vertices, faces)`：`faces[f]` は $[0,V)$ の頂点番号を巡回順に並べた配列。面番号も0始まり。座標は使わない。
- `edges` は無向辺とその接続面。`first < second` で、列は端点の辞書順。境界なら `face1 == TriangleMeshTopology::none`。
- `face_neighbors[f][k]` は辺 `faces[f][k] -> faces[f][(k+1)%3]` の相手側の面。境界では `none`。
- `boundary_loops` は面の向きに従った境界周回。末尾に始点を繰り返さない。

同じ面・同じ面内の重複頂点・不正な番号・共有辺の向きの矛盾・非多様体の辺や頂点では `std::invalid_argument`。
たとえば2個の面が頂点1個だけを共有していて、共有頂点のまわりで面がつながらない場合も非多様体として扱う。
非連結成分や未使用頂点は許す。座標上の重なりや自己交差は検査しない。
頂点数 $V$、面数 $F$ に対し時間 $O(V+F\log F)$、領域 $O(V+F)$。

面数 $1$ 以下では時間・領域とも $O(V)$（頂点もなければ定数）。

## 適用例

「与えられた三角形分割の双対グラフと、外周や穴を構成する頂点列を取り出す」。
