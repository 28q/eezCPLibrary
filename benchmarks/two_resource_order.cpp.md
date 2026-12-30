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
    }\n\n} // namespace eez::daily\n#line 4 \"benchmarks/two_resource_order.cpp\"\n\
    #include <array>\n#include <cassert>\n#include <chrono>\n#line 9 \"benchmarks/two_resource_order.cpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#line 15 \"benchmarks/two_resource_order.cpp\"\
    \nusing S=eez::fast::TwoResourceOrder;\nusing W=S::Wide;\nusing I=S::I;\nusing\
    \ M=S::Count;\nusing U=S::WideCount;\nusing J=S::Job;\nusing R=S::Rules;\nusing\
    \ Clock=std::chrono::steady_clock;\n\nstatic bool before(J a,J b,R r){\n    const\
    \ auto x=W(a.x_end)+r.x_gap,y=W(a.y_end)+r.y_gap;\n    return (r.x_touch?x<=b.x_begin:x<b.x_begin)&&(r.y_touch?y<=b.y_begin:y<b.y_begin);\n\
    }\nstatic std::pair<W,int> quadratic(const std::vector<J>& jobs,R rules){\n  \
    \  const int n=static_cast<int>(jobs.size());\n    std::vector<int> ord(n);\n\
    \    std::iota(ord.begin(),ord.end(),0);\n    std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){\n        return std::pair{jobs[a].x_begin,jobs[a].y_begin}<std::pair{jobs[b].x_begin,jobs[b].y_begin};\n\
    \    });\n    std::vector<I> score(n);\n    std::vector<int> depth(n);\n    I\
    \ weight=0;\n    int longest=0;\n    for(int i=0;i<n;i++){\n        const auto\
    \ b=jobs[ord[i]];\n        const I x=b.x_begin,y=b.y_begin;\n        I w=0;\n\
    \        int d=0;\n        for(int j=0;j<i;j++){\n            const auto a=jobs[ord[j]];\n\
    \            // Benchmark coordinates/gaps are small enough for the 64-bit implementation.\n\
    \            const I ax=a.x_end+I(rules.x_gap),ay=a.y_end+I(rules.y_gap);\n  \
    \          if((rules.x_touch?ax<=x:ax<x)&&(rules.y_touch?ay<=y:ay<y)){\n     \
    \           w=std::max(w,score[j]);d=std::max(d,depth[j]);\n            }\n  \
    \      }\n        score[i]=w+b.weight;depth[i]=d+1;\n        weight=std::max(weight,score[i]);longest=std::max(longest,depth[i]);\n\
    \    }\n    return {weight,longest};\n}\nstatic std::pair<U,int> explicit_cover(const\
    \ std::vector<J>& jobs,const std::vector<M>& c,R r){\n    std::vector<int> owner;\n\
    \    for(int i=0;i<static_cast<int>(jobs.size());++i)for(M j=0;j<c[i];j++)owner.push_back(i);\n\
    \    const int n=static_cast<int>(owner.size());\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for(int i=0;i<n;i++)for(int j=0;j<n;j++)\n        if(before(jobs[owner[i]],jobs[owner[j]],r))edges.emplace_back(i,j);\n\
    \    const auto m=eez::daily::bipartite_matching(n,n,edges);\n    return {U(n)-m.edge_ids.size(),n};\n\
    }\nstatic void verify_cover(const std::vector<J>& jobs,const std::vector<M>& c,R\
    \ r,const S::Cover& out){\n    std::vector<U> in(c.size()),leave(c.size());\n\
    \    for(auto e:out.links){\n        assert(e.amount&&before(jobs[e.from],jobs[e.to],r));\n\
    \        leave[e.from]+=e.amount;in[e.to]+=e.amount;\n    }\n    U starts=0,ends=0;\n\
    \    for(std::size_t i=0;i<c.size();++i){\n        assert(in[i]+out.starts[i]==c[i]&&leave[i]+out.ends[i]==c[i]);\n\
    \        starts+=out.starts[i];ends+=out.ends[i];\n    }\n    assert(starts==out.number&&ends==out.number);\n\
    }\n\nint main(){\n    std::mt19937_64 rng(204567161);\n    for(auto[n,mode]:{std::pair{8500,0},{3300,1},{1150,2},{50,3}}){\n\
    \        const R rule{mode!=0,mode==2,0,0};\n        std::vector<J> jobs;\n  \
    \      std::vector<M> copies;\n        for(int i=0;i<n;i++){\n            const\
    \ I x=I(rng()%200000),y=I(rng()%200000);\n            jobs.push_back({x,x+1+I(rng()%2100),y,y+1+I(rng()%2000),I(rng()%2001)-1000});\n\
    \            copies.push_back(mode==2?1+rng()%4:1);\n        }\n        const\
    \ auto expected=quadratic(jobs,rule);\n        const auto expected_cover=mode==0?std::pair<U,int>{0,0}:explicit_cover(jobs,copies,rule);\n\
    \        std::array<std::vector<double>,4> ms;\n        for(int run=0;run<5;run++)for(int\
    \ k=0;k<(mode==0?2:4);k++){\n            const int method=(run+k)%(mode==0?2:4);\n\
    \            const auto start=Clock::now();\n            Clock::time_point end;\n\
    \            if(method==0){\n                const auto out=quadratic(jobs,rule);\n\
    \                end=Clock::now();\n                assert(out==expected);\n \
    \           }else if(method==1){\n                const auto out=S::analyze(jobs,rule);\n\
    \                end=Clock::now();\n                assert(out.weight==expected.first&&out.longest==expected.second);\n\
    \                W score=0;\n                for(std::size_t j=0;j<out.chain.size();j++){\n\
    \                    score+=jobs[out.chain[j]].weight;\n                    if(j)assert(before(jobs[out.chain[j-1]],jobs[out.chain[j]],rule));\n\
    \                }\n                assert(score==out.weight);\n            }else\
    \ if(method==2){\n                const auto out=explicit_cover(jobs,copies,rule);\n\
    \                end=Clock::now();\n                assert(out==expected_cover);\n\
    \            }else{\n                const auto out=S::minimum_chain_cover(jobs,copies,rule);\n\
    \                end=Clock::now();\n                assert(out.number==expected_cover.first);\n\
    \                verify_cover(jobs,copies,rule,out);\n            }\n        \
    \    ms[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \        }\n        for(auto& t:ms)std::sort(t.begin(),t.end());\n        std::cout<<\"\
    n=\"<<n<<\" expanded=\"<<expected_cover.second<<\" analyze \"\n              \
    \   <<ms[0][2]<<\"/\"<<ms[1][2];\n        if(mode)std::cout<<\" cover \"<<ms[2][2]<<\"\
    /\"<<ms[3][2];\n        std::cout<<\"ms\\n\"<<std::flush;\n    }\n}\n"
  code: "#include \"../fast/optimization/TwoResourceOrder.hpp\"\n#include \"../daily/graph/BipartiteMatching.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <chrono>\n\
    #include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <tuple>\n#include <utility>\n#include <vector>\nusing\
    \ S=eez::fast::TwoResourceOrder;\nusing W=S::Wide;\nusing I=S::I;\nusing M=S::Count;\n\
    using U=S::WideCount;\nusing J=S::Job;\nusing R=S::Rules;\nusing Clock=std::chrono::steady_clock;\n\
    \nstatic bool before(J a,J b,R r){\n    const auto x=W(a.x_end)+r.x_gap,y=W(a.y_end)+r.y_gap;\n\
    \    return (r.x_touch?x<=b.x_begin:x<b.x_begin)&&(r.y_touch?y<=b.y_begin:y<b.y_begin);\n\
    }\nstatic std::pair<W,int> quadratic(const std::vector<J>& jobs,R rules){\n  \
    \  const int n=static_cast<int>(jobs.size());\n    std::vector<int> ord(n);\n\
    \    std::iota(ord.begin(),ord.end(),0);\n    std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){\n        return std::pair{jobs[a].x_begin,jobs[a].y_begin}<std::pair{jobs[b].x_begin,jobs[b].y_begin};\n\
    \    });\n    std::vector<I> score(n);\n    std::vector<int> depth(n);\n    I\
    \ weight=0;\n    int longest=0;\n    for(int i=0;i<n;i++){\n        const auto\
    \ b=jobs[ord[i]];\n        const I x=b.x_begin,y=b.y_begin;\n        I w=0;\n\
    \        int d=0;\n        for(int j=0;j<i;j++){\n            const auto a=jobs[ord[j]];\n\
    \            // Benchmark coordinates/gaps are small enough for the 64-bit implementation.\n\
    \            const I ax=a.x_end+I(rules.x_gap),ay=a.y_end+I(rules.y_gap);\n  \
    \          if((rules.x_touch?ax<=x:ax<x)&&(rules.y_touch?ay<=y:ay<y)){\n     \
    \           w=std::max(w,score[j]);d=std::max(d,depth[j]);\n            }\n  \
    \      }\n        score[i]=w+b.weight;depth[i]=d+1;\n        weight=std::max(weight,score[i]);longest=std::max(longest,depth[i]);\n\
    \    }\n    return {weight,longest};\n}\nstatic std::pair<U,int> explicit_cover(const\
    \ std::vector<J>& jobs,const std::vector<M>& c,R r){\n    std::vector<int> owner;\n\
    \    for(int i=0;i<static_cast<int>(jobs.size());++i)for(M j=0;j<c[i];j++)owner.push_back(i);\n\
    \    const int n=static_cast<int>(owner.size());\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for(int i=0;i<n;i++)for(int j=0;j<n;j++)\n        if(before(jobs[owner[i]],jobs[owner[j]],r))edges.emplace_back(i,j);\n\
    \    const auto m=eez::daily::bipartite_matching(n,n,edges);\n    return {U(n)-m.edge_ids.size(),n};\n\
    }\nstatic void verify_cover(const std::vector<J>& jobs,const std::vector<M>& c,R\
    \ r,const S::Cover& out){\n    std::vector<U> in(c.size()),leave(c.size());\n\
    \    for(auto e:out.links){\n        assert(e.amount&&before(jobs[e.from],jobs[e.to],r));\n\
    \        leave[e.from]+=e.amount;in[e.to]+=e.amount;\n    }\n    U starts=0,ends=0;\n\
    \    for(std::size_t i=0;i<c.size();++i){\n        assert(in[i]+out.starts[i]==c[i]&&leave[i]+out.ends[i]==c[i]);\n\
    \        starts+=out.starts[i];ends+=out.ends[i];\n    }\n    assert(starts==out.number&&ends==out.number);\n\
    }\n\nint main(){\n    std::mt19937_64 rng(204567161);\n    for(auto[n,mode]:{std::pair{8500,0},{3300,1},{1150,2},{50,3}}){\n\
    \        const R rule{mode!=0,mode==2,0,0};\n        std::vector<J> jobs;\n  \
    \      std::vector<M> copies;\n        for(int i=0;i<n;i++){\n            const\
    \ I x=I(rng()%200000),y=I(rng()%200000);\n            jobs.push_back({x,x+1+I(rng()%2100),y,y+1+I(rng()%2000),I(rng()%2001)-1000});\n\
    \            copies.push_back(mode==2?1+rng()%4:1);\n        }\n        const\
    \ auto expected=quadratic(jobs,rule);\n        const auto expected_cover=mode==0?std::pair<U,int>{0,0}:explicit_cover(jobs,copies,rule);\n\
    \        std::array<std::vector<double>,4> ms;\n        for(int run=0;run<5;run++)for(int\
    \ k=0;k<(mode==0?2:4);k++){\n            const int method=(run+k)%(mode==0?2:4);\n\
    \            const auto start=Clock::now();\n            Clock::time_point end;\n\
    \            if(method==0){\n                const auto out=quadratic(jobs,rule);\n\
    \                end=Clock::now();\n                assert(out==expected);\n \
    \           }else if(method==1){\n                const auto out=S::analyze(jobs,rule);\n\
    \                end=Clock::now();\n                assert(out.weight==expected.first&&out.longest==expected.second);\n\
    \                W score=0;\n                for(std::size_t j=0;j<out.chain.size();j++){\n\
    \                    score+=jobs[out.chain[j]].weight;\n                    if(j)assert(before(jobs[out.chain[j-1]],jobs[out.chain[j]],rule));\n\
    \                }\n                assert(score==out.weight);\n            }else\
    \ if(method==2){\n                const auto out=explicit_cover(jobs,copies,rule);\n\
    \                end=Clock::now();\n                assert(out==expected_cover);\n\
    \            }else{\n                const auto out=S::minimum_chain_cover(jobs,copies,rule);\n\
    \                end=Clock::now();\n                assert(out.number==expected_cover.first);\n\
    \                verify_cover(jobs,copies,rule,out);\n            }\n        \
    \    ms[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \        }\n        for(auto& t:ms)std::sort(t.begin(),t.end());\n        std::cout<<\"\
    n=\"<<n<<\" expanded=\"<<expected_cover.second<<\" analyze \"\n              \
    \   <<ms[0][2]<<\"/\"<<ms[1][2];\n        if(mode)std::cout<<\" cover \"<<ms[2][2]<<\"\
    /\"<<ms[3][2];\n        std::cout<<\"ms\\n\"<<std::flush;\n    }\n}\n"
  dependsOn:
  - fast/optimization/TwoResourceOrder.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: benchmarks/two_resource_order.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/two_resource_order.cpp
layout: document
redirect_from:
- /library/benchmarks/two_resource_order.cpp
- /library/benchmarks/two_resource_order.cpp.html
title: benchmarks/two_resource_order.cpp
---
