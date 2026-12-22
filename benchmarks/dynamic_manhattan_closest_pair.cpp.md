---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/DynamicManhattanClosestPair.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\u542B\u3080\u30DE\u30F3\
      \u30CF\u30C3\u30BF\u30F3\u6700\u8FD1\u70B9\u5BFE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/DynamicManhattanClosestPair.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/DynamicManhattanClosestPair.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\nstruct DynamicManhattanPoint {\n    std::int64_t x,y,offset,color;\n  \
    \  int begin,end; // active in [begin,end), referring to snapshot indices\n};\n\
    struct DynamicManhattanPair {\n    __int128_t score;\n    int first,second;\n\
    \    bool operator==(const DynamicManhattanPair&) const=default;\n};\nenum class\
    \ DynamicManhattanMethod { Automatic, StaticSweep, Rollback };\nstruct DynamicManhattanResult\
    \ {\n    DynamicManhattanMethod method;\n    std::vector<std::optional<DynamicManhattanPair>>\
    \ answers;\n};\n\nnamespace dynamic_manhattan_detail {\nusing W=__int128_t;\n\
    using Points=std::span<const DynamicManhattanPoint>;\nusing Answer=std::optional<DynamicManhattanPair>;\n\
    \ninline void relax(Answer& a,const DynamicManhattanPair& b) {\n    if(!a || std::tie(b.score,b.first,b.second)<std::tie(a->score,a->first,a->second))\
    \ a=b;\n}\ninline DynamicManhattanPair evaluate(Points p,int i,int j) {\n    if(i>j)\
    \ std::swap(i,j);\n    const W dx=W(p[i].x)-p[j].x,dy=W(p[i].y)-p[j].y;\n    return\
    \ {(dx<0?-dx:dx)+(dy<0?-dy:dy)+W(p[i].offset)+p[j].offset,i,j};\n}\n\nstruct Plan\
    \ {\n    std::vector<int> live,times,begin,end;\n    std::size_t base=1;\n   \
    \ std::uint64_t placements=0,static_visits=0;\n    Plan(int snapshots,Points p):times{0,snapshots},begin(p.size()),end(p.size())\
    \ {\n        const int n=static_cast<int>(p.size());\n        for(int i=0;i<n;++i)\
    \ {\n            const auto& x=p[i];\n            if(x.begin<0 || x.begin>x.end\
    \ || x.end>snapshots)\n                throw std::invalid_argument(\"invalid Manhattan\
    \ point lifetime\");\n            if(x.begin==x.end) continue;\n            live.push_back(i);times.push_back(x.begin);times.push_back(x.end);\n\
    \        }\n        std::sort(times.begin(),times.end());times.erase(std::unique(times.begin(),times.end()),times.end());\n\
    \        if(live.empty()) return;\n        const auto k=times.size()-1;\n    \
    \    base=std::bit_ceil(k);\n        std::vector<int> delta(times.size());\n \
    \       for(int i:live) {\n            begin[i]=static_cast<int>(std::lower_bound(times.begin(),times.end(),p[i].begin)-times.begin());\n\
    \            end[i]=static_cast<int>(std::lower_bound(times.begin(),times.end(),p[i].end)-times.begin());\n\
    \            ++delta[begin[i]];--delta[end[i]];\n            for(std::size_t l=base+static_cast<std::size_t>(begin[i]),r=base+static_cast<std::size_t>(end[i]);\n\
    \                l<r;l/=2,r/=2) {\n                if(l&1) {++placements;++l;}\n\
    \                if(r&1) {++placements;--r;}\n            }\n        }\n     \
    \   int active=0;\n        for(std::size_t i=0;i<k;++i) {active+=delta[i];if(active>=2)\
    \ static_visits+=active;}\n    }\n};\n\nstruct Ranks {\n    std::vector<int> x,y,in_y_order;\n\
    \    int nx=0,ny=0;\n    Ranks(Points p,const std::vector<int>& live):x(p.size()),y(p.size()),in_y_order(live)\
    \ {\n        auto xs=live;\n        std::sort(xs.begin(),xs.end(),[&](int a,int\
    \ b){return p[a].x<p[b].x;});\n        std::sort(in_y_order.begin(),in_y_order.end(),[&](int\
    \ a,int b){return p[a].y<p[b].y;});\n        for(std::size_t i=0;i<live.size();++i)\
    \ {\n            if(!i || p[xs[i]].x!=p[xs[i-1]].x) ++nx;\n            if(!i ||\
    \ p[in_y_order[i]].y!=p[in_y_order[i-1]].y) ++ny;\n            x[xs[i]]=nx;y[in_y_order[i]]=ny;\n\
    \        }\n    }\n};\nstruct Top {int a=-1,b=-1;bool operator==(const Top&) const=default;};\n\
    struct Pass {\n    Points p;\n    bool distinct;\n    std::vector<int> x,y;\n\
    \    std::vector<W> key;\n    Pass(Points points,bool colors,const Plan& plan,const\
    \ Ranks& rank,int sx,int sy)\n        :p(points),distinct(colors),x(rank.x),y(rank.y),key(p.size())\
    \ {\n        for(int i:plan.live) {\n            if(sx<0) x[i]=rank.nx+1-x[i];\n\
    \            if(sy<0) y[i]=rank.ny+1-y[i];\n            key[i]=W(sx)*p[i].x+W(sy)*p[i].y-p[i].offset;\n\
    \        }\n    }\n    bool better(int i,int j) const {\n        return i>=0 &&\
    \ (j<0 || key[i]>key[j] || (key[i]==key[j] && i<j));\n    }\n    int eligible(Top\
    \ a,int i) const {\n        return a.a>=0 && distinct && p[a.a].color==p[i].color\
    \ ? a.b : a.a;\n    }\n    Top add(Top a,int i) const {\n        if(!distinct)\
    \ return better(i,a.a)?Top{i,-1}:a;\n        if(a.a>=0 && p[a.a].color==p[i].color)\
    \ {\n            if(better(i,a.a)) a.a=i;\n            return a;\n        }\n\
    \        if(better(i,a.a)) return {i,a.a};\n        if(better(i,a.b)) a.b=i;\n\
    \        return a;\n    }\n};\n\nstruct RollbackFenwick {\n    struct Row {std::vector<int>\
    \ y;std::size_t offset=0;};\n    const Pass& pass;\n    std::vector<Row> rows;\n\
    \    std::vector<Top> data;\n    std::vector<std::pair<std::size_t,Top>> history;\n\
    \    RollbackFenwick(const Pass& p,const Ranks& rank,bool reverse_y)\n       \
    \ :pass(p),rows(static_cast<std::size_t>(rank.nx)+1) {\n        const auto push=[&](int\
    \ i) {\n            for(int k=p.x[i];k<=rank.nx;k+=k&-k) {\n                auto&\
    \ y=rows[k].y;\n                if(y.empty() || y.back()!=p.y[i]) y.push_back(p.y[i]);\n\
    \            }\n        };\n        if(reverse_y) for(auto i=rank.in_y_order.rbegin();i!=rank.in_y_order.rend();++i)\
    \ push(*i);\n        else for(int i:rank.in_y_order) push(i);\n        std::size_t\
    \ cells=0;\n        for(auto& row:rows) {\n            row.offset=cells;\n   \
    \         const auto add=row.y.size()+1;\n            if(add>data.max_size()-cells)\
    \ throw std::length_error(\"Manhattan Fenwick table too large\");\n          \
    \  cells+=add;\n        }\n        data.resize(cells);\n    }\n    int query(int\
    \ i) const {\n        int best=-1;\n        for(int k=pass.x[i];k;k-=k&-k) {\n\
    \            const auto& row=rows[k];\n            int j=static_cast<int>(std::upper_bound(row.y.begin(),row.y.end(),pass.y[i])-row.y.begin());\n\
    \            for(;j;j-=j&-j) {\n                int u=pass.eligible(data[row.offset+static_cast<std::size_t>(j)],i);\n\
    \                if(pass.better(u,best)) best=u;\n            }\n        }\n \
    \       return best;\n    }\n    void insert(int i) {\n        for(int k=pass.x[i];static_cast<std::size_t>(k)<rows.size();k+=k&-k)\
    \ {\n            const auto& row=rows[k];\n            int j=static_cast<int>(std::lower_bound(row.y.begin(),row.y.end(),pass.y[i])-row.y.begin())+1;\n\
    \            for(;static_cast<std::size_t>(j)<=row.y.size();j+=j&-j) {\n     \
    \           auto t=row.offset+static_cast<std::size_t>(j);\n                const\
    \ auto now=pass.add(data[t],i);\n                if(now!=data[t]) {history.emplace_back(t,data[t]);data[t]=now;}\n\
    \            }\n        }\n    }\n    void restore(std::size_t saved) {\n    \
    \    while(history.size()>saved) {\n            const auto [i,old]=history.back();history.pop_back();data[i]=old;\n\
    \        }\n    }\n};\n\ninline void rollback_answers(Points p,bool colors,const\
    \ Plan& plan,const Ranks& rank,\n                             std::vector<Answer>&\
    \ out) {\n    std::vector<std::vector<int>> segment;\n    if(plan.base>segment.max_size()/2)\
    \ throw std::length_error(\"Manhattan time tree too large\");\n    segment.resize(2*plan.base);\n\
    \    for(int i:plan.live)\n        for(std::size_t l=plan.base+static_cast<std::size_t>(plan.begin[i]),\n\
    \                        r=plan.base+static_cast<std::size_t>(plan.end[i]);l<r;l/=2,r/=2)\
    \ {\n            if(l&1)segment[l++].push_back(i);\n            if(r&1)segment[--r].push_back(i);\n\
    \        }\n    for(int sx:{1,-1}) for(int sy:{1,-1}) {\n        const Pass pass(p,colors,plan,rank,sx,sy);\n\
    \        RollbackFenwick fenwick(pass,rank,sy<0);\n        const auto visit=[&](auto&&\
    \ self,std::size_t node,Answer best)->void {\n            const auto checkpoint=fenwick.history.size();\n\
    \            for(int i:segment[node]) {\n                const int j=fenwick.query(i);\n\
    \                if(j>=0) relax(best,evaluate(p,i,j));\n                fenwick.insert(i);\n\
    \            }\n            if(node>=plan.base) {\n                const auto\
    \ t=node-plan.base;\n                if(t<out.size() && best) relax(out[t],*best);\n\
    \            } else {\n                self(self,2*node,best);self(self,2*node+1,best);\n\
    \            }\n            fenwick.restore(checkpoint);\n        };\n       \
    \ visit(visit,1,std::nullopt);\n    }\n}\n\ninline void static_answers(Points\
    \ p,bool colors,const Plan& plan,const Ranks& rank,\n                        \
    \   std::vector<Answer>& out) {\n    std::vector<std::vector<int>> enter(out.size()),leave(out.size());\n\
    \    for(int i:plan.live) {\n        enter[plan.begin[i]].push_back(i);\n    \
    \    if(static_cast<std::size_t>(plan.end[i])<out.size()) leave[plan.end[i]].push_back(i);\n\
    \    }\n    for(int sx:{1,-1}) for(int sy:{1,-1}) {\n        const Pass pass(p,colors,plan,rank,sx,sy);\n\
    \        std::vector<Top> bit(static_cast<std::size_t>(rank.ny)+1);\n        std::vector<int>\
    \ touched,active,sorted,position(p.size(),-1);\n        for(std::size_t t=0;t<out.size();++t)\
    \ {\n            for(int i:leave[t]) {\n                const int pos=position[i],last=active.back();\n\
    \                active[pos]=last;position[last]=pos;active.pop_back();position[i]=-1;\n\
    \            }\n            for(int i:enter[t]) {\n                position[i]=static_cast<int>(active.size());active.push_back(i);\n\
    \            }\n            if(active.size()<2) continue;\n            sorted=active;\n\
    \            std::sort(sorted.begin(),sorted.end(),[&](int a,int b) {\n      \
    \          return pass.x[a]==pass.x[b]?a<b:pass.x[a]<pass.x[b];\n            });\n\
    \            for(int i:sorted) {\n                int best=-1;\n             \
    \   for(int j=pass.y[i];j;j-=j&-j) {\n                    const int z=pass.eligible(bit[j],i);\n\
    \                    if(pass.better(z,best))best=z;\n                }\n     \
    \           if(best>=0) relax(out[t],evaluate(p,i,best));\n                for(int\
    \ j=pass.y[i];j<=rank.ny;j+=j&-j) {\n                    if(bit[j].a<0)touched.push_back(j);\n\
    \                    bit[j]=pass.add(bit[j],i);\n                }\n         \
    \   }\n            for(int j:touched)bit[j]={};\n            touched.clear();\n\
    \        }\n    }\n}\n} // namespace dynamic_manhattan_detail\n\n// Score = L1\
    \ distance + both offsets, with lexicographically smallest input\n// index pair\
    \ on ties. Single lifetime per input record; equal coordinates are allowed.\n\
    inline DynamicManhattanResult dynamic_manhattan_closest_pair(\n    int snapshots,std::span<const\
    \ DynamicManhattanPoint> points,bool distinct_colors=false,\n    DynamicManhattanMethod\
    \ method=DynamicManhattanMethod::Automatic) {\n    using namespace dynamic_manhattan_detail;\n\
    \    if(snapshots<0) throw std::invalid_argument(\"negative Manhattan snapshot\
    \ count\");\n    if(points.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))\n\
    \        throw std::length_error(\"too many Manhattan lifetime records\");\n \
    \   const Plan plan(snapshots,points);\n    if(method==DynamicManhattanMethod::Automatic)\
    \ {\n        const auto l=static_cast<std::uint64_t>(std::bit_width(plan.live.size()));\n\
    \        const auto effort=(plan.placements+plan.live.size())*l;\n        method=plan.static_visits>2*effort\
    \ ? DynamicManhattanMethod::Rollback\n                                       \
    \    : DynamicManhattanMethod::StaticSweep;\n    }\n    if(method!=DynamicManhattanMethod::Rollback\
    \ && method!=DynamicManhattanMethod::StaticSweep)\n        throw std::invalid_argument(\"\
    unknown Manhattan closest pair method\");\n    DynamicManhattanResult out{method,std::vector<Answer>(snapshots)};\n\
    \    if(plan.live.size()<2 || !plan.static_visits) return out;\n    const Ranks\
    \ rank(points,plan.live);\n    std::vector<Answer> compact(plan.times.size()-1);\n\
    \    if(method==DynamicManhattanMethod::Rollback) rollback_answers(points,distinct_colors,plan,rank,compact);\n\
    \    else static_answers(points,distinct_colors,plan,rank,compact);\n    for(std::size_t\
    \ t=0;t<compact.size();++t)\n        std::fill(out.answers.begin()+plan.times[t],out.answers.begin()+plan.times[t+1],compact[t]);\n\
    \    return out;\n}\n\n} // namespace eez::fast\n#line 3 \"benchmarks/dynamic_manhattan_closest_pair.cpp\"\
    \n#include <array>\n#include <chrono>\n#line 6 \"benchmarks/dynamic_manhattan_closest_pair.cpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#line 10 \"benchmarks/dynamic_manhattan_closest_pair.cpp\"\
    \n#include <random>\n#include <string_view>\n#line 14 \"benchmarks/dynamic_manhattan_closest_pair.cpp\"\
    \nusing namespace eez::fast;\nusing P=DynamicManhattanPoint;\nusing Pair=DynamicManhattanPair;\n\
    using M=DynamicManhattanMethod;\nusing I=std::int64_t;\nusing W=__int128_t;\n\
    using Clock=std::chrono::steady_clock;\nstatic double med(std::vector<double>\
    \ x){std::sort(x.begin(),x.end());return x[x.size()/2];}\nstatic double ms(Clock::time_point\
    \ a){return std::chrono::duration<double,std::milli>(Clock::now()-a).count();}\n\
    static Pair eval(const std::vector<P>& p,int i,int j){W a=W(p[i].x)-p[j].x,b=W(p[i].y)-p[j].y;return\
    \ {(a<0?-a:a)+(b<0?-b:b)+W(p[i].offset)+p[j].offset,i,j};}\nstatic std::vector<std::optional<Pair>>\
    \ brute(int t,const std::vector<P>& p,bool color){\n std::vector<std::optional<Pair>>\
    \ a(t);\n for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j){\n\
    \  if(color&&p[i].color==p[j].color)continue;\n  auto v=eval(p,i,j);\n  for(int\
    \ k=std::max(p[i].begin,p[j].begin);k<std::min(p[i].end,p[j].end);++k)\n   if(!a[k]||std::tie(v.score,v.first,v.second)<std::tie(a[k]->score,a[k]->first,a[k]->second))a[k]=v;\n\
    \ }\n return a;\n}\nstatic void check(){\n std::mt19937_64 r(9175831);int total=0;\n\
    \ for(int c=0;c<650;++c){\n  int t=r()%22,n=r()%42;std::vector<P> p;\n  auto val=[&]()->I{if(c%6==0&&r()%3==0)return\
    \ r()%2?INT64_MAX-I(r()%6):INT64_MIN+I(r()%6);return I(r()%41)-20;};\n  for(int\
    \ q=0;q<n;++q){auto st=int(r()%(t+1)),en=int(r()%(t+1));if(st>en)std::swap(st,en);p.push_back({val(),val(),val(),I(r()%5)-2,st,en});}\n\
    \  for(bool colors:{false,true}){\n   auto ref=brute(t,p,colors);\n   for(auto\
    \ method:{M::Automatic,M::StaticSweep,M::Rollback}){\n    auto x=dynamic_manhattan_closest_pair(t,p,colors,method);\n\
    \    if(x.answers!=ref){std::cerr<<\"wrong independent fixture \"<<c<<\"\\n\"\
    ;std::abort();}\n   }\n   total+=t;\n  }\n }\n std::cout<<total<<\" brute snapshot\
    \ scores and canonical witnesses, each all three methods\\n\";\n}\nstatic void\
    \ bench(std::string_view name,int n,int t,int kind,bool colors){\n std::mt19937_64\
    \ r(47117);std::vector<P> p;\n for(int i=0;i<n;++i){\n  int l=0,h=t;\n  if(kind==0){l=int(r()%(t/3));h=t-int(r()%(t/3));}\n\
    \  else if(kind==1){l=int(r()%t);h=std::min(t,l+1+int(r()%12));}\n  else if(kind==3){l=int(r()%t);h=std::min(t,l+1+int(r()%t));}\n\
    \  p.push_back({I(r()%10000)-5000,I(r()%10000)-5000,I(r()%900)-450,I(r()%7),l,h});\n\
    \ }\n std::array<std::vector<double>,3> d;\n std::vector<std::optional<Pair>>\
    \ expected;\n M chosen=M::Automatic;\n for(int rep=0;rep<5;++rep)for(int pass=0;pass<3;++pass){\n\
    \  const int k=(rep+pass)%3;auto t0=Clock::now();\n  auto x=dynamic_manhattan_closest_pair(t,p,colors,k==0?M::StaticSweep:k==1?M::Rollback:M::Automatic);\n\
    \  d[k].push_back(ms(t0));if(k==2)chosen=x.method;\n  if(rep==0&&pass==0)expected=x.answers;\n\
    \  if(x.answers!=expected){std::cerr<<\"mismatch \"<<name<<\"\\n\";std::abort();}\n\
    \ }\n std::cout<<name<<\" N=\"<<n<<\" T=\"<<t<<\" colored=\"<<colors\n       \
    \   <<\" static \"<<med(d[0])<<\" rollback \"<<med(d[1])<<\" auto \"<<med(d[2])\n\
    \          <<\" ms selected \"<<(chosen==M::Rollback?\"rollback\":\"static\")<<'\\\
    n';\n}\nint main(int argc,char**){if(argc>1){check();return 0;} bench(\"broad\"\
    ,2800,1600,0,true);bench(\"short\",5000,1600,1,true);bench(\"identical\",5000,1600,2,true);bench(\"\
    tiny time\",3000,20,3,true);bench(\"broad unrestricted\",2800,1600,0,false);}\n"
  code: "#include \"../fast/geometry/DynamicManhattanClosestPair.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iostream>\n#include <limits>\n#include <optional>\n#include <random>\n\
    #include <string_view>\n#include <tuple>\n#include <vector>\nusing namespace eez::fast;\n\
    using P=DynamicManhattanPoint;\nusing Pair=DynamicManhattanPair;\nusing M=DynamicManhattanMethod;\n\
    using I=std::int64_t;\nusing W=__int128_t;\nusing Clock=std::chrono::steady_clock;\n\
    static double med(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}\n\
    static double ms(Clock::time_point a){return std::chrono::duration<double,std::milli>(Clock::now()-a).count();}\n\
    static Pair eval(const std::vector<P>& p,int i,int j){W a=W(p[i].x)-p[j].x,b=W(p[i].y)-p[j].y;return\
    \ {(a<0?-a:a)+(b<0?-b:b)+W(p[i].offset)+p[j].offset,i,j};}\nstatic std::vector<std::optional<Pair>>\
    \ brute(int t,const std::vector<P>& p,bool color){\n std::vector<std::optional<Pair>>\
    \ a(t);\n for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j){\n\
    \  if(color&&p[i].color==p[j].color)continue;\n  auto v=eval(p,i,j);\n  for(int\
    \ k=std::max(p[i].begin,p[j].begin);k<std::min(p[i].end,p[j].end);++k)\n   if(!a[k]||std::tie(v.score,v.first,v.second)<std::tie(a[k]->score,a[k]->first,a[k]->second))a[k]=v;\n\
    \ }\n return a;\n}\nstatic void check(){\n std::mt19937_64 r(9175831);int total=0;\n\
    \ for(int c=0;c<650;++c){\n  int t=r()%22,n=r()%42;std::vector<P> p;\n  auto val=[&]()->I{if(c%6==0&&r()%3==0)return\
    \ r()%2?INT64_MAX-I(r()%6):INT64_MIN+I(r()%6);return I(r()%41)-20;};\n  for(int\
    \ q=0;q<n;++q){auto st=int(r()%(t+1)),en=int(r()%(t+1));if(st>en)std::swap(st,en);p.push_back({val(),val(),val(),I(r()%5)-2,st,en});}\n\
    \  for(bool colors:{false,true}){\n   auto ref=brute(t,p,colors);\n   for(auto\
    \ method:{M::Automatic,M::StaticSweep,M::Rollback}){\n    auto x=dynamic_manhattan_closest_pair(t,p,colors,method);\n\
    \    if(x.answers!=ref){std::cerr<<\"wrong independent fixture \"<<c<<\"\\n\"\
    ;std::abort();}\n   }\n   total+=t;\n  }\n }\n std::cout<<total<<\" brute snapshot\
    \ scores and canonical witnesses, each all three methods\\n\";\n}\nstatic void\
    \ bench(std::string_view name,int n,int t,int kind,bool colors){\n std::mt19937_64\
    \ r(47117);std::vector<P> p;\n for(int i=0;i<n;++i){\n  int l=0,h=t;\n  if(kind==0){l=int(r()%(t/3));h=t-int(r()%(t/3));}\n\
    \  else if(kind==1){l=int(r()%t);h=std::min(t,l+1+int(r()%12));}\n  else if(kind==3){l=int(r()%t);h=std::min(t,l+1+int(r()%t));}\n\
    \  p.push_back({I(r()%10000)-5000,I(r()%10000)-5000,I(r()%900)-450,I(r()%7),l,h});\n\
    \ }\n std::array<std::vector<double>,3> d;\n std::vector<std::optional<Pair>>\
    \ expected;\n M chosen=M::Automatic;\n for(int rep=0;rep<5;++rep)for(int pass=0;pass<3;++pass){\n\
    \  const int k=(rep+pass)%3;auto t0=Clock::now();\n  auto x=dynamic_manhattan_closest_pair(t,p,colors,k==0?M::StaticSweep:k==1?M::Rollback:M::Automatic);\n\
    \  d[k].push_back(ms(t0));if(k==2)chosen=x.method;\n  if(rep==0&&pass==0)expected=x.answers;\n\
    \  if(x.answers!=expected){std::cerr<<\"mismatch \"<<name<<\"\\n\";std::abort();}\n\
    \ }\n std::cout<<name<<\" N=\"<<n<<\" T=\"<<t<<\" colored=\"<<colors\n       \
    \   <<\" static \"<<med(d[0])<<\" rollback \"<<med(d[1])<<\" auto \"<<med(d[2])\n\
    \          <<\" ms selected \"<<(chosen==M::Rollback?\"rollback\":\"static\")<<'\\\
    n';\n}\nint main(int argc,char**){if(argc>1){check();return 0;} bench(\"broad\"\
    ,2800,1600,0,true);bench(\"short\",5000,1600,1,true);bench(\"identical\",5000,1600,2,true);bench(\"\
    tiny time\",3000,20,3,true);bench(\"broad unrestricted\",2800,1600,0,false);}\n"
  dependsOn:
  - fast/geometry/DynamicManhattanClosestPair.hpp
  isVerificationFile: false
  path: benchmarks/dynamic_manhattan_closest_pair.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/dynamic_manhattan_closest_pair.cpp
layout: document
redirect_from:
- /library/benchmarks/dynamic_manhattan_closest_pair.cpp
- /library/benchmarks/dynamic_manhattan_closest_pair.cpp.html
title: benchmarks/dynamic_manhattan_closest_pair.cpp
---
