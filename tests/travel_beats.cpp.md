---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/TravelBeats.hpp
    title: "\u533A\u9593\u52A0\u7B97\u30FBchmin\u30FBchmax \u3068\u66F4\u65B0\u6642\
      \u306E\u7D2F\u7A4D\u7D76\u5BFE\u5DEE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/TravelBeats.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/TravelBeats.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Current statistics and total L1 travel of the same indices throughout\n\
    // the edit history. Only add, chmin, chmax; no assignment shortcut.\nclass TravelBeats\
    \ {\n    using Int = std::int64_t;\n    using Wide = __int128_t;\n\npublic:\n\
    \    struct Stats {\n        int count = 0, low_count = 0, high_count = 0;\n \
    \       Int low = 0, high = 0;\n        Wide sum = 0, travel = 0;\n    };\n\n\
    private:\n    struct Node {\n        Stats s;\n        // Next distinct values\
    \ above low and below high (same if uniform).\n        Int next, prev;\n    };\n\
    \    struct Shift {\n        Wide net = 0, distance = 0;\n        void append(Shift\
    \ d) { net += d.net; distance += d.distance; }\n    };\n    using Action = std::array<Shift,3>;\
    \ // old minimum, middle, maximum\n    enum class Op { add, cap, floor };\n  \
    \  int n_ = 0;\n    std::uint32_t edits_ = 0;\n    std::vector<Node> node_;\n\
    \    std::vector<Action> pending_;\n\n    static Stats join(const Stats& a, const\
    \ Stats& b) {\n        if (!a.count) return b;\n        if (!b.count) return a;\n\
    \        Stats t;\n        t.count = a.count + b.count;\n        t.low = std::min(a.low,\
    \ b.low);\n        t.high = std::max(a.high, b.high);\n        t.low_count = (a.low\
    \ == t.low ? a.low_count : 0) + (b.low == t.low ? b.low_count : 0);\n        t.high_count\
    \ = (a.high == t.high ? a.high_count : 0) + (b.high == t.high ? b.high_count :\
    \ 0);\n        t.sum = a.sum+b.sum;\n        t.travel = a.travel+b.travel;\n \
    \       return t;\n    }\n    void pull(int i, int j) {\n        auto& t = node_[i];\n\
    \        const auto& a = node_[i+1];\n        const auto& b = node_[j];\n    \
    \    t.s = join(a.s,b.s);\n        t.next = t.s.high;\n        t.prev = t.s.low;\n\
    \        for (const auto* p : {&a,&b}) {\n            Int x = p->s.low > t.s.low\
    \ ? p->s.low : p->next;\n            Int y = p->s.high < t.s.high ? p->s.high\
    \ : p->prev;\n            if (x > t.s.low) t.next = std::min(t.next,x);\n    \
    \        if (y < t.s.high) t.prev = std::max(t.prev,y);\n        }\n    }\n  \
    \  void build(int i, int l, int r, const std::vector<Int>& a) {\n        if (l+1\
    \ == r) {\n            node_[i] = {{1,1,1,a[l],a[l],a[l],0}, a[l],a[l]};\n   \
    \         return;\n        }\n        const int m = (l+r)/2, j = i+2*(m-l);\n\
    \        build(i+1,l,m,a); build(j,m,r,a);\n        pull(i,j);\n    }\n\n    //\
    \ Lazy actions never merge distinct ranks. A child's middle values\n    // must\
    \ also be strictly between the parent's extrema.\n    void apply(int i, int p,\
    \ const Action& a) {\n        auto& t = node_[i];\n        auto& s = t.s;\n  \
    \      int high = s.low == s.high ? 0 : s.high_count;\n        const int num[3]\
    \ = {s.low_count,s.count-s.low_count-high,high};\n        for (int k = 0; k <\
    \ 3; ++k) if (num[k]) {\n            s.sum += a[k].net*num[k];\n            s.travel\
    \ += a[k].distance*num[k];\n            if (s.count > 1) pending_[p][k].append(a[k]);\n\
    \        }\n        auto move = [&](Int x) {\n            int k = x == s.low ?\
    \ 0 : x == s.high ? 2 : 1;\n            return Int(Wide(x)+a[k].net);\n      \
    \  };\n        t.next = move(t.next);\n        t.prev = move(t.prev);\n      \
    \  const Int high_value = move(s.high);\n        s.low = move(s.low);\n      \
    \  s.high = high_value;\n    }\n    // Compact preorder: internal nodes have their\
    \ own array without leaves.\n    void push(int i, int p, int j, int q) {\n   \
    \     auto& a = pending_[p];\n        if (!(a[0].distance || a[1].distance ||\
    \ a[2].distance)) return;\n        const Int lo = std::min(node_[i+1].s.low,node_[j].s.low);\n\
    \        const Int hi = std::max(node_[i+1].s.high,node_[j].s.high);\n       \
    \ auto sub = [&](Int x) { return a[x == lo ? 0 : x == hi ? 2 : 1]; };\n      \
    \  auto send = [&](int child, int tag) {\n            const auto& s = node_[child].s;\n\
    \            Action z{sub(s.low),a[1],sub(s.high)};\n            apply(child,tag,z);\n\
    \        };\n        send(i+1,p+1);\n        send(j,q);\n        a = {};\n   \
    \ }\n    void change(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n    \
    \    const auto& t = node_[i];\n        const auto& s = t.s;\n        if ((op\
    \ == Op::cap && x >= s.high) || (op == Op::floor && x <= s.low)) return;\n   \
    \     if (u <= l && r <= v) {\n            Action a{};\n            if (op ==\
    \ Op::add) {\n                a.fill({x, x < 0 ? -Wide(x) : Wide(x)});\n     \
    \       } else if (op == Op::cap && (s.low == s.high || x > t.prev)) {\n     \
    \           a[s.low == s.high ? 0 : 2] = {Wide(x)-s.high, Wide(s.high)-x};\n \
    \           } else if (op == Op::floor && (s.low == s.high || x < t.next)) {\n\
    \                a[0] = {Wide(x)-s.low, Wide(x)-s.low};\n            } else {\n\
    \                descend(i,p,l,r,u,v,op,x);\n                return;\n       \
    \     }\n            apply(i,p,a);\n            return;\n        }\n        descend(i,p,l,r,u,v,op,x);\n\
    \    }\n    void descend(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n\
    \        int m = (l+r)/2, j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n\
    \        if (u < m) change(i+1,p+1,l,m,u,v,op,x);\n        if (m < v) change(j,q,m,r,u,v,op,x);\n\
    \        pull(i,j);\n    }\n    Stats read(int i,int p,int l,int r,int u,int v)\
    \ {\n        if (u <= l && r <= v) return node_[i].s;\n        int m = (l+r)/2,\
    \ j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n        if (v <= m) return\
    \ read(i+1,p+1,l,m,u,v);\n        if (m <= u) return read(j,q,m,r,u,v);\n    \
    \    return join(read(i+1,p+1,l,m,u,v),read(j,q,m,r,u,v));\n    }\n    void bounds(int\
    \ l, int r) const {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"\
    TravelBeats range\");\n    }\n    void update(int l,int r,Op op,Int x) {\n   \
    \     bounds(l,r);\n        if (l == r) return;\n        if (edits_ == std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"TravelBeats edit count\");\n        if\
    \ (op == Op::add) {\n            auto s = read(0,0,0,n_,l,r);\n            if\
    \ (Wide(s.high)+x > std::numeric_limits<Int>::max() ||\n                Wide(s.low)+x\
    \ < std::numeric_limits<Int>::min())\n                throw std::overflow_error(\"\
    TravelBeats addition\");\n        }\n        change(0,0,0,n_,l,r,op,x);\n    \
    \    ++edits_;\n    }\n\npublic:\n    explicit TravelBeats(const std::vector<Int>&\
    \ a) {\n        if (a.size() > INT_MAX/2) throw std::length_error(\"TravelBeats\
    \ size\");\n        n_ = int(a.size());\n        if (n_) {\n            node_.resize(2*n_-1);\n\
    \            pending_.resize(n_-1);\n            build(0,0,n_,a);\n        }\n\
    \    }\n    int size() const { return n_; }\n    void add(int l,int r,Int x) {\
    \ update(l,r,Op::add,x); }\n    void chmin(int l,int r,Int x) { update(l,r,Op::cap,x);\
    \ }\n    void chmax(int l,int r,Int x) { update(l,r,Op::floor,x); }\n    Stats\
    \ stats(int l,int r) {\n        bounds(l,r);\n        return l == r ? Stats{}\
    \ : read(0,0,0,n_,l,r);\n    }\n};\n} // namespace eez::fast\n#line 2 \"tests/travel_beats.cpp\"\
    \n#include <cassert>\n#include <random>\nusing I=std::int64_t;using W=__int128_t;using\
    \ D=eez::fast::TravelBeats;\nI edit(int type,I old,I x){return type==0?old+x:type==1?std::min(old,x):std::max(old,x);}\n\
    W abs_w(I a,I b){return a>=b?W(a)-b:W(b)-a;}\nvoid verify(D::Stats z,const std::vector<I>&\
    \ a,const std::vector<W>& dist,int l,int r){\n I low=a[l],high=a[l];int cl=0,ch=0;W\
    \ sum=0,mov=0;\n for(int i=l;i<r;++i){low=std::min(low,a[i]);high=std::max(high,a[i]);sum+=a[i];mov+=dist[i];}\n\
    \ for(int i=l;i<r;++i){cl+=a[i]==low;ch+=a[i]==high;}\n assert(z.count==r-l&&z.sum==sum&&z.travel==mov&&z.low==low&&z.high==high&&z.low_count==cl&&z.high_count==ch);\n\
    }\nint main(){\n std::mt19937 rng(53769);\n for(int tc=0;tc<360;++tc){\n  int\
    \ n=1+rng()%103;std::vector<I>a(n);std::vector<W> history(n);\n  for(auto& x:a)x=int(rng()%25)-12;\n\
    \  D d(a);\n  for(int q=0;q<350;++q){\n   int l=rng()%n,r=rng()%n;if(l>r)std::swap(l,r);++r;\n\
    \   int change=rng()%3;I x=int(rng()%41)-20;\n   if(q%4==0&&change!=0){\n    auto\
    \ b=a;std::sort(b.begin()+l,b.begin()+r);\n    if(change==1&&r-l>=2)x=b[r-2];\n\
    \    if(change==2&&r-l>=2)x=b[l+1];\n   }\n   if(change==0)d.add(l,r,x);else if(change==1)d.chmin(l,r,x);else\
    \ d.chmax(l,r,x);\n   for(int i=l;i<r;++i){I y=edit(change,a[i],x);history[i]+=abs_w(a[i],y);a[i]=y;}\n\
    \   int u=rng()%n,v=rng()%n;if(u>v)std::swap(u,v);++v;\n   verify(d.stats(u,v),a,history,u,v);\n\
    \   if(q%13==0)for(int j=0;j<n;++j)verify(d.stats(j,j+1),a,history,j,j+1);\n \
    \ }\n }\n I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();\n\
    \ D range({a,b,a,b});\n range.chmin(0,4,a);range.chmax(0,4,b);range.chmin(0,4,a);\n\
    \ assert(range.stats(0,4).travel==10*(W(b)-a));\n assert(range.stats(1,3).travel==5*(W(b)-a));\n\
    \ int bad=0;\n try{range.add(1,3,-1);}catch(const std::overflow_error&){++bad;}\n\
    \ assert(range.stats(0,4).sum==4*W(a)&&range.stats(0,4).travel==10*(W(b)-a));\n\
    \ try{(void)range.stats(-1,0);}catch(const std::out_of_range&){++bad;}\n D empty({});empty.add(0,0,b);assert(empty.stats(0,0).count==0&&bad==2);\n\
    }\n"
  code: "#include \"../fast/data-structure/TravelBeats.hpp\"\n#include <cassert>\n\
    #include <random>\nusing I=std::int64_t;using W=__int128_t;using D=eez::fast::TravelBeats;\n\
    I edit(int type,I old,I x){return type==0?old+x:type==1?std::min(old,x):std::max(old,x);}\n\
    W abs_w(I a,I b){return a>=b?W(a)-b:W(b)-a;}\nvoid verify(D::Stats z,const std::vector<I>&\
    \ a,const std::vector<W>& dist,int l,int r){\n I low=a[l],high=a[l];int cl=0,ch=0;W\
    \ sum=0,mov=0;\n for(int i=l;i<r;++i){low=std::min(low,a[i]);high=std::max(high,a[i]);sum+=a[i];mov+=dist[i];}\n\
    \ for(int i=l;i<r;++i){cl+=a[i]==low;ch+=a[i]==high;}\n assert(z.count==r-l&&z.sum==sum&&z.travel==mov&&z.low==low&&z.high==high&&z.low_count==cl&&z.high_count==ch);\n\
    }\nint main(){\n std::mt19937 rng(53769);\n for(int tc=0;tc<360;++tc){\n  int\
    \ n=1+rng()%103;std::vector<I>a(n);std::vector<W> history(n);\n  for(auto& x:a)x=int(rng()%25)-12;\n\
    \  D d(a);\n  for(int q=0;q<350;++q){\n   int l=rng()%n,r=rng()%n;if(l>r)std::swap(l,r);++r;\n\
    \   int change=rng()%3;I x=int(rng()%41)-20;\n   if(q%4==0&&change!=0){\n    auto\
    \ b=a;std::sort(b.begin()+l,b.begin()+r);\n    if(change==1&&r-l>=2)x=b[r-2];\n\
    \    if(change==2&&r-l>=2)x=b[l+1];\n   }\n   if(change==0)d.add(l,r,x);else if(change==1)d.chmin(l,r,x);else\
    \ d.chmax(l,r,x);\n   for(int i=l;i<r;++i){I y=edit(change,a[i],x);history[i]+=abs_w(a[i],y);a[i]=y;}\n\
    \   int u=rng()%n,v=rng()%n;if(u>v)std::swap(u,v);++v;\n   verify(d.stats(u,v),a,history,u,v);\n\
    \   if(q%13==0)for(int j=0;j<n;++j)verify(d.stats(j,j+1),a,history,j,j+1);\n \
    \ }\n }\n I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();\n\
    \ D range({a,b,a,b});\n range.chmin(0,4,a);range.chmax(0,4,b);range.chmin(0,4,a);\n\
    \ assert(range.stats(0,4).travel==10*(W(b)-a));\n assert(range.stats(1,3).travel==5*(W(b)-a));\n\
    \ int bad=0;\n try{range.add(1,3,-1);}catch(const std::overflow_error&){++bad;}\n\
    \ assert(range.stats(0,4).sum==4*W(a)&&range.stats(0,4).travel==10*(W(b)-a));\n\
    \ try{(void)range.stats(-1,0);}catch(const std::out_of_range&){++bad;}\n D empty({});empty.add(0,0,b);assert(empty.stats(0,0).count==0&&bad==2);\n\
    }\n"
  dependsOn:
  - fast/data-structure/TravelBeats.hpp
  isVerificationFile: false
  path: tests/travel_beats.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/travel_beats.cpp
layout: document
redirect_from:
- /library/tests/travel_beats.cpp
- /library/tests/travel_beats.cpp.html
title: tests/travel_beats.cpp
---
