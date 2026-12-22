---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/geometry/Delaunay2.hpp
    title: "\u30C9\u30ED\u30CD\u30FC\u4E09\u89D2\u5F62\u5206\u5272\u3068\u30E6\u30FC\
      \u30AF\u30EA\u30C3\u30C9\u6700\u5C0F\u5168\u57DF\u6728"
  - icon: ':warning:'
    path: fast/geometry/EuclideanColorSeparation.hpp
    title: "\u8272\u304C\u7570\u306A\u308B\u70B9\u306E\u6700\u8FD1\u5BFE\u3068\u3001\
      \u6307\u5B9A\u96C6\u5408\u3092\u307E\u305F\u3050\u6700\u8FD1\u5BFE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/EuclideanColorSeparation.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/EuclideanColorSeparation.hpp.html\n\
    #line 2 \"fast/geometry/Delaunay2.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/Delaunay2.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// Exact Euclidean proximity graph\
    \ of integer planar points in [-10^9,10^9]^2.\nclass Delaunay2 {\npublic:\n  \
    \  struct Point { int x, y; };\n    struct Edge { int u, v; std::int64_t squared;\
    \ };\n    struct Result {\n        std::vector<int> representative, nearest;\n\
    \        // One triangulation of distinct sites, then the canonical MST of all\
    \ IDs.\n        std::vector<Edge> edges, mst;\n    };\n\nprivate:\n    using I\
    \ = std::int64_t;\n    using Wide = __int128_t;\n    struct Vector { I x,y; };\n\
    \    static Vector diff(Point a, Point b) { return {I(a.x)-b.x,I(a.y)-b.y}; }\n\
    \    static I norm(Vector a) { return a.x*a.x + a.y*a.y; }\n    static I cross(Vector\
    \ a, Vector b) { return a.x*b.y - a.y*b.x; }\n    static bool before(const Edge&\
    \ a, const Edge& b) {\n        return std::tie(a.squared,a.u,a.v) < std::tie(b.squared,b.u,b.v);\n\
    \    }\n    struct Arc { int to, prev, next; };\n    std::vector<Point> point;\n\
    \    std::vector<int> head, released, hull;\n    std::vector<Arc> ring;\n\n  \
    \  I turn(int a, int b, int c) const {\n        return cross(diff(point[b],point[a]),diff(point[c],point[a]));\n\
    \    }\n    // a,b,c are CCW. Each cross product is twice the area of a triangle\n\
    \    // inside a square of side 2e9, hence <= 4e18 in absolute value.\n    bool\
    \ inside(int a, int b, int c, int d) const {\n        Vector u = diff(point[a],point[d]),\
    \ v = diff(point[b],point[d]);\n        Vector w = diff(point[c],point[d]);\n\
    \        return Wide(norm(u))*cross(v,w) + Wide(norm(v))*cross(w,u)\n        \
    \     + Wide(norm(w))*cross(u,v) > 0;\n    }\n\n    // Arc e and e^1 are twins;\
    \ prev/next traverse the origin's CCW ring.\n    void insert(int e, int u, int\
    \ v, int after) {\n        if (after < 0) {\n            head[u] = e;\n      \
    \      ring[e] = {v,e,e};\n        } else {\n            int q = ring[after].next;\n\
    \            ring[e] = {v,after,q};\n            ring[after].next = ring[q].prev\
    \ = e;\n        }\n    }\n    int link(int a, int b, int prev_a, int prev_b) {\n\
    \        int e;\n        if (released.empty()) {\n            e = int(ring.size());\n\
    \            ring.resize(e+2);\n        } else {\n            e = released.back();\n\
    \            released.pop_back();\n        }\n        insert(e,a,b,prev_a);\n\
    \        insert(e^1,b,a,prev_b);\n        return e;\n    }\n    void unlink(int\
    \ e) {\n        for (int t : {e,e^1}) {\n            int u = ring[t^1].to;\n \
    \           int l = ring[t].prev, r = ring[t].next;\n            head[u] = r ==\
    \ t ? -1 : r;\n            ring[l].next = r;\n            ring[r].prev = l;\n\
    \        }\n        ring[e].to = ring[e^1].to = -1;\n        released.push_back(e\
    \ & ~1);\n    }\n\n    // Before inserting the common lower tangent, all neighbors\
    \ are in\n    // the upper closed half-plane. Find the most CCW ray of that fan.\n\
    \    int last(int v) const {\n        int first = head[v], best = first;\n   \
    \     if (first >= 0) for (int e = ring[first].next; e != first; e = ring[e].next)\n\
    \            if (turn(v,ring[best].to,ring[e].to) > 0) best = e;\n        return\
    \ best;\n    }\n    void triangulate(int lo, int hi) {\n        if (hi-lo <= 1)\
    \ return;\n        int mid = lo+(hi-lo)/2;\n        triangulate(lo,mid);\n   \
    \     triangulate(mid,hi);\n        // Keep collinear sites. The lower chain has\
    \ just one crossing edge.\n        hull.clear();\n        for (int i = lo; i <\
    \ hi; ++i) {\n            while (hull.size() >= 2 && turn(hull[hull.size()-2],hull.back(),i)\
    \ < 0)\n                hull.pop_back();\n            hull.push_back(i);\n   \
    \     }\n        auto it = std::lower_bound(hull.begin(),hull.end(),mid);\n  \
    \      int a = *(it-1), b = *it;\n        int e = link(a,b,last(a),last(b));\n\
    \        for (;;) {\n            int l = ring[e].next, r = ring[e^1].prev;\n \
    \           while (turn(a,b,ring[l].to) > 0 &&\n                   inside(a,b,ring[l].to,ring[ring[l].next].to))\
    \ {\n                int next = ring[l].next;\n                unlink(l);\n  \
    \              l = next;\n            }\n            while (turn(a,b,ring[r].to)\
    \ > 0 &&\n                   inside(a,b,ring[r].to,ring[ring[r].prev].to)) {\n\
    \                int prev = ring[r].prev;\n                unlink(r);\n      \
    \          r = prev;\n            }\n            int c = ring[l].to, d = ring[r].to;\n\
    \            bool left = turn(a,b,c) > 0, right = turn(a,b,d) > 0;\n         \
    \   if (!left && !right) break;\n            if (right && (!left || inside(a,b,c,d)))\
    \ {\n                // Triangle a,b,d; new upper edge a -> d.\n             \
    \   b = d;\n                e = link(a,b,e,ring[r^1].prev);\n            } else\
    \ {\n                // Triangle a,b,c; choose the left one on cocircular ties.\n\
    \                a = c;\n                e = link(a,b,l^1,ring[e^1].prev);\n \
    \           }\n        }\n    }\n    static std::vector<Edge> spanning(const std::vector<Edge>&\
    \ sorted, int n) {\n        std::vector<int> parent(n,-1);\n        auto find\
    \ = [&](int u) {\n            while (parent[u] >= 0) {\n                if (parent[parent[u]]\
    \ >= 0) parent[u] = parent[parent[u]];\n                u = parent[u];\n     \
    \       }\n            return u;\n        };\n        std::vector<Edge> mst;\n\
    \        for (auto e : sorted) {\n            int a = find(e.u), b = find(e.v);\n\
    \            if (a == b) continue;\n            if (parent[a] > parent[b]) std::swap(a,b);\n\
    \            parent[a] += parent[b];\n            parent[b] = a;\n           \
    \ mst.push_back(e);\n        }\n        return mst;\n    }\n    Result run(const\
    \ std::vector<Point>& p) {\n        if (p.size() > INT_MAX/8) throw std::length_error(\"\
    planar point count\");\n        int n = int(p.size());\n        for (auto [x,y]\
    \ : p)\n            if (x < -1000000000 || x > 1000000000 || y < -1000000000 ||\
    \ y > 1000000000)\n                throw std::out_of_range(\"planar coordinate\"\
    );\n        std::vector<int> order(n), key;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int a,int b) {\n            return\
    \ std::tie(p[a].x,p[a].y,a) < std::tie(p[b].x,p[b].y,b);\n        });\n      \
    \  Result out;\n        out.representative.resize(n);\n        out.nearest.assign(n,-1);\n\
    \        std::vector<Edge> candidate;\n        for (int i : order) {\n       \
    \     if (point.empty() || point.back().x != p[i].x || point.back().y != p[i].y)\
    \ {\n                point.push_back(p[i]);\n                key.push_back(i);\n\
    \            } else {\n                int first = key.back();\n             \
    \   if (out.nearest[first] < 0) out.nearest[first] = i;\n                out.nearest[i]\
    \ = first;\n                candidate.push_back({first,i,0});\n            }\n\
    \            out.representative[i] = key.back();\n        }\n        head.assign(key.size(),-1);\n\
    \        triangulate(0,int(key.size()));\n        auto update = [&](int i, int\
    \ j, I distance) {\n            int old = out.nearest[i];\n            if (old\
    \ < 0 || std::pair{distance,j} < std::pair{norm(diff(p[i],p[old])),old})\n   \
    \             out.nearest[i] = j;\n        };\n        for (int i = 0; i < int(ring.size());\
    \ i += 2) if (ring[i].to >= 0) {\n            int u = key[ring[i].to], v = key[ring[i+1].to];\n\
    \            if (u > v) std::swap(u,v);\n            I d = norm(diff(p[u],p[v]));\n\
    \            candidate.push_back({u,v,d});\n            update(u,v,d);\n     \
    \       update(v,u,d);\n        }\n        std::sort(candidate.begin(),candidate.end(),before);\n\
    \        out.mst = spanning(candidate,n);\n        for (auto e : candidate) if\
    \ (e.squared) out.edges.push_back(e);\n        return out;\n    }\n\n    Delaunay2()\
    \ = default;\npublic:\n    static Result build(const std::vector<Point>& points)\
    \ {\n        return Delaunay2().run(points);\n    }\n};\n} // namespace eez::fast\n\
    #line 5 \"fast/geometry/EuclideanColorSeparation.hpp\"\n#include <bit>\n#line\
    \ 8 \"fast/geometry/EuclideanColorSeparation.hpp\"\n#include <iterator>\n#include\
    \ <limits>\n#include <optional>\n#include <set>\n#include <span>\n#line 17 \"\
    fast/geometry/EuclideanColorSeparation.hpp\"\n\nnamespace eez::fast {\n\nclass\
    \ EuclideanColorSeparation {\npublic:\n    using Point=Delaunay2::Point;\n   \
    \ using Color=std::int64_t;\n    struct Pair {\n        std::int64_t squared;\n\
    \        int first,second;\n        auto operator<=>(const Pair&) const=default;\n\
    \    };\n\nprivate:\n    static constexpr Pair none{std::numeric_limits<std::int64_t>::max(),-1,-1};\n\
    \    struct Site {\n        int rep;\n        int duplicate=-1,edge=-1;\n    };\n\
    \    struct Link {\n        int edge,next;\n    };\n    struct Edge {\n      \
    \  int a,b;\n        Pair pair;\n    };\n    struct Multi {\n        std::set<std::pair<Color,int>>\
    \ by_color;\n        // Smallest input index of each color at this coincident\
    \ site.\n        std::set<int> reps;\n\n        void insert(int id,Color color)\
    \ {\n            const auto i=by_color.lower_bound({color,-1});\n            if(i==by_color.end()||i->first!=color)reps.insert(id);\n\
    \            else if(id<i->second){reps.erase(i->second);reps.insert(id);}\n \
    \           by_color.insert({color,id});\n        }\n        void erase(int id,Color\
    \ color) {\n            const auto i=by_color.find({color,id});\n            if(reps.erase(id)){\n\
    \                const auto j=std::next(i);\n                if(j!=by_color.end()&&j->first==color)reps.insert(j->second);\n\
    \            }\n            by_color.erase(i);\n        }\n    };\n    std::vector<Color>\
    \ colors_;\n    std::vector<Site> sites_;\n    std::vector<int> location_,start_,members_;\n\
    \    std::vector<Multi> multi_;\n    std::vector<Edge> edges_;\n    std::vector<Link>\
    \ link_;\n    std::vector<Pair> segment_;\n    std::size_t base_=1;\n    // Scratch\
    \ for cut queries. Fully cleared after each query.\n    std::vector<bool> marked_;\n\
    \    std::vector<int> hits_,lowest_,touched_;\n\n    static Pair answer(std::int64_t\
    \ d,int a,int b) {\n        if(b<a)std::swap(a,b);\n        return {d,a,b};\n\
    \    }\n    static std::optional<Pair> present(Pair p) {\n        return p==none?std::nullopt:std::optional{p};\n\
    \    }\n    bool pure(int v) const {\n        const int d=sites_[v].duplicate;\n\
    \        return d<0||multi_[d].reps.size()==1;\n    }\n    Pair zero(int v) const\
    \ {\n        if(pure(v))return none;\n        const auto& a=multi_[sites_[v].duplicate].reps;\n\
    \        return {0,*a.begin(),*std::next(a.begin())};\n    }\n    Pair positive(Edge\
    \ e) const {\n        if(!pure(e.a)||!pure(e.b)||colors_[sites_[e.a].rep]==colors_[sites_[e.b].rep])\n\
    \            return none;\n        return e.pair;\n    }\n    void refresh(std::size_t\
    \ i,Pair x) {\n        i+=base_;\n        if(segment_[i]==x)return;\n        segment_[i]=x;\n\
    \        while(i/=2){\n            const auto v=std::min(segment_[2*i],segment_[2*i+1]);\n\
    \            if(segment_[i]==v)break;\n            segment_[i]=v;\n        }\n\
    \    }\n    void check_id(int i) const {\n        if(i<0||std::size_t(i)>=location_.size())throw\
    \ std::out_of_range(\"Euclidean separation point\");\n    }\n\npublic:\n    explicit\
    \ EuclideanColorSeparation(std::span<const Point> points,std::span<const Color>\
    \ colors={}) {\n        if(!colors.empty()&&colors.size()!=points.size())\n  \
    \          throw std::invalid_argument(\"Euclidean separation color count\");\n\
    \        if(points.size()>std::size_t(std::numeric_limits<int>::max())/8)\n  \
    \          throw std::length_error(\"Euclidean separation size\");\n        const\
    \ auto mst=Delaunay2::build(std::vector<Point>(points.begin(),points.end()));\n\
    \        const int n=static_cast<int>(points.size());\n        colors_.resize(n);\n\
    \        if(!colors.empty())std::copy(colors.begin(),colors.end(),colors_.begin());\n\
    \        location_.resize(n);\n        // Representatives are the smallest input\
    \ IDs of their coordinate groups.\n        for(int i=0;i<n;i++)if(mst.representative[i]==i){\n\
    \            location_[i]=static_cast<int>(sites_.size());\n            sites_.push_back({i});\n\
    \        }\n        start_.resize(sites_.size()+1);\n        for(int i=0;i<n;i++){\n\
    \            location_[i]=location_[mst.representative[i]];\n            ++start_[location_[i]+1];\n\
    \        }\n        for(std::size_t i=1;i<start_.size();++i)start_[i]+=start_[i-1];\n\
    \        auto pos=start_;\n        members_.resize(n);\n        for(int i=0;i<n;i++)members_[pos[location_[i]]++]=i;\n\
    \        for(std::size_t v=0;v<sites_.size();++v)if(start_[v+1]-start_[v]>1){\n\
    \            sites_[v].duplicate=static_cast<int>(multi_.size());\n          \
    \  auto& d=multi_.emplace_back();\n            for(int a=start_[v];a<start_[v+1];++a){\n\
    \                const int i=members_[a];\n                d.insert(i,colors_[i]);\n\
    \            }\n        }\n        for(auto e:mst.mst)if(e.squared){\n       \
    \     const int u=location_[e.u],v=location_[e.v], id=static_cast<int>(edges_.size());\n\
    \            edges_.push_back({u,v,{e.squared,e.u,e.v}});\n            for(int\
    \ g:{u,v}){\n                const int i=static_cast<int>(link_.size());\n   \
    \             link_.push_back({id,sites_[g].edge});\n                sites_[g].edge=i;\n\
    \            }\n        }\n        base_=std::bit_ceil(std::max<std::size_t>(1,sites_.size()+edges_.size()));\n\
    \        segment_.assign(2*base_,none);\n        for(std::size_t i=0;i<sites_.size();++i)segment_[base_+i]=zero(static_cast<int>(i));\n\
    \        for(std::size_t i=0;i<edges_.size();++i)segment_[base_+sites_.size()+i]=positive(edges_[i]);\n\
    \        for(std::size_t i=base_;--i;)segment_[i]=std::min(segment_[2*i],segment_[2*i+1]);\n\
    \        marked_.resize(n);\n        hits_.resize(sites_.size());\n        lowest_.resize(sites_.size());\n\
    \        touched_.reserve(sites_.size());\n    }\n\n    void recolor(int i,Color\
    \ color) {\n        check_id(i);\n        if(colors_[i]==color)return;\n     \
    \   const int g=location_[i],d=sites_[g].duplicate;\n        const bool before=pure(g);\n\
    \        if(d>=0){\n            multi_[d].erase(i,colors_[i]);\n            multi_[d].insert(i,color);\n\
    \        }\n        colors_[i]=color;\n        refresh(g,zero(g));\n        if(before||pure(g))for(int\
    \ j=sites_[g].edge;j>=0;j=link_[j].next){\n            const int k=link_[j].edge;\n\
    \            refresh(sites_.size()+k,positive(edges_[k]));\n        }\n    }\n\
    \n    std::optional<Pair> closest_different() const {\n        return present(segment_[1]);\n\
    \    }\n\n    std::optional<Pair> closest_cut(std::span<const int> subset) {\n\
    \        for(int i:subset)check_id(i);\n        for(int i:subset)if(!marked_[i]){\n\
    \            marked_[i]=true;\n            const int g=location_[i];\n       \
    \     if(hits_[g]++==0){touched_.push_back(g);lowest_[g]=i;}\n            else\
    \ lowest_[g]=std::min(lowest_[g],i);\n        }\n        Pair best=none;\n   \
    \     for(int g:touched_)if(hits_[g]!=start_[g+1]-start_[g]){\n            int\
    \ p=start_[g];\n            while(marked_[members_[p]])++p;\n            best=std::min(best,answer(0,lowest_[g],members_[p]));\n\
    \        }\n        if(best.squared!=0)for(int g:touched_)\n            for(int\
    \ j=sites_[g].edge;j>=0;j=link_[j].next){\n                const auto e=edges_[link_[j].edge];\n\
    \                const int other=e.a==g?e.b:e.a;\n                if(!hits_[other])best=std::min(best,e.pair);\n\
    \            }\n        for(int g:touched_)hits_[g]=0;\n        touched_.clear();\n\
    \        for(int i:subset)marked_[i]=false;\n        return present(best);\n \
    \   }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/euclidean_color_separation.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/euclidean_color_separation.cpp\"\n#include\
    \ <iostream>\n#line 9 \"tests/euclidean_color_separation.cpp\"\n#include <random>\n\
    #line 11 \"tests/euclidean_color_separation.cpp\"\nusing S=eez::fast::EuclideanColorSeparation;\n\
    using P=S::Point;\nusing C=S::Color;\nusing Pair=S::Pair;\n\ntemplate<class Eligible>\n\
    static std::optional<Pair> brute(const std::vector<P>& p,Eligible choose){\n \
    \   std::optional<Pair> best;\n    for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j)if(choose(i,j)){\n        const std::int64_t x=std::int64_t(p[i].x)-p[j].x,y=std::int64_t(p[i].y)-p[j].y;\n\
    \        Pair q{x*x+y*y,static_cast<int>(i),static_cast<int>(j)};\n        if(!best||q<*best)best=q;\n\
    \    }\n    return best;\n}\n\nint main(){\n    std::size_t cuts=0,recolors=0;\n\
    \    for(const auto& p:std::vector<std::vector<P>>{\n        {}, {{0,0}}, {{0,0},{0,0},{0,0},{0,0},{0,0}},\n\
    \        {{-1,-1},{-1,1},{1,-1},{1,1},{0,0},{1,1},{-1,-1}},\n        {{1,0},{1,-1},{1,2},{1,1},{1,-2},{1,2},{1,0}},\n\
    \        {{0,-5},{3,-4},{4,-3},{5,0},{4,3},{3,4},{0,5},{-3,4},{-4,3},{-5,0},{-4,-3},{-3,-4}},\n\
    \        {{-1000000000,-1000000000},{1000000000,1000000000},\n         {-1000000000,1000000000},{1000000000,-1000000000}}\n\
    \    }){\n        std::vector<C> colors(p.size());\n        S index(p);\n    \
    \    for(unsigned mask=0;mask<(1u<<p.size());++mask){\n            std::vector<int>\
    \ s;\n            for(std::size_t j=0;j<p.size();j++){\n                const\
    \ bool in=mask>>j&1;\n                if(in){s.push_back(static_cast<int>(j));if(j%2)s.push_back(static_cast<int>(j));}\n\
    \                colors[j]=in?std::numeric_limits<C>::max():std::numeric_limits<C>::min();\n\
    \                index.recolor(static_cast<int>(j),colors[j]);\n            }\n\
    \            const auto target=brute(p,[&](auto a,auto b){return bool(mask>>a&1)!=bool(mask>>b&1);});\n\
    \            assert(index.closest_cut(s)==target&&index.closest_different()==target);\n\
    \            ++cuts;++recolors;\n        }\n    }\n    std::mt19937_64 rng(94253103);\n\
    \    for(int k=0;k<2400;k++){\n        const int n=int(rng()%62);\n        std::vector<P>\
    \ p(n);\n        std::vector<C> c(n);\n        for(int j=0;j<n;j++){\n       \
    \     const int r=k%7==0?1:k%7==1?2:k%7==2?5:71;\n            p[j]={int(rng()%r)-r/2,int(rng()%r)-r/2};\n\
    \            if(k%7==4)p[j].y=2*p[j].x;\n            if(k%7==5)p[j]={rng()%2?1000000000:-1000000000,int(rng()%51)-25};\n\
    \            c[j]=k%2?std::int64_t(rng()%9)-4:0;\n        }\n        S idx(p,c);\n\
    \        const auto live=[&](auto a,auto b){return c[a]!=c[b];};\n        assert(idx.closest_different()==brute(p,live));\n\
    \        ++recolors;\n        for(int m=0;m<40&&n;m++){\n            const int\
    \ id=int(rng()%n);\n            c[id]=m%8==0?std::numeric_limits<C>::min():C(rng()%13)-6;\n\
    \            idx.recolor(id,c[id]);\n            assert(idx.closest_different()==brute(p,live));\n\
    \            ++recolors;\n            std::vector<int> s;\n            std::vector<bool>\
    \ member(n);\n            const auto q=rng()%(2*n+1);\n            for(std::size_t\
    \ j=0;j<q;j++){\n                const int a=int(rng()%n);\n                s.push_back(a);\n\
    \                member[a]=true;\n            }\n            const auto choose=[&](auto\
    \ a,auto b){return member[a]!=member[b];};\n            assert(idx.closest_cut(s)==brute(p,choose));\n\
    \            ++cuts;\n        }\n    }\n    {\n        std::vector<P> p(110000,P{1,-2});\n\
    \        p.push_back({1,-3});\n        S idx(p);\n        assert(!idx.closest_different());\n\
    \        idx.recolor(109999,42);\n        assert((idx.closest_different()==Pair{0,0,109999}));\n\
    \        idx.recolor(0,42);\n        assert((idx.closest_different()==Pair{0,0,1}));\n\
    \        std::vector<int> subset{109999,110000,109999};\n        assert((idx.closest_cut(subset)==Pair{0,0,109999}));\n\
    \        subset.resize(p.size()-1);\n        for(std::size_t i=0;i<subset.size();i++)subset[i]=static_cast<int>(i);\n\
    \        assert((idx.closest_cut(subset)==Pair{1,0,110000}));\n        bool bad=false;\n\
    \        try{idx.closest_cut(std::vector<int>{0,-1});}catch(const std::out_of_range&){bad=true;}\n\
    \        assert(bad);\n        assert((idx.closest_cut(subset)==Pair{1,0,110000}));\n\
    \    }\n    std::cout<<recolors<<\" exact recoloring states and \"<<cuts<<\" arbitrary\
    \ cuts with lexicographic witnesses\\n\";\n}\n"
  code: "#include \"../fast/geometry/EuclideanColorSeparation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\
    using S=eez::fast::EuclideanColorSeparation;\nusing P=S::Point;\nusing C=S::Color;\n\
    using Pair=S::Pair;\n\ntemplate<class Eligible>\nstatic std::optional<Pair> brute(const\
    \ std::vector<P>& p,Eligible choose){\n    std::optional<Pair> best;\n    for(std::size_t\
    \ i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j)if(choose(i,j)){\n \
    \       const std::int64_t x=std::int64_t(p[i].x)-p[j].x,y=std::int64_t(p[i].y)-p[j].y;\n\
    \        Pair q{x*x+y*y,static_cast<int>(i),static_cast<int>(j)};\n        if(!best||q<*best)best=q;\n\
    \    }\n    return best;\n}\n\nint main(){\n    std::size_t cuts=0,recolors=0;\n\
    \    for(const auto& p:std::vector<std::vector<P>>{\n        {}, {{0,0}}, {{0,0},{0,0},{0,0},{0,0},{0,0}},\n\
    \        {{-1,-1},{-1,1},{1,-1},{1,1},{0,0},{1,1},{-1,-1}},\n        {{1,0},{1,-1},{1,2},{1,1},{1,-2},{1,2},{1,0}},\n\
    \        {{0,-5},{3,-4},{4,-3},{5,0},{4,3},{3,4},{0,5},{-3,4},{-4,3},{-5,0},{-4,-3},{-3,-4}},\n\
    \        {{-1000000000,-1000000000},{1000000000,1000000000},\n         {-1000000000,1000000000},{1000000000,-1000000000}}\n\
    \    }){\n        std::vector<C> colors(p.size());\n        S index(p);\n    \
    \    for(unsigned mask=0;mask<(1u<<p.size());++mask){\n            std::vector<int>\
    \ s;\n            for(std::size_t j=0;j<p.size();j++){\n                const\
    \ bool in=mask>>j&1;\n                if(in){s.push_back(static_cast<int>(j));if(j%2)s.push_back(static_cast<int>(j));}\n\
    \                colors[j]=in?std::numeric_limits<C>::max():std::numeric_limits<C>::min();\n\
    \                index.recolor(static_cast<int>(j),colors[j]);\n            }\n\
    \            const auto target=brute(p,[&](auto a,auto b){return bool(mask>>a&1)!=bool(mask>>b&1);});\n\
    \            assert(index.closest_cut(s)==target&&index.closest_different()==target);\n\
    \            ++cuts;++recolors;\n        }\n    }\n    std::mt19937_64 rng(94253103);\n\
    \    for(int k=0;k<2400;k++){\n        const int n=int(rng()%62);\n        std::vector<P>\
    \ p(n);\n        std::vector<C> c(n);\n        for(int j=0;j<n;j++){\n       \
    \     const int r=k%7==0?1:k%7==1?2:k%7==2?5:71;\n            p[j]={int(rng()%r)-r/2,int(rng()%r)-r/2};\n\
    \            if(k%7==4)p[j].y=2*p[j].x;\n            if(k%7==5)p[j]={rng()%2?1000000000:-1000000000,int(rng()%51)-25};\n\
    \            c[j]=k%2?std::int64_t(rng()%9)-4:0;\n        }\n        S idx(p,c);\n\
    \        const auto live=[&](auto a,auto b){return c[a]!=c[b];};\n        assert(idx.closest_different()==brute(p,live));\n\
    \        ++recolors;\n        for(int m=0;m<40&&n;m++){\n            const int\
    \ id=int(rng()%n);\n            c[id]=m%8==0?std::numeric_limits<C>::min():C(rng()%13)-6;\n\
    \            idx.recolor(id,c[id]);\n            assert(idx.closest_different()==brute(p,live));\n\
    \            ++recolors;\n            std::vector<int> s;\n            std::vector<bool>\
    \ member(n);\n            const auto q=rng()%(2*n+1);\n            for(std::size_t\
    \ j=0;j<q;j++){\n                const int a=int(rng()%n);\n                s.push_back(a);\n\
    \                member[a]=true;\n            }\n            const auto choose=[&](auto\
    \ a,auto b){return member[a]!=member[b];};\n            assert(idx.closest_cut(s)==brute(p,choose));\n\
    \            ++cuts;\n        }\n    }\n    {\n        std::vector<P> p(110000,P{1,-2});\n\
    \        p.push_back({1,-3});\n        S idx(p);\n        assert(!idx.closest_different());\n\
    \        idx.recolor(109999,42);\n        assert((idx.closest_different()==Pair{0,0,109999}));\n\
    \        idx.recolor(0,42);\n        assert((idx.closest_different()==Pair{0,0,1}));\n\
    \        std::vector<int> subset{109999,110000,109999};\n        assert((idx.closest_cut(subset)==Pair{0,0,109999}));\n\
    \        subset.resize(p.size()-1);\n        for(std::size_t i=0;i<subset.size();i++)subset[i]=static_cast<int>(i);\n\
    \        assert((idx.closest_cut(subset)==Pair{1,0,110000}));\n        bool bad=false;\n\
    \        try{idx.closest_cut(std::vector<int>{0,-1});}catch(const std::out_of_range&){bad=true;}\n\
    \        assert(bad);\n        assert((idx.closest_cut(subset)==Pair{1,0,110000}));\n\
    \    }\n    std::cout<<recolors<<\" exact recoloring states and \"<<cuts<<\" arbitrary\
    \ cuts with lexicographic witnesses\\n\";\n}\n"
  dependsOn:
  - fast/geometry/EuclideanColorSeparation.hpp
  - fast/geometry/Delaunay2.hpp
  isVerificationFile: false
  path: tests/euclidean_color_separation.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/euclidean_color_separation.cpp
layout: document
redirect_from:
- /library/tests/euclidean_color_separation.cpp
- /library/tests/euclidean_color_separation.cpp.html
title: tests/euclidean_color_separation.cpp
---
