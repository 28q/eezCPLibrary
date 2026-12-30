---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/WeightedBlossom.hpp
    title: "\u4E00\u822C\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\u30DE\u30C3\
      \u30C1\u30F3\u30B0\uFF08Blossom\u30FB\u6700\u9069\u6027\u8A3C\u660E\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/WeightedBlossom.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/WeightedBlossom.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::weighted_blossom\
    \ {\n\nusing Wide = __int128_t;\nstruct Edge { int u,v; long long weight; };\n\
    struct OddSet { std::vector<int> vertices; Wide price; };\nstruct Result {\n \
    \   std::vector<int> ids;\n    Wide weight = 0;\n    std::vector<Wide> frontier,\
    \ vertex_price;\n    std::vector<OddSet> odd_sets;\n    Wide cardinality_price\
    \ = 0;\n};\n\nnamespace detail {\n\nclass Search {\n    struct Arc {\n       \
    \ int u = -1, v = -1;\n        Arc reversed() const { return {v,u}; }\n    };\n\
    \    // Children form an odd cycle. Child 0 owns the base, cycle[i] points\n \
    \   // from child i to i+1; odd-indexed arcs belong to the matching.\n    struct\
    \ Block {\n        int parent = -1, base = -1, state = 0; // +1 outer, -1 inner\n\
    \        Wide price = 0;\n        Arc previous, crossing;\n        std::vector<int>\
    \ children, leaves;\n        std::vector<Arc> cycle;\n    };\n\n    int n_;\n\
    \    const std::vector<Edge>& edges_;\n    Wide bonus_ = 0;\n    std::vector<std::vector<int>>\
    \ id_, from_;\n    std::vector<int> owner_, mate_;\n    std::vector<Wide> y_;\n\
    \    std::vector<Block> node_;\n    std::vector<Arc> entry_;\n\n    bool top(int\
    \ b) const { return node_[b].base >= 0 && node_[b].parent < 0; }\n    Wide slack(Arc\
    \ e) const {\n        // Only for distinct top-level blocks. No common odd-set\
    \ dual.\n        return y_[e.u]+y_[e.v]-2*(bonus_+edges_[id_[e.u][e.v]].weight);\n\
    \    }\n    void improve(Arc& best, Arc e) const {\n        if (best.u < 0 ||\
    \ slack(e) < slack(best)) best = e;\n    }\n\n    // from_[b][v] is the cheapest\
    \ edge from outer block b to vertex v.\n    // Future dual steps shift all those\
    \ slacks equally. On contraction\n    // combine the old outer rows and scan only\
    \ the newly outer vertices.\n    void activate(int b, Arc parent, bool contraction=false)\
    \ {\n        auto& q = node_[b];\n        q.state = 1;\n        q.previous = parent;\n\
    \        q.crossing = {};\n        auto& row = from_[b];\n        row.assign(n_,-1);\n\
    \        auto relax = [&](int u,int v) {\n            if (u < 0 || owner_[v] ==\
    \ b) return;\n            int& best = row[v];\n            if (best < 0 || slack({u,v})\
    \ < slack({best,v})) best = u;\n        };\n        auto scan = [&](int u) {\n\
    \            for (int v=0; v<n_; ++v) if (id_[u][v] >= 0) relax(u,v);\n      \
    \  };\n        if (!contraction) {\n            for (int u : q.leaves) scan(u);\n\
    \        } else {\n            for (int c : q.children) {\n                if\
    \ (node_[c].state == 1) {\n                    for (int v=0; v<n_; ++v) relax(from_[c][v],v);\n\
    \                } else for (int u : node_[c].leaves) scan(u);\n            }\n\
    \        }\n        for (int v=0; v<n_; ++v) if (row[v] >= 0) {\n            Arc\
    \ e{row[v],v};\n            auto& other = node_[owner_[v]];\n            if (other.state\
    \ == 1) {\n                improve(q.crossing,e);\n                improve(other.crossing,e.reversed());\n\
    \            } else improve(entry_[v],e);\n        }\n    }\n\n    // Rotate the\
    \ near-perfect internal matching to expose leaf v as base.\n    void rebase(int\
    \ b, int v) {\n        auto& q = node_[b];\n        if (q.base == v) return;\n\
    \        int c = v;\n        while (node_[c].parent != b) c = node_[c].parent;\n\
    \        int i = int(std::find(q.children.begin(),q.children.end(),c)-q.children.begin());\n\
    \        std::rotate(q.children.begin(),q.children.begin()+i,q.children.end());\n\
    \        std::rotate(q.cycle.begin(),q.cycle.begin()+i,q.cycle.end());\n     \
    \   q.base = v;\n        rebase(c,v);\n        for (int j=1; j<int(q.children.size());\
    \ j+=2) {\n            auto [u,w] = q.cycle[j];\n            rebase(q.children[j],u);\n\
    \            rebase(q.children[j+1],w);\n            mate_[u] = w;\n         \
    \   mate_[w] = u;\n        }\n    }\n    void match(Arc e) {\n        rebase(owner_[e.u],e.u);\n\
    \        rebase(owner_[e.v],e.v);\n        mate_[e.u] = e.v;\n        mate_[e.v]\
    \ = e.u;\n    }\n    std::vector<int> ancestors(int x) const {\n        std::vector<int>\
    \ p;\n        for (;;) {\n            p.push_back(x);\n            int u = node_[x].previous.u;\n\
    \            if (u < 0) return p;\n            x = owner_[u];\n        }\n   \
    \ }\n    int fresh() {\n        for (int b=n_; b<2*n_; ++b) if (node_[b].base\
    \ < 0) return b;\n        throw std::logic_error(\"weighted_blossom block capacity\"\
    );\n    }\n    // A tight outer-outer edge either joins two trees or closes an\
    \ odd cycle.\n    bool connect(Arc e) {\n        auto a = ancestors(owner_[e.u]),\
    \ b = ancestors(owner_[e.v]);\n        if (a.back() != b.back()) {\n         \
    \   match(e);\n            for (const auto* path : {&a,&b})\n                for\
    \ (int i=1; i<int(path->size()); i+=2)\n                    match(node_[(*path)[i]].previous);\n\
    \            return true;\n        }\n        int root = a.back();\n        while\
    \ (!a.empty() && !b.empty() && a.back() == b.back()) {\n            root = a.back();\n\
    \            a.pop_back();\n            b.pop_back();\n        }\n        int\
    \ x = fresh();\n        auto& q = node_[x];\n        q.base = node_[root].base;\n\
    \        q.children.push_back(root);\n        for (auto i=a.rbegin(); i!=a.rend();\
    \ ++i) {\n            q.children.push_back(*i);\n            q.cycle.push_back(node_[*i].previous);\n\
    \        }\n        q.cycle.push_back(e);\n        for (int c : b) {\n       \
    \     q.children.push_back(c);\n            q.cycle.push_back(node_[c].previous.reversed());\n\
    \        }\n        for (int c : q.children) {\n            node_[c].parent =\
    \ x;\n            for (int u : node_[c].leaves) {\n                owner_[u] =\
    \ x;\n                q.leaves.push_back(u);\n            }\n        }\n     \
    \   activate(x,node_[root].previous,true);\n        return false;\n    }\n\n \
    \   // Recover the even alternating path inside a zero-price inner blossom.\n\
    \    // Children off that route are matched in pairs but become unlabelled.\n\
    \    void expand(int b) {\n        auto& q = node_[b];\n        const int k =\
    \ int(q.children.size());\n        for (int c : q.children) {\n            auto&\
    \ child = node_[c];\n            child.parent = -1;\n            child.state =\
    \ 0;\n            child.previous = child.crossing = {};\n            for (int\
    \ u : child.leaves) owner_[u] = c;\n        }\n        Arc enter = q.previous;\n\
    \        const int first = owner_[enter.v];\n        int i = int(std::find(q.children.begin(),q.children.end(),first)-q.children.begin());\n\
    \        const int step = i%2 ? 1 : -1;\n        for (int h=0;;++h) {\n      \
    \      const int c = q.children[i];\n            if (h%2) activate(c,enter);\n\
    \            else {\n                node_[c].state = -1;\n                node_[c].previous\
    \ = enter;\n            }\n            if (i == 0) break;\n            int j =\
    \ (i+step+k)%k;\n            enter = step>0 ? q.cycle[i] : q.cycle[j].reversed();\n\
    \            i = j;\n        }\n        q = Block{};\n    }\n\n    bool stage()\
    \ {\n        std::fill(entry_.begin(),entry_.end(),Arc{});\n        for (auto&\
    \ q : node_) {\n            q.state = 0;\n            q.previous = q.crossing\
    \ = {};\n        }\n        int free = -1;\n        for (int b=0; b<2*n_; ++b)\
    \ if (top(b) && mate_[node_[b].base] < 0) {\n            free = node_[b].base;\n\
    \            activate(b,{});\n        }\n        if (free < 0) return false;\n\
    \        for (;;) {\n            // All unmatched vertices have an equal, minimum\
    \ vertex price.\n            enum { stop, grow, join, split } event = stop;\n\
    \            Wide delta = y_[free];\n            Arc e;\n            int blossom\
    \ = -1;\n            for (int v=0; v<n_; ++v) if (!node_[owner_[v]].state && entry_[v].u\
    \ >= 0) {\n                Wide d = slack(entry_[v]);\n                if (d <\
    \ delta) { delta = d; event = grow; e = entry_[v]; }\n            }\n        \
    \    for (int b=0; b<2*n_; ++b) if (top(b)) {\n                const auto& q =\
    \ node_[b];\n                if (q.state == 1 && q.crossing.u >= 0) {\n      \
    \              Wide d = slack(q.crossing)/2;\n                    if (d < delta)\
    \ { delta = d; event = join; e = q.crossing; }\n                } else if (b >=\
    \ n_ && q.state == -1 && q.price/2 < delta) {\n                    delta = q.price/2;\n\
    \                    event = split;\n                    blossom = b;\n      \
    \          }\n            }\n            for (int v=0; v<n_; ++v) y_[v] -= delta*node_[owner_[v]].state;\n\
    \            for (int b=n_; b<2*n_; ++b)\n                if (top(b)) node_[b].price\
    \ += 2*delta*node_[b].state;\n            if (event == stop) return false;\n \
    \           if (event == grow) {\n                auto& q = node_[owner_[e.v]];\n\
    \                q.state = -1;\n                q.previous = e;\n            \
    \    int v = mate_[q.base];\n                activate(owner_[v],{q.base,v});\n\
    \            } else if (event == join) {\n                if (connect(e)) return\
    \ true;\n            } else expand(blossom);\n        }\n    }\n\npublic:\n  \
    \  Search(int n, const std::vector<Edge>& edges, bool capped)\n        : n_(n),\
    \ edges_(edges), id_(n,std::vector<int>(n,-1)), from_(2*n),\n          owner_(n),\
    \ mate_(n,-1), y_(n), node_(2*n), entry_(n) {\n        Wide norm = 0;\n      \
    \  for (auto [u,v,w] : edges) {\n            if (u < 0 || v < 0 || u >= n || v\
    \ >= n)\n                throw std::out_of_range(\"weighted_blossom endpoint\"\
    );\n            norm = std::max(norm,w < 0 ? -Wide(w) : Wide(w));\n        }\n\
    \        if (capped) bonus_ = (n+1)*norm + 1;\n        Wide initial = 0;\n   \
    \     for (int i=0; i<int(edges.size()); ++i) {\n            auto [u,v,w] = edges[i];\n\
    \            if (u == v || w+bonus_ <= 0) continue;\n            int old = id_[u][v];\n\
    \            if (old < 0 || edges[old].weight < w) id_[u][v] = id_[v][u] = i;\n\
    \            initial = std::max(initial,w+bonus_);\n        }\n        for (int\
    \ i=0; i<n; ++i) {\n            y_[i] = initial;\n            owner_[i] = node_[i].base\
    \ = i;\n            node_[i].leaves.push_back(i);\n        }\n    }\n\n    Result\
    \ run(int cap) {\n        Result ans;\n        ans.frontier.push_back(0);\n  \
    \      while ((cap < 0 || int(ans.frontier.size())-1 < cap) && stage()) {\n  \
    \          Wide w = 0;\n            for (int u=0; u<n_; ++u) if (mate_[u] > u)\n\
    \                w += edges_[id_[u][mate_[u]]].weight;\n            ans.frontier.push_back(w);\n\
    \        }\n        for (int u=0; u<n_; ++u) if (mate_[u] > u)\n            ans.ids.push_back(id_[u][mate_[u]]);\n\
    \        ans.weight = ans.frontier.back();\n        // Remove the temporary cardinality\
    \ bonus. In fixed-size mode an\n        // equal shift of both endpoints can be\
    \ absorbed by a free dual.\n        Wide shift = n_ && cap >= 0 && int(ans.ids.size())\
    \ == cap\n            ? *std::min_element(y_.begin(),y_.end()) : 0;\n        ans.cardinality_price\
    \ = 2*(shift-bonus_);\n        for (Wide x : y_) ans.vertex_price.push_back(x-shift);\n\
    \        for (int b=n_; b<2*n_; ++b) if (node_[b].price > 0) {\n            auto&\
    \ q = node_[b];\n            std::sort(q.leaves.begin(),q.leaves.end());\n   \
    \         ans.odd_sets.push_back({std::move(q.leaves),q.price});\n        }\n\
    \        return ans;\n    }\n};\n\n} // namespace detail\n\n// cap = -1: maximum\
    \ weight, allowing the empty matching.\n// cap >= 0: attain as many pairs as possible\
    \ up to cap, then maximize weight.\ninline Result solve(int n, const std::vector<Edge>&\
    \ edges, int cap=-1) {\n    if (n < 0 || cap < -1) throw std::invalid_argument(\"\
    weighted_blossom size\");\n    if (n > 4096 || edges.size() > INT_MAX) throw std::length_error(\"\
    weighted_blossom size\");\n    return detail::Search(n,edges,cap >= 0).run(cap);\n\
    }\n\n} // namespace eez::fast::weighted_blossom\n#line 3 \"tests/weighted_blossom.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/weighted_blossom.cpp\"\n#include <random>\n\
    #line 7 \"tests/weighted_blossom.cpp\"\nusing namespace eez::fast::weighted_blossom;\n\
    const Wide inf=Wide(1)<<115;\nvoid certificate(int n,const std::vector<Edge>&\
    \ e,const Result& z,int cap){\n    assert(int(z.vertex_price.size())==n);\n  \
    \  assert(!z.frontier.empty()&&z.frontier.front()==0&&z.frontier.back()==z.weight);\n\
    \    assert(z.frontier.size()==1+z.ids.size());\n    assert(cap<0 ? z.cardinality_price==0\
    \ : int(z.ids.size())<=cap);\n    std::vector<unsigned char> used(n);\n    Wide\
    \ obj=0,dual=z.cardinality_price*z.ids.size();\n    for(auto y:z.vertex_price){assert(y>=0);dual+=y;}\n\
    \    std::vector<std::vector<Wide>> odd(n,std::vector<Wide>(n));\n    for(auto&\
    \ o:z.odd_sets){\n        assert(o.vertices.size()>=3&&o.vertices.size()%2&&o.price>=0);\n\
    \        auto list=o.vertices;std::sort(list.begin(),list.end());\n        assert(list.front()>=0&&list.back()<n&&std::adjacent_find(list.begin(),list.end())==list.end());\n\
    \        dual+=o.price*(o.vertices.size()/2);\n        for(int x:o.vertices)for(int\
    \ y:o.vertices)odd[x][y]+=o.price;\n    }\n    for(int id:z.ids){\n        assert(0<=id&&id<int(e.size()));\n\
    \        auto [x,y,w]=e[id];assert(x!=y&&!used[x]&&!used[y]);used[x]=used[y]=true;\n\
    \        obj+=w;\n    }\n    assert(obj==z.weight&&dual==2*obj);\n    for(auto\
    \ [x,y,w]:e)if(x!=y)assert(z.vertex_price[x]+z.vertex_price[y]+odd[x][y]+z.cardinality_price>=2*Wide(w));\n\
    }\nstd::vector<Wide> enumerate(int n,const std::vector<Edge>& edges){\n    std::vector<std::vector<Wide>>\
    \ w(n,std::vector<Wide>(n,-inf));\n    for(auto [x,y,c]:edges)if(x!=y)w[x][y]=w[y][x]=std::max(w[x][y],Wide(c));\n\
    \    std::vector<Wide> ans(n/2+1,-inf);\n    auto go=[&](auto&& f,int mask,int\
    \ k,Wide sum)->void{\n        if(!mask){ans[k]=std::max(ans[k],sum);return;}\n\
    \        int x=__builtin_ctz(unsigned(mask));mask^=1<<x;\n        f(f,mask,k,sum);\n\
    \        for(int tail=mask;tail;tail&=tail-1){\n            int y=__builtin_ctz(unsigned(tail));\n\
    \            if(w[x][y]!=-inf)f(f,mask^(1<<y),k+1,sum+w[x][y]);\n        }\n \
    \   };\n    go(go,(1<<n)-1,0,0);\n    return ans;\n}\nvoid check(int n,const std::vector<Edge>&\
    \ e,int cap,const std::vector<Wide>& optimal){\n    auto a=solve(n,e,cap);\n \
    \   certificate(n,e,a,cap);\n    int k=a.ids.size(),rank=0;\n    for(int i=0;i<int(optimal.size());++i)if(optimal[i]!=-inf)rank=i;\n\
    \    if(cap<0)assert(a.weight==*std::max_element(optimal.begin(),optimal.end()));\n\
    \    else assert(k==std::min(cap,rank)&&a.weight==optimal[k]);\n    for(int i=0;i<=k;++i)assert(a.frontier[i]==optimal[i]);\n\
    \    for(int i:a.ids){\n        auto [x,y,w]=e[i];\n        for(int j=0;j<int(e.size());++j){\n\
    \            auto [u,v,z]=e[j];\n            if((x==u&&y==v)||(x==v&&y==u))assert(w>z||(w==z&&i<=j));\n\
    \        }\n    }\n}\nint main(){\n    std::mt19937 rng(192487);\n    for(int\
    \ tc=0;tc<1450;++tc){\n        int n=rng()%10;\n        std::vector<Edge> e;\n\
    \        for(int i=0;i<n;++i)for(int j=i;j<n;++j)if(rng()%4){\n            long\
    \ long w=int(rng()%35)-17;\n            if(tc%17==0)w=rng()%2 ? LLONG_MAX : LLONG_MIN;\n\
    \            e.push_back({i,j,w});\n            if(rng()%4==0)e.push_back({j,i,rng()%2?w:7});\n\
    \        }\n        auto opt=enumerate(n,e);\n        check(n,e,-1,opt);\n   \
    \     check(n,e,int(rng()%(n/2+3)),opt);\n        if(tc%4==0)check(n,e,0,opt);\n\
    \    }\n    std::vector<Edge> odd;\n    for(int i=0;i<11;++i)odd.push_back({i,(i+1)%11,10});\n\
    \    auto z=solve(11,odd);\n    assert(z.weight==50 && !z.odd_sets.empty());\n\
    \    certificate(11,odd,z,-1);\n    int bad=0;\n    try{(void)solve(-1,{});}catch(const\
    \ std::invalid_argument&){++bad;}\n    try{(void)solve(1,{},-2);}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)solve(4097,{});}catch(const std::length_error&){++bad;}\n    try{(void)solve(2,{{0,2,0}});}catch(const\
    \ std::out_of_range&){++bad;}\n    assert(bad==4);\n}\n"
  code: "#include \"../fast/graph/WeightedBlossom.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <climits>\n#include <random>\n#include <vector>\nusing namespace\
    \ eez::fast::weighted_blossom;\nconst Wide inf=Wide(1)<<115;\nvoid certificate(int\
    \ n,const std::vector<Edge>& e,const Result& z,int cap){\n    assert(int(z.vertex_price.size())==n);\n\
    \    assert(!z.frontier.empty()&&z.frontier.front()==0&&z.frontier.back()==z.weight);\n\
    \    assert(z.frontier.size()==1+z.ids.size());\n    assert(cap<0 ? z.cardinality_price==0\
    \ : int(z.ids.size())<=cap);\n    std::vector<unsigned char> used(n);\n    Wide\
    \ obj=0,dual=z.cardinality_price*z.ids.size();\n    for(auto y:z.vertex_price){assert(y>=0);dual+=y;}\n\
    \    std::vector<std::vector<Wide>> odd(n,std::vector<Wide>(n));\n    for(auto&\
    \ o:z.odd_sets){\n        assert(o.vertices.size()>=3&&o.vertices.size()%2&&o.price>=0);\n\
    \        auto list=o.vertices;std::sort(list.begin(),list.end());\n        assert(list.front()>=0&&list.back()<n&&std::adjacent_find(list.begin(),list.end())==list.end());\n\
    \        dual+=o.price*(o.vertices.size()/2);\n        for(int x:o.vertices)for(int\
    \ y:o.vertices)odd[x][y]+=o.price;\n    }\n    for(int id:z.ids){\n        assert(0<=id&&id<int(e.size()));\n\
    \        auto [x,y,w]=e[id];assert(x!=y&&!used[x]&&!used[y]);used[x]=used[y]=true;\n\
    \        obj+=w;\n    }\n    assert(obj==z.weight&&dual==2*obj);\n    for(auto\
    \ [x,y,w]:e)if(x!=y)assert(z.vertex_price[x]+z.vertex_price[y]+odd[x][y]+z.cardinality_price>=2*Wide(w));\n\
    }\nstd::vector<Wide> enumerate(int n,const std::vector<Edge>& edges){\n    std::vector<std::vector<Wide>>\
    \ w(n,std::vector<Wide>(n,-inf));\n    for(auto [x,y,c]:edges)if(x!=y)w[x][y]=w[y][x]=std::max(w[x][y],Wide(c));\n\
    \    std::vector<Wide> ans(n/2+1,-inf);\n    auto go=[&](auto&& f,int mask,int\
    \ k,Wide sum)->void{\n        if(!mask){ans[k]=std::max(ans[k],sum);return;}\n\
    \        int x=__builtin_ctz(unsigned(mask));mask^=1<<x;\n        f(f,mask,k,sum);\n\
    \        for(int tail=mask;tail;tail&=tail-1){\n            int y=__builtin_ctz(unsigned(tail));\n\
    \            if(w[x][y]!=-inf)f(f,mask^(1<<y),k+1,sum+w[x][y]);\n        }\n \
    \   };\n    go(go,(1<<n)-1,0,0);\n    return ans;\n}\nvoid check(int n,const std::vector<Edge>&\
    \ e,int cap,const std::vector<Wide>& optimal){\n    auto a=solve(n,e,cap);\n \
    \   certificate(n,e,a,cap);\n    int k=a.ids.size(),rank=0;\n    for(int i=0;i<int(optimal.size());++i)if(optimal[i]!=-inf)rank=i;\n\
    \    if(cap<0)assert(a.weight==*std::max_element(optimal.begin(),optimal.end()));\n\
    \    else assert(k==std::min(cap,rank)&&a.weight==optimal[k]);\n    for(int i=0;i<=k;++i)assert(a.frontier[i]==optimal[i]);\n\
    \    for(int i:a.ids){\n        auto [x,y,w]=e[i];\n        for(int j=0;j<int(e.size());++j){\n\
    \            auto [u,v,z]=e[j];\n            if((x==u&&y==v)||(x==v&&y==u))assert(w>z||(w==z&&i<=j));\n\
    \        }\n    }\n}\nint main(){\n    std::mt19937 rng(192487);\n    for(int\
    \ tc=0;tc<1450;++tc){\n        int n=rng()%10;\n        std::vector<Edge> e;\n\
    \        for(int i=0;i<n;++i)for(int j=i;j<n;++j)if(rng()%4){\n            long\
    \ long w=int(rng()%35)-17;\n            if(tc%17==0)w=rng()%2 ? LLONG_MAX : LLONG_MIN;\n\
    \            e.push_back({i,j,w});\n            if(rng()%4==0)e.push_back({j,i,rng()%2?w:7});\n\
    \        }\n        auto opt=enumerate(n,e);\n        check(n,e,-1,opt);\n   \
    \     check(n,e,int(rng()%(n/2+3)),opt);\n        if(tc%4==0)check(n,e,0,opt);\n\
    \    }\n    std::vector<Edge> odd;\n    for(int i=0;i<11;++i)odd.push_back({i,(i+1)%11,10});\n\
    \    auto z=solve(11,odd);\n    assert(z.weight==50 && !z.odd_sets.empty());\n\
    \    certificate(11,odd,z,-1);\n    int bad=0;\n    try{(void)solve(-1,{});}catch(const\
    \ std::invalid_argument&){++bad;}\n    try{(void)solve(1,{},-2);}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)solve(4097,{});}catch(const std::length_error&){++bad;}\n    try{(void)solve(2,{{0,2,0}});}catch(const\
    \ std::out_of_range&){++bad;}\n    assert(bad==4);\n}\n"
  dependsOn:
  - fast/graph/WeightedBlossom.hpp
  isVerificationFile: false
  path: tests/weighted_blossom.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_blossom.cpp
layout: document
redirect_from:
- /library/tests/weighted_blossom.cpp
- /library/tests/weighted_blossom.cpp.html
title: tests/weighted_blossom.cpp
---
