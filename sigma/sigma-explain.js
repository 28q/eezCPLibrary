(function (root) {
'use strict';

const MOD = 998244353n;
const PREFIX_LIMIT = 2 ** 21;
const QUERY_LIMIT = 1000000;
const I64_MAX = 9223372036854775807n;
const LABEL = {
  proved: '証明済み', conditional: '条件付きで正しい',
  guessed: '推測・未証明', unavailable: '手法を未検出',
};
const INPUT_DEPENDENT = '生成 C++ が実行時の入力に応じて切り替えます。';
const FP_DEPENDENT = '境界付近のため、生成 C++ の実行時に決まります。';
const NO_CODE = 'この出力に対応する手法は見つかっていません。';

function integer(value) {
  if (typeof value === 'bigint') return value;
  if (typeof value === 'number' && Number.isSafeInteger(value)) return BigInt(value);
  if (typeof value === 'string' && /^-?\d{1,20}$/.test(value.trim())) return BigInt(value.trim());
  return null;
}
function info(status, strategy = '', selection = '', conditions = '', cost = '', detail = '', method = '') {
  return {status, label: LABEL[status], strategy, selection, conditions, cost, detail, method};
}
function paddedLog(n) {
  let padded = 1, lg = 0;
  while (padded < n + 1) { padded *= 2; ++lg; }
  return [padded, Math.max(1, lg)];
}
function sampleEvidence(result) {
  const algebraicCheck=result.fast?.kind==='algebraic'?result.gf?.validation:null;
  const train = algebraicCheck?.train ?? result.search?.train ?? result.g?.train;
  const holdout = algebraicCheck?.holdout ?? result.search?.holdout ?? result.g?.holdout;
  return [
    Number.isInteger(train) && train > 0 ? '推定用 ' + train + ' 項。' : '',
    Number.isInteger(holdout) && holdout > 0 ? '推定に使わなかった ' + holdout + ' 項で検算。' : '',
    '有限個の一致は一般の入力に対する証明ではありません。',
  ].join('');
}
function fieldCoefficient(x) {
  const hasFraction = x && typeof x === 'object';
  const a = integer(hasFraction ? x.a : x), b = hasFraction ? integer(x.b) : 1n;
  if (a === null || b === null) return null;
  return {a: a % MOD, b: b % MOD};
}
function forN(n, branch) {
  return 'n = ' + n + ' では ' + branch + ' を使います。';
}
// Keep these rules in sync with fast-cpp.js. Describe the branch only when
// the snippet can actually reach it, not just when a UI preview exists.
function rational(plan, prefix, n, start, violation) {
  const F=root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null);
  let normalized;
  try{normalized=F.rationalData(plan);}catch(error){
    return {strategy:'有理型母関数から係数を求める',unavailable:true,
      selection:error.message+' この C++ は生成できません。',
      conditions:'分母の定数項を 1 にした有理型母関数の各係数を法 998244353 で表せること。'};
  }
  const {P,Q,taps}=normalized,degreeP=P.length-1,d=Q.length-1,s=taps.length;
  const k = n === null || violation ? null : n - start;
  if (!d) {
    const selection = violation || (!prefix && k !== null && k > BigInt(degreeP) ? 'この添字では係数は 0 です。' : '');
    return {strategy: '有限個の係数を直接参照', selection, cost: prefix ? 'O(出力項数)' : 'O(1)'};
  }
  if (!prefix && d === 1) return {
    strategy: '初期係数を参照し、以降は等比数列を累乗',
    selection: violation || (k === null ? INPUT_DEPENDENT : forN(n, k <= BigInt(degreeP) ? '埋め込み済みの初期係数' : '等比数列の累乗')),
    cost: '初期係数は O(1)、それ以降は O(log(n−START+2))。',
  };
  if (!prefix) {
    const cutoff = Math.max(1, Math.min(4096, Math.floor(12 * d * d / s)));
    return {
      strategy: '直接漸化式 / Bostan–Mori',
      selection: violation || (k === null ? INPUT_DEPENDENT : forN(n, k <= BigInt(cutoff) ? '直接漸化式' : 'Bostan–Mori')),
      cost: '直接法は O((n−START+1)(s+1))。Bostan–Mori は O(M(d) log(n−START+2))（分子次数も d 以下の場合）。s は非零のラグ数。',
      detail: '初期付近は漸化式を順に評価し、離れた添字は必要な係数だけを取り出します。',
    };
  }
  if (s <= 24) return {
    strategy: '非零の項だけを使う漸化式', selection: violation,
    cost: 'O((n−START+1)(s+1))（s は非零のラグ数、分子の初期化を除く）。',
  };
  let selection = violation || INPUT_DEPENDENT;
  if (k !== null) {
    const x = Number(k), [size, lg] = paddedLog(x);
    selection = forN(n, (x + 1) * Math.min(x, s) <= 8 * size * lg ? '直接漸化式' : 'FPS 逆数');
  }
  return {
    strategy: '直接漸化式 / FPS 逆数で列を展開', selection,
    cost: '非零のラグ数と、切り上げ後の変換サイズから概算します。',
    detail: '切り替えは処理量の目安に基づきます。実測時間の優劣を保証するものではありません。',
  };
}
function partition(n, start, prefix, violation) {
  let selection = violation || INPUT_DEPENDENT;
  if (n !== null && !violation) {
    const k = Number(prefix ? n - start : n), [size, lg] = paddedLog(k);
    const a = k * Math.sqrt(k), b = 38 * size * lg;
    selection = Math.abs(a - b) < 1e-6 ? FP_DEPENDENT : forN(n, a <= b ? '五角数漸化式' : 'FPS 逆数');
  }
  return {
    strategy: '五角数漸化式 / FPS 逆数',
    selection,
    cost: '五角数漸化式は O(N√N)、FPS 逆数は O(M(N))。N は展開する項数。',
    detail: 'どちらもオイラーの五角数定理に基づきます。単項出力でも、指定添字までの列を展開します。',
  };
}
function sequence(result, options, target) {
  const n = integer(options.n);
  if (target === 'direct' || target === 'recurrence') {
    const direct = target === 'direct', g = result.g;
    if ((direct && result.mode === 'samples') || (!direct && !g)) return info('unavailable', !direct && result.recurrenceNotice || NO_CODE);
    const C = root.SigmaCPP || (typeof require === 'function' ? require('./cpp.js') : null);
    const start = integer(result.start) ?? 0n, max = direct ? 256n : BigInt(C.exactRecurrenceEnd(result));
    const guessed = !direct && (!g.proven || result.mode === 'samples');
    const out = n !== null && (n < start || n > max);
    const pole = direct ? null : C.exactRecurrencePole(result)??integer(result.search?.recurrenceForecastPoles?.exact);
    const blocked = pole !== null && n !== null && n >= pole;
    return info(guessed ? 'guessed' : 'conditional',
      direct ? '入力式を直接評価' : '漸化式で直接計算',
      out ? 'この添字は生成 C++ の対応範囲外です。' : blocked ? 'n = '+pole+' の特異点を越えられません。' : '',
      start + ' ≤ n ≤ ' + max + '。厳密有理数。' + (direct ? '' : ' 漸化式の分母は非零。'+(pole!==null?' n = '+pole+' 以降は例外。':'')),
      '', guessed ? sampleEvidence(result) : (direct ? '' : g.certificate || ''));
  }
  const plan = result.fast;
  if (!plan) return info('unavailable', NO_CODE,result.algebraicNotice||'');
  if(result.mode==='samples'){
    const F=root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null);
    const fieldIssue=F?.sampleFieldIssue(result);
    if(fieldIssue)return {...info('unavailable','厳密有理数で検算に一致した候補',fieldIssue,'','',sampleEvidence(result)),label:'法のコード生成不可'};
  }
  if(plan.kind==='algebraic'){
    const F=root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null);
    const fieldIssue=F?.algebraicFieldIssue(result);
    if(fieldIssue)return {...info('unavailable','推定した代数的母関数',fieldIssue),label:'法のコード生成不可'};
  }
  const guessed = !plan.proven || result.mode === 'samples';
  const prefix = target === 'fast-prefix' || target === 'prefix';
  const start = integer(plan.start) ?? 0n;
  if (plan.kind === 'stride-recurrence') {
    if (prefix) return info('unavailable', '等間隔の部分列の列出力には対応していません。');
    const h=BigInt(plan.stride), off=n!==null&&(n<start||n>I64_MAX||(n-start)%h!==0n);
    const lead=fieldCoefficient(plan.Q[0]);
    const available=!!(lead?.a&&lead.b)&&plan.seeds.every(seed=>!!fieldCoefficient(seed)?.b);
    return info(available?'guessed':'unavailable','等間隔の部分列の定数係数漸化式',
      !available?'法の上で最高ラグまたは初期値を使用できません。':off?'この添字は推測の適用範囲外です。':'',
      'n = '+start+' + '+h+'k（k ≥ 0）、符号付き64 bit整数。ほかの添字は例外。',
      plan.nthComplexity,sampleEvidence(result),plan.method);
  }
  let limit = I64_MAX;
  if (prefix || !['rational', 'rational-values', 'polynomial', 'quasipolynomial', 'piecewise-polynomial', 'eventual-periodic', 'sparse-exponential-values', 'p-recursive'].includes(plan.kind)) limit = BigInt(PREFIX_LIMIT - 1);
  const field = BigInt(result.modulus??MOD);
  const linear = !!result.modulus && plan.kind==='p-recursive' && !!(root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null))?.constantFieldLags(result);
  if (plan.kind === 'p-recursive' && !prefix && !linear) limit = field===MOD ? MOD-1n : 2147483646n;
  const violation = (n !== null && (n < start || n > limit)) ? 'この添字は生成 C++ の対応範囲外です。' : '';
  let approach;
  if (plan.kind === 'rational') approach = rational(plan, prefix, n, start, violation);
  else if (plan.kind === 'rational-values') {
    const F=root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null);
    let domain;
    try{domain=F.rationalValueDomain(plan);}
    catch{domain=null;}
    const firstPole=domain?.firstPole??null,originPole=prefix&&firstPole===0n;
    const blocked=domain&&!violation&&n!==null&&(prefix&&firstPole!==null&&n>=firstPole||domain.poleAt(n));
    approach = {
      strategy: prefix ? '有理関数を Horner 法で評価し、一括逆元で列を計算' : '有理関数の分子と分母を Horner 法で評価',
      selection: !domain?'係数の分母が法 998244353 で 0 のため、C++ は生成できません。':
        domain.zero?'法 998244353 で分母が零多項式のため、C++ は生成できません。':
        originPole?'n = 0 で分母が法 998244353 で 0 のため、列の C++ は生成できません。単項出力を選んでください。':
        violation||(blocked?(prefix?'列に分母が 0 になる n = '+(firstPole??n)+' が含まれます。':'この添字では分母が法 998244353 で 0 です。'):''),
      conditions: '求める各添字で分母が法 998244353 で非零。失敗時は例外。'+
        (prefix&&firstPole!==null&&firstPole>0n?' この列は n < '+firstPole+' が必要。':''),
      cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'],
      unavailable:!domain||domain.zero||originPole,
    };
  }
  else if (plan.kind === 'partition') approach = partition(n, start, prefix, violation);
  else if (plan.kind === 'polynomial') approach = {
    strategy: '多項式に変形し Horner 法で評価', selection: violation,
    cost: prefix ? 'O((n−START+1)(d+1))（d は次数）。' : 'O(d+1)（d は次数）。',
  };
  else if (plan.kind === 'quasipolynomial') approach = {
    strategy: '剰余別の多項式を Horner 法で評価', selection: violation,
    cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'],
    conditions: '各係数の分母が法 998244353 で非零。',
  };
  else if (plan.kind === 'piecewise-polynomial') approach = {
    strategy: '切替添字の前後で多項式を選択し、Horner 法で評価',
    selection: violation || (n === null || prefix ? '' : forN(n, n < BigInt(plan.threshold) ? '切替前の多項式' : '切替後の多項式')),
    cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'],
    conditions: '各係数の分母が法 998244353 で非零。',
    detail: '推定点が切替位置の候補を決め、左右の未使用点で検算します。',
  };
  else if (plan.kind === 'eventual-periodic') approach = {
    strategy: '前置列または周期表を直接参照',
    selection: violation || (n === null || prefix ? '' : forN(n, n < BigInt(plan.begin) ? '前置列' : '周期表')),
    cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'],
    conditions: '前置列・周期表の値の分母が法 998244353 で非零。',
    detail: 'n = '+plan.begin+' から周期 '+plan.period+'。先頭の不規則部分と各剰余の値を訓練点だけから決定します。',
  };
  else if (plan.kind === 'sparse-exponential-values') approach = {
    strategy: prefix ? '各底の累乗を順に掛けて更新' : '固定底の累乗を繰り返し二乗法で求めて合計',
    selection: violation, cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'],
    conditions: '係数の分母が法 998244353 で非零。',
    detail: '連続していない訓練点から、事前に固定した底の組と係数だけを選びます。',
  };
  else if (plan.kind === 'p-recursive'){
    const pole=integer(result.search?.recurrenceForecastPoles?.modular);
    const bsgs=!prefix&&plan.order<=4&&field===MOD;
    approach = linear ? {
      strategy:prefix?'定数係数漸化式を順に計算':'初期値付近は直接計算、遠い添字は特性多項式による二分累乗',
      selection:violation, cost:plan[prefix?'prefixComplexity':'nthComplexity'],
      conditions:'最高次係数で一度正規化した定数係数を使用。'
    } : {
      strategy: bsgs ? '直接漸化式 / 多項式行列の BSGS' : '漸化式で順に計算',
      selection: violation || (pole!==null&&n!==null&&n>=pole?'n = '+pole+' の特異点を越えられません。':bsgs?INPUT_DEPENDENT:''),
      conditions: '漸化式評価時に法 '+field+' で分母が非零。'+(pole!==null?' n = '+pole+' 以降は例外。':''),
      cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'] || '',
    };
  }
  else approach = {
    strategy: plan.method || '母関数の係数列を展開', selection: violation,
    cost: plan[prefix ? 'prefixComplexity' : 'nthComplexity'] || '',
    detail: plan.avoidedModSingularity===undefined?'':'元の漸化式は法の上で n = '+plan.avoidedModSingularity+' の項を決められないため、別の証明済み系列計算を使用します。',
  };
  const conditions = [
    limit === I64_MAX ? (start ? start + ' ≤ n（signed 64-bit）' : '0 ≤ n（signed 64-bit）')
      : start + ' ≤ n < ' + (limit + 1n),
    '法 '+field, approach.conditions,
  ].filter(Boolean).join('。') + (approach.conditions ? '' : '。');
  return info(approach.unavailable ? 'unavailable' : guessed ? 'guessed' :
    limit !== I64_MAX || approach.conditions ? 'conditional' : 'proved',
    approach.strategy, approach.selection, conditions, approach.cost || '',
    [guessed ? sampleEvidence(result) : result.g?.proven && result.g?.certificate || '', approach.detail].filter(Boolean).join(' '),
    plan.method || '');
}

function readQueries(input, vars) {
  if (!Array.isArray(input)) return null;
  if (input.length > QUERY_LIMIT) return {error: 'クエリは 100 万件までです。'};
  const points = [];
  for (const row of input) {
    const values = Array.isArray(row) ? row : (row && typeof row === 'object' ? vars.map(v => row[v]) : []);
    if (values.length !== vars.length) return null;
    const coords = values.map(integer);
    if (coords.some(x => x === null)) return null;
    if (coords.some(x => x < 0n || x > 1000000000000n)) return {error: 'クエリの各添字は 0〜10¹² です。'};
    points.push(coords.map(Number));
  }
  return {points};
}
function distinct(points, length, nIndex, mIndex) {
  if (length === null) return INPUT_DEPENDENT;
  if (length < 1n || length >= BigInt(PREFIX_LIMIT)) return 'この配列長は生成 C++ の対応範囲外です。';
  let work = 0;
  for (const row of points) {
    const l = row[nIndex], r = row[mIndex];
    if (l > r || r >= Number(length)) return '配列区間は 0 ≤ 左端 ≤ 右端 < 配列長 が必要です。';
    work += r - l + 1;
  }
  return '表示中のクエリでは ' + (work <= Math.max(64, Math.floor(Number(length) / 2))
    ? '各区間内の整列' : 'オフライン Fenwick 木') + ' を使います。';
}
function stirling(rows) {
  const byN = new Map();
  let maxColumn = 0;
  for (const [n, k] of rows) {
    if (k === n || k > n || k <= 1) continue;
    byN.set(n, Math.max(k, byN.get(n) || 0));
    maxColumn = Math.max(maxColumn, k);
  }
  if (!byN.size) return '表示中のクエリはすべて境界値だけで答えられます。';
  if (maxColumn >= PREFIX_LIMIT) return 'この最大列は生成 C++ の前計算上限を超えます。';
  const groups = [...byN].sort((a, b) => a[0] - b[0]);
  let cut = 0, width = 0, conv = 0, bestSaving = 0;
  // Match the generated auto-stirling2's best complete prefix of rows.
  // The generator uses long double; do not claim a particular split near a tie.
  for (const [i, [n, k]] of groups.entries()) {
    width = Math.max(width, k);
    const dp = (n + 1) * (width + 1);
    if (dp > 30000000) break; // Later prefixes are at least as large.
    conv += (k + 1) * (8 * (2 + Math.log2(k + 1)) + 2 * Math.log2(n + 1));
    const saving = conv - dp;
    if (Math.abs(saving - bestSaving) <= Math.max(dp, conv, bestSaving) * 1e-9) return FP_DEPENDENT;
    if (saving > bestSaving) { bestSaving = saving; cut = i + 1; }
  }
  const route = cut === 0 ? '行ごとの畳み込み'
    : cut === groups.length ? '行を共有する DP'
    : 'n ≤ ' + groups[cut - 1][0] + ' の行は DP、残りは行ごとの畳み込み';
  return '表示中のクエリでは、境界値を除き ' + route + ' を使う見込みです。';
}
function queries(result, options, target) {
  const Q = root.SigmaQueryCPP || (typeof require === 'function' ? require('./query-cpp.js') : null);
  const id = options.planId;
  const plan = Q?.resolvePlan?.(result, id) || (result.choices || []).find(p => !id || id === 'auto' || p.id === id);
  if (!plan) return info('unavailable', NO_CODE);
  const grid = target === 'grid';
  if (grid && Q?.supportsGrid?.(plan) === false)
    return info('unavailable', plan.name, 'この手法は矩形全表を出力できません。');
  const vars = result.variables || ['n', 'm'];
  const observed = grid ? null : readQueries(options.queries ?? result.queries, vars);
  let selection = observed?.error || '';
  if (!selection && grid && Array.isArray(options.upperBounds) && options.upperBounds.length === vars.length) {
    const bounds = options.upperBounds.map(integer);
    if (bounds.every(x => x !== null)) {
      let cells = 1n;
      for (const x of bounds) {
        if (x < 0n || x >= BigInt(QUERY_LIMIT)) { cells = 0n; break; }
        cells *= x + 1n;
        if (cells > BigInt(QUERY_LIMIT)) break;
      }
      if (!cells || cells > BigInt(QUERY_LIMIT)) selection = '矩形全表は非負の上限を指定し、全体で 100 万セルまでです。';
      // Never let a preview enumerate a potentially large grid just to
      // estimate a branch.
    }
  }
  if (!selection && observed?.points.length === 0) selection = 'クエリが空のため計算は不要です。';
  else if (!selection && ['auto-distinct', 'auto-stirling2'].includes(plan.id)) {
    const ni = vars.indexOf('n'), mi = vars.indexOf('m');
    if (!observed?.points || ni < 0 || mi < 0) selection = INPUT_DEPENDENT;
    else if (plan.id === 'auto-distinct') selection = distinct(observed.points, integer(options.dataLength ?? result.dataLength), ni, mi);
    else selection = stirling(observed.points.map(row => [row[ni], row[mi]]));
  }
  const guessed = plan.proven === false;
  return info(guessed ? 'guessed' : 'conditional', plan.name, selection,
    plan.condition || '各添字は 0〜10¹²。クエリは 100 万件まで。', plan.cost || '',
    guessed ? sampleEvidence(result) : plan.derivation || plan.definition || '', plan.name);
}
function explain(result, options = {}) {
  if (!result) return info('unavailable', NO_CODE);
  const target = options.target || options.mode || (result.mode === 'queries' ? 'queries' : 'fast-nth');
  return result.mode === 'queries' || target === 'queries' || target === 'grid' ?
    queries(result, options, target) : sequence(result, options, target);
}
root.SigmaExplain = {explain};
if (typeof module !== 'undefined') module.exports = root.SigmaExplain;
})(typeof globalThis !== 'undefined' ? globalThis : this);
