"use strict";
((DS) => {
  DS.backends.blocks = ({name,f}) => {
    const lr = "int l, int r", lrx = lr+", T x";
    const cut = f.insert || f.erase || f.reverse || f.rotate;
    const value = f.apply ? "x+delta" : "x";
    const at = f.reverse?"rev ? len()-1-i : i":"i";
    const defs = {
      get:["T","int i","for (auto& b : t) { if (i < b.len()) return b.at(i); i -= b.len(); } std::terminate();"],
      insert:["void","int i, T x","int p = split(i); t.insert(t.begin()+p,Block({x})); ++n; pack();"],
      erase:["void","int i","int p = split(i); split(i+1); t.erase(t.begin()+p); --n; pack();"],
      reverse:["void",lr,`
    if (r-l < 2) return;
    int i = split(l), j = split(r);
    std::reverse(t.begin()+i,t.begin()+j);
    for (; i < j; ++i) t[i].rev ^= true;
    pack();
`],
      rotate:["void","int l, int m, int r",`
    if (l == m || m == r) return;
    int i = split(l), j = split(m), k = split(r);
    std::rotate(t.begin()+i,t.begin()+j,t.begin()+k); pack();
`],
      freq:["int",lrx+", T y","return x < y ? below(l,r,y)-below(l,r,x) : 0;"],
      less:["int",lrx,"return below(l,r,x);"],
      kth:["T",lr+", int k",`
    std::vector<T> edges;
    std::vector<const Block*> whole;
    T low = LLONG_MAX, high = LLONG_MIN;
    visit(l,r,[&](Block& b,int i,int j) {
        if (i == 0 && j == b.len()) {
            whole.push_back(&b);
            low = std::min(low,b.sorted(0)); high = std::max(high,b.sorted(j-1));
        } else for (; i < j; ++i) edges.push_back(b.at(i));
    });
    if (whole.empty()) {
        std::nth_element(edges.begin(),edges.begin()+k,edges.end()); return edges[k];
    }
    if (edges.empty() && whole.size() == 1) return whole[0]->sorted(k);
    if (!edges.empty()) {
        std::sort(edges.begin(),edges.end());
        low = std::min(low,edges.front()); high = std::max(high,edges.back());
    }
    while (low < high) {
        T x = std::midpoint(low,high);
        int c = int(std::upper_bound(edges.begin(),edges.end(),x)-edges.begin());
        for (auto b : whole) {
            if (x >= b->sorted(b->len()-1)) c += b->len();
            else if (x >= b->sorted(0)) c += b->bound(x+1);
            if (c > k) break;
        }
        if (c > k) high = x;
        else low = x+1;
    }
    return low;
`]
    };
    for (const k of ["assign","apply","add","set"]) {
      const point = k==="add" || k==="set", plus = k==="apply" || k==="add";
      const full = plus ? "b.delta += x;" : "b.same = true; b.constant = x;"+(f.apply?" b.delta = 0;":"");
      defs[k] = ["void",point?"int p, T x":lrx,`
    visit(${point?"p,p+1":"l,r"},[&](Block& b,int i,int j) {
        ${point?"":`if (!i && j == b.len()) { ${full} return; }`}
        b.flush();
        for (; i < j; ++i) b.a[i] ${plus?"+=":"="} x;
        b.build();
    });
`];
    }
    const queries = {
      sum:["T","0","s += b.total();","s += v;"],
      min:["T","LLONG_MAX","s = std::min(s,b.sorted(0));","s = std::min(s,v);"],
      max:["T","LLONG_MIN","s = std::max(s,b.sorted(j-1));","s = std::max(s,v);"],
      count:["int","0","s += (x == LLONG_MAX ? j : b.bound(x+1))-b.bound(x);","s += v == x;"],
      below:["int","0","s += b.bound(x);","s += v < x;"],
      prev:["std::optional<T>","{}","int p = b.bound(x); if (p && (!s || *s < b.sorted(p-1))) s = b.sorted(p-1);","if (v < x && (!s || *s < v)) s = v;"],
      next:["std::optional<T>","{}","int p = b.bound(x); if (p < j && (!s || *s > b.sorted(p))) s = b.sorted(p);","if (v >= x && (!s || *s > v)) s = v;"]
    };
    for (const [k,[type,init,whole,one]] of Object.entries(queries)) {
      defs[k] = [type,type==="T"?lr:lrx,`
    ${type} s = ${init};
    visit(l,r,[&](Block& b,int i,int j) {
        if (!i && j == b.len()) { ${whole} }
        else for (; i < j; ++i) { T v = b.at(i); ${one} }
    });
    return s;
`];
    }
    return {preamble:"#include <numeric>\n#include <exception>\n",body:`static constexpr int B = 512;
struct Block {
    std::vector<T> a, ord;
    ${f.reverse?"bool rev = false;":""}
    ${f.assign?"bool same = false; T constant = 0;":""}
    ${f.apply?"T delta = 0;":""}
    ${f.sum?"T base = 0;":""}
    explicit Block(std::vector<T> v) : a(std::move(v)) { build(); }
    int len() const { return int(a.size()); }
    T val(T x) const { ${f.assign?"if (same) x = constant; ":""}return ${value}; }
    T at(int i) const { return val(a[${at}]); }
    T sorted(int i) const { return val(ord[i]); }
    int bound(T x) const {
        ${f.assign?"if (same) return sorted(0) < x ? len() : 0;":""}
        return int(std::lower_bound(ord.begin(),ord.end(),x,
            [&](T v,T y) { return ${f.apply?"v+delta":"v"} < y; }) - ord.begin());
    }
    ${f.sum?`T total() const {
        ${f.assign?"if (same) return sorted(0)*len();":""}
        return base${f.apply?" + delta*len()":""};
    }`:""}
    void build() {
        ord = a; std::sort(ord.begin(),ord.end());
        ${f.sum?"base = std::accumulate(a.begin(),a.end(),T(0));":""}
    }
    void flush() {
        ${f.reverse?"if (rev) { std::reverse(a.begin(),a.end()); rev = false; }":""}
        ${f.apply||f.assign?"for (auto& x : a) x = val(x);":""}
        ${f.assign?"same = false;":""} ${f.apply?"delta = 0;":""}
    }
};
std::vector<Block> t;
int n;
${cut?`int split(int i) {
    for (int j = 0; j < int(t.size()); ++j) {
        if (!i) return j;
        auto& b = t[j];
        if (i >= b.len()) { i -= b.len(); continue; }
        b.flush();
        std::vector<T> tail(b.a.begin()+i,b.a.end());
        b.a.resize(i); b.build();
        t.insert(t.begin()+j+1,Block(std::move(tail)));
        return j+1;
    }
    return int(t.size());
}
// Adjacent blocks together contain more than B values after packing.
void pack() {
    for (int i = 1; i < int(t.size()); ) {
        auto& a = t[i-1]; auto& b = t[i];
        if (a.len()+b.len() > B) { ++i; continue; }
        a.flush(); b.flush();
        a.a.insert(a.a.end(),b.a.begin(),b.a.end()); a.build();
        t.erase(t.begin()+i);
    }
}
`:""}template<class F>
void visit(int l, int r, F fn) {
    if (l >= r) return;
    for (auto& b : t) {
        if (l < b.len()) fn(b,std::max(0,l),std::min(r,b.len()));
        l -= b.len(); r -= b.len();
        if (r <= 0) break;
    }
}
${f.less||f.freq?`int below(${lrx}) {${defs.below[2]}}\n`:""}public:
explicit ${name}(const std::vector<T>& a = {}) : n(int(a.size())) {
    for (int i = 0; i < n; i += B)
        t.emplace_back(std::vector<T>(a.begin()+i,a.begin()+std::min(i+B,n)));
}
int size() const { return n; }
${DS.methods(f,defs)}`.replace(/^ +\n/gm,"")};
  };
})(typeof module === "undefined" ? DS : require("./engine.js"));
