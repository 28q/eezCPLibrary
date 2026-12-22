// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineTripleOrderPatterns.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineTripleOrderPatterns.hpp
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::fast {

// For each range, count triples i<j<k from the six strict value orderings.
// Answer order: 123, 132, 213, 231, 312, 321. Tied values never count.
struct OfflineTripleOrderPatterns {
    using Wide=__int128_t;
    using Counts=std::array<Wide,6>;
    struct Query { int l,r; };
    enum class Method { automatic, direct, mo };

private:
    using I64=std::int64_t;
    struct Request { int l,r,id,block=0; };
    static I64 pairs(I64 x){return x*(x-1)/2;}

    struct Stat {
        I64 freq=0,equal=0,first=0,last=0;
        Stat& operator+=(const Stat& x) {
            freq+=x.freq;equal+=x.equal;first+=x.first;last+=x.last;return *this;
        }
    };
    class Window {
        struct Node { Stat s;I64 first_tag=0,last_tag=0; };
        std::vector<Node> v;
        std::size_t base;
        Stat below,above,equal;
        void apply(std::size_t i,I64 a,I64 b){
            Node& x=v[i];
            // Exact pair totals fit int64; widen the multiplication before
            // adding a deferred tag that may contain a long history.
            x.s.first=I64(Wide(x.s.first)+Wide(a)*x.s.freq);
            x.s.last=I64(Wide(x.s.last)+Wide(b)*x.s.freq);
            x.first_tag+=a;x.last_tag+=b;
        }
        void push(std::size_t i){
            Node& x=v[i];
            if(x.first_tag || x.last_tag){
                apply(2*i,x.first_tag,x.last_tag);apply(2*i+1,x.first_tag,x.last_tag);
                x.first_tag=x.last_tag=0;
            }
        }
        void mutate(std::size_t i,std::size_t l,std::size_t r,std::size_t at,bool front,int d){
            Node& x=v[i];
            if(r-l==1){
                equal=x.s;
                x.s.freq+=d;x.s.equal=pairs(x.s.freq);
                if(front)x.s.first+=d*above.freq;else x.s.last+=d*below.freq;
                x.first_tag=x.last_tag=0;
                return;
            }
            push(i);
            const std::size_t m=l+(r-l)/2;
            if(at<m){
                above+=v[2*i+1].s;
                if(front)apply(2*i+1,0,d);
                mutate(2*i,l,m,at,front,d);
            }else{
                below+=v[2*i].s;
                if(!front)apply(2*i,d,0);
                mutate(2*i+1,m,r,at,front,d);
            }
            x.s=v[2*i].s;x.s+=v[2*i+1].s;
        }
    public:
        Counts answer{};
        explicit Window(int sigma):base(std::bit_ceil(std::size_t(sigma))){
            if(base>v.max_size()/2)throw std::length_error("triple-order value tree too large");
            v.resize(2*base);
        }
        void move(int at,bool front,int d){
            below=above=equal={};
            mutate(1,0,base,std::size_t(at),front,d);
            const I64 a=below.last,b=above.first,c=above.last-above.first-equal.first;
            const I64 x=pairs(below.freq)-below.equal-a,y=pairs(above.freq)-above.equal-b;
            const I64 z=below.freq*above.freq-c;
            if(front){
                answer[4]+=d*a;answer[0]+=d*b;answer[2]+=d*c;
                answer[5]+=d*x;answer[1]+=d*y;answer[3]+=d*z;
            }else{
                answer[0]+=d*a;answer[3]+=d*b;answer[1]+=d*c;
                answer[2]+=d*x;answer[5]+=d*y;answer[4]+=d*z;
            }
        }
    };

    static Counts tiny(const std::vector<int>& a,int l,int r){
        Counts out{};
        for(int i=l;i<r;++i)for(int j=i+1;j<r;++j){
            const int x=a[i],y=a[j];
            if(x==y)continue;
            for(int k=j+1;k<r;++k){
                const int z=a[k];
                if(x==z || y==z)continue;
                int p=x<y?(y<z?0:x<z?1:3):(x<z?2:y<z?4:5);
                ++out[p];
            }
        }
        return out;
    }
    struct Three {
        I64 count=0,equal=0,cross=0;
        Three& operator+=(const Three& x){
            count+=x.count;equal+=x.equal;cross+=x.cross;return *this;
        }
        Three operator-(const Three& x) const {
            return {count-x.count,equal-x.equal,cross-x.cross};
        }
    };
    class PerRange {
        struct Cell { Three data;int stamp=0; };
        std::vector<Cell> bit;
        std::vector<int> total,seen,stamp,before,touched;
    public:
        explicit PerRange(int sigma):bit(std::size_t(sigma)+1),total(sigma),seen(sigma),stamp(sigma),before(sigma){}
        Counts count(const std::vector<int>& a,const Request& q,int now){
            const int l=q.l,r=q.r;
            if(r-l<=14)return tiny(a,l,r);
            touched.clear();
            for(int i=l;i<r;++i){
                const int x=a[i];
                if(stamp[x]!=now){stamp[x]=now;total[x]=1;seen[x]=0;touched.push_back(x);}
                else ++total[x];
            }
            std::sort(touched.begin(),touched.end());
            int sum=0;
            for(int x:touched){before[x]=sum;sum+=total[x];}
            auto prefix=[&](int k){
                Three out;
                for(;k;k&=k-1)if(bit[k].stamp==now)out+=bit[k].data;
                return out;
            };
            Counts out{};Three all;
            for(int i=l;i<r;++i){
                int x=a[i];
                auto below=prefix(x),above=all-prefix(x+1);
                const I64 a0=below.count,b0=above.count,a1=before[x]-a0,b1=r-l-before[x]-total[x]-b0;
                const I64 up=a0*b1,down=b0*a1,xy=pairs(a0)-below.equal-up,yx=pairs(b0)-above.equal-down;
                out[0]+=up;out[5]+=down;out[2]+=xy;out[3]+=yx;
                out[1]+=a0*a1-below.cross-yx;out[4]+=b0*b1-above.cross-xy;
                const I64 f=seen[x]++;
                const Three change{1,f,total[x]-2*f-1};
                for(std::size_t j=std::size_t(x)+1;j<bit.size();j+=j&-j){
                    if(bit[j].stamp!=now)bit[j]={{},now};
                    bit[j].data+=change;
                }
                all+=change;
            }
            return out;
        }
    };

    static void monotone(const std::vector<int>& a,const std::vector<Request>& q,
                         bool ascending,std::vector<Counts>& out) {
        const int n=int(a.size());
        std::vector<int> member(n),starts,ends;
        std::vector<Wide> square{0},cube{0};
        for(int i=0;i<n;){
            const int first=i,g=int(starts.size());
            do {member[i++]=g;}while(i<n && a[i]==a[first]);
            starts.push_back(first);ends.push_back(i);
            const Wide w=i-first;
            square.push_back(square.back()+w*w);cube.push_back(cube.back()+w*w*w);
        }
        for(auto x:q){
            int l=member[x.l],r=member[x.r-1];
            if(r-l<2)continue;
            Wide a0=ends[l]-x.l,b0=x.r-starts[r],w=x.r-x.l;
            Wide s2=a0*a0+b0*b0+square[r]-square[l+1];
            Wide s3=a0*a0*a0+b0*b0*b0+cube[r]-cube[l+1];
            out[x.id][ascending?0:5]=(w*w*w-3*w*s2+2*s3)/6;
        }
    }

public:
    template<std::integral T,std::size_t Extent>
        requires (sizeof(T)<=sizeof(std::uint64_t))
    static std::vector<Counts> solve(std::span<T,Extent> values,std::span<const Query> queries,
                                      Method method=Method::automatic) {
        constexpr auto max=std::size_t(std::numeric_limits<int>::max());
        if(values.size()>=max || queries.size()>=max)throw std::length_error("triple-order input too large");
        if(method!=Method::automatic && method!=Method::direct && method!=Method::mo)
            throw std::invalid_argument("invalid triple-order processing mode");
        std::vector<Request> q;
        std::vector<Counts> out(queries.size());
        int lo=int(values.size()),hi=0;
        for(int i=0;i<int(queries.size());++i){
            auto [l,r]=queries[i];
            if(l<0 || r<l || r>int(values.size()))throw std::out_of_range("triple-order position window");
            if(r-l<3)continue;
            q.push_back({l,r,i});lo=std::min(lo,l);hi=std::max(hi,r);
        }
        if(q.empty())return out;
        const int n=hi-lo;
        const auto [mn,mx]=std::minmax_element(values.begin()+lo,values.begin()+hi);
        const Wide range=Wide(*mx)-*mn;
        int sigma=0;
        std::vector<int> a(n);
        if(range<4*Wide(n) && range<std::numeric_limits<int>::max()){
            std::vector<int> key(std::size_t(range)+1,-1);
            for(int i=lo;i<hi;++i)key[std::size_t(Wide(values[i])-*mn)]=0;
            for(auto& x:key)if(!x)x=sigma++;
            for(int i=0;i<n;++i)a[i]=key[std::size_t(Wide(values[lo+i])-*mn)];
        }else{
            std::vector<int> order(n);std::iota(order.begin(),order.end(),lo);
            std::sort(order.begin(),order.end(),[&](int l,int r){return values[l]<values[r];});
            for(int i=0;i<n;++i){
                if(!i || values[order[i]]!=values[order[i-1]])++sigma;
                a[order[i]-lo]=sigma-1;
            }
        }
        if(sigma<3)return out;
        for(auto& w:q){w.l-=lo;w.r-=lo;}
        if(method==Method::automatic){
            const bool increasing=std::is_sorted(a.begin(),a.end());
            if(increasing || std::is_sorted(a.rbegin(),a.rend())){
                if(sigma==n)for(auto x:q){
                    Wide w=x.r-x.l;out[x.id][increasing?0:5]=w*(w-1)*(w-2)/6;
                }
                else monotone(a,q,increasing,out);
                return out;
            }
            q.erase(std::remove_if(q.begin(),q.end(),[&](const Request& x){
                if(x.r-x.l>14)return false;
                out[x.id]=tiny(a,x.l,x.r);return true;
            }),q.end());
        }
        if(q.empty())return out;
        bool direct=method==Method::direct;
        if(!direct){
            int block=std::max(1,int(n/std::sqrt(static_cast<double>(q.size()))));
            for(auto& x:q)x.block=x.l/block;
            std::sort(q.begin(),q.end(),[](Request x,Request y){
                if(x.block!=y.block)return x.block<y.block;
                if(x.r!=y.r)return x.block&1?x.r>y.r:x.r<y.r;
                return x.l<y.l;
            });
            if(method==Method::automatic){
                std::uint64_t work=0,steps=0;
                int l=q.front().l,r=l;
                for(auto x:q){
                    work+=x.r-x.l;steps+=std::abs(x.l-l);steps+=std::abs(x.r-r);l=x.l;r=x.r;
                }
                direct=Wide(work)<Wide(steps)*(sigma<=16?7:4);
            }
        }
        if(direct){
            PerRange scan(sigma);
            for(auto x:q)out[x.id]=scan.count(a,x,x.id+1);
        }else{
            Window window(sigma);
            int l=q.front().l,r=l;
            for(auto x:q){
                while(l>x.l)window.move(a[--l],true,1);
                while(r<x.r)window.move(a[r++],false,1);
                while(l<x.l)window.move(a[l++],true,-1);
                while(r>x.r)window.move(a[--r],false,-1);
                out[x.id]=window.answer;
            }
        }
        return out;
    }
};
} // namespace eez::fast
