---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: fast/geometry/OrthogonalSegmentNearest.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u8EF8\u5E73\u884C\u7DDA\u5206\u3078\u306E\u6700\
      \u8FD1\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentNearest.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n#include <bit>\n#include\
    \ <cstddef>\n#line 8 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\nclass OrthogonalSegmentNearest {\npublic:\n    using Point =\
    \ eez::daily::IntPoint;\n    using Cost = __int128_t;\n    struct Segment { Point\
    \ a,b; std::int64_t weight=0; };\n    enum class Metric { manhattan, chebyshev\
    \ };\n    enum class Backend { automatic, direct, sweep, box_tree };\n    struct\
    \ Options {\n        Backend backend=Backend::automatic;\n        std::size_t\
    \ direct_budget=500'000;\n        // Zero selects the guarded automatic budget,\
    \ not an unlimited tree.\n        std::size_t tree_budget=0;\n    };\n    struct\
    \ Answer {\n        Cost score;\n        std::size_t segment;\n        Point point;\n\
    \        bool operator==(const Answer&) const = default;\n    };\n    struct Result\
    \ {\n        std::vector<std::optional<Answer>> at;\n        std::size_t tree_queries=0;\n\
    \        std::size_t sweep_queries=0;\n    };\n\nprivate:\n    using I = std::int64_t;\n\
    \    using Id = std::size_t;\n    using W = Cost;\n    static constexpr Id none=std::numeric_limits<Id>::max();\n\
    \    struct Box { I xl,yl,xr,yr,w; };\n    struct Key { W value=0; Id id=none;\
    \ };\n\n    static Key best(Key a,Key b) {\n        return b.id!=none && (a.id==none\
    \ || a.value<b.value ||\n               (a.value==b.value && b.id<a.id)) ? b :\
    \ a;\n    }\n    static W abs(W v) { return v<0?-v:v; }\n    static W value(Box\
    \ b,Point p,Metric m) {\n        const W x=abs(W(p.x)-std::clamp(p.x,b.xl,b.xr));\n\
    \        const W y=abs(W(p.y)-std::clamp(p.y,b.yl,b.yr));\n        return (m==Metric::manhattan?x+y:std::max(x,y))+b.w;\n\
    \    }\n    static void relax(std::optional<Answer>& r,std::span<const Box> s,Point\
    \ p,Id id,Metric m) {\n        if(id==none) return;\n        const auto b=s[id];\n\
    \        const W x=value(b,p,m);\n        if(!r || x<r->score || (x==r->score\
    \ && id<r->segment))\n            r=Answer{x,id,{std::clamp(p.x,b.xl,b.xr),std::clamp(p.y,b.yl,b.yr)}};\n\
    \    }\n\n    class Tree {\n        struct Node { Box box; Id l,r,first=none,second=none,min_id=none;\
    \ };\n        std::span<const Box> s_;\n        std::vector<Id> x_,y_,scratch_;\n\
    \        std::vector<bool> in_left_;\n        std::vector<Node> t_;\n\n      \
    \  W center(Id i,bool y) const {\n            const auto b=s_[i];\n          \
    \  return y?W(b.yl)+b.yr:W(b.xl)+b.xr;\n        }\n        Id build(Id l,Id r)\
    \ {\n            const Id id=t_.size();\n            t_.push_back({{},l,r});\n\
    \            if(r-l<=8) {\n                auto& a=t_[id];\n                a.box=s_[x_[l]];\n\
    \                a.min_id=x_[l];\n                for(Id j=l+1;j<r;++j) {\n  \
    \                  auto b=s_[x_[j]];\n                    a.box={std::min(a.box.xl,b.xl),std::min(a.box.yl,b.yl),\n\
    \                           std::max(a.box.xr,b.xr),std::max(a.box.yr,b.yr),std::min(a.box.w,b.w)};\n\
    \                    a.min_id=std::min(a.min_id,x_[j]);\n                }\n \
    \               return id;\n            }\n            const Id mid=l+(r-l)/2;\n\
    \            const bool y_axis=center(y_[r-1],true)-center(y_[l],true)>\n    \
    \            center(x_[r-1],false)-center(x_[l],false);\n            const auto&\
    \ split=y_axis?y_:x_;\n            auto& other=y_axis?x_:y_;\n            for(Id\
    \ j=l;j<r;++j) in_left_[split[j]]=j<mid;\n            Id a=l,b=mid;\n        \
    \    for(Id j=l;j<r;++j) {\n                const Id k=other[j];\n           \
    \     scratch_[in_left_[k]?a++:b++]=k;\n            }\n            std::copy(scratch_.begin()+l,scratch_.begin()+r,other.begin()+l);\n\
    \            const Id L=build(l,mid),R=build(mid,r);\n            const auto A=t_[L].box,B=t_[R].box;\n\
    \            t_[id]={{std::min(A.xl,B.xl),std::min(A.yl,B.yl),\n             \
    \        std::max(A.xr,B.xr),std::max(A.yr,B.yr),std::min(A.w,B.w)},\n       \
    \             l,r,L,R,std::min(t_[L].min_id,t_[R].min_id)};\n            return\
    \ id;\n        }\n\n    public:\n        explicit Tree(std::span<const Box> boxes)\
    \ : s_(boxes),x_(s_.size()),y_(s_.size()),\n            scratch_(s_.size()),in_left_(s_.size())\
    \ {\n            std::iota(x_.begin(),x_.end(),Id(0));\n            std::iota(y_.begin(),y_.end(),Id(0));\n\
    \            for(bool y:{false,true}) {\n                auto& a=y?y_:x_;\n  \
    \              std::sort(a.begin(),a.end(),[&](Id i,Id j) {\n                \
    \    return std::pair{center(i,y),i}<std::pair{center(j,y),j};\n             \
    \   });\n            }\n            if (!s_.empty()) build(0,s_.size());\n   \
    \         std::vector<Id>().swap(y_);\n            std::vector<Id>().swap(scratch_);\n\
    \            std::vector<bool>().swap(in_left_);\n        }\n\n        bool ask(Point\
    \ p,Metric mode,std::size_t& budget,std::optional<Answer>& out) const {\n    \
    \        if(t_.empty())return true;\n            const auto visit=[&](auto&& self,Id\
    \ u,W bound)->bool {\n                if(!budget) return false;\n            \
    \    --budget;\n                const auto& a=t_[u];\n                if(out&&(bound>out->score||(bound==out->score&&a.min_id>=out->segment)))\n\
    \                    return true;\n                if(a.first==none) {\n     \
    \               const auto n=a.r-a.l;\n                    if(budget<n) return\
    \ false;\n                    budget-=n;\n                    for(Id j=a.l;j<a.r;++j)relax(out,s_,p,x_[j],mode);\n\
    \                    return true;\n                }\n                const W\
    \ x=value(t_[a.first].box,p,mode),y=value(t_[a.second].box,p,mode);\n        \
    \        if(x<=y) return self(self,a.first,x)&&self(self,a.second,y);\n      \
    \          return self(self,a.second,y)&&self(self,a.first,x);\n            };\n\
    \            return visit(visit,0,value(t_[0].box,p,mode));\n        }\n    };\n\
    \n    static void sweep(std::span<const Box> boxes,std::span<const Point> query,Metric\
    \ mode,\n                      std::span<std::optional<Answer>> out) {\n     \
    \   const Id n=boxes.size(), q=query.size();\n        if(!n||!q) return;\n   \
    \     const bool cheb=mode==Metric::chebyshev;\n        const auto transformed=[&](Point\
    \ p) {\n            return cheb?std::pair{W(p.x)+p.y,W(p.x)-p.y}:std::pair{W(p.x),W(p.y)};\n\
    \        };\n        // Closest foot outside the projection interval is an endpoint.\n\
    \        for(int sx:{1,-1})for(int sy:{1,-1}) {\n            struct Event { W\
    \ x,y; Id id; bool query; };\n            std::vector<Event> events;\n       \
    \     std::vector<W> ys;\n            events.reserve(2*n+q);ys.reserve(2*n);\n\
    \            for(Id i=0;i<n;++i) for(Point p:{Point{boxes[i].xl,boxes[i].yl},\n\
    \                                          Point{boxes[i].xr,boxes[i].yr}}) {\n\
    \                auto [x,y]=transformed(p);\n                events.push_back({sx*x,sy*y,i,false});ys.push_back(sy*y);\n\
    \            }\n            for(Id i=0;i<q;++i) {\n                auto [x,y]=transformed(query[i]);events.push_back({sx*x,sy*y,i,true});\n\
    \            }\n            std::sort(events.begin(),events.end(),[](auto a,auto\
    \ b) {\n                return std::tie(a.x,a.query)<std::tie(b.x,b.query);\n\
    \            });\n            std::sort(ys.begin(),ys.end());\n            ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \            std::vector<Key> bit(ys.size()+1);\n            for(auto [x,y,id,is_query]:events)\
    \ {\n                Id i=std::upper_bound(ys.begin(),ys.end(),y)-ys.begin();\n\
    \                if(is_query) {\n                    Key got;\n              \
    \      for(;i;i&=i-1)got=best(got,bit[i]);\n                    relax(out[id],boxes,query[id],got.id,mode);\n\
    \                } else {\n                    Key k{x+y-W(cheb?2:1)*boxes[id].w,id};\n\
    \                    for(;i<bit.size();i+=i&(Id(0)-i))bit[i]=best(bit[i],k);\n\
    \                }\n            }\n        }\n        // The perpendicular foot\
    \ is available when the query projection is inside.\n        for(bool vertical:{false,true})\
    \ {\n            const auto along=[&](Point p){return vertical?p.y:p.x;};\n  \
    \          const auto across=[&](Point p){return vertical?p.x:p.y;};\n       \
    \     const auto height=[&](Id i){return vertical?boxes[i].xl:boxes[i].yl;};\n\
    \            std::vector<Id> order;\n            for(Id i=0;i<n;++i)\n       \
    \         if(vertical?boxes[i].yl<boxes[i].yr:boxes[i].xl<boxes[i].xr)order.push_back(i);\n\
    \            if(order.empty()) continue;\n            std::sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return height(a)<height(b);});\n            std::vector<I> axis;\n \
    \           axis.reserve(q);\n            for(Point p:query) axis.push_back(along(p));\n\
    \            std::sort(axis.begin(),axis.end());\n            axis.erase(std::unique(axis.begin(),axis.end()),axis.end());\n\
    \            std::vector<Id> iq(q),ix(q);\n            std::iota(iq.begin(),iq.end(),Id(0));\n\
    \            std::sort(iq.begin(),iq.end(),[&](Id a,Id b){return across(query[a])<across(query[b]);});\n\
    \            const Id base=axis.size();\n            for(Id i=0;i<q;++i) ix[i]=std::lower_bound(axis.begin(),axis.end(),along(query[i]))-axis.begin();\n\
    \            for(int sign:{1,-1}) {\n                std::vector<Key> tag(2*base);\n\
    \                Id j=0;\n                for(Id i:iq) {\n                   \
    \ const I at=across(query[i]);\n                    while(j<order.size()&&(sign>0?height(order[j])<=at:height(order[j])>=at))\
    \ {\n                        const Id k=order[j++];\n                        const\
    \ auto v=boxes[k];\n                        const I l=vertical?v.yl:v.xl,r=vertical?v.yr:v.xr;\n\
    \                        Id a=base+(std::lower_bound(axis.begin(),axis.end(),l)-axis.begin());\n\
    \                        Id b=base+(std::upper_bound(axis.begin(),axis.end(),r)-axis.begin());\n\
    \                        const Key z{W(sign)*height(k)-v.w,k};\n             \
    \           for(;a<b;a/=2,b/=2) {\n                            if(a%2){tag[a]=best(tag[a],z);++a;}\n\
    \                            if(b%2){--b;tag[b]=best(tag[b],z);}\n           \
    \             }\n                    }\n                    Key z;\n         \
    \           for(Id k=base+ix[i];k;k/=2)z=best(z,tag[k]);\n                   \
    \ relax(out[i],boxes,query[i],z.id,mode);\n                }\n               \
    \ std::reverse(order.begin(),order.end());\n                std::reverse(iq.begin(),iq.end());\n\
    \            }\n        }\n    }\n\npublic:\n    static Result solve(std::span<const\
    \ Segment> inputs,std::span<const Point> queries,Metric mode,\n              \
    \          Options options) {\n        if (mode!=Metric::manhattan && mode!=Metric::chebyshev)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment metric\"\
    );\n        if (options.backend!=Backend::automatic && options.backend!=Backend::direct\
    \ &&\n            options.backend!=Backend::sweep && options.backend!=Backend::box_tree)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment backend\"\
    );\n        constexpr Id ceiling=std::numeric_limits<std::ptrdiff_t>::max();\n\
    \        if (inputs.size()>ceiling/3 || queries.size()>ceiling/3)\n          \
    \  throw std::length_error(\"orthogonal segment nearest size\");\n        std::vector<Box>\
    \ boxes;\n        boxes.reserve(inputs.size());\n        for (const auto& s:inputs)\
    \ {\n            if(s.a.x!=s.b.x&&s.a.y!=s.b.y)\n                throw std::invalid_argument(\"\
    non-axis-aligned segment\");\n            boxes.push_back({std::min(s.a.x,s.b.x),std::min(s.a.y,s.b.y),\n\
    \                             std::max(s.a.x,s.b.x),std::max(s.a.y,s.b.y),s.weight});\n\
    \        }\n        Result out{std::vector<std::optional<Answer>>(queries.size())};\n\
    \        if(boxes.empty()||queries.empty()) return out;\n        if(options.backend==Backend::direct\
    \ ||\n            (options.backend==Backend::automatic && boxes.size()<=options.direct_budget/queries.size()))\
    \ {\n            for(Id j=0;j<queries.size();++j)\n                for(Id i=0;i<boxes.size();++i)\
    \ relax(out.at[j],boxes,queries[j],i,mode);\n            return out;\n       \
    \ }\n        if(options.backend!=Backend::sweep) {\n            const Tree tree(boxes);\n\
    \            constexpr Id lim=std::numeric_limits<Id>::max();\n            const\
    \ auto sat=[=](Id a,Id b){return b&&a>lim/b?lim:a*b;};\n            const Id n=boxes.size()+queries.size();\n\
    \            const Id scale=sat(n,std::bit_width(n));\n            const Id start_budget=sat(scale,2);\n\
    \            const bool calibrate=options.backend==Backend::automatic&&!options.tree_budget;\n\
    \            Id budget=options.backend==Backend::box_tree?lim:\n             \
    \   options.tree_budget?options.tree_budget:start_budget;\n            constexpr\
    \ Id sample=32;\n            for(;out.tree_queries<queries.size();) {\n      \
    \          if(options.backend==Backend::box_tree) budget=lim;\n              \
    \  if(!tree.ask(queries[out.tree_queries],mode,budget,out.at[out.tree_queries]))\
    \ {\n                    out.at[out.tree_queries].reset();\n                 \
    \   break;\n                }\n                ++out.tree_queries;\n         \
    \       if(calibrate && out.tree_queries==sample && queries.size()>sample) {\n\
    \                    const Id spent=start_budget-budget;\n                   \
    \ const Id hard_cap=sat(scale,32);\n                    const Id per_query=spent/sample+(spent%sample!=0);\n\
    \                    if(per_query>hard_cap/queries.size()) break;\n          \
    \          const Id estimate=sat(sat(per_query,queries.size()),2);\n         \
    \           budget=std::min(hard_cap,std::max(start_budget,estimate))-spent;\n\
    \                }\n            }\n        }\n        if(out.tree_queries<queries.size())\
    \ {\n            auto tail=queries.subspan(out.tree_queries);\n            sweep(boxes,tail,mode,std::span(out.at).subspan(out.tree_queries));\n\
    \            out.sweep_queries=tail.size();\n        }\n        return out;\n\
    \    }\n\n    static Result solve(std::span<const Segment> inputs,std::span<const\
    \ Point> queries,\n                        Metric mode=Metric::manhattan) {\n\
    \        return solve(inputs,queries,mode,Options{});\n    }\n};\n\n} // namespace\
    \ eez::fast\n#line 3 \"benchmarks/orthogonal_segment_nearest.cpp\"\n#include <array>\n\
    #include <cassert>\n#include <chrono>\n#line 7 \"benchmarks/orthogonal_segment_nearest.cpp\"\
    \n#include <iostream>\n#line 9 \"benchmarks/orthogonal_segment_nearest.cpp\"\n\
    #include <random>\n#line 12 \"benchmarks/orthogonal_segment_nearest.cpp\"\n\n\
    using S=eez::fast::OrthogonalSegmentNearest;\nusing I=std::int64_t;\n\nint main(){\n\
    \    std::mt19937_64 rng(913561);\n    for(auto[n,q,shape]:{std::tuple{8500,9000,0},std::tuple{16000,8000,1},\n\
    \                         std::tuple{18000,8000,2},std::tuple{20000,12,3},\n \
    \                        std::tuple{9000,6200,4}}){\n        std::vector<S::Segment>s;\n\
    \        std::vector<S::Point>p;\n        for(int i=0;i<n;i++){\n            I\
    \ a=I(rng()%40000),b=I(rng()%40000),len=shape==1?20:shape==2?19000:23000;\n  \
    \          I w=shape==2?I(rng()%82000)-41000:0;\n            if(shape==4){\n \
    \               I center=I(rng()%2000000000)-1000000000;\n                s.push_back({{center-2000000000,I(2*i)},{center+2000000000,I(2*i)},0});\n\
    \                continue;\n            }\n            if(shape==0){if(i%2)a=-a;if(i%3)b=-b;}\n\
    \            if(i%2)s.push_back({{a,b},{a+len,b},w});else s.push_back({{a,b},{a,b+len},w});\n\
    \        }\n        for(int i=0;i<q;i++)p.push_back({shape==4?0:I(rng()%41000)-500,\n\
    \                                        shape==4?I(2*(rng()%n)+1):I(rng()%41000)-500});\n\
    \        constexpr std::array modes{S::Backend::direct,S::Backend::box_tree,\n\
    \                                   S::Backend::sweep,S::Backend::automatic};\n\
    \        std::array<std::vector<double>,4>times;\n        std::vector<std::optional<S::Answer>>expected;\n\
    \        std::size_t tr=0,sw=0;\n        for(int i=0;i<5;i++)for(int j=0;j<4;j++){\n\
    \            int k=(i+j)%4;\n            auto start=std::chrono::steady_clock::now();\n\
    \            auto answer=S::solve(s,p,S::Metric::chebyshev,{modes[k]});\n    \
    \        auto end=std::chrono::steady_clock::now();\n            times[k].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            if(expected.empty())expected=answer.at;else assert(expected==answer.at);\n\
    \            if(modes[k]==S::Backend::automatic){tr=answer.tree_queries;sw=answer.sweep_queries;}\n\
    \        }\n        for(auto& t:times)std::sort(t.begin(),t.end());\n        std::cout<<\"\
    n=\"<<n<<\" q=\"<<q<<\" shape=\"<<shape<<\" direct/BVH/sweep/auto \"\n       \
    \          <<times[0][2]<<'/'<<times[1][2]<<'/'<<times[2][2]<<'/'<<times[3][2]\n\
    \                 <<\"ms; auto tree=\"<<tr<<\" sweep=\"<<sw<<'\\n'<<std::flush;\n\
    \    }\n}\n"
  code: "#include \"../fast/geometry/OrthogonalSegmentNearest.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <chrono>\n#include <cstdint>\n\
    #include <iostream>\n#include <optional>\n#include <random>\n#include <tuple>\n\
    #include <vector>\n\nusing S=eez::fast::OrthogonalSegmentNearest;\nusing I=std::int64_t;\n\
    \nint main(){\n    std::mt19937_64 rng(913561);\n    for(auto[n,q,shape]:{std::tuple{8500,9000,0},std::tuple{16000,8000,1},\n\
    \                         std::tuple{18000,8000,2},std::tuple{20000,12,3},\n \
    \                        std::tuple{9000,6200,4}}){\n        std::vector<S::Segment>s;\n\
    \        std::vector<S::Point>p;\n        for(int i=0;i<n;i++){\n            I\
    \ a=I(rng()%40000),b=I(rng()%40000),len=shape==1?20:shape==2?19000:23000;\n  \
    \          I w=shape==2?I(rng()%82000)-41000:0;\n            if(shape==4){\n \
    \               I center=I(rng()%2000000000)-1000000000;\n                s.push_back({{center-2000000000,I(2*i)},{center+2000000000,I(2*i)},0});\n\
    \                continue;\n            }\n            if(shape==0){if(i%2)a=-a;if(i%3)b=-b;}\n\
    \            if(i%2)s.push_back({{a,b},{a+len,b},w});else s.push_back({{a,b},{a,b+len},w});\n\
    \        }\n        for(int i=0;i<q;i++)p.push_back({shape==4?0:I(rng()%41000)-500,\n\
    \                                        shape==4?I(2*(rng()%n)+1):I(rng()%41000)-500});\n\
    \        constexpr std::array modes{S::Backend::direct,S::Backend::box_tree,\n\
    \                                   S::Backend::sweep,S::Backend::automatic};\n\
    \        std::array<std::vector<double>,4>times;\n        std::vector<std::optional<S::Answer>>expected;\n\
    \        std::size_t tr=0,sw=0;\n        for(int i=0;i<5;i++)for(int j=0;j<4;j++){\n\
    \            int k=(i+j)%4;\n            auto start=std::chrono::steady_clock::now();\n\
    \            auto answer=S::solve(s,p,S::Metric::chebyshev,{modes[k]});\n    \
    \        auto end=std::chrono::steady_clock::now();\n            times[k].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            if(expected.empty())expected=answer.at;else assert(expected==answer.at);\n\
    \            if(modes[k]==S::Backend::automatic){tr=answer.tree_queries;sw=answer.sweep_queries;}\n\
    \        }\n        for(auto& t:times)std::sort(t.begin(),t.end());\n        std::cout<<\"\
    n=\"<<n<<\" q=\"<<q<<\" shape=\"<<shape<<\" direct/BVH/sweep/auto \"\n       \
    \          <<times[0][2]<<'/'<<times[1][2]<<'/'<<times[2][2]<<'/'<<times[3][2]\n\
    \                 <<\"ms; auto tree=\"<<tr<<\" sweep=\"<<sw<<'\\n'<<std::flush;\n\
    \    }\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalSegmentNearest.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: benchmarks/orthogonal_segment_nearest.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/orthogonal_segment_nearest.cpp
layout: document
redirect_from:
- /library/benchmarks/orthogonal_segment_nearest.cpp
- /library/benchmarks/orthogonal_segment_nearest.cpp.html
title: benchmarks/orthogonal_segment_nearest.cpp
---
