"use strict";
((DS) => {
  // The source is exported by Jekyll from the same documentation input as the search index.
  DS.backends.dynamic = DS.backends.wavelet = ({name,f,id,bits,domain,header}) => {
    const dyn = id==="dynamic";
    const signed = bits===32 || bits===64;
    const bias = signed?" ^ (U(1) << (W-1))":"";
    const moving = f.insert || f.erase;
    const raw = !dyn && f.get;
    const needK = f.kth || f.min || f.max || f.prev || f.next;
    const needLess = f.less || f.freq || f.prev || f.next;
    const lr = "int l, int r", lrx = lr+", T x";
    let preamble = "", totals = "";
    if (dyn) {
      if (!header?.includes("class DynamicWaveletMatrix")) throw Error("動的 WM のソースを読み込めません。再読み込みしてください。");
      preamble = "#ifndef EEZ_DS_WM_INCLUDED\n#define EEZ_DS_WM_INCLUDED\n"+
        header.replace("#pragma once","").replace("#define EEZ_WM_QUAD_INDEX 1","#define EEZ_WM_QUAD_INDEX 0")+
        "\n#endif\n\n";
      if (f.sum) {
        const aux = {sum:true,insert:f.insert,erase:f.erase,set:f.set || f.add};
        const sub = DS.backends[moving?"treap":"bit"]({name:"Totals",id:moving?"treap":"bit",f:aux});
        totals = "class Totals {\n"+DS.indent(sub.body)+"\n} totals;\n";
      }
    }
    const type = bits===64?"std::uint64_t":"std::uint32_t";
    const index = dyn?`eez::DynamicWaveletMatrix<U,W> wm;
static std::vector<U> convert(const std::vector<T>& a) {
    std::vector<U> v; v.reserve(a.size());
    for (T x : a) v.push_back(encode(x));
    return v;
}
`:`struct Data {
    std::vector<std::uint64_t> words;
    std::vector<int> pref;
    int mid;
    int rank(int i) const {
        int j = i >> 6;
        return pref[j] + std::popcount(words[j] & ((1ULL<<(i&63))-1));
    }
};
Data t[W];
int n;
${raw?"std::vector<T> values;\n":""}${f.sum?"std::vector<T> p;\n":""}`;
    const build = dyn ? `: ${f.sum?"totals(a), ":""}wm(convert(a)) {}` : `: n(int(a.size()))${raw?", values(a)":""} {
    ${f.sum?"p.resize(n+1); for (int i = 0; i < n; ++i) p[i+1] = p[i]+a[i];":""}
    std::vector<U> v(n), tmp(n);
    for (int i = 0; i < n; ++i) v[i] = encode(a[i]);
    for (int b = W-1; b >= 0; --b) {
        auto& d = t[b];
        int m = (n>>6)+1;
        d.words.resize(m); d.pref.resize(m+1);
        for (int i = 0; i < n; ++i)
            d.words[i>>6] |= std::uint64_t((v[i]>>b)&1) << (i&63);
        for (int i = 0; i < m; ++i) d.pref[i+1] = d.pref[i]+std::popcount(d.words[i]);
        d.mid = n-d.pref[m];
        if (!b) break;
        int pos[2] = {0,d.mid};
        for (U x : v) tmp[pos[(x>>b)&1]++] = x;
        v.swap(tmp);
    }
}`;
    const select = !needK?"":`T selectK(int l, int r, int k) const {
    ${dyn?"return decode(wm.kth_smallest(l,r,k));":`U x = 0;
    for (int b = W-1; b >= 0; --b) {
        const auto& d = t[b];
        int i = d.rank(l), j = d.rank(r), z = (r-l)-(j-i);
        if (k < z) { l -= i; r -= j; }
        else { k -= z; x |= U(1)<<b; l = d.mid+i; r = d.mid+j; }
    }
    return decode(x);`}
}
`;
    const ranks = ["lt","eq"].filter(k=>k==="lt"?needLess:f.count).map(k=>{
      const lt = k==="lt";
      return `int ${k}(int l, int r, T x) const {
    ${lt?"if (x <= lo) return 0;\n    if (x > hi) return r-l;":"if (x < lo || x > hi) return 0;"}
    ${dyn?`return wm.${lt?"range_freq":"count"}(l,r,encode(x));`:`U v = encode(x);
    ${lt?"int ans = 0;":""}
    for (int b = W-1; b >= 0 && l < r; --b) {
        const auto& d = t[b];
        int i = d.rank(l), j = d.rank(r);
        if ((v>>b)&1) {
            ${lt?"ans += (r-l)-(j-i);":""}
            l = d.mid+i; r = d.mid+j;
        } else { l -= i; r -= j; }
    }
    return ${lt?"ans":"r-l"};`}
}
`;
    }).join("");
    const sync = call=>f.sum?" totals."+call+";":"";
    const set = "wm.set(i,encode(x));"+sync("set(i,x)");
    const defs = {
      insert:["void","int i, T x","wm.insert(i,encode(x));"+sync("insert(i,x)")],
      erase:["void","int i","wm.erase(i);"+sync("erase(i)")],
      set:["void","int i, T x",set],add:["void","int i, T x","x += decode(wm.access(i)); "+set],
      get:["T","int i",dyn?"return decode(wm.access(i));":"return values[i];"],
      sum:["T",lr,dyn?"return totals.sum(l,r);":"return p[r]-p[l];"],
      min:["T",lr,"return l == r ? LLONG_MAX : selectK(l,r,0);"],
      max:["T",lr,"return l == r ? LLONG_MIN : selectK(l,r,r-l-1);"],
      kth:["T",lr+", int k","return selectK(l,r,k);"],
      count:["int",lrx,"return eq(l,r,x);"],less:["int",lrx,"return lt(l,r,x);"],
      freq:["int",lrx+", T y",dyn?"if (x >= y) return 0; if (x >= lo && y <= hi) return wm.range_freq(l,r,encode(x),encode(y)); return lt(l,r,y)-lt(l,r,x);":"return x < y ? lt(l,r,y)-lt(l,r,x) : 0;"],
      prev:["std::optional<T>",lrx,"int k = lt(l,r,x); if (!k) return {}; return selectK(l,r,k-1);"],
      next:["std::optional<T>",lrx,"int k = lt(l,r,x); if (k == r-l) return {}; return selectK(l,r,k);"]
    };
    return {preamble,body:`using U = ${type};
static constexpr int W = ${bits};
static constexpr T lo = ${domain[2]}, hi = ${domain[3]};
static U encode(T x) { assert(lo <= x && x <= hi); return U(x)${bias}; }
${needK || (dyn && (f.get || f.add))?`static T decode(U x) { return ${signed?`std::bit_cast<std::int${bits}_t>(x${bias})`:"x"}; }\n`:""}${totals}${index}${select}${ranks}public:
explicit ${name}(const std::vector<T>& a = {}) ${build}
int size() const { return ${dyn?"wm.size()":"n"}; }
${DS.methods(f,defs)}`};
  };
})(typeof module === "undefined" ? DS : require("./engine.js"));
