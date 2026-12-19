"use strict";
((DS) => {
  DS.backends.lazy = DS.backends.treap = ({name,f,id}) => {
    const seq = id === "treap", lazy = f.apply || f.assign;
    const fields = ["sum","min","max"].filter(k=>f[k]);
    if (!seq && !fields.length) fields.push("min");
    const agg = fields.length;
    const neutral = {sum:"0",min:"LLONG_MAX",max:"LLONG_MIN"};
    const lr = "int l, int r", start = seq?"root,":"1,0,n,";
    const defs = {
      insert:["void","int i, T x","int u = make(x); auto [a,b] = split(root,i); root = join(join(a,u),b);"],
      erase:["void","int i","root = removeAt(root,i);"],
      reverse:["void",lr,"if (r-l > 1) { auto [a,b] = split(root,l); auto [c,d] = split(b,r-l); flip(c); root = join(a,join(c,d)); }"],
      rotate:["void","int l, int m, int r",`
    if (l == m || m == r) return;
    auto [a,b] = split(root,l);
    auto [c,d] = split(b,m-l);
    auto [e,g] = split(d,r-m);
    root = join(join(a,e),join(c,g));
`],
      get:["T","int i",seq?"return t[locate(i)].v;":`return fold(1,0,n,i,i+1).${fields[0]};`]
    };
    for (const k of ["assign","apply","set","add"]) {
      const point = k==="set" || k==="add";
      const call = `change<${k==="set" || k==="assign"}>(${start}${point?"i,i+1":"l,r"},x);`;
      defs[k] = ["void",point?"int i, T x":lr+", T x",point?call:"if (l < r) "+call];
    }
    for (const k of fields) defs[k] = ["T",lr,`return l == r ? ${neutral[k]} : fold(${start}l,r).${k};`];
    const data = !agg?"":`struct Data { ${fields.map(k=>`T ${k} = ${neutral[k]};`).join(" ")} };
static Data merge(Data a, Data b) {
    return {${fields.map(k=>k==="sum"?"a.sum+b.sum":`std::${k}(a.${k},b.${k})`).join(", ")}};
}
static Data leaf(T x) { return {${fields.map(()=>"x").join(", ")}}; }
`;
    const nodes = `${data}struct Node${agg?" : Data":""} {
${seq?`    T v = 0;
    int left = 0, right = 0, len = 1;
    unsigned priority = 0;
`:""}${lazy?"    T tag = 0;\n":""}${f.assign?"    bool has = false;\n":""}${f.reverse?"    bool rev = false;\n":""}};
std::vector<Node> t;
${seq?`int root = 0;
${f.erase && f.insert?"int freeHead = 0;\n":""}unsigned seed = 2463534242u;
int make(T x) {
    int u;
    ${f.erase && f.insert?`if (freeHead) {
        u = freeHead; freeHead = t[u].left; t[u] = Node{};
    } else `:""}{ u = int(t.size()); t.emplace_back(); }
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    t[u].priority = seed; t[u].v = x;
    ${agg?"static_cast<Data&>(t[u]) = leaf(x);":""}
    return u;
}
void pull(int u) {
    auto& a = t[u];
    a.len = 1 + t[a.left].len + t[a.right].len;
    ${agg?"static_cast<Data&>(a) = merge(merge(t[a.left],leaf(a.v)),t[a.right]);":""}
}
${f.reverse?`void flip(int u) {
    if (!u) return;
    auto& a = t[u]; std::swap(a.left,a.right); a.rev ^= true;
}
`:""}`:`int n;
void pull(int u) { static_cast<Data&>(t[u]) = merge(t[2*u],t[2*u+1]); }
void build(int u, int l, int r, const std::vector<T>& a) {
    if (r-l == 1) { static_cast<Data&>(t[u]) = leaf(a[l]); return; }
    int m = (l+r)/2;
    build(2*u,l,m,a); build(2*u+1,m,r,a); pull(u);
}
`}`;
    const tags = `${lazy?`template<bool overwrite>
void mark(int u, ${seq?"":"int len, "}T x) {
    ${seq?"if (!u) return;":""}
    auto& a = t[u];
    ${seq?"a.v = overwrite ? x : a.v+x;":""}
    ${fields.map(k=>`a.${k} = (overwrite ? 0 : a.${k}) + x${k==="sum"?(seq?"*a.len":"*len"):""};`).join("\n    ")}
    a.tag = overwrite ? x : a.tag+x;
    ${f.assign?"if (overwrite) a.has = true;":""}
}
`:""}void push(int u${seq?"":", int l, int r"}) {
    ${lazy || f.reverse?"auto& a = t[u];":""}
    ${!seq?"int m = (l+r)/2;":""}
    ${f.reverse?"if (a.rev) { flip(a.left); flip(a.right); a.rev = false; }":""}
    ${["assign","apply"].filter(k=>f[k]).map(k=>`if (${k==="assign"?"a.has":"a.tag"}) {
        mark<${k==="assign"}>(${seq?"a.left":"2*u,m-l"},a.tag);
        mark<${k==="assign"}>(${seq?"a.right":"2*u+1,r-m"},a.tag);
        a.tag = 0; ${k==="assign"?"a.has = false;":""}
    }`).join(" else ")}
}
`;
    const edit = !seq ? "" : `${f.insert||f.reverse||f.rotate?`std::pair<int,int> split(int u, int k) {
    if (!k) return {0,u};
    if (k == t[u].len) return {u,0};
    push(u);
    auto& a = t[u];
    int m = t[a.left].len;
    if (k <= m) {
        auto [x,y] = split(a.left,k); a.left = y; pull(u); return {x,u};
    }
    auto [x,y] = split(a.right,k-m-1); a.right = x; pull(u); return {u,y};
}
`:""}int join(int x, int y) {
    if (!x || !y) return x+y;
    if (t[x].priority > t[y].priority) {
        push(x); t[x].right = join(t[x].right,y); pull(x); return x;
    }
    push(y); t[y].left = join(x,t[y].left); pull(y); return y;
}
${f.erase?`int removeAt(int u, int i) {
    push(u);
    auto& a = t[u];
    int m = t[a.left].len;
    if (i == m) {
        int v = join(a.left,a.right);
        ${f.insert?"a.left = freeHead; freeHead = u;":""}
        return v;
    }
    if (i < m) a.left = removeAt(a.left,i);
    else a.right = removeAt(a.right,i-m-1);
    pull(u); return u;
}
`:""}${f.get?`int locate(int i) {
    int u = root;
    while (true) {
        push(u);
        int m = t[t[u].left].len;
        if (i == m) return u;
        if (i < m) u = t[u].left;
        else { i -= m+1; u = t[u].right; }
    }
}
`:""}`;
    const change = !(lazy || f.set || f.add) ? "" : `template<bool overwrite>
void change(int u, ${seq?"":"int l, int r, "}int a, int b, T x) {
    ${seq?`auto& v = t[u];
    ${lazy?"if (a <= 0 && b >= v.len) { mark<overwrite>(u,x); return; }":""}
    push(u);
    int m = t[v.left].len;
    if (a < m) change<overwrite>(v.left,a,b,x);
    if (a <= m && m < b) v.v = overwrite ? x : v.v+x;
    if (m+1 < b) change<overwrite>(v.right,a-m-1,b-m-1,x);`:`if (a <= l && r <= b) { mark<overwrite>(u,r-l,x); return; }
    push(u,l,r);
    int m = (l+r)/2;
    if (a < m) change<overwrite>(2*u,l,m,a,b,x);
    if (m < b) change<overwrite>(2*u+1,m,r,a,b,x);`}
    pull(u);
}
`;
    const fold = !(f.min || f.max || f.sum || (!seq && f.get)) ? "" : `Data fold(int u, ${seq?"":"int l, int r, "}int a, int b) {
    ${seq?`auto& v = t[u];
    if (a <= 0 && b >= v.len) return v;
    push(u);
    int m = t[v.left].len;
    Data d;
    if (a < m) d = fold(v.left,a,b);
    if (a <= m && m < b) d = merge(d,leaf(v.v));
    if (m+1 < b) d = merge(d,fold(v.right,a-m-1,b-m-1));
    return d;`:`if (a <= l && r <= b) return t[u];
    push(u,l,r);
    int m = (l+r)/2;
    if (b <= m) return fold(2*u,l,m,a,b);
    if (m <= a) return fold(2*u+1,m,r,a,b);
    return merge(fold(2*u,l,m,a,b),fold(2*u+1,m,r,a,b));`}
}
`;
    const init = seq ? `{
    t.reserve(a.size()+1); t.emplace_back(); t[0].len = 0;
    std::vector<int> path;
    for (T x : a) {
        int u = make(x);
        while (!path.empty() && t[path.back()].priority < t[u].priority) {
            pull(path.back()); t[u].left = path.back(); path.pop_back();
        }
        if (path.empty()) root = u;
        else t[path.back()].right = u;
        path.push_back(u);
    }
    while (!path.empty()) { pull(path.back()); path.pop_back(); }
}` : `: t(2*std::bit_ceil(unsigned(a.size()))), n(int(a.size())) {
    if (n) build(1,0,n,a);
}`;
    return {body:`${nodes}${tags}${edit}${change}${fold}public:
explicit ${name}(const std::vector<T>& a = {}) ${init}
int size() const { return ${seq?"t[root].len":"n"}; }
${DS.methods(f,defs)}`.replace(/^ +\n/gm,"")};
  };
})(typeof module === "undefined" ? DS : require("./engine.js"));
