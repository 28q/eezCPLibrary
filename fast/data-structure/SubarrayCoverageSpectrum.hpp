// https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayCoverageSpectrum.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayCoverageSpectrum.hpp
#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// For each prefix of distinct positive quotas, aggregate nonempty subarrays
// containing at least every required multiplicity from that prefix.
struct SubarrayCoverageSpectrum {
    using I64=std::int64_t;
    using Wide=__int128_t;
    using Seq=std::span<const I64>;
    struct Requirement { I64 symbol; int min_count; };
    struct LengthMoments { I64 count=0; Wide total_length=0,total_squared_length=0; };

private:
    struct Breaks {
        std::vector<std::vector<std::uint64_t>> bits;
        explicit Breaks(int n) {
            for(int m=n;;){
                auto z=(std::size_t(m)+63)/64;
                bits.emplace_back(z,~std::uint64_t(0));
                if(m&63)bits.back().back()=(std::uint64_t(1)<<(m&63))-1;
                if(z==1)break;
                m=int(z);
            }
        }
        template<bool next> int seek(int p) const {
            for(int h=0;h<int(bits.size());++h) {
                if(p<0 || std::size_t(p/64)>=bits[h].size())return -1;
                const auto mask=next?~std::uint64_t(0)<<(p&63):
                    ~std::uint64_t(0)>>(63-(p&63));
                std::uint64_t w=bits[h][p/64]&mask;
                if(w){
                    p=(p/64)*64+(next?std::countr_zero(w):63-std::countl_zero(w));
                    while(h>0){
                        w=bits[--h][p];
                        p=p*64+(next?std::countr_zero(w):63-std::countl_zero(w));
                    }
                    return p;
                }
                p=p/64+(next?1:-1);
            }
            return -1;
        }
        void mark(int p,bool active) {
            for(auto& level:bits){
                auto& w=level[p/64]; bool before=w!=0;
                const std::uint64_t mask=std::uint64_t(1)<<(p&63);
                if(active)w|=mask;
                else w&=~mask;
                if(before==(w!=0))break;
                p/=64;
            }
        }
    };

    struct Layout { std::vector<int> offset,position,need; };
    static void check_size(std::size_t n,std::size_t m) {
        constexpr auto max=std::size_t(std::numeric_limits<int>::max());
        if(n>=max || m>=max)throw std::length_error("subarray spectrum indices exceed int");
    }
    static Layout positions(Seq a,std::span<const Requirement> req) {
        check_size(a.size(),req.size());
        Layout t; int m=int(req.size());
        t.offset.resize(std::size_t(m)+1);t.need.resize(m);
        if(!m)return t;
        std::vector<std::pair<I64,int>> lookup(m);
        for(int k=0;k<m;++k) {
            if(req[k].min_count<1)throw std::invalid_argument("nonpositive subarray coverage quota");
            lookup[k]={req[k].symbol,k};t.need[k]=req[k].min_count;
        }
        std::sort(lookup.begin(),lookup.end());
        for(int i=1;i<m;++i) if(lookup[i-1].first==lookup[i].first)
            throw std::invalid_argument("duplicate subarray coverage symbol");
        std::vector<int> group(a.size(),-1);
        for(int i=0;i<int(a.size());++i){
            auto x=std::lower_bound(lookup.begin(),lookup.end(),std::pair<I64,int>{a[i],-1});
            if(x!=lookup.end() && x->first==a[i]) {group[i]=x->second;++t.offset[x->second+1];}
        }
        std::partial_sum(t.offset.begin(),t.offset.end(),t.offset.begin());
        auto write=t.offset;t.position.resize(t.offset.back());
        for(int i=0;i<int(a.size());++i)if(group[i]>=0)t.position[write[group[i]]++]=i;
        return t;
    }
    static Layout mex_positions(Seq a) {
        check_size(a.size(),0);
        const int n=int(a.size());
        Layout t;
        if(std::find(a.begin(),a.end(),I64(0))==a.end())return t;
        t.offset.resize(std::size_t(n)+1);
        for(I64 x:a)if(0<=x && x<n)++t.offset[x+1];
        int m=0;
        while(m<n && t.offset[m+1])++m;
        t.offset.resize(std::size_t(m)+1);t.need.assign(m,1);
        if(!m)return t;
        std::partial_sum(t.offset.begin(),t.offset.end(),t.offset.begin());
        auto write=t.offset;t.position.resize(t.offset.back());
        for(int i=0;i<n;++i)if(0<=a[i] && a[i]<m)t.position[write[a[i]]++]=i;
        return t;
    }

    struct Count {
        using Value=I64;
        int n;
        I64 range(int l,int r,int right) const { return I64(r-l)*(n-right); }
        I64 total() const { return I64(n)*(n+1)/2; }
        static void add(I64& x,I64 y){x+=y;}
        static void subtract(I64& x,I64 y){x-=y;}
    };
    struct Moments {
        using Value=LengthMoments;
        int n;
        static Wide sum1(Wide x){return x*(x-1)/2;}
        static Wide sum2(Wide x){return x*(x-1)*(2*x-1)/6;}
        Value range(int l,int r,int right) const {
            if(right==n)return {};
            const Wide a=r-l,b=n-right;
            const Wide a1=sum1(r)-sum1(l),b1=sum1(n+1)-sum1(right+1);
            const Wide a2=sum2(r)-sum2(l),b2=sum2(n+1)-sum2(right+1);
            return {I64(a*b),a*b1-a1*b,a*b2-2*a1*b1+a2*b};
        }
        Value total() const {
            Wide z=n;
            return {Count{n}.total(),z*(z+1)*(z+2)/6,z*(z+1)*(z+1)*(z+2)/12};
        }
        static void add(Value& x,const Value& y){
            x.count+=y.count;x.total_length+=y.total_length;x.total_squared_length+=y.total_squared_length;
        }
        static void subtract(Value& x,const Value& y){
            x.count-=y.count;x.total_length-=y.total_length;x.total_squared_length-=y.total_squared_length;
        }
    };
    struct Weighted {
        using Value=Wide;
        std::vector<Wide> left,right;
        Weighted(std::size_t n,Seq a,Seq b) {
            if(a.size()!=n || b.size()!=n)throw std::invalid_argument("endpoint weight length mismatch");
            const auto abs=[](I64 x){return x<0?-Wide(x):Wide(x);};
            Wide p=0,q=0;
            for(I64 x:a)p+=abs(x);
            for(I64 x:b)q+=abs(x);
            constexpr Wide top=static_cast<Wide>((__uint128_t(1)<<127)-1);
            if(p && q>top/p)throw std::overflow_error("subarray endpoint weight envelope exceeds int128");
            left.resize(n+1);right.resize(n+1);
            for(std::size_t i=0;i<n;++i){left[i+1]=left[i]+a[i];right[n-i-1]=right[n-i]+b[n-i-1];}
        }
        Wide range(int l,int r,int right_min) const {return (left[r]-left[l])*right[right_min];}
        Wide total() const {
            Wide ans=0;for(int i=0;i+1<int(left.size());++i)ans+=range(i,i+1,i);return ans;
        }
        static void add(Wide& x,Wide y){x+=y;}
        static void subtract(Wide& x,Wide y){x-=y;}
    };

    template<class Aggregate>
    static std::vector<typename Aggregate::Value> run(int n,const Layout& t,const Aggregate& f) {
        int m=int(t.need.size()),stop=0;
        using V=typename Aggregate::Value;
        std::vector<V> out(std::size_t(m)+1);
        out[0]=f.total();
        bool full=true;
        std::int64_t needs=0;
        for(;stop<m;++stop){
            int frequency=t.offset[stop+1]-t.offset[stop];
            needs+=t.need[stop];
            if(t.need[stop]>frequency || needs>n)break;
            full &= t.need[stop]==frequency;
        }
        if(!stop)return out;
        if(full){
            int first=n,last=-1;
            for(int k=0;k<stop;++k){
                first=std::min(first,t.position[t.offset[k]]);
                last=std::max(last,t.position[t.offset[k+1]-1]);
                out[k+1]=f.range(0,first+1,last);
            }
            return out;
        }
        if(stop==1) {
            V total{};
            int k=t.need[0],last=t.offset[1]-k,l=0;
            for(int j=0;j<=last;++j){
                int r=t.position[j]+1;
                f.add(total,f.range(l,r,t.position[j+k-1]));
                l=r;
            }
            out[1]=total;
            return out;
        }
        if(stop<=4){
            std::vector<int> frontier(n);std::iota(frontier.begin(),frontier.end(),0);
            int end=n;
            for(int k=0;k<stop;++k){
                int j=t.offset[k],shift=t.need[k]-1,last=t.offset[k+1]-t.need[k];
                end=std::min(end,t.position[last]+1);
                V total{};int l=0,v=-1;
                for(int i=0;i<end;++i){
                    if(i>t.position[j])++j;
                    int u=frontier[i]=std::max(frontier[i],t.position[j+shift]);
                    if(u!=v){
                        if(i>l)f.add(total,f.range(l,i,v));
                        l=i;v=u;
                    }
                }
                f.add(total,f.range(l,end,v));out[k+1]=total;
            }
            return out;
        }
        Breaks b(n+1);
        std::vector<int> value(std::size_t(n)+1);std::iota(value.begin(),value.end(),0);
        V total=out[0];
        auto raise=[&](int l,int v){
            if(l==n)return;
            int start=b.seek<false>(l);
            if(value[start]>=v)return;
            int i=l;
            // The boundary to the right of the updated group is already >=v.
            // Thus the loop stops by that boundary, with no split needed there.
            for(;;){
                const int j=b.seek<true>(i+1);
                f.subtract(total,f.range(i,j,value[start]));
                if(i!=l)b.mark(i,false);
                i=start=j;
                if(value[start]>=v)break;
            }
            f.add(total,f.range(l,i,v));
            b.mark(l,true);value[l]=v;
            if(i<n && value[i]==v)b.mark(i,false);
        };
        for(int k=0;k<stop;++k){
            const int base=t.offset[k],last=t.offset[k+1]-t.need[k];
            raise(t.position[last]+1,n);
            for(int j=last;j>=base;--j)
                raise(j==base?0:t.position[j-1]+1,t.position[j+t.need[k]-1]);
            out[k+1]=total;
        }
        return out;
    }
    template<class X> static std::vector<X> histogram(std::vector<X> tail,int n) {
        for(std::size_t i=0;i+1<tail.size();++i)tail[i]-=tail[i+1];
        tail.resize(std::size_t(n)+1);
        return tail;
    }

public:
    static std::vector<I64> count(Seq a,std::span<const Requirement> req) {
        auto t=positions(a,req);const int n=int(a.size());return run(n,t,Count{n});
    }
    static std::vector<LengthMoments> moments(Seq a,std::span<const Requirement> req) {
        auto t=positions(a,req);const int n=int(a.size());return run(n,t,Moments{n});
    }
    static std::vector<Wide> weighted(Seq a,std::span<const Requirement> req,Seq left,Seq right) {
        auto t=positions(a,req);return run(int(a.size()),t,Weighted(a.size(),left,right));
    }
    static std::vector<I64> mex_histogram(Seq a) {
        auto t=mex_positions(a);const int n=int(a.size());return histogram(run(n,t,Count{n}),n);
    }
    static std::vector<Wide> mex_weighted_histogram(Seq a,Seq left,Seq right) {
        auto t=mex_positions(a);const int n=int(a.size());
        return histogram(run(n,t,Weighted(a.size(),left,right)),n);
    }
};
} // namespace eez::fast
