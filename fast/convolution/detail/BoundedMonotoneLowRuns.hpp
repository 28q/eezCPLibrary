#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowRuns.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs {

using u64 = std::uint64_t;

struct Statistics {
    int pa=0,pb=0,groups_a=0,groups_b=0,unresolved=0;
    u64 window_work=0,remaining_work=0,repair_queries=0;
    int holes_a=0,holes_b=0;
    u64 single_pairs=0,single_visits=0;
    bool isolated=false;
    u64 sparse_one_side_pairs=0;
};

template<class T> struct Run { int first,count; T value; };
template<class T> struct HoleRun {
    Run<T> stem;
    std::vector<unsigned char> allowed;
};
template<class T> struct Plan {
    int period=0;
    T high{};
    u64 work=0;
    std::vector<Run<T>> runs;
    std::vector<HoleRun<T>> holes;
};

inline u64 next_sample(u64& x) {
    x^=x<<13;
    x^=x>>7;
    x^=x<<17;
    return x;
}

template<class T>
T pilot_cut(const std::vector<T>& x) {
    constexpr int samples=512;
    std::array<T,samples> v;
    u64 rng=0x8a016443a1cd82cfULL;
    for(T& e:v)e=x[next_sample(rng)%x.size()];
    auto d=v.begin()+samples*9/10;
    std::nth_element(v.begin(),d,v.end());
    return *d/4;
}

inline int exact_period(const std::vector<unsigned char>& a) {
    std::vector<int> prefix(a.size());
    for(int i=1;i<int(a.size());++i){
        int j=prefix[i-1];
        while(j&&a[i]!=a[j])j=prefix[j-1];
        prefix[i]=j+int(a[i]==a[j]);
    }
    return int(a.size())-prefix.back();
}

// Sampling is solely a dispatch hint. Any proposed positive period works.
template<bool Secondary=false>
inline std::vector<int> proposed_periods(const std::vector<unsigned char>& a,const std::vector<int>& low,int max_d) {
    if(const int d=exact_period(a);d<=max_d)return {d};
    // A second probe keeps exact periods at any accepted density, but
    // does not scan for approximate recurrence in broad flat noise.
    if constexpr(Secondary)if(low.size()>a.size()/8)return {};
    max_d=std::min(max_d,8192);
    if(max_d<2)return {};
    constexpr int cap=144;
    const int size=int(a.size()),count=std::min(cap,int(low.size()));
    std::array<int,cap> sample;
    // Spread sampled low occurrences throughout the entire sequence.
    for(int i=0;i<count;++i)sample[i]=low[std::size_t(i)*(low.size()-1)/std::max(1,count-1)];
    struct Candidate {int score,d;};
    std::vector<Candidate> candidates;
    for(int d=2;d<=max_d;++d){
        int yes=0,total=0;
        for(int j=0;j<count;++j){
            const int p=sample[j];
            if(p>=d){yes+=a[p-d];++total;}
            if(p<size-d){yes+=a[p+d];++total;}
        }
        if(100*yes>=58*total)candidates.push_back({100000*yes/total,d});
    }
    std::sort(candidates.begin(),candidates.end(),[](auto x,auto y){
        return x.score!=y.score?x.score>y.score:x.d<y.d;
    });
    std::vector<int> result;
    if(candidates.empty())return result;
    int smallest=candidates[0].d;
    for(const auto& c:candidates)
        if(c.score+8000>=candidates[0].score)smallest=std::min(smallest,c.d);
    result.push_back(smallest);
    for(const auto& c:candidates){
        if(result.size()==8)break;
        if(c.d!=smallest)result.push_back(c.d);
    }
    return result;
}

template<class T>
u64 window_work(const std::vector<T>& a,const std::vector<int>& low,int d,int other){
    u64 starts=0;
    for(int i:low)starts+=i<d||a[i-d]!=a[i];
    return starts*u64(other)+(u64(low.size())-starts)*u64(d);
}

template<class T>
Plan<T> canonical_plan(const std::vector<T>& a,const std::vector<int>& low,int d,T high,u64 work){
    const int n=int(a.size());
    Plan<T> p;
    p.period=d;p.high=high;p.work=work;
    for(int i:low)if(i<d||a[i-d]!=a[i]){
        int end=i;
        while(end<n-d&&a[end+d]==a[i])end+=d;
        p.runs.push_back({i,(end-i)/d+1,a[i]});
    }
    return p;
}

// Compress a strict majority of the identical low-value positions of a
// residue into one progression hull, while retaining an exact hole mask.
template<class T>
void fold_holes(const std::vector<T>& a,Plan<T>& p,int other){
    const int d=p.period;
    if(p.runs.size()<4)return;
    struct Pivot { T value{};int votes=0,count=0,runs=0,first=0,last=0;bool used=false; };
    std::vector<Pivot> majority(d);
    for(const auto& s:p.runs){
        auto& m=majority[s.first%d];
        if(!m.votes){m.value=s.value;m.votes=s.count;}
        else if(m.value==s.value)m.votes+=s.count;
        else if(m.votes>=s.count)m.votes-=s.count;
        else{m.value=s.value;m.votes=s.count-m.votes;}
    }
    for(const auto& s:p.runs){
        auto& m=majority[s.first%d];
        if(m.value!=s.value)continue;
        if(!m.runs)m.first=s.first;
        m.last=s.first+(s.count-1)*d;
        m.count+=s.count;++m.runs;
    }
    for(auto& m:majority)if(m.runs>=4&&m.count>=32){
        const int width=(m.last-m.first)/d+1;
        if(3*u64(m.count)<2*u64(width))continue;
        const u64 old=u64(m.runs)*other+u64(m.count-m.runs)*d;
        const u64 now=u64(other)+u64(width-1)*d;
        if(old<=now)continue;
        HoleRun<T> saved{{m.first,width,m.value},std::vector<unsigned char>(width)};
        for(int j=0;j<width;++j)saved.allowed[j]=a[m.first+j*d]==m.value;
        p.holes.push_back(std::move(saved));
        m.used=true;p.work-=old-now;
    }
    if(p.holes.empty())return;
    p.runs.erase(std::remove_if(p.runs.begin(),p.runs.end(),[&](const auto& s){
        const auto& m=majority[s.first%d];return m.used&&s.value==m.value;
    }),p.runs.end());
}

template<bool Secondary=false,class T>
std::optional<Plan<T>> make_plan(const std::vector<T>& a,int other,u64 max_work){
    const int n=int(a.size()),max_d=std::min(65536,std::min(n,other)/8);
    if(max_d<2)return {};
    const T cut=pilot_cut(a);
    T high=~T(0);
    std::vector<unsigned char> mask(a.size());
    std::vector<int> low;
    for(int i=0;i<n;++i){
        if((mask[i]=a[i]<=cut)!=0)low.push_back(i);
        else high=std::min(high,a[i]);
    }
    // Do not spend time looking for periodicity in broadly mixed residuals.
    if(low.size()<16||low.size()>a.size()/3)return {};
    std::array<int,8> spread{};
    for(const int i:low)++spread[u64(8)*i/n];
    if(*std::min_element(spread.begin(),spread.end())<int(std::max<std::size_t>(1,low.size()/128)))return {};
    const auto periods=proposed_periods<Secondary>(mask,low,max_d);
    std::optional<Plan<T>> best;
    for(const int candidate:periods){
        const u64 cost=window_work(a,low,candidate,other);
        if(cost>4*max_work)continue; // Limit planning on dense nonperiodic noise.
        auto plan=canonical_plan(a,low,candidate,high,cost);
        fold_holes(a,plan,other);
        if(plan.work<=max_work&&(!best||plan.work<best->work))best=std::move(plan);
    }
    return best;
}

inline std::vector<int> offsets(int size,int d){
    std::vector<int> start(std::size_t(d)+1);
    for(int r=0;r<d;++r)start[r+1]=start[r]+size/d+int(r<size%d);
    return start;
}

// Argmin on contiguous slices of packed B. Prefix/suffix minima per
// fixed block plus a sparse table of block minima use O(M) words here
// (machine-word sized indices, fixed domain and block width).
template<class T> class Blocks {
    const std::vector<T>& values;
    static constexpr int width=16;
    std::vector<int> prefix,suffix;
    std::vector<std::vector<int>> levels;
    int pick(int a,int b)const{return values[a]<values[b]?a:b;}
public:
    explicit Blocks(const std::vector<T>& v):values(v),prefix(v.size()),suffix(v.size()){
        const int n=int(v.size()),nb=n/width+int(n%width!=0);
        levels.emplace_back(nb);
        for(int i=0;i<n;++i){
            prefix[i]=i%width?pick(prefix[i-1],i):i;
            levels[0][i/width]=prefix[i];
        }
        for(int i=n;i-->0;)suffix[i]=i==n-1||i%width==width-1?i:pick(i,suffix[i+1]);
        for(int h=1;(unsigned(1)<<h)<=unsigned(nb);++h){
            const int step=1<<(h-1),size=nb-(step<<1)+1;
            const auto& prev=levels.back();
            std::vector<int> next(size);
            for(int i=0;i<size;++i)next[i]=pick(prev[i],prev[i+step]);
            levels.push_back(std::move(next));
        }
    }
    int min_pos(int l,int r)const{
        assert(0<=l&&l<r&&r<=int(values.size()));
        const int first=l/width,last=(r-1)/width;
        if(first==last){
            int answer=l;
            for(int i=l+1;i<r;++i)answer=pick(answer,i);
            return answer;
        }
        int answer=pick(suffix[l],prefix[r-1]);
        const int middle=last-first-1;
        if(middle){
            const int level=int(std::bit_width(unsigned(middle)))-1;
            answer=pick(answer,pick(levels[level][first+1],levels[level][last-(1<<level)]));
        }
        return answer;
    }
};

// Exact products with the union of constant runs and hole-masked
// progression hulls. Residue rows are contiguous during all updates.
template<bool SkipSingletons=false,class T>
bool apply_runs(const Plan<T>& plan,const std::vector<T>& b,std::vector<T>& answer,
                u64& repairs,u64 repair_cap){
    const int d=plan.period,m=int(b.size()),len=int(answer.size());
    bool long_run=!plan.holes.empty();
    for(const auto& s:plan.runs)if(s.count==1){
        if constexpr(!SkipSingletons){
            T* dst=answer.data()+s.first;
            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],T(s.value+b[j]));
        }
    }else long_run=true;
    if(!long_run)return true;
    const auto bi=offsets(m,d),ci=offsets(len,d);
    std::vector<T> packed_b(b.size()),packed_c(answer.size(),~T(0));
    for(int r=0;r<d;++r)
        for(std::size_t j=std::size_t(r),k=std::size_t(bi[r]);k<std::size_t(bi[r+1]);j+=d,++k)packed_b[k]=b[j];
    std::vector<int> queue(std::size_t(m/d)+1);
    struct Part{int lo,hi,arg;};
    std::vector<Part> pending;
    std::optional<Blocks<T>> rmq;
    if(!plan.holes.empty())rmq.emplace(packed_b);
    const auto consume=[&]<bool HasHoles>(const Run<T>& s,const unsigned char* allowed){
        const int h=s.count,r0=s.first%d,q0=s.first/d;
        for(int r=0;r<d;++r){
            const int n=bi[r+1]-bi[r];
            if(!n)continue;
            const int mod=r+r0,start=q0+int(mod>=d);
            T* const dst=packed_c.data()+ci[mod>=d?mod-d:mod]+start;
            const T* vals=packed_b.data()+bi[r];
            int head=0,tail=0;
            for(int k=0;k<n+(h-1);++k){
                if(k<n){
                    while(head!=tail&&vals[queue[tail-1]]>=vals[k])--tail;
                    queue[tail++]=k;
                }
                if(queue[head]<=k-h)++head;
                assert(head<tail);
                const int j=queue[head];
                const T score=T(s.value+vals[j]);
                if(score>=dst[k])continue;
                if constexpr(!HasHoles){
                    dst[k]=score;continue;
                }else if(allowed[k-j]){dst[k]=score;continue;}
                // The deque witness was a hole. Split out that point,
                // then repair only intervals that can still improve.
                pending.clear();
                const auto add=[&](int lo,int hi){
                    if(lo>=hi)return true;
                    if(++repairs>repair_cap)return false;
                    const int arg=rmq->min_pos(bi[r]+lo,bi[r]+hi)-bi[r];
                    if(T(s.value+vals[arg])<dst[k])pending.push_back({lo,hi,arg});
                    return true;
                };
                const auto split=[&](int lo,int hi,int arg){
                    const auto before=pending.size();
                    if(!add(lo,arg)||!add(arg+1,hi))return false;
                    if(pending.size()==before+2&&vals[pending.back().arg]>vals[pending[before].arg])
                        std::swap(pending.back(),pending[before]);
                    return true;
                };
                if(!split(std::max(0,k-h+1),std::min(n,k+1),j))return false;
                while(!pending.empty()){
                    const auto part=pending.back();pending.pop_back();
                    const T value=T(s.value+vals[part.arg]);
                    if(value>=dst[k])continue;
                    if(allowed[k-part.arg])dst[k]=value;
                    else if(!split(part.lo,part.hi,part.arg))return false;
                }
            }
        }
        return true;
    };
    for(const auto& s:plan.runs)if(s.count>1&&!consume.template operator()<false>(s,nullptr))return false;
    for(const auto& s:plan.holes)if(!consume.template operator()<true>(s.stem,s.allowed.data()))return false;
    for(int r=0;r<d;++r)
        for(std::size_t j=std::size_t(r),k=std::size_t(ci[r]);k<std::size_t(ci[r+1]);j+=d,++k)answer[j]=std::min(answer[j],packed_c[k]);
    return true;
}

// After doing both non-singleton orientations, the only missed low-low
// pairs are singleton x singleton. Any remaining omitted pair incident to
// isolated low x must meet a high value on the other side.
template<class T>
void finish_isolated(const Plan<T>& pa,const Plan<T>& pb,const std::vector<T>& a,
                     const std::vector<T>& b,std::vector<T>& c,Statistics* stats){
    std::vector<const Run<T>*> as,bs;
    for(const auto& s:pa.runs)if(s.count==1)as.push_back(&s);
    for(const auto& s:pb.runs)if(s.count==1)bs.push_back(&s);
    if(stats)stats->single_pairs=u64(as.size())*bs.size();
    for(const auto* x:as)for(const auto* y:bs)
        c[x->first+y->first]=std::min(c[x->first+y->first],T(x->value+y->value));

    const auto shifts=[&](const auto& singles,const std::vector<T>& opposite,T high){
        if(singles.empty())return;
        const int n=int(opposite.size()),cap=n/4;
        T low=~T(0);
        for(const auto* s:singles)low=std::min(low,s->value);
        const T floor=T(low+high);
        std::vector<int> live;
        live.reserve(std::min(65'536,cap));
        for(int k=0;k<int(c.size());++k)if(c[k]>floor){
            live.push_back(k);
            if(int(live.size())>cap)break;
        }
        if(int(live.size())>cap){
            if(stats)stats->single_visits+=u64(n)*singles.size();
            for(const auto* s:singles){
                T* dst=c.data()+s->first;
                for(int i=0;i<n;++i)dst[i]=std::min(dst[i],T(s->value+opposite[i]));
            }
        }else{
            for(const auto* s:singles){
                auto it=std::lower_bound(live.begin(),live.end(),s->first);
                const int end=s->first+n;
                if(stats){
                    auto last=std::lower_bound(it,live.end(),end);
                    stats->single_visits+=u64(last-it);
                }
                for(;it!=live.end()&&*it<end;++it){
                    const int k=*it;
                    c[k]=std::min(c[k],T(s->value+opposite[k-s->first]));
                }
            }
        }
    };
    shifts(as,b,pb.high);
    shifts(bs,a,pa.high);
}

template<class T>
std::vector<T> certified_tail(const std::vector<T>& a,const std::vector<T>& b,std::vector<T> c,
                              T threshold,u64 tail_cap,Statistics* stats){
    const int n=int(a.size()),m=int(b.size()),len=int(c.size());
    u64 tail=0;
    for(int k=0;k<len;++k)if(c[k]>threshold){
        tail+=std::min(n,k+1)-std::max(0,k+1-m);
        if(stats)++stats->unresolved;
        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return {};}
    }
    if(stats)stats->remaining_work=tail;
    if(!tail)return c;
    std::vector<T> reversed(b.rbegin(),b.rend());
    for(int k=0;k<len;++k)if(c[k]>threshold){
        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;
        T score=c[k];
        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));
        c[k]=score;
    }
    return c;
}

// With only one low cover, all candidates at/below threshold must use a
// covered index AND an other-side value <=threshold-minimumCovered.
// Exhaust this rectangle first when small. An engaged empty vector means
// the exact uncovered workload exceeded its cap (do not try the deques);
// nullopt just means sparse enumeration itself was not suitable.
template<class T>
std::optional<std::vector<T>> sparse_one_side(
        const std::vector<T>& a,const std::vector<T>& b,const Plan<T>& p,T other_floor,
        u64 tail_cap,Statistics* stats){
    const int len=int(a.size())+(int(b.size())-1);
    u64 low_count=0;
    T low_min=~T(0);
    for(const auto& run:p.runs){low_count+=u64(run.count);low_min=std::min(low_min,run.value);}
    for(const auto& run:p.holes){
        low_count+=u64(std::count(run.allowed.begin(),run.allowed.end(),1));
        low_min=std::min(low_min,run.stem.value);
    }
    assert(low_count>0);
    const u64 eligible_cap=std::min<u64>(16'000'000,4*u64(len))/low_count;
    if(!eligible_cap)return {};
    const T threshold=T(p.high+other_floor),max_other=threshold-low_min;
    std::vector<int> eligible;
    eligible.reserve(std::min<u64>(64,eligible_cap));
    for(int j=0;j<int(b.size());++j)if(b[j]<=max_other){
        if(eligible.size()==eligible_cap)return {};
        eligible.push_back(j);
    }
    if(stats)stats->sparse_one_side_pairs=low_count*eligible.size();
    std::vector<T> c(len,~T(0));
    const auto cross=[&](int i,T weight){
        for(int j:eligible){
            const T score=T(weight+b[j]);
            if(score<=threshold)c[i+j]=std::min(c[i+j],score);
        }
    };
    for(const auto& run:p.runs)for(int t=0;t<run.count;++t)
        cross(run.first+t*p.period,run.value);
    for(const auto& run:p.holes)for(int t=0;t<run.stem.count;++t)if(run.allowed[t])
        cross(run.stem.first+t*p.period,run.stem.value);
    return certified_tail(a,b,std::move(c),threshold,tail_cap,stats);
}

template<class T>
std::vector<T> solve_with_plans(const std::vector<T>& a,const std::vector<T>& b,
                                const Plan<T>& pa,const Plan<T>& pb,u64 tail_cap,
                                Statistics* stats=nullptr){
    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);
    std::vector<T> c(len,~T(0));
    u64 repairs=0;
    const u64 repair_cap=std::min<u64>(16'000'000,24*u64(len));
    const auto count_isolated=[](const Plan<T>& p){
        return std::count_if(p.runs.begin(),p.runs.end(),[](const auto& s){return s.count==1;});
    };
    const bool defer=(!pa.holes.empty()||!pb.holes.empty())&&count_isolated(pa)+count_isolated(pb)>=24;
    const bool ok=defer?
        apply_runs<true>(pa,b,c,repairs,repair_cap)&&apply_runs<true>(pb,a,c,repairs,repair_cap):
        apply_runs(pa,b,c,repairs,repair_cap)&&apply_runs(pb,a,c,repairs,repair_cap);
    if(stats)stats->repair_queries=repairs;
    if(!ok)return {};
    if(defer){
        if(stats)stats->isolated=true;
        finish_isolated(pa,pb,a,b,c,stats);
    }
    // Any missed pair is high on BOTH operands, independent of the periods.
    const T threshold=T(pa.high+pb.high);
    u64 tail=0;
    for(int k=0;k<len;++k)if(c[k]>threshold){
        tail+=std::min(n,k+1)-std::max(0,k+1-m);
        if(stats)++stats->unresolved;
        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return {};}
    }
    if(stats)stats->remaining_work=tail;
    if(!tail)return c;
    std::vector<T> reversed(b.rbegin(),b.rend());
    for(int k=0;k<len;++k)if(c[k]>threshold){
        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;
        T score=c[k];
        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));
        c[k]=score;
    }
    return c;
}

// With no periodic plan on this side, optionally keep a very short
// minimum-value support. Otherwise no values are covered here, so the
// true global minimum is the correct omitted-side floor.
template<class T>
Plan<T> sparse_or_empty(const std::vector<T>& a,int other,u64 work){
    const T min=*std::min_element(a.begin(),a.end());
    Plan<T> empty;
    empty.high=min;
    const u64 cap=std::min<u64>(48,work/u64(other));
    if(!cap)return empty;
    Plan<T> p;
    p.period=1;
    p.high=~T(0);
    for(int i=0;i<int(a.size());++i){
        if(a[i]!=min)p.high=std::min(p.high,a[i]);
        else{
            if(p.runs.size()==cap)return empty;
            p.runs.push_back({i,1,min});
        }
    }
    p.work=u64(other)*p.runs.size();
    return p;
}

// Cold exact one-sided continuation. Keep the original two-sided plan
// construction and its tight solve separate from these fallback choices.
template<bool Mirrored,class T>
std::vector<T> solve_one_side(const std::vector<T>& patterned,const std::vector<T>& arbitrary,
                              const Plan<T>& p,u64 work,Statistics* stats){
    const int n=int(patterned.size()),m=int(arbitrary.size());
    const u64 tail_cap=std::min<u64>(16'000'000,14*(u64(n)+m-1));
    const auto other=sparse_or_empty(arbitrary,n,work-p.work);
    if(stats){
        stats->pa=Mirrored?other.period:p.period;
        stats->pb=Mirrored?p.period:other.period;
        stats->groups_a=int((Mirrored?other.runs:p.runs).size());
        stats->groups_b=int((Mirrored?p.runs:other.runs).size());
        stats->window_work=p.work+other.work;
        stats->holes_a=int((Mirrored?other.holes:p.holes).size());
        stats->holes_b=int((Mirrored?p.holes:other.holes).size());
    }
    if(!other.period)
        if(auto result=sparse_one_side(patterned,arbitrary,p,other.high,tail_cap,stats))
            return std::move(*result);
    return solve_with_plans(patterned,arbitrary,p,other,tail_cap,stats);
}

template<class T>
std::vector<T> product(const std::vector<T>& a,const std::vector<T>& b,Statistics* stats=nullptr){
    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);
    if(std::min(n,m)<8192)return {};
    const u64 max_work=std::min<u64>(260'000'000,512*u64(len));
    const auto pa=make_plan(a,m,max_work);
    if(!pa){
        if(const auto secondary=make_plan<true>(b,n,max_work))
            return solve_one_side<true>(b,a,*secondary,max_work,stats);
        return {};
    }
    const auto pb=make_plan(b,n,max_work-pa->work);
    if(!pb)return solve_one_side<false>(a,b,*pa,max_work,stats);
    if(stats){
        stats->pa=pa->period;stats->pb=pb->period;
        stats->groups_a=int(pa->runs.size());stats->groups_b=int(pb->runs.size());
        stats->window_work=pa->work+pb->work;
        stats->holes_a=int(pa->holes.size());stats->holes_b=int(pb->holes.size());
    }
    return solve_with_plans(a,b,*pa,*pb,std::min<u64>(16'000'000,14*u64(len)),stats);
}

} // namespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs
