# eez CP Library

C++ の競技プログラミングライブラリ。短くて普段使いしやすい実装は `daily/<category>/`、速度特化・専門機能の実装は `fast/<category>/` にあります。`daily/` は `fast/` に依存しません。

## [問題から探す](https://28q.github.io/eezCPLibrary/)

操作名や略称を入力すると、短い問題の要約と主な計算量を一覧で比較できます。
カードを開くと、与えられるもの・求めるもの・使える条件や API を読めます。
空白区切りは AND 検索です。本文や実装まで探すときは「全文」に切り替えてください。

列を目標列に変える問題では、[許された操作から選ぶ](https://28q.github.io/eezCPLibrary/sequence-operations/)と、最小手数を返すものと実行可能な手順だけを返すものを比較できます。

| 問題 | 選び方 |
| --- | --- |
| [予約の追加・取消し](https://28q.github.io/eezCPLibrary/?q=区間スケジューリング) | 全体の最大件数なら [オンライン](docs/data-structure/OnlineIntervalScheduling.md) または [オフライン](docs/data-structure/OfflineIntervalScheduling.md)。時間帯指定・復元なら DynamicIntervalScheduling。報酬付きで長さが短ければ BoundedJumpDAGDP、交差しなければ LaminarDAG。 |
| [辺を消してもつながるか](https://28q.github.io/eezCPLibrary/?q=辺削除+連結) | 独立な 2 辺故障は EdgeCutIndex。変更が残る場合、時刻が既知なら OfflineLifetimes、オンラインなら DynamicComponents。 |
| [区間の k 番目](https://28q.github.io/eezCPLibrary/?q=区間+k番目) | 挿入・削除がある列は DynamicWaveletMatrix。区間の値を数えるだけなら range_freq も使えます。 |
| [線形漸化式](https://28q.github.io/eezCPLibrary/?q=線形漸化式) | 1 項なら daily の linear_recurrence、同じ区間の連続項を初期値だけ変えて求めるなら RecurrenceWindow。 |

計算量は漸近表記です。空入力の定数コストを省きます。計算量の因子としての対数 $\log X$ は、$X$ が 0 または 1 なら 1 と読みます。
グラフでは特記がなければ N は頂点数、M は辺数です。期待・償却・合計の区別や前処理の条件は各解説に記載しています。

## カテゴリから探す

新しいコードでは下表のパスを使ってください。従来のパスからの `#include` も互換ヘッダで引き続き使えます。

| 用途 | 普段使い（`daily/`） | 速度特化・専門機能（`fast/`） |
| --- | --- | --- |
| グラフの共通テンプレート | [重み・向き・辺 ID・入力・CSR・誘導部分グラフ](docs/graph/Graph.md)・[探索・経路復元・連結性・全域森](docs/graph/GraphAlgorithms.md)・[負辺最短路・全点対最短路・フローへの接続](docs/graph/GraphAdapters.md) | — |
| トーナメント | [辺操作・指定サイズの路と閉路・最短路・強連結成分](docs/graph/Tournament.md)・[ハミルトン路・閉路](docs/graph/TournamentHamiltonian.md) | — |
| 998244353 の畳み込み | [`daily/convolution/ntt998.hpp`](daily/convolution/ntt998.hpp)・[逐次畳み込み](docs/convolution/RelaxedConvolution.md) | [`fast/convolution/ntt998.hpp`](fast/convolution/ntt998.hpp) |
| 約数畳み込み | [GCD・LCM 畳み込み](docs/convolution/DivisorConvolution.md) | — |
| 部分集合畳み込み | [部分集合畳み込み](docs/convolution/subset_convolution.md) | [集合べき級数と集合分割](docs/convolution/set_partitions.md) |
| 素数冪の乗法畳み込み | — | [素数冪の乗法畳み込みと転置](docs/convolution/residue_product.md) |
| 多次元巡回畳み込み | — | [直積巡回群の畳み込みと線形方程式](docs/convolution/torus.md) |
| 凸カーネル min-plus | [非等間隔座標の最小化・畳み込み](docs/convolution/ConvexKernelMin.md) | — |
| FPS・数え上げ | [級数と多項式の演算](docs/fps/FPS.md)・[部分和・Stirling 数・母関数](docs/fps/CountingSeries.md)・[逐次演算と畳み込み DP](docs/fps/OnlineSeries.md) | |
| FPS の応用 | [合成・逆関数・転置](docs/fps/SeriesComposition.md)・[多項式と有理母関数](docs/fps/PolynomialTools.md)・[微分方程式と三角関数](docs/fps/DifferentialSeries.md)・[多変数 FPS](docs/fps/MultivariateSeries.md)・[行列 FPS](docs/fps/MatrixSeries.md) | [多項式行列の積・逆行列・行列式](docs/fps/FastMatrixSeries.md) |
| 有理母関数 | [多クエリ・等間隔抽出](docs/fps/RationalQueries.md)・[重根を含む部分分数分解](docs/fps/PartialFractions.md) | |
| 母関数の方程式 | [自動微分・方向微分](docs/fps/SeriesJet.md)・[連立陰関数・連立 ODE](docs/fps/ImplicitSystem.md) | |
| 集合とラベル付き構造 | [集合べき級数・集合分割](docs/fps/SetSeries.md)・[グラフ・写像・順列・木](docs/fps/LabeledStructures.md) | |
| 区間和と積の微分 | [等差数列の累乗和・差分逆演算](docs/fps/GeometricMoments.md)・[除外積・偏微分](docs/fps/ProductTree.md) | |
| 任意法 FPS | [任意の 32 ビット固定法の畳み込み](docs/convolution/ArbitraryModConvolution.md)・[法 1000000007・合成数法](docs/fps/ModFPS.md) | |
| 有理母関数の応用 | [係数ごとの積と累積和](docs/fps/RationalHadamard.md)・[2 変数の巨大な行番号](docs/fps/BivariateRational.md) | |
| 逐次入力 | [除算・対数・冪・平方根・正弦と余弦](docs/fps/OnlineFunctions.md) | |
| 多項式の変換 | [多点評価・転置・Cauchy 行列](docs/fps/PointPlan.md)・[一次分数変換](docs/fps/HomogeneousTransform.md) | |
| 数列変換・分布 | [Stirling・下降階乗・Lah 変換](docs/fps/RiordanArray.md)・[転倒数分布・q 二項係数・Young 盤](docs/fps/QPolynomial.md) | |
| 経路と周期の DP | [連分数・三項漸化式](docs/fps/ContinuedFraction.md)・[初到達・初帰還の母関数](docs/fps/TridiagonalWalk.md)・[巡回畳み込み・剰余別の個数](docs/fps/CyclicSeries.md) | |
| 多項式の値を使う DP | [多項式行列の連続積・漸化式の第 n 項](docs/fps/PolynomialMatrixProduct.md)・[サンプルからの区間和・前進差分](docs/fps/PolynomialSamples.md) | |
| FPS 逆元・線形漸化式 | [`daily/fps/fps998.hpp`](daily/fps/fps998.hpp)・[多点評価と補間](docs/fps/PolynomialPointTree.md)・[Hermite 多点評価・補間](docs/fps/HermitePointTree.md)・[等比点列の多項式評価・補間](docs/fps/GeometricPolynomial.md) | [`fast/fps/fps998.hpp`](fast/fps/fps998.hpp)・[`fast/fps/BostanMori.hpp`](fast/fps/BostanMori.hpp)・[形式的冪級数の合成・転置・逆級数](docs/fps/composition_plan.md)・[箱型打ち切り多変数級数](docs/fps/box_series.md)・[線形漸化式の連続項と転置](docs/fps/recurrence_window.md)・[素体上の多項式分解と既約性](docs/fps/prime_polynomial.md)・[多項式の拡張 gcd と有理復元](docs/fps/poly_euclid.md)・[Euler 作用素の疎な係数方程式](docs/fps/euler_equation.md)・[指数多項式の和と差分逆演算](docs/fps/geometric_sum.md)・[有限 Euler 積と選択数の感度](docs/fps/euler_product.md) |
| バッファ付き入出力 | [`daily/io/fastio.hpp`](daily/io/fastio.hpp) | [型・機能が豊富な `fastio_safe.hpp`](fast/io/fastio_safe.hpp)・[最大速度向けの `fastio_unsafe.hpp`](fast/io/fastio_unsafe.hpp) |
| ビット集合 | [動的 bitset・シフト・共通要素数](docs/data-structure/DynamicBitset.md)・[挿入削除つき rank・select](docs/data-structure/DynamicBitVector.md) | — |
| データ構造 | [`daily/data-structure/UnionFind.hpp`](daily/data-structure/UnionFind.hpp)・[動的区間スケジューリング](docs/data-structure/DynamicIntervalScheduling.md)・[動的最大重み反鎖](docs/data-structure/DynamicAntichain.md)・[区間対応位置の一括結合](docs/data-structure/range_parallel_union.md)・[Union-Find の連結履歴](docs/data-structure/UnionHistory.md)・[座標事前登録型の疎な2次元 Fenwick 木](docs/data-structure/RegisteredFenwick2D.md)・[非可換ポテンシャル付きロールバック Union-Find](docs/data-structure/RollbackPotentialDSU.md)・[順序付き集約の完全永続 deque](docs/data-structure/PersistentFoldDeque.md)・[分離重み付きの静的長方形総和](docs/data-structure/SeparableRectangleSum.md)・[区間作用・履歴間コピー・順序付き集約](docs/data-structure/PersistentRangeFold.md)・[ロールバック付き Li Chao 木](docs/data-structure/RollbackLiChao.md)・[動的列の区間集約・作用・反転](docs/data-structure/DynamicSequenceFold.md)・[全要素 XOR と順位検索の完全永続トライ](docs/data-structure/PersistentXorTrie.md)・[静的な区間の最小・最大位置](docs/data-structure/RangeExtremumIndex.md)・[静的区間の順序付き集約](docs/data-structure/BlockedStaticFold.md) | [`fast/data-structure/DynamicWaveletMatrix.hpp`](fast/data-structure/DynamicWaveletMatrix.hpp)・[完全オンライン二次元矩形集約](docs/data-structure/online_rectangle.md)・[長方形一括更新つき点集合](docs/data-structure/lazy_rectangle.md)・[区間の安定ソートと順序付き集約](docs/data-structure/range_stable_sort.md)・[一次式の区間加算と傾き付き最小値](docs/data-structure/range_linear_min.md)・[区間制限・加算と累積移動量](docs/data-structure/travel_beats.md)・[静的区間の重み付き転倒和](docs/data-structure/inversion_table.md)・[圧縮・繰り返し可能な永続列](docs/data-structure/power_rope.md)・[点代入と順序付き区間積](docs/data-structure/bit_segment_tree.md)・[バックスペース付き列の一点更新と区間積](docs/data-structure/BackspaceSegTree.md)・[AVX2 区間最小と閾値探索](docs/data-structure/int32_min_tree.md)・[高分岐・符号なし点加算と区間和](docs/data-structure/WidePrefixSum.md) |
| 線形代数 | [符号付き最大小行列式](docs/math/maximal_minors.md)（[`daily/math/maximal_minors.hpp`](daily/math/maximal_minors.hpp)）・[ロールバック付き連立一次方程式](docs/math/rollback_affine_system.md)・[順位検索・ロールバック付き XOR 基底](docs/linear-algebra/XorBasis.md)・[長方形行列のパーマネント](docs/linear-algebra/RectangularPermanent.md)・[64ビット nimber の体演算](docs/math/Nimber64.md)・[交代形式とパフィアン](docs/linear-algebra/AlternatingForm.md)・[ヘッセンベルグ相似変換と特性多項式](docs/linear-algebra/Hessenberg.md)・[XOR アフィン空間の共通部分](docs/linear-algebra/AffineXorIntersection.md) | [ランク 1 更新付き行列](docs/linear-algebra/rank_one_matrix.md)・[ハフニアンと全2頂点削除](docs/linear-algebra/hafnian_minors.md)・[任意法の連立一次合同式](docs/linear-algebra/congruence_system.md)・[小行列式・余因子の索引](docs/linear-algebra/minor_index.md)・[行列ベクトル積からの証明付き行列式](docs/linear-algebra/black_box_determinant.md)・[ビット詰め二元連立方程式](docs/linear-algebra/binary_system.md)・[行列の巡回ブロック分解と累乗](docs/linear-algebra/cyclic_blocks.md) |
| グラフ | [全ての根に対する有向全域木の重み和](docs/graph/arborescence_weights.md)（[`daily/graph/arborescence_weights.hpp`](daily/graph/arborescence_weights.hpp)）・[単一辺の削除・重み変更後の最短距離](docs/graph/ReplacementPaths.md)・[パス・サイクルの個数別最適マッチング](docs/graph/CardinalityPathMatching.md)・[最近傍の異なるラベル](docs/graph/NearestSourceLabels.md)・[区間から区間への有向辺](docs/graph/RangeEdgeGraph.md)・[二部補グラフの最大マッチング](docs/graph/complement_bipartite_matching.md)・[逐次辺追加の強連結成分](docs/graph/incremental_scc_events.md)・[支配木](docs/graph/DominatorTree.md)・[二部最大マッチングの辺分類](docs/graph/BipartiteMatchingAnalysis.md)・[短い歩道を順に列挙](docs/graph/KShortestWalk.md)・[絶対中心と最小直径全域木](docs/graph/AbsoluteGraphCenter.md)・[辺追加に対応する橋・二辺連結成分](docs/graph/IncrementalBridgeForest.md)・[最小全域森の単一辺感度](docs/graph/SpanningForestSensitivity.md)・[最小カットの束と頂点制約](docs/graph/MinimumCutLattice.md)・[二重連結成分と1頂点削除](docs/graph/BlockCutForest.md)・[カクタス上の単純路積和](docs/graph/CactusPathFold.md)・[カクタス上の凸費用フロー](docs/graph/CactusConvexFlow.md)・[最小オイラー路分解](docs/graph/EulerTrailCover.md)・[関数グラフの集約と到達周期](docs/graph/FunctionalGraphFold.md)・[二部多重グラフの最小辺彩色](docs/graph/BipartiteEdgeColoring.md)・[根と端点集合を選べる有向シュタイナー木](docs/graph/SteinerIndex.md)・[双極向き付けと st 番号付け](docs/graph/BipolarOrientation.md)・[有向グラフの一頂点削除後の強連結性](docs/graph/DirectedVertexFailureSCC.md)・[頂点制約付き最大独立集合](docs/graph/IndependentSetIndex.md) | [負辺の端点被覆が小さい単一始点最短路](docs/graph/negative_edge_sssp.md)・[幅制限付き木分解と消去順](docs/graph/width_order.md)・[区間生存辺の最小全域森](docs/graph/interval_msf.md)・[星状追加辺を動的に変更する全域最小カット](docs/graph/dynamic_star_cut.md)・[動的連結性と成分一括作用](docs/graph/dynamic_components.md)・[最適性証明付き有向最小全域木](docs/graph/certified_arborescence.md)・[ハイパーグラフ Potts 分配関数](docs/graph/hypergraph_potts.md)・[二辺故障索引と三辺連結成分](docs/graph/edge_cut_index.md)・[重み付き一般グラフマッチングと最適性証明](docs/graph/weighted_blossom.md)・[制約付き有向オイラー路の補完数](docs/graph/euler_completion.md)・[弦グラフの認識・彩色・重み付き独立集合](docs/graph/chordal.md)・[三角形・四角形の重み和と感度](docs/graph/short_cycles.md)・[一般マッチングの1頂点変更と Gallai–Edmonds 分解](docs/graph/gallai_edmonds.md)・[全クリークの重み・感度・順位アクセス](docs/graph/clique_circuit.md)・[重み付き根付き森の制約付き総和](docs/graph/forest_partition.md) |
| アルゴリズム | [Rollback Mo](docs/algorithm/RollbackMo.md)・[有効期間付きイベントのオフライン実行](docs/algorithm/OfflineLifetimes.md)・[SMAWK の行最適化](docs/algorithm/Smawk.md) | — |
| ベクトル移動の最小コスト | — | [負の成分を含む多次元の最短路・解法の自動選択](docs/optimization/vector_shortest_path.md) |
| 最適化 | [重み付き Slope Trick](docs/optimization/WeightedSlopeTrick.md)・[符号付き 0/1 ナップサック](docs/optimization/SubsetParetoIndex.md) | [有界 2 変数整数線形計画](docs/optimization/BoundedILP2.md)・[個数別の重み付きマトロイド交差](docs/optimization/weighted_matroid_intersection.md)・[パラメトリック最大閉包](docs/optimization/parametric_closure.md)・[割当問題の単一辺感度分析](docs/optimization/assignment_sensitivity.md)・[離散凸費用最小流](docs/optimization/convex_cost_flow.md)・[整数計画の順位と累積目的値](docs/optimization/lattice_index2.md)・[重さ上限付き有界ナップサック](docs/optimization/proximity_knapsack.md)・[硬制約とペナルティ付き差分制約最適化](docs/optimization/difference_program.md)・[直並列の先行制約付き順序最適化](docs/optimization/series_parallel_order.md) |
| 体拡大・有限体 | [統一 API と使用例](docs/math/FieldExtension.md)・[平方根・k 乗根・有理数の根号・正規基底・体の埋め込み](daily/math/FieldExtension.hpp) | |
| 数論 | [加法半群](docs/math/additive_semigroup.md)（[`daily/math/additive_semigroup.hpp`](daily/math/additive_semigroup.hpp)）・[床関数の格子経路集約](docs/math/FloorWordFold.md)・[Dirichlet 畳み込みから総和を復元](docs/math/SummatoryDeconvolution.md)・[分子・分母の上限つき有理数近似](docs/math/BoundedRationalNeighbors.md)・[64ビット素数判定・素因数分解](docs/math/Factor64.md)・[合成数法を含む平方根](docs/math/ModularSquareRoots.md)・[冪剰余の出現指数・周期](docs/math/ModularPowerOrbit.md)・[冪塔の剰余・上限評価](docs/math/PowerTower.md)・[ガウス整数の互除法](docs/math/GaussianEuclid.md)・[二平方和の個数と列挙](docs/math/SumTwoSquares.md)・[商列での素数の重み付き累積和](docs/math/PrimeFloorTable.md)・[Farey 列の順位・選択](docs/math/FareyIndex.md)・[一次剰余列の順位・最小値](docs/math/AffineResidueIndex.md)・[合成数法での二項係数](docs/math/CompositeBinomial.md)・[一次床関数のモーメント](docs/math/AffineFloorMoments.md)・[二次無理数の床関数モーメント](docs/math/QuadraticSurdFloorMoments.md)・[乗法的関数の商列累積和](docs/math/MultiplicativeFloorTable.md)・[素数法の k 乗根集合](docs/math/PrimeKthRootCosets.md)・[実多項式の根の分離](docs/math/RealRootIsolation.md)・[Pell 方程式の単数と軌道](docs/math/PellOrbits.md) | [`fast/math/modint998.hpp`](fast/math/modint998.hpp)・[商集合上の Dirichlet 積と除算](docs/math/quotient_algebra.md) |
| 代数 | — | [置換群の所属判定と辞書順索引](docs/math/permutation_group.md) |
| 文字列 | [部分文字列の窓内出現検索](docs/string/substring_occurrences.md)・[動的重み付き Aho–Corasick](docs/string/weighted_aho_corasick.md)・[回文木と回文分割](docs/string/Eertree.md)・[接尾辞配列と最長共通接頭辞](docs/string/SuffixIndex.md)・[最大周期区間（runs）](docs/string/Runs.md)・[部分列の短い最小周期](docs/string/PeriodicSubstringQueries.md) | [接頭辞×部分区間LCSと末尾ロールバック](docs/string/prefix_lcs.md)・[両端更新できる回文木](docs/string/palindrome_deque.md)・[末尾追加できる部分文字列索引](docs/string/online_substrings.md)・[オートマトン付き部分列の辞書順索引](docs/string/word_subsequences.md) |
| DP 最適化 | [階段型 Monge 下側包絡](docs/dp/staircase_monge_envelope.md) | [最大ジャンプ幅付き動的 DAG DP](docs/dp/bounded_jump_dag_dp.md) / [ラミナー区間の動的 DAG 最短・最長路](docs/dp/laminar_dag.md) / [ハブ更新付き DAG 経路重み和](docs/dp/hub_dag.md) / [部分置換の Monge 積](docs/dp/subunit_monge_product.md) / [静的な区間 LIS / LNDS](docs/dp/range_lis.md) / [消去幅付き動的 DAG](docs/dp/width_dag.md) / [離散因子の消去と一因子差し替え](docs/dp/factor_cavity.md) / [変更伝播型の動的 DAG DP](docs/dp/incremental_dag.md) / [区間束辺の DAG 経路集約](docs/dp/interval_bundle_dag.md) / [単調帯の格子 DP と疎な点作用](docs/dp/band_transfer.md) / [カット幅付き動的 DAG](docs/dp/cutwidth_dag.md) / [分割木で定まる低ランク動的 DAG](docs/dp/hierarchical_dag.md) |
| 木 | [指定辺を切った木の成分集約](docs/tree/cut_forest_fold.md)・[木の距離区間の添字化](docs/tree/TreeContourIndex.md)・[木上の重み付き距離畳み込み](docs/tree/TreeDistanceConvolution.md)・[順序付きパスと根変更の Heavy–Light 分解](docs/tree/HeavyLightDecomposition.md)・[順序付き全方位木 DP](docs/tree/RerootMessages.md) | [動的な森の因子 DP](docs/tree/factor_forest.md)・[複数順列の共通区間索引](docs/tree/common_interval_index.md)・[森の部分木一括作用と集約](docs/tree/tour_forest.md)・[動的な森の位置付きパス作用](docs/tree/path_action_forest.md)・[値更新付き全方位木 DP](docs/tree/dynamic_reroot.md)・[色付き森の同型・自己同型と対応写像](docs/tree/forest_types.md)・[線形時間の頂点分解](docs/tree/LinearVertexDecomposition.md)・[頂点の有効化と最寄り有効頂点の検索](docs/tree/IncrementalNearestTreeVertex.md) |
| 論理 | [仮定付き 2-SAT の一括判定](docs/logic/twosat_assumptions.md) | — |
| 幾何 | [凸包・点包含・支持面](docs/geometry/ConvexPolygonIndex.md)・[マンハッタン距離の最小全域木](docs/geometry/ManhattanMST.md)・[整数点の最小包含円](docs/geometry/MinimumEnclosingCircle.md)・[凸多角形の全最遠点](docs/geometry/ConvexFarthest.md)・[2変数の連続線形計画](docs/geometry/BoundedLinearProgram2.md)・[平面・周期境界の最近点対](docs/geometry/ClosestPair2D.md) | [`fast/geometry/lattice.hpp`](fast/geometry/lattice.hpp)・[未登録点の動的凸包・面積・接線](docs/geometry/DynamicConvexHull.md)・[償却 O(log N) 更新の動的凸包](docs/geometry/AmortizedDynamicHull.md)・[完全オンライン動的凸包・対数時間の接線探索](docs/geometry/IndexedDynamicHull.md)・[整数区間の直線包絡線](docs/geometry/IntegerLineEnvelope.md)・[期限付き動的凸包の対数時間更新と問い合わせ](docs/geometry/ScheduledDynamicHull.md)・[登録点の動的凸包と凸層分解](docs/geometry/active_hull.md)・[長方形の被覆深さ別面積と周長](docs/geometry/rectangle_coverage.md)・[登録多角形の内側・境界・外側の重み和](docs/geometry/polygon_weights.md)・[ドロネー三角形分割とユークリッド最小全域木](docs/geometry/delaunay2.md)・[多平方根の一次制約による格子点集約](docs/geometry/radical_grid.md)・[平方根付き制約の任意分類と格子点集約](docs/geometry/radical_classifier.md) |

## 普段使い

C++20。AVX2 や特別なコンパイルフラグは不要です。NTT と入出力は各1枚で完結し、FPS の積には普段使いの NTT を使います。速度特化版を内部で呼び出すことはありません。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/io/fastio.hpp"

int main() {
    eez::daily::fastio io;
    int n, m;
    if (!io.read(n, m)) return 0;
    std::vector<int> a(n), b(m);
    for (auto& x : a) if (!io.read(x)) return 0;
    for (auto& x : b) if (!io.read(x)) return 0;
    const auto c = eez::daily::ntt998::convolution_mod(a, b);
    for (std::size_t i = 0; i < c.size(); ++i) {
        if (i) io.write(' ');
        io.write(c[i]);
    }
    io.write('\n');
}
```

- **畳み込み:** 整数 vector なら `convolution_mod(a, b)`、専用の `mint` 列なら `convolution(a, b)` / `square(a)`。結果長は最大 \(2^{23}\)。空入力なら空を返します。
- **FPS:** `eez::daily::fps998::inv(f, n)` は逆数の先頭 `n` 項（最大 \(2^{22}\)）。`linear_recurrence(a, c, k)` は初期値 `a` と係数 `c` から 0-index の第 `k` 項を返します。`c[0]` が直前の項に掛かる係数です。
- **入出力:** `read(x, y)` は64ビット以下の整数型（`bool` や `char` を除く）と `std::string` の空白区切り入力に対応します。EOF・不正な値・範囲外では `false`。 `print(x, y)` は空白区切り＋改行。バッチ実行向けです。対話問題には使わないでください。
- 単純な提出ならこの版から。より広い型の入出力が必要なら [`fast/io/fastio_safe.hpp`](fast/io/fastio_safe.hpp) もあります。

## 速度特化

ヘッダの配置を変えていますが、名前空間・型・APIは従来どおりです。SIMD版は対応する x86 CPU とリポジトリの [verify 用フラグ](.verify-helper/config.toml) を使ってください。巨大な畳み込み、アライン済みバッファの再利用、入出力をまとめた処理には [従来の NTT API](docs/convolution/ntt998.md) を使います。普段使いの `mint` と従来の Montgomery 型は別型です。意図して併用する場合は `val()` を通して値を変換してください。

## 幾何

- [格子点の数え上げ](docs/geometry/lattice.md)：有限ボックス内で、半平面・二次曲線・有理式の論理条件を満たす整数点の個数と座標和を厳密に計算する。C++20、AVX2不要の独立ヘッダです。

## ローカルテスト

```sh
g++ -std=c++20 -O2 tests/daily.cpp -o /tmp/eez-daily && /tmp/eez-daily
```
