---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/LaminarDAG.hpp
    title: "\u30E9\u30DF\u30CA\u30FC\u533A\u9593\u5236\u7D04\u4ED8\u304D\u52D5\u7684\
      \ DAG \u306E\u6700\u77ED\u8DEF\u30FB\u6700\u9577\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/LaminarDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/LaminarDAG.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\ntemplate<bool\
    \ Longest = false>\nclass LaminarDAG {\npublic:\n    using Weight = std::int64_t;\n\
    \nprivate:\n    using I = Weight;\n    using Span = std::pair<int, int>;\n   \
    \ static constexpr I INF = std::numeric_limits<I>::max();\n    static I plus(I\
    \ a, I b) { return a == INF || b == INF ? INF : a + b; }\n    struct Tree {\n\
    \        int l,r,lc=-1,rc=-1,parent=-1,heavy=-1,sz=1,head=-1,pos=-1,end=-1,dep=0;\n\
    \        I unit=INF,head_value=INF;\n    };\n    // f(x)=min(x+c,d), composed\
    \ top to bottom.\n    // pl/pr sum left/right sibling values along heavy edges.\n\
    \    struct Agg {int chain=-1; I c=0,d=INF,pl=0,pr=0;};\n    static Agg mul(Agg\
    \ a,Agg b) {\n        if(a.chain==-1) return b;\n        if(b.chain==-1) return\
    \ a;\n        if(a.chain!=b.chain || a.chain==-2) return {-2};\n        return\
    \ {a.chain,plus(a.c,b.c),std::min(a.d,plus(a.c,b.d)),plus(a.pl,b.pl),plus(a.pr,b.pr)};\n\
    \    }\n    int n_;\n    std::vector<Tree> t_;\n    std::vector<int> order_,unit_,id_;\n\
    \    std::vector<I> weight_;\n    // A multiset is allocated only for spans with\
    \ multiple registered IDs.\n    std::vector<I> direct_;\n    std::vector<int>\
    \ bucket_;\n    std::vector<std::multiset<I>> parallel_;\n    std::vector<Agg>\
    \ s_;\n    std::size_t base_ = 1;\n    bool fits(int v, int l, int r) const {\
    \ return l <= t_[v].l && t_[v].r <= r; }\n\n    I direct(int v)const {\n     \
    \   return v < static_cast<int>(direct_.size()) ? direct_[v] : INF;\n    }\n \
    \   I convert(std::optional<I> w) const {\n        if (!w) return INF;\n     \
    \   const I bound = weight_limit();\n        if (*w < -bound || *w > bound) throw\
    \ std::out_of_range(\"weight outside exact arithmetic limit\");\n        return\
    \ Longest ? -*w : *w;\n    }\n    void connect(int v,int a,int b) {\n        t_[v].lc=a;t_[v].rc=b;t_[a].parent=t_[b].parent=v;\n\
    \    }\n    int group(const std::vector<int>& ch,int l,int r) {\n        if(l+1==r)\
    \ return ch[l];\n        const int mid=l+(r-l)/2, a=group(ch,l,mid), b=group(ch,mid,r);\n\
    \        int v=t_.size();\n        t_.push_back({t_[a].l,t_[b].r});\n        connect(v,a,b);\n\
    \        return v;\n    }\n\n    Agg get(int l,int r)const {\n        Agg a,b;\n\
    \        for (auto x = base_ + l, y = base_ + r; x < y; x /= 2, y /= 2) {\n  \
    \          if (x & 1) a = mul(a, s_[x++]);\n            if (y & 1) b = mul(s_[--y],\
    \ b);\n        }\n        return mul(a,b);\n    }\n    I full(int v)const {\n\
    \        return get(t_[v].pos,t_[t_[v].head].end).d;\n    }\n    Agg own(int v)const\
    \ {\n        auto& z=t_[v];\n        if(z.heavy<0) return {z.head,INF,std::min(z.unit,direct(v)),0,0};\n\
    \        int light=z.heavy==z.lc?z.rc:z.lc;\n        I bonus=t_[light].head_value;\n\
    \        return {z.head,bonus,direct(v),light==z.lc?bonus:0,light==z.rc?bonus:0};\n\
    \    }\n    void changed(int v) {\n        while(v>=0) {\n            auto p=base_+t_[v].pos;\n\
    \            s_[p]=own(v);\n            for(p/=2;p;p/=2) s_[p]=mul(s_[2*p],s_[2*p+1]);\n\
    \            int h=t_[v].head;\n            I value=full(h);\n            if(value==t_[h].head_value)\
    \ break;\n            t_[h].head_value=value;\n            v=t_[h].parent;\n \
    \       }\n    }\n    int highest(int v,int l,int r)const {\n        for(;;) {\n\
    \            int h=t_[v].head;\n            if(!fits(h,l,r)) {\n             \
    \   int a=t_[h].pos+1,b=t_[v].pos;\n                while(a<b) {int m=a+(b-a)/2;if(fits(order_[m],l,r))\
    \ b=m;else a=m+1;}\n                return order_[a];\n            }\n       \
    \     int p=t_[h].parent;\n            if(p<0 || !fits(p,l,r)) return h;\n   \
    \         v=p;\n        }\n    }\n    int lca(int a,int b)const {\n        while(t_[a].head!=t_[b].head)\
    \ {\n            int x=t_[a].head,y=t_[b].head;\n            if(t_[x].dep<t_[y].dep)\
    \ b=t_[y].parent;\n            else a=t_[x].parent;\n        }\n        return\
    \ t_[a].dep<t_[b].dep?a:b;\n    }\n    // Fold side siblings up to, but excluding,\
    \ the ancestor.\n    I crossing(int u, int ancestor, bool right) const {\n   \
    \     auto pick=[&](Agg s){return right?s.pr:s.pl;};\n        I result=0;\n  \
    \      for(;;) {\n            int h=t_[u].head;\n            if(h==t_[ancestor].head)\
    \ return plus(result,pick(get(t_[ancestor].pos+1,t_[u].pos)));\n            result=plus(result,pick(get(t_[h].pos,t_[u].pos)));\n\
    \            int p=t_[h].parent;\n            if(p==ancestor) return result;\n\
    \            if((right && h==t_[p].lc) || (!right && h==t_[p].rc))\n         \
    \       result=plus(result,full(t_[p].heavy));\n            u=p;\n        }\n\
    \    }\n\npublic:\n    // Unit edges start at weight zero. All registered shortcuts\
    \ start disabled.\n    LaminarDAG(int n, const std::vector<std::pair<int, int>>&\
    \ jumps) : n_(n) {\n        if (n < 1) throw std::invalid_argument(\"expected\
    \ at least one vertex\");\n        constexpr int max_int = std::numeric_limits<int>::max();\n\
    \        // Every valid binary expansion has exactly 2(n-1)-1 nodes for n>1.\n\
    \        if (n > max_int / 2 + 2 || jumps.size() > std::size_t(max_int))\n   \
    \         throw std::length_error(\"too many vertices or shortcuts\");\n     \
    \   std::vector<Span> a;\n        if (jumps.size() > a.max_size() || std::size_t(n)\
    \ > a.max_size() - jumps.size())\n            throw std::length_error(\"too many\
    \ spans\");\n        a.reserve(jumps.size() + n);\n        for(auto [l,r]:jumps)\
    \ {\n            if(l<0 || r>=n || l>=r) throw std::out_of_range(\"jump span\"\
    );\n            a.emplace_back(l,-r);\n        }\n        if(n==1) return;\n \
    \       for(int i=0;i+1<n;++i) a.emplace_back(i,-(i+1));\n        a.emplace_back(0,-(n-1));\n\
    \        std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \        const std::size_t nodes = 2 * std::size_t(n - 1) - 1;\n        if (a.size()\
    \ > nodes) throw std::invalid_argument(\"crossing jumps\");\n        base_ = std::bit_ceil(nodes);\n\
    \        if (base_ > s_.max_size() / 2) throw std::length_error(\"transfer tree\
    \ too large\");\n        t_.reserve(nodes);\n        for (auto [l,r] : a) t_.push_back({l,-r});\n\
    \        direct_.assign(a.size(), INF);\n        bucket_.assign(a.size(), -1);\n\
    \        weight_.assign(jumps.size(), INF);\n        std::vector<int> multiplicity(a.size());\n\
    \        id_.reserve(jumps.size());\n        for (auto [l,r] : jumps) {\n    \
    \        int v = static_cast<int>(std::lower_bound(a.begin(), a.end(), Span(l,-r))\
    \ - a.begin());\n            id_.push_back(v);\n            if (++multiplicity[v]\
    \ == 2) {\n                bucket_[v] = static_cast<int>(parallel_.size());\n\
    \                parallel_.emplace_back();\n            }\n        }\n       \
    \ unit_.resize(n-1);\n        const int original=a.size();\n        std::vector<std::vector<int>>\
    \ children(original);\n        std::vector<int> stack;\n        // Immediate children\
    \ are ordered and tile their parent thanks to unit leaves.\n        for(int u=0;u<original;++u)\
    \ {\n            auto x=t_[u];\n            while(!stack.empty() && t_[stack.back()].r<=x.l)stack.pop_back();\n\
    \            if(!stack.empty()) {\n                int p=stack.back();\n     \
    \           if(x.r>t_[p].r) throw std::invalid_argument(\"crossing jumps\");\n\
    \                children[p].push_back(u);\n            }\n            stack.push_back(u);\n\
    \            if(x.l+1==x.r) {\n                unit_[x.l]=u;\n               \
    \ t_[u].unit=0;\n            }\n        }\n        for(int u=0;u<original;++u)\
    \ {\n            auto& ch=children[u];\n            if(ch.empty()) continue;\n\
    \            if (ch.size() < 2) throw std::invalid_argument(\"invalid laminar\
    \ spans\");\n            const int m=ch.size()/2;\n            int a=group(ch,0,m),b=group(ch,m,ch.size());\n\
    \            connect(u,a,b);\n        }\n\n        std::vector<int> pre{0};\n\
    \        pre.reserve(t_.size());\n        order_.reserve(t_.size());\n       \
    \ for(std::size_t i=0;i<pre.size();++i) {\n            int u=pre[i];\n       \
    \     for(int v:{t_[u].lc,t_[u].rc}) if(v>=0) {\n                t_[v].dep=t_[u].dep+1;\n\
    \                pre.push_back(v);\n            }\n        }\n        for(auto\
    \ it=pre.rbegin();it!=pre.rend();++it) {\n            auto& z=t_[*it];\n     \
    \       if(z.lc<0) z.head_value=z.unit;\n            else {\n                auto\
    \ &x=t_[z.lc], &y=t_[z.rc];\n                z.sz+=x.sz+y.sz;\n              \
    \  z.heavy=x.sz>=y.sz?z.lc:z.rc;\n                z.head_value=plus(x.head_value,y.head_value);\n\
    \            }\n        }\n        stack={0};\n        while(!stack.empty()) {\n\
    \            int h=stack.back();stack.pop_back();\n            for(int v=h;v>=0;v=t_[v].heavy)\
    \ {\n                auto& z=t_[v];\n                z.head=h;z.pos=order_.size();order_.push_back(v);\n\
    \                for(int u:{z.lc,z.rc}) if(u>=0 && u!=z.heavy) stack.push_back(u);\n\
    \            }\n            t_[h].end=order_.size();\n        }\n        s_.resize(2*base_);\n\
    \        for(int v:order_) s_[base_+t_[v].pos]=own(v);\n        for(auto p=base_;\
    \ --p>0;) s_[p]=mul(s_[2*p],s_[2*p+1]);\n    }\n    // Each finite edge must satisfy\
    \ |weight| <= weight_limit().\n    Weight weight_limit() const { return (INF -\
    \ 1) / std::max(1, n_ - 1); }\n\n    void set_unit(int u, std::optional<Weight>\
    \ weight) {\n        if (u < 0 || u >= n_ - 1) throw std::out_of_range(\"unit\
    \ ID\");\n        const int v = unit_[u];\n        const I updated = convert(weight);\n\
    \        if (t_[v].unit == updated) return;\n        t_[v].unit = updated;\n \
    \       changed(v);\n    }\n    void set_shortcut(int id, std::optional<Weight>\
    \ weight) {\n        if (id < 0 || id >= static_cast<int>(id_.size())) throw std::out_of_range(\"\
    shortcut ID\");\n        const int v = id_[id];\n        const I updated = convert(weight);\n\
    \        if (weight_[id] == updated) return;\n        I w = updated;\n       \
    \ if (bucket_[v] >= 0) {\n            auto& values = parallel_[bucket_[v]];\n\
    \            if (w != INF) values.insert(w);\n            if (weight_[id] != INF)\
    \ values.erase(values.find(weight_[id]));\n            w = values.empty() ? INF\
    \ : *values.begin();\n        }\n        weight_[id] = updated;\n        if (direct_[v]\
    \ != w) {\n            direct_[v] = w;\n            changed(v);\n        }\n \
    \   }\n    std::optional<Weight> path(int p, int q) const {\n        if (p < 0\
    \ || q < 0 || p >= n_ || q >= n_) throw std::out_of_range(\"vertex\");\n     \
    \   if (p > q) return {};\n        if (p == q) return 0;\n        const int l\
    \ = highest(unit_[p], p, q), r = highest(unit_[q-1], p, q);\n        // The boundary\
    \ maxima are either equal, or lie on opposite sides of\n        // an LCA whose\
    \ whole span is not covered by the query.\n        I ans;\n        if (l == r)\
    \ ans = full(l);\n        else {\n            const int a = lca(l, r);\n     \
    \       ans = plus(plus(full(l), full(r)), plus(crossing(l, a, true), crossing(r,\
    \ a, false)));\n        }\n        if (ans == INF) return {};\n        return\
    \ Longest ? -ans : ans;\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/laminar_dag.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing eez::fast::LaminarDAG;\nusing\
    \ I = LaminarDAG<>::Weight;\nusing Span = std::pair<int, int>;\n\ntemplate<bool\
    \ Longest>\nvoid verify() {\n    std::mt19937 rng(89163);\n    auto test=[&](int\
    \ n, const std::vector<Span>& j) {\n        LaminarDAG<Longest> p(n,j);\n    \
    \    std::vector<std::optional<I>> units(n-1,0),jump(j.size());\n        for(int\
    \ t=0;t<45;++t) {\n            std::optional<I> w;\n            if(rng()%4)w=I(rng()%31)-15;\n\
    \            if(n>1 && (j.empty() || rng()%2)) {\n                int v=rng()%(n-1);\
    \ units[v]=w;p.set_unit(v,w);\n            } else if(!j.empty()) {\n         \
    \       int i=rng()%j.size();jump[i]=w;p.set_shortcut(i,w);\n            }\n \
    \           for(int u=0;u<n;++u) {\n                std::vector<std::optional<I>>\
    \ dp(n);\n                dp[u]=0;\n                auto relax=[&](int a,int b,std::optional<I>\
    \ value) {\n                    if(!value || !dp[a])return;\n                \
    \    const I z=*dp[a]+*value;\n                    if(!dp[b] || (Longest?z>*dp[b]:z<*dp[b]))\
    \ dp[b]=z;\n                };\n                for(int v=u;v<n;++v) {\n     \
    \               if(v+1<n)relax(v,v+1,units[v]);\n                    for(std::size_t\
    \ i=0;i<j.size();++i)if(j[i].first==v)relax(v,j[i].second,jump[i]);\n        \
    \        }\n                for(int v=0;v<n;++v) assert(p.path(u,v)==dp[v]);\n\
    \            }\n        }\n    };\n    test(1,{});\n    test(6,{{0,2},{2,4},{3,4},{3,4},{1,2},{2,3},{0,4},{4,5}});\n\
    \    test(7,{{0,6},{1,6},{2,6},{3,6},{4,6},{5,6}});\n    test(7,{{0,1},{0,2},{0,3},{0,4},{0,5},{0,6}});\n\
    \    for(int a=0;a<550;++a) {\n        const int n=1+rng()%19;\n        std::vector<Span>\
    \ claims;\n        for(int i=0;i<80;++i) {\n            int l=rng()%n,r=rng()%n;\n\
    \            if(l>r)std::swap(l,r);\n            if(l==r)continue;\n         \
    \   bool ok=true;\n            for(auto [x,y]:claims)\n                if((l<x\
    \ && x<r && r<y)||(x<l && l<y && y<r))ok=false;\n            if(ok)claims.emplace_back(l,r);\n\
    \        }\n        test(n,claims);\n    }\n}\n\n\nint main() {\n    verify<false>();\n\
    \    verify<true>();\n\n    auto rejects = [](auto f) {\n        try { f(); }\
    \ catch (const std::logic_error&) { return; }\n        assert(false);\n    };\n\
    \    rejects([] { LaminarDAG<> p(0, {}); });\n    rejects([] { LaminarDAG<> p(5,\
    \ {{0, 3}, {2, 4}}); });\n    rejects([] { LaminarDAG<> p(5, {{0, 5}}); });\n\
    \    rejects([] { LaminarDAG<> p(5, {{2, 2}}); });\n    rejects([] { LaminarDAG<>\
    \ p(std::numeric_limits<int>::max(), {}); });\n\n    LaminarDAG<> p(2, {{0, 1},\
    \ {0, 1}});\n    rejects([&] { p.set_unit(-1, 0); });\n    rejects([&] { p.set_shortcut(2,\
    \ 0); });\n    rejects([&] { p.path(0, 2); });\n    rejects([&] { p.set_shortcut(0,\
    \ std::numeric_limits<I>::min()); });\n    rejects([&] { p.set_unit(0, std::numeric_limits<I>::max());\
    \ });\n    const auto w = p.weight_limit();\n    p.set_unit(0, w);\n    p.set_shortcut(0,\
    \ -w);\n    p.set_shortcut(1, -w);\n    assert(p.path(0, 1) == -w);\n    p.set_shortcut(0,\
    \ std::nullopt);\n    assert(p.path(0, 1) == -w);\n    p.set_shortcut(1, std::nullopt);\n\
    \    assert(p.path(0, 1) == w);\n    p.set_unit(0, std::nullopt);\n    assert(!p.path(0,\
    \ 1));\n    assert(p.path(0, 0) == 0);\n\n    LaminarDAG<true> q(6, {{0, 5}, {0,\
    \ 4}, {3, 4}});\n    const auto bound = q.weight_limit();\n    for (int u = 0;\
    \ u < 5; ++u) q.set_unit(u, bound);\n    q.set_shortcut(0, bound);\n    q.set_shortcut(1,\
    \ -bound);\n    q.set_shortcut(2, -bound);\n    assert(q.path(0, 5) == 5 * bound);\n\
    \    assert(q.path(1, 4) == 3 * bound);\n    for (int u = 0; u < 5; ++u) q.set_unit(u,\
    \ -bound);\n    assert(q.path(0, 5) == bound && q.path(1, 4) == -3 * bound);\n\
    \n    constexpr int n = 110000;\n    std::vector<Span> comb;\n    for (int i =\
    \ 2; i < n; ++i) comb.emplace_back(0, i);\n    LaminarDAG<> deep(n, comb);\n \
    \   deep.set_shortcut(n - 3, -49);\n    deep.set_unit(1, std::nullopt);\n    assert(deep.path(0,\
    \ n - 1) == -49);\n    assert(!deep.path(1, n - 1));\n    assert(deep.path(2,\
    \ n - 1) == 0);\n}\n"
  code: "#include \"../fast/dp/LaminarDAG.hpp\"\n#include <cassert>\n#include <random>\n\
    \nusing eez::fast::LaminarDAG;\nusing I = LaminarDAG<>::Weight;\nusing Span =\
    \ std::pair<int, int>;\n\ntemplate<bool Longest>\nvoid verify() {\n    std::mt19937\
    \ rng(89163);\n    auto test=[&](int n, const std::vector<Span>& j) {\n      \
    \  LaminarDAG<Longest> p(n,j);\n        std::vector<std::optional<I>> units(n-1,0),jump(j.size());\n\
    \        for(int t=0;t<45;++t) {\n            std::optional<I> w;\n          \
    \  if(rng()%4)w=I(rng()%31)-15;\n            if(n>1 && (j.empty() || rng()%2))\
    \ {\n                int v=rng()%(n-1); units[v]=w;p.set_unit(v,w);\n        \
    \    } else if(!j.empty()) {\n                int i=rng()%j.size();jump[i]=w;p.set_shortcut(i,w);\n\
    \            }\n            for(int u=0;u<n;++u) {\n                std::vector<std::optional<I>>\
    \ dp(n);\n                dp[u]=0;\n                auto relax=[&](int a,int b,std::optional<I>\
    \ value) {\n                    if(!value || !dp[a])return;\n                \
    \    const I z=*dp[a]+*value;\n                    if(!dp[b] || (Longest?z>*dp[b]:z<*dp[b]))\
    \ dp[b]=z;\n                };\n                for(int v=u;v<n;++v) {\n     \
    \               if(v+1<n)relax(v,v+1,units[v]);\n                    for(std::size_t\
    \ i=0;i<j.size();++i)if(j[i].first==v)relax(v,j[i].second,jump[i]);\n        \
    \        }\n                for(int v=0;v<n;++v) assert(p.path(u,v)==dp[v]);\n\
    \            }\n        }\n    };\n    test(1,{});\n    test(6,{{0,2},{2,4},{3,4},{3,4},{1,2},{2,3},{0,4},{4,5}});\n\
    \    test(7,{{0,6},{1,6},{2,6},{3,6},{4,6},{5,6}});\n    test(7,{{0,1},{0,2},{0,3},{0,4},{0,5},{0,6}});\n\
    \    for(int a=0;a<550;++a) {\n        const int n=1+rng()%19;\n        std::vector<Span>\
    \ claims;\n        for(int i=0;i<80;++i) {\n            int l=rng()%n,r=rng()%n;\n\
    \            if(l>r)std::swap(l,r);\n            if(l==r)continue;\n         \
    \   bool ok=true;\n            for(auto [x,y]:claims)\n                if((l<x\
    \ && x<r && r<y)||(x<l && l<y && y<r))ok=false;\n            if(ok)claims.emplace_back(l,r);\n\
    \        }\n        test(n,claims);\n    }\n}\n\n\nint main() {\n    verify<false>();\n\
    \    verify<true>();\n\n    auto rejects = [](auto f) {\n        try { f(); }\
    \ catch (const std::logic_error&) { return; }\n        assert(false);\n    };\n\
    \    rejects([] { LaminarDAG<> p(0, {}); });\n    rejects([] { LaminarDAG<> p(5,\
    \ {{0, 3}, {2, 4}}); });\n    rejects([] { LaminarDAG<> p(5, {{0, 5}}); });\n\
    \    rejects([] { LaminarDAG<> p(5, {{2, 2}}); });\n    rejects([] { LaminarDAG<>\
    \ p(std::numeric_limits<int>::max(), {}); });\n\n    LaminarDAG<> p(2, {{0, 1},\
    \ {0, 1}});\n    rejects([&] { p.set_unit(-1, 0); });\n    rejects([&] { p.set_shortcut(2,\
    \ 0); });\n    rejects([&] { p.path(0, 2); });\n    rejects([&] { p.set_shortcut(0,\
    \ std::numeric_limits<I>::min()); });\n    rejects([&] { p.set_unit(0, std::numeric_limits<I>::max());\
    \ });\n    const auto w = p.weight_limit();\n    p.set_unit(0, w);\n    p.set_shortcut(0,\
    \ -w);\n    p.set_shortcut(1, -w);\n    assert(p.path(0, 1) == -w);\n    p.set_shortcut(0,\
    \ std::nullopt);\n    assert(p.path(0, 1) == -w);\n    p.set_shortcut(1, std::nullopt);\n\
    \    assert(p.path(0, 1) == w);\n    p.set_unit(0, std::nullopt);\n    assert(!p.path(0,\
    \ 1));\n    assert(p.path(0, 0) == 0);\n\n    LaminarDAG<true> q(6, {{0, 5}, {0,\
    \ 4}, {3, 4}});\n    const auto bound = q.weight_limit();\n    for (int u = 0;\
    \ u < 5; ++u) q.set_unit(u, bound);\n    q.set_shortcut(0, bound);\n    q.set_shortcut(1,\
    \ -bound);\n    q.set_shortcut(2, -bound);\n    assert(q.path(0, 5) == 5 * bound);\n\
    \    assert(q.path(1, 4) == 3 * bound);\n    for (int u = 0; u < 5; ++u) q.set_unit(u,\
    \ -bound);\n    assert(q.path(0, 5) == bound && q.path(1, 4) == -3 * bound);\n\
    \n    constexpr int n = 110000;\n    std::vector<Span> comb;\n    for (int i =\
    \ 2; i < n; ++i) comb.emplace_back(0, i);\n    LaminarDAG<> deep(n, comb);\n \
    \   deep.set_shortcut(n - 3, -49);\n    deep.set_unit(1, std::nullopt);\n    assert(deep.path(0,\
    \ n - 1) == -49);\n    assert(!deep.path(1, n - 1));\n    assert(deep.path(2,\
    \ n - 1) == 0);\n}\n"
  dependsOn:
  - fast/dp/LaminarDAG.hpp
  isVerificationFile: false
  path: tests/laminar_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/laminar_dag.cpp
layout: document
redirect_from:
- /library/tests/laminar_dag.cpp
- /library/tests/laminar_dag.cpp.html
title: tests/laminar_dag.cpp
---
