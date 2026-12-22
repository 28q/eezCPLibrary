---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_manhattan_closest_pair.cpp
    title: benchmarks/dynamic_manhattan_closest_pair.cpp
  - icon: ':warning:'
    path: tests/dynamic_manhattan_closest_pair.cpp
    title: tests/dynamic_manhattan_closest_pair.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/DynamicManhattanClosestPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicManhattanClosestPair.hpp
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
    \    return out;\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicManhattanClosestPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/DynamicManhattanClosestPair.hpp.html\n\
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
    \    return out;\n}\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/DynamicManhattanClosestPair.hpp
  requiredBy:
  - benchmarks/dynamic_manhattan_closest_pair.cpp
  - tests/dynamic_manhattan_closest_pair.cpp
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/DynamicManhattanClosestPair.hpp
layout: document
title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\u542B\u3080\u30DE\u30F3\u30CF\
  \u30C3\u30BF\u30F3\u6700\u8FD1\u70B9\u5BFE"
---

## 問題

各点の座標 $(x_i,y_i)$ と有効期間 $[l_i,r_i)$ が与えられる。時刻ごとに、その時点で有効な異なる 2 点 $i,j$ を選び、

$$
  |x_i-x_j|+|y_i-y_j|+w_i+w_j
$$

を最小化する。$w_i$ は各点の補正値で、通常のマンハッタン距離なら 0。必要なら、選ぶ 2 点の色が異なるという制約も付けられる。

## API

- `DynamicManhattanPoint{x,y,offset,color,begin,end}`：座標・補正値・色はすべて符号付き 64 bit。`begin<=t && t<end` の時刻で有効。同じ座標の点は別の入力として扱う。空期間は無視する。
- `eez::fast::dynamic_manhattan_closest_pair(T, points[, distinct_colors[, method]])`：時刻は $0,\ldots,T-1$。`result.answers[t]` は `optional<DynamicManhattanPair>`。選べる対がなければ `nullopt`。
- 解の `first,second` は昇順の 0 始まり入力番号。同じ最小値なら番号対が辞書順で最小のもの。`score` は負にもなりうる符号付き `__int128_t`。各入力が符号付き 64 bit 全域でも、安全に計算する（結果は $[-2^{64},3\cdot2^{64}-4]$）。GCC・Clang の 128 bit 整数拡張を使う。
- `distinct_colors=true` は異なる色の対のみ。方式は `DynamicManhattanMethod::Automatic`（既定）、`StaticSweep`、`Rollback` のいずれか。`result.method` で選ばれた方式を確認できる。負の時刻数や不正な期間は `invalid_argument`。レコード数は `INT_MAX/2` 以下。
- 1 レコードは 1 有効期間。再追加は別レコードにする。時刻が大きく飛ぶ場合、必要な問い合わせ時刻だけを昇順に並べ、期間の端を二分探索でその番号に直してから渡す。未来の期間が分からない完全オンライン版ではない。

~~~cpp
#include "fast/geometry/DynamicManhattanClosestPair.hpp"
#include <cassert>
int main() {
    using namespace eez::fast;
    const DynamicManhattanPoint points[]{
        {0,0, 0,1,0,3}, {2,0,-1,2,1,4}, {0,1,0,1,2,4}
    };
    auto result=dynamic_manhattan_closest_pair(4,points,true);
    assert(!result.answers[0]);
    assert(result.answers[1]->score==1);
    assert(result.answers[2]->first==0 && result.answers[2]->second==1);
    assert(result.answers[3]->score==2);
}
~~~

## 計算量

入力レコード数 $N$、時刻数 $T$、有効点集合が変わらない連続区間の個数 $K$ とする。時刻方向は先に $K$ 区間に圧縮する。$L=\log(N+1)$、区間 $s$ の有効点数 $A_s$、その最大を $A$ とする。

| 方式 | 時間 | 空間（出力込み） |
|---|---|---|
| `StaticSweep` | $O(T+NL+L\sum_s A_s)$ | $O(T+N)$ |
| `Rollback` | $O(T+(N+P)L^2)$ | $O(T+P+NL+AL^2)$ |

$P$ は、時間セグメント木に分解した全有効期間の区間数で、$O(N\log(K+1))$。`StaticSweep` は各有効点集合に対する平面掃引を行い、同じ集合が連続する時刻では結果を再利用する。`Automatic` は $\sum_s A_s$ と、時間木への格納回数・Fenwick 木の深さから見積もった処理量を比較する。最速を保証するものではない。特に `Rollback` の復元履歴は大きくなりうる。

## 仕組み

座標軸の符号をそれぞれ反転した 4 通りで考える。ある向きで $x_i\le x_j,\ y_i\le y_j$ なら、点 $j$ と組む最良の $i$ は、範囲内で $x_i+y_i-w_i$ が最大の点。色制約がある場合も、各 Fenwick 木のセルに色の異なる上位 2 点を持てば、$j$ の色を除いた最大値が得られる。

`Rollback` では、点の有効期間を時間セグメント木に分ける。根から葉に進むとき、追加する点と今ある点の最良の組を 2 次元 Fenwick 木で調べてから、その点を追加する。各葉では必要な点がちょうど 1 回ずつ追加されているため、追加順で後に来た点の時点で各点対を考慮できる。子から戻るときに Fenwick 木の変更を取り消す。4 通りの反転は順に処理し、同時に 4 個の表は確保しない。

関連研究：[Eppstein, Dynamic Euclidean Minimum Spanning Trees and Extrema of Binary Functions](https://doi.org/10.1007/BF02574030)。このライブラリは期間が与えられるオフライン版で、論文のオンライン計算量は主張しない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。入力生成は除き、期間の圧縮と前処理・全時刻の解の生成を含む。静的掃引・ロールバック・自動選択で、すべてのスコアと番号対が一致した。

| 有効期間 | レコード数 / 時刻数 | 静的掃引 | ロールバック | 自動 |
|---|---:|---:|---:|---:|
| 長く重なる・異色制約あり | 2,800 / 1,600 | 1,041 ms | 109 ms | 109 ms（ロールバック） |
| 長く重なる・異色制約なし | 2,800 / 1,600 | 837 ms | 90.3 ms | 89.0 ms（ロールバック） |
| 1〜12 時刻だけ有効 | 5,000 / 1,600 | 15.4 ms | 51.0 ms | 15.6 ms（静的） |
| 期間がすべて同じ | 5,000 / 1,600 | 5.00 ms | 30.5 ms | 5.06 ms（静的） |
| 時刻が少ない | 3,000 / 20 | 16.4 ms | 36.1 ms | 16.5 ms（静的） |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/dynamic_manhattan_closest_pair.cpp)。ロールバックの利点は、多数の点が重なる状態が何度も変化し、掃引を繰り返す費用が大きい入力で出る。
