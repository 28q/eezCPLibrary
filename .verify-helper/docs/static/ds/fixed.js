"use strict";
((DS) => {
  const {backends,methods} = DS;
  const lr = "int l, int r", lrx = lr+", T x", ix = "int i, T x";
  const read = expr => ["T","int i","return "+expr+";"];
  const query = expr => ["T",lr,"return "+expr+";"];
  const update = body => ["void",ix,body];
  const range = body => ["void",lrx,body];

  backends.array = ({name,f}) => ({body:`std::vector<T> a;
public:
explicit ${name}(std::vector<T> v = {}) : a(std::move(v)) {}
int size() const { return int(a.size()); }
${methods(f,{
    insert:update("a.insert(a.begin()+i, x);"),
    erase:["void","int i","a.erase(a.begin()+i);"],
    reverse:["void",lr,"std::reverse(a.begin()+l, a.begin()+r);"],
    rotate:["void","int l, int m, int r","std::rotate(a.begin()+l, a.begin()+m, a.begin()+r);"],
    get:read("a[i]"), set:update("a[i] = x;"), add:update("a[i] += x;"),
    apply:range("for (; l < r; ++l) a[l] += x;"),
    assign:range("std::fill(a.begin()+l, a.begin()+r, x);"),
    sum:["T",lr,"T s = 0; for (; l < r; ++l) s += a[l]; return s;"],
    min:query("l == r ? LLONG_MAX : *std::min_element(a.begin()+l, a.begin()+r)"),
    max:query("l == r ? LLONG_MIN : *std::max_element(a.begin()+l, a.begin()+r)"),
    kth:["T",lr+", int k","std::vector<T> b(a.begin()+l,a.begin()+r); std::nth_element(b.begin(),b.begin()+k,b.end()); return b[k];"],
    count:["int",lrx,"return int(std::count(a.begin()+l,a.begin()+r,x));"],
    less:["int",lrx,"int s = 0; for (; l < r; ++l) s += a[l] < x; return s;"],
    freq:["int",lrx+", T y","int s = 0; for (; l < r; ++l) s += (x <= a[l] && a[l] < y); return s;"],
    ...Object.fromEntries(["prev","next"].map((k,j)=>[k,["std::optional<T>",lrx,
      `std::optional<T> ans; for (; l < r; ++l) if (a[l] ${j?">=":"<"} x && (!ans || a[l] ${j?"<":">"} *ans)) ans = a[l]; return ans;`]]))
  })}`});

  backends.prefix = backends.sparse = ({name,f}) => {
    const keys = ["min","max"].filter(k=>f[k]);
    const base = keys[0] || "p";
    const table = keys.map(k=>`    ${k}Table.push_back(a);
    for (int d = 1; d <= n/2; d <<= 1) {
        const auto& from = ${k}Table.back();
        std::vector<T> row(n-2*d+1);
        for (int i = 0; i <= n-2*d; ++i) row[i] = std::${k}(from[i], from[i+d]);
        ${k}Table.push_back(std::move(row));
    }`).join("\n");
    return {body:`int n;
${f.sum ? "std::vector<T> p;\n" : ""}${keys.map(k=>`std::vector<std::vector<T>> ${k}Table;`).join("\n")}
public:
explicit ${name}(const std::vector<T>& a = {}) : n(int(a.size())) {
${f.sum ? "    p.resize(n+1);\n    for (int i = 0; i < n; ++i) p[i+1] = p[i] + a[i];\n" : ""}${table}
}
int size() const { return n; }
${methods(f,{
      get:read(keys.length ? base+"Table[0][i]" : "p[i+1]-p[i]"),sum:query("p[r]-p[l]"),
      ...Object.fromEntries(keys.map(k=>[k,["T",lr,`
    if (l == r) return LLONG_${k==="min"?"MAX":"MIN"};
    int d = std::bit_width(unsigned(r-l))-1;
    return std::${k}(${k}Table[d][l], ${k}Table[d][r-(1<<d)]);
`]]))
    })}`};
  };

  backends.bit = backends.diff = ({name,f,id}) => {
    const diff = id === "diff", weighted = diff && f.sum;
    const keep = !diff && (f.set || f.get);
    const v = diff ? "__int128" : "T";
    const shift = diff ? "change(i,x); change(i+1,-wide(x));" : "change(i,x);";
    return {body:`using wide = ${v};
int n;
${keep?"std::vector<T> a;\n":""}${weighted?"struct Data { wide d = 0, w = 0; };\nstd::vector<Data> bit;":"std::vector<wide> bit;"}
void change(int i, wide x) {
${weighted?"    wide w = i*x;\n":""}    for (++i; i <= n; i += i & -i) {
        ${weighted?"bit[i].d += x; bit[i].w += w;":"bit[i] += x;"}
    }
}
${diff && !(f.get || f.set) ? "" : diff ? `T point(int i) const {
    wide s = 0;
    for (++i; i; i &= i-1) s += bit[i]${weighted?".d":""};
    return T(s);
}
` : ""}${f.sum ? `wide prefix(int r) const {
    wide s = 0${weighted?", w = 0":""};
    for (int i = r; i; i &= i-1) {
        ${weighted?"s += bit[i].d; w += bit[i].w;":"s += bit[i];"}
    }
    return ${weighted?"s*r - w":"s"};
}
` : ""}public:
explicit ${name}(const std::vector<T>& v = {}) : n(int(v.size())), ${keep?"a(v), ":""}bit(n+1) {
    for (int i = 1; i <= n; ++i) {
        int j = i + (i & -i);
        wide x = wide(v[i-1])${diff?" - (i > 1 ? v[i-2] : 0)":""};
        ${weighted?`bit[i].d += x; bit[i].w += x*(i-1);
        if (j <= n) { bit[j].d += bit[i].d; bit[j].w += bit[i].w; }`:`bit[i] += x;
        if (j <= n) bit[j] += bit[i];`}
    }
}
int size() const { return n; }
${methods(f,{
      get:read(diff?"point(i)":"a[i]"),sum:query("T(prefix(r)-prefix(l))"),
      set:update(diff?"wide d = wide(x)-point(i); change(i,d); change(i+1,-d);":"change(i,x-a[i]); a[i] = x;"),
      add:update((keep?"a[i] += x; ":"")+shift),
      apply:range("change(l,x); change(r,-wide(x));")
    })}`};
  };

  backends.segment = ({name,f}) => {
    const fields = ["min","max","sum"].filter(k=>f[k]);
    const merge = k=>k==="sum"?"a.sum + b.sum":`std::${k}(a.${k}, b.${k})`;
    const first = fields[0];
    return {body:`struct Data { ${fields.map(k=>`T ${k} = ${({min:"LLONG_MAX",max:"LLONG_MIN",sum:0})[k]};`).join(" ")} };
int n;
std::vector<Data> t;
static Data join(Data a, Data b) { return {${fields.map(merge).join(", ")}}; }
void put(int i, T x) {
    t[i += n] = {${fields.map(()=>"x").join(", ")}};
    while (i >>= 1) t[i] = join(t[i*2], t[i*2+1]);
}
Data fold(int l, int r) const {
    Data a;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
        if (l & 1) a = join(a, t[l++]);
        if (r & 1) a = join(a, t[--r]);
    }
    return a;
}
public:
explicit ${name}(const std::vector<T>& a = {}) : n(int(a.size())), t(2*n) {
    for (int i = 0; i < n; ++i) t[i+n] = {${fields.map(()=>"a[i]").join(", ")}};
    for (int i = n-1; i > 0; --i) t[i] = join(t[2*i], t[2*i+1]);
}
int size() const { return n; }
${methods(f,{
      get:read("t[n+i]."+first),set:update("put(i,x);"),add:update(`put(i,t[n+i].${first}+x);`),
      ...Object.fromEntries(fields.map(k=>[k,query("fold(l,r)."+k)]))
    })}`};
  };
})(typeof module === "undefined" ? DS : require("./engine.js"));
