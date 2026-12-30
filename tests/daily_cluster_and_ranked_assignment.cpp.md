---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/DivideConquerDP.hpp
    title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\
      \u5C0F\u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
  - icon: ':warning:'
    path: daily/dp/MultipleChoiceKnapsack.hpp
    title: "\u5404\u30B0\u30EB\u30FC\u30D7\u304B\u3089\u3061\u3087\u3046\u30691\u500B\
      \u9078\u3076\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/optimization/KBestAssignments.hpp
    title: "\u8CBB\u7528\u306E\u5C0F\u3055\u3044\u9806\u306B\u5217\u6319\u3059\u308B\
      \u9577\u65B9\u5F62\u5272\u5F53"
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  - icon: ':warning:'
    path: daily/optimization/ReleasedWeightedCompletion.hpp
    title: "\u958B\u59CB\u53EF\u80FD\u6642\u523B\u4ED8\u304D\u306E\u91CD\u307F\u4ED8\
      \u304D\u5B8C\u4E86\u6642\u523B\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/optimization/WeightedLineKMedian.hpp
    title: "\u76F4\u7DDA\u4E0A\u306E\u91CD\u307F\u4ED8\u304DK\u30E1\u30C7\u30A3\u30A2\
      \u30F3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/MultipleChoiceKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MultipleChoiceKnapsack.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GroupedKnapsackItem\
    \ { std::size_t weight;std::int64_t value; };\nstruct MultipleChoiceKnapsackResult\
    \ {\n    std::int64_t value;\n    std::size_t weight;\n    std::vector<std::size_t>\
    \ item;\n};\n\ninline std::optional<MultipleChoiceKnapsackResult> multiple_choice_knapsack(\n\
    \    const std::vector<std::vector<GroupedKnapsackItem>>& groups,std::size_t capacity,bool\
    \ exact=false) {\n    using I=std::int64_t;\n    if (capacity==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"grouped knapsack capacity\");\n    for(const auto& g:groups)if(g.empty())return\
    \ std::nullopt;\n    std::vector<std::optional<I>> old(capacity+1),next(capacity+1);\n\
    \    std::vector<std::vector<std::size_t>> prev(groups.size(),std::vector<std::size_t>(capacity+1));\n\
    \    old[0]=0;\n    const auto add=[](I x,I y){\n        if((y>0&&x>std::numeric_limits<I>::max()-y)||(y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"grouped knapsack value\");\n        return\
    \ x+y;\n    };\n    for(std::size_t i=0;i<groups.size();++i){\n        for(auto&\
    \ x:next)x=std::nullopt;\n        for(std::size_t j=0;j<groups[i].size();++j){\n\
    \            const auto item=groups[i][j];\n            if(item.weight>capacity)continue;\n\
    \            for(std::size_t w=item.weight;w<=capacity;++w)if(old[w-item.weight]){\n\
    \                const auto x=add(*old[w-item.weight],item.value);\n         \
    \       if(!next[w]||x>*next[w]){next[w]=x;prev[i][w]=j;}\n            }\n   \
    \     }\n        old.swap(next);\n    }\n    std::size_t w=capacity;\n    if(!exact){\n\
    \        w=0;\n        for(std::size_t i=1;i<=capacity;++i)\n            if(old[i]&&(!old[w]||*old[i]>*old[w]))w=i;\n\
    \    }\n    if(!old[w])return std::nullopt;\n    MultipleChoiceKnapsackResult\
    \ result{*old[w],w,std::vector<std::size_t>(groups.size())};\n    for(auto i=groups.size();i--;){\n\
    \        const auto j=prev[i][w];\n        result.item[i]=j;w-=groups[i][j].weight;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/KBestAssignments.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/KBestAssignments.hpp.html\n\
    #line 2 \"daily/optimization/RectangularAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
    #include <algorithm>\n#line 9 \"daily/optimization/RectangularAssignment.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct RectangularAssignmentResult {\n    std::int64_t\
    \ cost = 0;\n    std::vector<std::size_t> column;\n    std::vector<std::int64_t>\
    \ row_dual, column_dual;\n};\n\n// Complete N\xD7M cost matrix (N<=M): choose\
    \ distinct columns, one per row.\ninline RectangularAssignmentResult rectangular_assignment(\n\
    \    const std::vector<std::vector<std::int64_t>>& cost) {\n    using I = std::int64_t;\n\
    \    const auto n=cost.size();\n    if (!n) return {};\n    const auto m=cost.front().size();\n\
    \    if (n>m) throw std::invalid_argument(\"assignment has more rows than columns\"\
    );\n    constexpr auto inf = std::numeric_limits<I>::max();\n    const auto lim\
    \ = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1) : 0;\n    std::vector<I>\
    \ u(n+1),v(m+1);\n    for (std::size_t i=0;i<n;++i) {\n        if (cost[i].size()!=m)\
    \ throw std::invalid_argument(\"ragged cost matrix\");\n        for (auto x:cost[i])\
    \ if (x < -lim || x > lim)\n            throw std::overflow_error(\"assignment\
    \ cost bound\");\n        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());\n\
    \    }\n    std::vector<std::size_t> owner(m+1),from(m+1);\n    for (std::size_t\
    \ i=1;i<=n;++i) {\n        owner[0]=i;\n        std::size_t j=0;\n        std::vector<I>\
    \ slack(m+1,inf);\n        std::vector<bool> seen(m+1);\n        do {\n      \
    \      seen[j]=true;\n            const auto row=owner[j];\n            auto delta=inf;\n\
    \            std::size_t k=0;\n            for (std::size_t b=1;b<=m;++b) if (!seen[b])\
    \ {\n                const I d=cost[row-1][b-1]-u[row]-v[b];\n               \
    \ if (d<slack[b]) {slack[b]=d;from[b]=j;}\n                if (slack[b]<delta)\
    \ {delta=slack[b];k=b;}\n            }\n            for (std::size_t b=0;b<=m;++b)\
    \ {\n                if (seen[b]) {\n                    u[owner[b]]+=delta;\n\
    \                    if (b) v[b]-=delta;\n                } else slack[b]-=delta;\n\
    \            }\n            j=k;\n        } while (owner[j]);\n        while (j)\
    \ {\n            const auto k=from[j];\n            owner[j]=owner[k];\n     \
    \       j=k;\n        }\n    }\n    RectangularAssignmentResult result;\n    result.column.resize(n);\n\
    \    for (std::size_t j=1;j<=m;++j) if (owner[j]) {\n        const auto i=owner[j]-1;\n\
    \        result.column[i]=j-1;\n        result.cost+=cost[i][j-1];\n    }\n  \
    \  result.row_dual.assign(u.begin()+1,u.end());\n    result.column_dual.assign(v.begin()+1,v.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 9 \"daily/optimization/KBestAssignments.hpp\"\
    \n#include <queue>\n#line 11 \"daily/optimization/KBestAssignments.hpp\"\n#include\
    \ <utility>\n#line 13 \"daily/optimization/KBestAssignments.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct RankedAssignment {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ column;\n};\n\n// Murty partitioning: the child reuses the fixed prefix and\
    \ excludes one\n// more column on its first free row.\ninline std::vector<RankedAssignment>\
    \ k_best_assignments(\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ cost,std::size_t k) {\n    using I=std::int64_t;\n    const auto n=cost.size(),\
    \ m=n?cost.front().size():0;\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    if(n>std::size_t(max/8-1))throw std::length_error(\"ranked assignment row\
    \ count\");\n    const I limit=(max/8/(I(n)+1)-1)/(2*I(n)+1);\n    for(const auto&\
    \ row:cost){\n        if(row.size()!=m)throw std::invalid_argument(\"ragged ranked\
    \ assignment\");\n        for(auto x:row)if(x&&(*x<-limit||*x>limit))throw std::out_of_range(\"\
    ranked assignment cost\");\n    }\n    if(!k || n>m)return {};\n    if(!n)return\
    \ {{0,{}}};\n    const auto barrier=(2*I(n)+1)*limit+1;\n    struct Node { RankedAssignment\
    \ best;std::size_t prefix;std::vector<std::size_t> forbidden; };\n    const auto\
    \ solve=[&](const std::vector<std::size_t>& reference,\n                     \
    \    std::size_t p,std::vector<std::size_t> banned)->std::optional<Node>{\n  \
    \      std::vector<bool> used(m),blocked(m);\n        RankedAssignment out{0,{}};\n\
    \        for(std::size_t i=0;i<p;++i){\n            const auto j=reference[i];\n\
    \            out.column.push_back(j);out.cost+=*cost[i][j];used[j]=true;\n   \
    \     }\n        for(auto j:banned)blocked[j]=true;\n        std::vector<std::size_t>\
    \ columns;\n        for(std::size_t j=0;j<m;++j)if(!used[j])columns.push_back(j);\n\
    \        std::vector<std::vector<I>> a(n-p,std::vector<I>(columns.size(),barrier));\n\
    \        for(std::size_t i=p;i<n;++i)for(std::size_t j=0;j<columns.size();++j){\n\
    \            const auto c=columns[j];\n            if((i!=p||!blocked[c])&&cost[i][c])a[i-p][j]=*cost[i][c];\n\
    \        }\n        const auto sub=rectangular_assignment(a);\n        for(std::size_t\
    \ i=0;i<sub.column.size();++i){\n            const auto j=sub.column[i];\n   \
    \         if(a[i][j]==barrier)return std::nullopt;\n            out.cost+=a[i][j];out.column.push_back(columns[j]);\n\
    \        }\n        return Node{std::move(out),p,std::move(banned)};\n    };\n\
    \    auto root=solve({},0,{});\n    if(!root)return {};\n    const auto cmp=[](const\
    \ Node& a,const Node& b){return a.best.cost>b.best.cost;};\n    std::priority_queue<Node,std::vector<Node>,decltype(cmp)>\
    \ q(cmp);\n    q.push(std::move(*root));\n    std::vector<RankedAssignment> result;\n\
    \    while(!q.empty()){\n        auto node=q.top();q.pop();\n        if(result.size()+1<k){\n\
    \            for(auto p=node.prefix;p<n;++p){\n                auto banned=p==node.prefix?node.forbidden:std::vector<std::size_t>{};\n\
    \                banned.push_back(node.best.column[p]);\n                if(auto\
    \ child=solve(node.best.column,p,std::move(banned)))q.push(std::move(*child));\n\
    \            }\n        }\n        result.push_back(std::move(node.best));\n \
    \       if(result.size()==k)break;\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ReleasedWeightedCompletion.hpp.html\n\
    #line 4 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n#include <bit>\n\
    #line 9 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n#include <span>\n\
    #line 11 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n#include <tuple>\n\
    #line 13 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct ReleasedCompletionJob { std::uint64_t release,duration,weight; };\n\
    struct ReleasedCompletionResult {\n    std::uint64_t cost;\n    std::vector<std::size_t>\
    \ order;\n    std::vector<std::uint64_t> completion;\n};\n\ninline ReleasedCompletionResult\
    \ released_weighted_completion(\n    std::span<const ReleasedCompletionJob> jobs)\
    \ {\n    using U=std::uint64_t;\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    const auto n=jobs.size();\n    if (n>14) throw std::length_error(\"released\
    \ weighted completion job count\");\n    U duration=0,release=0;\n    for(auto\
    \ j:jobs){\n        release=std::max(release,j.release);\n        if(j.duration>max-duration)throw\
    \ std::overflow_error(\"released weighted completion horizon\");\n        duration+=j.duration;\n\
    \    }\n    if(duration>max-release)throw std::overflow_error(\"released weighted\
    \ completion horizon\");\n    struct State{U finish,cost;std::size_t prev,last;};\n\
    \    std::vector<State> pool{{0,0,0,0}};\n    const auto size=std::size_t{1}<<n;\n\
    \    std::vector<std::vector<std::size_t>> frontier(size);\n    frontier[0].push_back(0);\n\
    \    std::vector<State> candidates;\n    for(std::size_t s=1;s<size;++s){\n  \
    \      candidates.clear();\n        for(auto bits=s;bits;bits&=bits-1){\n    \
    \        const std::size_t i=std::countr_zero(bits);\n            const auto j=jobs[i];\n\
    \            for(auto parent:frontier[s^(std::size_t{1}<<i)]){\n             \
    \   auto p=pool[parent];\n                const auto finish=std::max(p.finish,j.release)+j.duration;\n\
    \                if(finish && j.weight>(max-p.cost)/finish)continue;\n       \
    \         candidates.push_back({finish,p.cost+finish*j.weight,parent,i});\n  \
    \          }\n        }\n        std::sort(candidates.begin(),candidates.end(),[](const\
    \ auto& a,const auto& b){\n            return std::tie(a.finish,a.cost)<std::tie(b.finish,b.cost);\n\
    \        });\n        std::optional<U> best;\n        for(auto c:candidates)if(!best||c.cost<*best){\n\
    \            best=c.cost;\n            frontier[s].push_back(pool.size());pool.push_back(c);\n\
    \        }\n    }\n    if(frontier.back().empty())throw std::overflow_error(\"\
    released weighted completion objective\");\n    auto i=frontier.back().back();\n\
    \    ReleasedCompletionResult result{pool[i].cost,{},std::vector<U>(n)};\n   \
    \ for(;i;i=pool[i].prev){\n        const auto p=pool[i];\n        result.order.push_back(p.last);result.completion[p.last]=p.finish;\n\
    \    }\n    std::reverse(result.order.begin(),result.order.end());\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/WeightedLineKMedian.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedLineKMedian.hpp.html\n\
    #line 2 \"daily/dp/DivideConquerDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html\n\
    #line 6 \"daily/dp/DivideConquerDP.hpp\"\n\nnamespace eez::daily {\n\n// Returns\
    \ the leftmost minimum column of each row.\n// The leftmost minima must be nondecreasing\
    \ in row order.\ntemplate<class Value>\nstd::vector<int> monotone_row_minima(int\
    \ rows, int cols, Value value) {\n    if (rows < 0 || cols < 0 || (rows && !cols))\n\
    \        throw std::invalid_argument(\"monotone row minima dimensions\");\n  \
    \  std::vector<int> opt(rows);\n    const auto visit = [&](auto&& self, int top,\
    \ int bottom, int lo, int hi) -> void {\n        if (top == bottom) return;\n\
    \        const int mid = top + (bottom - top) / 2;\n        int best = lo;\n \
    \       auto cost = value(mid, lo);\n        for (int k = lo + 1; k < hi; ++k)\
    \ {\n            auto candidate = value(mid, k);\n            if (candidate <\
    \ cost) {\n                cost = candidate;\n                best = k;\n    \
    \        }\n        }\n        opt[mid] = best;\n        self(self, top, mid,\
    \ lo, best + 1);\n        self(self, mid + 1, bottom, best, hi);\n    };\n   \
    \ visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n} // namespace eez::daily\n\
    #line 12 \"daily/optimization/WeightedLineKMedian.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedLinePoint { std::int64_t position,weight; };\nstruct WeightedLineKMedianResult\
    \ {\n    std::int64_t cost;\n    std::vector<std::int64_t> centers;\n    std::vector<std::size_t>\
    \ cluster;\n};\n\ninline std::optional<WeightedLineKMedianResult> weighted_line_k_median(\n\
    \    std::span<const WeightedLinePoint> points,std::size_t k) {\n    using I=std::int64_t;\n\
    \    constexpr I bound=1'000'000'000;\n    if(points.empty()) return WeightedLineKMedianResult{0,{},{}};\n\
    \    if(!k) return std::nullopt;\n    if(points.size()>1'000'000)throw std::length_error(\"\
    line k-median point count\");\n    struct Item {I x,w;std::size_t id;};\n    std::vector<Item>\
    \ a;\n    I total=0;\n    for(std::size_t i=0;i<points.size();++i){\n        auto\
    \ [x,w]=points[i];\n        if(x<-bound || x>bound || w<0 || w>bound-total)\n\
    \            throw std::out_of_range(\"line k-median data bound\");\n        total+=w;a.push_back({x,w,i});\n\
    \    }\n    std::sort(a.begin(),a.end(),[](auto x,auto y){return x.x==y.x?x.id<y.id:x.x<y.x;});\n\
    \    const int n=static_cast<int>(a.size()),groups=static_cast<int>(std::min(k,a.size()));\n\
    \    std::vector<I> w(n+1),p(n+1);\n    for(int i=0;i<n;++i){w[i+1]=w[i]+a[i].w;p[i+1]=p[i]+a[i].x*a[i].w;}\n\
    \    const auto median=[&](int l,int r){\n        auto mass=w[r]-w[l];\n     \
    \   const auto target=w[l]+(mass+1)/2;\n        return static_cast<int>(std::lower_bound(w.begin()+l+1,w.begin()+r+1,target)-w.begin())-1;\n\
    \    };\n    const auto cost=[&](int l,int r){\n        auto q=median(l,r);\n\
    \        auto x=a[q].x;\n        return x*(w[q]-w[l])-(p[q]-p[l])+(p[r]-p[q+1])-x*(w[r]-w[q+1]);\n\
    \    };\n    if(groups==n){\n        WeightedLineKMedianResult ans{0,{},std::vector<std::size_t>(n)};\n\
    \        for(int i=0;i<n;++i){ans.centers.push_back(a[i].x);ans.cluster[a[i].id]=i;}\n\
    \        return ans;\n    }\n    constexpr I inf=std::numeric_limits<I>::max();\n\
    \    std::vector<I> old(n+1,inf),next(n+1,inf);\n    std::vector<std::vector<int>>\
    \ cut(groups,std::vector<int>(n+1));\n    old[0]=0;\n    for(int t=1;t<=groups;++t){\n\
    \        const auto value=[&](int row,int col){\n            int l=col+t-1,r=row+t;\n\
    \            return l>=r||old[l]==inf?inf:old[l]+cost(l,r);\n        };\n    \
    \    const int m=n-t+1;\n        auto best=monotone_row_minima(m,m,value);\n \
    \       for(int i=0;i<m;++i){cut[t-1][i+t]=best[i]+t-1;next[i+t]=value(i,best[i]);}\n\
    \        old.swap(next);\n    }\n    WeightedLineKMedianResult ans{old[n],std::vector<I>(groups),std::vector<std::size_t>(n)};\n\
    \    for(int t=groups,r=n;t--;){\n        const int l=cut[t][r];\n        ans.centers[t]=a[median(l,r)].x;\n\
    \        for(int j=l;j<r;++j)ans.cluster[a[j].id]=t;\n        r=l;\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/daily_cluster_and_ranked_assignment.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_cluster_and_ranked_assignment.cpp\"\
    \n#include <cstdlib>\n#line 11 \"tests/daily_cluster_and_ranked_assignment.cpp\"\
    \n#include <numeric>\n#line 13 \"tests/daily_cluster_and_ranked_assignment.cpp\"\
    \n#include <random>\n#include <set>\n#line 16 \"tests/daily_cluster_and_ranked_assignment.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 rng(27151822);\n    for(int z=0;z<900;++z){\n\
    \        const unsigned n=rng()%8;\n        std::vector<ReleasedCompletionJob>a;\n\
    \        for(unsigned i=0;i<n;++i)a.push_back({rng()%15,rng()%9,rng()%15});\n\
    \        std::vector<unsigned> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        U want=std::numeric_limits<U>::max();\n        do{\n            U t=0,c=0;\n\
    \            for(auto i:order){t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;}\n\
    \            want=std::min(want,c);\n        }while(std::next_permutation(order.begin(),order.end()));\n\
    \        const auto ans=released_weighted_completion(a);\n        assert(ans.cost==want&&ans.order.size()==n);\n\
    \        U t=0,c=0;std::vector<bool> used(n);\n        for(auto i:ans.order){\n\
    \            assert(i<n&&!used[i]);used[i]=true;\n            t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;\n\
    \            assert(ans.completion[i]==t);\n        }\n        assert(c==want);\n\
    \    }\n    for(int z=0;z<1250;++z){\n        const unsigned n=rng()%10,k=rng()%11;\n\
    \        std::vector<WeightedLinePoint> a;\n        for(unsigned i=0;i<n;++i)a.push_back({I(rng()%21)-10,I(rng()%7)});\n\
    \        I want=std::numeric_limits<I>::max();\n        if(!n)want=0;\n      \
    \  for(unsigned s=1;s<(1U<<n);++s)if(unsigned(std::popcount(s))<=k){\n       \
    \     I sum=0;\n            for(auto p:a){\n                I best=1000;\n   \
    \             for(unsigned j=0;j<n;++j)if(s&(1U<<j))best=std::min(best,I(std::llabs(p.position-a[j].position)));\n\
    \                sum+=best*p.weight;\n            }\n            want=std::min(want,sum);\n\
    \        }\n        const auto got=weighted_line_k_median(a,k);\n        assert(bool(got)==(want!=std::numeric_limits<I>::max()));\n\
    \        if(!got)continue;\n        assert(got->cost==want&&got->centers.size()==std::min(n,k)&&got->cluster.size()==n);\n\
    \        I sum=0;\n        for(unsigned i=0;i<n;++i){\n            assert(got->cluster[i]<got->centers.size());\n\
    \            sum+=a[i].weight*std::llabs(a[i].position-got->centers[got->cluster[i]]);\n\
    \        }\n        assert(sum==want);\n    }\n    for(int z=0;z<1700;++z){\n\
    \        const unsigned n=rng()%6,cap=rng()%23;\n        std::vector<std::vector<GroupedKnapsackItem>>\
    \ a(n);\n        for(auto& g:a)for(unsigned i=0,m=rng()%5;i<m;++i)g.push_back({rng()%9,I(rng()%27)-13});\n\
    \        for(const bool exact:{false,true}){\n            std::optional<I> want;\n\
    \            const auto rec=[&](auto&& self,unsigned i,std::size_t w,I score)->void{\n\
    \                if(w>cap)return;\n                if(i==n){\n               \
    \     if((!exact||w==cap)&&(!want||score>*want))want=score;\n                \
    \    return;\n                }\n                for(auto j:a[i])self(self,i+1,w+j.weight,score+j.value);\n\
    \            };\n            rec(rec,0,0,0);\n            const auto got=multiple_choice_knapsack(a,cap,exact);\n\
    \            assert(bool(got)==bool(want));\n            if(!got)continue;\n \
    \           assert(got->item.size()==n&&got->value==want);\n            std::size_t\
    \ load=0;I score=0;\n            for(unsigned i=0;i<n;++i){\n                assert(got->item[i]<a[i].size());const\
    \ auto j=a[i][got->item[i]];\n                score+=j.value;load+=j.weight;\n\
    \            }\n            assert(load==got->weight&&load<=cap&&(!exact||load==cap)&&score==want);\n\
    \        }\n    }\n    for(int z=0;z<900;++z){\n        const unsigned n=rng()%7,m=rng()%8,k=rng()%40;\n\
    \        std::vector<std::vector<std::optional<I>>> a(n,std::vector<std::optional<I>>(m));\n\
    \        for(auto& row:a)for(auto& x:row)if(rng()%4)x=I(rng()%29)-14;\n      \
    \  std::vector<I>want;\n        const auto rec=[&](auto&& self,unsigned i,unsigned\
    \ used,I score)->void{\n            if(i==n){want.push_back(score);return;}\n\
    \            for(unsigned j=0;j<m;++j)if(!(used&(1U<<j))&&a[i][j])\n         \
    \       self(self,i+1,used|(1U<<j),score+*a[i][j]);\n        };\n        rec(rec,0,0,0);\n\
    \        std::sort(want.begin(),want.end());\n        const auto got=k_best_assignments(a,k);\n\
    \        assert(got.size()==std::min<std::size_t>(k,want.size()));\n        std::set<std::vector<std::size_t>>\
    \ seen;\n        for(std::size_t i=0;i<got.size();++i){\n            auto& p=got[i];\n\
    \            assert(p.column.size()==n&&p.cost==want[i]&&seen.insert(p.column).second);\n\
    \            unsigned used=0;I score=0;\n            for(unsigned j=0;j<n;++j){\n\
    \                const auto c=p.column[j];\n                assert(c<m&&!(used&(1U<<c))&&a[j][c]);used|=1U<<c;score+=*a[j][c];\n\
    \            }\n            assert(score==want[i]);\n        }\n    }\n    const\
    \ WeightedLinePoint wide[]{{-1'000'000'000,500'000'000},{1'000'000'000,500'000'000}};\n\
    \    assert(weighted_line_k_median(wide,1)->cost==1'000'000'000'000'000'000LL);\n\
    \    assert(weighted_line_k_median(wide,3)->cost==0);\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    const ReleasedCompletionJob extremes[]{{0,1,max},{max-1,0,0}};\n    assert(released_weighted_completion(extremes).cost==max);\n\
    \    constexpr I lim=(std::numeric_limits<I>::max()/8/3-1)/5;\n    const std::vector<std::vector<std::optional<I>>>\
    \ far{{lim,std::nullopt,-lim},{std::nullopt,lim,-lim}};\n    const auto ans=k_best_assignments(far,10);\n\
    \    assert(ans.size()==3 && ans[0].cost==0 && ans[1].cost==0 && ans[2].cost==2*lim);\n\
    }\n"
  code: "#include \"../daily/dp/MultipleChoiceKnapsack.hpp\"\n#include \"../daily/optimization/KBestAssignments.hpp\"\
    \n#include \"../daily/optimization/ReleasedWeightedCompletion.hpp\"\n#include\
    \ \"../daily/optimization/WeightedLineKMedian.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <bit>\n#include <cstdint>\n#include <cstdlib>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n#include\
    \ <set>\n#include <vector>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\n\nint main() {\n    std::mt19937 rng(27151822);\n    for(int\
    \ z=0;z<900;++z){\n        const unsigned n=rng()%8;\n        std::vector<ReleasedCompletionJob>a;\n\
    \        for(unsigned i=0;i<n;++i)a.push_back({rng()%15,rng()%9,rng()%15});\n\
    \        std::vector<unsigned> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        U want=std::numeric_limits<U>::max();\n        do{\n            U t=0,c=0;\n\
    \            for(auto i:order){t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;}\n\
    \            want=std::min(want,c);\n        }while(std::next_permutation(order.begin(),order.end()));\n\
    \        const auto ans=released_weighted_completion(a);\n        assert(ans.cost==want&&ans.order.size()==n);\n\
    \        U t=0,c=0;std::vector<bool> used(n);\n        for(auto i:ans.order){\n\
    \            assert(i<n&&!used[i]);used[i]=true;\n            t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;\n\
    \            assert(ans.completion[i]==t);\n        }\n        assert(c==want);\n\
    \    }\n    for(int z=0;z<1250;++z){\n        const unsigned n=rng()%10,k=rng()%11;\n\
    \        std::vector<WeightedLinePoint> a;\n        for(unsigned i=0;i<n;++i)a.push_back({I(rng()%21)-10,I(rng()%7)});\n\
    \        I want=std::numeric_limits<I>::max();\n        if(!n)want=0;\n      \
    \  for(unsigned s=1;s<(1U<<n);++s)if(unsigned(std::popcount(s))<=k){\n       \
    \     I sum=0;\n            for(auto p:a){\n                I best=1000;\n   \
    \             for(unsigned j=0;j<n;++j)if(s&(1U<<j))best=std::min(best,I(std::llabs(p.position-a[j].position)));\n\
    \                sum+=best*p.weight;\n            }\n            want=std::min(want,sum);\n\
    \        }\n        const auto got=weighted_line_k_median(a,k);\n        assert(bool(got)==(want!=std::numeric_limits<I>::max()));\n\
    \        if(!got)continue;\n        assert(got->cost==want&&got->centers.size()==std::min(n,k)&&got->cluster.size()==n);\n\
    \        I sum=0;\n        for(unsigned i=0;i<n;++i){\n            assert(got->cluster[i]<got->centers.size());\n\
    \            sum+=a[i].weight*std::llabs(a[i].position-got->centers[got->cluster[i]]);\n\
    \        }\n        assert(sum==want);\n    }\n    for(int z=0;z<1700;++z){\n\
    \        const unsigned n=rng()%6,cap=rng()%23;\n        std::vector<std::vector<GroupedKnapsackItem>>\
    \ a(n);\n        for(auto& g:a)for(unsigned i=0,m=rng()%5;i<m;++i)g.push_back({rng()%9,I(rng()%27)-13});\n\
    \        for(const bool exact:{false,true}){\n            std::optional<I> want;\n\
    \            const auto rec=[&](auto&& self,unsigned i,std::size_t w,I score)->void{\n\
    \                if(w>cap)return;\n                if(i==n){\n               \
    \     if((!exact||w==cap)&&(!want||score>*want))want=score;\n                \
    \    return;\n                }\n                for(auto j:a[i])self(self,i+1,w+j.weight,score+j.value);\n\
    \            };\n            rec(rec,0,0,0);\n            const auto got=multiple_choice_knapsack(a,cap,exact);\n\
    \            assert(bool(got)==bool(want));\n            if(!got)continue;\n \
    \           assert(got->item.size()==n&&got->value==want);\n            std::size_t\
    \ load=0;I score=0;\n            for(unsigned i=0;i<n;++i){\n                assert(got->item[i]<a[i].size());const\
    \ auto j=a[i][got->item[i]];\n                score+=j.value;load+=j.weight;\n\
    \            }\n            assert(load==got->weight&&load<=cap&&(!exact||load==cap)&&score==want);\n\
    \        }\n    }\n    for(int z=0;z<900;++z){\n        const unsigned n=rng()%7,m=rng()%8,k=rng()%40;\n\
    \        std::vector<std::vector<std::optional<I>>> a(n,std::vector<std::optional<I>>(m));\n\
    \        for(auto& row:a)for(auto& x:row)if(rng()%4)x=I(rng()%29)-14;\n      \
    \  std::vector<I>want;\n        const auto rec=[&](auto&& self,unsigned i,unsigned\
    \ used,I score)->void{\n            if(i==n){want.push_back(score);return;}\n\
    \            for(unsigned j=0;j<m;++j)if(!(used&(1U<<j))&&a[i][j])\n         \
    \       self(self,i+1,used|(1U<<j),score+*a[i][j]);\n        };\n        rec(rec,0,0,0);\n\
    \        std::sort(want.begin(),want.end());\n        const auto got=k_best_assignments(a,k);\n\
    \        assert(got.size()==std::min<std::size_t>(k,want.size()));\n        std::set<std::vector<std::size_t>>\
    \ seen;\n        for(std::size_t i=0;i<got.size();++i){\n            auto& p=got[i];\n\
    \            assert(p.column.size()==n&&p.cost==want[i]&&seen.insert(p.column).second);\n\
    \            unsigned used=0;I score=0;\n            for(unsigned j=0;j<n;++j){\n\
    \                const auto c=p.column[j];\n                assert(c<m&&!(used&(1U<<c))&&a[j][c]);used|=1U<<c;score+=*a[j][c];\n\
    \            }\n            assert(score==want[i]);\n        }\n    }\n    const\
    \ WeightedLinePoint wide[]{{-1'000'000'000,500'000'000},{1'000'000'000,500'000'000}};\n\
    \    assert(weighted_line_k_median(wide,1)->cost==1'000'000'000'000'000'000LL);\n\
    \    assert(weighted_line_k_median(wide,3)->cost==0);\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    const ReleasedCompletionJob extremes[]{{0,1,max},{max-1,0,0}};\n    assert(released_weighted_completion(extremes).cost==max);\n\
    \    constexpr I lim=(std::numeric_limits<I>::max()/8/3-1)/5;\n    const std::vector<std::vector<std::optional<I>>>\
    \ far{{lim,std::nullopt,-lim},{std::nullopt,lim,-lim}};\n    const auto ans=k_best_assignments(far,10);\n\
    \    assert(ans.size()==3 && ans[0].cost==0 && ans[1].cost==0 && ans[2].cost==2*lim);\n\
    }\n"
  dependsOn:
  - daily/dp/MultipleChoiceKnapsack.hpp
  - daily/optimization/KBestAssignments.hpp
  - daily/optimization/RectangularAssignment.hpp
  - daily/optimization/ReleasedWeightedCompletion.hpp
  - daily/optimization/WeightedLineKMedian.hpp
  - daily/dp/DivideConquerDP.hpp
  isVerificationFile: false
  path: tests/daily_cluster_and_ranked_assignment.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_cluster_and_ranked_assignment.cpp
layout: document
redirect_from:
- /library/tests/daily_cluster_and_ranked_assignment.cpp
- /library/tests/daily_cluster_and_ranked_assignment.cpp.html
title: tests/daily_cluster_and_ranked_assignment.cpp
---
