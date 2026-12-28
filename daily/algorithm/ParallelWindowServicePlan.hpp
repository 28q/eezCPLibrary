#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelWindowServicePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelWindowServicePlan.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/MaxFlow.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct ParallelWindowServicePlan {
    struct Job {int release,deadline,amount;};
    using Spans=std::vector<std::vector<std::pair<int,int>>>;
    static std::optional<Spans> assign(const std::vector<Job>& jobs,int machines) {
        using transport_detail::check;
        int n=transport_detail::size(jobs.size());check(machines>=0);
        std::vector<int> x; long long need=0;
        bool impossible=false;
        for(auto [a,b,d]:jobs){check(a>=0 && b>=a && d>=0);x.push_back(a);x.push_back(b);need+=d;if(d>b-a)impossible=true;}
        if(impossible)return std::nullopt;
        Spans spans(n);if(!need)return spans;
        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
        int k=transport_detail::size(x.size())-1;
        check(static_cast<long long>(n)+k+2<=std::numeric_limits<int>::max());
        int s=n+k,t=s+1;MaxFlow flow(t+1);
        std::vector<std::vector<std::pair<int,std::size_t>>> links(k);
        for(int i=0;i<n;++i){
            flow.add_edge(s,i,jobs[i].amount);
            for(int j=0;j<k;++j)if(jobs[i].release<=x[j] && x[j+1]<=jobs[i].deadline)
                links[j].emplace_back(i,flow.add_edge(i,n+j,x[j+1]-x[j]));
        }
        for(int j=0;j<k;++j) flow.add_edge(n+j,t,1LL*(x[j+1]-x[j])*std::min(machines,n));
        if(flow.flow(s,t,need)!=need)return std::nullopt;
        for(int j=0;j<k;++j){
            int a=x[j],b=x[j+1],w=b-a,p=0;
            for(auto [i,id]:links[j]) {
                int d=static_cast<int>(flow.edge(id).flow);if(!d)continue;
                int left=std::min(d,w-p);
                if(d>left) spans[i].emplace_back(a,a+(d-left));
                spans[i].emplace_back(a+p,(a+p)+left);
                p=(d>left)?d-left:(p+left==w?0:p+left);
            }
        }
        for(auto& out:spans){
            std::size_t m=0;
            for(auto e:out){if(m && out[m-1].second==e.first)out[m-1].second=e.second;else out[m++]=e;}
            out.resize(m);
        }
        return spans;
    }
};
} // namespace eez::daily
