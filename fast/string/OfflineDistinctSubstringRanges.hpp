// https://28q.github.io/eezCPLibrary/fast/string/OfflineDistinctSubstringRanges.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/string/OfflineDistinctSubstringRanges.hpp
#pragma once
#include "../../daily/data-structure/OfflineDistinctCount.hpp"
#include "../../daily/string/SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Distinct nonempty substrings (or contiguous subarrays) inside each of
// several positional windows, with an optional common length band.
struct OfflineDistinctSubstringRanges {
    using Count=std::int64_t;
    using Wide=__int128_t;
    struct Query { int l,r; };
    struct Result { Count count=0; Wide total_length=0; bool operator==(const Result&) const = default; };
    struct Options {
        int min_length=1,max_length=std::numeric_limits<int>::max();
        bool sum_lengths=true;
        std::uint64_t max_states=4'000'000;
    };

private:
    struct Request { int l,r,id; };
    struct Symbols { std::vector<int> ids;int count=0; };

    template<bool Dense> class Sam {
        using Next=std::conditional_t<Dense,std::array<int,26>,std::map<int,int>>;
        struct Node { Next edges{}; int len=0,link=-1; };
        std::vector<Node> t;
        int last=0;
        int get(int p,int c) const {
            if constexpr(Dense)return t[p].edges[c];
            else{
                auto it=t[p].edges.find(c);
                return it==t[p].edges.end()?0:it->second;
            }
        }
        void set(int p,int c,int v){
            if constexpr(Dense)t[p].edges[c]=v;
            else t[p].edges.insert_or_assign(c,v);
        }
    public:
        Sam(int n,std::uint64_t budget){
            std::uint64_t reserve=2*std::uint64_t(n)+1;
            if(reserve>budget)throw std::length_error("distinct substring automaton state budget exceeded");
            t.reserve(reserve);t.emplace_back();
        }
        void clear(){t.resize(1);t[0]=Node{};last=0;}
        int size() const {return int(t.size());}
        int len(int p) const {return t[p].len;}
        int link(int p) const {return t[p].link;}
        int add(int c){
            int cur=int(t.size());t.emplace_back();t[cur].len=t[last].len+1;
            int p=last;
            while(p>=0 && !get(p,c)){set(p,c,cur);p=t[p].link;}
            if(p<0)t[cur].link=0;
            else{
                int q=get(p,c);
                if(t[p].len+1==t[q].len)t[cur].link=q;
                else{
                    int clone=int(t.size());t.push_back(t[q]);t[clone].len=t[p].len+1;
                    while(p>=0 && get(p,c)==q){set(p,c,clone);p=t[p].link;}
                    t[q].link=t[cur].link=clone;
                }
            }
            return last=cur;
        }
    };

    template<bool Lengths> class Fenwick {
        struct Event { std::array<Wide,Lengths?4:2> moment{}; };
        std::vector<Event> tree;
        static Wide tri(Wide t){return t*(t-1)/2;}
        void ev(int x,int end,int delta){
            Event d;
            d.moment[0]=delta;d.moment[1]=Wide(delta)*x;
            if constexpr(Lengths){
                d.moment[2]=Wide(delta)*(end+1);
                d.moment[3]=Wide(delta)*(Wide(end+1)*x-tri(x));
            }
            for(std::size_t i=std::size_t(x)+1;i<tree.size();i+=i&-i)
                for(std::size_t k=0;k<d.moment.size();++k)tree[i].moment[k]+=d.moment[k];
        }
    public:
        explicit Fenwick(int n):tree(std::size_t(n)+2){}
        void add(int l,int r,int end,int delta){ev(l,end,delta);ev(r,end,-delta);}
        Result prefix(int t) const {
            Event p;
            for(int i=t;i;i&=i-1)
                for(std::size_t k=0;k<p.moment.size();++k)p.moment[k]+=tree[i].moment[k];
            Wide count=p.moment[0]*t-p.moment[1],len=0;
            if constexpr(Lengths)len=-p.moment[0]*tri(t)+p.moment[2]*t-p.moment[3];
            return {Count(count),len};
        }
    };

    template<bool Dense>
    static void grouped(const std::vector<int>& a,std::vector<Request>& q,bool reverse,
                        const Options& o,std::vector<Result>& out) {
        const int n=int(a.size());int nmax=0;
        for(auto& z:q){
            if(reverse){int l=z.l;z.l=n-z.r;z.r=n-l;}
            nmax=std::max(nmax,z.r-z.l);
        }
        std::sort(q.begin(),q.end(),[](Request x,Request y){return x.l!=y.l?x.l<y.l:x.r<y.r;});
        Sam<Dense> sam(nmax,o.max_states);
        int l=-1,end=0;Result score;
        for(auto z:q){
            if(z.l!=l){sam.clear();l=end=z.l;score={};}
            while(end<z.r){
                int r=end++;int v=sam.add(a[reverse?n-1-r:r]);
                int low=std::max(o.min_length,sam.len(sam.link(v))+1);
                int high=std::min(o.max_length,sam.len(v));
                if(low<=high){
                    score.count+=high-low+1;
                    if(o.sum_lengths)score.total_length+=(Wide(low)+high)*(high-low+1)/2;
                }
            }
            out[z.id]=score;
        }
    }
    static void one_length(const std::vector<int>& a,const std::vector<Request>& q,
                           const Options& o,std::vector<Result>& out) {
        const int n=int(a.size()),k=o.min_length;
        std::vector<int> keys;
        if(k==1)keys=a;
        else{
            const eez::daily::SuffixIndex suffix(std::span<const int>{a});
            auto order=suffix.suffix_array(),lcp=suffix.adjacent_lcp();
            keys.resize(n-k+1);
            int c=0;
            for(int i=0;i<n;++i){
                if(i && lcp[i-1]<k)++c;
                if(order[i]<=n-k)keys[order[i]]=c;
            }
        }
        std::vector<std::pair<std::size_t,std::size_t>> windows;windows.reserve(q.size());
        for(auto z:q)windows.emplace_back(z.l,z.r-k+1);
        auto result=eez::daily::offline_distinct_count(keys,windows);
        for(std::size_t i=0;i<q.size();++i)
            out[q[i].id]={Count(result[i]),o.sum_lengths?Wide(result[i])*k:0};
    }
    template<bool Dense,bool Lengths>
    static void batched(const std::vector<int>& a,const std::vector<Request>& q,
                        const Options& o,std::vector<Result>& out) {
        const int n=int(a.size());
        std::vector<int> terminal(n),len,link;
        {
            Sam<Dense> sam(n,o.max_states);
            for(int i=0;i<n;++i)terminal[i]=sam.add(a[i]);
            len.resize(sam.size());link.resize(sam.size());
            for(int i=0;i<sam.size();++i){len[i]=sam.len(i);link[i]=sam.link(i);}
        }
        const int m=int(len.size());
        std::vector<int> ord{0},heavy(m,-1);
        ord.reserve(m);
        {
            std::vector<int> first(m,-1),next(m,-1),size(m,1);
            for(int i=1;i<m;++i){next[i]=first[link[i]];first[link[i]]=i;}
            for(int i=0;i<m;++i)for(int v=first[ord[i]];v>=0;v=next[v])ord.push_back(v);
            for(int i=m;i--;){
                int v=ord[i];
                for(int c=first[v];c>=0;c=next[c]){
                    size[v]+=size[c];
                    if(heavy[v]<0 || size[c]>size[heavy[v]])heavy[v]=c;
                }
            }
        }
        struct Color { int l,r,end; };
        struct Chain { int start,used; };
        std::vector<Chain> chains;
        std::vector<Color> data(m);
        std::vector<int> flat,pos(m),chain_id(m);
        flat.reserve(m);
        for(int v:ord){
            if(v && heavy[link[v]]==v)continue;
            int start=int(flat.size()),id=int(chains.size());
            for(;v>=0;v=heavy[v]){chain_id[v]=id;pos[v]=int(flat.size());flat.push_back(v);}
            chains.push_back({start,1});
            data[start]={start,int(flat.size()),-1};
        }
        std::vector<int> queries(n+1,-1),next(q.size(),-1);
        for(int i=0;i<int(q.size());++i){next[i]=queries[q[i].r];queries[q[i].r]=i;}
        Fenwick<Lengths> bit(n);
        auto update=[&](int end,int low,int high,int delta){
            low=std::max(low,o.min_length);high=std::min(high,o.max_length);
            if(low<=high)bit.add(end-high+1,end-low+2,end,delta);
        };
        for(int r=0;r<n;++r){
            for(int v=terminal[r];v>=0;){
                auto& c=chains[chain_id[v]];
                const int stop=pos[v]+1,head=c.start;
                while(c.used){
                    auto& b=data[head+c.used-1];
                    if(b.l>=stop)break;
                    int end=std::min(b.r,stop);
                    if(b.end>=0){
                        int x=flat[b.l],y=flat[end-1];
                        update(b.end,link[x]>=0?len[link[x]]+1:1,len[y],-1);
                    }
                    if(end==b.r)--c.used;
                    else {b.l=end;break;}
                }
                data[head+c.used++]={head,stop,r};
                v=link[flat[head]];
            }
            update(r,1,r+1,1);
            if(queries[r+1]>=0){
                auto hi=bit.prefix(r+1);
                for(int i=queries[r+1];i>=0;i=next[i]){
                    auto lo=bit.prefix(q[i].l);
                    out[q[i].id]={hi.count-lo.count,hi.total_length-lo.total_length};
                }
            }
        }
    }

    template<class F> static std::vector<Result> run(std::size_t size,std::span<const Query> q,
                                                       const Options& o,F encode){
        constexpr auto max=std::size_t(std::numeric_limits<int>::max());
        if(size>=max/2 || q.size()>=max)throw std::length_error("distinct substring index too large");
        if(o.min_length<1 || o.max_length<o.min_length)throw std::invalid_argument("invalid substring length band");
        std::vector<Result> out(q.size());
        std::vector<Request> active;
        int lo=int(size),hi=0;
        for(int i=0;i<int(q.size());++i){
            auto x=q[i];
            if(x.l<0 || x.r<x.l || x.r>int(size))throw std::out_of_range("distinct substring window");
            if(x.r-x.l<o.min_length)continue;
            active.push_back({x.l,x.r,i});lo=std::min(lo,x.l);hi=std::max(hi,x.r);
        }
        if(active.empty())return out;
        const int n=hi-lo;
        for(auto& x:active){x.l-=lo;x.r-=lo;}
        auto [symbols,alphabet]=encode(lo,hi);
        std::uint64_t left=0,right=0;
        {
            std::vector<int> mx(n+1),mn(n+1);std::iota(mn.begin(),mn.end(),0);
            for(auto x:active){mx[x.l]=std::max(mx[x.l],x.r-x.l);mn[x.r]=std::min(mn[x.r],x.l);}
            for(int i=0;i<=n;++i){left+=mx[i];right+=i-mn[i];}
        }
        if(std::min(left,right)<=std::uint64_t(n)*(4+std::bit_width(unsigned(n)))){
            if(alphabet<=26)grouped<true>(symbols,active,right<left,o,out);
            else grouped<false>(symbols,active,right<left,o,out);
        }else if(o.min_length==o.max_length)one_length(symbols,active,o,out);
        else if(alphabet<=26){
            if(o.sum_lengths)batched<true,true>(symbols,active,o,out);
            else batched<true,false>(symbols,active,o,out);
        }else{
            if(o.sum_lengths)batched<false,true>(symbols,active,o,out);
            else batched<false,false>(symbols,active,o,out);
        }
        return out;
    }

public:
    static std::vector<Result> solve(std::string_view s,std::span<const Query> q,Options o){
        return run(s.size(),q,o,[&](int l,int r){
            Symbols x;x.ids.resize(r-l);
            std::array<int,256> rank;rank.fill(-1);
            for(int i=l;i<r;++i){
                int& c=rank[static_cast<unsigned char>(s[i])];if(c<0)c=x.count++;
                x.ids[i-l]=c;
            }
            return x;
        });
    }
    static std::vector<Result> solve(std::string_view s,std::span<const Query> q){
        return solve(s,q,Options{});
    }
    template<std::integral T,std::size_t Extent>
        requires (sizeof(T)<=sizeof(std::uint64_t))
    static std::vector<Result> solve(std::span<T,Extent> a,std::span<const Query> q,Options o) {
        return run(a.size(),q,o,[&](int l,int r){
            Symbols x; x.ids.resize(r-l);
            const auto [lo,hi]=std::minmax_element(a.begin()+l,a.begin()+r);
            const Wide spread=Wide(*hi)-*lo;
            if(spread<Wide(r-l)*2){
                std::vector<int> rank(std::size_t(spread)+1,-1);
                for(int i=l;i<r;++i){
                    int& c=rank[std::size_t(Wide(a[i])-*lo)];if(c<0)c=x.count++;
                    x.ids[i-l]=c;
                }
            }else{
                std::vector<int> order(r-l);std::iota(order.begin(),order.end(),l);
                std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});
                for(int i=0;i<r-l;++i){
                    if(!i || a[order[i]]!=a[order[i-1]])++x.count;
                    x.ids[order[i]-l]=x.count-1;
                }
            }
            return x;
        });
    }
    template<std::integral T,std::size_t Extent>
        requires (sizeof(T)<=sizeof(std::uint64_t))
    static std::vector<Result> solve(std::span<T,Extent> a,std::span<const Query> q) {
        return solve(a,q,Options{});
    }
};
} // namespace eez::fast
