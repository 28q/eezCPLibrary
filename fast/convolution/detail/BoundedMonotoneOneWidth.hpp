#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneOneWidth.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html

#include "../../../daily/convolution/ntt998.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::one_width {

using U64=std::uint64_t;

struct Work {
    U64 direct=0, packed=0;
    U64 direct_stripes=0,packed_stripes=0,visited_stripes=0;
};
enum class Strategy { adaptive, direct, packed };

// Integer residual convolution; input maxima sums must fit T. A later
// integration stage chooses the common affine profile; this internal helper
// requires the bounded-width operand to have finite entries everywhere.
template<class T>
std::vector<T> product(const std::vector<T>& x,const std::vector<T>& y,
                       Work* stat=nullptr,Strategy strategy=Strategy::adaptive,
                       U64 max_width=96,U64 cap_direct=96'000'000,U64 cap_packed=128'000'000){
    if(x.empty()||y.empty())return {};
    auto [xl,xh]=std::minmax_element(x.begin(),x.end());
    auto [yl,yh]=std::minmax_element(y.begin(),y.end());
    T wx=*xh-*xl,wy=*yh-*yl;
    if(wy<wx||(wy==wx&&y.size()<x.size()))
        return product(y,x,stat,strategy,max_width,cap_direct,cap_packed);
    if(wx>max_width||wx>8192)return {};
    const int n=int(x.size()),m=int(y.size()),len=n+(m-1);
    if(wx==0){
        std::vector<T> out(len);
        std::vector<int> queue(m);
        int head=0,tail=0;
        for(int k=0;k<len;++k){
            if(k<m){
                while(head<tail&&y[queue[tail-1]]>=y[k])--tail;
                queue[tail++]=k;
            }
            if(queue[head]<=k-n)++head;
            assert(head<tail);
            out[k]=T(x[0]+y[queue[head]]);
        }
        return out;
    }

    namespace ntt=eez::daily::ntt998;
    const T width=wx;
    std::vector<T> out(len,~T(0));
    std::vector<int> eligible;
    Work measured;
    struct Level {
        int from=0,to=0;
        T id{},hi{},lo{};
    };
    const auto process=[&](int chunk,int blen,int d){
        const int count=d?blen-1:n;
        if(!count)return true;
        const auto a=[&](int i){return x[d?n-1-i:i];};
        const auto b=[&](int j){return y[d?chunk+blen-1-j:chunk+j];};
        const auto write=[&](int k,T z){
            const int p=d?chunk+n+(blen-2-k):chunk+k;
            out[p]=std::min(out[p],z);
        };
        Level prev;
        T origin=b(0),min_pref=origin;
        Level cur{0,0,T(0),origin,origin};
        const auto stripe=[&](const Level& level){
            ++measured.visited_stripes;
            const int s=(prev.to==level.from&&prev.to&&level.id-prev.id==1)?prev.from:level.from;
            const int bend=std::min(blen,level.to);
            assert(0<=s&&s<bend&&0<level.to-s&&level.to-s<=n);
            const T low_allowed=level.lo,hi_allowed=T(level.hi+width);
            eligible.clear();
            T vlo=~T(0),vhi=0;
            U64 brute_work=0;
            for(int j=s;j<bend;++j){
                const T v=b(j);
                if(low_allowed<=v&&v<=hi_allowed){
                    eligible.push_back(j);
                    vlo=std::min(vlo,v);vhi=std::max(vhi,v);
                    brute_work+=U64(level.to-std::max(level.from,j));
                }
            }
            assert(!eligible.empty());
            const int first=eligible.front(),last=eligible.back();
            // No contributing pair in this output interval uses an A index
            // outside [first_a,last_a). This also avoids retaining four
            // whole prefix-min/max arrays for the forward/reverse passes.
            const int first_a=std::max(0,level.from-last),last_a=level.to-first;
            assert(first_a<last_a&&last_a<=level.to-s);
            T alo=a(first_a),ahi=alo;
            for(int i=first_a+1;i<last_a;++i){
                const T z=a(i);
                alo=std::min(alo,z);ahi=std::max(ahi,z);
            }
            const U64 aw=U64(ahi-alo),bw=U64(vhi-vlo),stride=aw+bw+1;
            const U64 la=U64(last_a-first_a-1)*stride+aw+1,lb=U64(last-first)*stride+bw+1;
            const U64 pack=la+lb-1;
            const U64 pad=pack<=ntt::max_size?std::bit_ceil(pack):0;
            const U64 pack_work=pad?pad*std::max(1,int(std::bit_width(pad))-1):0;
            const bool direct_ok=brute_work<=cap_direct-measured.direct;
            const bool packed_ok=pack_work&&pack_work<=cap_packed-measured.packed;
            const bool use_direct=strategy==Strategy::direct ||
                (strategy==Strategy::adaptive&&direct_ok&&(!packed_ok||brute_work<=3*pack_work));
            if(use_direct){
                if(!direct_ok)return false;
                measured.direct+=brute_work;++measured.direct_stripes;
                for(int j:eligible){
                    const T z=b(j);
                    for(int k=std::max(level.from,j);k<level.to;++k)write(k,T(z+a(k-j)));
                }
            }else{
                if(!packed_ok)return false;
                measured.packed+=pack_work;++measured.packed_stripes;
                std::vector<ntt::mint> aa(la),bb(lb);
                for(int i=first_a;i<last_a;++i)aa[U64(i-first_a)*stride+U64(a(i)-alo)]=1;
                for(int j:eligible)bb[U64(j-first)*stride+U64(b(j)-vlo)]=1;
                const auto v=ntt::convolution(aa,bb);
                for(int k=level.from;k<level.to;++k){
                    const U64 p=U64(k-first-first_a)*stride;
                    if(p>=v.size())return false;
                    U64 off=0,lim=std::min<U64>(stride,v.size()-p);
                    while(off<lim&&!v[p+off].val())++off;
                    if(off==lim)return false; // Refuse an inconsistent stripe rather than using a candidate.
                    write(k,T(alo+vlo+T(off)));
                }
            }
            return true;
        };
        for(int k=1;k<count;++k){
            if(k<blen)min_pref=std::min(min_pref,b(k));
            const T id=(origin-min_pref)/width;
            if(id!=cur.id){
                cur.to=k;
                if(!stripe(cur))return false;
                prev=cur;cur={k,0,id,min_pref,min_pref};
            }else cur.lo=min_pref;
        }
        cur.to=count;
        return stripe(cur);
    };
    for(int start=0;start<m;){
        const int blen=std::min(n,m-start);
        if(!process(start,blen,0)||!process(start,blen,1)){
            if(stat)*stat=measured;
            return {};
        }
        start+=blen;
    }
    if(stat)*stat=measured;
    return out;
}

} // namespace eez::fast::bounded_monotone_min_plus_detail::one_width
