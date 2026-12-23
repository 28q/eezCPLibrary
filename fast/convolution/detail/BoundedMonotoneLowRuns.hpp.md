---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowRuns.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneLowRuns.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\
    \ {\n\nusing u64 = std::uint64_t;\n\nstruct Statistics {\n    int pa=0,pb=0,groups_a=0,groups_b=0,unresolved=0;\n\
    \    u64 window_work=0,remaining_work=0,repair_queries=0;\n    int holes_a=0,holes_b=0;\n\
    \    u64 single_pairs=0,single_visits=0;\n    bool isolated=false;\n    u64 sparse_one_side_pairs=0;\n\
    };\n\ntemplate<class T> struct Run { int first,count; T value; };\ntemplate<class\
    \ T> struct HoleRun {\n    Run<T> stem;\n    std::vector<unsigned char> allowed;\n\
    };\ntemplate<class T> struct Plan {\n    int period=0;\n    T high{};\n    u64\
    \ work=0;\n    std::vector<Run<T>> runs;\n    std::vector<HoleRun<T>> holes;\n\
    };\n\ninline u64 next_sample(u64& x) {\n    x^=x<<13;\n    x^=x>>7;\n    x^=x<<17;\n\
    \    return x;\n}\n\ntemplate<class T>\nT pilot_cut(const std::vector<T>& x) {\n\
    \    constexpr int samples=512;\n    std::array<T,samples> v;\n    u64 rng=0x8a016443a1cd82cfULL;\n\
    \    for(T& e:v)e=x[next_sample(rng)%x.size()];\n    auto d=v.begin()+samples*9/10;\n\
    \    std::nth_element(v.begin(),d,v.end());\n    return *d/4;\n}\n\ninline int\
    \ exact_period(const std::vector<unsigned char>& a) {\n    std::vector<int> prefix(a.size());\n\
    \    for(int i=1;i<int(a.size());++i){\n        int j=prefix[i-1];\n        while(j&&a[i]!=a[j])j=prefix[j-1];\n\
    \        prefix[i]=j+int(a[i]==a[j]);\n    }\n    return int(a.size())-prefix.back();\n\
    }\n\n// Sampling is solely a dispatch hint. Any proposed positive period works.\n\
    template<bool Secondary=false>\ninline std::vector<int> proposed_periods(const\
    \ std::vector<unsigned char>& a,const std::vector<int>& low,int max_d) {\n   \
    \ if(const int d=exact_period(a);d<=max_d)return {d};\n    // A second probe keeps\
    \ exact periods at any accepted density, but\n    // does not scan for approximate\
    \ recurrence in broad flat noise.\n    if constexpr(Secondary)if(low.size()>a.size()/8)return\
    \ {};\n    max_d=std::min(max_d,8192);\n    if(max_d<2)return {};\n    constexpr\
    \ int cap=144;\n    const int size=int(a.size()),count=std::min(cap,int(low.size()));\n\
    \    std::array<int,cap> sample;\n    // Spread sampled low occurrences throughout\
    \ the entire sequence.\n    for(int i=0;i<count;++i)sample[i]=low[std::size_t(i)*(low.size()-1)/std::max(1,count-1)];\n\
    \    struct Candidate {int score,d;};\n    std::vector<Candidate> candidates;\n\
    \    for(int d=2;d<=max_d;++d){\n        int yes=0,total=0;\n        for(int j=0;j<count;++j){\n\
    \            const int p=sample[j];\n            if(p>=d){yes+=a[p-d];++total;}\n\
    \            if(p<size-d){yes+=a[p+d];++total;}\n        }\n        if(100*yes>=58*total)candidates.push_back({100000*yes/total,d});\n\
    \    }\n    std::sort(candidates.begin(),candidates.end(),[](auto x,auto y){\n\
    \        return x.score!=y.score?x.score>y.score:x.d<y.d;\n    });\n    std::vector<int>\
    \ result;\n    if(candidates.empty())return result;\n    int smallest=candidates[0].d;\n\
    \    for(const auto& c:candidates)\n        if(c.score+8000>=candidates[0].score)smallest=std::min(smallest,c.d);\n\
    \    result.push_back(smallest);\n    for(const auto& c:candidates){\n       \
    \ if(result.size()==8)break;\n        if(c.d!=smallest)result.push_back(c.d);\n\
    \    }\n    return result;\n}\n\ntemplate<class T>\nu64 window_work(const std::vector<T>&\
    \ a,const std::vector<int>& low,int d,int other){\n    u64 starts=0;\n    for(int\
    \ i:low)starts+=i<d||a[i-d]!=a[i];\n    return starts*u64(other)+(u64(low.size())-starts)*u64(d);\n\
    }\n\ntemplate<class T>\nPlan<T> canonical_plan(const std::vector<T>& a,const std::vector<int>&\
    \ low,int d,T high,u64 work){\n    const int n=int(a.size());\n    Plan<T> p;\n\
    \    p.period=d;p.high=high;p.work=work;\n    for(int i:low)if(i<d||a[i-d]!=a[i]){\n\
    \        int end=i;\n        while(end<n-d&&a[end+d]==a[i])end+=d;\n        p.runs.push_back({i,(end-i)/d+1,a[i]});\n\
    \    }\n    return p;\n}\n\n// Compress a strict majority of the identical low-value\
    \ positions of a\n// residue into one progression hull, while retaining an exact\
    \ hole mask.\ntemplate<class T>\nvoid fold_holes(const std::vector<T>& a,Plan<T>&\
    \ p,int other){\n    const int d=p.period;\n    if(p.runs.size()<4)return;\n \
    \   struct Pivot { T value{};int votes=0,count=0,runs=0,first=0,last=0;bool used=false;\
    \ };\n    std::vector<Pivot> majority(d);\n    for(const auto& s:p.runs){\n  \
    \      auto& m=majority[s.first%d];\n        if(!m.votes){m.value=s.value;m.votes=s.count;}\n\
    \        else if(m.value==s.value)m.votes+=s.count;\n        else if(m.votes>=s.count)m.votes-=s.count;\n\
    \        else{m.value=s.value;m.votes=s.count-m.votes;}\n    }\n    for(const\
    \ auto& s:p.runs){\n        auto& m=majority[s.first%d];\n        if(m.value!=s.value)continue;\n\
    \        if(!m.runs)m.first=s.first;\n        m.last=s.first+(s.count-1)*d;\n\
    \        m.count+=s.count;++m.runs;\n    }\n    for(auto& m:majority)if(m.runs>=4&&m.count>=32){\n\
    \        const int width=(m.last-m.first)/d+1;\n        if(3*u64(m.count)<2*u64(width))continue;\n\
    \        const u64 old=u64(m.runs)*other+u64(m.count-m.runs)*d;\n        const\
    \ u64 now=u64(other)+u64(width-1)*d;\n        if(old<=now)continue;\n        HoleRun<T>\
    \ saved{{m.first,width,m.value},std::vector<unsigned char>(width)};\n        for(int\
    \ j=0;j<width;++j)saved.allowed[j]=a[m.first+j*d]==m.value;\n        p.holes.push_back(std::move(saved));\n\
    \        m.used=true;p.work-=old-now;\n    }\n    if(p.holes.empty())return;\n\
    \    p.runs.erase(std::remove_if(p.runs.begin(),p.runs.end(),[&](const auto& s){\n\
    \        const auto& m=majority[s.first%d];return m.used&&s.value==m.value;\n\
    \    }),p.runs.end());\n}\n\ntemplate<bool Secondary=false,class T>\nstd::optional<Plan<T>>\
    \ make_plan(const std::vector<T>& a,int other,u64 max_work){\n    const int n=int(a.size()),max_d=std::min(65536,std::min(n,other)/8);\n\
    \    if(max_d<2)return {};\n    const T cut=pilot_cut(a);\n    T high=~T(0);\n\
    \    std::vector<unsigned char> mask(a.size());\n    std::vector<int> low;\n \
    \   for(int i=0;i<n;++i){\n        if((mask[i]=a[i]<=cut)!=0)low.push_back(i);\n\
    \        else high=std::min(high,a[i]);\n    }\n    // Do not spend time looking\
    \ for periodicity in broadly mixed residuals.\n    if(low.size()<16||low.size()>a.size()/3)return\
    \ {};\n    std::array<int,8> spread{};\n    for(const int i:low)++spread[u64(8)*i/n];\n\
    \    if(*std::min_element(spread.begin(),spread.end())<int(std::max<std::size_t>(1,low.size()/128)))return\
    \ {};\n    const auto periods=proposed_periods<Secondary>(mask,low,max_d);\n \
    \   std::optional<Plan<T>> best;\n    for(const int candidate:periods){\n    \
    \    const u64 cost=window_work(a,low,candidate,other);\n        if(cost>4*max_work)continue;\
    \ // Limit planning on dense nonperiodic noise.\n        auto plan=canonical_plan(a,low,candidate,high,cost);\n\
    \        fold_holes(a,plan,other);\n        if(plan.work<=max_work&&(!best||plan.work<best->work))best=std::move(plan);\n\
    \    }\n    return best;\n}\n\ninline std::vector<int> offsets(int size,int d){\n\
    \    std::vector<int> start(std::size_t(d)+1);\n    for(int r=0;r<d;++r)start[r+1]=start[r]+size/d+int(r<size%d);\n\
    \    return start;\n}\n\n// Argmin on contiguous slices of packed B. Prefix/suffix\
    \ minima per\n// fixed block plus a sparse table of block minima use O(M) words\
    \ here\n// (machine-word sized indices, fixed domain and block width).\ntemplate<class\
    \ T> class Blocks {\n    const std::vector<T>& values;\n    static constexpr int\
    \ width=16;\n    std::vector<int> prefix,suffix;\n    std::vector<std::vector<int>>\
    \ levels;\n    int pick(int a,int b)const{return values[a]<values[b]?a:b;}\npublic:\n\
    \    explicit Blocks(const std::vector<T>& v):values(v),prefix(v.size()),suffix(v.size()){\n\
    \        const int n=int(v.size()),nb=n/width+int(n%width!=0);\n        levels.emplace_back(nb);\n\
    \        for(int i=0;i<n;++i){\n            prefix[i]=i%width?pick(prefix[i-1],i):i;\n\
    \            levels[0][i/width]=prefix[i];\n        }\n        for(int i=n;i-->0;)suffix[i]=i==n-1||i%width==width-1?i:pick(i,suffix[i+1]);\n\
    \        for(int h=1;(unsigned(1)<<h)<=unsigned(nb);++h){\n            const int\
    \ step=1<<(h-1),size=nb-(step<<1)+1;\n            const auto& prev=levels.back();\n\
    \            std::vector<int> next(size);\n            for(int i=0;i<size;++i)next[i]=pick(prev[i],prev[i+step]);\n\
    \            levels.push_back(std::move(next));\n        }\n    }\n    int min_pos(int\
    \ l,int r)const{\n        assert(0<=l&&l<r&&r<=int(values.size()));\n        const\
    \ int first=l/width,last=(r-1)/width;\n        if(first==last){\n            int\
    \ answer=l;\n            for(int i=l+1;i<r;++i)answer=pick(answer,i);\n      \
    \      return answer;\n        }\n        int answer=pick(suffix[l],prefix[r-1]);\n\
    \        const int middle=last-first-1;\n        if(middle){\n            const\
    \ int level=int(std::bit_width(unsigned(middle)))-1;\n            answer=pick(answer,pick(levels[level][first+1],levels[level][last-(1<<level)]));\n\
    \        }\n        return answer;\n    }\n};\n\n// Exact products with the union\
    \ of constant runs and hole-masked\n// progression hulls. Residue rows are contiguous\
    \ during all updates.\ntemplate<bool SkipSingletons=false,class T>\nbool apply_runs(const\
    \ Plan<T>& plan,const std::vector<T>& b,std::vector<T>& answer,\n            \
    \    u64& repairs,u64 repair_cap){\n    const int d=plan.period,m=int(b.size()),len=int(answer.size());\n\
    \    bool long_run=!plan.holes.empty();\n    for(const auto& s:plan.runs)if(s.count==1){\n\
    \        if constexpr(!SkipSingletons){\n            T* dst=answer.data()+s.first;\n\
    \            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],T(s.value+b[j]));\n  \
    \      }\n    }else long_run=true;\n    if(!long_run)return true;\n    const auto\
    \ bi=offsets(m,d),ci=offsets(len,d);\n    std::vector<T> packed_b(b.size()),packed_c(answer.size(),~T(0));\n\
    \    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(bi[r]);k<std::size_t(bi[r+1]);j+=d,++k)packed_b[k]=b[j];\n\
    \    std::vector<int> queue(std::size_t(m/d)+1);\n    struct Part{int lo,hi,arg;};\n\
    \    std::vector<Part> pending;\n    std::optional<Blocks<T>> rmq;\n    if(!plan.holes.empty())rmq.emplace(packed_b);\n\
    \    const auto consume=[&]<bool HasHoles>(const Run<T>& s,const unsigned char*\
    \ allowed){\n        const int h=s.count,r0=s.first%d,q0=s.first/d;\n        for(int\
    \ r=0;r<d;++r){\n            const int n=bi[r+1]-bi[r];\n            if(!n)continue;\n\
    \            const int mod=r+r0,start=q0+int(mod>=d);\n            T* const dst=packed_c.data()+ci[mod>=d?mod-d:mod]+start;\n\
    \            const T* vals=packed_b.data()+bi[r];\n            int head=0,tail=0;\n\
    \            for(int k=0;k<n+(h-1);++k){\n                if(k<n){\n         \
    \           while(head!=tail&&vals[queue[tail-1]]>=vals[k])--tail;\n         \
    \           queue[tail++]=k;\n                }\n                if(queue[head]<=k-h)++head;\n\
    \                assert(head<tail);\n                const int j=queue[head];\n\
    \                const T score=T(s.value+vals[j]);\n                if(score>=dst[k])continue;\n\
    \                if constexpr(!HasHoles){\n                    dst[k]=score;continue;\n\
    \                }else if(allowed[k-j]){dst[k]=score;continue;}\n            \
    \    // The deque witness was a hole. Split out that point,\n                //\
    \ then repair only intervals that can still improve.\n                pending.clear();\n\
    \                const auto add=[&](int lo,int hi){\n                    if(lo>=hi)return\
    \ true;\n                    if(++repairs>repair_cap)return false;\n         \
    \           const int arg=rmq->min_pos(bi[r]+lo,bi[r]+hi)-bi[r];\n           \
    \         if(T(s.value+vals[arg])<dst[k])pending.push_back({lo,hi,arg});\n   \
    \                 return true;\n                };\n                const auto\
    \ split=[&](int lo,int hi,int arg){\n                    const auto before=pending.size();\n\
    \                    if(!add(lo,arg)||!add(arg+1,hi))return false;\n         \
    \           if(pending.size()==before+2&&vals[pending.back().arg]>vals[pending[before].arg])\n\
    \                        std::swap(pending.back(),pending[before]);\n        \
    \            return true;\n                };\n                if(!split(std::max(0,k-h+1),std::min(n,k+1),j))return\
    \ false;\n                while(!pending.empty()){\n                    const\
    \ auto part=pending.back();pending.pop_back();\n                    const T value=T(s.value+vals[part.arg]);\n\
    \                    if(value>=dst[k])continue;\n                    if(allowed[k-part.arg])dst[k]=value;\n\
    \                    else if(!split(part.lo,part.hi,part.arg))return false;\n\
    \                }\n            }\n        }\n        return true;\n    };\n \
    \   for(const auto& s:plan.runs)if(s.count>1&&!consume.template operator()<false>(s,nullptr))return\
    \ false;\n    for(const auto& s:plan.holes)if(!consume.template operator()<true>(s.stem,s.allowed.data()))return\
    \ false;\n    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(ci[r]);k<std::size_t(ci[r+1]);j+=d,++k)answer[j]=std::min(answer[j],packed_c[k]);\n\
    \    return true;\n}\n\n// After doing both non-singleton orientations, the only\
    \ missed low-low\n// pairs are singleton x singleton. Any remaining omitted pair\
    \ incident to\n// isolated low x must meet a high value on the other side.\ntemplate<class\
    \ T>\nvoid finish_isolated(const Plan<T>& pa,const Plan<T>& pb,const std::vector<T>&\
    \ a,\n                     const std::vector<T>& b,std::vector<T>& c,Statistics*\
    \ stats){\n    std::vector<const Run<T>*> as,bs;\n    for(const auto& s:pa.runs)if(s.count==1)as.push_back(&s);\n\
    \    for(const auto& s:pb.runs)if(s.count==1)bs.push_back(&s);\n    if(stats)stats->single_pairs=u64(as.size())*bs.size();\n\
    \    for(const auto* x:as)for(const auto* y:bs)\n        c[x->first+y->first]=std::min(c[x->first+y->first],T(x->value+y->value));\n\
    \n    const auto shifts=[&](const auto& singles,const std::vector<T>& opposite,T\
    \ high){\n        if(singles.empty())return;\n        const int n=int(opposite.size()),cap=n/4;\n\
    \        T low=~T(0);\n        for(const auto* s:singles)low=std::min(low,s->value);\n\
    \        const T floor=T(low+high);\n        std::vector<int> live;\n        live.reserve(std::min(65'536,cap));\n\
    \        for(int k=0;k<int(c.size());++k)if(c[k]>floor){\n            live.push_back(k);\n\
    \            if(int(live.size())>cap)break;\n        }\n        if(int(live.size())>cap){\n\
    \            if(stats)stats->single_visits+=u64(n)*singles.size();\n         \
    \   for(const auto* s:singles){\n                T* dst=c.data()+s->first;\n \
    \               for(int i=0;i<n;++i)dst[i]=std::min(dst[i],T(s->value+opposite[i]));\n\
    \            }\n        }else{\n            for(const auto* s:singles){\n    \
    \            auto it=std::lower_bound(live.begin(),live.end(),s->first);\n   \
    \             const int end=s->first+n;\n                if(stats){\n        \
    \            auto last=std::lower_bound(it,live.end(),end);\n                \
    \    stats->single_visits+=u64(last-it);\n                }\n                for(;it!=live.end()&&*it<end;++it){\n\
    \                    const int k=*it;\n                    c[k]=std::min(c[k],T(s->value+opposite[k-s->first]));\n\
    \                }\n            }\n        }\n    };\n    shifts(as,b,pb.high);\n\
    \    shifts(bs,a,pa.high);\n}\n\ntemplate<class T>\nstd::vector<T> certified_tail(const\
    \ std::vector<T>& a,const std::vector<T>& b,std::vector<T> c,\n              \
    \                T threshold,u64 tail_cap,Statistics* stats){\n    const int n=int(a.size()),m=int(b.size()),len=int(c.size());\n\
    \    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n\
    \        if(stats)++stats->unresolved;\n        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return\
    \ {};}\n    }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n\
    \    std::vector<T> reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With only one low cover, all\
    \ candidates at/below threshold must use a\n// covered index AND an other-side\
    \ value <=threshold-minimumCovered.\n// Exhaust this rectangle first when small.\
    \ An engaged empty vector means\n// the exact uncovered workload exceeded its\
    \ cap (do not try the deques);\n// nullopt just means sparse enumeration itself\
    \ was not suitable.\ntemplate<class T>\nstd::optional<std::vector<T>> sparse_one_side(\n\
    \        const std::vector<T>& a,const std::vector<T>& b,const Plan<T>& p,T other_floor,\n\
    \        u64 tail_cap,Statistics* stats){\n    const int len=int(a.size())+(int(b.size())-1);\n\
    \    u64 low_count=0;\n    T low_min=~T(0);\n    for(const auto& run:p.runs){low_count+=u64(run.count);low_min=std::min(low_min,run.value);}\n\
    \    for(const auto& run:p.holes){\n        low_count+=u64(std::count(run.allowed.begin(),run.allowed.end(),1));\n\
    \        low_min=std::min(low_min,run.stem.value);\n    }\n    assert(low_count>0);\n\
    \    const u64 eligible_cap=std::min<u64>(16'000'000,4*u64(len))/low_count;\n\
    \    if(!eligible_cap)return {};\n    const T threshold=T(p.high+other_floor),max_other=threshold-low_min;\n\
    \    std::vector<int> eligible;\n    eligible.reserve(std::min<u64>(64,eligible_cap));\n\
    \    for(int j=0;j<int(b.size());++j)if(b[j]<=max_other){\n        if(eligible.size()==eligible_cap)return\
    \ {};\n        eligible.push_back(j);\n    }\n    if(stats)stats->sparse_one_side_pairs=low_count*eligible.size();\n\
    \    std::vector<T> c(len,~T(0));\n    const auto cross=[&](int i,T weight){\n\
    \        for(int j:eligible){\n            const T score=T(weight+b[j]);\n   \
    \         if(score<=threshold)c[i+j]=std::min(c[i+j],score);\n        }\n    };\n\
    \    for(const auto& run:p.runs)for(int t=0;t<run.count;++t)\n        cross(run.first+t*p.period,run.value);\n\
    \    for(const auto& run:p.holes)for(int t=0;t<run.stem.count;++t)if(run.allowed[t])\n\
    \        cross(run.stem.first+t*p.period,run.stem.value);\n    return certified_tail(a,b,std::move(c),threshold,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> solve_with_plans(const std::vector<T>&\
    \ a,const std::vector<T>& b,\n                                const Plan<T>& pa,const\
    \ Plan<T>& pb,u64 tail_cap,\n                                Statistics* stats=nullptr){\n\
    \    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n    std::vector<T>\
    \ c(len,~T(0));\n    u64 repairs=0;\n    const u64 repair_cap=std::min<u64>(16'000'000,24*u64(len));\n\
    \    const auto count_isolated=[](const Plan<T>& p){\n        return std::count_if(p.runs.begin(),p.runs.end(),[](const\
    \ auto& s){return s.count==1;});\n    };\n    const bool defer=(!pa.holes.empty()||!pb.holes.empty())&&count_isolated(pa)+count_isolated(pb)>=24;\n\
    \    const bool ok=defer?\n        apply_runs<true>(pa,b,c,repairs,repair_cap)&&apply_runs<true>(pb,a,c,repairs,repair_cap):\n\
    \        apply_runs(pa,b,c,repairs,repair_cap)&&apply_runs(pb,a,c,repairs,repair_cap);\n\
    \    if(stats)stats->repair_queries=repairs;\n    if(!ok)return {};\n    if(defer){\n\
    \        if(stats)stats->isolated=true;\n        finish_isolated(pa,pb,a,b,c,stats);\n\
    \    }\n    // Any missed pair is high on BOTH operands, independent of the periods.\n\
    \    const T threshold=T(pa.high+pb.high);\n    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n        if(stats)++stats->unresolved;\n\
    \        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return {};}\n \
    \   }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n    std::vector<T>\
    \ reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With no periodic plan on this\
    \ side, optionally keep a very short\n// minimum-value support. Otherwise no values\
    \ are covered here, so the\n// true global minimum is the correct omitted-side\
    \ floor.\ntemplate<class T>\nPlan<T> sparse_or_empty(const std::vector<T>& a,int\
    \ other,u64 work){\n    const T min=*std::min_element(a.begin(),a.end());\n  \
    \  Plan<T> empty;\n    empty.high=min;\n    const u64 cap=std::min<u64>(48,work/u64(other));\n\
    \    if(!cap)return empty;\n    Plan<T> p;\n    p.period=1;\n    p.high=~T(0);\n\
    \    for(int i=0;i<int(a.size());++i){\n        if(a[i]!=min)p.high=std::min(p.high,a[i]);\n\
    \        else{\n            if(p.runs.size()==cap)return empty;\n            p.runs.push_back({i,1,min});\n\
    \        }\n    }\n    p.work=u64(other)*p.runs.size();\n    return p;\n}\n\n\
    // Cold exact one-sided continuation. Keep the original two-sided plan\n// construction\
    \ and its tight solve separate from these fallback choices.\ntemplate<bool Mirrored,class\
    \ T>\nstd::vector<T> solve_one_side(const std::vector<T>& patterned,const std::vector<T>&\
    \ arbitrary,\n                              const Plan<T>& p,u64 work,Statistics*\
    \ stats){\n    const int n=int(patterned.size()),m=int(arbitrary.size());\n  \
    \  const u64 tail_cap=std::min<u64>(16'000'000,14*(u64(n)+m-1));\n    const auto\
    \ other=sparse_or_empty(arbitrary,n,work-p.work);\n    if(stats){\n        stats->pa=Mirrored?other.period:p.period;\n\
    \        stats->pb=Mirrored?p.period:other.period;\n        stats->groups_a=int((Mirrored?other.runs:p.runs).size());\n\
    \        stats->groups_b=int((Mirrored?p.runs:other.runs).size());\n        stats->window_work=p.work+other.work;\n\
    \        stats->holes_a=int((Mirrored?other.holes:p.holes).size());\n        stats->holes_b=int((Mirrored?p.holes:other.holes).size());\n\
    \    }\n    if(!other.period)\n        if(auto result=sparse_one_side(patterned,arbitrary,p,other.high,tail_cap,stats))\n\
    \            return std::move(*result);\n    return solve_with_plans(patterned,arbitrary,p,other,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> product(const std::vector<T>& a,const std::vector<T>&\
    \ b,Statistics* stats=nullptr){\n    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n\
    \    if(std::min(n,m)<8192)return {};\n    const u64 max_work=std::min<u64>(260'000'000,512*u64(len));\n\
    \    const auto pa=make_plan(a,m,max_work);\n    if(!pa){\n        if(const auto\
    \ secondary=make_plan<true>(b,n,max_work))\n            return solve_one_side<true>(b,a,*secondary,max_work,stats);\n\
    \        return {};\n    }\n    const auto pb=make_plan(b,n,max_work-pa->work);\n\
    \    if(!pb)return solve_one_side<false>(a,b,*pa,max_work,stats);\n    if(stats){\n\
    \        stats->pa=pa->period;stats->pb=pb->period;\n        stats->groups_a=int(pa->runs.size());stats->groups_b=int(pb->runs.size());\n\
    \        stats->window_work=pa->work+pb->work;\n        stats->holes_a=int(pa->holes.size());stats->holes_b=int(pb->holes.size());\n\
    \    }\n    return solve_with_plans(a,b,*pa,*pb,std::min<u64>(16'000'000,14*u64(len)),stats);\n\
    }\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowRuns.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\
    \ {\n\nusing u64 = std::uint64_t;\n\nstruct Statistics {\n    int pa=0,pb=0,groups_a=0,groups_b=0,unresolved=0;\n\
    \    u64 window_work=0,remaining_work=0,repair_queries=0;\n    int holes_a=0,holes_b=0;\n\
    \    u64 single_pairs=0,single_visits=0;\n    bool isolated=false;\n    u64 sparse_one_side_pairs=0;\n\
    };\n\ntemplate<class T> struct Run { int first,count; T value; };\ntemplate<class\
    \ T> struct HoleRun {\n    Run<T> stem;\n    std::vector<unsigned char> allowed;\n\
    };\ntemplate<class T> struct Plan {\n    int period=0;\n    T high{};\n    u64\
    \ work=0;\n    std::vector<Run<T>> runs;\n    std::vector<HoleRun<T>> holes;\n\
    };\n\ninline u64 next_sample(u64& x) {\n    x^=x<<13;\n    x^=x>>7;\n    x^=x<<17;\n\
    \    return x;\n}\n\ntemplate<class T>\nT pilot_cut(const std::vector<T>& x) {\n\
    \    constexpr int samples=512;\n    std::array<T,samples> v;\n    u64 rng=0x8a016443a1cd82cfULL;\n\
    \    for(T& e:v)e=x[next_sample(rng)%x.size()];\n    auto d=v.begin()+samples*9/10;\n\
    \    std::nth_element(v.begin(),d,v.end());\n    return *d/4;\n}\n\ninline int\
    \ exact_period(const std::vector<unsigned char>& a) {\n    std::vector<int> prefix(a.size());\n\
    \    for(int i=1;i<int(a.size());++i){\n        int j=prefix[i-1];\n        while(j&&a[i]!=a[j])j=prefix[j-1];\n\
    \        prefix[i]=j+int(a[i]==a[j]);\n    }\n    return int(a.size())-prefix.back();\n\
    }\n\n// Sampling is solely a dispatch hint. Any proposed positive period works.\n\
    template<bool Secondary=false>\ninline std::vector<int> proposed_periods(const\
    \ std::vector<unsigned char>& a,const std::vector<int>& low,int max_d) {\n   \
    \ if(const int d=exact_period(a);d<=max_d)return {d};\n    // A second probe keeps\
    \ exact periods at any accepted density, but\n    // does not scan for approximate\
    \ recurrence in broad flat noise.\n    if constexpr(Secondary)if(low.size()>a.size()/8)return\
    \ {};\n    max_d=std::min(max_d,8192);\n    if(max_d<2)return {};\n    constexpr\
    \ int cap=144;\n    const int size=int(a.size()),count=std::min(cap,int(low.size()));\n\
    \    std::array<int,cap> sample;\n    // Spread sampled low occurrences throughout\
    \ the entire sequence.\n    for(int i=0;i<count;++i)sample[i]=low[std::size_t(i)*(low.size()-1)/std::max(1,count-1)];\n\
    \    struct Candidate {int score,d;};\n    std::vector<Candidate> candidates;\n\
    \    for(int d=2;d<=max_d;++d){\n        int yes=0,total=0;\n        for(int j=0;j<count;++j){\n\
    \            const int p=sample[j];\n            if(p>=d){yes+=a[p-d];++total;}\n\
    \            if(p<size-d){yes+=a[p+d];++total;}\n        }\n        if(100*yes>=58*total)candidates.push_back({100000*yes/total,d});\n\
    \    }\n    std::sort(candidates.begin(),candidates.end(),[](auto x,auto y){\n\
    \        return x.score!=y.score?x.score>y.score:x.d<y.d;\n    });\n    std::vector<int>\
    \ result;\n    if(candidates.empty())return result;\n    int smallest=candidates[0].d;\n\
    \    for(const auto& c:candidates)\n        if(c.score+8000>=candidates[0].score)smallest=std::min(smallest,c.d);\n\
    \    result.push_back(smallest);\n    for(const auto& c:candidates){\n       \
    \ if(result.size()==8)break;\n        if(c.d!=smallest)result.push_back(c.d);\n\
    \    }\n    return result;\n}\n\ntemplate<class T>\nu64 window_work(const std::vector<T>&\
    \ a,const std::vector<int>& low,int d,int other){\n    u64 starts=0;\n    for(int\
    \ i:low)starts+=i<d||a[i-d]!=a[i];\n    return starts*u64(other)+(u64(low.size())-starts)*u64(d);\n\
    }\n\ntemplate<class T>\nPlan<T> canonical_plan(const std::vector<T>& a,const std::vector<int>&\
    \ low,int d,T high,u64 work){\n    const int n=int(a.size());\n    Plan<T> p;\n\
    \    p.period=d;p.high=high;p.work=work;\n    for(int i:low)if(i<d||a[i-d]!=a[i]){\n\
    \        int end=i;\n        while(end<n-d&&a[end+d]==a[i])end+=d;\n        p.runs.push_back({i,(end-i)/d+1,a[i]});\n\
    \    }\n    return p;\n}\n\n// Compress a strict majority of the identical low-value\
    \ positions of a\n// residue into one progression hull, while retaining an exact\
    \ hole mask.\ntemplate<class T>\nvoid fold_holes(const std::vector<T>& a,Plan<T>&\
    \ p,int other){\n    const int d=p.period;\n    if(p.runs.size()<4)return;\n \
    \   struct Pivot { T value{};int votes=0,count=0,runs=0,first=0,last=0;bool used=false;\
    \ };\n    std::vector<Pivot> majority(d);\n    for(const auto& s:p.runs){\n  \
    \      auto& m=majority[s.first%d];\n        if(!m.votes){m.value=s.value;m.votes=s.count;}\n\
    \        else if(m.value==s.value)m.votes+=s.count;\n        else if(m.votes>=s.count)m.votes-=s.count;\n\
    \        else{m.value=s.value;m.votes=s.count-m.votes;}\n    }\n    for(const\
    \ auto& s:p.runs){\n        auto& m=majority[s.first%d];\n        if(m.value!=s.value)continue;\n\
    \        if(!m.runs)m.first=s.first;\n        m.last=s.first+(s.count-1)*d;\n\
    \        m.count+=s.count;++m.runs;\n    }\n    for(auto& m:majority)if(m.runs>=4&&m.count>=32){\n\
    \        const int width=(m.last-m.first)/d+1;\n        if(3*u64(m.count)<2*u64(width))continue;\n\
    \        const u64 old=u64(m.runs)*other+u64(m.count-m.runs)*d;\n        const\
    \ u64 now=u64(other)+u64(width-1)*d;\n        if(old<=now)continue;\n        HoleRun<T>\
    \ saved{{m.first,width,m.value},std::vector<unsigned char>(width)};\n        for(int\
    \ j=0;j<width;++j)saved.allowed[j]=a[m.first+j*d]==m.value;\n        p.holes.push_back(std::move(saved));\n\
    \        m.used=true;p.work-=old-now;\n    }\n    if(p.holes.empty())return;\n\
    \    p.runs.erase(std::remove_if(p.runs.begin(),p.runs.end(),[&](const auto& s){\n\
    \        const auto& m=majority[s.first%d];return m.used&&s.value==m.value;\n\
    \    }),p.runs.end());\n}\n\ntemplate<bool Secondary=false,class T>\nstd::optional<Plan<T>>\
    \ make_plan(const std::vector<T>& a,int other,u64 max_work){\n    const int n=int(a.size()),max_d=std::min(65536,std::min(n,other)/8);\n\
    \    if(max_d<2)return {};\n    const T cut=pilot_cut(a);\n    T high=~T(0);\n\
    \    std::vector<unsigned char> mask(a.size());\n    std::vector<int> low;\n \
    \   for(int i=0;i<n;++i){\n        if((mask[i]=a[i]<=cut)!=0)low.push_back(i);\n\
    \        else high=std::min(high,a[i]);\n    }\n    // Do not spend time looking\
    \ for periodicity in broadly mixed residuals.\n    if(low.size()<16||low.size()>a.size()/3)return\
    \ {};\n    std::array<int,8> spread{};\n    for(const int i:low)++spread[u64(8)*i/n];\n\
    \    if(*std::min_element(spread.begin(),spread.end())<int(std::max<std::size_t>(1,low.size()/128)))return\
    \ {};\n    const auto periods=proposed_periods<Secondary>(mask,low,max_d);\n \
    \   std::optional<Plan<T>> best;\n    for(const int candidate:periods){\n    \
    \    const u64 cost=window_work(a,low,candidate,other);\n        if(cost>4*max_work)continue;\
    \ // Limit planning on dense nonperiodic noise.\n        auto plan=canonical_plan(a,low,candidate,high,cost);\n\
    \        fold_holes(a,plan,other);\n        if(plan.work<=max_work&&(!best||plan.work<best->work))best=std::move(plan);\n\
    \    }\n    return best;\n}\n\ninline std::vector<int> offsets(int size,int d){\n\
    \    std::vector<int> start(std::size_t(d)+1);\n    for(int r=0;r<d;++r)start[r+1]=start[r]+size/d+int(r<size%d);\n\
    \    return start;\n}\n\n// Argmin on contiguous slices of packed B. Prefix/suffix\
    \ minima per\n// fixed block plus a sparse table of block minima use O(M) words\
    \ here\n// (machine-word sized indices, fixed domain and block width).\ntemplate<class\
    \ T> class Blocks {\n    const std::vector<T>& values;\n    static constexpr int\
    \ width=16;\n    std::vector<int> prefix,suffix;\n    std::vector<std::vector<int>>\
    \ levels;\n    int pick(int a,int b)const{return values[a]<values[b]?a:b;}\npublic:\n\
    \    explicit Blocks(const std::vector<T>& v):values(v),prefix(v.size()),suffix(v.size()){\n\
    \        const int n=int(v.size()),nb=n/width+int(n%width!=0);\n        levels.emplace_back(nb);\n\
    \        for(int i=0;i<n;++i){\n            prefix[i]=i%width?pick(prefix[i-1],i):i;\n\
    \            levels[0][i/width]=prefix[i];\n        }\n        for(int i=n;i-->0;)suffix[i]=i==n-1||i%width==width-1?i:pick(i,suffix[i+1]);\n\
    \        for(int h=1;(unsigned(1)<<h)<=unsigned(nb);++h){\n            const int\
    \ step=1<<(h-1),size=nb-(step<<1)+1;\n            const auto& prev=levels.back();\n\
    \            std::vector<int> next(size);\n            for(int i=0;i<size;++i)next[i]=pick(prev[i],prev[i+step]);\n\
    \            levels.push_back(std::move(next));\n        }\n    }\n    int min_pos(int\
    \ l,int r)const{\n        assert(0<=l&&l<r&&r<=int(values.size()));\n        const\
    \ int first=l/width,last=(r-1)/width;\n        if(first==last){\n            int\
    \ answer=l;\n            for(int i=l+1;i<r;++i)answer=pick(answer,i);\n      \
    \      return answer;\n        }\n        int answer=pick(suffix[l],prefix[r-1]);\n\
    \        const int middle=last-first-1;\n        if(middle){\n            const\
    \ int level=int(std::bit_width(unsigned(middle)))-1;\n            answer=pick(answer,pick(levels[level][first+1],levels[level][last-(1<<level)]));\n\
    \        }\n        return answer;\n    }\n};\n\n// Exact products with the union\
    \ of constant runs and hole-masked\n// progression hulls. Residue rows are contiguous\
    \ during all updates.\ntemplate<bool SkipSingletons=false,class T>\nbool apply_runs(const\
    \ Plan<T>& plan,const std::vector<T>& b,std::vector<T>& answer,\n            \
    \    u64& repairs,u64 repair_cap){\n    const int d=plan.period,m=int(b.size()),len=int(answer.size());\n\
    \    bool long_run=!plan.holes.empty();\n    for(const auto& s:plan.runs)if(s.count==1){\n\
    \        if constexpr(!SkipSingletons){\n            T* dst=answer.data()+s.first;\n\
    \            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],T(s.value+b[j]));\n  \
    \      }\n    }else long_run=true;\n    if(!long_run)return true;\n    const auto\
    \ bi=offsets(m,d),ci=offsets(len,d);\n    std::vector<T> packed_b(b.size()),packed_c(answer.size(),~T(0));\n\
    \    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(bi[r]);k<std::size_t(bi[r+1]);j+=d,++k)packed_b[k]=b[j];\n\
    \    std::vector<int> queue(std::size_t(m/d)+1);\n    struct Part{int lo,hi,arg;};\n\
    \    std::vector<Part> pending;\n    std::optional<Blocks<T>> rmq;\n    if(!plan.holes.empty())rmq.emplace(packed_b);\n\
    \    const auto consume=[&]<bool HasHoles>(const Run<T>& s,const unsigned char*\
    \ allowed){\n        const int h=s.count,r0=s.first%d,q0=s.first/d;\n        for(int\
    \ r=0;r<d;++r){\n            const int n=bi[r+1]-bi[r];\n            if(!n)continue;\n\
    \            const int mod=r+r0,start=q0+int(mod>=d);\n            T* const dst=packed_c.data()+ci[mod>=d?mod-d:mod]+start;\n\
    \            const T* vals=packed_b.data()+bi[r];\n            int head=0,tail=0;\n\
    \            for(int k=0;k<n+(h-1);++k){\n                if(k<n){\n         \
    \           while(head!=tail&&vals[queue[tail-1]]>=vals[k])--tail;\n         \
    \           queue[tail++]=k;\n                }\n                if(queue[head]<=k-h)++head;\n\
    \                assert(head<tail);\n                const int j=queue[head];\n\
    \                const T score=T(s.value+vals[j]);\n                if(score>=dst[k])continue;\n\
    \                if constexpr(!HasHoles){\n                    dst[k]=score;continue;\n\
    \                }else if(allowed[k-j]){dst[k]=score;continue;}\n            \
    \    // The deque witness was a hole. Split out that point,\n                //\
    \ then repair only intervals that can still improve.\n                pending.clear();\n\
    \                const auto add=[&](int lo,int hi){\n                    if(lo>=hi)return\
    \ true;\n                    if(++repairs>repair_cap)return false;\n         \
    \           const int arg=rmq->min_pos(bi[r]+lo,bi[r]+hi)-bi[r];\n           \
    \         if(T(s.value+vals[arg])<dst[k])pending.push_back({lo,hi,arg});\n   \
    \                 return true;\n                };\n                const auto\
    \ split=[&](int lo,int hi,int arg){\n                    const auto before=pending.size();\n\
    \                    if(!add(lo,arg)||!add(arg+1,hi))return false;\n         \
    \           if(pending.size()==before+2&&vals[pending.back().arg]>vals[pending[before].arg])\n\
    \                        std::swap(pending.back(),pending[before]);\n        \
    \            return true;\n                };\n                if(!split(std::max(0,k-h+1),std::min(n,k+1),j))return\
    \ false;\n                while(!pending.empty()){\n                    const\
    \ auto part=pending.back();pending.pop_back();\n                    const T value=T(s.value+vals[part.arg]);\n\
    \                    if(value>=dst[k])continue;\n                    if(allowed[k-part.arg])dst[k]=value;\n\
    \                    else if(!split(part.lo,part.hi,part.arg))return false;\n\
    \                }\n            }\n        }\n        return true;\n    };\n \
    \   for(const auto& s:plan.runs)if(s.count>1&&!consume.template operator()<false>(s,nullptr))return\
    \ false;\n    for(const auto& s:plan.holes)if(!consume.template operator()<true>(s.stem,s.allowed.data()))return\
    \ false;\n    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(ci[r]);k<std::size_t(ci[r+1]);j+=d,++k)answer[j]=std::min(answer[j],packed_c[k]);\n\
    \    return true;\n}\n\n// After doing both non-singleton orientations, the only\
    \ missed low-low\n// pairs are singleton x singleton. Any remaining omitted pair\
    \ incident to\n// isolated low x must meet a high value on the other side.\ntemplate<class\
    \ T>\nvoid finish_isolated(const Plan<T>& pa,const Plan<T>& pb,const std::vector<T>&\
    \ a,\n                     const std::vector<T>& b,std::vector<T>& c,Statistics*\
    \ stats){\n    std::vector<const Run<T>*> as,bs;\n    for(const auto& s:pa.runs)if(s.count==1)as.push_back(&s);\n\
    \    for(const auto& s:pb.runs)if(s.count==1)bs.push_back(&s);\n    if(stats)stats->single_pairs=u64(as.size())*bs.size();\n\
    \    for(const auto* x:as)for(const auto* y:bs)\n        c[x->first+y->first]=std::min(c[x->first+y->first],T(x->value+y->value));\n\
    \n    const auto shifts=[&](const auto& singles,const std::vector<T>& opposite,T\
    \ high){\n        if(singles.empty())return;\n        const int n=int(opposite.size()),cap=n/4;\n\
    \        T low=~T(0);\n        for(const auto* s:singles)low=std::min(low,s->value);\n\
    \        const T floor=T(low+high);\n        std::vector<int> live;\n        live.reserve(std::min(65'536,cap));\n\
    \        for(int k=0;k<int(c.size());++k)if(c[k]>floor){\n            live.push_back(k);\n\
    \            if(int(live.size())>cap)break;\n        }\n        if(int(live.size())>cap){\n\
    \            if(stats)stats->single_visits+=u64(n)*singles.size();\n         \
    \   for(const auto* s:singles){\n                T* dst=c.data()+s->first;\n \
    \               for(int i=0;i<n;++i)dst[i]=std::min(dst[i],T(s->value+opposite[i]));\n\
    \            }\n        }else{\n            for(const auto* s:singles){\n    \
    \            auto it=std::lower_bound(live.begin(),live.end(),s->first);\n   \
    \             const int end=s->first+n;\n                if(stats){\n        \
    \            auto last=std::lower_bound(it,live.end(),end);\n                \
    \    stats->single_visits+=u64(last-it);\n                }\n                for(;it!=live.end()&&*it<end;++it){\n\
    \                    const int k=*it;\n                    c[k]=std::min(c[k],T(s->value+opposite[k-s->first]));\n\
    \                }\n            }\n        }\n    };\n    shifts(as,b,pb.high);\n\
    \    shifts(bs,a,pa.high);\n}\n\ntemplate<class T>\nstd::vector<T> certified_tail(const\
    \ std::vector<T>& a,const std::vector<T>& b,std::vector<T> c,\n              \
    \                T threshold,u64 tail_cap,Statistics* stats){\n    const int n=int(a.size()),m=int(b.size()),len=int(c.size());\n\
    \    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n\
    \        if(stats)++stats->unresolved;\n        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return\
    \ {};}\n    }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n\
    \    std::vector<T> reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With only one low cover, all\
    \ candidates at/below threshold must use a\n// covered index AND an other-side\
    \ value <=threshold-minimumCovered.\n// Exhaust this rectangle first when small.\
    \ An engaged empty vector means\n// the exact uncovered workload exceeded its\
    \ cap (do not try the deques);\n// nullopt just means sparse enumeration itself\
    \ was not suitable.\ntemplate<class T>\nstd::optional<std::vector<T>> sparse_one_side(\n\
    \        const std::vector<T>& a,const std::vector<T>& b,const Plan<T>& p,T other_floor,\n\
    \        u64 tail_cap,Statistics* stats){\n    const int len=int(a.size())+(int(b.size())-1);\n\
    \    u64 low_count=0;\n    T low_min=~T(0);\n    for(const auto& run:p.runs){low_count+=u64(run.count);low_min=std::min(low_min,run.value);}\n\
    \    for(const auto& run:p.holes){\n        low_count+=u64(std::count(run.allowed.begin(),run.allowed.end(),1));\n\
    \        low_min=std::min(low_min,run.stem.value);\n    }\n    assert(low_count>0);\n\
    \    const u64 eligible_cap=std::min<u64>(16'000'000,4*u64(len))/low_count;\n\
    \    if(!eligible_cap)return {};\n    const T threshold=T(p.high+other_floor),max_other=threshold-low_min;\n\
    \    std::vector<int> eligible;\n    eligible.reserve(std::min<u64>(64,eligible_cap));\n\
    \    for(int j=0;j<int(b.size());++j)if(b[j]<=max_other){\n        if(eligible.size()==eligible_cap)return\
    \ {};\n        eligible.push_back(j);\n    }\n    if(stats)stats->sparse_one_side_pairs=low_count*eligible.size();\n\
    \    std::vector<T> c(len,~T(0));\n    const auto cross=[&](int i,T weight){\n\
    \        for(int j:eligible){\n            const T score=T(weight+b[j]);\n   \
    \         if(score<=threshold)c[i+j]=std::min(c[i+j],score);\n        }\n    };\n\
    \    for(const auto& run:p.runs)for(int t=0;t<run.count;++t)\n        cross(run.first+t*p.period,run.value);\n\
    \    for(const auto& run:p.holes)for(int t=0;t<run.stem.count;++t)if(run.allowed[t])\n\
    \        cross(run.stem.first+t*p.period,run.stem.value);\n    return certified_tail(a,b,std::move(c),threshold,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> solve_with_plans(const std::vector<T>&\
    \ a,const std::vector<T>& b,\n                                const Plan<T>& pa,const\
    \ Plan<T>& pb,u64 tail_cap,\n                                Statistics* stats=nullptr){\n\
    \    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n    std::vector<T>\
    \ c(len,~T(0));\n    u64 repairs=0;\n    const u64 repair_cap=std::min<u64>(16'000'000,24*u64(len));\n\
    \    const auto count_isolated=[](const Plan<T>& p){\n        return std::count_if(p.runs.begin(),p.runs.end(),[](const\
    \ auto& s){return s.count==1;});\n    };\n    const bool defer=(!pa.holes.empty()||!pb.holes.empty())&&count_isolated(pa)+count_isolated(pb)>=24;\n\
    \    const bool ok=defer?\n        apply_runs<true>(pa,b,c,repairs,repair_cap)&&apply_runs<true>(pb,a,c,repairs,repair_cap):\n\
    \        apply_runs(pa,b,c,repairs,repair_cap)&&apply_runs(pb,a,c,repairs,repair_cap);\n\
    \    if(stats)stats->repair_queries=repairs;\n    if(!ok)return {};\n    if(defer){\n\
    \        if(stats)stats->isolated=true;\n        finish_isolated(pa,pb,a,b,c,stats);\n\
    \    }\n    // Any missed pair is high on BOTH operands, independent of the periods.\n\
    \    const T threshold=T(pa.high+pb.high);\n    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n        if(stats)++stats->unresolved;\n\
    \        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return {};}\n \
    \   }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n    std::vector<T>\
    \ reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With no periodic plan on this\
    \ side, optionally keep a very short\n// minimum-value support. Otherwise no values\
    \ are covered here, so the\n// true global minimum is the correct omitted-side\
    \ floor.\ntemplate<class T>\nPlan<T> sparse_or_empty(const std::vector<T>& a,int\
    \ other,u64 work){\n    const T min=*std::min_element(a.begin(),a.end());\n  \
    \  Plan<T> empty;\n    empty.high=min;\n    const u64 cap=std::min<u64>(48,work/u64(other));\n\
    \    if(!cap)return empty;\n    Plan<T> p;\n    p.period=1;\n    p.high=~T(0);\n\
    \    for(int i=0;i<int(a.size());++i){\n        if(a[i]!=min)p.high=std::min(p.high,a[i]);\n\
    \        else{\n            if(p.runs.size()==cap)return empty;\n            p.runs.push_back({i,1,min});\n\
    \        }\n    }\n    p.work=u64(other)*p.runs.size();\n    return p;\n}\n\n\
    // Cold exact one-sided continuation. Keep the original two-sided plan\n// construction\
    \ and its tight solve separate from these fallback choices.\ntemplate<bool Mirrored,class\
    \ T>\nstd::vector<T> solve_one_side(const std::vector<T>& patterned,const std::vector<T>&\
    \ arbitrary,\n                              const Plan<T>& p,u64 work,Statistics*\
    \ stats){\n    const int n=int(patterned.size()),m=int(arbitrary.size());\n  \
    \  const u64 tail_cap=std::min<u64>(16'000'000,14*(u64(n)+m-1));\n    const auto\
    \ other=sparse_or_empty(arbitrary,n,work-p.work);\n    if(stats){\n        stats->pa=Mirrored?other.period:p.period;\n\
    \        stats->pb=Mirrored?p.period:other.period;\n        stats->groups_a=int((Mirrored?other.runs:p.runs).size());\n\
    \        stats->groups_b=int((Mirrored?p.runs:other.runs).size());\n        stats->window_work=p.work+other.work;\n\
    \        stats->holes_a=int((Mirrored?other.holes:p.holes).size());\n        stats->holes_b=int((Mirrored?p.holes:other.holes).size());\n\
    \    }\n    if(!other.period)\n        if(auto result=sparse_one_side(patterned,arbitrary,p,other.high,tail_cap,stats))\n\
    \            return std::move(*result);\n    return solve_with_plans(patterned,arbitrary,p,other,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> product(const std::vector<T>& a,const std::vector<T>&\
    \ b,Statistics* stats=nullptr){\n    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n\
    \    if(std::min(n,m)<8192)return {};\n    const u64 max_work=std::min<u64>(260'000'000,512*u64(len));\n\
    \    const auto pa=make_plan(a,m,max_work);\n    if(!pa){\n        if(const auto\
    \ secondary=make_plan<true>(b,n,max_work))\n            return solve_one_side<true>(b,a,*secondary,max_work,stats);\n\
    \        return {};\n    }\n    const auto pb=make_plan(b,n,max_work-pa->work);\n\
    \    if(!pb)return solve_one_side<false>(a,b,*pa,max_work,stats);\n    if(stats){\n\
    \        stats->pa=pa->period;stats->pb=pb->period;\n        stats->groups_a=int(pa->runs.size());stats->groups_b=int(pb->runs.size());\n\
    \        stats->window_work=pa->work+pb->work;\n        stats->holes_a=int(pa->holes.size());stats->holes_b=int(pb->holes.size());\n\
    \    }\n    return solve_with_plans(a,b,*pa,*pb,std::min<u64>(16'000'000,14*u64(len)),stats);\n\
    }\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneLowRuns.hpp
  requiredBy:
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_packed_search.cpp
  timestamp: '2026-12-23 03:03:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneLowRuns.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneLowRuns.hpp
- /library/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html
title: fast/convolution/detail/BoundedMonotoneLowRuns.hpp
---
