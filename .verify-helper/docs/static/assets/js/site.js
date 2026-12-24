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

  // Exact aliases expand only whole query terms. The patterns identify API
  // families; they don't turn incidental occurrences into title matches.
  const aliasFamilies = [
    ["segment tree|seg tree|segtree|セグ木|せぐき|セグメント木|セグメントツリー", /segmenttree/, "segmenttree"],
    ["lazy segment tree|lazy segtree|遅延セグ木|遅延セグメント木|らじーせぐき", /lazysegmenttree/, "lazysegmenttree"],
    ["fenwick tree|fenwick|bit|フェニック木|二分索引木", /fenwick|binaryindexedtree/, "fenwicktree"],
    ["union find|dsu|素集合データ構造|素集合|ユニオンファインド", /unionfind|disjointsetunion|dsu$/, "unionfind"],
    ["scc|強連結成分|強連結成分分解", /stronglyconnectedcomponents|scc/, "stronglyconnectedcomponents"],
    ["lca|最小共通祖先|最近共通祖先|最低共通祖先", /lca|lowestcommonancestor/, "offlinelca"],
    ["回文|palindrome", /manacher|eertree|palindrome/, "manacher"],
    ["線形漸化式|linear recurrence", /linearrecurrence|bostanmori|berlekampmassey|recurrencewindow/, "linearrecurrence"],
    ["格子点|lattice points", /latticepolygon|latticeindex|surdlattice|^lattice$/, "latticepolygon"],
    ["k番目|第k位|kth|k-th", /rangekth|wavelet|quantile|orderstatistic/, "waveletmatrix"]
  ].map(([words, pattern, preferred]) => ({keys: words.split("|").map(compact), pattern, preferred}));

  const problemQueries = [
    [/^(?:木の)?(?:パス|経路)上(?:の)?(?:第)?k番目(?:の頂点)?(?:を求める)?$/u,
      /heavylightdecomposition|offlinetreepathpositions/, "heavylightdecomposition"],
    [/^(?:辺(?:を)?削除(?:した後の|後の|後|の|と)?連結(?:性|判定)?|動的連結性)$/u,
      /edgefailureconnectivity|dynamiccomponents|offlinelifetimes/],
    [/^(?:区間(?:への)?加算|区間更新)(?:と|および)?(?:区間)?最小(?:値)?$/u,
      /lazysegmenttree|segmenttreebeats/, "lazysegmenttree"],
    [/^点(?:への)?(?:代入|更新)(?:と|および)?(?:区間)?最小(?:値)?$/u,
      /^(?:segmenttree|int32mintree|bitsegmenttree)$/, "segmenttree"]
  ];

  const operationText = typeof document === "undefined" ? require("./sequence-operation-text.js") : window.eezOperationText;

  function queryKey(value) {
    return compact(value).replace(/[、,+＋]/gu, "");
  }

  function parseQuery(value) {
    const normalized = normalize(operationText.canonical(value));
    const key = queryKey(normalized);
    const words = normalized.split(/[\s、,]+/u).filter(word => word && word !== "+");
    const terms = [];
    // Prefer multi-word aliases such as "lazy segment tree" over individual tokens.
    for (let i = 0; i < words.length;) {
      let end = Math.min(words.length, i + 3);
      let family;
      for (; end > i; end--) {
        const candidate = compact(words.slice(i, end).join(" "));
        family = aliasFamilies.find(alias => alias.keys.includes(candidate));
        if (family || end === i + 1) break;
      }
      const raw = words.slice(i, end).join(" ");
      terms.push({raw, key: compact(raw), family});
      i = end;
    }
    const problem = problemQueries.find(([pattern]) =>
      pattern.test(normalized.replace(/[\s、,+＋]/gu, "")));
    return {key, terms, problem};
  }

  function searchScore(record, query, mode, full) {
    const {terms, problem, key} = query;
    if (!terms.length) return 0;
    const problemScore = mode !== "title" && problem?.[1].test(record.file)
      && record.card.dataset.kind === "library" ? (record.file === problem[2] ? 500 : 190) : 0;
    // An independently named, anchored operation can share a guide with others.
    if (key && record.namedTitles?.has(key)) return 180 + problemScore;
    // Only in title mode: a query may match one named operation title. It must
    // not fabricate a match across two different operations in a shared header.
    if (mode === "title" && record.namedTitles &&
        [...record.namedTitles].some(title => terms.every(term => term.key && title.includes(term.key)))) return 46;
    let score = 0;
    for (const term of terms) {
      let strength = 0;
      if (mode === "full" && full?.includes(term.raw)) strength = 3;
      if (term.key && (record.name === term.key || record.file === term.key)) strength = 90;
      else if (term.family?.preferred === record.file) strength = 105;
      else if (term.key && (term.family && /^[a-z]{1,3}$/u.test(term.key)
        ? record.titleWords.includes(term.key) : record.titleKey.includes(term.key))) strength = 46;
      else if (term.family?.pattern.test(record.file)) strength = 34;
      else if (mode !== "title" && term.key && record.tags.includes(term.key)) strength = 18;
      else if (mode !== "title" && term.key && record.guide.includes(term.key)) strength = 9;
      if (!strength) {
        // Problem recipes are limited to complete, recognized task phrasings.
        return problemScore || -1;
      }
      score += strength;
    }
    if (key && record.name === key) score += 100;
    return score + problemScore;
  }

  // Keep relevance scores dominant; an exact authored alias resolves only a
  // tie, independently of verification-helper's generated card order.
  function compareSearchResults(a, b, query, mode) {
    const relevance = b.score - a.score;
    if (relevance) return relevance;
    if (mode !== "title" && query.key) {
      const exact = Number(b.exactOperationAliases.has(query.key)) - Number(a.exactOperationAliases.has(query.key));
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

  function makeSearchRecord(card, index, operations) {
    const named = operations instanceof Map ? operations.get(card.dataset.path) || [] : [];
    const guideKey = value => compact(operationText.canonical(value));
    const opAliases = named.flatMap(op => [op.id, op.title, ...op.aliases]).map(guideKey).join(" ");
    const path = card.dataset.path;
    const file = compact(path.split("/").pop().replace(/\.(?:hpp|test\.cpp)$/iu, ""));
    const name = compact(card.dataset.title);
    const namedTitles = new Set(named.flatMap(op => [guideKey(op.id), guideKey(op.title)]));
    const exactOperationAliases = new Set(named.flatMap(op => op.aliases)
      .map(alias => queryKey(operationText.canonical(alias))));
    const titleKey = name + " " + file;
    const titleWords = normalize((card.dataset.title + " " + path.split("/").pop())
      .replace(/([a-z0-9])([A-Z])/gu, "$1 $2")
      .replace(/([A-Z])([A-Z][a-z])/gu, "$1 $2")).split(/[^a-z0-9]+/u);
    const tags = [guideKey(card.dataset.tags), opAliases].filter(Boolean).join(" ");
    const statement = compact(card.querySelector(".guide-problem")?.textContent);
    const fields = [path, card.dataset.tags, statement, card.dataset.guideProblem,
      card.dataset.guideSummary, card.dataset.guideHow, card.dataset.guideCost,
      card.dataset.guideGiven, card.dataset.guideFind, card.dataset.guideConstraints, ...named.flatMap(op => [op.problem, op.result])];
    // Keep separate fields apart to avoid matches across field boundaries.
    const guide = fields.filter(Boolean).map(guideKey).join(" ");
    return {card, path, file, name, titleKey, titleWords, namedTitles, exactOperationAliases, tags, statement, guide, index,
      operationFamily: named[0]?.family, helper: card.dataset.kind === "library" && !named.length && !card.hasAttribute("data-tags")};
  }

  function topicMatches(topic, record, child) {
    if (record.card.dataset.kind !== "library") return false;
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
      const badge = card.querySelector(".library-category");
      if (badge) badge.textContent = catalogLabel(category);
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

  function setupDashboard() {
    const searchInput = document.getElementById("library-search");
    const cards = Array.from(document.querySelectorAll("[data-library-card]"));
    if (!searchInput || cards.length === 0) return;

    const operations = operationMap(JSON.parse(document.getElementById("sequence-operation-catalog")?.textContent || "[]"));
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
    const records = cards.map((card, i) => makeSearchRecord(card, i, operations));
    const grids = new Map();
    for (const record of records) {
      const grid = record.card.parentElement;
      if (!grids.has(grid)) grids.set(grid, []);
      grids.get(grid).push(record);
    }
    let indexState = "idle";
    let searchIndex = new Map();

    function makeTopicButton(label, value, handler) {
      const button = document.createElement("button");
      button.type = "button";
      button.textContent = label;
      button.dataset.topicValue = value;
      button.addEventListener("click", handler);
      return button;
    }

    const availableTopics = topics
      .filter(topic => records.some(record => topicMatches(topic, record)))
      .map(topic => ({...topic, children: topic.children.filter(child =>
        records.some(record => topicMatches(topic, record, child))) }));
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
      });
    }

    function applyFilters() {
      const query = parseQuery(searchInput.value);
      const needsIndex = state.mode === "full" && query.terms.length > 0;
      if (needsIndex && indexState === "idle") loadIndex();
      const waiting = needsIndex && indexState === "loading";
      const failed = needsIndex && indexState === "error";
      if (indexStatus && indexRetry) {
        indexStatus.parentElement.hidden = !(waiting || failed);
        indexStatus.textContent = waiting ? "全文検索を準備中…" : failed
          ? "全文検索を読み込めませんでした。問題・API の一致を表示しています。" : "";
        indexRetry.hidden = !failed;
      }

      let visibleTotal = 0;
      for (const record of records) {
        const {card, path} = record;
        const {kind, status, category} = card.dataset;
        const full = needsIndex && indexState === "ready" ? searchIndex.get(path) : null;
        record.score = searchScore(record, query, state.mode, full);
        const visible = record.score >= 0
          && (!state.topic || topicMatches(state.topic, record, state.child))
          && (state.kind === "all" || state.kind === kind)
          && (state.status === "all" || state.status === status)
          && (state.category === "all" || state.category === category
              || category.startsWith(state.category + "/"));
        card.hidden = !visible;
        if (visible) visibleTotal++;
      }

      // Move DOM nodes, not just their CSS order, so keyboard navigation follows rank.
      // Leave hidden cards alone; resetting restores the default catalog order.
      for (const [grid, entries] of grids) {
        const ordered = entries.filter(({card}) => !card.hidden).sort((a, b) =>
          compareSearchResults(a, b, query, state.mode));
        let cursor = grid.firstElementChild;
        for (const {card} of ordered) {
          while (cursor?.hidden) cursor = cursor.nextElementSibling;
          if (cursor === card) cursor = cursor.nextElementSibling;
          else grid.insertBefore(card, cursor);
        }
      }

      sections.forEach(section => {
        const kind = section.dataset.resultSection;
        const visibleCards = section.querySelectorAll("[data-library-card]:not([hidden])");
        const countTarget = section.querySelector(`[data-visible-count="${kind}"]`);
        section.hidden = visibleCards.length === 0;
        if (countTarget) countTarget.textContent = String(visibleCards.length);
      });
      if (resultCount) resultCount.textContent = String(visibleTotal);
      if (resultLabel) resultLabel.textContent = visibleTotal === 1 ? "item" : "items";
      if (emptyState) emptyState.hidden = waiting || visibleTotal !== 0;
      if (clearTopic) clearTopic.hidden = !state.topic;
    }

    async function loadIndex() {
      indexState = "loading";
      try {
        const response = await fetch(searchInput.dataset.indexUrl);
        if (!response.ok) throw new Error("Search index unavailable");
        const data = await response.json();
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
      searchInput.placeholder = state.mode === "full" ? "説明、ソースコード、ファイル名などで検索…"
        : state.mode === "title" ? "タイトルやファイル名で検索…" : guidePlaceholder;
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
        if (group === "category" && value !== "all") state.kind = "library";
        if (group === "kind" && value === "verification") {
          state.category = "all";
          state.topic = null;
          state.child = null;
          syncTopics();
        }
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
      if (indexState !== "error") return;
      indexState = "idle";
      applyFilters();
    });
    searchInput.addEventListener("input", event => {
      if (!event.isComposing) applyFilters();
    });
    searchInput.addEventListener("compositionend", applyFilters);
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
    const initialQuery = new URLSearchParams(location.search).get("q");
    if (initialQuery && !searchInput.value) searchInput.value = initialQuery;
    updatePlaceholder();
    syncTopics();
    syncFilterButtons();
    applyFilters();
  }

  function initialize() {
    setupTheme();
    setupVerifyStatus();
    setupDashboard();
  }

  if (typeof document === "undefined") {
    module.exports = {operationMap, catalogCategory, catalogLabel, makeSearchRecord, parseQuery, searchScore, compareSearchResults, topicMatches, topics};
  } else if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", initialize);
  } else {
    initialize();
  }
})();
