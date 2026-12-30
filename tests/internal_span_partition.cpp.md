---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/InternalSpanPartition.hpp
    title: "\u533A\u9593\u5206\u5272 DP\uFF08\u958B\u59CB\u8CBB\u7528\uFF0B\u533A\u9593\
      \u5185\u306E\u7AEF\u70B9\u5BFE\u306E\u91CD\u307F\u548C\u306E\u6700\u5C0F\u5316\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/InternalSpanPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/InternalSpanPartition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Partition\
    \ [0,n) into nonempty segments. Opening a segment at l costs fee[l].\n// Each\
    \ listed pair pays its signed weight iff both endpoints share a segment.\nclass\
    \ InternalSpanPartition {\npublic:\n    using Wide = __int128_t;\n    struct Span\
    \ { int first, last; std::int64_t weight; };  // inclusive endpoints\n    struct\
    \ Result { Wide cost; std::vector<int> cuts; };\nprivate:\n    struct Event {\
    \ int first; std::int64_t weight; };\n    int n_{};\n    bool narrow_{};\n   \
    \ std::vector<std::int64_t> fee_;\n    std::vector<int> offset_;\n    std::vector<Event>\
    \ events_;\n\n    // Tags are relative to children; query carries ancestor tags.\
    \ A new leaf\n    // l is installed before events with last=l and gives no contribution\
    \ to\n    // any previous prefix update (whose end is at most l).\n    template<class\
    \ T> class Tree {\n        static constexpr T inf = std::numeric_limits<T>::max();\n\
    \        using Z = std::size_t;\n        struct Node { T value=inf, tag=0; int\
    \ arg=-1; };\n        std::vector<Node> a_;\n        int n_;\n        void pull(Z\
    \ p) {\n            const Node &l=a_[2*p], &r=a_[2*p+1];\n            const Node\
    \ &b=l.value<=r.value?l:r;\n            a_[p].value=b.arg<0?inf:b.value+a_[p].tag;\n\
    \            a_[p].arg=b.arg;\n        }\n        void insert(Z p,int l,int r,int\
    \ x,T cost) {\n            if(r-l==1) { a_[p]={cost,0,x}; return; }\n        \
    \    const int m=l+(r-l)/2;\n            if(x<m) insert(2*p,l,m,x,cost);\n   \
    \         else insert(2*p+1,m,r,x,cost);\n            pull(p);\n        }\n  \
    \      void add(Z p,int l,int r,int end,T w) {\n            if(a_[p].arg<0) return;\n\
    \            if(r<=end) { a_[p].value+=w; a_[p].tag+=w; return; }\n          \
    \  const int m=l+(r-l)/2;\n            add(2*p,l,m,end,w);\n            if(end>m)\
    \ add(2*p+1,m,r,end,w);\n            pull(p);\n        }\n        void read(Z\
    \ p,int l,int r,int lo,int hi,T extra,T& best,int& arg) const {\n            if(a_[p].arg<0)\
    \ return;\n            if(lo<=l && r<=hi) {\n                const T cur=a_[p].value+extra;\n\
    \                if(cur<best) { best=cur; arg=a_[p].arg; }\n                return;\n\
    \            }\n            extra+=a_[p].tag;\n            const int m=l+(r-l)/2;\n\
    \            if(lo<m) read(2*p,l,m,lo,hi,extra,best,arg);\n            if(hi>m)\
    \ read(2*p+1,m,r,lo,hi,extra,best,arg);\n        }\n    public:\n        explicit\
    \ Tree(int n): n_(n) {\n            const Z z=std::bit_ceil(Z(n));\n         \
    \   if(z>a_.max_size()/2) throw std::length_error(\"internal span tree size\"\
    );\n            a_.resize(2*z);\n        }\n        void clear() { std::fill(a_.begin(),a_.end(),Node{});\
    \ }\n        void insert(int x,T cost) { insert(1,0,n_,x,cost); }\n        void\
    \ add(int end,T v) { if(v) add(1,0,n_,end,v); }\n        std::pair<T,int> read(int\
    \ lo,int hi) const {\n            T best=inf; int arg=-1;\n            read(1,0,n_,lo,hi,0,best,arg);\n\
    \            return {best,arg};\n        }\n    };\n    template<class T> Result\
    \ run(int k,int lo,int hi,bool restore) const {\n        constexpr T inf=std::numeric_limits<T>::max();\n\
    \        const int layers=k<0?1:k;\n        // A short maximum length or many\
    \ events favors a simple contiguous scan.\n        const bool direct=std::int64_t(n_)*std::min(n_,hi)\
    \ <=\n            2*(std::int64_t(n_)+std::int64_t(events_.size()))*std::bit_width(unsigned(n_));\n\
    \        std::optional<Tree<T>> tree;\n        std::vector<T> endpoint_cost;\n\
    \        if(direct) endpoint_cost.resize(n_);\n        else tree.emplace(n_);\n\
    \        std::vector<T> prev, dp(std::size_t(n_)+1, inf);\n        std::vector<std::vector<int>>\
    \ parent;\n        if(restore) parent.resize(layers);\n        dp[0]=0;\n    \
    \    if(k>=0) prev=dp;\n        for(int t=0;t<layers;++t) {\n            if(t)\
    \ {\n                if(direct) std::fill(endpoint_cost.begin(),endpoint_cost.end(),T{});\n\
    \                else tree->clear();\n            }\n            if(restore) parent[t].resize(std::size_t(n_)+1);\n\
    \            if(k>=0) dp[0]=inf;\n            for(int j=0;j<n_;++j) {\n      \
    \          const auto& base=k<0?dp:prev;\n                const int r=j+1, start=std::max(0,r-hi);\n\
    \                std::pair<T,int> best{inf,-1};\n                if(direct) {\n\
    \                    for(int e=offset_[j];e<offset_[j+1];++e)\n              \
    \          endpoint_cost[events_[e].first]+=T(events_[e].weight);\n          \
    \          T inside=0;\n                    for(int l=j;l>=start;--l) {\n    \
    \                    inside+=endpoint_cost[l];\n                        if(r-l>=lo\
    \ && base[l]!=inf) {\n                            const T v=base[l]+T(fee_[l])+inside;\n\
    \                            if(v<=best.first) best={v,l};\n                 \
    \       }\n                    }\n                } else {\n                 \
    \   if(base[j]!=inf) tree->insert(j,base[j]+T(fee_[j]));\n                   \
    \ for(int e=offset_[j];e<offset_[j+1];++e)\n                        tree->add(events_[e].first+1,T(events_[e].weight));\n\
    \                    if(r>=lo) best=tree->read(start,r-lo+1);\n              \
    \  }\n                dp[r]=best.first;\n                if(restore) parent[t][r]=best.second;\n\
    \            }\n            if(k>=0 && t+1<layers) prev.swap(dp);\n        }\n\
    \        Result ans{Wide(dp[n_]),{}};\n        if(restore) {\n            int\
    \ t=layers-1;\n            for(int r=n_;r;) {\n                ans.cuts.push_back(r);\n\
    \                r=parent[t][r];\n                if(k>=0) --t;\n            }\n\
    \            ans.cuts.push_back(0);\n            std::reverse(ans.cuts.begin(),ans.cuts.end());\n\
    \        }\n        return ans;\n    }\n    std::optional<Result> solve(int k,int\
    \ lo,int hi,bool restore) const {\n        if(lo<1 || lo>hi) throw std::invalid_argument(\"\
    internal span segment lengths\");\n        if(n_==0) {\n            if(k>0) return\
    \ std::nullopt;\n            return Result{0,restore?std::vector<int>{0}:std::vector<int>{}};\n\
    \        }\n        const int minimum=n_/hi+(n_%hi!=0), maximum=n_/lo;\n     \
    \   if(minimum>maximum || (k>=0 && (k<minimum || k>maximum))) return std::nullopt;\n\
    \        return narrow_?run<std::int64_t>(k,lo,hi,restore):run<Wide>(k,lo,hi,restore);\n\
    \    }\npublic:\n    InternalSpanPartition(std::span<const std::int64_t> opening_fee,\n\
    \                          std::span<const Span> spans) {\n        if(opening_fee.size()>=INT_MAX\
    \ || spans.size()>=INT_MAX)\n            throw std::length_error(\"internal span\
    \ partition size\");\n        n_=int(opening_fee.size());\n        fee_.assign(opening_fee.begin(),opening_fee.end());\n\
    \        offset_.assign(std::size_t(n_)+1,0);\n        const auto abs=[](Wide\
    \ x){return x<0?-x:x;};\n        Wide bound=0;\n        for(auto x:fee_) bound+=abs(x);\n\
    \        for(auto [first,last,w]:spans) {\n            if(first<0 || first>last\
    \ || last>=n_)\n                throw std::out_of_range(\"internal span endpoints\"\
    );\n            ++offset_[last+1];\n            bound+=abs(w);\n        }\n  \
    \      narrow_=bound<Wide(std::numeric_limits<std::int64_t>::max());\n       \
    \ for(int i=0;i<n_;++i) offset_[i+1]+=offset_[i];\n        auto write=offset_;\n\
    \        events_.resize(spans.size());\n        for(auto [first,last,w]:spans)\
    \ events_[write[last]++]={first,w};\n    }\n    std::optional<Result> any_groups(int\
    \ min_length=1,int max_length=INT_MAX,\n                                     bool\
    \ restore=true) const {\n        return solve(-1,min_length,max_length,restore);\n\
    \    }\n    std::optional<Result> exact_groups(int k,int min_length=1,int max_length=INT_MAX,\n\
    \                                       bool restore=true) const {\n        if(k<0)\
    \ throw std::invalid_argument(\"negative group count\");\n        return solve(k,min_length,max_length,restore);\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/internal_span_partition.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing Plan=eez::fast::InternalSpanPartition;\n\
    using Wide=Plan::Wide;\nusing I=std::int64_t;\nusing Sp=Plan::Span;\n\nstatic\
    \ Wide score(const std::vector<I>& fee,const std::vector<Sp>& spans,\n       \
    \           const std::vector<int>& cuts) {\n    Wide sum=0;\n    for(std::size_t\
    \ t=1;t<cuts.size();++t) {\n        int l=cuts[t-1], r=cuts[t];\n        sum+=fee[l];\n\
    \        for(auto e:spans) if(l<=e.first && e.last<r) sum+=e.weight;\n    }\n\
    \    return sum;\n}\nstatic void run(const std::vector<I>& fee,const std::vector<Sp>&\
    \ rows,int l,int u,int k) {\n    const int n=int(fee.size());\n    std::optional<Wide>\
    \ expected;\n    for(int mask=0;mask<(1<<std::max(0,n-1));++mask) {\n        std::vector<int>\
    \ cuts{0};\n        for(int j=1;j<n;++j) if(mask&(1<<(j-1))) cuts.push_back(j);\n\
    \        if(n) cuts.push_back(n);\n        if(k>=0 && int(cuts.size())!=k+1) continue;\n\
    \        bool good=true;\n        for(std::size_t p=1;p<cuts.size();++p)\n   \
    \         good&=cuts[p]-cuts[p-1]>=l && cuts[p]-cuts[p-1]<=u;\n        if(!good)\
    \ continue;\n        const Wide c=score(fee,rows,cuts);\n        if(!expected\
    \ || c<*expected) expected=c;\n    }\n    Plan plan(fee,rows);\n    for(bool witness:{true,false})\
    \ {\n        auto out=k<0?plan.any_groups(l,u,witness):plan.exact_groups(k,l,u,witness);\n\
    \        assert(bool(out)==bool(expected));\n        if(!out) continue;\n    \
    \    assert(out->cost==*expected);\n        if(!witness) { assert(out->cuts.empty());\
    \ continue; }\n        assert(out->cuts.front()==0 && out->cuts.back()==n);\n\
    \        if(k>=0) assert(int(out->cuts.size())==k+1);\n        for(std::size_t\
    \ p=1;p<out->cuts.size();++p)\n            assert(out->cuts[p]-out->cuts[p-1]>=l\
    \ && out->cuts[p]-out->cuts[p-1]<=u);\n        assert(score(fee,rows,out->cuts)==out->cost);\n\
    \    }\n}\n// Larger sparse inputs select the tree, including the 128-bit path.\
    \ Build the\n// interval-cost table directly from records and use an unrelated\
    \ dense DP.\nstatic void sparse_tree(std::mt19937& rng,bool wide) {\n    const\
    \ int n=181, lo=3, hi=n;\n    constexpr Wide inf=Wide(1)<<120;\n    std::vector<I>\
    \ fee(n);\n    for(auto& v:fee) v=int(rng()%17)-8;\n    if(wide) { fee[0]=INT64_MAX;\
    \ fee[1]=INT64_MIN; }\n    std::vector<Sp> spans;\n    for(int j=0;j<2*n;++j)\
    \ {\n        int a=int(rng()%n), b=int(rng()%n);\n        if(a>b) std::swap(a,b);\n\
    \        spans.push_back({a,b,int(rng()%21)-10});\n    }\n    if(wide) spans.push_back({0,1,INT64_MIN});\n\
    \    std::vector<std::vector<Wide>> w(n,std::vector<Wide>(n+1));\n    for(int\
    \ l=0;l<n;++l) {\n        for(auto e:spans) if(l<=e.first) w[l][e.last+1]+=e.weight;\n\
    \        w[l][l]=fee[l];\n        for(int r=l+1;r<=n;++r) w[l][r]+=w[l][r-1];\n\
    \    }\n    Plan plan(fee,spans);\n    for(int k:{-1,2,5}) {\n        std::vector<Wide>\
    \ old(n+1,inf), next(n+1,inf);\n        old[0]=0;\n        for(int t=0;t<(k<0?1:k);++t)\
    \ {\n            next[0]=k<0?0:inf;\n            for(int r=1;r<=n;++r) {\n   \
    \             next[r]=inf;\n                for(int l=std::max(0,r-hi);l<=r-lo;++l)\
    \ {\n                    Wide base=(k<0?next:old)[l];\n                    if(base!=inf)\
    \ next[r]=std::min(next[r],base+w[l][r]);\n                }\n            }\n\
    \            next.swap(old);\n        }\n        auto ans=k<0?plan.any_groups(lo,hi):plan.exact_groups(k,lo,hi);\n\
    \        assert(ans && ans->cost==old[n] && score(fee,spans,ans->cuts)==ans->cost);\n\
    \    }\n}\nint main() {\n    for(int n=0;n<=9;++n) for(int k=-1;k<=n+1;++k)\n\
    \        for(int lo=1;lo<=5;++lo) for(int hi=lo;hi<=7;++hi)\n            run(std::vector<I>(n),{},lo,hi,k);\n\
    \    std::mt19937 rng(374806);\n    for(int i=0;i<50;++i) sparse_tree(rng,i%2);\n\
    \    for(int t=0;t<3400;++t) {\n        int n=1+int(rng()%10), m=int(rng()%(3*n+1)),\
    \ lo=1+int(rng()%4);\n        std::vector<I> fee(n);\n        for(auto& x:fee)\
    \ x=int(rng()%13)-6;\n        std::vector<Sp> spans;\n        for(int i=0;i<m;++i)\
    \ {\n            int a=int(rng()%n), b=int(rng()%n);\n            if(a>b) std::swap(a,b);\n\
    \            spans.push_back({a,b,int(rng()%15)-7});\n        }\n        run(fee,spans,lo,lo+int(rng()%8),int(rng()%(n+3))-1);\n\
    \    }\n    for(int k=-1;k<=5;++k) {\n        run({INT64_MAX,INT64_MAX,INT64_MIN,INT64_MIN},\n\
    \            {{0,0,INT64_MAX},{1,3,INT64_MAX},{1,3,INT64_MIN},{2,2,INT64_MIN}},\n\
    \            1,4,k);\n        run({INT64_MAX,0},{},1,2,k);\n    }\n    for(auto\
    \ e:std::vector<Sp>{{-1,0,1},{1,0,4},{0,2,1}}) {\n        bool threw=false;\n\
    \        try {Plan ignored(std::vector<I>(2),std::vector<Sp>{e});}\n        catch(const\
    \ std::out_of_range&){threw=true;} assert(threw);\n    }\n    const Plan empty({},{});\n\
    \    for(int mode=0;mode<3;++mode) {\n        bool threw=false;\n        try {\
    \ if(mode==0) (void)empty.any_groups(0,1);\n              if(mode==1) (void)empty.any_groups(3,2);\n\
    \              if(mode==2) (void)empty.exact_groups(-2); }\n        catch(const\
    \ std::invalid_argument&){threw=true;} assert(threw);\n    }\n    // No events\
    \ and zero opening fee: ties select the smallest last start.\n    Plan ties(std::vector<I>(7),{});\n\
    \    assert(ties.any_groups(1,3)->cuts==std::vector<int>({0,1,4,7}));\n}\n"
  code: "#include \"../fast/dp/InternalSpanPartition.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing Plan=eez::fast::InternalSpanPartition;\nusing Wide=Plan::Wide;\n\
    using I=std::int64_t;\nusing Sp=Plan::Span;\n\nstatic Wide score(const std::vector<I>&\
    \ fee,const std::vector<Sp>& spans,\n                  const std::vector<int>&\
    \ cuts) {\n    Wide sum=0;\n    for(std::size_t t=1;t<cuts.size();++t) {\n   \
    \     int l=cuts[t-1], r=cuts[t];\n        sum+=fee[l];\n        for(auto e:spans)\
    \ if(l<=e.first && e.last<r) sum+=e.weight;\n    }\n    return sum;\n}\nstatic\
    \ void run(const std::vector<I>& fee,const std::vector<Sp>& rows,int l,int u,int\
    \ k) {\n    const int n=int(fee.size());\n    std::optional<Wide> expected;\n\
    \    for(int mask=0;mask<(1<<std::max(0,n-1));++mask) {\n        std::vector<int>\
    \ cuts{0};\n        for(int j=1;j<n;++j) if(mask&(1<<(j-1))) cuts.push_back(j);\n\
    \        if(n) cuts.push_back(n);\n        if(k>=0 && int(cuts.size())!=k+1) continue;\n\
    \        bool good=true;\n        for(std::size_t p=1;p<cuts.size();++p)\n   \
    \         good&=cuts[p]-cuts[p-1]>=l && cuts[p]-cuts[p-1]<=u;\n        if(!good)\
    \ continue;\n        const Wide c=score(fee,rows,cuts);\n        if(!expected\
    \ || c<*expected) expected=c;\n    }\n    Plan plan(fee,rows);\n    for(bool witness:{true,false})\
    \ {\n        auto out=k<0?plan.any_groups(l,u,witness):plan.exact_groups(k,l,u,witness);\n\
    \        assert(bool(out)==bool(expected));\n        if(!out) continue;\n    \
    \    assert(out->cost==*expected);\n        if(!witness) { assert(out->cuts.empty());\
    \ continue; }\n        assert(out->cuts.front()==0 && out->cuts.back()==n);\n\
    \        if(k>=0) assert(int(out->cuts.size())==k+1);\n        for(std::size_t\
    \ p=1;p<out->cuts.size();++p)\n            assert(out->cuts[p]-out->cuts[p-1]>=l\
    \ && out->cuts[p]-out->cuts[p-1]<=u);\n        assert(score(fee,rows,out->cuts)==out->cost);\n\
    \    }\n}\n// Larger sparse inputs select the tree, including the 128-bit path.\
    \ Build the\n// interval-cost table directly from records and use an unrelated\
    \ dense DP.\nstatic void sparse_tree(std::mt19937& rng,bool wide) {\n    const\
    \ int n=181, lo=3, hi=n;\n    constexpr Wide inf=Wide(1)<<120;\n    std::vector<I>\
    \ fee(n);\n    for(auto& v:fee) v=int(rng()%17)-8;\n    if(wide) { fee[0]=INT64_MAX;\
    \ fee[1]=INT64_MIN; }\n    std::vector<Sp> spans;\n    for(int j=0;j<2*n;++j)\
    \ {\n        int a=int(rng()%n), b=int(rng()%n);\n        if(a>b) std::swap(a,b);\n\
    \        spans.push_back({a,b,int(rng()%21)-10});\n    }\n    if(wide) spans.push_back({0,1,INT64_MIN});\n\
    \    std::vector<std::vector<Wide>> w(n,std::vector<Wide>(n+1));\n    for(int\
    \ l=0;l<n;++l) {\n        for(auto e:spans) if(l<=e.first) w[l][e.last+1]+=e.weight;\n\
    \        w[l][l]=fee[l];\n        for(int r=l+1;r<=n;++r) w[l][r]+=w[l][r-1];\n\
    \    }\n    Plan plan(fee,spans);\n    for(int k:{-1,2,5}) {\n        std::vector<Wide>\
    \ old(n+1,inf), next(n+1,inf);\n        old[0]=0;\n        for(int t=0;t<(k<0?1:k);++t)\
    \ {\n            next[0]=k<0?0:inf;\n            for(int r=1;r<=n;++r) {\n   \
    \             next[r]=inf;\n                for(int l=std::max(0,r-hi);l<=r-lo;++l)\
    \ {\n                    Wide base=(k<0?next:old)[l];\n                    if(base!=inf)\
    \ next[r]=std::min(next[r],base+w[l][r]);\n                }\n            }\n\
    \            next.swap(old);\n        }\n        auto ans=k<0?plan.any_groups(lo,hi):plan.exact_groups(k,lo,hi);\n\
    \        assert(ans && ans->cost==old[n] && score(fee,spans,ans->cuts)==ans->cost);\n\
    \    }\n}\nint main() {\n    for(int n=0;n<=9;++n) for(int k=-1;k<=n+1;++k)\n\
    \        for(int lo=1;lo<=5;++lo) for(int hi=lo;hi<=7;++hi)\n            run(std::vector<I>(n),{},lo,hi,k);\n\
    \    std::mt19937 rng(374806);\n    for(int i=0;i<50;++i) sparse_tree(rng,i%2);\n\
    \    for(int t=0;t<3400;++t) {\n        int n=1+int(rng()%10), m=int(rng()%(3*n+1)),\
    \ lo=1+int(rng()%4);\n        std::vector<I> fee(n);\n        for(auto& x:fee)\
    \ x=int(rng()%13)-6;\n        std::vector<Sp> spans;\n        for(int i=0;i<m;++i)\
    \ {\n            int a=int(rng()%n), b=int(rng()%n);\n            if(a>b) std::swap(a,b);\n\
    \            spans.push_back({a,b,int(rng()%15)-7});\n        }\n        run(fee,spans,lo,lo+int(rng()%8),int(rng()%(n+3))-1);\n\
    \    }\n    for(int k=-1;k<=5;++k) {\n        run({INT64_MAX,INT64_MAX,INT64_MIN,INT64_MIN},\n\
    \            {{0,0,INT64_MAX},{1,3,INT64_MAX},{1,3,INT64_MIN},{2,2,INT64_MIN}},\n\
    \            1,4,k);\n        run({INT64_MAX,0},{},1,2,k);\n    }\n    for(auto\
    \ e:std::vector<Sp>{{-1,0,1},{1,0,4},{0,2,1}}) {\n        bool threw=false;\n\
    \        try {Plan ignored(std::vector<I>(2),std::vector<Sp>{e});}\n        catch(const\
    \ std::out_of_range&){threw=true;} assert(threw);\n    }\n    const Plan empty({},{});\n\
    \    for(int mode=0;mode<3;++mode) {\n        bool threw=false;\n        try {\
    \ if(mode==0) (void)empty.any_groups(0,1);\n              if(mode==1) (void)empty.any_groups(3,2);\n\
    \              if(mode==2) (void)empty.exact_groups(-2); }\n        catch(const\
    \ std::invalid_argument&){threw=true;} assert(threw);\n    }\n    // No events\
    \ and zero opening fee: ties select the smallest last start.\n    Plan ties(std::vector<I>(7),{});\n\
    \    assert(ties.any_groups(1,3)->cuts==std::vector<int>({0,1,4,7}));\n}\n"
  dependsOn:
  - fast/dp/InternalSpanPartition.hpp
  isVerificationFile: false
  path: tests/internal_span_partition.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/internal_span_partition.cpp
layout: document
redirect_from:
- /library/tests/internal_span_partition.cpp
- /library/tests/internal_span_partition.cpp.html
title: tests/internal_span_partition.cpp
---
