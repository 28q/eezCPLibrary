---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IntervalGraphColoring.hpp
    title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5F69\u8272 (IntervalGraphColoring)"
  - icon: ':warning:'
    path: fast/graph/IntervalGraphDistanceIndex.hpp
    title: "\u533A\u9593\u4EA4\u5DEE\u30B0\u30E9\u30D5\u306E\u6700\u77ED\u8DDD\u96E2\
      \u30FB\u7D4C\u8DEF\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html\n\
    #line 2 \"daily/graph/IntervalGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n#line 5 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\
    \n#include <limits>\n#line 11 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n\n\
    namespace eez::fast {\n\n// Exact hop distances in the (implicit, undirected)\
    \ intersection graph.\n// Uses inclusion-maximal intervals and an ordered forest\
    \ of farthest jumps.\nclass IntervalGraphDistanceIndex {\n    using Interval=eez::daily::ColorInterval;\n\
    \    using Overlap=eez::daily::IntervalOverlap;\n    struct NeighborRange { int\
    \ lo=-1, hi=-1; };\n    struct Label { int id=0, jump=0, root=0, depth=0, tin=0;\
    \ };\n    std::vector<Interval> s_;\n    std::vector<NeighborRange> range_;\n\
    \    std::vector<Label> h_;\n    bool closed_;\n\n    bool meets(std::int64_t\
    \ l,std::int64_t r) const noexcept { return closed_?l<=r:l<r; }\n    void check(int\
    \ i) const {\n        if (i<0 || static_cast<std::size_t>(i)>=s_.size()) throw\
    \ std::out_of_range(\"interval graph vertex\");\n    }\n    // Precondition: i\
    \ is to the left of j, and these nonempty intervals are disjoint.\n    int via_maximal(int\
    \ i,int j) const {\n        int a=range_[i].hi,b=range_[j].lo;\n        if(h_[a].root!=h_[b].root)\
    \ return -1;\n        return a>=b?2:2+(h_[a].depth-h_[b].depth)+(h_[a].tin<h_[b].tin);\n\
    \    }\npublic:\n    explicit IntervalGraphDistanceIndex(std::span<const Interval>\
    \ s,Overlap mode=Overlap::HalfOpen)\n        :closed_(mode==Overlap::Closed) {\n\
    \        if(s.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many intervals\");\n        const int\
    \ n=static_cast<int>(s.size());\n        s_.assign(s.begin(),s.end()); range_.resize(n);\n\
    \        std::vector<int> order;\n        for(int i=0;i<n;++i) {\n           \
    \ if(s[i].right<s[i].left) throw std::invalid_argument(\"reversed interval\");\n\
    \            if(meets(s[i].left,s[i].right)) order.push_back(i);\n        }\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){\n            if(s[i].left!=s[j].left)\
    \ return s[i].left<s[j].left;\n            if(s[i].right!=s[j].right) return s[i].right>s[j].right;\n\
    \            return i<j;\n        });\n        std::vector<std::int64_t> left,right;\n\
    \        for(int i:order) if(right.empty() || right.back()<s[i].right) {\n   \
    \         h_.push_back(Label{i});left.push_back(s[i].left);right.push_back(s[i].right);\n\
    \        }\n        const int m=static_cast<int>(h_.size());\n        int lo=0;\n\
    \        for(int i:order) {\n            while(!meets(s[i].left,right[lo])) ++lo;\n\
    \            auto end=closed_?std::upper_bound(left.begin(),left.end(),s[i].right)\n\
    \                            :std::lower_bound(left.begin(),left.end(),s[i].right);\n\
    \            range_[i]={lo,static_cast<int>(end-left.begin())-1};\n        }\n\
    \        // Head insertion with increasing child ID gives descending child lists;\n\
    \        // pushing those lists onto a LIFO stack visits children in ascending\
    \ order.\n        std::vector<int> head(m,-1),next(m,-1),stack;\n        for(int\
    \ i=0;i<m;++i) {\n            int p=h_[i].jump=range_[h_[i].id].hi;\n        \
    \    if(p!=i) { next[i]=head[p]; head[p]=i; }\n        }\n        int timer=0;\n\
    \        for(int i=0;i<m;++i) if(h_[i].jump==i) {\n            h_[i].root=i; stack.push_back(i);\n\
    \            while(!stack.empty()) {\n                int u=stack.back();stack.pop_back();h_[u].tin=timer++;\n\
    \                for(int v=head[u];v!=-1;v=next[v]) {\n                    h_[v].root=i;h_[v].depth=h_[u].depth+1;stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    // 0 for the same vertex,\
    \ -1 for vertices in different components.\n    int distance(int i,int j) const\
    \ {\n        check(i);check(j);\n        if(i==j) return 0;\n        if(range_[i].hi<0\
    \ || range_[j].hi<0) return -1;\n        if(s_[i].left>s_[j].left) std::swap(i,j);\n\
    \        return meets(s_[j].left,s_[i].right)?1:via_maximal(i,j);\n    }\n   \
    \ // Original input indices, in traversal order. Empty iff unreachable.\n    std::vector<int>\
    \ shortest_path(int i,int j) const {\n        const int d=distance(i,j);\n   \
    \     if(d<0) return {};\n        if(d==0) return {i};\n        if(d==1) return\
    \ {i,j};\n        const bool rev=s_[i].left>s_[j].left;\n        if(rev) std::swap(i,j);\n\
    \        int a=range_[i].hi,b=range_[j].lo;\n        std::vector<int> result;result.reserve(static_cast<std::size_t>(d)+1);\n\
    \        result.push_back(i);\n        while(a<b) { result.push_back(h_[a].id);a=h_[a].jump;\
    \ }\n        result.push_back(h_[b].id);result.push_back(j);\n        if(rev)\
    \ std::reverse(result.begin(),result.end());\n        return result;\n    }\n\
    };\n\n} // namespace eez::fast\n#line 3 \"benchmarks/interval_graph_distance_index.cpp\"\
    \n#include <array>\n#include <chrono>\n#line 6 \"benchmarks/interval_graph_distance_index.cpp\"\
    \n#include <cstdlib>\n#include <iomanip>\n#include <iostream>\n#line 10 \"benchmarks/interval_graph_distance_index.cpp\"\
    \n#include <random>\n#line 13 \"benchmarks/interval_graph_distance_index.cpp\"\
    \n#include <string_view>\n#line 16 \"benchmarks/interval_graph_distance_index.cpp\"\
    \n#include <sys/resource.h>\n\nusing I = eez::daily::ColorInterval;\nusing Mode\
    \ = eez::daily::IntervalOverlap;\nusing F = eez::fast::IntervalGraphDistanceIndex;\n\
    using N = std::int64_t;\nusing Query = std::pair<int,int>;\n\n// Independent greedy\
    \ binary lifting on maximal intervals. The first jump\n// may access any interval\
    \ that overlaps the source (using maximum right\n// reach); after this the greedy\
    \ walk only visits maximal intervals.\nclass Lift {\n    std::span<const I> a_;\n\
    \    const bool closed_;\n    std::vector<int> can_reach_, needs_, roots_;\n \
    \   std::vector<std::vector<int>> up_;\n    bool ok(N l,N r) const { return closed_\
    \ ? l<=r : l<r; }\npublic:\n    explicit Lift(std::span<const I> a,Mode mode):a_(a),closed_(mode==Mode::Closed)\
    \ {\n        std::vector<int> order(a.size());\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int x,int y){\n            if(a[x].left!=a[y].left)\
    \ return a[x].left<a[y].left;\n            return a[x].right>a[y].right;\n   \
    \     });\n        std::vector<N> l,r;\n        for(int i:order) {\n         \
    \   if(!ok(a[i].left,a[i].right)) continue;\n            if(r.empty()||a[i].right>r.back())\
    \ { l.push_back(a[i].left); r.push_back(a[i].right); }\n        }\n        const\
    \ int m=int(l.size());\n        if(!m) return;\n        can_reach_.resize(a.size());\
    \ needs_.resize(a.size()); roots_.resize(m);\n        std::vector<int> p(m);\n\
    \        for(int j=0,k=0;j<m;++j) {\n            k=std::max(k,j);\n          \
    \  while(k+1<m&&ok(l[k+1],r[j])) ++k;\n            p[j]=k;\n        }\n      \
    \  for(int j=m;j--;) roots_[j]=p[j]==j?j:roots_[p[j]];\n        for(int i:order)\
    \ {\n            const auto [lo,hi]=a[i];\n            can_reach_[i]=int((closed_?std::upper_bound(l.begin(),l.end(),hi)\n\
    \                                      :std::lower_bound(l.begin(),l.end(),hi))-l.begin())-1;\n\
    \            needs_[i]=int((closed_?std::lower_bound(r.begin(),r.end(),lo)\n \
    \                                 :std::upper_bound(r.begin(),r.end(),lo))-r.begin());\n\
    \        }\n        up_.push_back(std::move(p));\n        for(int k=1;k<m;k*=2)\
    \ {\n            auto& prev=up_.back(); std::vector<int> p2(m);\n            for(int\
    \ j=0;j<m;++j) p2[j]=prev[prev[j]];\n            up_.push_back(std::move(p2));\n\
    \        }\n    }\n    int distance(int u,int v) const {\n        if(u==v) return\
    \ 0;\n        if(!ok(a_[u].left,a_[u].right)||!ok(a_[v].left,a_[v].right)) return\
    \ -1;\n        if(a_[u].left>a_[v].left) std::swap(u,v);\n        if(ok(a_[v].left,a_[u].right))\
    \ return 1;\n        int s=can_reach_[u], t=needs_[v];\n        if(s>=t) return\
    \ 2;\n        if(roots_[s]!=roots_[t]) return -1;\n        int d=0;\n        for(int\
    \ j=int(up_.size());j--;) if(up_[j][s]<t) { d+=1<<j; s=up_[j][s]; }\n        return\
    \ d+3;\n    }\n};\n\nstruct Data {\n    std::vector<I> v;\n    std::vector<Query>\
    \ q;\n    Mode mode=Mode::HalfOpen;\n};\nstatic Data make(std::string_view kind,int\
    \ n,int qn) {\n    std::mt19937 rng(7236717);\n    Data d;\n    d.mode=kind==\"\
    dense-touching\"?Mode::Closed:Mode::HalfOpen;\n    for(int i=0;i<n;++i) {\n  \
    \      if(kind==\"nested\") {\n            if(i%4==0) d.v.push_back({i,i+15});\n\
    \            else d.v.push_back({i-6,i+7-int(rng()%7)}); // narrowed explicitly\
    \ below\n        } else if(kind==\"dense-touching\") d.v.push_back({100*(i/32),100*(i/32+1)});\n\
    \        else if(kind==\"sparse\") d.v.push_back({13*(i/4)+i%4,13*(i/4)+2+i%4});\n\
    \        else if(kind==\"uniform-chain\") d.v.push_back({i,i+3});\n        else\
    \ if(kind==\"chain\") d.v.push_back({i,i+2+int(rng()%6)});\n        else d.v.push_back({i,i+2+int(rng()%3)});\n\
    \    }\n    std::shuffle(d.v.begin(),d.v.end(),rng);\n    for(int i=0;i<qn;++i)\
    \ {\n        const int u=rng()%n;\n        const int v=kind==\"sparse\" && i%2\
    \ ? (u+1)%n : rng()%n;\n        d.q.emplace_back(u,v);\n    }\n    return d;\n\
    }\n\nusing Clock=std::chrono::steady_clock;\nstatic double millis(Clock::time_point\
    \ a,Clock::time_point b) {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\nstatic auto digest(const auto& s,const Data& d) {\n    std::uint64_t\
    \ z=1;\n    for(auto [u,v]:d.q) z=z*1099511628211ULL+std::uint64_t(s.distance(u,v)+1);\n\
    \    return z;\n}\n\nstatic void bench(std::string_view kind,int n,int q) {\n\
    \    const auto d=make(kind,n,q);\n    {\n        const F x(d.v,d.mode);\n   \
    \     const Lift y(d.v,d.mode);\n        for(auto [u,v]:d.q) if(x.distance(u,v)!=y.distance(u,v))\
    \ {\n            std::cerr<<\"mismatch \"<<kind<<' '<<u<<' '<<v<<' '<<x.distance(u,v)<<'\
    \ '<<y.distance(u,v)<<'\\n'; std::abort();\n        }\n    }\n    std::array<std::array<std::vector<double>,3>,2>\
    \ t;\n    std::uint64_t check=0;\n    for(int i=0;i<5;++i) {\n        std::uint64_t\
    \ fast=0,base=0;\n        auto time=[&](int lane,auto&& factory,std::uint64_t&\
    \ z){\n            auto t0=Clock::now();auto s=factory();auto t1=Clock::now();\n\
    \            z=digest(s,d);auto t2=Clock::now();\n            t[lane][0].push_back(millis(t0,t1));\
    \ t[lane][1].push_back(millis(t1,t2));\n            t[lane][2].push_back(millis(t0,t2));\n\
    \        };\n        auto f=[&]{time(0,[&]{return F(d.v,d.mode);},fast);};\n \
    \       auto b=[&]{time(1,[&]{return Lift(d.v,d.mode);},base);};\n        if(i&1)\
    \ { f();b(); } else { b();f(); }\n        if(fast!=base) std::abort();\n     \
    \   check+=fast;\n    }\n    std::cout<<kind<<\" n=\"<<n<<\" q=\"<<q<<\" build\
    \ \"<<median(t[1][0])<<\" -> \"<<median(t[0][0])\n        <<\" query \"<<median(t[1][1])<<\"\
    \ -> \"<<median(t[0][1])<<\" total \"<<median(t[1][2])\n        <<\" -> \"<<median(t[0][2])<<\"\
    \ ms \"<<median(t[1][2])/median(t[0][2])<<\"x check \"<<check<<'\\n';\n}\n\nstatic\
    \ void cross_check() {\n    std::mt19937_64 g(8763119891);\n    int cases=0;\n\
    \    for(auto mode:{Mode::Closed,Mode::HalfOpen}) for(int t=0;t<100;++t) {\n \
    \       int n=24;\n        std::vector<I> a(n);\n        auto point=[&]() -> N\
    \ {\n            if(t%6==0 && g()%2==0) return t%12==0 ? INT64_MIN+N(g()%51) :\
    \ INT64_MAX-N(g()%51);\n            return N(g()%53)-26;\n        };\n       \
    \ for(auto& v:a) { N l=point(),r=point();v={std::min(l,r),std::max(l,r)}; }\n\
    \        auto edges=[&](int u,int v) {\n            if(u==v) return false;\n \
    \           const N l=std::max(a[u].left,a[v].left), r=std::min(a[u].right,a[v].right);\n\
    \            return mode==Mode::Closed?l<=r:l<r;\n        };\n        F f(a,mode);\
    \ Lift b(a,mode);\n        for(int s=0;s<n;++s) {\n            std::vector<int>\
    \ d(n,-1); d[s]=0;\n            std::queue<int> q; q.push(s);\n            while(!q.empty())\
    \ {\n                int u=q.front();q.pop();\n                for(int v=0;v<n;++v)\
    \ if(d[v]==-1&&edges(u,v)) { d[v]=d[u]+1;q.push(v); }\n            }\n       \
    \     for(int j=0;j<n;++j) {\n                ++cases;\n                if(f.distance(s,j)!=d[j]\
    \ || b.distance(s,j)!=d[j]) std::abort();\n                auto p=f.shortest_path(s,j);\n\
    \                if(d[j]<0) { if(!p.empty()) std::abort(); continue; }\n     \
    \           if(p.size()!=std::size_t(d[j]+1)||p.front()!=s||p.back()!=j) std::abort();\n\
    \                for(std::size_t k=1;k<p.size();++k) if(!edges(p[k-1],p[k])) std::abort();\n\
    \            }\n        }\n    }\n    std::cout<<cases<<\" independent closed/half-open\
    \ BFS distances and witnesses match\\n\";\n}\nint main(int argc,char** argv) {\n\
    \    if(argc==2 && std::string_view(argv[1])==\"check\") { cross_check(); return\
    \ 0; }\n    std::cout<<std::fixed<<std::setprecision(4);\n    if(argc==3) {\n\
    \        const auto d=make(argv[1],120000,600000);\n        std::uint64_t sum=0;\n\
    \        if(std::string_view(argv[2])==\"fast\") { const F f(d.v,d.mode);sum=digest(f,d);\
    \ }\n        else { const Lift b(d.v,d.mode);sum=digest(b,d); }\n        rusage\
    \ u{};getrusage(RUSAGE_SELF,&u);\n        std::cout<<argv[1]<<' '<<argv[2]<<\"\
    \ max RSS \"<<u.ru_maxrss<<\" KiB check \"<<sum<<'\\n';\n        return 0;\n \
    \   }\n    bench(\"chain\",64,4);\n    bench(\"chain\",120000,4);\n    for(const\
    \ auto k:{\"chain\",\"uniform-chain\",\"nested\",\"sparse\",\"dense-touching\"\
    }) bench(k,120000,600000);\n}\n"
  code: "#include \"../fast/graph/IntervalGraphDistanceIndex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iomanip>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <queue>\n#include <span>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#include <sys/resource.h>\n\nusing I = eez::daily::ColorInterval;\n\
    using Mode = eez::daily::IntervalOverlap;\nusing F = eez::fast::IntervalGraphDistanceIndex;\n\
    using N = std::int64_t;\nusing Query = std::pair<int,int>;\n\n// Independent greedy\
    \ binary lifting on maximal intervals. The first jump\n// may access any interval\
    \ that overlaps the source (using maximum right\n// reach); after this the greedy\
    \ walk only visits maximal intervals.\nclass Lift {\n    std::span<const I> a_;\n\
    \    const bool closed_;\n    std::vector<int> can_reach_, needs_, roots_;\n \
    \   std::vector<std::vector<int>> up_;\n    bool ok(N l,N r) const { return closed_\
    \ ? l<=r : l<r; }\npublic:\n    explicit Lift(std::span<const I> a,Mode mode):a_(a),closed_(mode==Mode::Closed)\
    \ {\n        std::vector<int> order(a.size());\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int x,int y){\n            if(a[x].left!=a[y].left)\
    \ return a[x].left<a[y].left;\n            return a[x].right>a[y].right;\n   \
    \     });\n        std::vector<N> l,r;\n        for(int i:order) {\n         \
    \   if(!ok(a[i].left,a[i].right)) continue;\n            if(r.empty()||a[i].right>r.back())\
    \ { l.push_back(a[i].left); r.push_back(a[i].right); }\n        }\n        const\
    \ int m=int(l.size());\n        if(!m) return;\n        can_reach_.resize(a.size());\
    \ needs_.resize(a.size()); roots_.resize(m);\n        std::vector<int> p(m);\n\
    \        for(int j=0,k=0;j<m;++j) {\n            k=std::max(k,j);\n          \
    \  while(k+1<m&&ok(l[k+1],r[j])) ++k;\n            p[j]=k;\n        }\n      \
    \  for(int j=m;j--;) roots_[j]=p[j]==j?j:roots_[p[j]];\n        for(int i:order)\
    \ {\n            const auto [lo,hi]=a[i];\n            can_reach_[i]=int((closed_?std::upper_bound(l.begin(),l.end(),hi)\n\
    \                                      :std::lower_bound(l.begin(),l.end(),hi))-l.begin())-1;\n\
    \            needs_[i]=int((closed_?std::lower_bound(r.begin(),r.end(),lo)\n \
    \                                 :std::upper_bound(r.begin(),r.end(),lo))-r.begin());\n\
    \        }\n        up_.push_back(std::move(p));\n        for(int k=1;k<m;k*=2)\
    \ {\n            auto& prev=up_.back(); std::vector<int> p2(m);\n            for(int\
    \ j=0;j<m;++j) p2[j]=prev[prev[j]];\n            up_.push_back(std::move(p2));\n\
    \        }\n    }\n    int distance(int u,int v) const {\n        if(u==v) return\
    \ 0;\n        if(!ok(a_[u].left,a_[u].right)||!ok(a_[v].left,a_[v].right)) return\
    \ -1;\n        if(a_[u].left>a_[v].left) std::swap(u,v);\n        if(ok(a_[v].left,a_[u].right))\
    \ return 1;\n        int s=can_reach_[u], t=needs_[v];\n        if(s>=t) return\
    \ 2;\n        if(roots_[s]!=roots_[t]) return -1;\n        int d=0;\n        for(int\
    \ j=int(up_.size());j--;) if(up_[j][s]<t) { d+=1<<j; s=up_[j][s]; }\n        return\
    \ d+3;\n    }\n};\n\nstruct Data {\n    std::vector<I> v;\n    std::vector<Query>\
    \ q;\n    Mode mode=Mode::HalfOpen;\n};\nstatic Data make(std::string_view kind,int\
    \ n,int qn) {\n    std::mt19937 rng(7236717);\n    Data d;\n    d.mode=kind==\"\
    dense-touching\"?Mode::Closed:Mode::HalfOpen;\n    for(int i=0;i<n;++i) {\n  \
    \      if(kind==\"nested\") {\n            if(i%4==0) d.v.push_back({i,i+15});\n\
    \            else d.v.push_back({i-6,i+7-int(rng()%7)}); // narrowed explicitly\
    \ below\n        } else if(kind==\"dense-touching\") d.v.push_back({100*(i/32),100*(i/32+1)});\n\
    \        else if(kind==\"sparse\") d.v.push_back({13*(i/4)+i%4,13*(i/4)+2+i%4});\n\
    \        else if(kind==\"uniform-chain\") d.v.push_back({i,i+3});\n        else\
    \ if(kind==\"chain\") d.v.push_back({i,i+2+int(rng()%6)});\n        else d.v.push_back({i,i+2+int(rng()%3)});\n\
    \    }\n    std::shuffle(d.v.begin(),d.v.end(),rng);\n    for(int i=0;i<qn;++i)\
    \ {\n        const int u=rng()%n;\n        const int v=kind==\"sparse\" && i%2\
    \ ? (u+1)%n : rng()%n;\n        d.q.emplace_back(u,v);\n    }\n    return d;\n\
    }\n\nusing Clock=std::chrono::steady_clock;\nstatic double millis(Clock::time_point\
    \ a,Clock::time_point b) {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\nstatic auto digest(const auto& s,const Data& d) {\n    std::uint64_t\
    \ z=1;\n    for(auto [u,v]:d.q) z=z*1099511628211ULL+std::uint64_t(s.distance(u,v)+1);\n\
    \    return z;\n}\n\nstatic void bench(std::string_view kind,int n,int q) {\n\
    \    const auto d=make(kind,n,q);\n    {\n        const F x(d.v,d.mode);\n   \
    \     const Lift y(d.v,d.mode);\n        for(auto [u,v]:d.q) if(x.distance(u,v)!=y.distance(u,v))\
    \ {\n            std::cerr<<\"mismatch \"<<kind<<' '<<u<<' '<<v<<' '<<x.distance(u,v)<<'\
    \ '<<y.distance(u,v)<<'\\n'; std::abort();\n        }\n    }\n    std::array<std::array<std::vector<double>,3>,2>\
    \ t;\n    std::uint64_t check=0;\n    for(int i=0;i<5;++i) {\n        std::uint64_t\
    \ fast=0,base=0;\n        auto time=[&](int lane,auto&& factory,std::uint64_t&\
    \ z){\n            auto t0=Clock::now();auto s=factory();auto t1=Clock::now();\n\
    \            z=digest(s,d);auto t2=Clock::now();\n            t[lane][0].push_back(millis(t0,t1));\
    \ t[lane][1].push_back(millis(t1,t2));\n            t[lane][2].push_back(millis(t0,t2));\n\
    \        };\n        auto f=[&]{time(0,[&]{return F(d.v,d.mode);},fast);};\n \
    \       auto b=[&]{time(1,[&]{return Lift(d.v,d.mode);},base);};\n        if(i&1)\
    \ { f();b(); } else { b();f(); }\n        if(fast!=base) std::abort();\n     \
    \   check+=fast;\n    }\n    std::cout<<kind<<\" n=\"<<n<<\" q=\"<<q<<\" build\
    \ \"<<median(t[1][0])<<\" -> \"<<median(t[0][0])\n        <<\" query \"<<median(t[1][1])<<\"\
    \ -> \"<<median(t[0][1])<<\" total \"<<median(t[1][2])\n        <<\" -> \"<<median(t[0][2])<<\"\
    \ ms \"<<median(t[1][2])/median(t[0][2])<<\"x check \"<<check<<'\\n';\n}\n\nstatic\
    \ void cross_check() {\n    std::mt19937_64 g(8763119891);\n    int cases=0;\n\
    \    for(auto mode:{Mode::Closed,Mode::HalfOpen}) for(int t=0;t<100;++t) {\n \
    \       int n=24;\n        std::vector<I> a(n);\n        auto point=[&]() -> N\
    \ {\n            if(t%6==0 && g()%2==0) return t%12==0 ? INT64_MIN+N(g()%51) :\
    \ INT64_MAX-N(g()%51);\n            return N(g()%53)-26;\n        };\n       \
    \ for(auto& v:a) { N l=point(),r=point();v={std::min(l,r),std::max(l,r)}; }\n\
    \        auto edges=[&](int u,int v) {\n            if(u==v) return false;\n \
    \           const N l=std::max(a[u].left,a[v].left), r=std::min(a[u].right,a[v].right);\n\
    \            return mode==Mode::Closed?l<=r:l<r;\n        };\n        F f(a,mode);\
    \ Lift b(a,mode);\n        for(int s=0;s<n;++s) {\n            std::vector<int>\
    \ d(n,-1); d[s]=0;\n            std::queue<int> q; q.push(s);\n            while(!q.empty())\
    \ {\n                int u=q.front();q.pop();\n                for(int v=0;v<n;++v)\
    \ if(d[v]==-1&&edges(u,v)) { d[v]=d[u]+1;q.push(v); }\n            }\n       \
    \     for(int j=0;j<n;++j) {\n                ++cases;\n                if(f.distance(s,j)!=d[j]\
    \ || b.distance(s,j)!=d[j]) std::abort();\n                auto p=f.shortest_path(s,j);\n\
    \                if(d[j]<0) { if(!p.empty()) std::abort(); continue; }\n     \
    \           if(p.size()!=std::size_t(d[j]+1)||p.front()!=s||p.back()!=j) std::abort();\n\
    \                for(std::size_t k=1;k<p.size();++k) if(!edges(p[k-1],p[k])) std::abort();\n\
    \            }\n        }\n    }\n    std::cout<<cases<<\" independent closed/half-open\
    \ BFS distances and witnesses match\\n\";\n}\nint main(int argc,char** argv) {\n\
    \    if(argc==2 && std::string_view(argv[1])==\"check\") { cross_check(); return\
    \ 0; }\n    std::cout<<std::fixed<<std::setprecision(4);\n    if(argc==3) {\n\
    \        const auto d=make(argv[1],120000,600000);\n        std::uint64_t sum=0;\n\
    \        if(std::string_view(argv[2])==\"fast\") { const F f(d.v,d.mode);sum=digest(f,d);\
    \ }\n        else { const Lift b(d.v,d.mode);sum=digest(b,d); }\n        rusage\
    \ u{};getrusage(RUSAGE_SELF,&u);\n        std::cout<<argv[1]<<' '<<argv[2]<<\"\
    \ max RSS \"<<u.ru_maxrss<<\" KiB check \"<<sum<<'\\n';\n        return 0;\n \
    \   }\n    bench(\"chain\",64,4);\n    bench(\"chain\",120000,4);\n    for(const\
    \ auto k:{\"chain\",\"uniform-chain\",\"nested\",\"sparse\",\"dense-touching\"\
    }) bench(k,120000,600000);\n}\n"
  dependsOn:
  - fast/graph/IntervalGraphDistanceIndex.hpp
  - daily/graph/IntervalGraphColoring.hpp
  isVerificationFile: false
  path: benchmarks/interval_graph_distance_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/interval_graph_distance_index.cpp
layout: document
redirect_from:
- /library/benchmarks/interval_graph_distance_index.cpp
- /library/benchmarks/interval_graph_distance_index.cpp.html
title: benchmarks/interval_graph_distance_index.cpp
---
