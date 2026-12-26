#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTimetableTaskSpan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTimetableTaskSpan.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct CyclicTaskSchedule{std::uint64_t span;std::vector<std::uint64_t> time;};
inline CyclicTaskSchedule cyclic_timetable_task_span(std::uint32_t period,const std::vector<std::uint32_t>& phase,const std::vector<std::pair<int,int>>& before){
    using namespace transport_detail;int n=size(phase.size());check(period>0);for(auto x:phase)check(x<period);
    std::vector<std::vector<int>> out(n);std::vector<std::size_t> indeg(n);
    for(auto [a,b]:before){check(a>=0 && a<n && b>=0 && b<n);out[a].push_back(b);++indeg[b];}
    std::vector<int> sources;for(int i=0;i<n;++i)if(!indeg[i])sources.push_back(i);
    auto q=sources;for(std::size_t i=0;i<q.size();++i)for(int u:out[q[i]])if(--indeg[u]==0)q.push_back(u);
    check(size(q.size())==n);if(!n)return {0,{}};
    auto delay=[&](int a,int b){return (U(phase[b])+period-phase[a])%period;};std::vector<U> duration(n);
    for(auto it=q.rbegin();it!=q.rend();++it){int a=*it;for(int b:out[a])duration[a]=std::max(duration[a],delay(a,b)+duration[b]);}
    std::sort(sources.begin(),sources.end(),[&](int a,int b){return phase[a]<phase[b];});U finish=0;
    for(int v:sources)finish=std::max(finish,phase[v]+duration[v]);
    U best=std::numeric_limits<U>::max(),start=0;
    for(std::size_t i=0;i<sources.size();){auto h=phase[sources[i]];
        if(finish-h<best){best=finish-h;start=h;}
        do{int v=sources[i++];finish=std::max(finish,U(phase[v])+period+duration[v]);}while(i<sources.size() && phase[sources[i]]==h);
    }
    std::vector<U> times(n);for(int v:sources)times[v]=U(phase[v])+(phase[v]<start?period:0);
    for(int a:q)for(int b:out[a])times[b]=std::max(times[b],times[a]+delay(a,b));
    return {best,times};
}
} // namespace eez::daily
