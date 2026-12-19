// Each backend emits a private implementation plus only the requested public operations.
"use strict";
const DS = (() => {
  const groups = [
    ["列の編集", [
      ["insert","挿入","insert(i, x)","i の直前に x を挿入"],
      ["erase","削除","erase(i)","i 番目を削除"],
      ["reverse","区間反転","reverse(l, r)","区間の並びを反転"],
      ["rotate","区間回転","rotate(l, m, r)","[l, m) と [m, r) を交換"]
    ]],
    ["値の更新", [
      ["set","一点代入","set(i, x)","a[i] = x"],
      ["add","一点加算","add(i, x)","a[i] += x"],
      ["assign","区間代入","assign(l, r, x)","すべて x に変更"],
      ["apply","区間加算","apply(l, r, x)","それぞれに x を加算"]
    ]],
    ["取得・集約", [
      ["get","一点取得","get(i)","a[i] を返す"],
      ["sum","区間和","sum(l, r)","区間内の合計"],
      ["min","最小値","min(l, r)","空区間は LLONG_MAX"],
      ["max","最大値","max(l, r)","空区間は LLONG_MIN"]
    ]],
    ["順位・頻度", [
      ["kth","k 番目","kth(l, r, k)","小さい順で k 番目"],
      ["count","出現回数","count(l, r, x)","x と等しい要素数"],
      ["less","x 未満","less(l, r, x)","x 未満の要素数"],
      ["freq","値域の個数","freq(l, r, x, y)","x 以上 y 未満の要素数"],
      ["prev","前の値","prev(l, r, x)","x 未満の最大値・optional"],
      ["next","次の値","next(l, r, x)","x 以上の最小値・optional"]
    ]]
  ];
  const ops = groups.flatMap(g => g[1]);
  const presets = [
    ["一点加算・区間和","add sum"],["区間更新","apply assign sum min"],
    ["動的列","insert erase reverse sum"],["静的 WM","kth freq"],
    ["動的 WM","insert erase set kth freq"],["反転＋順位","insert erase reverse kth count"]
  ];
  const domains = {
    i32:["符号付き 32 bit",32, "-2147483648LL","2147483647LL"],
    u20:["非負 20 bit",20,"0","1048575"],
    u30:["非負 30 bit",30,"0","1073741823"],
    i64:["符号付き 64 bit",64,"LLONG_MIN","LLONG_MAX"]
  };
  const backends = {};
  const log = "O(log N)", one = "O(1)", linear = "O(N)";
  function choose(f, small) {
    const moving = f.insert || f.erase || f.reverse || f.rotate;
    const lazy = f.apply || f.assign;
    const point = f.add || f.set;
    const rank = groups[3][1].some(([k]) => f[k]);
    const extrema = f.min || f.max;
    if (small) return "array";
    if (rank) {
      if (lazy || f.reverse || f.rotate) return "blocks";
      return moving || point ? "dynamic" : "wavelet";
    }
    if (moving) return "treap";
    if (!extrema && !f.sum && !lazy) return "array";
    if (lazy) return f.apply && !f.assign && !extrema ? "diff" : "lazy";
    if (point) return extrema ? "segment" : "bit";
    return extrema ? "sparse" : "prefix";
  }
  const plans = {
    array:["連続配列","連続領域を直接操作。前処理を省き、短い区間を走査します。",linear,linear],
    prefix:["累積和","更新がないので、区間和は累積和の差だけで求めます。",linear,linear],
    sparse:["Sparse Table","静的な最小・最大を重なる 2 区間から取得します。和には累積和を併用します。","O(N log N)","O(N log N)"],
    bit:["Fenwick Tree","一点更新と区間和を 1 本の BIT で処理。親に一度ずつ足して線形構築します。",linear,linear],
    diff:["差分 Fenwick Tree","差分列の両端だけを更新。区間和が必要なときだけ重み付きの和も持ちます。",linear,linear],
    segment:["Segment Tree","固定長の列を配列上で管理。必要な集約だけを持ち、反復処理で更新します。",linear,linear],
    lazy:["Lazy Segment Tree","代入と加算を合成し、必要な区間にだけ遅延伝播します。",linear,linear],
    treap:["Implicit Treap","部分木サイズで位置を管理。連続プールで線形構築し、削除したノードを再利用します。",linear,"O(最大 N)"],
    wavelet:["Wavelet Matrix","静的な順位検索を 64 bit 単位のビット列と popcount で処理します。","O(N W)","O(N + NW/64)"],
    dynamic:["Dynamic Wavelet Matrix","eez の動的ビット列で各桁を管理。更新で不要になる静的索引の構築を省きます。","O(N W)","O(最大 N × W)"],
    blocks:["ソート済みブロック","並び順とソート順を別々に保持。区間反転や一括更新のたびに WM 全体を作り直す必要がありません。","O(N log B)",linear]
  };
  function cost(id, k, f) {
    if (id === "array") return ["get","add","set"].includes(k) ? one : k === "kth" ? "平均 O(N)" : linear;
    if (id === "prefix" || id === "sparse") return one;
    if (id === "treap") return "期待 O(log N)";
    if (id === "blocks") {
      if (k === "kth") return "O(B log B + W·N/B·log B)";
      if (["less","count","freq","prev","next"].includes(k)) return "O(B + N/B·log B)";
      if (["get","sum","min","max"].includes(k)) return "O(B + N/B)";
      return "O(B log B + N/B)";
    }
    if (id === "wavelet") return ["sum","get"].includes(k) ? one : "O(W)";
    if (id === "dynamic") {
      if (k === "sum") return f.insert || f.erase ? "期待 O(log N)" : log;
      return "O(W log N)";
    }
    if ((id === "bit" || id === "segment") && k === "get") return one;
    return log;
  }
  const indent = s => s.replace(/^(.+)/gm,"    $1");
  function generate(selected, options = {}) {
    const f = Object.fromEntries(ops.filter(([k]) => selected.includes(k)).map(([k]) => [k,true]));
    if (!Object.keys(f).length) return null;
    const id = choose(f,options.small);
    const domain = domains[Object.hasOwn(domains, options.domain) ? options.domain : "i32"];
    const name = options.name || "Sequence";
    if (!/^[A-Z][A-Za-z0-9]{0,47}$/.test(name) || /^(LLONG|INT|CHAR|LONG|SHRT|SIZE|UINT|NULL|EOF|FILE|NDEBUG|T|U|Node|Block|Index|Data|Totals|Tag|W|B|N|DSCore|INT_MAX)$/.test(name))
      throw Error("クラス名は英大文字で始まる英数字 48 文字以内で、内部名を避けてください。");
    const [title,reason,build,memory] = plans[id];
    const api = ops.filter(([k]) => f[k]).map(([k,label,signature,help]) => ({k,label,signature,help,cost:cost(id,k,f)}));
    const order = id === "dynamic" || id === "wavelet";
    const bits = order ? domain[1] : 64;
    const ctx = {f,id,name,domain,bits,header:options.header};
    const impl = backends[id](ctx);
    const link = "https://28q.github.io/eezCPLibrary/ds/";
    const note = order ? `// Stored values in [${domain[2]}, ${domain[3]}], thresholds are signed 64-bit.\n` : "";
    const code = `// eez CP Library | ${link}
// ${title} | C++20 | zero-based, [l, r), 0 <= k < r-l
${note}#include <algorithm>
#include <bit>
#include <cassert>
#include <climits>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

${impl.preamble || ""}class ${name} {
    using T = long long;
${indent(impl.body.trim())}
};
`;
    return {code,id,name,title,reason,build,memory,api,bits};
  }
  function methods(f, defs) {
    return ops.filter(([k]) => f[k]).map(([k,,,help]) => {
      const [type,args,body] = defs[k];
      return `// ${help}\n${type} ${k}(${args}) { ${body} }`;
    }).join("\n");
  }
  return {generate,groups,ops,presets,domains,backends,indent,methods};
})();
if (typeof module !== "undefined") module.exports = DS;
