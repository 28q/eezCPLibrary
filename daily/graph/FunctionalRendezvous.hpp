#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalRendezvous.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalRendezvous.hpp.html
#include "FunctionalGraph.hpp"
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RendezvousMeeting { std::uint64_t round; int vertex; };

class FunctionalRendezvous {
    using U=std::uint64_t;
    using I=std::int64_t;
    FunctionalGraph graph_;
    std::vector<int> phase_;
    static I mod(I x,I m) { x%=m;return x<0?x+m:x; }
    static I inverse(I x,I m) {
        I a=1,b=0,n=m;
        while(n) {
            const I q=x/n, t=x-q*n,c=a-q*b;
            x=n;n=t;a=b;b=c;
        }
        return mod(a,m);
    }
public:
    explicit FunctionalRendezvous(std::span<const int> successor):graph_(successor),phase_(graph_.size()) {
        for(int c=0;c<graph_.cycle_count();++c) {
            const auto cycle=graph_.cycle(c);
            for(std::size_t i=0;i<cycle.size();++i) phase_[cycle[i]]=static_cast<int>(i);
        }
    }
    // Return the first simultaneous meeting at an integer round; both strides are positive.
    std::optional<RendezvousMeeting> first_meeting(int u,int v,U a=1,U b=1) const {
        if(!a||!b) throw std::invalid_argument("functional rendezvous requires positive strides");
        const U du=graph_.depth(u),dv=graph_.depth(v);
        if(u==v) return RendezvousMeeting{0,u};
        const int cid=graph_.cycle_id(u);
        if(cid!=graph_.cycle_id(v)) return std::nullopt;
        const U enter_u=du/a+U(du%a!=0),enter_v=dv/b+U(dv%b!=0);
        if(a==b && du==dv && graph_.entry(u)==graph_.entry(v)) {
            U lo=0,hi=enter_u;
            while(hi-lo>1) {
                const U mid=lo+(hi-lo)/2;
                if(graph_.jump(u,a*mid)==graph_.jump(v,b*mid)) hi=mid;
                else lo=mid;
            }
            if(hi<enter_u) return RendezvousMeeting{hi,graph_.jump(u,a*hi)};
        } else if(a!=b) {
            if(a<b) return first_meeting(v,u,b,a);
            if(du>=dv && (du-dv)%(a-b)==0) {
                const U t=(du-dv)/(a-b);
                if(t<enter_u && t<enter_v) {
                    const int pos=graph_.jump(u,a*t);
                    if(pos==graph_.jump(v,b*t)) return RendezvousMeeting{t,pos};
                }
            }
        }
        const auto cycle=graph_.cycle(cid);
        const I l=static_cast<I>(cycle.size());
        const I pu=I(phase_[graph_.entry(u)])-I(du),pv=I(phase_[graph_.entry(v)])-I(dv);
        const I aa=I(a%U(l)),bb=I(b%U(l)),diff=mod(aa-bb,l),rhs=mod(pv-pu,l);
        const I divisor=std::gcd(diff,l);
        if(rhs%divisor) return std::nullopt;
        const I period=l/divisor;
        const I t0=period==1?0:(rhs/divisor*inverse(diff/divisor,period))%period;
        const I lower=static_cast<I>(std::max(enter_u,enter_v));
        const I t=lower+mod(t0-lower,period);
        const I pos=mod(mod(pu,l)+aa*(t%l),l);
        return RendezvousMeeting{U(t),cycle[static_cast<std::size_t>(pos)]};
    }
};
}  // namespace eez::daily
