(function () {
  "use strict";

  function setupTheme() {
    const root = document.documentElement;
    const themeButton = document.getElementById("theme-toggle");
    const themeColor = document.querySelector('meta[name="theme-color"]');

    function applyTheme(theme) {
      root.dataset.theme = theme;

      if (themeColor) {
        themeColor.content = theme === "dark" ? "#10120f" : "#f2f1eb";
      }

      if (themeButton) {
        themeButton.textContent = theme === "dark" ? "☀" : "◐";
        themeButton.setAttribute(
          "aria-label",
          theme === "dark"
            ? "ライトテーマに切り替える"
            : "ダークテーマに切り替える"
        );
        themeButton.title =
          theme === "dark"
            ? "ライトテーマに切り替える"
            : "ダークテーマに切り替える";
      }
    }

    function currentTheme() {
      if (root.dataset.theme === "dark" || root.dataset.theme === "light") {
        return root.dataset.theme;
      }

      return window.matchMedia("(prefers-color-scheme: dark)").matches
        ? "dark"
        : "light";
    }

    applyTheme(currentTheme());

    if (themeButton) {
      themeButton.addEventListener("click", function () {
        const nextTheme = currentTheme() === "dark" ? "light" : "dark";
        applyTheme(nextTheme);

        try {
          localStorage.setItem("eezcp-library-theme", nextTheme);
        } catch (_) {
          // localStorageが使えなくてもテーマ切替自体は続行する
        }
      });
    }
  }

  function setupVerifyStatus() {
    const link = document.getElementById("verify-status-link");
    const dot = document.getElementById("verify-status-dot");

    if (!link || !dot || !link.dataset.apiUrl) {
      return;
    }

    function showStatus(status, label) {
      dot.dataset.status = status;
      link.setAttribute(
        "aria-label",
        `Verify CI：${label}。ワークフローの実行状況を開く`
      );
      link.title = `Verify CI：${label}`;
    }

    fetch(link.dataset.apiUrl, {
      headers: { Accept: "application/vnd.github+json" }
    })
      .then(function (response) {
        if (!response.ok) {
          throw new Error(`GitHub API returned ${response.status}`);
        }
        return response.json();
      })
      .then(function (data) {
        const run = data.workflow_runs && data.workflow_runs[0];

        if (!run) {
          showStatus("unknown", "実行履歴なし");
          return;
        }

        if (run.status !== "completed") {
          showStatus("running", "実行中");
          return;
        }

        if (run.conclusion === "success") {
          showStatus("success", "成功");
          return;
        }

        if (["failure", "timed_out", "startup_failure", "action_required"].includes(run.conclusion)) {
          showStatus("failure", "失敗");
          return;
        }

        showStatus("unknown", run.conclusion === "cancelled" ? "キャンセル" : "状態不明");
      })
      .catch(function () {
        showStatus("unknown", "状態を取得できませんでした");
      });
  }

  function normalize(value) {
    return String(value ?? "").normalize("NFKC").toLowerCase().replace(/\s+/gu, " ").trim();
  }

  // Match e.g. Li Chao, li_chao and LiChao; leave code punctuation intact in full search.
  function compact(value) {
    return normalize(value).replace(/[\s_‐‑–—-]+/gu, "")
      .replace(/[ァ-ヶ]/gu, c => String.fromCharCode(c.charCodeAt(0) - 0x60));
  }

  // Match either an isolated catalog stem or a full topic-card header path.
  const headerNames = names => new RegExp("(?:^|/)(?:" + names.join("|").toLowerCase() + ")(?:\\.hpp\\b|$)");
  const sequenceTransformHeaders = headerNames([
    "SwapRearrangement", "LeafRoutedEdgeSwaps", "FixedStrideSwapPlan", "StarSwapPlan", "TwoRoundSwapPlan", "ParallelSwapRounds",
    "ValueGapSwapIndex", "OneIntervalRearrangement", "PancakePrefixRearrangement", "AdjacentTripleRotation",
    "MoveToEndTransform", "SingleElementRelocation", "SingleSequenceSplice", "SingleStableSortIntervals",
    "StablePartitionRounds", "SingleRailwayStack", "UnitRangeAdditionTransform", "FixedMaskIntervalXor",
    "NeighborUnitTransfer", "IntervalExtremumOverwrite"
  ]);
  const tokenTransformHeaders = headerNames([
    "DirectionalTokenSlide", "BinaryPrefixReverseComplement", "GlobalSymbolReplacementPlan"
  ]);

  // Topic chips describe the problem domain, independent of daily/fast and of the
  // implementation directory. Children are scoped to their parent, never queries.
  const topics = [
    ["sequence", "列", "data-structure algorithm dp", [
      ["range", "区間クエリ", /segmenttree|fenwick|sparsetable|range|prefixsum|swag|区間集約/],
      ["rank", "順位・k 番目", /rangekth|kth|quantile|wavelet|orderstatistic|順位|順序統計|番目/],
      ["subsequence", "部分列・転倒数", /subsequence|inversion|lcs|lis\.|部分列|転倒数/],
      ["update", "区間更新", /lazy|dual|imos|beats|区間更新|区間加算/],
      ["transform", "列の変換・並べ替え", sequenceTransformHeaders]
    ]],
    ["graph", "グラフ", "graph logic", [
      ["shortest", "最短路", /shortest|dijkstra|breadthfirst|bellmanford|floyd|最短路|最短経路/],
      ["connectivity", "連結・辺削除", /connectivity|dynamiccomponents|unionfind|offlinelifetimes|stronglyconnected|連結性|辺削除/],
      ["flow", "フロー・カット", /flow|cut|流量|最大流|最小カット/],
      ["matching", "マッチング", /matching|assignment|マッチング/],
      ["dag", "DAG・強連結成分", /dag|stronglyconnected|topological|強連結成分|とぽろじかる/]
    ], /\/offlinelifetimes\.hpp$|\/[^/]*unionfind\.hpp$/],
    ["tree", "木", "tree", [
      ["path", "パス・LCA", /lca|heavylight|jump|path|共通祖先|ぱす/],
      ["subtree", "部分木・全方位", /subtree|reroot|eulertour|部分木|全方位/],
      ["distance", "距離・直径", /distance|diameter|centroid|距離|直径|重心/],
      ["dynamic-tree", "動的木", /linkcut|dynamic|tourforest|pathaction|動的木/]
    ]],
    ["string", "文字列", "string", [
      ["match", "パターン照合", /match|kmp|corasick|zalgorithm|照合|ぱたーん/],
      ["palindrome", "回文", /palindrome|manacher|eertree|回文/],
      ["substring", "部分文字列・接尾辞", /substring|suffix|部分文字列|接尾辞/],
      ["edit", "編集距離・LCS", /edit|lcs|編集距離|最長共通部分列/],
      ["transform", "文字列の変換・交換", /adjacentswap|directionaltokenslide|binaryprefixreversecomplement|globalsymbolreplacementplan|文字列の変換/]
    ]],
    ["math", "数・多項式", "math fps convolution linear-algebra", [
      ["integer", "整数・合同式", /prime|gcd|congruence|factor|modular|素数|整数|合同式/],
      ["polynomial", "多項式・畳み込み", /polynomial|fps|convolution|ntt|多項式|畳み込み/],
      ["recurrence", "線形漸化式", /recurrence|bostan|berlekamp|kitamasa|線形漸化式/],
      ["matrix", "行列・連立方程式", /matrix|determinant|linear-algebra|linearalgebra|行列|連立/]
    ], /recurrence|bostan|berlekamp|kitamasa/],
    ["geometry", "幾何", "geometry", [
      ["lattice", "格子点", /lattice|radicalgrid|floor(sum|moments)|格子点/],
      ["convex", "凸包・多角形", /convex|polygon|hull|凸包|多角形/],
      ["rectangle", "長方形・領域", /rectangle|region|box|長方形|矩形/],
      ["distance2d", "距離・最近点", /closest|distance|nearest|距離|最近点/]
    ], /\/latticeindex2\.hpp$/],
    ["optimization", "DP・最適化", "dp optimization", [
      ["scheduling", "区間スケジューリング", /interval[^/ ]*schedul|区間すけじゅーりんぐ/],
      ["knapsack", "ナップサック・分割", /knapsack|partition|なっぷさっく|分割/],
      ["monge", "Monge・凸最適化", /monge|smawk|convex|lichao|凸|単調最適化/],
      ["assignment", "割当・整数計画", /assignment|ilp|linearprogram|割当|整数計画/]
    ], /interval[^/ ]*schedul/]
  ].map(([id, label, dirs, children, extra]) => ({id, label, dirs: dirs.split(" "), children, extra}));

  // Exact aliases expand only whole query terms, not acronym substrings
  // hidden inside unrelated CamelCase names (LCA in "tropical", MST in
  // "maximumStrict", etc.). Prefer the conventional reusable implementation.
  const aliasFamilies = [
    ["segment tree|seg tree|segtree|セグ木|せぐき|セグメント木|セグメントツリー", /segmenttree/, "segmenttree"],
    ["lazy segment tree|lazy segtree|遅延セグ木|遅延セグメント木|らじーせぐき", /lazysegmenttree/, "lazysegmenttree"],
    ["fenwick tree|fenwick|bit|フェニック木|二分索引木|binary indexed tree", /fenwick|binaryindexedtree|wideprefixsum/, "fenwicktree"],
    ["union find|dsu|素集合データ構造|素集合|ユニオンファインド|disjoint set union", /unionfind|disjointsetunion|dsu$/, "unionfind"],
    ["scc|強連結成分|強連結成分分解|strongly connected components", /stronglyconnectedcomponents|scc$/, "stronglyconnectedcomponents"],
    ["lca|最小共通祖先|最近共通祖先|最低共通祖先|lowest common ancestor", /^(?:offlinelca|lca|lowestcommonancestor|heavylightdecomposition)$/, "offlinelca"],
    ["hld|hl分解|重軽分解|heavy light decomposition|heavy light", /heavylightdecomposition/, "heavylightdecomposition"],
    ["回文|palindrome", /manacher|eertree|palindrome/, "manacher"],
    ["線形漸化式|linear recurrence", /linearrecurrence|bostanmori|berlekampmassey|recurrencewindow/, "linearrecurrence"],
    ["格子点|lattice points", /latticepolygon|latticeindex|surdlattice|^lattice$/, "latticepolygon"],
    ["k番目|第k位|kth|k-th|区間第k小|区間k番目|range kth|range kth smallest", /rangekth|wavelet|quantile|orderstatistic/, "waveletmatrix"],
    ["最短路|最短経路|shortest path", /^(?:shortestpath|bellmanford|floydwarshall|negativeedgesssp|johnsonshortestpaths)$/, "shortestpath"],
    ["ダイクストラ|dijkstra|ダイクストラ法", /^(?:shortestpath|graphalgorithms|canonicalshortestroutes)$/, "shortestpath"],
    ["bfs|幅優先探索|breadth first search|0-1 bfs|01bfs", /^(?:shortestpath|graphalgorithms)$/, "shortestpath"],
    ["dfs|深さ優先探索|depth first search", /^graphalgorithms$/, "graphalgorithms"],
    ["連結成分|connected components", /^(?:graphalgorithms|unionfind)$/, "graphalgorithms"],
    ["ワーシャルフロイド|ワーシャル・フロイド|フロイドワーシャル|floyd warshall|warshall floyd|apsp|全点対最短路|all pairs shortest path", /^(?:floydwarshall|johnsonshortestpaths|incrementalshortestpaths)$/, "floydwarshall"],
    ["mst|最小全域木|minimum spanning tree|クラスカル法|クラスカル|kruskal", /^(?:kruskalforest|manhattanmst|kbestspanningtrees|minimumspanningforestcount|spanningforestsensitivity|offlinedynamicspanningforest)$/, "kruskalforest"],
    ["トポロジカルソート|トポロジカル順序|topological sort", /topological(?:sort|order)/, "topologicalsort"],
    ["二部グラフ|二部性|bipartite|bipartite graph|bipartite coloring", /^(?:bipartitecoloring|offlinedynamicbipartite)$/, "bipartitecoloring"],
    ["二部マッチング|二部最大マッチング|bipartite matching|hopcroft karp", /bipartitematching/, "bipartitematching"],
    ["最大流|max flow|maximum flow|最大フロー|dinic", /^(?:maxflow|boundedflow)$/, "maxflow"],
    ["最小費用流|min cost flow|minimum cost flow|最小費用フロー", /^(?:mincostflow|convexcostflow|cactusconvexflow)$/, "mincostflow"],
    ["橋|関節点|lowlink|ローリンク|articulation point|bridge", /^(?:lowlink|blockcutforest|incrementalbridgeforest)$/, "lowlink"],
    ["rmq|range minimum query|range min query|sparse table|スパーステーブル|静的区間最小値|区間最小値|区間の最小値", /^(?:rangeextremumindex|rectanglesparsetable)$/, "rangeextremumindex"],
    ["累積和|prefix sum|static range sum|静的区間和|range sum|区間和|区間の和", /^(?:prefixsum|fenwicktree|wideprefixsum)$/, "prefixsum"],
    ["転倒数|inversion count|inversion number", /inversioncount/, "inversioncount"],
    ["2次元セグ木|二次元セグ木|2次元セグメント木|2d segment tree", /^densesegmenttree2d$/, "densesegmenttree2d"],
    ["2次元bit|二次元bit|2d bit|2d fenwick tree|2次元fenwick木", /^(?:fenwicktree2d|registeredfenwick2d)$/, "fenwicktree2d"],
    ["ウェーブレット行列|ウェーブレットマトリクス|wavelet matrix|wm", /waveletmatrix|waveletrangesum/, "waveletmatrix"],
    ["動的ウェーブレット行列|動的ウェーブレットマトリクス|動的 wavelet matrix|dynamic wavelet matrix|dynamic wm|動的wm", /^(?:dynamicwaveletmatrix|hotpivotwaveletmatrix)$/, "dynamicwaveletmatrix"],
    ["接尾辞配列|サフィックス配列|suffix array|sa", /^(?:suffixindex|suffixtree)$/, "suffixindex"],
    ["kmp|knuth morris pratt|接頭辞関数|prefix function", /^(?:prefixfunction|kmp)$/, "prefixfunction"],
    ["z algorithm|z配列|zアルゴリズム|z array", /^zalgorithm$/, "zalgorithm"],
    ["lis|longest increasing subsequence|最長増加部分列", /longestincreasingsubsequence|longestincreasingparticipation/, "longestincreasingsubsequence"],
    ["lcs|longest common subsequence|最長共通部分列", /longestcommonsubsequence|distinctlcsindex|prefixlcs/, "longestcommonsubsequence"],
    ["edit distance|minimum edit distance|levenshtein|編集距離|レーベンシュタイン距離", /editdistance/, "editdistance"],
    ["ntt|number theoretic transform|数論変換|数論的変換", /^ntt998$/, "ntt998"],
    ["fft|fast fourier transform|高速フーリエ変換|高速フーリエ", /^(?:fouriertransform|ntt998)$/, "fouriertransform"],
    ["fps|formal power series|形式的冪級数|形式的べき級数", /^(?:fps|modfps|formalpowerseries|sparseformalpowerseries)$/, "formalpowerseries"],
    ["fps合成|fps composition|多項式合成|polynomial composition|冪級数合成|関数合成", /seriescomposition|multivariateseries/, "seriescomposition"],
    ["berlekamp massey|berlekamp-massey|ベルレカンプマッセイ|バーレカンプマッセイ", /^berlekampmassey$/, "berlekampmassey"],
    ["bm", /^(?:berlekampmassey|bostanmori)$/, "berlekampmassey"],
    ["bostan mori|ボスタン森|ボスタンモリ|ボスタン・モリ", /^(?:bostanmori|rationalqueries)$/, "bostanmori"],
    ["凸包|convex hull", /^(?:convexhull|dynamicconvexhull|convexpolygonindex|activehull)$/, "convexhull"],
    ["cht|convex hull trick|凸包トリック", /^(?:monotoneconvexhulltrick|integerlineenvelope|onlinedeletablelineminimum|persistentlichao|rollbacklichao)$/, "monotoneconvexhulltrick"],
    ["line container|削除可能cht|動的直線最小化|deletable cht", /^(?:onlinedeletablelineminimum|integerlineenvelope)$/, "onlinedeletablelineminimum"],
    ["crt|chinese remainder theorem|chinese remainder|中国剰余定理", /^chineseremainder$/, "chineseremainder"],
    ["素因数分解|prime factorization", /^(?:factor64|primesieve|segmentedmultiplicativevalues)$/, "factor64"],
    ["pollard rho|ポラードロー|pollard's rho", /^factor64$/, "factor64"],
    ["mod inverse|modular inverse|剰余逆元|mod逆元", /^(?:extendedgcd|modint|batchinverse)$/, "extendedgcd"],
    ["多項式除算|poly div|polynomial division", /^(?:fps|polyeuclid)$/, "fps"],
    ["二項係数|binomial coefficient|nck|ncr", /^(?:primecombinatorics|compositebinomial)$/, "primecombinatorics"],
    ["ナップサック|knapsack", /knapsack/, "knapsack"],
    ["部分和問題|subset sum|部分和", /^(?:bitsetsubsetsum|rollbacksubsetsum|dynamicsubsetsummex)$/, "bitsetsubsetsum"],
    ["xor basis|xor基底|線形基底|linear basis", /xorbasis/, "xorbasis"],
    ["ガウス消去|ガウスの消去法|gaussian elimination|行基本変形", /^(?:fieldlinearsystem|binarysystem|fractionfreesolveplan)$/, "fieldlinearsystem"],
    ["単体法|simplex|simplex method|線形計画|linear programming", /^(?:simplexlinearprogram|boundedlinearprogram2)$/, "simplexlinearprogram"],
    ["整数計画|ilp|integer programming|整数線形計画", /^(?:boundedilp2|vectorshortestpath|latticeindex2)$/, "boundedilp2"],
    ["線分交差|segment intersection", /^(?:integergeometry|segmentintersectionsweep|orthogonalcrossings)$/, "integergeometry"],
    ["点と直線の距離|point line distance|distance point line", /^planarprojection$/, "planarprojection"]
  ].map(([words, pattern, preferred]) => ({keys: words.split("|").map(compact), pattern, preferred}));

  const problemQueries = [
    [/^(?:木の)?(?:パス|経路)上(?:の)?(?:第)?k番目(?:の頂点)?(?:を求める)?$/u,
      /heavylightdecomposition|offlinetreepathpositions/, "heavylightdecomposition"],
    [/^(?:辺(?:を)?削除(?:した後の|後の|後|の|と)?連結(?:性|判定)?|動的連結性)$/u,
      /edgefailureconnectivity|dynamiccomponents|offlinelifetimes/],
    [/^(?:区間(?:への)?加算|区間更新)(?:と|および)?(?:区間)?最小(?:値)?$/u,
      /lazysegmenttree|segmenttreebeats/, "lazysegmenttree"],
    [/^(?:一|1)?点(?:への)?(?:代入|更新)(?:と|および)?(?:区間)?最小(?:値)?$/u,
      /^(?:segmenttree|int32mintree|bitsegmenttree)$/, "segmenttree"],
    [/^(?:(?:区間(?:の)?和|区間和)(?:と|および)?(?:一|1)?点(?:への)?(?:加算|更新|代入)|(?:一|1)?点(?:への)?(?:加算|更新|代入)(?:と|および)?区間(?:の)?和|point(?:add|set|update)rangesum)$/u,
      /^(?:fenwicktree|segmenttree|wideprefixsum)$/, "fenwicktree"],
    [/^(?:区間(?:への)?(?:加算|更新)(?:と|および)?区間(?:の)?和|rangeaddrangesum|rangeaddsum)$/u,
      /^(?:fenwicktree|lazysegmenttree|progressionfenwick)$/, "fenwicktree"],
    [/^(?:区間(?:の)?(?:アフィン|affine)(?:変換|作用|更新)?(?:と|および)?区間(?:の)?和|rangeaffinerangesum)$/u,
      /^(?:lazysegmenttree|sparseaffinerangesum|dynamicsequencefold|persistentrangefold)$/, "lazysegmenttree"],
    [/^隣接(?:する要素の?|する要素を|要素の|要素を)?交換(?:の)?(?:最小回数|最小手数|回数の最小値)$/u,
      /^(?:inversioncount|adjacentswapstringdistance)$/, "inversioncount"]
  ];

  const operationText = typeof document === "undefined" ? require("./sequence-operation-text.js") : window.eezOperationText;

  function queryKey(value) {
    return compact(value).replace(/[、,+＋]/gu, "");
  }

  // Unlike the ordinary compact index, an exact authored title/alias must
  // not erase operators or subscripts (a_i+k b_i differs from a_i-k b_i).
  // Keep Unicode/case/kana normalization and ignore typographical spaces.
  function exactTextKey(value) {
    return normalize(operationText.canonical(value)).replace(/\s+/gu, "")
      .replace(/[ァ-ヶ]/gu, c => String.fromCharCode(c.charCodeAt(0) - 0x60));
  }

  function parseQuery(value) {
    // "Yosupo range_affine_range_sum" and "Library Checker: ..." are
    // common copy/paste forms of a specific judge ID, not two extra keywords.
    const rawQuery = String(value ?? "").normalize("NFKC").trim();
    const yosupoUrl = /^https?:\/\/judge\.yosupo\.jp\/problem\/([a-z0-9_]+)\/?(?:[?#].*)?$/iu.exec(rawQuery);
    const atcoderUrl = /^https?:\/\/atcoder\.jp\/contests\/[a-z0-9_-]+\/tasks\/([a-z0-9_]+)\/?(?:[?#].*)?$/iu.exec(rawQuery);
    const cfUrl = /^https?:\/\/codeforces\.com\/(?:problemset\/problem\/(\d+)\/([a-z]\d?)|contest\/(\d+)\/problem\/([a-z]\d?))\/?(?:[?#].*)?$/iu.exec(rawQuery);
    const cfId = cfUrl ? "cf" + (cfUrl[1] || cfUrl[3]) + (cfUrl[2] || cfUrl[4]) : undefined;
    const normalized = normalize(operationText.canonical(yosupoUrl?.[1] ?? atcoderUrl?.[1] ?? cfId ?? rawQuery)).replace(
      /^(?:library[\s_-]*checker|yosupo|ライブラリチェッカー)[:\s]+(?=[a-z0-9_]+$)/u, "");
    const key = queryKey(normalized);
    // Keep mathematical punctuation in the exact-title/alias key. The
    // separator-stripped query key is useful for recognizing task phrases,
    // but would lose authored operators in titles such as a_i+k b_i.
    const exactKey = exactTextKey(normalized);
    const words = normalized.split(/[\s、,]+/u).filter(word => word && word !== "+");
    const terms = [];
    // Prefer multi-word aliases such as "lazy segment tree" over individual tokens.
    // Match longer families as well (all pairs shortest path).
    for (let i = 0; i < words.length;) {
      let end = Math.min(words.length, i + 4);
      let family;
      for (; end > i; end--) {
        const candidate = compact(words.slice(i, end).join(" "));
        family = aliasFamilies.find(alias => alias.keys.includes(candidate));
        if (family || end === i + 1) break;
      }
      const raw = words.slice(i, end).join(" ");
      const key = compact(raw);
      if (!terms.some(term => term.key === key)) {
        const shortLatin = /^[a-z]{1,3}$/u.test(key);
        terms.push({raw, key, family, synonym: compact(operationText.searchText(raw)), shortLatin,
          fullPattern: shortLatin ? new RegExp("(?:^|[^a-z0-9])" + key + "(?:$|[^a-z0-9])", "u") : null});
      }
      i = end;
    }
    const problem = problemQueries.find(([pattern]) =>
      pattern.test(normalized.replace(/[\s、,_+＋‐‑–—-]/gu, "")));
    return {key, exactKey, terms, problem};
  }

  // Preserve original word boundaries (including CamelCase and snake_case)
  // separately from the compact Japanese/case-insensitive phrase index.
  // NUL separates distinct fields, so a phrase can't straddle two metadata
  // slots. A short English abbreviation must be a whole ASCII token.
  function rankingFields(...values) {
    // Build individual representations only when a query needs them. In
    // particular Japanese search should not first tokenize all English code
    // names, and a short acronym does not need compact phrase construction.
    return {raw: values.filter(Boolean).join("\0")};
  }

  function fieldMatches(field, term) {
    if (!term.key) return false;
    if (term.shortLatin) {
      field.words ??= operationText.wordTokens(field.raw);
      if (field.words.has(term.key)) return true;
      // Conventional mathematical abbreviations are exact lexical variants,
      // not arbitrary leading substrings of English words.
      return term.key === "min" && field.words.has("minimum")
        || term.key === "max" && field.words.has("maximum");
    }
    field.key ??= compact(operationText.canonical(field.raw));
    if (field.key.includes(term.key)) return true;
    field.synonym ??= compact(operationText.searchText(field.raw));
    return !!term.synonym && field.synonym.includes(term.synonym);
  }

  const rankingCache = new WeakMap();
  function rankFields(record) {
    if (rankingCache.has(record)) return rankingCache.get(record);
    const data = record.card.dataset;
    // Individual problem cards must not inherit their implementation's title
    // or file path as problem-search evidence.
    const ownPath = data.kind === "problem" ? data.searchId || record.file : record.path;
    const title = rankingFields(data.title, ownPath.split("/").pop());
    const tags = rankingFields(data.tags);
    const guide = rankingFields(ownPath, record.statement, data.guideProblem, data.guideSummary,
      data.guideHow, data.guideCost, data.guideGiven, data.guideFind, data.guideConstraints);
    // The standalone problem record already exposes its one operation through
    // its own fields; reindexing it as a library's alias would only duplicate
    // search work. On a shared header use a cheap combined prefilter before
    // testing individual operations (it never decides that a row matches).
    const rows = data.kind === "problem" ? [] : (record.operationRows || []);
    const combined = rankingFields(...rows.flatMap(op => [op.title, op.id, ...op.aliases, op.problem, op.result]));
    const fields = {title, tags, guide, rows, combined};
    rankingCache.set(record, fields);
    return fields;
  }

  function searchScore(record, query, mode, full) {
    const {terms, problem, exactKey} = query;
    if (!terms.length) return 0;
    const library = record.card.dataset.kind === "library";
    const problemScore = mode !== "title" && problem?.[1].test(record.file)
      && library ? (record.file === problem[2] ? 500 : 190) : 0;
    // Exact full title or API identifier, regardless of token count/spaces.
    if (exactKey && ((record.exactName ?? record.name) === exactKey
        || (record.exactFile ?? record.file) === exactKey || record.file === exactKey)) return 220 + problemScore;
    // An independently named, anchored operation can share a guide with others.
    if (exactKey && record.namedTitles?.has(exactKey)) return 180 + problemScore;
    // Problem title mode explicitly accepts a problem number, even when the
    // named operation is displayed by a mathematical title instead of its
    // original contest title. Only a complete, authored judge ID qualifies,
    // never a general alias or a code path shared with another problem.
    const exactAuthoredAlias = exactKey && record.exactOperationAliases?.has(exactKey);
    const singleId = terms.length === 1 ? terms[0].key : "";
    if (record.card.dataset.kind === "problem" && record.exactOperationAliases?.has(singleId) &&
        /^(?:(?:abc|arc|agc|ahc|cf)\d{1,6}[a-z]\d?|(?:lc|cses|uva|aoj|poj|boj)\d{1,7})$/u.test(singleId)) {
      return 210 + problemScore;
    }
    const fields = rankFields(record);
    const exactAlias = mode !== "title" && exactAuthoredAlias;
    function inFull(term) {
      if (mode !== "full" || !full) return false;
      // Full-text mode can search code including punctuation. For short
      // ASCII acronyms use a boundary check, not a per-query source token set.
      return term.shortLatin
        ? term.fullPattern.test(full) : full.includes(term.raw);
    }
    function strength(term) {
      if (library && term.family?.preferred === record.file) return terms.length === 1 ? 200 : 105;
      if (record.name === term.key || record.file === term.key) return 90;
      if (fieldMatches(fields.title, term)) return 46;
      if (library && term.family?.pattern.test(record.file)) return 34;
      if (mode !== "title") {
        if (fieldMatches(fields.tags, term)) return 18;
        if (fieldMatches(fields.guide, term)) return 9;
        if (inFull(term)) return 3;
      }
      return 0;
    }
    const base = terms.map(strength);
    let best = base.every(Boolean) ? base.reduce((sum, weight) => sum + weight, 0) : -1;
    // Every term must refer to the library itself or the SAME named operation,
    // never to unrelated operations sharing one implementation header.
    // The combined index only rules out impossible candidates; the final
    // score always checks each individual operation.
    if (fields.rows.length && terms.some((term, i) => base[i] < 46)
        && terms.every((term, i) => base[i] > 0 || fieldMatches(fields.combined, term))) {
      fields.ops ??= fields.rows.map(op => ({
        title: rankingFields(op.title, op.id),
        tags: rankingFields(...op.aliases),
        guide: rankingFields(op.problem, op.result)
      }));
      for (const op of fields.ops) {
        let sum = 0;
        for (let i = 0; i < terms.length; ++i) {
          const term = terms[i];
          let weight = base[i];
          if (weight < 46 && fieldMatches(op.title, term)) weight = 46;
          else if (mode !== "title") {
            if (weight < 18 && fieldMatches(op.tags, term)) weight = 18;
            else if (weight < 9 && fieldMatches(op.guide, term)) weight = 9;
          }
          if (!weight) { sum = -1; break; }
          sum += weight;
        }
        best = Math.max(best, sum);
      }
    }
    // Compatibility for record producers without raw rows. An exact operation
    // title/alias is still admissible, but not a cross-operation partial match.
    if (mode === "title" && record.namedTitles &&
        [...record.namedTitles].some(title => terms.every(term => term.key && !term.shortLatin && title.includes(term.key)))) {
      best = Math.max(best, 46);
    }
    if (exactAlias) best = Math.max(best, 170);
    if (best < 0) return problemScore || -1;
    return best + problemScore;
  }

  // Keep relevance scores dominant; an exact authored alias resolves a
  // remaining tie independently of verification-helper's generated order.
  function compareSearchResults(a, b, query, mode) {
    const relevance = b.score - a.score;
    if (relevance) return relevance;
    if (mode !== "title" && query.exactKey) {
      const exact = Number(!!b.exactOperationAliases?.has(query.exactKey)) - Number(!!a.exactOperationAliases?.has(query.exactKey));
      if (exact) return exact;
    }
    return Number(a.helper) - Number(b.helper) || a.index - b.index;
  }

  function operationMap(rows) {
    const byPath = new Map();
    for (const row of rows) {
      if (!byPath.has(row.path)) byPath.set(row.path, []);
      byPath.get(row.path).push(row);
    }
    return byPath;
  }

  // Never build normalized search strings (or DOM cards) just to browse a list.
  // A record starts with identity/facets only; the scorer's first use prepares
  // its fields. Existing Node callers can still pass the old card-shaped fixture.
  function makeBrowseRecord(card, index, operations) {
    const named = operations?.get(card.dataset.path) || [];
    return {card, path: card.dataset.path, index, operationRows: named,
      operationFamily: named[0]?.family,
      helper: card.dataset.kind === "library" && !named.length && card.dataset.tags == null};
  }

  function prepareSearchRecord(record) {
    if (record.prepared) return record;
    const {card, path, operationRows: named} = record;
    const data = card.dataset;
    const guideKey = value => compact(operationText.canonical(value));
    const fileTitle = data.searchId || path.split("/").pop();
    const fileStem = fileTitle.replace(/\.(?:hpp|test\.cpp)$/iu, "");
    record.file = compact(fileStem);
    record.name = guideKey(data.title);
    record.exactName = exactTextKey(data.title);
    record.exactFile = exactTextKey(fileStem);
    record.namedTitles = new Set(named.flatMap(op => [exactTextKey(op.id), exactTextKey(op.title)]));
    record.exactOperationAliases = new Set(named.flatMap(op => op.aliases).map(exactTextKey));
    const opAliases = named.flatMap(op => [op.id, op.title, ...op.aliases]).map(guideKey).join(" ");
    record.tags = [guideKey(data.tags), opAliases].filter(Boolean).join(" ");
    record.statement = compact(card.statement ?? card.querySelector?.(".guide-problem")?.textContent);
    record.prepared = true;
    return record;
  }

  function makeSearchRecord(card, index, operations) {
    return prepareSearchRecord(makeBrowseRecord(card, index, operations));
  }

  // A problem has its own searchable title and metadata, even when several
  // problems share one header. Keep these records off-DOM until displayed.
  function makeProblemRecords(records, operations, baseUrl, factory = makeSearchRecord) {
    const libraries = new Map(records.filter(r => r.card.dataset.kind === "library").map(r => [r.path, r]));
    const result = [];
    function add(entry, parents, named = []) {
      const path = entry.path;
      const dataset = {
        kind: "problem", path, title: entry.title, searchId: entry.id,
        tags: entry.aliases.join(" "), guideProblem: entry.problem || "",
        guideSummary: entry.result || "", guideHow: "", guideCost: "",
        status: parents[0]?.card.dataset.status ?? "unverified",
        category: entry.source === "operation" ? catalogCategory(path, named[0].family)
          : parents[0].card.dataset.category
      };
      const card = {dataset, statement: entry.problem || ""};
      result.push({...factory(card, records.length + result.length, new Map([[path, named]])),
        problemEntry: entry, parents});
    }
    for (const [path, rows] of operations) {
      const parent = libraries.get(path);
      // Exact href and anchor agree with the standalone operation chooser.
      // Also support catalog entries whose header is awaiting its first build.
      for (const op of rows) {
        const href = new URL(path + ".html", baseUrl);
        if (op.anchor) href.hash = op.anchor;
        add({source: "operation", id: op.id, title: op.title, problem: op.problem,
          result: op.result, aliases: op.aliases, path, href: href.href}, parent ? [parent] : [], [op]);
      }
    }

    // Only explicit judge problem IDs from existing guide.examples, not file
    // names guessed from a verification driver. A task linked by several
    // libraries is one problem; all associated library categories are retained.
    const judge = new Map();
    for (const parent of libraries.values()) {
      let examples;
      try { examples = JSON.parse(parent.card.dataset.guideExamples || "{}"); } catch (_) { continue; }
      for (const id of Object.keys(examples || {})) {
        if (!/^[a-z][a-z0-9_]*$/u.test(id)) continue;
        if (!judge.has(id)) judge.set(id, []);
        judge.get(id).push(parent);
      }
    }
    for (const [id, parents] of judge)
      add({source: "judge", id, title: id.replace(/_/gu, " "), aliases: [id, "Library Checker"],
        path: parents[0].path, href: "https://judge.yosupo.jp/problem/" + id}, parents);
    return result;
  }

  function topicMatches(topic, record, child) {
    if (record.problemEntry?.source === "judge")
      return record.parents.some(parent => topicMatches(topic, parent, child));
    if (!["library", "problem"].includes(record.card.dataset.kind)) return false;
    if (record.operationFamily && (topic.id === "sequence" || topic.id === "string")) {
      const canonical = record.operationFamily === "text" ? "string" : record.operationFamily === "grid" ? "grid" : "sequence";
      if (topic.id !== canonical) return false;
      if (!child || child[0] === "transform") return true;
    }
    const identity = record.path.toLowerCase();
    const directory = record.path.split("/").slice(-2, -1)[0];
    if (!topic.dirs.includes(directory) && !topic.extra?.test(identity)) return false;
    return !child || child[2].test(identity + " " + record.tags + " " + record.statement);
  }

  function matchesFacets(record, state) {
    const sources = record.problemEntry?.source === "judge" ? record.parents : [record];
    return sources.some(source => {
      const {status, category} = source.card.dataset;
      return (!state.topic || topicMatches(state.topic, source, state.child))
        && (state.status === "all" || state.status === status)
        && (state.category === "all" || state.category === category
            || category.startsWith(state.category + "/"));
    });
  }

  // Browse paths are a public taxonomy, not the generated verifier directories.
  // The storage tier remains the first component, and source URLs are unchanged.
  const categoryLabels = {
    daily: "daily", fast: "fast", "data-structure": "データ構造", "segment-tree": "セグメント木",
    "prefix-fold": "累積和・区間集約", "union-find": "Union-Find", "ordered-sets": "順序付き集合・ヒープ",
    "rank-queries": "区間の順位・頻度", "two-dimensional": "二次元データ構造",
    sequence: "列・順列", transform: "変換・並べ替え", "grid-transform": "盤面の操作", graph: "グラフ", connectivity: "連結性・分解", dag: "DAG・到達可能性",
    "shortest-path": "最短路", spanning: "全域木・シュタイナー木",
    "flow-matching": "フロー・マッチング", flow: "フロー・カット", matching: "マッチング",
    tree: "木", "tree-path": "パス・祖先", "tree-dp": "部分木・木 DP", "tree-distance": "距離・重心",
    string: "文字列", "string-match": "パターン照合", "suffix-index": "部分文字列・接尾辞",
    palindrome: "回文", "string-edit": "編集距離・整列", "string-compress": "圧縮・文法",
    dp: "DP", optimization: "最適化", scheduling: "スケジューリング", "convex-opt": "凸最適化・Monge",
    geometry: "幾何", "convex-polygon": "凸包・多角形", lattice: "整数幾何・格子点",
    "spatial-grid": "グリッド・領域", "solid-geometry": "三次元・球面",
    math: "数学", "number-theory": "整数・数論", combinatorics: "組合せ・数え上げ",
    "numeric-computation": "数値計算", polynomial: "多項式・FPS", fps: "形式的冪級数",
    convolution: "畳み込み", recurrence: "線形漸化式", "linear-algebra": "線形代数",
    game: "ゲーム", logic: "論理・充足可能性", io: "入出力", algorithm: "汎用アルゴリズム",
    general: "基本・その他", internal: "内部実装・互換", "reference-files": "補助ファイル",
    compatibility: "旧パス・互換", verification: "テスト・ベンチマーク"
  };
  const categoryOrder = new Map(Object.keys(categoryLabels).map((id, index) => [id, index]));
  const categoryRules = {
    "data-structure": [
      ["two-dimensional", /2d|rectangle/],
      ["data-structure/segment-tree", /segmenttree|int32mintree|maxsubarraytree/],
      ["data-structure/union-find", /unionfind|unionhistory|parallelunion|dsu$/],
      ["data-structure/prefix-fold", /fenwick|prefixsum|staticfold|extremum|sparse(table|affinerangesum)|slidingfold|differencearray/],
      ["data-structure/rank-queries", /wavelet|rangekth|rank|range(?:mode|majority|mex|occurrence|mingap)|rangeinversion|distinct/],
      ["data-structure/ordered-sets", /heap|priorityqueue|multiset|indexedset|intervalset|mexset|foldmap/],
      ["optimization/scheduling", /scheduling/],
      ["optimization/convex-opt", /lichao|slopetrick/]
    ],
    graph: [
      ["game", /graphgame/],
      ["flow-matching/flow", /flow|mincut|gomoryhu/],
      ["flow-matching/matching", /matching/],
      ["graph/shortest-path", /shortest|sssp|bellmanford|floydwarshall|nearestsource|replacementpaths|negativecycle|fuelpricerouting/],
      ["graph/spanning", /spanning|kruskal|steiner|arborescence/],
      ["graph/connectivity", /connectivity|dynamiccomponents|lowlink|bridge|blockcut|stronglyconnected|scc/],
      ["graph/dag", /dag|topological|reachability|posetchain/]
    ],
    tree: [
      ["tree/tree-path", /path|lca|heavylight|ancestor|virtualforest/],
      ["tree/tree-distance", /distance|diameter|centroid|radius|nearestactive/],
      ["tree/tree-dp", /reroot|subtree|matching|independentset|knapsack|partition/]
    ],
    string: [
      ["string/transform", tokenTransformHeaders],
      ["string/palindrome", /palindrom|manacher|eertree/],
      ["string/string-edit", /editdistance|levenshtein|alignment|strings?distance|stringswap|packedbinaryhamming/],
      ["string/string-match", /match|kmp|corasick|zalgorithm|prefixfunction|pattern|dictionaryoccurrence/],
      ["string/string-compress", /^lz|compression|grammar|burrows|canonicalprefixcode/],
      ["string/suffix-index", /substring|suffix|fmindex|periodic|runs|lyndon|stringhash/]
    ],
    math: [
      ["game", /nimber/],
      ["polynomial/recurrence", /recurrence|berlekamp|bostan/],
      ["polynomial/fps", /lagrangeinterpolation|realrootisolation/],
      ["math/numeric-computation", /simpson|spline/],
      ["math/combinatorics", /binomial|combinatorics|stirling|partitions|rencontres|permutationcount|necklace|bernoulli|walkcount/],
      ["math/number-theory", /prime|modular|modint|crt|chineseremainder|gcd|congruence|diophantine|roots?|farey|sternbrocot|pell|factor|squarefree|rational/]
    ],
    geometry: [
      ["graph/shortest-path", /shortestpaths/],
      ["graph/spanning", /manhattanmst/],
      ["optimization", /linearprogram/],
      ["geometry/lattice", /lattice|integergeometry|radicalgrid/],
      ["geometry/solid-geometry", /3d|sphere|spherical|mesh|volume/],
      ["geometry/spatial-grid", /grid|rectangleoverlap|kd(tree)?|orthogonalcrossings/],
      ["geometry/convex-polygon", /convex|polygon|hull/]
    ],
    optimization: [
      ["optimization/scheduling", /schedule|scheduling/],
      ["flow-matching/matching", /assignment|matching/],
      ["geometry/lattice", /lattice/],
      ["optimization/convex-opt", /convex|monge|smawk|slope|lichao/]
    ],
    dp: [
      ["polynomial/recurrence", /recurrence|berlekamp|bostan|kitamasa/],
      ["optimization/convex-opt", /monge|smawk/]
    ],
    fps: [
      ["polynomial/recurrence", /recurrence|berlekamp|bostan|kitamasa/]
    ],
    algorithm: [
      ["algorithm/grid-transform", /^rectanglecornerflips$/],
      ["sequence/transform", sequenceTransformHeaders],
      ["graph/connectivity", /offlinelifetimes/],
      ["sequence", /lis$|lcs$|inversion|subsequence|monotone|sliding|permutation|compress/]
    ]
  };

  function catalogCategory(path, family) {
    const [tier, directory, ...rest] = path.toLowerCase().split("/");
    if (!path.toLowerCase().endsWith(".hpp")) return "reference-files/verification";
    if (tier !== "daily" && tier !== "fast") return "reference-files/compatibility";
    if (rest.length === 0 || rest.slice(0, -1).includes("detail")) return tier + "/internal";
    if (family) return tier + (family === "grid" ? "/algorithm/grid-transform" : family === "text" ? "/string/transform" : "/sequence/transform");
    const file = rest.at(-1).slice(0, -4).replace(/[-_]/gu, "");
    const classification = categoryRules[directory]?.find(([, pattern]) => pattern.test(file))?.[0]
      ?? ({fps: "polynomial/fps", convolution: "polynomial/convolution"}[directory])
      ?? (Object.hasOwn(categoryLabels, directory) ? directory : "general");
    return tier + "/" + classification;
  }

  function catalogLabel(path) {
    return path.split("/").map(id => categoryLabels[id] ?? id).join(" / ");
  }

  function buildCategoryTree(root, cards, operations) {
    if (!root) return;
    const tree = new Map();
    for (const card of cards) {
      if (card.dataset.kind !== "library") continue;
      const category = catalogCategory(card.dataset.path, operations.get(card.dataset.path)?.[0]?.family);
      card.dataset.category = category;
      const parts = category.split("/");
      let nodes = tree;
      parts.forEach((id, index) => {
        if (!nodes.has(id)) nodes.set(id, {
          id, path: parts.slice(0, index + 1).join("/"), count: 0, children: new Map()
        });
        const node = nodes.get(id);
        node.count++;
        nodes = node.children;
      });
    }

    let listId = 0;
    function renderList(nodes, depth, id) {
      const list = document.createElement("ul");
      list.className = "category-list";
      if (id) list.id = id;
      const ordered = [...nodes.values()].sort((a, b) => categoryOrder.get(a.id) - categoryOrder.get(b.id));
      for (const node of ordered) {
        const li = document.createElement("li");
        const button = document.createElement("button");
        button.type = "button";
        button.className = "filter-button category-button";
        button.dataset.filterGroup = "category";
        button.dataset.filterValue = node.path;
        button.setAttribute("aria-label", catalogLabel(node.path));
        button.setAttribute("aria-pressed", "false");
        const label = document.createElement("span");
        label.textContent = categoryLabels[node.id];
        const count = document.createElement("span");
        count.className = "category-count";
        count.textContent = String(node.count);
        count.setAttribute("aria-hidden", "true");
        button.append(label, count);
        li.append(button);
        if (node.children.size) {
          const childId = "category-children-" + ++listId;
          const children = renderList(node.children, depth + 1, childId);
          children.hidden = depth > 0 || node.id === "reference-files";
          button.setAttribute("aria-controls", childId);
          button.setAttribute("aria-expanded", String(!children.hidden));
          li.append(children);
        }
        list.append(li);
      }
      return list;
    }

    root.replaceChildren(renderList(tree, 0));
  }

  function categoryCounts(records) {
    const counts = new Map();
    for (const record of records) {
      const kind = record.card.dataset.kind;
      if (kind === "verification") continue;
      const sources = record.problemEntry?.source === "judge" ? record.parents : [record];
      const categories = new Set();
      for (const source of sources) {
        const parts = source.card.dataset.category.split("/");
        for (let i = 1; i <= parts.length; i++) categories.add(parts.slice(0, i).join("/"));
      }
      // One Library Checker problem may belong to several branches; count it
      // only once within each common ancestor (e.g. daily).
      for (const category of categories) {
        for (const type of ["all", kind]) {
          const key = type + ":" + category;
          counts.set(key, (counts.get(key) || 0) + 1);
        }
      }
    }
    return counts;
  }

  function span(className, value) {
    const node = document.createElement("span");
    node.className = className;
    node.textContent = value;
    return node;
  }

  function createFileCard(record, labels, baseUrl) {
    const d = record.card.dataset;
    const label = labels[d.status] || labels.unverified;
    const card = document.createElement("a");
    card.className = "library-card";
    card.href = new URL(record.path, baseUrl).href;
    card.setAttribute("data-library-card", "");
    Object.assign(card.dataset, {kind:d.kind, path:d.path, status:d.status, category:d.category});
    const icon = span("library-card-icon library-card-icon-" + label.key, label.mark);
    icon.setAttribute("aria-hidden", "true");
    const copy = span("library-card-copy", "");
    copy.append(span("library-card-title", d.title));
    if (record.card.statement) copy.append(span("guide-problem", record.card.statement));
    if (d.guideCost) copy.append(span("guide-cost", d.guideCost));
    copy.append(span("library-card-path", d.path));
    const meta = span("library-card-meta", "");
    const badge = span("status-badge is-" + label.key, label.label);
    badge.title = label.description;
    meta.append(span("library-category", d.kind === "verification" ? "Test" : catalogLabel(d.category)), badge);
    copy.append(meta);
    const arrow = span("library-card-arrow", "›");
    arrow.setAttribute("aria-hidden", "true");
    card.append(icon, copy, arrow);
    return card;
  }

  function createProblemCard(record, state) {
    const {problemEntry: entry} = record;
    const card = document.createElement("a");
    card.className = "library-card problem-card";
    card.href = entry.href;
    card.setAttribute("data-library-card", "");
    Object.assign(card.dataset, record.card.dataset, {problemId: entry.id, problemSource: entry.source});
    // Use only source text, never HTML assembled from untrusted search terms.
    const icon = span("library-card-icon", entry.source === "operation" ? "∴" : "LC");
    icon.setAttribute("aria-hidden", "true");
    const copy = span("library-card-copy", "");
    copy.append(span("library-card-title", entry.title));
    if (entry.problem) copy.append(span("guide-problem", entry.problem.replace(/[$`]/gu, "")));
    if (entry.result) copy.append(span("problem-result", entry.result.replace(/[$`]/gu, "")));
    if (entry.source === "operation") {
      const problemIds = entry.aliases.filter(alias =>
        /^(?:abc|arc|agc|ahc|cf|leetcode|lc|cses|uva|aoj|poj|boj)[\s_-]*\d/iu.test(alias));
      if (problemIds.length) copy.append(span("problem-source", "関連問題：" + problemIds.slice(0, 3).join(" / ")));
    }
    const parent = entry.source === "judge" ?
      record.parents.find(source => matchesFacets(source, state)) || record.parents[0] : null;
    if (parent) Object.assign(card.dataset, {path: parent.path, category: parent.card.dataset.category,
      status: parent.card.dataset.status});
    copy.append(span("library-card-path", parent ? parent.path : entry.path));
    const meta = span("library-card-meta", "");
    meta.append(span("library-category", catalogLabel(parent?.card.dataset.category ?? record.card.dataset.category)),
      span("problem-source", entry.source === "operation" ? "列操作" : "Library Checker"));
    if (entry.source === "judge" && record.parents.length > 1)
      meta.append(span("problem-source", "関連ライブラリ " + record.parents.length + " 件"));
    copy.append(meta);
    const arrow = span("library-card-arrow", entry.source === "operation" ? "›" : "↗");
    arrow.setAttribute("aria-hidden", "true");
    card.append(icon, copy, arrow);
    return card;
  }

  const PAGE_SIZE = 48;
  const sectionKinds = ["library", "problem", "verification"];

  // On an unfiltered page, reserve half the preview for libraries, a third
  // for problems and the rest for verification. Reuse spare slots whenever
  // one section is smaller (a single selected kind receives all 48).
  function initialPageSizes(counts) {
    const sizes = {library:0, problem:0, verification:0};
    const cycle = ["library", "problem", "library", "verification", "problem", "library"];
    let left = Math.min(PAGE_SIZE, Object.values(counts).reduce((n,c) => n+c,0));
    for (let i=0; left; i++) {
      const kind = cycle[i % cycle.length];
      if (sizes[kind] < counts[kind]) { sizes[kind]++; left--; }
    }
    return sizes;
  }

  function decodeCatalog(data) {
    if (data?.v !== 1 || !/^[a-f0-9]{64}$/u.test(data.rev) || !data.labels?.unverified ||
        !Array.isArray(data.cards) || !Array.isArray(data.operations)) throw Error("Invalid catalog");
    const localPath = path => typeof path === "string" && !!path && !/[:?#\\]/u.test(path)
      && path.split("/").every(part => part && part !== "." && part !== "..");
    const cards = data.cards.map(([path,title,kind,status,category,tags,examples]) => {
      if (!localPath(path) || typeof title !== "string" || !["library","verification"].includes(kind) || !Object.hasOwn(data.labels,status))
        throw Error("Invalid catalog card");
      const dataset = {path,title,kind,status,category};
      if (tags != null) dataset.tags = tags;
      if (examples != null) dataset.guideExamples = JSON.stringify(examples);
      const preview = data.preview?.cards?.[path];
      if (preview) dataset.guideCost = preview[1];
      return {dataset, statement:preview?.[0] || "", hasPreview:!!preview};
    });
    const operations = operationMap(data.operations.map(([id,family,title,path,aliases,anchor]) => {
      if (!localPath(path) || !Array.isArray(aliases)) throw Error("Invalid catalog operation");
      const preview = data.preview?.operations?.[id];
      return {id,family,title,path,aliases,anchor,problem:preview?.[0] || "",result:preview?.[1] || "",
        hasPreview:!!preview};
    }));
    return {cards, operations, labels:data.labels, rev:data.rev};
  }

  function attachGuides(raw, catalog, records, problems) {
    if (raw?.v !== 1 || raw.rev !== catalog.rev || !raw.cards || !raw.operations)
      throw Error("Catalog revisions do not match");
    // Validate before applying, so a failed/retried fetch never leaves a half-updated view.
    for (const record of records) {
      if (record.card.dataset.tags != null && raw.cards[record.path]?.length !== 8)
        throw Error("Missing guide: " + record.path);
    }
    for (const group of catalog.operations.values())
      for (const op of group) if (raw.operations[op.id]?.length !== 2) throw Error("Missing operation: " + op.id);
    for (const record of records) {
      const fields = raw.cards[record.path];
      if (fields) {
        const [statement,guideProblem,guideSummary,guideHow,guideCost,guideGiven,guideFind,guideConstraints] = fields;
        record.card.statement = statement;
        Object.assign(record.card.dataset,{guideProblem,guideSummary,guideHow,guideCost,guideGiven,guideFind,guideConstraints});
      }
    }
    for (const group of catalog.operations.values())
      for (const op of group) [op.problem,op.result] = raw.operations[op.id];
    for (const record of problems) {
      const entry = record.problemEntry;
      if (entry.source !== "operation") continue;
      [entry.problem,entry.result] = raw.operations[entry.id];
      record.card.statement = entry.problem;
      Object.assign(record.card.dataset,{guideProblem:entry.problem,guideSummary:entry.result});
    }
    for (const record of [...records,...problems]) {
      record.prepared = false;
      rankingCache.delete(record);
    }
  }

  async function fetchData(url, retry = false) {
    const response = await fetch(url, retry ? {cache:"reload"} : {});
    if (!response.ok) throw Error("Catalog unavailable: " + response.status);
    return response.json();
  }

  function setupDashboard() {
    const input = document.getElementById("library-search");
    if (!input) return;
    const notice = document.getElementById("catalog-notice");
    const retry = document.getElementById("catalog-retry");
    const controls = [...document.querySelectorAll("[data-filter-group], [data-reset-filters], #filter-reset, [name=search-mode]")];
    controls.forEach(control => {control.disabled = true;});
    // The search field itself remains editable during the first request.
    const pendingInput = {edited:false, composing:false};
    const edit = () => {pendingInput.edited = true;};
    const begin = () => {pendingInput.composing = true;};
    const end = () => {pendingInput.composing = false;};
    input.addEventListener("input", edit);
    input.addEventListener("compositionstart", begin);
    input.addEventListener("compositionend", end);
    const initialQuery = new URL(location.href).searchParams.get("q");
    if (initialQuery && !input.value) input.value = initialQuery;
    async function start(force = false) {
      retry.hidden = true;
      notice.textContent = "一覧を読み込んでいます…";
      try {
        const catalog = decodeCatalog(await fetchData(input.dataset.catalogUrl, force));
        initializeCatalog(input, catalog, pendingInput);
      } catch (error) {
        notice.textContent = "一覧を読み込めませんでした。先頭のリンクはそのまま使用できます。";
        retry.hidden = false;
        return;
      }
      controls.forEach(control => {control.disabled = false;});
      input.removeEventListener("input", edit);
      input.removeEventListener("compositionstart", begin);
      input.removeEventListener("compositionend", end);
      retry.onclick = null;
      notice.hidden = true;
    }
    retry.onclick = () => start(true);
    start();
  }

  function initializeCatalog(searchInput, catalog, pendingInput) {
    const {cards, operations} = catalog;
    buildCategoryTree(document.getElementById("category-tree"), cards, operations);
    const filterToggle = document.getElementById("filter-toggle");
    if (filterToggle) {
      filterToggle.parentElement.classList.add("can-collapse");
      filterToggle.addEventListener("click", () => {
        const expanded = filterToggle.getAttribute("aria-expanded") === "true";
        filterToggle.setAttribute("aria-expanded", String(!expanded));
      });
    }
    const filterButtons = Array.from(
      document.querySelectorAll("[data-filter-group][data-filter-value]")
    );
    const resetButtons = Array.from(
      document.querySelectorAll("#filter-reset, [data-reset-filters]")
    );
    const sections = Array.from(document.querySelectorAll("[data-result-section]"));
    const modes = Array.from(document.querySelectorAll('[name="search-mode"]'));
    const resultCount = document.getElementById("result-count");
    const resultLabel = document.getElementById("result-label");
    const emptyState = document.getElementById("dashboard-empty");
    const indexStatus = document.getElementById("search-index-status");
    const indexRetry = document.getElementById("search-index-retry");

    const topicPanel = document.getElementById("search-topics");
    const topicGroups = document.getElementById("search-topic-groups");
    const topicDetails = document.getElementById("search-topic-details");
    const topicChildren = document.getElementById("search-topic-children");
    const subtopicLabel = document.getElementById("search-subtopic-label");
    const clearTopic = document.getElementById("clear-search-topic");
    const state = {kind: "all", status: "all", category: "all", topic: null, child: null,
      mode: modes.find(mode => mode.checked)?.value ?? "guide"};
    const guidePlaceholder = searchInput.placeholder;
    const records = cards.map((card, i) => makeBrowseRecord(card, i, operations));
    const baseUrl = new URL(document.getElementById("problem-results").dataset.baseUrl, location.href);
    const problemRecords = makeProblemRecords(records, operations, baseUrl, makeBrowseRecord);
    const allRecords = [...records, ...problemRecords];
    const countsByCategory = categoryCounts(allRecords);
    const kindCounts = Array.from(document.querySelectorAll("[data-kind-count]"));
    const views = new Map(sectionKinds.map(kind => [kind, {
      grid:document.getElementById(kind + "-grid"), more:document.getElementById(kind + "-more"),
      pagination:document.getElementById(kind + "-pagination"), count:document.getElementById(kind + "-page-count"),
      matches:[], shown:0
    }]));
    const showGuides = document.getElementById("catalog-show-guides");
    let requestedGuides = false, guideState = "idle", indexState = "idle";
    let composing = pendingInput.composing;
    let searchIndex = new Map();
    showGuides.hidden = false;
    showGuides.addEventListener("click", () => { requestedGuides = true; applyFilters(); });

    function makeTopicButton(label, value, handler) {
      const button = document.createElement("button");
      button.type = "button";
      button.textContent = label;
      button.dataset.topicValue = value;
      button.addEventListener("click", handler);
      return button;
    }

    // A broad topic is determined by path/family. Child membership can also
    // depend on a statement: determine child availability after guide hydration.
    const availableTopics = topics.filter(topic => allRecords.some(record => topicMatches(topic, record)))
      .map(topic => ({...topic, children:[...topic.children]}));
    let renderedTopic;
    function syncTopics() {
      if (!topicGroups || !topicChildren) return;
      [...topicGroups.children].forEach(button =>
        button.setAttribute("aria-pressed", String(button.dataset.topicValue === (state.topic?.id ?? ""))));
      if (renderedTopic !== state.topic) {
        renderedTopic = state.topic;
        topicDetails.hidden = !state.topic || !state.topic.children.length;
        topicChildren.replaceChildren();
        if (state.topic) {
          subtopicLabel.textContent = state.topic.label + "の絞り込み";
          const options = [[null, "指定なし"], ...state.topic.children.map(child => [child, child[1]])];
          for (const [child, label] of options) {
            topicChildren.append(makeTopicButton(label, child?.[0] ?? "", () => {
              state.child = child;
              syncTopics();
              applyFilters();
            }));
          }
        }
      }
      [...topicChildren.children].forEach(button =>
        button.setAttribute("aria-pressed", String(button.dataset.topicValue === (state.child?.[0] ?? ""))));
    }

    function selectTopic(topic) {
      if (state.topic !== topic) {
        state.topic = topic;
        state.child = null;
      }
      if (topic && state.kind === "verification") state.kind = "library";
      updatePlaceholder();
      syncTopics();
      syncFilterButtons();
      applyFilters();
    }

    if (topicGroups && availableTopics.length) {
      for (const topic of [null, ...availableTopics]) {
        const button = makeTopicButton(topic?.label ?? "すべて", topic?.id ?? "", () => selectTopic(topic));
        button.setAttribute("aria-controls", "search-topic-details");
        topicGroups.append(button);
      }
      topicPanel.hidden = false;
    }
    if (clearTopic) clearTopic.addEventListener("click", () => {
      selectTopic(null);
      searchInput.focus();
    });

    function syncFilterButtons() {
      filterButtons.forEach(button => {
        button.setAttribute("aria-pressed", String(
          state[button.dataset.filterGroup] === button.dataset.filterValue
        ));
        const count = button.querySelector(".category-count");
        if (count) count.textContent = String(countsByCategory.get(state.kind + ":" + button.dataset.filterValue) || 0);
      });
    }

    function renderPage(kind, focus = false, limit = PAGE_SIZE) {
      const view = views.get(kind);
      const fragment = document.createDocumentFragment();
      const end = Math.min(view.shown + limit, view.matches.length);
      for (; view.shown < end; ++view.shown) {
        const record = view.matches[view.shown];
        fragment.append(kind === "problem" ? createProblemCard(record, state)
          : createFileCard(record, catalog.labels, baseUrl));
      }
      const first = fragment.firstElementChild;
      view.grid.append(fragment);
      view.pagination.hidden = view.shown === view.matches.length && !focus;
      view.more.hidden = view.shown >= view.matches.length;
      view.count.textContent = view.shown + " / " + view.matches.length + " 件";
      if (focus && first) {
        first.focus();
        enrichVisible();
      }
    }
    for (const [kind, view] of views) view.more.addEventListener("click", () => renderPage(kind, true));

    // Typing a multi-character term should not synchronously scan and move
    // thousands of cards for every intermediate keystroke. Explicit actions
    // (facets, mode changes, reset, Enter, history restore) still apply now.
    let pendingQueryTimer = null;
    function cancelPendingQuery() {
      if (pendingQueryTimer !== null) clearTimeout(pendingQueryTimer);
      pendingQueryTimer = null;
    }
    function queueQuery() {
      cancelPendingQuery();
      if (!searchInput.value) applyFilters();
      else pendingQueryTimer = setTimeout(applyFilters, 100);
    }

    // Beyond the compact first-page excerpts, browsing can hydrate visible
    // summaries without blocking category counts. Title-only mode never needs it.
    function enrichVisible() {
      if (guideState !== "idle" || state.mode === "title") return;
      for (const view of views.values()) {
        if (view.matches.slice(0,view.shown).some(r => r.problemEntry?.source === "operation"
          ? !r.operationRows[0].hasPreview : !r.problemEntry && r.card.dataset.tags != null && !r.card.hasPreview)) {
          requestedGuides = true;
          loadGuides();
          return;
        }
      }
    }

    function applyFilters(preservePages = false) {
      cancelPendingQuery();
      if (composing) return;
      const query = parseQuery(searchInput.value);
      const hasQuery = !!query.terms.length;
      const needsGuide = !!state.child || (hasQuery && state.mode !== "title");
      const needsIndex = state.kind !== "problem" && state.mode === "full" && hasQuery;
      if ((requestedGuides || needsGuide) && guideState === "idle") loadGuides();
      if (needsIndex && indexState === "idle") loadIndex();
      const waitingGuide = needsGuide && guideState === "loading";
      const waitingIndex = needsIndex && indexState === "loading";
      const failedGuide = (requestedGuides || needsGuide) && guideState === "error";
      const failedIndex = needsIndex && indexState === "error";
      const loadingSummary = requestedGuides && guideState === "loading";
      indexStatus.parentElement.hidden = !(waitingGuide || waitingIndex || failedGuide || failedIndex || loadingSummary);
      indexStatus.textContent = failedGuide ? "説明データを読み込めませんでした。再試行するか、タイトル検索を利用してください。"
        : failedIndex ? "全文検索を読み込めませんでした。問題・API の一致を表示しています。"
        : waitingGuide || loadingSummary ? "説明データを読み込んでいます…" : waitingIndex ? "全文検索を準備中…" : "";
      indexRetry.hidden = !(failedGuide || failedIndex);
      showGuides.hidden = guideState === "ready" || guideState === "loading";
      // Do not report false negatives if the requested guide fields are pending
      // or failed to load. An explicit title query can still run independently.
      if (needsGuide && guideState !== "ready") {
        for (const node of kindCounts) node.textContent = "";
        for (const view of views.values()) { view.matches = []; view.shown = 0; }
        resultCount.textContent = "…";
        sections.forEach(section => {section.hidden = true;});
        emptyState.hidden = true;
        saveUrlState();
        return;
      }

      const counts = {library:0, problem:0, verification:0};
      const oldSizes = preservePages ? new Map([...views].map(([k,v]) => [k,v.shown])) : new Map();
      const active = document.activeElement?.closest("[data-library-card]");
      for (const view of views.values()) {view.matches = []; view.shown = 0;}
      for (const record of allRecords) {
        const kind = record.card.dataset.kind;
        if (kind !== "problem" && state.kind === "problem" && state.mode === "full" && hasQuery && indexState !== "ready") continue;
        if (state.child) prepareSearchRecord(record);
        if (!matchesFacets(record, state)) continue;
        record.score = hasQuery ? searchScore(prepareSearchRecord(record), query, state.mode,
          kind !== "problem" && state.mode === "full" && indexState === "ready" ? searchIndex.get(record.path) : null) : 0;
        if (record.score < 0) continue;
        counts[kind]++;
        if (state.kind === "all" || state.kind === kind) views.get(kind).matches.push(record);
      }
      const incomplete = state.mode === "full" && hasQuery && indexState !== "ready";
      const allMatches = Object.values(counts).reduce((sum, n) => sum + n, 0);
      for (const node of kindCounts) {
        const kind = node.dataset.kindCount;
        node.textContent = incomplete && kind !== "problem" ? "" : String(kind === "all" ? allMatches : counts[kind]);
      }
      const sizes = initialPageSizes(Object.fromEntries([...views].map(([k,v]) => [k,v.matches.length])));
      let visibleTotal = 0;
      for (const section of sections) {
        const kind = section.dataset.resultSection, view = views.get(kind);
        const count = view.matches.length;
        if (hasQuery || kind !== "problem") view.matches.sort((a,b) => compareSearchResults(a,b,query,state.mode));
        view.grid.replaceChildren();
        renderPage(kind, false, Math.max(sizes[kind],oldSizes.get(kind) || 0));
        section.hidden = !count;
        section.querySelector(`[data-visible-count="${kind}"]`).textContent = String(count);
        visibleTotal += count;
      }
      // Ordering DOM sections (rather than CSS) preserves keyboard reading order.
      const best = section => views.get(section.dataset.resultSection).matches[0]?.score ?? -1;
      const ordered = hasQuery ? [...sections].sort((a,b) => best(b)-best(a)) : sections;
      const container = emptyState.parentElement;
      for (let i=ordered.length-1, next=emptyState; i>=0; --i) {
        const section = ordered[i];
        if (section.nextElementSibling !== next) container.insertBefore(section,next);
        next = section;
      }
      resultCount.textContent = String(visibleTotal);
      resultLabel.textContent = "件";
      emptyState.hidden = waitingIndex || visibleTotal !== 0;
      clearTopic.hidden = !state.topic;
      if (active) {
        const grid = views.get(active.dataset.kind)?.grid;
        const same = grid && [...grid.children].find(node => active.dataset.problemId
          ? node.dataset.problemId === active.dataset.problemId : node.dataset.path === active.dataset.path);
        if (same) same.focus({preventScroll:true});
      }
      saveUrlState();
      if (state.topic || state.category !== "all" || state.status !== "all" || state.kind !== "all") enrichVisible();
    }

    async function loadGuides(retry = false) {
      guideState = "loading";
      try {
        const url = new URL(searchInput.dataset.guidesUrl, location.href);
        url.searchParams.set("rev", catalog.rev);
        const rich = await fetchData(url, retry);
        attachGuides(rich, catalog, records, problemRecords);
        // Child topic detection can use tags or statements, including a LC
        // problem's other parents. Compute once only when detail data is needed.
        for (const record of allRecords) prepareSearchRecord(record);
        for (const topic of availableTopics) topic.children = topic.children.filter(child =>
          allRecords.some(r => topicMatches(topic, r, child)));
        if (state.child && !state.topic?.children.includes(state.child)) state.child = null;
        renderedTopic = null;
        syncTopics();
        guideState = "ready";
      } catch (_) { guideState = "error"; }
      applyFilters(true);
    }

    async function loadIndex(retry = false) {
      indexState = "loading";
      try {
        const data = await fetchData(searchInput.dataset.indexUrl, retry);
        if (!data || Array.isArray(data) || typeof data !== "object") {
          throw new Error("Invalid search index");
        }
        searchIndex = new Map(Object.entries(data).map(([path, entry]) =>
          [path, normalize(entry.body + " " + entry.code)]
        ));
        if (!searchIndex.size) throw new Error("Empty search index");
        indexState = "ready";
      } catch (_) {
        indexState = "error";
      }
      applyFilters();
    }

    function updatePlaceholder() {
      searchInput.placeholder = state.kind === "problem"
        ? (state.mode === "title" ? "問題タイトル・番号で検索…" : "問題名・操作・制約・問題番号で検索…")
        : state.mode === "full" ? "説明、ソースコード、ファイル名などで検索…"
        : state.mode === "title" ? "タイトルやファイル名で検索…" : guidePlaceholder;
    }

    function saveUrlState() {
      const url = new URL(location.href);
      const values = {
        q: searchInput.value, kind: state.kind === "all" ? "" : state.kind,
        category: state.category === "all" ? "" : state.category,
        status: state.status === "all" ? "" : state.status,
        mode: state.mode === "guide" ? "" : state.mode,
        topic: state.topic?.id || "", child: state.child?.[0] || ""
      };
      for (const [key, value] of Object.entries(values)) {
        if (value) url.searchParams.set(key, value);
        else url.searchParams.delete(key);
      }
      if (url.href !== location.href) {
        try { history.replaceState(history.state, "", url); } catch (_) {
          // Search still works if the host/browser denies History API updates.
        }
      }
    }

    function restoreUrlState(initial = false) {
      const params = new URLSearchParams(location.search);
      const readFacet = group => {
        const value = params.get(group);
        return filterButtons.some(button => button.dataset.filterGroup === group && button.dataset.filterValue === value)
          ? value : "all";
      };
      state.kind = readFacet("kind");
      state.status = readFacet("status");
      state.category = state.kind === "verification" ? "all" : readFacet("category");
      state.topic = state.kind === "verification" ? null :
        availableTopics.find(topic => topic.id === params.get("topic")) || null;
      state.child = state.topic?.children.find(child => child[0] === params.get("child")) || null;
      state.mode = modes.some(mode => mode.value === params.get("mode")) ? params.get("mode") : "guide";
      modes.forEach(mode => { mode.checked = mode.value === state.mode; });
      if (!initial || (params.has("q") && !pendingInput.edited)) searchInput.value = params.get("q") || "";
      // A deep link to a child category should make the path visible.
      for (const button of filterButtons) {
        const {filterGroup, filterValue} = button.dataset;
        if (filterGroup === "category" && button.hasAttribute("aria-controls") &&
            (state.category === filterValue || state.category.startsWith(filterValue + "/"))) {
          document.getElementById(button.getAttribute("aria-controls")).hidden = false;
          button.setAttribute("aria-expanded", "true");
        }
      }
      updatePlaceholder();
      syncTopics();
      syncFilterButtons();
      applyFilters();
    }

    function resetFilters() {
      state.kind = "all";
      state.status = "all";
      state.category = "all";
      state.topic = null;
      state.child = null;
      state.mode = "guide";
      modes.forEach(mode => { mode.checked = mode.value === state.mode; });
      updatePlaceholder();
      searchInput.value = "";
      syncTopics();
      syncFilterButtons();
      applyFilters();
    }

    filterButtons.forEach(button => {
      button.addEventListener("click", () => {
        const {filterGroup: group, filterValue: value} = button.dataset;
        if (group === "category" && button.hasAttribute("aria-controls")) {
          const children = document.getElementById(button.getAttribute("aria-controls"));
          // Moving to a branch opens it; reselecting that branch toggles expansion.
          children.hidden = state.category === value && !children.hidden;
          button.setAttribute("aria-expanded", String(!children.hidden));
        }
        state[group] = value;
        if (group === "category" && value !== "all" && state.kind === "verification") state.kind = "library";
        if (group === "kind" && value === "verification") {
          state.category = "all";
          state.topic = null;
          state.child = null;
          syncTopics();
        }
        updatePlaceholder();
        syncFilterButtons();
        applyFilters();
      });
    });
    resetButtons.forEach(button => button.addEventListener("click", () => resetFilters()));
    modes.forEach(mode => mode.addEventListener("change", () => {
      state.mode = mode.value;
      updatePlaceholder();
      applyFilters();
    }));
    if (indexRetry) indexRetry.addEventListener("click", () => {
      if (guideState === "error") loadGuides(true);
      if (indexState === "error") loadIndex(true);
      applyFilters();
    });
    searchInput.addEventListener("input", event => {
      if (!event.isComposing) queueQuery();
    });
    searchInput.addEventListener("compositionstart", () => {composing = true; cancelPendingQuery();});
    searchInput.addEventListener("compositionend", () => {composing = false; queueQuery();});
    searchInput.addEventListener("keydown", event => {
      if (event.key === "Enter" && !event.isComposing && event.keyCode !== 229) {
        event.preventDefault();
        applyFilters();
      }
    });
    document.addEventListener("keydown", event => {
      const active = document.activeElement;
      const typing = active && (active.matches("input,textarea,select") || active.isContentEditable);
      if (event.key === "/" && !typing && !event.ctrlKey && !event.metaKey && !event.altKey) {
        event.preventDefault();
        searchInput.focus();
        searchInput.select();
      }
      if (event.key === "Escape" && (active === searchInput || searchInput.value)) {
        searchInput.value = "";
        searchInput.blur();
        applyFilters();
      }
    });
    window.addEventListener("popstate", () => restoreUrlState());
    restoreUrlState(true);
  }

  function initialize() {
    setupTheme();
    setupVerifyStatus();
    setupDashboard();
  }

  if (typeof document === "undefined") {
    module.exports = {initialPageSizes, decodeCatalog, attachGuides, makeBrowseRecord, prepareSearchRecord, operationMap, catalogCategory, catalogLabel, makeSearchRecord, makeProblemRecords,
      matchesFacets, categoryCounts, parseQuery, searchScore, compareSearchResults, topicMatches, topics};
  } else if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", initialize);
  } else {
    initialize();
  }
})();
