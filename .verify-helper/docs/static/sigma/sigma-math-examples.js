(function (root) {
'use strict';

const kinds = {
  all:'すべて', sequence:'数列・多項式', combinatorics:'組合せ',
  number:'整数・区間', array:'配列', other:'その他'
};
// Extras are keyed by label so the order of app.js presets can change.
// New presets still appear and can be searched by name and input formula.
const details = new Map([
  ['固定点を指定した順列の包除和',['combinatorics','rencontres 固定点 完全順列 derangement permutation inclusion exclusion','n 要素の順列で、元の位置に残る要素がちょうど k 個であるものを数える。']],
  ['降下数別の順列数（Eulerian 数）',['combinatorics','Eulerian オイラー数 降下数 順列 permutation descent Eulerian polynomial','長さ n の順列で、隣り合う値が減少する箇所が k 個のものを数える。']],
  ['完全 p 分木の順序森（Raney 数）',['combinatorics','Raney Fuss Catalan 一般化カタラン 多分木 木 森 forest','内部頂点がそれぞれ p 個の順序付きの子を持つ木を r 本並べる。内部頂点の合計が n 個となる順序森の個数を求める。']],
  ['順序森の畳み込み',['combinatorics','Raney Fuss Catalan 順序木 森 畳み込み convolution','完全3分木を2本と3本に分けて、内部頂点が合計 n 個となる森を数える。全範囲を足す代わりに、根を5本まとめて数える。']],
  ['山の個数を指定した Dyck 路',['combinatorics','Narayana ナラヤナ 括弧列 カタラン 山 峰 ピーク peak','2n 歩の ±1 の歩道が高さ0から出発し、負の高さに下りず高さ0へ戻る。上りの直後に下りが来る位置が k 個の歩道の個数を求める。']],
  ['使えるサイズを指定した順序付き分割',['combinatorics','ordered composition 分割 足し算 合計 有理母関数 タイル','1・3・4 のいずれかを各項に使う整数列で、合計が n になる列の個数を求める。項数は任意で、並び順が異なる列は区別する。']],
  ['印付き部分集合の区間和',['combinatorics','入れ子 部分集合 マーク 包含 二項係数 marked subset absorption binomial','n 要素の集合から大きさが l〜r の部分集合を選び、その中のちょうど m 要素に印を付ける。選び方の総数を求める。']],
  ['中央三項係数（±1・0 の歩道）',['combinatorics','central trinomial coefficient 三項係数 散歩 歩道 一次元 歩数','位置 0 から出発し、各ステップで −1・0・+1 のいずれかを選ぶ。n 歩後に位置 0 に戻る列の個数を求める。']],
  ['中央 Delannoy 数（等比重み付き二項二乗和）',['combinatorics','デラノイ 格子経路 二項二乗 geometric weight diagonal lattice paths','右・上・右上に1歩ずつ進んで (0,0) から (n,n) に至る経路の個数を求める。']],
  ['重み付き二項和',['combinatorics','二項係数べき重み モーメント binomial moments','二項係数を添字の3乗で重みづけし、0 から n までの和を求める。']],
  ['シフト付きVandermonde',['combinatorics','ヴァンデルモンド バンデルモンド 二項係数 畳み込み','添字をずらした2つの二項係数の積を足し合わせる。']],
  ['階乗の望遠鏡和',['sequence','階乗 テレスコーピング telescoping','各項を隣り合う階乗の差に変形し、0 から n までの和を求める。']],
  ['多項式×等比数列',['sequence','等比 幾何級数 geometric','k² × 3ᵏ を 0 から n まで足し合わせる。']],
  ['gcdの二重和',['number','最大公約数 二重和 totient 約数','1 ≤ i ≤ n、1 ≤ j ≤ m の各組について最大公約数を求め、その和を取る。']],
  ['48未知係数の探索',['sequence','漸化式 多項式 係数 推測','(n+1)²³ の値から、次数23・階数1の漸化式候補を探索する。']],
  ['床・天井関数の混合モーメント',['number','floor_sum 床和 天井 切り捨て 重み付き mixed moments','閉区間 [l,r] の整数 k ごとに ⌊(ak+b)/d⌋² に k+1 を掛け、すべて足し合わせる。']],
  ['長方形と斜めの境界の格子点',['number','格子点 半平面 長方形 有理数 floor_sum half-plane lattice clipping','長方形 [-l,r]×[-d,u] に含まれ、不等式 a·y≤b·x+c を満たす整数点の個数を求める。']],
  ['長方形内のマンハッタン距離付き格子点',['number','格子点 長方形 ひし形 マンハッタン diamond Manhattan distance clipping','長方形 [-l,h]×[-d,u] に含まれ、(a,b) からのマンハッタン距離が r 以下の整数点の個数を求める。']],
  ['区間どうしの二重和・重なり',['number','区間 重なり 交差 共通部分 距離 絶対値 overlap pairwise distance','0 ≤ i ≤ n、0 ≤ j ≤ m の整数の組ごとに、閉区間 [i,i+a] と [j,j+b] の共通部分に含まれる整数の個数を2乗し、すべて足し合わせる。']],
  ['周期付きの区間積',['number','周期 剰余 積 二分累乗 区間積 periodic product','閉区間 [l,r] の各 k で、(a−3(k mod 2))²/2 を求め、その積を計算する。']],
  ['多項式指数の区間積',['number','累乗 指数 積 区間積 power product','閉区間 [l,r] の各 k で (a−1)^(k²+1) を求め、その積を計算する。']],
  ['有理母関数の離散クエリ',['sequence','有理母関数 離散クエリ フィボナッチ リュカ 畳み込み bostan mori','固定間隔・固定ずらしのフィボナッチ列とリュカ列の畳み込みを、指定した添字だけで求める。']],
  ['符号付き floor_sum',['number','床和 floor sum 切り捨て','各 k で (a×k+b)/d を切り捨て、1 から n までの和を求める。d は正整数。']],
  ['変数底の多項式×等比和',['sequence','等比 幾何級数 geometric','a を底とする等比項を多項式で重みづけし、l から r までの和を求める。']],
  ['間引き Fibonacci の重み付き和',['sequence','フィボナッチ fibonacci べき重み','フィボナッチ数を添字 3k+2 で取り出し、k² で重みづけした和を求める。']],
  ['Catalan の部分畳み込み',['combinatorics','カタラン catalan convolution','カタラン数の積 C(k)×C(n−k) を 0 から m まで足し合わせる。']],
  ['商の区間分割・べき重み',['number','商 床和 floor sum quotient','⌊n/k⌋² を k² で重みづけし、1 から m までの和を求める。']],
  ['配列の添字重み付き区間和',['array','累積和 部分和 prefix sum range','配列の閉区間 [l,r] を取り、左端からの1始まりの番号の2乗を重みとして和を取る。']],
  ['二項係数の重み付き部分和',['combinatorics','二項係数 部分和 重み モーメント binomial','二項係数に (k²+1)×2ᵏ を掛け、l から r まで足し合わせる。']],
  ['区間が空になる二重和',['number','格子点 二重和 空区間 affine','0 ≤ i ≤ n、2i ≤ j ≤ m+i を満たす整数の組 (i,j) の個数を求める。']],
  ['周期付き多項式の区間和',['number','周期 余り mod periodic','k を7で割った余りに (k+1)² を掛け、l から r まで足し合わせる。']],
  ['等差数列の桁和',['number','桁和 各桁 桁数 進法 2進 10進 digit_sum digit_count radix floor_sum','−l ≤ i ≤ r の各整数 i について、|ai+c| の b 進表記の桁和を足す（2 ≤ b ≤ 36）。指定の桁 d の出現回数を足す場合は digit_count(ai+c,b,d) を使う（0 ≤ d < b）。']],
  ['入力指数のべき和',['sequence','べき和 冪和 累乗和 変数指数 周期・補間 アフィン affine power sum variable exponent','−l ≤ i ≤ r の各整数 i について (ai+c)ᵉ を足す。指数 e はクエリごとに指定する非負整数で、0⁰ = 1 とする。']],
  ['有理直線の帯の格子点',['number','有理一次式 格子点 整数点 帯状領域 上下境界 二本の直線 rational strip lattice points floor_sum','長方形 [−l,r]×[−d,u] のうち、(x−1)/(a+1) ≤ y ≤ (2x+2)/(b+1) を満たす整数点 (x,y) の個数を求める。a,b ≥ 0 なので分母は正。境界上の点も数える。']],
  ['滞在・移動の重み付き歩道',['combinatorics','滞在 移動 重み付き 歩道 高さ制限 二項変換 特性多項式 遷移行列 weighted stay move walk bounded_walk','高さ 0～2 を出ずに、a から b まで n 歩で進む。各歩の重みは、同じ高さに留まるなら s、±1 移動するなら t。経路ごとの重みの積を合計する。s = t = 1 なら滞在を含めた経路数、s = 0, t = 1 なら通常の ±1 歩道の経路数になる。']]
]);

const normalized = value => String(value).normalize('NFKC').toLowerCase()
  .replace(/[ァ-ヶ]/g, c=>String.fromCharCode(c.charCodeAt(0)-0x60))
  .replace(/_/g,' ');
function catalog(rows) {
  return rows.map(([title,source,mode,input])=>{
    const [kind,aliases,description] = details.get(title)||['other','',''];
    const inputLabel=mode==='queries'?'複数変数のクエリ':'数列';
    return {title,source,mode,input,kind,inputLabel,description,
      search:normalized([title,source,kinds[kind],aliases,description,inputLabel].join(' '))};
  });
}
function filter(items, search, kind='all') {
  const tokens=normalized(search).split(/\s+/u).filter(Boolean);
  return items.filter(x=>(kind==='all'||x.kind===kind)&&tokens.every(t=>x.search.includes(t)));
}

function mount(panel, rows, {renderMath,apply}) {
  const doc=panel.ownerDocument, el=id=>doc.getElementById('sigma-example-'+id);
  const items=catalog(rows), search=el('search'), list=el('list');
  let kind='all', matches=[], selected=null;
  const categories=Object.entries(kinds).filter(([key])=>key==='all'||items.some(x=>x.kind===key));
  for(const [key,label] of categories){
    const button=doc.createElement('button');
    button.type='button'; button.className='secondary'; button.textContent=label;
    button.addEventListener('click',()=>{
      kind=key;
      for(const btn of el('categories').querySelectorAll('button'))btn.setAttribute('aria-pressed',String(btn===button));
      render();
    });
    button.setAttribute('aria-pressed',String(key===kind));
    el('categories').append(button);
  }
  function select(item) {
    selected=item;
    for(const [i,button] of Array.from(list.querySelectorAll('button')).entries())
      button.setAttribute('aria-pressed',String(matches[i]===item));
    el('preview').hidden=!item;
    el('placeholder').hidden=!!item;
    if(!item)return;
    el('title').textContent=item.title+' · '+item.inputLabel;
    el('description').textContent=item.description;
    el('description').hidden=!item.description;
    el('code').textContent=item.source;
    el('math').textContent='';
    // Reuse the editor's escaping renderer; plain source remains if a preset
    // uses syntax not available in this version of the browser bundle.
    try{el('math').innerHTML=renderMath(item.source);}catch{}
    el('input').textContent=item.mode==='queries'
      ? (item.input?.array?'検算用のクエリと配列を付属。':'検算用のクエリを付属。')
      : (item.input==='modular'?'階数・次数を固定した探索設定を付属。':'n = 0 からの数列を計算します。');
  }
  function render() {
    matches=filter(items,search.value,kind);
    el('count').textContent=matches.length?matches.length+'件 / '+items.length+'件':'条件に合う例はありません。';
    list.replaceChildren();
    for(const item of matches){
      const row=doc.createElement('li'), button=doc.createElement('button'), type=doc.createElement('span');
      button.type='button'; button.className='secondary'; type.textContent=item.inputLabel;
      button.setAttribute('aria-controls','sigma-example-preview');
      button.append(item.title,type);button.addEventListener('click',()=>select(item));
      row.append(button);list.append(row);
    }
    list.hidden=!matches.length;
    select(matches.includes(selected)?selected:null);
  }
  search.addEventListener('input',render);
  search.addEventListener('keydown',event=>{
    if(event.isComposing||event.keyCode===229)return;
    if(event.key!=='ArrowDown')return;
    const first=list.querySelector('button');
    if(first){event.preventDefault();first.focus();}
  });
  el('apply').addEventListener('click',()=>{
    if(!selected)return;
    panel.open=false;
    apply(selected);
  });
  render();
}

const api={catalog,filter,mount};
if(typeof module!=='undefined')module.exports=api;
root.SigmaMathExamples=api;
})(typeof globalThis!=='undefined'?globalThis:this);
