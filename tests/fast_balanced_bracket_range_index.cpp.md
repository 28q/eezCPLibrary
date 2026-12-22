---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: fast/string/BalancedBracketRangeIndex.hpp
    title: "\u533A\u9593\u5185\u306E\u6B63\u3057\u3044\u62EC\u5F27\u90E8\u5206\u6587\
      \u5B57\u5217\u306E\u500B\u6570\u3068\u6700\u9577\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/string/BalancedBracketRangeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/BalancedBracketRangeIndex.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ExtremumTie { earliest, latest };\n\ntemplate<class T, class Compare = std::less<T>,\
    \ ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex {\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use a byte type instead of vector<bool>\");\n    static constexpr int\
    \ block = 64;\n    std::vector<T> values_;\n    [[no_unique_address]] Compare\
    \ compare_;\n    std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>>\
    \ top_;\n\n    // If equivalent, wins from the first/second range give the requested\
    \ stable tie,\n    // even when two sparse intervals overlap: the common part\
    \ selects identically.\n    int pick(int a, int b) const {\n        if constexpr\
    \ (Tie == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct\
    \ Segment { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"fast/string/BalancedBracketRangeIndex.hpp\"\
    \n#include <cassert>\n#line 13 \"fast/string/BalancedBracketRangeIndex.hpp\"\n\
    #include <string_view>\n#line 16 \"fast/string/BalancedBracketRangeIndex.hpp\"\
    \n\nnamespace eez::fast {\n\nstruct BalancedBracketRangeAnswer {\n    std::uint64_t\
    \ count=0;\n    std::optional<std::pair<std::size_t,std::size_t>> longest;\n \
    \   friend bool operator==(const BalancedBracketRangeAnswer&,const BalancedBracketRangeAnswer&)=default;\n\
    };\n\nclass BalancedBracketRangeIndex {\n    using U=std::uint64_t;\n    struct\
    \ Interval {\n        int l=0,r=0;\n        bool empty() const { return l==r;\
    \ }\n    };\n    struct Better {\n        bool operator()(Interval a,Interval\
    \ b) const {\n            const auto len_a=a.r-a.l,len_b=b.r-b.l;\n          \
    \  return len_a!=len_b ? len_a>len_b : a.l<b.l;\n        }\n    };\n    struct\
    \ Profile {\n        U count=0;\n        Interval longest;\n        void add(Profile\
    \ b) {\n            count+=b.count;\n            if (Better{}(b.longest,longest))\
    \ longest=b.longest;\n        }\n    };\n    struct Node {\n        int l=0,r=0,parent=0,order=0;\n\
    \        U inside=0;  // excludes this node's own primitive pair\n    };\n\n \
    \   using RMQ=eez::daily::RangeExtremumIndex<Interval,Better>;\n    std::vector<Node>\
    \ nodes_{1}; // 0 joins unrelated runs, but is never a sibling group.\n    std::vector<int>\
    \ owner_,offset_,children_,runs_;\n    std::vector<U> child_prefix_,run_prefix_,left_path_,right_path_;\n\
    \    std::optional<eez::daily::HeavyLightDecomposition> tree_;\n    RMQ left_best_,right_best_,run_best_;\n\
    \n    static void check_size(std::size_t n) {\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"balanced bracket range size\");\n    }\n\
    \    static U triangle(int n) { return U(n)*(U(n)+1)/2; }\n    int degree(int\
    \ p) const { return offset_[p+1]-offset_[p]; }\n    Profile siblings(int p,int\
    \ l,int r) const {\n        if (l==r) return {};\n        assert(p>0&&0<=l&&l<r&&r<=degree(p));\n\
    \        const auto base=offset_[p];\n        const auto children=child_prefix_[base+r-1]-(l?child_prefix_[base+l-1]:0);\n\
    \        return {children+triangle(r-l),{nodes_[children_[base+l]].l,nodes_[children_[base+r-1]].r}};\n\
    \    }\n    Profile inside(int p) const { return siblings(p,0,degree(p)); }\n\n\
    \    Profile clipped_side(int p,int u,int bound,bool prefix) const {\n       \
    \ // Count strict full siblings along the owner path. Maxima are edge labels.\n\
    \        const auto& sums=prefix?left_path_:right_path_;\n        const auto&\
    \ maxima=prefix?left_best_:right_best_;\n        Profile out{sums[u]-sums[p],{}};\n\
    \        tree_->for_each_path(p,u,[&](auto piece) {\n            const auto hit=*maxima.extremum(piece.l,piece.r);\n\
    \            if (Better{}(hit,out.longest)) out.longest=hit;\n        },true);\n\
    \        const auto& x=nodes_[u];\n        if (bound==(prefix?x.r:x.l)) {\n  \
    \          out.add(inside(u));\n            // The owner's pair is now complete:\
    \ add exactly the sibling\n            // concatenations that include it. No other\
    \ path edge aligns.\n            if (u!=p) {\n                const auto extra=prefix\n\
    \                    ? siblings(x.parent,0,x.order+1) : siblings(x.parent,x.order,degree(x.parent));\n\
    \                out.add({static_cast<U>(prefix?x.order+1:degree(x.parent)-x.order),extra.longest});\n\
    \            }\n        }\n        return out;\n    }\n\n    Profile within_run(int\
    \ l,int r) const {\n        const int u=owner_[l],v=owner_[r-1];\n        assert(u>0&&v>0);\n\
    \        if (u==v) {\n            const auto& x=nodes_[u];\n            return\
    \ l==x.l&&r==x.r?Profile{x.inside+1,{l,r}}:Profile{};\n        }\n        const\
    \ int p=tree_->lca(u,v);\n        const int d=tree_->depth(p);\n        const\
    \ int a=u==p?-1:tree_->ancestor(u,tree_->depth(u)-d-1);\n        const int b=v==p?-1:tree_->ancestor(v,tree_->depth(v)-d-1);\n\
    \        const bool left_partial=a>=0&&l!=nodes_[a].l;\n        const bool right_partial=b>=0&&r!=nodes_[b].r;\n\
    \        const int first=a<0?0:nodes_[a].order+int(left_partial);\n        const\
    \ int last=b<0?degree(p):nodes_[b].order+int(!right_partial);\n        auto result=siblings(p,first,last);\n\
    \        if (left_partial) result.add(clipped_side(a,u,l,false));\n        if\
    \ (right_partial) result.add(clipped_side(b,v,r,true));\n        return result;\n\
    \    }\n    Profile range(int l,int r) const {\n        if (l==r) return {};\n\
    \        const auto a=std::upper_bound(runs_.begin(),runs_.end(),l,\n        \
    \    [&](int value,int u){return value<nodes_[u].r;});\n        const auto b=std::lower_bound(runs_.begin(),runs_.end(),r,\n\
    \            [&](int u,int value){return nodes_[u].l<value;});\n        if (a>=b)\
    \ return {};\n        int i=static_cast<int>(a-runs_.begin()),j=static_cast<int>(b-runs_.begin());\n\
    \        const int first=runs_[i],last=runs_[j-1];\n        if (first==last) {\n\
    \            const auto& run=nodes_[first];\n            if (l<=run.l&&r>=run.r)\
    \ return {run.inside,{run.l,run.r}};\n            return within_run(std::max(l,run.l),std::min(r,run.r));\n\
    \        }\n        Profile result;\n        if (l>nodes_[first].l) {result.add(clipped_side(first,owner_[l],l,false));++i;}\n\
    \        if (r<nodes_[last].r) {result.add(clipped_side(last,owner_[r-1],r,true));--j;}\n\
    \        if (i<j) result.add({run_prefix_[j]-run_prefix_[i],*run_best_.extremum(i,j)});\n\
    \        return result;\n    }\n\n    void build(std::span<const int> symbols)\
    \ {\n        check_size(symbols.size());\n        const int n=static_cast<int>(symbols.size());\n\
    \        owner_.assign(n,-1);\n        std::vector<int> ends(n,-1),open;\n   \
    \     for (int i=0;i<n;++i) {\n            const int c=symbols[i];\n         \
    \   if (c>0) open.push_back(i);\n            else if (c<0&&!open.empty()&&std::int64_t(symbols[open.back()])+c==0)\
    \ {\n                ends[open.back()]=i+1;\n                open.pop_back();\n\
    \            } else open.clear(); // Separator or incompatible closing bracket.\n\
    \        }\n        // Only already matched pairs can be ancestors. A discarded\
    \ opening\n        // may have had matched descendants, which must survive as\
    \ new roots.\n        open.clear();\n        for (int i=0;i<n;++i) if (ends[i]>=0)\
    \ {\n            while (!open.empty()&&nodes_[open.back()].r<=i) open.pop_back();\n\
    \            if (open.empty()) {\n                if (!runs_.empty()&&nodes_[runs_.back()].r==i)\
    \ nodes_[runs_.back()].r=ends[i];\n                else {\n                  \
    \  runs_.push_back(static_cast<int>(nodes_.size()));\n                    nodes_.push_back({i,ends[i]});\n\
    \                }\n            }\n            const int p=open.empty()?runs_.back():open.back();\n\
    \            const int u=static_cast<int>(nodes_.size());\n            nodes_.push_back({i,ends[i],p});\n\
    \            owner_[i]=owner_[ends[i]-1]=u;\n            open.push_back(u);\n\
    \        }\n        const int m=static_cast<int>(nodes_.size());\n        offset_.assign(static_cast<std::size_t>(m)+1,0);\n\
    \        for (int i=1;i<m;++i) ++offset_[nodes_[i].parent+1];\n        for (int\
    \ i=0;i<m;++i) offset_[i+1]+=offset_[i];\n        auto cursor=offset_;\n     \
    \   children_.resize(m-1);\n        std::vector<std::pair<int,int>> edges;\n \
    \       edges.reserve(m-1);\n        for (int u=1;u<m;++u) {\n            const\
    \ int p=nodes_[u].parent;\n            nodes_[u].order=cursor[p]-offset_[p];\n\
    \            children_[cursor[p]++]=u;\n            edges.emplace_back(p,u);\n\
    \        }\n        child_prefix_.resize(children_.size());\n        for (int\
    \ u=m;--u;) {\n            U c=0;\n            for (int i=offset_[u];i<offset_[u+1];++i)\
    \ {\n                c+=nodes_[children_[i]].inside;\n                child_prefix_[i]=c;\n\
    \            }\n            nodes_[u].inside=c+triangle(degree(u));\n        }\n\
    \        tree_.emplace(m,edges);\n        left_path_.resize(m);right_path_.resize(m);\n\
    \        std::vector<Interval> left(m),right(m),top;\n        top.reserve(runs_.size());\n\
    \        for (int u=1;u<m;++u) {\n            const auto& x=nodes_[u];\n     \
    \       if (!x.parent) continue;\n            const auto a=siblings(x.parent,0,x.order);\n\
    \            const auto b=siblings(x.parent,x.order+1,degree(x.parent));\n   \
    \         left_path_[u]=left_path_[x.parent]+a.count;\n            right_path_[u]=right_path_[x.parent]+b.count;\n\
    \            const int i=tree_->position(u);\n            left[i]=a.longest;right[i]=b.longest;\n\
    \        }\n        left_best_=RMQ(std::move(left));\n        right_best_=RMQ(std::move(right));\n\
    \        run_prefix_.push_back(0);\n        for (int run:runs_) {\n          \
    \  run_prefix_.push_back(run_prefix_.back()+nodes_[run].inside);\n           \
    \ top.push_back({nodes_[run].l,nodes_[run].r});\n        }\n        run_best_=RMQ(std::move(top));\n\
    \    }\n\npublic:\n    // Positive: opening bracket. Its negation is the closing\
    \ bracket. Zero separates.\n    explicit BalancedBracketRangeIndex(std::span<const\
    \ int> symbols) { build(symbols); }\n\n    // Common ASCII bracket types. Any\
    \ other character is a separator.\n    explicit BalancedBracketRangeIndex(std::string_view\
    \ text) {\n        check_size(text.size());\n        std::vector<int> code;\n\
    \        code.reserve(text.size());\n        for (char c:text) {\n           \
    \ switch (c) {\n            case '(': code.push_back(1);break;\n            case\
    \ ')': code.push_back(-1);break;\n            case '[': code.push_back(2);break;\n\
    \            case ']': code.push_back(-2);break;\n            case '{': code.push_back(3);break;\n\
    \            case '}': code.push_back(-3);break;\n            case '<': code.push_back(4);break;\n\
    \            case '>': code.push_back(-4);break;\n            default:  code.push_back(0);break;\n\
    \            }\n        }\n        build(code);\n    }\n\n    std::size_t size()\
    \ const { return owner_.size(); }\n    BalancedBracketRangeAnswer query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r||r>size()) throw std::out_of_range(\"\
    balanced bracket range\");\n        const auto p=range(static_cast<int>(l),static_cast<int>(r));\n\
    \        BalancedBracketRangeAnswer out{p.count,std::nullopt};\n        if (!p.longest.empty())\
    \ out.longest.emplace(p.longest.l,p.longest.r);\n        return out;\n    }\n\
    };\n\n} // namespace eez::fast\n#line 6 \"tests/fast_balanced_bracket_range_index.cpp\"\
    \n#include <iostream>\n#line 8 \"tests/fast_balanced_bracket_range_index.cpp\"\
    \n#include <random>\n#line 10 \"tests/fast_balanced_bracket_range_index.cpp\"\n\
    #include <string>\n#line 13 \"tests/fast_balanced_bracket_range_index.cpp\"\n\n\
    using namespace eez::fast;\n\nnamespace {\n\nusing Result=BalancedBracketRangeAnswer;\n\
    using Interval=std::pair<std::size_t,std::size_t>;\n\nResult brute(const std::vector<int>&\
    \ source,std::size_t l,std::size_t r) {\n    Result answer;\n    std::vector<int>\
    \ local;\n    local.reserve(r-l);\n    for (auto i=l;i<r;++i) {\n        local.clear();\n\
    \        for (auto j=i;j<r;++j) {\n            const int t=source[j];\n      \
    \      if (t>0) local.push_back(t);\n            else if (t<0&&!local.empty()&&std::int64_t(t)+local.back()==0)\
    \ local.pop_back();\n            else break;\n            if (local.empty()) {\n\
    \                ++answer.count;\n                if (!answer.longest||j+1-i>answer.longest->second-answer.longest->first)\n\
    \                    answer.longest.emplace(i,j+1);\n            }\n        }\n\
    \    }\n    return answer;\n}\n\ntemplate<class Error,class F>\nvoid throws(F\
    \ f) {\n    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid\
    \ boundary_tests() {\n    const BalancedBracketRangeIndex empty{std::string_view{}};\n\
    \    assert(empty.size()==0&&empty.query(0,0)==Result{});\n    throws<std::out_of_range>([&]{(void)empty.query(0,1);});\n\
    \    throws<std::out_of_range>([&]{(void)empty.query(1,0);});\n    const BalancedBracketRangeIndex\
    \ literal(\"([])[]x{}<>\");\n    assert(literal.size()==11);\n    assert((literal.query(0,11)==Result{7,Interval(0,6)}));\n\
    \    assert((literal.query(1,11)==Result{5,Interval(7,11)}));\n    assert((literal.query(7,11)==Result{3,Interval(7,11)}));\n\
    \    assert(literal.query(6,7)==Result{});\n    throws<std::out_of_range>([&]{(void)literal.query(7,12);});\n\
    \    throws<std::out_of_range>([&]{(void)literal.query(8,7);});\n\n    const BalancedBracketRangeIndex\
    \ tie(\"()z{}\");\n    assert((tie.query(0,5)==Result{2,Interval(0,2)}));\n  \
    \  assert((tie.query(1,5)==Result{1,Interval(3,5)}));\n    const BalancedBracketRangeIndex\
    \ mismatch(\"([)]()\");\n    assert((mismatch.query(0,6)==Result{1,Interval(4,6)}));\n\
    \    const BalancedBracketRangeIndex valid_descendant(\"([[]})[<>]\");\n    assert((valid_descendant.query(0,10)==Result{3,Interval(6,10)}));\n\
    \    assert((valid_descendant.query(0,6)==Result{1,Interval(2,4)}));\n\n    const\
    \ int high=std::numeric_limits<int>::max(),low=std::numeric_limits<int>::min();\n\
    \    std::vector<int> type{high,-high,low,high,1,-1,2,-2,-high,0,3,-3};\n    const\
    \ BalancedBracketRangeIndex all_types(type);\n    for (std::size_t r=0;r<=type.size();++r)\
    \ for (std::size_t l=0;l<=r;++l)\n        assert(all_types.query(l,r)==brute(type,l,r));\n\
    \    const auto expected=all_types.query(0,type.size());\n    const auto n=type.size();\n\
    \    type.assign(type.size(),0);\n    assert(all_types.query(0,n)==expected);\n\
    }\n\nstd::size_t wide() {\n    constexpr std::size_t k=116000,n=2*k;\n    std::vector<int>\
    \ deep(n,1),flat(n);\n    std::fill(deep.begin()+k,deep.end(),-1);\n    for (std::size_t\
    \ i=0;i<k;++i) {\n        const auto type=static_cast<int>(1+i%5);\n        flat[2*i]=type;flat[2*i+1]=-type;\n\
    \    }\n    const BalancedBracketRangeIndex nested(deep),siblings(flat);\n   \
    \ const auto tri=[](std::size_t m){return std::uint64_t(m)*(m+1)/2;};\n    assert((nested.query(0,n)==Result{k,Interval(0,n)}));\n\
    \    assert((siblings.query(0,n)==Result{tri(k),Interval(0,n)}));\n    assert(siblings.query(0,n).count>std::numeric_limits<std::uint32_t>::max());\n\
    \    std::mt19937_64 rng(222017);\n    for (std::size_t i=0;i<11000;++i) {\n \
    \       auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%5==0) r=std::min(n,l+i%23);\n        const auto a=l<k&&r>k?std::min(k-l,r-k):0;\n\
    \        Result deep_expect;\n        if (a) {deep_expect.count=a;deep_expect.longest.emplace(k-a,k+a);}\n\
    \        assert(nested.query(l,r)==deep_expect);\n        const auto first=(l+1)/2,last=r/2;\n\
    \        Result flat_expect;\n        if (first<last) {flat_expect.count=tri(last-first);flat_expect.longest.emplace(first*2,last*2);}\n\
    \        assert(siblings.query(l,r)==flat_expect);\n    }\n    return 22000;\n\
    }\n\n} // namespace\n\nint main() {\n    boundary_tests();\n    std::size_t checks=wide();\n\
    \    for (std::size_t n=0,number=1;n<=6;++n,number*=5) {\n        for (std::size_t\
    \ id=0;id<number;++id) {\n            std::vector<int> s;\n            for (auto\
    \ z=id;s.size()<n;z/=5) s.push_back(static_cast<int>(z%5)-2);\n            const\
    \ BalancedBracketRangeIndex tree(s);\n            assert(tree.size()==n);\n  \
    \          for (std::size_t r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {\n \
    \               assert(tree.query(l,r)==brute(s,l,r));\n                ++checks;\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(222020);\n    for (int\
    \ run=0;run<2200;++run) {\n        std::vector<int> s(rng()%100);\n        for\
    \ (auto& x:s) x=static_cast<int>(rng()%9)-4;\n        // Intentionally test deep\
    \ mixed siblings and multiply nested spans;\n        // uniform random brackets\
    \ alone create mostly tiny runs.\n        if (run%3==0) {\n            std::vector<int>\
    \ wrapped;\n            for (int j=0;j<12;++j) wrapped.push_back(j%3+1);\n   \
    \         for (int j=0;j<20;++j) {\n                const auto p=1+static_cast<int>(rng()%4);\n\
    \                wrapped.push_back(p);wrapped.push_back(-p);\n            }\n\
    \            for (int j=12;j--;) wrapped.push_back(-(j%3+1));\n            s.insert(s.begin()+s.size()/2,wrapped.begin(),wrapped.end());\n\
    \        }\n        const BalancedBracketRangeIndex tree(s);\n        for (int\
    \ j=0;j<42;++j) {\n            auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);\n\
    \            if (l>r) std::swap(l,r);\n            assert(tree.query(l,r)==brute(s,l,r));\n\
    \            ++checks;\n        }\n    }\n    std::cout<<checks<<\" exact balanced\
    \ bracket range outcomes\\n\";\n}\n"
  code: "#include \"../fast/string/BalancedBracketRangeIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n#include <stdexcept>\n#include <string>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::fast;\n\nnamespace\
    \ {\n\nusing Result=BalancedBracketRangeAnswer;\nusing Interval=std::pair<std::size_t,std::size_t>;\n\
    \nResult brute(const std::vector<int>& source,std::size_t l,std::size_t r) {\n\
    \    Result answer;\n    std::vector<int> local;\n    local.reserve(r-l);\n  \
    \  for (auto i=l;i<r;++i) {\n        local.clear();\n        for (auto j=i;j<r;++j)\
    \ {\n            const int t=source[j];\n            if (t>0) local.push_back(t);\n\
    \            else if (t<0&&!local.empty()&&std::int64_t(t)+local.back()==0) local.pop_back();\n\
    \            else break;\n            if (local.empty()) {\n                ++answer.count;\n\
    \                if (!answer.longest||j+1-i>answer.longest->second-answer.longest->first)\n\
    \                    answer.longest.emplace(i,j+1);\n            }\n        }\n\
    \    }\n    return answer;\n}\n\ntemplate<class Error,class F>\nvoid throws(F\
    \ f) {\n    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid\
    \ boundary_tests() {\n    const BalancedBracketRangeIndex empty{std::string_view{}};\n\
    \    assert(empty.size()==0&&empty.query(0,0)==Result{});\n    throws<std::out_of_range>([&]{(void)empty.query(0,1);});\n\
    \    throws<std::out_of_range>([&]{(void)empty.query(1,0);});\n    const BalancedBracketRangeIndex\
    \ literal(\"([])[]x{}<>\");\n    assert(literal.size()==11);\n    assert((literal.query(0,11)==Result{7,Interval(0,6)}));\n\
    \    assert((literal.query(1,11)==Result{5,Interval(7,11)}));\n    assert((literal.query(7,11)==Result{3,Interval(7,11)}));\n\
    \    assert(literal.query(6,7)==Result{});\n    throws<std::out_of_range>([&]{(void)literal.query(7,12);});\n\
    \    throws<std::out_of_range>([&]{(void)literal.query(8,7);});\n\n    const BalancedBracketRangeIndex\
    \ tie(\"()z{}\");\n    assert((tie.query(0,5)==Result{2,Interval(0,2)}));\n  \
    \  assert((tie.query(1,5)==Result{1,Interval(3,5)}));\n    const BalancedBracketRangeIndex\
    \ mismatch(\"([)]()\");\n    assert((mismatch.query(0,6)==Result{1,Interval(4,6)}));\n\
    \    const BalancedBracketRangeIndex valid_descendant(\"([[]})[<>]\");\n    assert((valid_descendant.query(0,10)==Result{3,Interval(6,10)}));\n\
    \    assert((valid_descendant.query(0,6)==Result{1,Interval(2,4)}));\n\n    const\
    \ int high=std::numeric_limits<int>::max(),low=std::numeric_limits<int>::min();\n\
    \    std::vector<int> type{high,-high,low,high,1,-1,2,-2,-high,0,3,-3};\n    const\
    \ BalancedBracketRangeIndex all_types(type);\n    for (std::size_t r=0;r<=type.size();++r)\
    \ for (std::size_t l=0;l<=r;++l)\n        assert(all_types.query(l,r)==brute(type,l,r));\n\
    \    const auto expected=all_types.query(0,type.size());\n    const auto n=type.size();\n\
    \    type.assign(type.size(),0);\n    assert(all_types.query(0,n)==expected);\n\
    }\n\nstd::size_t wide() {\n    constexpr std::size_t k=116000,n=2*k;\n    std::vector<int>\
    \ deep(n,1),flat(n);\n    std::fill(deep.begin()+k,deep.end(),-1);\n    for (std::size_t\
    \ i=0;i<k;++i) {\n        const auto type=static_cast<int>(1+i%5);\n        flat[2*i]=type;flat[2*i+1]=-type;\n\
    \    }\n    const BalancedBracketRangeIndex nested(deep),siblings(flat);\n   \
    \ const auto tri=[](std::size_t m){return std::uint64_t(m)*(m+1)/2;};\n    assert((nested.query(0,n)==Result{k,Interval(0,n)}));\n\
    \    assert((siblings.query(0,n)==Result{tri(k),Interval(0,n)}));\n    assert(siblings.query(0,n).count>std::numeric_limits<std::uint32_t>::max());\n\
    \    std::mt19937_64 rng(222017);\n    for (std::size_t i=0;i<11000;++i) {\n \
    \       auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%5==0) r=std::min(n,l+i%23);\n        const auto a=l<k&&r>k?std::min(k-l,r-k):0;\n\
    \        Result deep_expect;\n        if (a) {deep_expect.count=a;deep_expect.longest.emplace(k-a,k+a);}\n\
    \        assert(nested.query(l,r)==deep_expect);\n        const auto first=(l+1)/2,last=r/2;\n\
    \        Result flat_expect;\n        if (first<last) {flat_expect.count=tri(last-first);flat_expect.longest.emplace(first*2,last*2);}\n\
    \        assert(siblings.query(l,r)==flat_expect);\n    }\n    return 22000;\n\
    }\n\n} // namespace\n\nint main() {\n    boundary_tests();\n    std::size_t checks=wide();\n\
    \    for (std::size_t n=0,number=1;n<=6;++n,number*=5) {\n        for (std::size_t\
    \ id=0;id<number;++id) {\n            std::vector<int> s;\n            for (auto\
    \ z=id;s.size()<n;z/=5) s.push_back(static_cast<int>(z%5)-2);\n            const\
    \ BalancedBracketRangeIndex tree(s);\n            assert(tree.size()==n);\n  \
    \          for (std::size_t r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {\n \
    \               assert(tree.query(l,r)==brute(s,l,r));\n                ++checks;\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(222020);\n    for (int\
    \ run=0;run<2200;++run) {\n        std::vector<int> s(rng()%100);\n        for\
    \ (auto& x:s) x=static_cast<int>(rng()%9)-4;\n        // Intentionally test deep\
    \ mixed siblings and multiply nested spans;\n        // uniform random brackets\
    \ alone create mostly tiny runs.\n        if (run%3==0) {\n            std::vector<int>\
    \ wrapped;\n            for (int j=0;j<12;++j) wrapped.push_back(j%3+1);\n   \
    \         for (int j=0;j<20;++j) {\n                const auto p=1+static_cast<int>(rng()%4);\n\
    \                wrapped.push_back(p);wrapped.push_back(-p);\n            }\n\
    \            for (int j=12;j--;) wrapped.push_back(-(j%3+1));\n            s.insert(s.begin()+s.size()/2,wrapped.begin(),wrapped.end());\n\
    \        }\n        const BalancedBracketRangeIndex tree(s);\n        for (int\
    \ j=0;j<42;++j) {\n            auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);\n\
    \            if (l>r) std::swap(l,r);\n            assert(tree.query(l,r)==brute(s,l,r));\n\
    \            ++checks;\n        }\n    }\n    std::cout<<checks<<\" exact balanced\
    \ bracket range outcomes\\n\";\n}\n"
  dependsOn:
  - fast/string/BalancedBracketRangeIndex.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/fast_balanced_bracket_range_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_balanced_bracket_range_index.cpp
layout: document
redirect_from:
- /library/tests/fast_balanced_bracket_range_index.cpp
- /library/tests/fast_balanced_bracket_range_index.cpp.html
title: tests/fast_balanced_bracket_range_index.cpp
---
