---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: fast/optimization/TwoResourceOrder.hpp
    title: "2\u8EF8\u533A\u9593\u534A\u9806\u5E8F\u306E\u6700\u5927\u91CD\u307F\u9396\
      \u30FB\u6700\u5C0F\u53CD\u9396\u5206\u5272\u30FB\u6700\u5C0F\u9396\u88AB\u8986"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/TwoResourceOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/TwoResourceOrder.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"fast/optimization/TwoResourceOrder.hpp\"\n\
    #include <algorithm>\n#line 6 \"fast/optimization/TwoResourceOrder.hpp\"\n#include\
    \ <cstdint>\n#include <iterator>\n#line 9 \"fast/optimization/TwoResourceOrder.hpp\"\
    \n#include <set>\n#include <span>\n#line 12 \"fast/optimization/TwoResourceOrder.hpp\"\
    \n#include <tuple>\n#line 15 \"fast/optimization/TwoResourceOrder.hpp\"\n\nnamespace\
    \ eez::fast {\n\nclass TwoResourceOrder {\npublic:\n    using I=std::int64_t;\n\
    \    using Count=std::uint64_t;\n    using Wide=__int128_t;\n    using WideCount=__uint128_t;\n\
    \    struct Job { I x_begin,x_end,y_begin,y_end,weight; };\n    struct Rules {\n\
    \        bool x_touch=false,y_touch=false;\n        Count x_gap=0,y_gap=0;\n \
    \   };\n    struct Analysis {\n        Wide weight=0;\n        std::vector<int>\
    \ chain;\n        int longest=0;\n        std::vector<int> level;\n    };\n  \
    \  struct Link { int from,to; Count amount; };\n    struct Cover {\n        WideCount\
    \ number=0;\n        std::vector<Count> starts,ends;\n        std::vector<Link>\
    \ links;\n    };\n\nprivate:\n    struct Event { Wide x,y;int id;bool finish;\
    \ };\n    struct Best { Wide weight=0;int prev=-1,depth=0; };\n    static std::vector<Event>\
    \ events(std::span<const Job> jobs,Rules rules) {\n        if(jobs.size()>=std::size_t(std::numeric_limits<int>::max())/2)\n\
    \            throw std::length_error(\"too many two resource jobs\");\n      \
    \  std::vector<Event> out;\n        out.reserve(2*jobs.size());\n        for(int\
    \ i=0;i<static_cast<int>(jobs.size());++i){\n            const auto j=jobs[i];\n\
    \            if(j.x_begin>j.x_end||j.y_begin>j.y_end)\n                throw std::invalid_argument(\"\
    reversed two resource interval\");\n            const Wide x=Wide(j.x_end)+rules.x_gap,y=Wide(j.y_end)+rules.y_gap;\n\
    \            if(rules.x_touch&&rules.y_touch&&x==j.x_begin&&y==j.y_begin)\n  \
    \              throw std::invalid_argument(\"two resource job can precede itself\"\
    );\n            out.push_back({j.x_begin,j.y_begin,i,false});\n            out.push_back({x,y,i,true});\n\
    \        }\n        std::sort(out.begin(),out.end(),[&](Event a,Event b){\n  \
    \          if(a.x!=b.x)return a.x<b.x;\n            if(rules.x_touch&&a.y!=b.y)return\
    \ a.y<b.y;\n            if(a.finish!=b.finish)return rules.x_touch&&rules.y_touch?a.finish:!a.finish;\n\
    \            return a.id<b.id;\n        });\n        return out;\n    }\n\npublic:\n\
    \    // level is the 0-based longest-chain rank of each job, and partitions jobs\
    \ into antichains.\n    static Analysis analyze(std::span<const Job> jobs,Rules\
    \ rules) {\n        const auto schedule=events(jobs,rules);\n        std::vector<Wide>\
    \ ends;\n        ends.reserve(jobs.size());\n        for(Event e:schedule)if(e.finish)ends.push_back(e.y);\n\
    \        std::sort(ends.begin(),ends.end());\n        ends.erase(std::unique(ends.begin(),ends.end()),ends.end());\n\
    \        const auto merge=[](Best a,Best b){\n            const int d=std::max(a.depth,b.depth);\n\
    \            if(b.weight>a.weight||(b.weight==a.weight&&b.prev<a.prev))a=b;\n\
    \            a.depth=d;\n            return a;\n        };\n        eez::daily::SegmentTree<Best,decltype(merge)>\
    \ tree(ends.size(),Best{},merge);\n        Analysis out;\n        out.level.resize(jobs.size());\n\
    \        std::vector<int> pred(jobs.size(),-1);\n        std::vector<Wide> dp(jobs.size());\n\
    \        for(Event e:schedule){\n            const auto m=std::lower_bound(ends.begin(),ends.end(),e.y);\n\
    \            const auto i=std::size_t(m-ends.begin());\n            if(e.finish){\n\
    \                const Best here{dp[e.id],e.id,out.level[e.id]+1};\n         \
    \       tree.set(i,merge(tree.get(i),here));\n            }else{\n           \
    \     const auto r=i+(rules.y_touch&&m!=ends.end()&&*m==e.y);\n              \
    \  const auto best=tree.fold(0,r);\n                dp[e.id]=best.weight+jobs[e.id].weight;\n\
    \                pred[e.id]=best.prev;\n                out.level[e.id]=best.depth;\n\
    \            }\n        }\n        const auto best=tree.all_fold();\n        out.weight=best.weight;\n\
    \        out.longest=best.depth;\n        for(int i=best.prev;i>=0;i=pred[i])out.chain.push_back(i);\n\
    \        std::reverse(out.chain.begin(),out.chain.end());\n        return out;\n\
    \    }\n    static Analysis analyze(std::span<const Job> jobs) {return analyze(jobs,Rules{});}\n\
    \n    // Multiplicities are not expanded. omit copies to cover one copy of each\
    \ job.\n    static Cover minimum_chain_cover(std::span<const Job> jobs,std::span<const\
    \ Count> copies,Rules rules) {\n        if(!copies.empty()&&copies.size()!=jobs.size())\n\
    \            throw std::invalid_argument(\"two resource copy count size\");\n\
    \        const auto schedule=events(jobs,rules);\n        Cover out;\n       \
    \ out.starts.resize(jobs.size(),1);\n        if(!copies.empty())std::copy(copies.begin(),copies.end(),out.starts.begin());\n\
    \        out.ends=out.starts;\n        for(auto c:out.starts)out.number+=c;\n\
    \        std::set<std::pair<Wide,int>> open;\n        for(Event e:schedule){\n\
    \            if(e.finish){\n                if(out.ends[e.id])open.emplace(e.y,e.id);\n\
    \                continue;\n            }\n            auto& need=out.starts[e.id];\n\
    \            while(need){\n                auto i=rules.y_touch?open.upper_bound({e.y,std::numeric_limits<int>::max()}):\n\
    \                                     open.lower_bound({e.y,-1});\n          \
    \      if(i==open.begin())break;\n                --i;\n                const\
    \ int from=i->second;\n                auto& supply=out.ends[from];\n        \
    \        const Count take=std::min(supply,need);\n                out.links.push_back({from,e.id,take});\n\
    \                supply-=take;need-=take;out.number-=take;\n                if(!supply)open.erase(i);\n\
    \            }\n        }\n        return out;\n    }\n    static Cover minimum_chain_cover(std::span<const\
    \ Job> jobs,std::span<const Count> copies={}) {\n        return minimum_chain_cover(jobs,copies,Rules{});\n\
    \    }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/graph/BipartiteMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 11 \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    struct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n\
    \    std::vector<int> left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover,\
    \ right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int\
    \ nr,std::span<const std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
    \    if(nl<0 || nr<0) throw std::invalid_argument(\"negative bipartite size\"\
    );\n    if (nl==inf || edges.size()>std::size_t(inf))\n        throw std::length_error(\"\
    bipartite graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n  \
    \  for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 4 \"tests/two_resource_order.cpp\"\n#include\
    \ <cassert>\n#line 7 \"tests/two_resource_order.cpp\"\n#include <iostream>\n#line\
    \ 9 \"tests/two_resource_order.cpp\"\n#include <numeric>\n#include <random>\n\
    #line 14 \"tests/two_resource_order.cpp\"\n\nusing S=eez::fast::TwoResourceOrder;\n\
    using J=S::Job;\nusing R=S::Rules;\nusing M=S::Count;\nusing W=S::Wide;\nusing\
    \ U=S::WideCount;\nusing I=S::I;\n\nstatic bool precedes(J a,J b,R r){\n    const\
    \ auto ex=W(a.x_end)+r.x_gap,ey=W(a.y_end)+r.y_gap;\n    return (r.x_touch?ex<=b.x_begin:ex<b.x_begin)&&(r.y_touch?ey<=b.y_begin:ey<b.y_begin);\n\
    }\nstatic void check_cover(const std::vector<J>& v,const std::vector<M>& cap,R\
    \ r,const S::Cover& state){\n    assert(state.starts.size()==cap.size()&&state.ends.size()==cap.size());\n\
    \    std::vector<U> in(cap.size()),out(cap.size());\n    std::set<std::pair<int,int>>\
    \ links;\n    for(auto e:state.links){\n        assert(0<=e.from&&e.from<int(v.size())&&0<=e.to&&e.to<int(v.size()));\n\
    \        assert(e.amount>0&&precedes(v[e.from],v[e.to],r));\n        assert(links.emplace(e.from,e.to).second);\n\
    \        out[e.from]+=e.amount;in[e.to]+=e.amount;\n    }\n    U a=0,b=0;\n  \
    \  for(std::size_t i=0;i<cap.size();i++){\n        assert(U(state.starts[i])+in[i]==cap[i]&&U(state.ends[i])+out[i]==cap[i]);\n\
    \        a+=state.starts[i];b+=state.ends[i];\n    }\n    assert(a==state.number&&b==state.number&&state.links.size()<=2*v.size());\n\
    }\nstatic void check(const std::vector<J>& v,const std::vector<M>& cap,R rules,bool\
    \ brute){\n    const int n=static_cast<int>(v.size());\n    std::vector<int> deg(n),topo;\n\
    \    std::vector<std::vector<int>> next(n);\n    for(int i=0;i<n;i++)for(int k=0;k<n;k++)if(precedes(v[i],v[k],rules)){\n\
    \        next[i].push_back(k);++deg[k];\n    }\n    for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);\n\
    \    std::vector<W> dp(n);\n    std::vector<int> level(n);\n    W val=0;\n   \
    \ int longest=0;\n    for(std::size_t j=0;j<topo.size();j++){\n        const int\
    \ i=topo[j];\n        dp[i]+=v[i].weight;\n        val=std::max(val,dp[i]);\n\
    \        longest=std::max(longest,level[i]+1);\n        for(int k:next[i]){\n\
    \            dp[k]=std::max(dp[k],dp[i]);\n            level[k]=std::max(level[k],level[i]+1);\n\
    \            if(--deg[k]==0)topo.push_back(k);\n        }\n    }\n    assert(topo.size()==v.size());\n\
    \    if(brute){\n        W max_w=0;\n        for(unsigned s=0;s<(1u<<n);s++){\n\
    \            bool good=true;\n            W score=0;\n            for(int i=0;i<n;i++)if(s>>i&1){\n\
    \                score+=v[i].weight;\n                for(int j=i+1;j<n;j++)if((s>>j&1)&&!precedes(v[i],v[j],rules)&&!precedes(v[j],v[i],rules))\n\
    \                    good=false;\n            }\n            if(good)max_w=std::max(max_w,score);\n\
    \        }\n        assert(max_w==val);\n    }\n    const auto got=S::analyze(v,rules);\n\
    \    assert(got.weight==val&&got.longest==longest&&got.level==level);\n    W score=0;\n\
    \    for(std::size_t i=0;i<got.chain.size();i++){\n        score+=v[got.chain[i]].weight;\n\
    \        if(i)assert(precedes(v[got.chain[i-1]],v[got.chain[i]],rules));\n   \
    \ }\n    assert(score==got.weight);\n    std::vector<int> owners;\n    for(int\
    \ i=0;i<n;i++)for(M j=0;j<cap[i];j++)owners.push_back(i);\n    const int total=static_cast<int>(owners.size());\n\
    \    std::vector<std::pair<int,int>> edges;\n    for(int i=0;i<total;i++)for(int\
    \ j=0;j<total;j++)\n        if(precedes(v[owners[i]],v[owners[j]],rules))edges.emplace_back(i,j);\n\
    \    const auto matching=eez::daily::bipartite_matching(total,total,edges);\n\
    \    const auto cover=S::minimum_chain_cover(v,cap,rules);\n    assert(cover.number==U(total)-matching.edge_ids.size());\n\
    \    check_cover(v,cap,rules,cover);\n}\n\nint main(){\n    constexpr I L=std::numeric_limits<I>::min(),H=std::numeric_limits<I>::max();\n\
    \    constexpr M B=std::numeric_limits<M>::max();\n    check({}, {},{},true);\n\
    \    check({{L,L,L,L,H},{H,H,H,H,H}},{1,2},{true,true,B,B},true);\n    check({{L,L,L,L,L},{H,H,H,H,H}},{2,1},{true,false,B,B},true);\n\
    \    check({{0,0,2,2,3},{0,0,0,0,2},{0,0,1,1,3}},{3,1,2},{true,false},true);\n\
    \    check({{0,1,0,0,-1},{1,2,0,0,-1},{2,3,0,0,-1}},{2,2,3},{true,true},true);\n\
    \    std::mt19937_64 rng(72390114);\n    for(int k=0;k<9700;k++){\n        const\
    \ int n=k<2300?int(rng()%12):int(rng()%36);\n        const R rules{bool(rng()%2),bool(rng()%2),rng()%5,rng()%5};\n\
    \        std::vector<J> v;\n        std::vector<M> count;\n        for(int i=0;i<n;i++){\n\
    \            I x=I(rng()%21)-10,y=I(rng()%21)-10,dx=I(rng()%6),dy=I(rng()%6);\n\
    \            if(rules.x_touch&&rules.y_touch&&!rules.x_gap&&!rules.y_gap&&!dx&&!dy)dx=1;\n\
    \            const I w=k%29==0?(rng()%2?L:H):I(rng()%21)-10;\n            v.push_back({x,x+dx,y,y+dy,w});\n\
    \            count.push_back(rng()%4);\n        }\n        check(v,count,rules,k<2300);\n\
    \    }\n    {\n        constexpr int n=90000;\n        std::vector<J> v;\n   \
    \     std::vector<M> copies;\n        for(int i=0;i<n;i++){\n            v.push_back({2*i,2*i,2*i,2*i,1});\n\
    \            copies.push_back(B-i%2);\n        }\n        const auto a=S::analyze(v);\n\
    \        const auto c=S::minimum_chain_cover(v,copies);\n        assert(a.weight==n&&a.longest==n&&a.chain.size()==v.size());\n\
    \        assert(c.number==B);\n        check_cover(v,copies,{},c);\n        const\
    \ auto d=S::minimum_chain_cover(std::vector<J>{{0,0,0,0,0},{0,0,0,0,0}},\n   \
    \                                         std::vector<M>{B,B});\n        assert(d.number==U(B)*2);\n\
    \    }\n    bool loop=false,reverse=false;\n    try{S::analyze(std::vector<J>{{0,0,0,0,0}},{true,true});}\n\
    \    catch(const std::invalid_argument&){loop=true;}\n    try{S::minimum_chain_cover(std::vector<J>{{1,0,0,0,0}});}\n\
    \    catch(const std::invalid_argument&){reverse=true;}\n    assert(loop&&reverse);\n\
    \    std::cout<<\"9705 independent chain/antichain/expanded-matching cases, including\
    \ 2305 exhaustive, and 90k compressed jobs\\n\";\n}\n"
  code: "#include \"../fast/optimization/TwoResourceOrder.hpp\"\n#include \"../daily/graph/BipartiteMatching.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iostream>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <set>\n#include <utility>\n#include <vector>\n\nusing S=eez::fast::TwoResourceOrder;\n\
    using J=S::Job;\nusing R=S::Rules;\nusing M=S::Count;\nusing W=S::Wide;\nusing\
    \ U=S::WideCount;\nusing I=S::I;\n\nstatic bool precedes(J a,J b,R r){\n    const\
    \ auto ex=W(a.x_end)+r.x_gap,ey=W(a.y_end)+r.y_gap;\n    return (r.x_touch?ex<=b.x_begin:ex<b.x_begin)&&(r.y_touch?ey<=b.y_begin:ey<b.y_begin);\n\
    }\nstatic void check_cover(const std::vector<J>& v,const std::vector<M>& cap,R\
    \ r,const S::Cover& state){\n    assert(state.starts.size()==cap.size()&&state.ends.size()==cap.size());\n\
    \    std::vector<U> in(cap.size()),out(cap.size());\n    std::set<std::pair<int,int>>\
    \ links;\n    for(auto e:state.links){\n        assert(0<=e.from&&e.from<int(v.size())&&0<=e.to&&e.to<int(v.size()));\n\
    \        assert(e.amount>0&&precedes(v[e.from],v[e.to],r));\n        assert(links.emplace(e.from,e.to).second);\n\
    \        out[e.from]+=e.amount;in[e.to]+=e.amount;\n    }\n    U a=0,b=0;\n  \
    \  for(std::size_t i=0;i<cap.size();i++){\n        assert(U(state.starts[i])+in[i]==cap[i]&&U(state.ends[i])+out[i]==cap[i]);\n\
    \        a+=state.starts[i];b+=state.ends[i];\n    }\n    assert(a==state.number&&b==state.number&&state.links.size()<=2*v.size());\n\
    }\nstatic void check(const std::vector<J>& v,const std::vector<M>& cap,R rules,bool\
    \ brute){\n    const int n=static_cast<int>(v.size());\n    std::vector<int> deg(n),topo;\n\
    \    std::vector<std::vector<int>> next(n);\n    for(int i=0;i<n;i++)for(int k=0;k<n;k++)if(precedes(v[i],v[k],rules)){\n\
    \        next[i].push_back(k);++deg[k];\n    }\n    for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);\n\
    \    std::vector<W> dp(n);\n    std::vector<int> level(n);\n    W val=0;\n   \
    \ int longest=0;\n    for(std::size_t j=0;j<topo.size();j++){\n        const int\
    \ i=topo[j];\n        dp[i]+=v[i].weight;\n        val=std::max(val,dp[i]);\n\
    \        longest=std::max(longest,level[i]+1);\n        for(int k:next[i]){\n\
    \            dp[k]=std::max(dp[k],dp[i]);\n            level[k]=std::max(level[k],level[i]+1);\n\
    \            if(--deg[k]==0)topo.push_back(k);\n        }\n    }\n    assert(topo.size()==v.size());\n\
    \    if(brute){\n        W max_w=0;\n        for(unsigned s=0;s<(1u<<n);s++){\n\
    \            bool good=true;\n            W score=0;\n            for(int i=0;i<n;i++)if(s>>i&1){\n\
    \                score+=v[i].weight;\n                for(int j=i+1;j<n;j++)if((s>>j&1)&&!precedes(v[i],v[j],rules)&&!precedes(v[j],v[i],rules))\n\
    \                    good=false;\n            }\n            if(good)max_w=std::max(max_w,score);\n\
    \        }\n        assert(max_w==val);\n    }\n    const auto got=S::analyze(v,rules);\n\
    \    assert(got.weight==val&&got.longest==longest&&got.level==level);\n    W score=0;\n\
    \    for(std::size_t i=0;i<got.chain.size();i++){\n        score+=v[got.chain[i]].weight;\n\
    \        if(i)assert(precedes(v[got.chain[i-1]],v[got.chain[i]],rules));\n   \
    \ }\n    assert(score==got.weight);\n    std::vector<int> owners;\n    for(int\
    \ i=0;i<n;i++)for(M j=0;j<cap[i];j++)owners.push_back(i);\n    const int total=static_cast<int>(owners.size());\n\
    \    std::vector<std::pair<int,int>> edges;\n    for(int i=0;i<total;i++)for(int\
    \ j=0;j<total;j++)\n        if(precedes(v[owners[i]],v[owners[j]],rules))edges.emplace_back(i,j);\n\
    \    const auto matching=eez::daily::bipartite_matching(total,total,edges);\n\
    \    const auto cover=S::minimum_chain_cover(v,cap,rules);\n    assert(cover.number==U(total)-matching.edge_ids.size());\n\
    \    check_cover(v,cap,rules,cover);\n}\n\nint main(){\n    constexpr I L=std::numeric_limits<I>::min(),H=std::numeric_limits<I>::max();\n\
    \    constexpr M B=std::numeric_limits<M>::max();\n    check({}, {},{},true);\n\
    \    check({{L,L,L,L,H},{H,H,H,H,H}},{1,2},{true,true,B,B},true);\n    check({{L,L,L,L,L},{H,H,H,H,H}},{2,1},{true,false,B,B},true);\n\
    \    check({{0,0,2,2,3},{0,0,0,0,2},{0,0,1,1,3}},{3,1,2},{true,false},true);\n\
    \    check({{0,1,0,0,-1},{1,2,0,0,-1},{2,3,0,0,-1}},{2,2,3},{true,true},true);\n\
    \    std::mt19937_64 rng(72390114);\n    for(int k=0;k<9700;k++){\n        const\
    \ int n=k<2300?int(rng()%12):int(rng()%36);\n        const R rules{bool(rng()%2),bool(rng()%2),rng()%5,rng()%5};\n\
    \        std::vector<J> v;\n        std::vector<M> count;\n        for(int i=0;i<n;i++){\n\
    \            I x=I(rng()%21)-10,y=I(rng()%21)-10,dx=I(rng()%6),dy=I(rng()%6);\n\
    \            if(rules.x_touch&&rules.y_touch&&!rules.x_gap&&!rules.y_gap&&!dx&&!dy)dx=1;\n\
    \            const I w=k%29==0?(rng()%2?L:H):I(rng()%21)-10;\n            v.push_back({x,x+dx,y,y+dy,w});\n\
    \            count.push_back(rng()%4);\n        }\n        check(v,count,rules,k<2300);\n\
    \    }\n    {\n        constexpr int n=90000;\n        std::vector<J> v;\n   \
    \     std::vector<M> copies;\n        for(int i=0;i<n;i++){\n            v.push_back({2*i,2*i,2*i,2*i,1});\n\
    \            copies.push_back(B-i%2);\n        }\n        const auto a=S::analyze(v);\n\
    \        const auto c=S::minimum_chain_cover(v,copies);\n        assert(a.weight==n&&a.longest==n&&a.chain.size()==v.size());\n\
    \        assert(c.number==B);\n        check_cover(v,copies,{},c);\n        const\
    \ auto d=S::minimum_chain_cover(std::vector<J>{{0,0,0,0,0},{0,0,0,0,0}},\n   \
    \                                         std::vector<M>{B,B});\n        assert(d.number==U(B)*2);\n\
    \    }\n    bool loop=false,reverse=false;\n    try{S::analyze(std::vector<J>{{0,0,0,0,0}},{true,true});}\n\
    \    catch(const std::invalid_argument&){loop=true;}\n    try{S::minimum_chain_cover(std::vector<J>{{1,0,0,0,0}});}\n\
    \    catch(const std::invalid_argument&){reverse=true;}\n    assert(loop&&reverse);\n\
    \    std::cout<<\"9705 independent chain/antichain/expanded-matching cases, including\
    \ 2305 exhaustive, and 90k compressed jobs\\n\";\n}\n"
  dependsOn:
  - fast/optimization/TwoResourceOrder.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/two_resource_order.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/two_resource_order.cpp
layout: document
redirect_from:
- /library/tests/two_resource_order.cpp
- /library/tests/two_resource_order.cpp.html
title: tests/two_resource_order.cpp
---
