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
    \    }\n};\n} // namespace eez::fast\n#line 3 \"benchmarks/internal_span_partition.cpp\"\
    \n#include <chrono>\n#line 5 \"benchmarks/internal_span_partition.cpp\"\n#include\
    \ <cstdlib>\n#include <iomanip>\n#include <iostream>\n#line 10 \"benchmarks/internal_span_partition.cpp\"\
    \n#include <string>\n#include <random>\n#line 13 \"benchmarks/internal_span_partition.cpp\"\
    \n#include <string_view>\n#line 15 \"benchmarks/internal_span_partition.cpp\"\n\
    \nusing Plan = eez::fast::InternalSpanPartition;\nusing Span = Plan::Span;\nusing\
    \ I = std::int64_t;\nusing W = __int128_t;\n\n\n// Independent DP. Materialize\
    \ all segment costs for ending boundary r via\n// a descending suffix sum of spans\
    \ ending at r-1. Older spans remain in inc[l].\n// Limit the visited l to the\
    \ true maximum length, which benefits the baseline.\ntemplate<class T> struct\
    \ Quadratic {\n    static constexpr T inf=std::numeric_limits<T>::max();\n   \
    \ const std::vector<I>& fee;\n    const std::vector<Span>& spans;\n    const int\
    \ n;\n    std::vector<std::vector<int>> ends;\n    Quadratic(const std::vector<I>&\
    \ f, const std::vector<Span>& s)\n        : fee(f), spans(s), n(int(f.size())),\
    \ ends(n) {\n        for (int i=0;i<int(spans.size());++i) ends[spans[i].last].push_back(i);\n\
    \    }\n    std::optional<W> solve(int lo,int hi,int groups) const {\n       \
    \ std::vector<T> dp(n+1,inf), next(n+1);\n        dp[0]=0;\n        for (int t=0;t<std::max(1,groups);++t)\
    \ {\n            std::vector<T> acc(n), column(n);\n            std::fill(next.begin(),next.end(),inf);\n\
    \            if (!groups) next[0]=0;\n            for (int r=1;r<=n;++r) {\n \
    \               T value=0,best=inf;\n                const int start=std::max(0,r-hi);\n\
    \                for (int idx:ends[r-1]) if (spans[idx].first>=start)\n      \
    \              column[spans[idx].first]+=spans[idx].weight;\n                for\
    \ (int l=r-1;l>=start;--l) {\n                    value+=column[l];\n        \
    \            acc[l]+=value;\n                    T past = groups ? dp[l] : next[l];\n\
    \                    if (r-l>=lo && past!=inf)\n                        best=std::min(best,past+T(fee[l])+acc[l]);\n\
    \                }\n                for (int idx:ends[r-1]) if (spans[idx].first>=start)\n\
    \                    column[spans[idx].first]=0;\n                next[r]=best;\n\
    \            }\n            dp.swap(next);\n        }\n        if (dp[n]==inf)\
    \ return std::nullopt;\n        return dp[n];\n    }\n};\n\nstatic W witness_cost(const\
    \ std::vector<int>& c,const std::vector<I>& fee,\n                      const\
    \ std::vector<Span>& s,int lo,int hi,int groups) {\n    const int n=int(fee.size());\n\
    \    if (c.empty() || c.front()!=0 || c.back()!=n) std::abort();\n    if (groups\
    \ && int(c.size())!=groups+1) std::abort();\n    std::vector<int> idx(n);\n  \
    \  W result=0;\n    for(int k=1;k<int(c.size());++k) {\n        const auto l=c[k-1],r=c[k];\n\
    \        if(l<0 || r>n || r-l<lo || r-l>hi) std::abort();\n        result+=fee[l];\n\
    \        for(int j=l;j<r;++j) idx[j]=k;\n    }\n    for(const auto& z:s) if(idx[z.first]==idx[z.last])\
    \ result+=z.weight;\n    return result;\n}\n\nstruct Data { std::vector<I> fee;\
    \ std::vector<Span> spans; };\nstatic Data make(int n,int m,bool sign,bool local)\
    \ {\n    Data d;\n    std::mt19937_64 rng(81261);\n    for(int i=0;i<n;++i) d.fee.push_back(I(rng()%61)-(sign?30:0));\n\
    \    for(int i=0;i<m;++i) {\n        const int a=rng()%n, b=local ? std::min(n-1,a+1+int(rng()%12))\
    \ : int(rng()%n);\n        d.spans.push_back({std::min(a,b),std::max(a,b),I(rng()%61)-(sign?30:0)});\n\
    \    }\n    return d;\n}\n\nusing Clock=std::chrono::steady_clock;\nstatic double\
    \ micros(Clock::time_point a,Clock::time_point b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\n\nstatic void bench(std::string_view kind,int n,int m,int\
    \ lo,int hi,int groups,bool sign,bool local) {\n    const auto d=make(n,m,sign,local);\n\
    \    const auto& f=d.fee;\n    const auto& s=d.spans;\n    {\n        const Plan\
    \ plan{std::span<const I>(f),std::span<const Span>(s)};\n        auto ans = groups\
    \ ? plan.exact_groups(groups,lo,hi,true) : plan.any_groups(lo,hi,true);\n    \
    \    auto ref = Quadratic<I>(f,s).solve(lo,hi,groups);\n        if (bool(ref)!=bool(ans)\
    \ || (ans && (*ref!=ans->cost || ans->cost!=witness_cost(ans->cuts,f,s,lo,hi,groups))))\
    \ {\n            std::cerr << \"case \" << kind << \" disagrees\\n\"; std::abort();\n\
    \        }\n    }\n    std::vector<double> a,b,c,ab,bc;\n    I checksum=0;\n\n\
    \    for(int trial=0;trial<5;++trial) {\n        std::optional<W> x,y;\n     \
    \   auto fast = [&] {\n            auto t0=Clock::now();\n            const Plan\
    \ plan{std::span<const I>(f),std::span<const Span>(s)};\n            auto t1=Clock::now();\n\
    \            auto ans=groups?plan.exact_groups(groups,lo,hi,false):plan.any_groups(lo,hi,false);\n\
    \            auto t2=Clock::now();\n            a.push_back(micros(t0,t1));b.push_back(micros(t1,t2));ab.push_back(micros(t0,t2));\n\
    \            if(ans) x=ans->cost;\n        };\n        auto slow = [&] {\n   \
    \         auto t0=Clock::now();\n            const Quadratic<I> base(f,s);\n \
    \           auto t1=Clock::now();\n            y=base.solve(lo,hi,groups);\n \
    \           auto t2=Clock::now();\n            c.push_back(micros(t1,t2));bc.push_back(micros(t0,t2));\n\
    \        };\n        if(trial&1) { slow();fast(); } else { fast();slow(); }\n\
    \        if (x!=y) std::abort();\n        if (x) checksum+=I(*x);\n    }\n   \
    \ std::cout<<kind<<\" | n=\"<<n<<\" m=\"<<m<<\" L=\"<<lo<<\" U=\"<<hi<<\" K=\"\
    <<groups\n        <<\" | quad total \"<<median(bc)<<\" us | fast build \"<<median(a)<<\"\
    \ us + solve \"<<median(b)\n        <<\" us = median total \"<<median(ab)<<\"\
    \ us | end-to-end \"<<median(bc)/median(ab)\n        <<\"x | checksum \"<<checksum<<'\\\
    n';\n}\n\nstatic void cross_check() {\n    std::mt19937_64 rng(0x24e8a55d2);\n\
    \    for (int trial=0;trial<1800;++trial) {\n        const int n=1+rng()%21, m=rng()%200,\
    \ lo=1+rng()%n, hi=lo+rng()%(n-lo+1);\n        const int groups=rng()%(n+2);\n\
    \        auto weight=[&]()->I {\n            if (trial%3) return int(rng()%101)-50;\n\
    \            const I e=I(rng()%61)-30;\n            if (rng()%3==0) return INT64_MIN+int(rng()%200);\n\
    \            if (rng()%3==0) return INT64_MAX-int(rng()%200);\n            return\
    \ e;\n        };\n        std::vector<I> fee(n); for (auto& x:fee) x=weight();\n\
    \        std::vector<Span> spans;\n        for (int i=0;i<m;++i) {\n         \
    \   const auto a=int(rng()%n), b=int(rng()%n);\n            spans.push_back({std::min(a,b),std::max(a,b),weight()});\n\
    \        }\n        const Plan plan{std::span<const I>(fee),std::span<const Span>(spans)};\n\
    \        const Quadratic<W> oracle(fee,spans);\n        auto x=oracle.solve(lo,hi,0);\n\
    \        auto y=plan.any_groups(lo,hi);\n        if (bool(x)!=bool(y) || (y &&\
    \ (*x!=y->cost ||\n                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,0))))\
    \ std::abort();\n        x=groups ? oracle.solve(lo,hi,groups) : std::nullopt;\n\
    \        y=plan.exact_groups(groups,lo,hi);\n        if (bool(x)!=bool(y) || (y\
    \ && (*x!=y->cost ||\n                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,groups))))\
    \ std::abort();\n    }\n    std::cout<<\"3600 independent signed and 128-bit endpoint\
    \ cases matched\\n\";\n}\nint main(int argc,char** argv) {\n    if (argc>1 &&\
    \ std::string_view(argv[1])==\"check\") { cross_check(); return 0; }\n    std::cout<<std::fixed<<std::setprecision(2);\n\
    \    bench(\"tiny/signed\",16,32,1,16,0,true,false);\n    bench(\"short segments\"\
    ,4096,8192,1,7,0,true,true);\n    bench(\"medium/positive\",1024,2048,1,1024,0,false,false);\n\
    \    bench(\"large/signed\",6144,12288,1,6144,0,true,false);\n    bench(\"dense/signed\"\
    ,512,131072,1,512,0,true,false);\n    bench(\"exact K\",2048,4096,1,2048,8,true,false);\n\
    }\n"
  code: "#include \"../fast/dp/InternalSpanPartition.hpp\"\n#include <algorithm>\n\
    #include <chrono>\n#include <cstdint>\n#include <cstdlib>\n#include <iomanip>\n\
    #include <iostream>\n#include <limits>\n#include <optional>\n#include <string>\n\
    #include <random>\n#include <span>\n#include <string_view>\n#include <vector>\n\
    \nusing Plan = eez::fast::InternalSpanPartition;\nusing Span = Plan::Span;\nusing\
    \ I = std::int64_t;\nusing W = __int128_t;\n\n\n// Independent DP. Materialize\
    \ all segment costs for ending boundary r via\n// a descending suffix sum of spans\
    \ ending at r-1. Older spans remain in inc[l].\n// Limit the visited l to the\
    \ true maximum length, which benefits the baseline.\ntemplate<class T> struct\
    \ Quadratic {\n    static constexpr T inf=std::numeric_limits<T>::max();\n   \
    \ const std::vector<I>& fee;\n    const std::vector<Span>& spans;\n    const int\
    \ n;\n    std::vector<std::vector<int>> ends;\n    Quadratic(const std::vector<I>&\
    \ f, const std::vector<Span>& s)\n        : fee(f), spans(s), n(int(f.size())),\
    \ ends(n) {\n        for (int i=0;i<int(spans.size());++i) ends[spans[i].last].push_back(i);\n\
    \    }\n    std::optional<W> solve(int lo,int hi,int groups) const {\n       \
    \ std::vector<T> dp(n+1,inf), next(n+1);\n        dp[0]=0;\n        for (int t=0;t<std::max(1,groups);++t)\
    \ {\n            std::vector<T> acc(n), column(n);\n            std::fill(next.begin(),next.end(),inf);\n\
    \            if (!groups) next[0]=0;\n            for (int r=1;r<=n;++r) {\n \
    \               T value=0,best=inf;\n                const int start=std::max(0,r-hi);\n\
    \                for (int idx:ends[r-1]) if (spans[idx].first>=start)\n      \
    \              column[spans[idx].first]+=spans[idx].weight;\n                for\
    \ (int l=r-1;l>=start;--l) {\n                    value+=column[l];\n        \
    \            acc[l]+=value;\n                    T past = groups ? dp[l] : next[l];\n\
    \                    if (r-l>=lo && past!=inf)\n                        best=std::min(best,past+T(fee[l])+acc[l]);\n\
    \                }\n                for (int idx:ends[r-1]) if (spans[idx].first>=start)\n\
    \                    column[spans[idx].first]=0;\n                next[r]=best;\n\
    \            }\n            dp.swap(next);\n        }\n        if (dp[n]==inf)\
    \ return std::nullopt;\n        return dp[n];\n    }\n};\n\nstatic W witness_cost(const\
    \ std::vector<int>& c,const std::vector<I>& fee,\n                      const\
    \ std::vector<Span>& s,int lo,int hi,int groups) {\n    const int n=int(fee.size());\n\
    \    if (c.empty() || c.front()!=0 || c.back()!=n) std::abort();\n    if (groups\
    \ && int(c.size())!=groups+1) std::abort();\n    std::vector<int> idx(n);\n  \
    \  W result=0;\n    for(int k=1;k<int(c.size());++k) {\n        const auto l=c[k-1],r=c[k];\n\
    \        if(l<0 || r>n || r-l<lo || r-l>hi) std::abort();\n        result+=fee[l];\n\
    \        for(int j=l;j<r;++j) idx[j]=k;\n    }\n    for(const auto& z:s) if(idx[z.first]==idx[z.last])\
    \ result+=z.weight;\n    return result;\n}\n\nstruct Data { std::vector<I> fee;\
    \ std::vector<Span> spans; };\nstatic Data make(int n,int m,bool sign,bool local)\
    \ {\n    Data d;\n    std::mt19937_64 rng(81261);\n    for(int i=0;i<n;++i) d.fee.push_back(I(rng()%61)-(sign?30:0));\n\
    \    for(int i=0;i<m;++i) {\n        const int a=rng()%n, b=local ? std::min(n-1,a+1+int(rng()%12))\
    \ : int(rng()%n);\n        d.spans.push_back({std::min(a,b),std::max(a,b),I(rng()%61)-(sign?30:0)});\n\
    \    }\n    return d;\n}\n\nusing Clock=std::chrono::steady_clock;\nstatic double\
    \ micros(Clock::time_point a,Clock::time_point b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\n\nstatic void bench(std::string_view kind,int n,int m,int\
    \ lo,int hi,int groups,bool sign,bool local) {\n    const auto d=make(n,m,sign,local);\n\
    \    const auto& f=d.fee;\n    const auto& s=d.spans;\n    {\n        const Plan\
    \ plan{std::span<const I>(f),std::span<const Span>(s)};\n        auto ans = groups\
    \ ? plan.exact_groups(groups,lo,hi,true) : plan.any_groups(lo,hi,true);\n    \
    \    auto ref = Quadratic<I>(f,s).solve(lo,hi,groups);\n        if (bool(ref)!=bool(ans)\
    \ || (ans && (*ref!=ans->cost || ans->cost!=witness_cost(ans->cuts,f,s,lo,hi,groups))))\
    \ {\n            std::cerr << \"case \" << kind << \" disagrees\\n\"; std::abort();\n\
    \        }\n    }\n    std::vector<double> a,b,c,ab,bc;\n    I checksum=0;\n\n\
    \    for(int trial=0;trial<5;++trial) {\n        std::optional<W> x,y;\n     \
    \   auto fast = [&] {\n            auto t0=Clock::now();\n            const Plan\
    \ plan{std::span<const I>(f),std::span<const Span>(s)};\n            auto t1=Clock::now();\n\
    \            auto ans=groups?plan.exact_groups(groups,lo,hi,false):plan.any_groups(lo,hi,false);\n\
    \            auto t2=Clock::now();\n            a.push_back(micros(t0,t1));b.push_back(micros(t1,t2));ab.push_back(micros(t0,t2));\n\
    \            if(ans) x=ans->cost;\n        };\n        auto slow = [&] {\n   \
    \         auto t0=Clock::now();\n            const Quadratic<I> base(f,s);\n \
    \           auto t1=Clock::now();\n            y=base.solve(lo,hi,groups);\n \
    \           auto t2=Clock::now();\n            c.push_back(micros(t1,t2));bc.push_back(micros(t0,t2));\n\
    \        };\n        if(trial&1) { slow();fast(); } else { fast();slow(); }\n\
    \        if (x!=y) std::abort();\n        if (x) checksum+=I(*x);\n    }\n   \
    \ std::cout<<kind<<\" | n=\"<<n<<\" m=\"<<m<<\" L=\"<<lo<<\" U=\"<<hi<<\" K=\"\
    <<groups\n        <<\" | quad total \"<<median(bc)<<\" us | fast build \"<<median(a)<<\"\
    \ us + solve \"<<median(b)\n        <<\" us = median total \"<<median(ab)<<\"\
    \ us | end-to-end \"<<median(bc)/median(ab)\n        <<\"x | checksum \"<<checksum<<'\\\
    n';\n}\n\nstatic void cross_check() {\n    std::mt19937_64 rng(0x24e8a55d2);\n\
    \    for (int trial=0;trial<1800;++trial) {\n        const int n=1+rng()%21, m=rng()%200,\
    \ lo=1+rng()%n, hi=lo+rng()%(n-lo+1);\n        const int groups=rng()%(n+2);\n\
    \        auto weight=[&]()->I {\n            if (trial%3) return int(rng()%101)-50;\n\
    \            const I e=I(rng()%61)-30;\n            if (rng()%3==0) return INT64_MIN+int(rng()%200);\n\
    \            if (rng()%3==0) return INT64_MAX-int(rng()%200);\n            return\
    \ e;\n        };\n        std::vector<I> fee(n); for (auto& x:fee) x=weight();\n\
    \        std::vector<Span> spans;\n        for (int i=0;i<m;++i) {\n         \
    \   const auto a=int(rng()%n), b=int(rng()%n);\n            spans.push_back({std::min(a,b),std::max(a,b),weight()});\n\
    \        }\n        const Plan plan{std::span<const I>(fee),std::span<const Span>(spans)};\n\
    \        const Quadratic<W> oracle(fee,spans);\n        auto x=oracle.solve(lo,hi,0);\n\
    \        auto y=plan.any_groups(lo,hi);\n        if (bool(x)!=bool(y) || (y &&\
    \ (*x!=y->cost ||\n                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,0))))\
    \ std::abort();\n        x=groups ? oracle.solve(lo,hi,groups) : std::nullopt;\n\
    \        y=plan.exact_groups(groups,lo,hi);\n        if (bool(x)!=bool(y) || (y\
    \ && (*x!=y->cost ||\n                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,groups))))\
    \ std::abort();\n    }\n    std::cout<<\"3600 independent signed and 128-bit endpoint\
    \ cases matched\\n\";\n}\nint main(int argc,char** argv) {\n    if (argc>1 &&\
    \ std::string_view(argv[1])==\"check\") { cross_check(); return 0; }\n    std::cout<<std::fixed<<std::setprecision(2);\n\
    \    bench(\"tiny/signed\",16,32,1,16,0,true,false);\n    bench(\"short segments\"\
    ,4096,8192,1,7,0,true,true);\n    bench(\"medium/positive\",1024,2048,1,1024,0,false,false);\n\
    \    bench(\"large/signed\",6144,12288,1,6144,0,true,false);\n    bench(\"dense/signed\"\
    ,512,131072,1,512,0,true,false);\n    bench(\"exact K\",2048,4096,1,2048,8,true,false);\n\
    }\n"
  dependsOn:
  - fast/dp/InternalSpanPartition.hpp
  isVerificationFile: false
  path: benchmarks/internal_span_partition.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/internal_span_partition.cpp
layout: document
redirect_from:
- /library/benchmarks/internal_span_partition.cpp
- /library/benchmarks/internal_span_partition.cpp.html
title: benchmarks/internal_span_partition.cpp
---
