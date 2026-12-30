---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingJumpTollProfile.hpp
    title: "\u4EA4\u4E92\u306B\u524D\u9032\u30FB\u5F8C\u9000\u3059\u308B\u30AA\u30D5\
      \u30BB\u30C3\u30C8\u9077\u79FB\u306E\u521D\u671F\u79FB\u52D5\u5E45\u5225\u7D2F\
      \u7A4D\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/EqualThirdsTreeCuts.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u9802\u70B9\u91CD\u307F\u306E\u6728\u3092\u7B49\
      \u91CD\u307F\u4E09\u6210\u5206\u3078\u5207\u65AD\u3059\u308B\u4E8C\u8FBA"
  - icon: ':warning:'
    path: daily/algorithm/EvenDegreeTreeErasure.hpp
    title: "\u73FE\u5728\u6B21\u6570\u304C\u5076\u6570\u306E\u9802\u70B9\u3060\u3051\
      \u3092\u6D88\u3059\u5168\u524A\u9664\u9806"
  - icon: ':warning:'
    path: daily/algorithm/MeetingHubFlightWindow.hpp
    title: "\u5168\u9802\u70B9\u304B\u3089\u540C\u4E00\u9802\u70B9\u3078\u306E\u5F80\
      \u5FA9\u6642\u523B\u4ED8\u304D\u8FBA\u306E\u5171\u901A\u6EDE\u5728\u671F\u9593\
      \u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/PrescribedHeightDiameterTree.hpp
    title: "\u6307\u5B9A\u306E\u9AD8\u3055\u3068\u76F4\u5F84\u3092\u6301\u3064\u6728\
      \u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/ProperIntervalCrossingTree.hpp
    title: "\u533A\u9593\u306E\u975E\u5305\u542B\u4EA4\u5DEE\u3092\u8FBA\u3068\u3059\
      \u308B\u30B0\u30E9\u30D5\u306E\u6728\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/RootPathOneOmissionGcd.hpp
    title: "\u6839\u30D1\u30B9\u304B\u3089\u9AD8\u3005\u4E00\u9802\u70B9\u3092\u9664\
      \u304F GCD \u306E\u6700\u5927\u5024"
  - icon: ':warning:'
    path: daily/algorithm/SubtreeMostFrequentLabelSums.hpp
    title: "\u5404\u90E8\u5206\u6728\u306E\u6700\u591A\u51FA\u73FE\u30E9\u30D9\u30EB\
      \u306E\u5408\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/TotalTreePathLabelRange.hpp
    title: "\u6728\u4E0A\u306E\u5168\u7D4C\u8DEF\u306E\u6700\u5927\u5024\u3068\u6700\
      \u5C0F\u5024\u306E\u5DEE\u306E\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/UniqueMstUnitFareRaises.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u6728\u306E\u7DCF\u91CD\u307F\u3092\u5909\u3048\
      \u306A\u3044\u4E00\u610F\u5316\u306E\u305F\u3081\u306E\u6700\u5C11\u8FBA\u91CD\
      \u307F\u5897\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AlternatingJumpTollProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingJumpTollProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingJumpTollProfile.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct AlternatingJumpTollProfile\
    \ {\n    static std::vector<std::optional<std::uint64_t>> totals(const std::vector<std::uint32_t>&\
    \ tail) {\n        using namespace transport_detail;\n        int m=size(tail.size());check(m<=(std::numeric_limits<int>::max()-2)/2);\n\
    \        for(auto x:tail)check(x>0);\n        int n=m+1;std::vector<int> mark(2*n),end(2*n),path;\n\
    \        std::vector<U> sum(2*n);std::vector<std::optional<U>> out(m);\n     \
    \   for(int i=1;i<n;++i) {\n            path.clear();int s=2*i+1,term=0;U cost=0;\n\
    \            for(;;) {\n                if(mark[s]){if(mark[s]==1)term=-1;else{term=end[s];cost=sum[s];}break;}\n\
    \                mark[s]=1;path.push_back(s);int v=s/2;bool left=s%2;\n      \
    \          std::int64_t w=tail[v-1],next=left?v-w:v+w;\n                if(next<0||next>=n)break;\n\
    \                if(next==0){term=left?-1:1;break;}\n                s=int(2*next)+!left;\n\
    \            }\n            for(auto j=path.rbegin();j!=path.rend();++j){int u=*j;cost=add(cost,tail[u/2-1]);sum[u]=cost;end[u]=term;mark[u]=2;}\n\
    \            if(term!=-1)out[i-1]=add(cost,U(i)*(term?2:1));\n        }\n    \
    \    return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PrescribedHeightDiameterTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedHeightDiameterTree.hpp.html\n\
    #line 5 \"daily/algorithm/PrescribedHeightDiameterTree.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PrescribedHeightDiameterTree {\n    static std::optional<std::vector<int>>\
    \ build(int n,int d,int h) {\n        transport_detail::check(n>0&&h>=0&&d>=0);\n\
    \        if(n==1){if(d==0&&h==0)return std::vector<int>{-1};return std::nullopt;}\n\
    \        if(!h||h>d||d>=n||d-h>h||(d==1&&n>2))return std::nullopt;\n        std::vector<int>\
    \ p(n,d>h?0:1);p[0]=-1;\n        for(int i=1;i<=h;++i)p[i]=i-1;\n        for(int\
    \ i=h+1;i<=d;++i)p[i]=(i==h+1?0:i-1);\n        return p;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EqualThirdsTreeCuts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualThirdsTreeCuts.hpp.html\n\
    #line 5 \"daily/algorithm/EqualThirdsTreeCuts.hpp\"\n#include <utility>\n#include\
    \ <numeric>\n\nnamespace eez::daily {\nstruct EqualThirdsTreeCuts {\n    static\
    \ std::optional<std::pair<int,int>> choose(const std::vector<int>& p,const std::vector<std::int32_t>&\
    \ w){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==w.size());\n\
    \        std::int64_t all=std::accumulate(w.begin(),w.end(),std::int64_t(0));\n\
    \        if(all%3)return std::nullopt;\n        std::vector<std::int64_t>a(w.begin(),w.end());int\
    \ first=-1;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)break;\n            if(a[v]==all/3){if(first>=0)return std::pair{first,v};first=v;}else\
    \ a[p[v]]+=a[v];\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/RootPathOneOmissionGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootPathOneOmissionGcd.hpp.html\n\
    #line 5 \"daily/algorithm/RootPathOneOmissionGcd.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RootPathOneOmissionGcd {\n    using U=std::uint32_t;\n    static std::vector<U>\
    \ maximum(const std::vector<int>&p,const std::vector<U>&a){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(a.size()==p.size());for(U x:a)transport_detail::check(x>0);\n\
    \        U root=a[t.root];std::vector<U>d,ans(t.n);\n        for(U k=1;k<=root/k;++k)if(root%k==0){d.push_back(k);if(k!=root/k)d.push_back(root/k);}\n\
    \        for(int v:t.order)if(v!=t.root)ans[v]=std::gcd(ans[p[v]],a[v]);\n   \
    \     std::vector<unsigned char> bad(t.n);\n        for(U k:d)for(int v:t.order){int\
    \ x=(v==t.root?0:bad[p[v]])+(a[v]%k!=0);bad[v]=static_cast<unsigned char>(std::min(x,2));if(x<=1)ans[v]=std::max(ans[v],k);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MeetingHubFlightWindow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MeetingHubFlightWindow.hpp.html\n\
    #line 6 \"daily/algorithm/MeetingHubFlightWindow.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MeetingHubFlightWindow {\n    struct Flight{int day,city;bool inbound;std::uint32_t\
    \ fare;};\n    static std::optional<std::uint64_t> minimum(int cities,int days,std::vector<Flight>\
    \ f){\n        using U=std::uint64_t;transport_detail::check(cities>0&&days>=0);\n\
    \        for(auto x:f)transport_detail::check(x.city>=0&&x.city<cities);\n   \
    \     std::sort(f.begin(),f.end(),[](auto a,auto b){return a.day<b.day;});\n \
    \       auto scan=[&](bool in){\n            std::vector<std::pair<int,U>> s;std::vector<std::optional<U>>\
    \ best(cities);int got=0;U sum=0;\n            for(auto x:f)if(x.inbound==in){auto&\
    \ v=best[x.city];\n                if(!v){v=x.fare;sum+=*v;++got;}else if(x.fare<*v){sum-=*v-x.fare;v=x.fare;}\n\
    \                if(got==cities){if(!s.empty()&&s.back().first==x.day)s.back().second=sum;else\
    \ s.emplace_back(x.day,sum);}\n            }\n            return s;\n        };\n\
    \        auto inbound=scan(true);std::reverse(f.begin(),f.end());auto out=scan(false);std::reverse(out.begin(),out.end());\n\
    \        std::optional<U>ans;\n        for(auto[d,b]:inbound){std::int64_t e=std::int64_t(d)+days+1;\n\
    \            auto it=std::lower_bound(out.begin(),out.end(),e,[](auto p,auto date){return\
    \ p.first<date;});\n            if(it!=out.end()){U total=b+it->second;if(!ans||total<*ans)ans=total;}\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/TotalTreePathLabelRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalTreePathLabelRange.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/TotalTreePathLabelRange.hpp\"\
    \n\nnamespace eez::daily {\nstruct TotalTreePathLabelRange {\n    static std::uint64_t\
    \ sum(const std::vector<int>&p,const std::vector<std::int32_t>&a){\n        using\
    \ U=std::uint64_t;transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());\n\
    \        std::vector<int>ord(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n        auto pairs=[&](bool down){UnionFind uf(t.n);std::vector<bool>live(t.n);std::vector<U>\
    \ out(t.n);U s=0;\n            for(int z=0;z<t.n;++z){int i=down?t.n-1-z:z,v=ord[i];live[v]=true;\n\
    \                auto join=[&](int w){if(w>=0&&live[w]){s+=U(uf.size(v))*uf.size(w);uf.merge(v,w);}};\n\
    \                join(p[v]);for(int w:t.child[v])join(w);out[i]=s;\n         \
    \   }\n            return out;\n        };\n        auto lo=pairs(false),hi=pairs(true);U\
    \ all=U(t.n)*(t.n-1)/2,ans=0;\n        for(int i=1;i<t.n;++i){U width=std::int64_t(a[ord[i]])-a[ord[i-1]],cnt=all-lo[i-1]-hi[i];\n\
    \            if(cnt&&width>(std::numeric_limits<U>::max()-ans)/cnt)throw std::overflow_error(\"\
    tree path ranges\");\n            ans+=width*cnt;\n        }\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EvenDegreeTreeErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenDegreeTreeErasure.hpp.html\n\
    #line 5 \"daily/algorithm/EvenDegreeTreeErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct EvenDegreeTreeErasure {\n    static std::optional<std::vector<int>>\
    \ order(const std::vector<int>&p){\n        transport_detail::Tree t(p);if(t.n%2==0)return\
    \ std::nullopt;\n        std::vector<bool>gone(t.n);std::vector<int>out,stack;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;\n  \
    \          int deg=(p[v]>=0);for(int w:t.child[v])deg+=!gone[w];\n           \
    \ if(deg%2==0){stack.push_back(v);while(!stack.empty()){int u=stack.back();stack.pop_back();gone[u]=true;out.push_back(u);\n\
    \                for(int w:t.child[u])if(!gone[w])stack.push_back(w);}}\n    \
    \    }\n        return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/UniqueMstUnitFareRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueMstUnitFareRaises.hpp.html\n\
    #line 6 \"daily/algorithm/UniqueMstUnitFareRaises.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UniqueMstUnitFareRaises {\n    struct Edge{int u,v;std::int64_t weight;};\n\
    \    struct Plan{std::vector<int>raise,tree;};\n    static Plan plan(int n,const\
    \ std::vector<Edge>&e){\n        transport_detail::check(n>0);int m=transport_detail::size(e.size());\n\
    \        for(auto x:e)transport_detail::check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n);\n\
    \        std::vector<int>ord(m);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return e[a].weight<e[b].weight;});\n        UnionFind uf(n);Plan z;\n\
    \        for(int i=0;i<m;){int j=i;std::vector<int>candidate;\n            while(j<m&&e[ord[i]].weight==e[ord[j]].weight){int\
    \ k=ord[j++];if(!uf.same(e[k].u,e[k].v))candidate.push_back(k);}\n           \
    \ for(int k:candidate){if(uf.merge(e[k].u,e[k].v))z.tree.push_back(k);else z.raise.push_back(k);}\n\
    \            i=j;\n        }\n        transport_detail::check(uf.component_count()==1);return\
    \ z;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeMostFrequentLabelSums.hpp.html\n\
    #line 4 \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\n#include <map>\n\
    #line 6 \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SubtreeMostFrequentLabelSums {\n    static std::vector<std::int64_t>\
    \ sums(const std::vector<int>&p,const std::vector<std::int32_t>&a){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(a.size()==p.size());\n        struct Bag{std::map<std::int32_t,int>h;int\
    \ mass=0,peak=0;std::int64_t sum=0;\n            void add(std::int32_t k,int v){int\
    \ f=(h[k]+=v);mass+=v;if(f>peak){peak=f;sum=k;}else if(f==peak)sum+=k;}};\n  \
    \      std::vector<Bag>b(t.n);std::vector<std::int64_t>out(t.n);\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;b[v].add(a[v],1);\n \
    \           for(int w:t.child[v]){if(b[v].mass<b[w].mass)std::swap(b[v],b[w]);for(auto[k,c]:b[w].h)b[v].add(k,c);b[w]=Bag{};}\n\
    \            out[v]=b[v].sum;\n        }\n        return out;\n    }\n};\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperIntervalCrossingTree.hpp.html\n\
    #line 5 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\n#include <set>\n#line\
    \ 7 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ProperIntervalCrossingTree {\n    using Interval=std::pair<std::int64_t,std::int64_t>;\n\
    \    static bool is_tree(std::vector<Interval> a){\n        int n=transport_detail::size(a.size());transport_detail::check(n>0);std::set<std::int64_t>ends;\n\
    \        for(auto[l,r]:a)transport_detail::check(l<r&&ends.insert(l).second&&ends.insert(r).second);\n\
    \        std::sort(a.begin(),a.end());std::set<std::pair<std::int64_t,int>>open;UnionFind\
    \ uf(n);\n        for(int i=0;i<n;++i){auto[l,r]=a[i];while(!open.empty()&&open.begin()->first<l)open.erase(open.begin());\n\
    \            for(auto it=open.begin();it!=open.end()&&it->first<r;++it)if(!uf.merge(i,it->second))return\
    \ false;\n            open.emplace(r,i);\n        }\n        return uf.component_count()==1;\n\
    \    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_44.cpp\"\
    \n#include <cassert>\n#include <bit>\n#include <iostream>\n#include <random>\n\
    using namespace std;using namespace eez::daily;mt19937 rng(92871);int R(int n){return\
    \ int(rng()%n);}int checks=0;void ck(bool v){++checks;assert(v);}\nvoid jumps(){for(int\
    \ it=0;it<5000;++it){int n=2+R(20);vector<uint32_t>a(n-1);for(auto&x:a)x=1+R(2*n);auto\
    \ b=AlternatingJumpTollProfile::totals(a);for(int j=1;j<n;++j){int pos=0,left=0;uint64_t\
    \ cost=0;set<pair<int,int>>seen;while(0<=pos&&pos<n&&seen.emplace(pos,left).second){int\
    \ step=pos?int(a[pos-1]):j;cost+=step;pos+=left?-step:step;left^=1;}ck(pos<0||pos>=n?b[j-1]==cost:!b[j-1]);}}}\n\
    vector<int> prufer(int n,int code){if(n==1)return {-1};vector<int>s(max(0,n-2)),d(n,1);for(int&x:s){x=code%n;code/=n;++d[x];}vector<vector<int>>g(n);auto\
    \ add=[&](int a,int b){g[a].push_back(b);g[b].push_back(a);};for(int x:s){int\
    \ y=int(find(d.begin(),d.end(),1)-d.begin());add(x,y);--d[x];--d[y];}int a=int(find(d.begin(),d.end(),1)-d.begin());d[a]=0;int\
    \ b=int(find(d.begin(),d.end(),1)-d.begin());add(a,b);vector<int>p(n,-2),q{0};p[0]=-1;for(size_t\
    \ i=0;i<q.size();++i)for(int x:g[q[i]])if(p[x]==-2){p[x]=q[i];q.push_back(x);}return\
    \ p;}\npair<int,int> hd(const vector<int>&p){int n=int(p.size());vector<vector<int>>d(n,vector<int>(n,n+1));for(int\
    \ i=0;i<n;++i){d[i][i]=0;if(p[i]>=0)d[i][p[i]]=d[p[i]][i]=1;}for(int k=0;k<n;++k)for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int dia=0;for(auto&v:d)dia=max(dia,*max_element(v.begin(),v.end()));return\
    \ {dia,*max_element(d[0].begin(),d[0].end())};}\nvoid shape(){for(int n=1;n<=7;++n){int\
    \ z=1;for(int j=0;j<n-2;++j)z*=n;set<pair<int,int>>can;for(int j=0;j<z;++j)can.insert(hd(prufer(n,j)));for(int\
    \ h=0;h<=n;++h)for(int d=0;d<=n;++d){auto q=PrescribedHeightDiameterTree::build(n,d,h);ck(bool(q)==bool(can.count({d,h})));if(q)ck(hd(*q)==pair{d,h});}}}\n\
    void trees(){for(int it=0;it<4000;++it){int n=1+R(10);auto p=prufer(n,R(100000000));vector<int32_t>a(n);vector<uint32_t>g(n);for(int\
    \ i=0;i<n;++i){a[i]=R(13)-6;g[i]=1+R(210);}\n  auto cuts=EqualThirdsTreeCuts::choose(p,a);set<pair<int,int>>good;for(int\
    \ i=1;i<n;++i)for(int j=i+1;j<n;++j){vector<int>s(3);for(int v=0;v<n;++v){int\
    \ u=v;while(u&&u!=i&&u!=j)u=p[u];s[u==i?1:u==j?2:0]+=a[v];}if(s[0]==s[1]&&s[1]==s[2])good.emplace(i,j);}ck(bool(cuts)==!good.empty());if(cuts)ck(good.count(minmax(cuts->first,cuts->second)));\n\
    \  auto gcds=RootPathOneOmissionGcd::maximum(p,g);auto modes=SubtreeMostFrequentLabelSums::sums(p,a);uint64_t\
    \ range=0;vector<vector<int>>paths(n);for(int i=0;i<n;++i){for(int v=i;v!=-1;v=p[v])paths[i].push_back(v);uint32_t\
    \ best=0;for(int skip=-1;skip<n;++skip){uint32_t div=0;for(int v:paths[i])if(v!=skip)div=gcd(div,g[v]);best=max(best,div);}ck(best==gcds[i]);}\n\
    \  for(int i=0;i<n;++i){map<int,int>f;for(int j=0;j<n;++j)if(find(paths[j].begin(),paths[j].end(),i)!=paths[j].end())++f[a[j]];int\
    \ peak=0;for(auto[k,c]:f){(void)k;peak=max(peak,c);}int total=0;for(auto[k,c]:f)if(c==peak)total+=k;ck(total==modes[i]);\n\
    \      for(int j=0;j<i;++j){set<int>s(paths[i].begin(),paths[i].end());int k=j;while(!s.count(k))k=p[k];int\
    \ lo=a[k],hi=a[k];for(int v:{i,j})while(v!=k){lo=min(lo,a[v]);hi=max(hi,a[v]);v=p[v];}range+=hi-lo;}}\n\
    \  ck(TotalTreePathLabelRange::sum(p,a)==range);\n  vector<unsigned>adj(n);for(int\
    \ i=1;i<n;++i){adj[i]|=1u<<p[i];adj[p[i]]|=1u<<i;}vector<bool>dp(1<<n);dp[0]=true;for(unsigned\
    \ mask=1;mask<dp.size();++mask)for(int i=0;i<n;++i)if((mask>>i&1)&&!(popcount(mask&adj[i])&1)&&dp[mask^(1u<<i)]){dp[mask]=true;break;}auto\
    \ q=EvenDegreeTreeErasure::order(p);ck(bool(q)==dp.back());if(q){unsigned mask=(1u<<n)-1;for(int\
    \ v:*q){ck((mask>>v&1)&&!(popcount(adj[v]&mask)&1));mask^=1u<<v;}ck(!mask);}\n\
    }}\nvoid flights(){using A=MeetingHubFlightWindow;for(int it=0;it<4000;++it){int\
    \ n=1+R(4),k=R(5);vector<A::Flight>f;for(int i=R(28);i--;)f.push_back({R(15)-5,R(n),R(2)!=0,uint32_t(R(100))});int\
    \ want=100000;for(int d=-7;d<=10;++d){int sum=0;for(int c=0;c<n;++c){int lo=100000,hi=100000;for(auto\
    \ x:f)if(x.city==c){if(x.inbound&&x.day<=d)lo=min(lo,int(x.fare));if(!x.inbound&&x.day>d+k)hi=min(hi,int(x.fare));}sum+=lo+hi;}want=min(want,sum);}auto\
    \ z=A::minimum(n,k,f);ck(z?*z==unsigned(want):want==100000);}}\nvoid mst(){using\
    \ A=UniqueMstUnitFareRaises;for(int it=0;it<350;++it){int n=1+R(5);vector<A::Edge>e;for(int\
    \ i=1;i<n;++i)e.push_back({i,R(i),R(4)});for(int j=R(4);j--;)e.push_back({R(n),R(n),R(4)});int\
    \ m=int(e.size());vector<pair<int,int>>trees;\n  for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){vector<int>vis(n);vis[0]=1;for(int\
    \ k=0;k<n;++k)for(int i=0;i<m;++i)if(mask>>i&1){auto x=e[i];if(vis[x.u]||vis[x.v])vis[x.u]=vis[x.v]=1;}if(accumulate(vis.begin(),vis.end(),0)!=n)continue;int\
    \ cost=0;for(int i=0;i<m;++i)if(mask>>i&1)cost+=int(e[i].weight);trees.emplace_back(cost,mask);}\n\
    \  sort(trees.begin(),trees.end());int base=trees.front().first,best=m+1;auto\
    \ valid=[&](int edit){int ways=0;for(auto[c,mask]:trees)ways+=c==base&&!(mask&edit);return\
    \ ways==1;};\n  for(int edit=0;edit<(1<<m);++edit)if(valid(edit))best=min(best,popcount(unsigned(edit)));\n\
    \  auto z=A::plan(n,e);int got=0;for(int i:z.raise)got|=1<<i;ck(valid(got)&&best==int(z.raise.size()));int\
    \ tr=0;for(int i:z.tree)tr|=1<<i;ck(!(tr&got)&&binary_search(trees.begin(),trees.end(),pair{base,tr}));}}\n\
    void chords(){for(int it=0;it<5800;++it){int n=1+R(12);vector<int>p(2*n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<ProperIntervalCrossingTree::Interval>e;for(int\
    \ i=0;i<2*n;i+=2)e.emplace_back(minmax(p[i],p[i+1]));vector<vector<int>>g(n);int\
    \ m=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto[l,r]=e[i];auto[x,y]=e[j];if((l<x&&x<r)!=(l<y&&y<r)){g[i].push_back(j);g[j].push_back(i);++m;}}vector<bool>s(n);s[0]=true;vector<int>q{0};for(size_t\
    \ i=0;i<q.size();++i)for(int x:g[q[i]])if(!s[x]){s[x]=true;q.push_back(x);}ck(ProperIntervalCrossingTree::is_tree(e)==(m==n-1&&int(q.size())==n));}}\n\
    int main(){jumps();shape();trees();flights();mst();chords();cout<<checks<<\" independent\
    \ oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/AlternatingJumpTollProfile.hpp\"\n#include \"\
    daily/algorithm/PrescribedHeightDiameterTree.hpp\"\n#include \"daily/algorithm/EqualThirdsTreeCuts.hpp\"\
    \n#include \"daily/algorithm/RootPathOneOmissionGcd.hpp\"\n#include \"daily/algorithm/MeetingHubFlightWindow.hpp\"\
    \n#include \"daily/algorithm/TotalTreePathLabelRange.hpp\"\n#include \"daily/algorithm/EvenDegreeTreeErasure.hpp\"\
    \n#include \"daily/algorithm/UniqueMstUnitFareRaises.hpp\"\n#include \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\
    \n#include \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\n#include <cassert>\n\
    #include <bit>\n#include <iostream>\n#include <random>\nusing namespace std;using\
    \ namespace eez::daily;mt19937 rng(92871);int R(int n){return int(rng()%n);}int\
    \ checks=0;void ck(bool v){++checks;assert(v);}\nvoid jumps(){for(int it=0;it<5000;++it){int\
    \ n=2+R(20);vector<uint32_t>a(n-1);for(auto&x:a)x=1+R(2*n);auto b=AlternatingJumpTollProfile::totals(a);for(int\
    \ j=1;j<n;++j){int pos=0,left=0;uint64_t cost=0;set<pair<int,int>>seen;while(0<=pos&&pos<n&&seen.emplace(pos,left).second){int\
    \ step=pos?int(a[pos-1]):j;cost+=step;pos+=left?-step:step;left^=1;}ck(pos<0||pos>=n?b[j-1]==cost:!b[j-1]);}}}\n\
    vector<int> prufer(int n,int code){if(n==1)return {-1};vector<int>s(max(0,n-2)),d(n,1);for(int&x:s){x=code%n;code/=n;++d[x];}vector<vector<int>>g(n);auto\
    \ add=[&](int a,int b){g[a].push_back(b);g[b].push_back(a);};for(int x:s){int\
    \ y=int(find(d.begin(),d.end(),1)-d.begin());add(x,y);--d[x];--d[y];}int a=int(find(d.begin(),d.end(),1)-d.begin());d[a]=0;int\
    \ b=int(find(d.begin(),d.end(),1)-d.begin());add(a,b);vector<int>p(n,-2),q{0};p[0]=-1;for(size_t\
    \ i=0;i<q.size();++i)for(int x:g[q[i]])if(p[x]==-2){p[x]=q[i];q.push_back(x);}return\
    \ p;}\npair<int,int> hd(const vector<int>&p){int n=int(p.size());vector<vector<int>>d(n,vector<int>(n,n+1));for(int\
    \ i=0;i<n;++i){d[i][i]=0;if(p[i]>=0)d[i][p[i]]=d[p[i]][i]=1;}for(int k=0;k<n;++k)for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int dia=0;for(auto&v:d)dia=max(dia,*max_element(v.begin(),v.end()));return\
    \ {dia,*max_element(d[0].begin(),d[0].end())};}\nvoid shape(){for(int n=1;n<=7;++n){int\
    \ z=1;for(int j=0;j<n-2;++j)z*=n;set<pair<int,int>>can;for(int j=0;j<z;++j)can.insert(hd(prufer(n,j)));for(int\
    \ h=0;h<=n;++h)for(int d=0;d<=n;++d){auto q=PrescribedHeightDiameterTree::build(n,d,h);ck(bool(q)==bool(can.count({d,h})));if(q)ck(hd(*q)==pair{d,h});}}}\n\
    void trees(){for(int it=0;it<4000;++it){int n=1+R(10);auto p=prufer(n,R(100000000));vector<int32_t>a(n);vector<uint32_t>g(n);for(int\
    \ i=0;i<n;++i){a[i]=R(13)-6;g[i]=1+R(210);}\n  auto cuts=EqualThirdsTreeCuts::choose(p,a);set<pair<int,int>>good;for(int\
    \ i=1;i<n;++i)for(int j=i+1;j<n;++j){vector<int>s(3);for(int v=0;v<n;++v){int\
    \ u=v;while(u&&u!=i&&u!=j)u=p[u];s[u==i?1:u==j?2:0]+=a[v];}if(s[0]==s[1]&&s[1]==s[2])good.emplace(i,j);}ck(bool(cuts)==!good.empty());if(cuts)ck(good.count(minmax(cuts->first,cuts->second)));\n\
    \  auto gcds=RootPathOneOmissionGcd::maximum(p,g);auto modes=SubtreeMostFrequentLabelSums::sums(p,a);uint64_t\
    \ range=0;vector<vector<int>>paths(n);for(int i=0;i<n;++i){for(int v=i;v!=-1;v=p[v])paths[i].push_back(v);uint32_t\
    \ best=0;for(int skip=-1;skip<n;++skip){uint32_t div=0;for(int v:paths[i])if(v!=skip)div=gcd(div,g[v]);best=max(best,div);}ck(best==gcds[i]);}\n\
    \  for(int i=0;i<n;++i){map<int,int>f;for(int j=0;j<n;++j)if(find(paths[j].begin(),paths[j].end(),i)!=paths[j].end())++f[a[j]];int\
    \ peak=0;for(auto[k,c]:f){(void)k;peak=max(peak,c);}int total=0;for(auto[k,c]:f)if(c==peak)total+=k;ck(total==modes[i]);\n\
    \      for(int j=0;j<i;++j){set<int>s(paths[i].begin(),paths[i].end());int k=j;while(!s.count(k))k=p[k];int\
    \ lo=a[k],hi=a[k];for(int v:{i,j})while(v!=k){lo=min(lo,a[v]);hi=max(hi,a[v]);v=p[v];}range+=hi-lo;}}\n\
    \  ck(TotalTreePathLabelRange::sum(p,a)==range);\n  vector<unsigned>adj(n);for(int\
    \ i=1;i<n;++i){adj[i]|=1u<<p[i];adj[p[i]]|=1u<<i;}vector<bool>dp(1<<n);dp[0]=true;for(unsigned\
    \ mask=1;mask<dp.size();++mask)for(int i=0;i<n;++i)if((mask>>i&1)&&!(popcount(mask&adj[i])&1)&&dp[mask^(1u<<i)]){dp[mask]=true;break;}auto\
    \ q=EvenDegreeTreeErasure::order(p);ck(bool(q)==dp.back());if(q){unsigned mask=(1u<<n)-1;for(int\
    \ v:*q){ck((mask>>v&1)&&!(popcount(adj[v]&mask)&1));mask^=1u<<v;}ck(!mask);}\n\
    }}\nvoid flights(){using A=MeetingHubFlightWindow;for(int it=0;it<4000;++it){int\
    \ n=1+R(4),k=R(5);vector<A::Flight>f;for(int i=R(28);i--;)f.push_back({R(15)-5,R(n),R(2)!=0,uint32_t(R(100))});int\
    \ want=100000;for(int d=-7;d<=10;++d){int sum=0;for(int c=0;c<n;++c){int lo=100000,hi=100000;for(auto\
    \ x:f)if(x.city==c){if(x.inbound&&x.day<=d)lo=min(lo,int(x.fare));if(!x.inbound&&x.day>d+k)hi=min(hi,int(x.fare));}sum+=lo+hi;}want=min(want,sum);}auto\
    \ z=A::minimum(n,k,f);ck(z?*z==unsigned(want):want==100000);}}\nvoid mst(){using\
    \ A=UniqueMstUnitFareRaises;for(int it=0;it<350;++it){int n=1+R(5);vector<A::Edge>e;for(int\
    \ i=1;i<n;++i)e.push_back({i,R(i),R(4)});for(int j=R(4);j--;)e.push_back({R(n),R(n),R(4)});int\
    \ m=int(e.size());vector<pair<int,int>>trees;\n  for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){vector<int>vis(n);vis[0]=1;for(int\
    \ k=0;k<n;++k)for(int i=0;i<m;++i)if(mask>>i&1){auto x=e[i];if(vis[x.u]||vis[x.v])vis[x.u]=vis[x.v]=1;}if(accumulate(vis.begin(),vis.end(),0)!=n)continue;int\
    \ cost=0;for(int i=0;i<m;++i)if(mask>>i&1)cost+=int(e[i].weight);trees.emplace_back(cost,mask);}\n\
    \  sort(trees.begin(),trees.end());int base=trees.front().first,best=m+1;auto\
    \ valid=[&](int edit){int ways=0;for(auto[c,mask]:trees)ways+=c==base&&!(mask&edit);return\
    \ ways==1;};\n  for(int edit=0;edit<(1<<m);++edit)if(valid(edit))best=min(best,popcount(unsigned(edit)));\n\
    \  auto z=A::plan(n,e);int got=0;for(int i:z.raise)got|=1<<i;ck(valid(got)&&best==int(z.raise.size()));int\
    \ tr=0;for(int i:z.tree)tr|=1<<i;ck(!(tr&got)&&binary_search(trees.begin(),trees.end(),pair{base,tr}));}}\n\
    void chords(){for(int it=0;it<5800;++it){int n=1+R(12);vector<int>p(2*n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<ProperIntervalCrossingTree::Interval>e;for(int\
    \ i=0;i<2*n;i+=2)e.emplace_back(minmax(p[i],p[i+1]));vector<vector<int>>g(n);int\
    \ m=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto[l,r]=e[i];auto[x,y]=e[j];if((l<x&&x<r)!=(l<y&&y<r)){g[i].push_back(j);g[j].push_back(i);++m;}}vector<bool>s(n);s[0]=true;vector<int>q{0};for(size_t\
    \ i=0;i<q.size();++i)for(int x:g[q[i]])if(!s[x]){s[x]=true;q.push_back(x);}ck(ProperIntervalCrossingTree::is_tree(e)==(m==n-1&&int(q.size())==n));}}\n\
    int main(){jumps();shape();trees();flights();mst();chords();cout<<checks<<\" independent\
    \ oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/AlternatingJumpTollProfile.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/PrescribedHeightDiameterTree.hpp
  - daily/algorithm/EqualThirdsTreeCuts.hpp
  - daily/algorithm/RootPathOneOmissionGcd.hpp
  - daily/algorithm/MeetingHubFlightWindow.hpp
  - daily/algorithm/TotalTreePathLabelRange.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/EvenDegreeTreeErasure.hpp
  - daily/algorithm/UniqueMstUnitFareRaises.hpp
  - daily/algorithm/SubtreeMostFrequentLabelSums.hpp
  - daily/algorithm/ProperIntervalCrossingTree.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_44.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_44.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_44.cpp
- /library/tests/sequence_transport/batch2_44.cpp.html
title: tests/sequence_transport/batch2_44.cpp
---
