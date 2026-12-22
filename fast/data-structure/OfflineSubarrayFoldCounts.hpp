// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayFoldCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayFoldCounts.hpp
#pragma once
#include "../../daily/algorithm/SubarrayFoldRuns.hpp"
#include <algorithm>
#include <concepts>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Count subarrays in separate positional windows by exact associative fold
// value or an inclusive value band. Adjacent equal suffix folds are grouped.
template<std::integral Value>
struct OfflineSubarrayFoldCounts {
    static_assert(sizeof(Value)<=sizeof(std::uint64_t));
    using Count=std::int64_t;
    using Wide=__int128_t;
    struct ExactQuery { int l,r; Value value; };
    struct BandQuery { int l,r; Value low,high; };
    struct Options {
        int min_length=1,max_length=std::numeric_limits<int>::max();
        std::uint64_t max_run_visits=12'000'000,max_events=4'000'000;
    };

private:
    struct Guard {
        std::uint64_t visits=0,events=0,max_visits,max_events;
        void scan(std::size_t x){
            if(x>max_visits-visits)throw std::length_error("subarray fold run-visit budget exceeded");
            visits+=x;
        }
        void add(unsigned x){
            if(x>max_events-events)throw std::length_error("subarray fold event budget exceeded");
            events+=x;
        }
    };
    struct Fenwick {
        int hi;
        // Each signed cut sum is bounded by the guarded event count times INT_MAX.
        std::vector<Count> count,sum;
        std::vector<unsigned char> dirty;
        std::vector<int> touched;
        Fenwick(int low,int high):hi(high),count(std::size_t(high-low)+2),
             sum(count.size()),dirty(count.size()) {}
        void add(int cut,int delta){
            for(std::size_t i=std::size_t(hi-cut)+1;i<count.size();i+=i&-i){
                if(!dirty[i]){dirty[i]=1;touched.push_back(int(i));}
                count[i]+=delta;sum[i]+=Count(cut)*delta;
            }
        }
        Wide answer(int l) const {
            Count c=0;Wide s=0;
            for(int i=hi-l;i;i&=i-1){c+=count[i];s+=sum[i];}
            return s-Wide(l)*c;
        }
        void clear(){
            for(int i:touched){count[i]=sum[i]=0;dirty[i]=0;}
            touched.clear();
        }
    };
    struct Run { int end,lo,hi; };
    struct Event {
        Value value;
        int end,cut,id;
        signed char kind; // 0 strict query, 1 negative cut, 2 positive cut, 3 inclusive query
        int phase() const {return (kind+1)/2;}
        bool point() const {return id<0;}
    };
    template<class Fold,class Visit>
    static void sweep(std::span<const Value> a,int lo,int hi,const Options& opt,
                      Fold& folds,Guard& guard,Visit&& visit){
        if(lo==hi)return;
        folds.clear();
        for(int j=lo;j<hi;++j){
            folds.append(a[j]);auto runs=folds.runs();guard.scan(runs.size());
            int end=j+1,l0=std::max(lo,end-opt.max_length),r0=end-opt.min_length+1;
            if(l0>=r0)continue;
            for(const auto& z:runs){
                int l=std::max(int(z.first)+lo,l0),r=std::min(int(z.last)+lo,r0);
                if(l<r)visit(z.value,Run{end,l,r});
            }
        }
    }
    template<class Fold> static void equality(std::span<const Value> a,std::span<const BandQuery> q,
                    std::vector<int>& ids,int lo,int hi,Fold& folds,const Options& opt,Guard& guard,
                    std::vector<Count>& out){
        guard.add(static_cast<unsigned>(ids.size()));
        std::sort(ids.begin(),ids.end(),[&](int x,int y){
            return q[x].low!=q[y].low?q[x].low<q[y].low:q[x].r<q[y].r;
        });
        std::vector<Value> targets;
        std::vector<int> starts;
        for(int i=0;i<int(ids.size());++i)if(!i || q[ids[i]].low!=q[ids[i-1]].low){
            targets.push_back(q[ids[i]].low);starts.push_back(i);
        }
        starts.push_back(int(ids.size()));
        std::vector<std::vector<Run>> runs(targets.size());
        sweep(a,lo,hi,opt,folds,guard,[&](Value v,Run r){
            auto it=std::lower_bound(targets.begin(),targets.end(),v);
            if(it!=targets.end() && *it==v){
                guard.add(2);runs[it-targets.begin()].push_back(r);
            }
        });
        Fenwick bit(lo,hi);
        for(int g=0;g<int(targets.size());++g){
            std::size_t j=0;const auto& points=runs[g];
            if(points.empty())continue;
            for(int x=starts[g];x<starts[g+1];++x){
                int i=ids[x];
                while(j<points.size() && points[j].end<=q[i].r){
                    bit.add(points[j].lo,-1);bit.add(points[j].hi,1);++j;
                }
                out[i]=Count(bit.answer(q[i].l));
            }
            bit.clear();
        }
    }
    template<class Fold> static void ordered(std::span<const Value> a,std::span<const BandQuery> q,
                    const std::vector<int>& ids,int lo,int hi,Fold& folds,const Options& opt,Guard& guard,
                    std::vector<Count>& out){
        std::vector<Event> ev;
        for(int i:ids){
            if(q[i].low!=std::numeric_limits<Value>::lowest()){
                guard.add(1);ev.push_back({q[i].low,q[i].r,q[i].l,i,0});
            }
            guard.add(1);ev.push_back({q[i].high,q[i].r,q[i].l,i,3});
        }
        const std::size_t marked=ev.size();
        sweep(a,lo,hi,opt,folds,guard,[&](Value x,Run r){
            guard.add(2);
            ev.push_back({x,r.end,r.lo,-1,1});ev.push_back({x,r.end,r.hi,-1,2});
        });
        if(ev.size()==marked)return;
        std::sort(ev.begin(),ev.end(),[](const Event& x,const Event& y){
            return x.value!=y.value?x.value<y.value:x.phase()<y.phase();
        });
        std::vector<Event> scratch(ev.size());
        std::vector<Wide> partial(q.size());
        Fenwick bit(lo,hi);
        auto cdq=[&](auto&& self,int l,int r)->void{
            if(r-l<2)return;
            int m=l+(r-l)/2;
            self(self,l,m);self(self,m,r);
            int i=l;
            for(int j=m;j<r;++j){
                const Event& x=ev[j];
                if(x.point())continue;
                while(i<m && ev[i].end<=x.end){
                    const Event& y=ev[i++];
                    if(y.point())bit.add(y.cut,y.kind==1?-1:1);
                }
                const Wide w=bit.answer(x.cut);
                partial[x.id]+=x.kind==0?-w:w;
            }
            bit.clear();
            std::merge(ev.begin()+l,ev.begin()+m,ev.begin()+m,ev.begin()+r,scratch.begin()+l,
                       [](const Event& x,const Event& y){return x.end<y.end;});
            std::copy(scratch.begin()+l,scratch.begin()+r,ev.begin()+l);
        };
        cdq(cdq,0,int(ev.size()));
        for(int i:ids)out[i]=Count(partial[i]);
    }

public:
    template<class Op> static std::vector<Count> bands(std::span<const Value> a,
                 std::span<const BandQuery> queries,Op op,Options opt={}) {
        constexpr auto max=std::uint64_t(std::numeric_limits<int>::max());
        if(a.size()>=max || queries.size()>=max)
            throw std::length_error("too many subarray fold positions or queries");
        if(opt.min_length<1 || opt.max_length<opt.min_length)
            throw std::invalid_argument("invalid subarray fold length bounds");
        const int n=int(a.size());
        std::vector<Count> out(queries.size());
        std::vector<int> active,direct;
        int lo=n,hi=0;Wide widths=0;
        bool only_exact=true;
        for(int i=0;i<int(queries.size());++i){
            const auto q=queries[i];
            if(q.l<0 || q.r<q.l || q.r>n)throw std::out_of_range("subarray fold position window");
            if(q.r-q.l<opt.min_length || q.high<q.low)continue;
            if(q.r-q.l<=24){direct.push_back(i);continue;}
            active.push_back(i);lo=std::min(lo,q.l);hi=std::max(hi,q.r);
            widths+=q.r-q.l;only_exact&=q.low==q.high;
        }
        if(!active.empty() && widths<=Wide(hi-lo)*2){
            direct.insert(direct.end(),active.begin(),active.end());
            active.clear();
        }
        Guard guard{0,0,opt.max_run_visits,std::min(opt.max_events,max-1)};
        eez::daily::SubarrayFoldRuns<Value,std::reference_wrapper<Op>> folds(std::ref(op));
        for(int id:direct){
            const auto q=queries[id];
            sweep(a,q.l,q.r,opt,folds,guard,[&](Value v,Run r){
                if(q.low<=v && v<=q.high)out[id]+=r.hi-r.lo;
            });
        }
        if(!active.empty()){
            if(only_exact)equality(a,queries,active,lo,hi,folds,opt,guard,out);
            else ordered(a,queries,active,lo,hi,folds,opt,guard,out);
        }
        return out;
    }
    template<class Op> static std::vector<Count> exact(std::span<const Value> a,
                 std::span<const ExactQuery> queries,Op op,Options opt={}) {
        if(queries.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many subarray fold queries");
        std::vector<BandQuery> q;q.reserve(queries.size());
        for(auto e:queries)q.push_back({e.l,e.r,e.value,e.value});
        return bands(a,q,std::move(op),opt);
    }
};
} // namespace eez::fast
