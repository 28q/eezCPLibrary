---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/laminar_dag.cpp
    title: tests/laminar_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/LaminarDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/LaminarDAG.hpp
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
    \ Longest ? -ans : ans;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/LaminarDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/LaminarDAG.hpp.html\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\ntemplate<bool Longest = false>\nclass LaminarDAG\
    \ {\npublic:\n    using Weight = std::int64_t;\n\nprivate:\n    using I = Weight;\n\
    \    using Span = std::pair<int, int>;\n    static constexpr I INF = std::numeric_limits<I>::max();\n\
    \    static I plus(I a, I b) { return a == INF || b == INF ? INF : a + b; }\n\
    \    struct Tree {\n        int l,r,lc=-1,rc=-1,parent=-1,heavy=-1,sz=1,head=-1,pos=-1,end=-1,dep=0;\n\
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
    \ Longest ? -ans : ans;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/LaminarDAG.hpp
  requiredBy:
  - tests/laminar_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/LaminarDAG.hpp
layout: document
title: "\u30E9\u30DF\u30CA\u30FC\u533A\u9593\u5236\u7D04\u4ED8\u304D\u52D5\u7684 DAG\
  \ \u306E\u6700\u77ED\u8DEF\u30FB\u6700\u9577\u8DEF"
---

頂点 `0, ..., n-1` が並ぶ DAG に対し、単位辺と登録済みショートカットを
有効化・無効化しながら、任意の始点と終点の間の最短路または最長路を求めます。
辺の長さには上限を設けませんが、ショートカットの区間は交差できません。

半開区間 `[l,r)` 同士が互いに素、包含関係、または同じ区間である場合に使えます。
端点を共有しても構いません。`l < l' < r < r'` のような交差を含む入力は拒否します。
未登録のショートカットを後から追加したり、任意の DAG に使ったりはできません。

## API

ヘッダー: `fast/dp/LaminarDAG.hpp`。名前空間: `eez::fast`。

- `LaminarDAG<false> dag(n, jumps)`: 最短路版。最長路版は `LaminarDAG<true>`。
  `n >= 1`、`jumps` は `std::vector<std::pair<int,int>>` で、
  入力順の ID に対して `0 <= l < r < n` の前向き辺を登録します。
  単位辺 `u → u+1` はすべて重み 0 で有効、登録済みショートカットはすべて無効で始まります。
- `dag.set_unit(u, weight)`: 単位辺 `u → u+1` の重みを更新して有効にします。
  `std::nullopt` で無効化します。
- `dag.set_shortcut(id, weight)`: 登録 ID の辺を同様に更新します。
  同じ区間の複数 ID は別々の並行辺です。長さ 1 の登録辺も単位辺とは別に扱います。
- `dag.path(p, q) -> std::optional<Weight>`: 範囲 `[p,q]` 内で p から q までの値。
  到達不能または `p > q` は `std::nullopt`、`p == q` は 0 です。
- `dag.weight_limit() -> Weight`: 各辺に許される重みの絶対値の上限です。

`Weight` は `std::int64_t` です。重みは負でも構いませんが、絶対値は
`(INT64_MAX-1) / max(1,n-1)` 以下です。この条件から、経路や転送の有限和が
到達不能用の番兵に衝突しないことが保証されます。範囲外の重み・頂点・辺 ID は
`std::out_of_range`、不正な頂点数や区間の交差は `std::invalid_argument`、
表現できない内部サイズは `std::length_error` です。

## 使用例

待機は重み 0 の単位辺、仕事 `[l,r)` の選択は利益を重みにした登録辺とみなします。
長さ 1 の仕事を無効化しても、無料の待機辺は残ります。

```cpp
#include "fast/dp/LaminarDAG.hpp"
#include <cassert>

int main() {
    eez::fast::LaminarDAG<true> schedule(6, { {0, 2}, {2, 5}, {2, 3}});
    schedule.set_shortcut(0, 7);
    schedule.set_shortcut(1, 8);
    schedule.set_shortcut(2, 10);
    assert(schedule.path(0, 5) == 17);
    assert(schedule.path(1, 5) == 10); // [0,2) の仕事は始点より前なので使えない

    schedule.set_shortcut(2, std::nullopt);
    assert(schedule.path(0, 5) == 15);
    assert(schedule.path(2, 3) == 0); // 長さ 1 の仕事が消えても待機できる
}
```

## 仕組みと計算量

包含関係を木にし、全単位辺で区間を埋め、兄弟を二分木の直列合成に置き換えます。
区間全体の最短路値は「その区間の直接辺」と「左右の子区間の最短路値の和」の小さい方です。
最長路は符号を反転して同じ処理を使います。

重軽分解の各チェーンでは、重い子の値 x に対する転送が `min(x+c,d)` になり、
これを合成できます。更新でチェーンの根の値が変わったときだけ親チェーンへ伝えます。
区間を切り出す際は、両端の単位辺から問い合わせ内に完全に収まる最上位の祖先を探します。
両者が同じ区間ならその値を返します。異なる場合は、それぞれから共通祖先に向けて
内側の兄弟区間の値を足します。問い合わせに収まらない共通祖先の直接辺は使いません。

登録辺数を m、更新した同一区間の登録 ID 数を d とすると、
構築は `O((n+m) log(n+m))`、領域は `O(n+m)`、
更新は `O(log² n + log d)`、問い合わせは `O(log² n)` です。

## ローカル計測

20 万頂点、約 20 万個の登録辺で、単位辺・ショートカットの更新 20 万回と
始終点を切り出す問い合わせ 20 万回を交互に実行しました。
Linux、GCC C++20、`-O3 -mno-avx -mno-avx2`、各形状 3 回の中央値です。
問い合わせの半分は片方の端点をグラフの端に固定し、残りは無作為です。

| 区間の形 | 構築 | 更新＋問い合わせ | ピーク RSS |
| --- | ---: | ---: | ---: |
| 長い鎖状の入れ子 | 約 229 ms | 約 0.42 s | 約 99 MiB |
| 平衡に近い入れ子 | 約 163 ms | 約 0.82 s | 約 98 MiB |

これは単一環境での実測です。鎖状の深い入れ子でも木の DFS は反復で処理します。
