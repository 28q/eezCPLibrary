---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/graph/BandedDistanceIndex.hpp
    title: "\u5E2F\u5E45\u306E\u5C0F\u3055\u3044\u6709\u5411\u30B0\u30E9\u30D5\u306E\
      \u591A\u70B9\u9593\u6700\u77ED\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/BandedDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Static exact distance oracle on a directed graph\
    \ whose supplied vertex order\n// puts arc endpoints at most B positions apart.\
    \ No bandwidth-order search.\nclass BandedDistanceIndex {\npublic:\n    struct\
    \ Arc { int from,to; std::int64_t weight; };\nprivate:\n    using Cost=std::uint64_t;\n\
    \    static constexpr Cost none=std::numeric_limits<Cost>::max();\n    static\
    \ constexpr Cost too_far=Cost{1}<<63; // reachable but not representable as int64\n\
    \    static Cost add(Cost a,Cost b) noexcept {\n        if(a==none || b==none)\
    \ return none;\n        if(a==too_far || b==too_far) return too_far;\n       \
    \ return std::min(a+b,too_far); // both operands <= INT64_MAX\n    }\n    struct\
    \ Node { int lo,hi,mid,pivots,left=-1,right=-1; std::size_t offset; };\n    struct\
    \ Hop { int v;Cost w; };\n    struct Graph {\n        std::vector<std::size_t>\
    \ first;\n        std::vector<Hop> to;\n        Graph(int n,std::span<const Arc>\
    \ arcs,bool reverse)\n            :first(static_cast<std::size_t>(n)+1),to(arcs.size())\
    \ {\n            for(auto a:arcs) ++first[static_cast<std::size_t>(reverse?a.to:a.from)+1];\n\
    \            for(int i=0;i<n;++i) first[static_cast<std::size_t>(i)+1]+=first[i];\n\
    \            auto next=first;\n            for(auto a:arcs) to[next[reverse?a.to:a.from]++]={reverse?a.from:a.to,static_cast<Cost>(a.weight)};\n\
    \        }\n    };\n    struct Heap {\n        std::vector<int> q,pos;\n     \
    \   Cost* dist=nullptr;\n        void reset(Cost* d,int n) {dist=d;q.clear();pos.assign(n,-1);}\n\
    \        // Every vertex has at most one live heap entry, even with parallel arcs.\n\
    \        void decrease(int v,Cost w) {\n            dist[v]=w;\n            int\
    \ old=pos[v];\n            std::size_t i=old<0?q.size():static_cast<std::size_t>(old);\n\
    \            if(old<0) q.push_back(v);\n            while(i) {\n             \
    \   std::size_t p=(i-1)/2;\n                if(dist[q[p]]<=w) break;\n       \
    \         pos[q[i]=q[p]]=static_cast<int>(i); i=p;\n            }\n          \
    \  pos[q[i]=v]=static_cast<int>(i);\n        }\n        int pop() {\n        \
    \    int u=q.front(),v=q.back();q.pop_back();pos[u]=-1;\n            if(q.empty())\
    \ return u;\n            std::size_t i=0;\n            // Test i < size/2 before\
    \ doubling (also safe on 32-bit targets).\n            while(i<q.size()/2) {\n\
    \                std::size_t j=2*i+1;\n                if(j+1<q.size() && dist[q[j+1]]<dist[q[j]])\
    \ ++j;\n                if(dist[v]<=dist[q[j]]) break;\n                pos[q[i]=q[j]]=static_cast<int>(i);i=j;\n\
    \            }\n            pos[q[i]=v]=static_cast<int>(i);return u;\n      \
    \  }\n    };\n    int n_,band_=0;\n    std::vector<Node> nodes_;\n    std::vector<Cost>\
    \ table_;\n    void vertex(int i) const {\n        if(i<0 || i>=n_) throw std::out_of_range(\"\
    band distance vertex\");\n    }\n    static void dijkstra(const Graph& g,int lo,int\
    \ hi,int s,Cost* dist,Heap& heap) {\n        std::fill_n(dist,hi-lo,none);\n \
    \       heap.reset(dist,hi-lo);heap.decrease(s-lo,0);\n        while(!heap.q.empty())\
    \ {\n            const int x=heap.pop(),u=lo+x;\n            const Cost d=dist[x];\n\
    \            for(std::size_t j=g.first[u];j<g.first[static_cast<std::size_t>(u)+1];++j)\
    \ {\n                const auto [v,w]=g.to[j];\n                if(v<lo || hi<=v)\
    \ continue;\n                const Cost sum=add(d,w);\n                if(sum<dist[v-lo])\
    \ heap.decrease(v-lo,sum);\n            }\n        }\n    }\npublic:\n    BandedDistanceIndex(int\
    \ n,std::span<const Arc> arcs,int max_bandwidth,\n                        std::size_t\
    \ max_table_bytes=std::numeric_limits<std::size_t>::max()):n_(n) {\n        if(n<0\
    \ || max_bandwidth<0) throw std::invalid_argument(\"negative size or bandwidth\"\
    );\n        for(auto [u,v,w]:arcs) {\n            vertex(u);vertex(v);\n     \
    \       if(w<0) throw std::invalid_argument(\"negative arc weight\");\n      \
    \      band_=std::max(band_,u<v?v-u:u-v);\n        }\n        if(band_>max_bandwidth)\
    \ throw std::invalid_argument(\"arc exceeds bandwidth limit\");\n        if(!band_)\
    \ return;\n        const auto limit=std::min(table_.max_size(),max_table_bytes/sizeof(Cost));\n\
    \        std::size_t cells=0;\n        auto plan=[&](auto&& self,int lo,int hi)->int\
    \ {\n            const int len=hi-lo,k=std::min(len,band_),mid=lo+(len-k)/2;\n\
    \            const auto twice_len=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            if(static_cast<std::size_t>(k)>(limit-cells)/twice_len)\n       \
    \         throw std::length_error(\"band distance table exceeds budget\");\n \
    \           int i=static_cast<int>(nodes_.size());\n            nodes_.push_back({lo,hi,mid,k,-1,-1,cells});\n\
    \            cells+=twice_len*static_cast<std::size_t>(k);\n            if(lo<mid)\
    \ { const int child=self(self,lo,mid); nodes_[i].left=child; }\n            if(mid+k<hi)\
    \ { const int child=self(self,mid+k,hi); nodes_[i].right=child; }\n          \
    \  return i;\n        };\n        plan(plan,0,n);table_.resize(cells);\n     \
    \   const Graph out(n,arcs,false),in(n,arcs,true);\n        Heap heap;\n     \
    \   for(const Node& v:nodes_) {\n            const int len=v.hi-v.lo;\n      \
    \      Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p)\
    \ {\n                dijkstra(in,v.lo,v.hi,v.mid+p,row,heap);\n              \
    \  dijkstra(out,v.lo,v.hi,v.mid+p,row+len,heap);\n                row+=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            }\n        }\n    }\n    int bandwidth() const noexcept { return\
    \ band_; }\n    std::size_t table_bytes() const noexcept { return table_.size()*sizeof(Cost);\
    \ }\n    // nullopt = unreachable; overflow_error = reachable but shortest distance\
    \ > INT64_MAX.\n    std::optional<std::int64_t> distance(int s,int t) const {\n\
    \        vertex(s);vertex(t);\n        if(s==t) return 0;\n        Cost best=none;\n\
    \        for(int i=nodes_.empty()?-1:0;i!=-1;) {\n            const auto& v=nodes_[i];\n\
    \            const auto len=static_cast<std::size_t>(v.hi-v.lo);\n           \
    \ const Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p,row+=2*len)\n\
    \                best=std::min(best,add(row[s-v.lo],row[len+static_cast<std::size_t>(t-v.lo)]));\n\
    \            if(!best) return 0;\n            if(s<v.mid && t<v.mid) i=v.left;\n\
    \            else if(s>=v.mid+v.pivots && t>=v.mid+v.pivots) i=v.right;\n    \
    \        else break;\n        }\n        if(best==none) return std::nullopt;\n\
    \        if(best==too_far) throw std::overflow_error(\"band shortest distance\
    \ exceeds INT64_MAX\");\n        return static_cast<std::int64_t>(best);\n   \
    \ }\n};\n\n} // namespace eez::fast\n#line 3 \"benchmarks/banded_distance_index.cpp\"\
    \n#include <chrono>\n#line 5 \"benchmarks/banded_distance_index.cpp\"\n#include\
    \ <cstdlib>\n#include <iomanip>\n#include <iostream>\n#line 10 \"benchmarks/banded_distance_index.cpp\"\
    \n#include <numeric>\n#include <queue>\n#include <random>\n#line 14 \"benchmarks/banded_distance_index.cpp\"\
    \n#include <string_view>\n#include <utility>\n#line 17 \"benchmarks/banded_distance_index.cpp\"\
    \n\nusing F=eez::fast::BandedDistanceIndex;\nusing Arc=F::Arc;\nusing Q=std::pair<int,int>;\n\
    using Cost=std::int64_t;\nusing Clock=std::chrono::steady_clock;\nusing Ans=std::vector<std::optional<Cost>>;\n\
    \n// Baseline: CSR plus a single Dijkstra per pair (early exit on target), or\n\
    // reuse a search for all targets of the same source (stop at last target).\n\
    class Baseline {\n    using Item=std::pair<Cost,int>;\n    using P=std::pair<int,int>;\n\
    \    static constexpr Cost inf=std::numeric_limits<Cost>::max();\n    int n_;\n\
    \    int epoch_=0;\n    std::vector<int> head_,mark_;\n    std::vector<std::pair<int,Cost>>\
    \ to_;\n    std::vector<Cost> dist_;\n    std::vector<Item> heap_;\n    void start(int\
    \ source) {\n        ++epoch_; heap_.clear();\n        dist_[source]=0;mark_[source]=epoch_;heap_.emplace_back(0,source);\n\
    \    }\n    template<class Visit> void walk(Visit visit) {\n        while(!heap_.empty())\
    \ {\n            std::pop_heap(heap_.begin(),heap_.end(),std::greater<Item>());\n\
    \            auto [cost,u]=heap_.back();heap_.pop_back();\n            if(dist_[u]!=cost\
    \ || mark_[u]!=epoch_) continue;\n            if(visit(u,cost)) return;\n    \
    \        for(int i=head_[u];i<head_[u+1];++i) {\n                const auto [v,w]=to_[i];\n\
    \                const Cost next=cost+w; // synthetic weights are deliberately\
    \ small\n                if(mark_[v]==epoch_ && dist_[v]<=next) continue;\n  \
    \              dist_[v]=next;mark_[v]=epoch_;\n                heap_.emplace_back(next,v);\n\
    \                std::push_heap(heap_.begin(),heap_.end(),std::greater<Item>());\n\
    \            }\n        }\n    }\npublic:\n    Baseline(int n,std::span<const\
    \ Arc> arcs):n_(n),head_(n+1),mark_(n),to_(arcs.size()),dist_(n,inf) {\n     \
    \   for(auto a:arcs) ++head_[a.from+1];\n        std::partial_sum(head_.begin(),head_.end(),head_.begin());\n\
    \        auto pos=head_;\n        for(auto a:arcs) to_[pos[a.from]++]={a.to,a.weight};\n\
    \    }\n    Ans many(std::span<const Q> queries,bool grouped) {\n        const\
    \ int q=int(queries.size());\n        Ans answer(q);\n        if(!grouped) {\n\
    \            for(int j=0;j<q;++j) {\n                start(queries[j].first);\n\
    \                walk([&](int u,Cost c) { if(u!=queries[j].second) return false;\
    \ answer[j]=c;return true;});\n            }\n            return answer;\n   \
    \     }\n        std::vector<std::vector<P>> source(n_);\n        for(int j=0;j<q;++j)\
    \ source[queries[j].first].emplace_back(queries[j].second,j);\n        std::vector<int>\
    \ first(n_,-1),next(q,-1);\n        for(int s=0;s<n_;++s) if(!source[s].empty())\
    \ {\n            int rem=int(source[s].size());\n            for(auto [t,i]:source[s])\
    \ { next[i]=first[t];first[t]=i; }\n            start(s);\n            walk([&](int\
    \ u,Cost d) {\n                for(int i=first[u];i!=-1;i=next[i]) { answer[i]=d;--rem;\
    \ }\n                return rem==0;\n            });\n            for(auto [t,i]:source[s])\
    \ first[t]=-1;\n        }\n        return answer;\n    }\n};\n\nstruct Data {\
    \ int n,b; std::vector<Arc> arcs; std::vector<Q> q; };\nstatic Data fixture(int\
    \ n,int b,int q,bool few_sources,bool local) {\n    std::mt19937 g(61138);\n \
    \   Data d{n,b,{},{}};\n    for(int i=0;i<n-1;++i) {\n        d.arcs.push_back({i,i+1,1+Cost(g()%30)});\n\
    \        d.arcs.push_back({i+1,i,1+Cost(g()%30)});\n    }\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<3;++j) {\n        const int x=i+(1+int(g()%b))*(g()%2 ? 1 : -1);\n\
    \        if(x>=0&&x<n) d.arcs.push_back({i,x,Cost(g()%40)});\n    }\n    std::shuffle(d.arcs.begin(),d.arcs.end(),g);\n\
    \    const int sources[4]{0,n/3,n/2,n-1};\n    for(int i=0;i<q;++i) {\n      \
    \  const int s=few_sources?sources[i%4]:int(g()%n);\n        const int t=local\
    \ ? std::clamp(s+int(g()%41)-20,0,n-1) : int(g()%n);\n        d.q.emplace_back(s,t);\n\
    \    }\n    return d;\n}\nstatic double ms(Clock::time_point a,Clock::time_point\
    \ b) {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n}\n\
    static double median(std::vector<double> v) { std::sort(v.begin(),v.end());return\
    \ v[v.size()/2]; }\nstatic void bench(std::string_view kind,int n,int b,int q,bool\
    \ few,bool local) {\n    const auto d=fixture(n,b,q,few,local);\n    std::vector<double>\
    \ x,y,z,fbuild,fquery;\n    std::uint64_t check=0;\n    std::size_t bytes=0;\n\
    \    for(int i=0;i<5;++i) {\n        Ans a,c,e;\n        auto fast=[&]{\n    \
    \        const auto t0=Clock::now();\n            const F ref(d.n,d.arcs,d.b);\n\
    \            const auto t1=Clock::now();\n            a.reserve(d.q.size());\n\
    \            for(auto [u,v]:d.q) a.push_back(ref.distance(u,v));\n           \
    \ const auto t2=Clock::now();\n            x.push_back(ms(t0,t2));fbuild.push_back(ms(t0,t1));fquery.push_back(ms(t1,t2));\n\
    \            bytes=ref.table_bytes();\n        };\n        auto compare=[&](bool\
    \ grouped,Ans& ans,std::vector<double>& times) {\n            auto t0=Clock::now();\n\
    \            Baseline base(d.n,d.arcs);\n            ans=base.many(d.q,grouped);\n\
    \            times.push_back(ms(t0,Clock::now()));\n        };\n        if(i&1)\
    \ { fast();compare(true,e,z);compare(false,c,y); }\n        else { compare(false,c,y);compare(true,e,z);fast();\
    \ }\n        if(a!=c || a!=e) std::abort();\n        for(auto v:a) check=check*1099511628211ULL+std::uint64_t(v.value_or(-1));\n\
    \    }\n    std::cout<<kind<<\" n=\"<<n<<\" b=\"<<b<<\" q=\"<<q<<\" m=\"<<d.arcs.size()\n\
    \        <<\" | early \"<<median(y)<<\" grouped \"<<median(z)<<\" indexed \"<<median(x)\n\
    \        <<\" (build \"<<median(fbuild)<<\", query \"<<median(fquery)<<\") ms\"\
    \n        <<\" | \"<<median(y)/median(x)<<\"x early; \"<<median(z)/median(x)<<\"\
    x grouped\"\n        <<\" | table \"<<bytes<<\" bytes, check \"<<check<<'\\n';\n\
    }\nstatic void wide_cross_check() {\n    using W=__uint128_t;\n    const W inf=W{1}<<120;\n\
    \    std::mt19937_64 g(1966143303);\n    int checked=0;\n    for(int t=0;t<220;++t)\
    \ {\n        const int n=1+g()%22, b=std::min(n-1,int(g()%7));\n        std::vector<Arc>\
    \ arcs;\n        std::vector<std::vector<W>> d(n,std::vector<W>(n,inf));\n   \
    \     for(int u=0;u<n;++u) {\n            d[u][u]=0;\n            for(int v=std::max(0,u-b);v<=std::min(n-1,u+b);++v)\
    \ {\n                if(g()%4 != 0) continue;\n                for(int j=0;j<(u==v?1:2);++j)\
    \ {\n                    const Cost w=t%4 ? Cost(g()%11) :\n                 \
    \       g()%4==0 ? 0 : std::numeric_limits<Cost>::max()-Cost(g()%19);\n      \
    \              arcs.push_back({u,v,w});\n                    d[u][v]=std::min(d[u][v],W(w));\n\
    \                    if(g()%3) break;\n                }\n            }\n    \
    \    }\n        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n\
    \            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n        const F f(n,arcs,b);\n\
    \        for(int a=0;a<n;++a) for(int z=0;z<n;++z) {\n            ++checked;\n\
    \            bool over=false;\n            std::optional<Cost> got;\n        \
    \    try { got=f.distance(a,z); } catch(const std::overflow_error&) { over=true;\
    \ }\n            if(d[a][z]==inf) { if(got||over) std::abort(); }\n          \
    \  else if(d[a][z]>W(std::numeric_limits<Cost>::max())) { if(!over) std::abort();\
    \ }\n            else if(over||got!=Cost(d[a][z])) std::abort();\n        }\n\
    \    }\n    std::cout<<checked<<\" independent Floyd comparisons (128-bit, overflow/unreachable\
    \ classification) agree\\n\";\n}\nint main(int argc,char** argv) {\n    if(argc==2&&std::string_view(argv[1])==\"\
    check\") { wide_cross_check(); return 0; }\n\n    std::cout<<std::fixed<<std::setprecision(3);\n\
    \    bench(\"tiny few queries\",256,3,4,false,false);\n    bench(\"small Q\",16000,3,16,false,false);\n\
    \    bench(\"narrow random\",16000,3,1800,false,false);\n    bench(\"narrow local\"\
    ,16000,3,1800,false,true);\n    bench(\"groupable random\",16000,3,1800,true,false);\n\
    \    bench(\"wider random\",16000,12,1000,false,false);\n}\n"
  code: "#include \"../fast/graph/BandedDistanceIndex.hpp\"\n#include <algorithm>\n\
    #include <chrono>\n#include <cstdint>\n#include <cstdlib>\n#include <iomanip>\n\
    #include <iostream>\n#include <limits>\n#include <optional>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <span>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nusing F=eez::fast::BandedDistanceIndex;\n\
    using Arc=F::Arc;\nusing Q=std::pair<int,int>;\nusing Cost=std::int64_t;\nusing\
    \ Clock=std::chrono::steady_clock;\nusing Ans=std::vector<std::optional<Cost>>;\n\
    \n// Baseline: CSR plus a single Dijkstra per pair (early exit on target), or\n\
    // reuse a search for all targets of the same source (stop at last target).\n\
    class Baseline {\n    using Item=std::pair<Cost,int>;\n    using P=std::pair<int,int>;\n\
    \    static constexpr Cost inf=std::numeric_limits<Cost>::max();\n    int n_;\n\
    \    int epoch_=0;\n    std::vector<int> head_,mark_;\n    std::vector<std::pair<int,Cost>>\
    \ to_;\n    std::vector<Cost> dist_;\n    std::vector<Item> heap_;\n    void start(int\
    \ source) {\n        ++epoch_; heap_.clear();\n        dist_[source]=0;mark_[source]=epoch_;heap_.emplace_back(0,source);\n\
    \    }\n    template<class Visit> void walk(Visit visit) {\n        while(!heap_.empty())\
    \ {\n            std::pop_heap(heap_.begin(),heap_.end(),std::greater<Item>());\n\
    \            auto [cost,u]=heap_.back();heap_.pop_back();\n            if(dist_[u]!=cost\
    \ || mark_[u]!=epoch_) continue;\n            if(visit(u,cost)) return;\n    \
    \        for(int i=head_[u];i<head_[u+1];++i) {\n                const auto [v,w]=to_[i];\n\
    \                const Cost next=cost+w; // synthetic weights are deliberately\
    \ small\n                if(mark_[v]==epoch_ && dist_[v]<=next) continue;\n  \
    \              dist_[v]=next;mark_[v]=epoch_;\n                heap_.emplace_back(next,v);\n\
    \                std::push_heap(heap_.begin(),heap_.end(),std::greater<Item>());\n\
    \            }\n        }\n    }\npublic:\n    Baseline(int n,std::span<const\
    \ Arc> arcs):n_(n),head_(n+1),mark_(n),to_(arcs.size()),dist_(n,inf) {\n     \
    \   for(auto a:arcs) ++head_[a.from+1];\n        std::partial_sum(head_.begin(),head_.end(),head_.begin());\n\
    \        auto pos=head_;\n        for(auto a:arcs) to_[pos[a.from]++]={a.to,a.weight};\n\
    \    }\n    Ans many(std::span<const Q> queries,bool grouped) {\n        const\
    \ int q=int(queries.size());\n        Ans answer(q);\n        if(!grouped) {\n\
    \            for(int j=0;j<q;++j) {\n                start(queries[j].first);\n\
    \                walk([&](int u,Cost c) { if(u!=queries[j].second) return false;\
    \ answer[j]=c;return true;});\n            }\n            return answer;\n   \
    \     }\n        std::vector<std::vector<P>> source(n_);\n        for(int j=0;j<q;++j)\
    \ source[queries[j].first].emplace_back(queries[j].second,j);\n        std::vector<int>\
    \ first(n_,-1),next(q,-1);\n        for(int s=0;s<n_;++s) if(!source[s].empty())\
    \ {\n            int rem=int(source[s].size());\n            for(auto [t,i]:source[s])\
    \ { next[i]=first[t];first[t]=i; }\n            start(s);\n            walk([&](int\
    \ u,Cost d) {\n                for(int i=first[u];i!=-1;i=next[i]) { answer[i]=d;--rem;\
    \ }\n                return rem==0;\n            });\n            for(auto [t,i]:source[s])\
    \ first[t]=-1;\n        }\n        return answer;\n    }\n};\n\nstruct Data {\
    \ int n,b; std::vector<Arc> arcs; std::vector<Q> q; };\nstatic Data fixture(int\
    \ n,int b,int q,bool few_sources,bool local) {\n    std::mt19937 g(61138);\n \
    \   Data d{n,b,{},{}};\n    for(int i=0;i<n-1;++i) {\n        d.arcs.push_back({i,i+1,1+Cost(g()%30)});\n\
    \        d.arcs.push_back({i+1,i,1+Cost(g()%30)});\n    }\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<3;++j) {\n        const int x=i+(1+int(g()%b))*(g()%2 ? 1 : -1);\n\
    \        if(x>=0&&x<n) d.arcs.push_back({i,x,Cost(g()%40)});\n    }\n    std::shuffle(d.arcs.begin(),d.arcs.end(),g);\n\
    \    const int sources[4]{0,n/3,n/2,n-1};\n    for(int i=0;i<q;++i) {\n      \
    \  const int s=few_sources?sources[i%4]:int(g()%n);\n        const int t=local\
    \ ? std::clamp(s+int(g()%41)-20,0,n-1) : int(g()%n);\n        d.q.emplace_back(s,t);\n\
    \    }\n    return d;\n}\nstatic double ms(Clock::time_point a,Clock::time_point\
    \ b) {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n}\n\
    static double median(std::vector<double> v) { std::sort(v.begin(),v.end());return\
    \ v[v.size()/2]; }\nstatic void bench(std::string_view kind,int n,int b,int q,bool\
    \ few,bool local) {\n    const auto d=fixture(n,b,q,few,local);\n    std::vector<double>\
    \ x,y,z,fbuild,fquery;\n    std::uint64_t check=0;\n    std::size_t bytes=0;\n\
    \    for(int i=0;i<5;++i) {\n        Ans a,c,e;\n        auto fast=[&]{\n    \
    \        const auto t0=Clock::now();\n            const F ref(d.n,d.arcs,d.b);\n\
    \            const auto t1=Clock::now();\n            a.reserve(d.q.size());\n\
    \            for(auto [u,v]:d.q) a.push_back(ref.distance(u,v));\n           \
    \ const auto t2=Clock::now();\n            x.push_back(ms(t0,t2));fbuild.push_back(ms(t0,t1));fquery.push_back(ms(t1,t2));\n\
    \            bytes=ref.table_bytes();\n        };\n        auto compare=[&](bool\
    \ grouped,Ans& ans,std::vector<double>& times) {\n            auto t0=Clock::now();\n\
    \            Baseline base(d.n,d.arcs);\n            ans=base.many(d.q,grouped);\n\
    \            times.push_back(ms(t0,Clock::now()));\n        };\n        if(i&1)\
    \ { fast();compare(true,e,z);compare(false,c,y); }\n        else { compare(false,c,y);compare(true,e,z);fast();\
    \ }\n        if(a!=c || a!=e) std::abort();\n        for(auto v:a) check=check*1099511628211ULL+std::uint64_t(v.value_or(-1));\n\
    \    }\n    std::cout<<kind<<\" n=\"<<n<<\" b=\"<<b<<\" q=\"<<q<<\" m=\"<<d.arcs.size()\n\
    \        <<\" | early \"<<median(y)<<\" grouped \"<<median(z)<<\" indexed \"<<median(x)\n\
    \        <<\" (build \"<<median(fbuild)<<\", query \"<<median(fquery)<<\") ms\"\
    \n        <<\" | \"<<median(y)/median(x)<<\"x early; \"<<median(z)/median(x)<<\"\
    x grouped\"\n        <<\" | table \"<<bytes<<\" bytes, check \"<<check<<'\\n';\n\
    }\nstatic void wide_cross_check() {\n    using W=__uint128_t;\n    const W inf=W{1}<<120;\n\
    \    std::mt19937_64 g(1966143303);\n    int checked=0;\n    for(int t=0;t<220;++t)\
    \ {\n        const int n=1+g()%22, b=std::min(n-1,int(g()%7));\n        std::vector<Arc>\
    \ arcs;\n        std::vector<std::vector<W>> d(n,std::vector<W>(n,inf));\n   \
    \     for(int u=0;u<n;++u) {\n            d[u][u]=0;\n            for(int v=std::max(0,u-b);v<=std::min(n-1,u+b);++v)\
    \ {\n                if(g()%4 != 0) continue;\n                for(int j=0;j<(u==v?1:2);++j)\
    \ {\n                    const Cost w=t%4 ? Cost(g()%11) :\n                 \
    \       g()%4==0 ? 0 : std::numeric_limits<Cost>::max()-Cost(g()%19);\n      \
    \              arcs.push_back({u,v,w});\n                    d[u][v]=std::min(d[u][v],W(w));\n\
    \                    if(g()%3) break;\n                }\n            }\n    \
    \    }\n        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n\
    \            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n        const F f(n,arcs,b);\n\
    \        for(int a=0;a<n;++a) for(int z=0;z<n;++z) {\n            ++checked;\n\
    \            bool over=false;\n            std::optional<Cost> got;\n        \
    \    try { got=f.distance(a,z); } catch(const std::overflow_error&) { over=true;\
    \ }\n            if(d[a][z]==inf) { if(got||over) std::abort(); }\n          \
    \  else if(d[a][z]>W(std::numeric_limits<Cost>::max())) { if(!over) std::abort();\
    \ }\n            else if(over||got!=Cost(d[a][z])) std::abort();\n        }\n\
    \    }\n    std::cout<<checked<<\" independent Floyd comparisons (128-bit, overflow/unreachable\
    \ classification) agree\\n\";\n}\nint main(int argc,char** argv) {\n    if(argc==2&&std::string_view(argv[1])==\"\
    check\") { wide_cross_check(); return 0; }\n\n    std::cout<<std::fixed<<std::setprecision(3);\n\
    \    bench(\"tiny few queries\",256,3,4,false,false);\n    bench(\"small Q\",16000,3,16,false,false);\n\
    \    bench(\"narrow random\",16000,3,1800,false,false);\n    bench(\"narrow local\"\
    ,16000,3,1800,false,true);\n    bench(\"groupable random\",16000,3,1800,true,false);\n\
    \    bench(\"wider random\",16000,12,1000,false,false);\n}\n"
  dependsOn:
  - fast/graph/BandedDistanceIndex.hpp
  isVerificationFile: false
  path: benchmarks/banded_distance_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/banded_distance_index.cpp
layout: document
redirect_from:
- /library/benchmarks/banded_distance_index.cpp
- /library/benchmarks/banded_distance_index.cpp.html
title: benchmarks/banded_distance_index.cpp
---
