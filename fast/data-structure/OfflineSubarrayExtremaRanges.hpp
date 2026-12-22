// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayExtremaRanges.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayExtremaRanges.hpp
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <deque>
#include <iterator>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Exact minimum/maximum sums over nonempty subarrays in each query range.
struct OfflineSubarrayExtremaRanges {
    using Value = std::int64_t;
    using Wide = __int128_t;
    struct Query { int l, r; };
    struct Result {
        Wide sum_minimum = 0, sum_maximum = 0;
        [[nodiscard]] Wide sum_spread() const { return sum_maximum-sum_minimum; }
        bool operator==(const Result&) const = default;
    };
    enum class Backend { Automatic, Direct, Sweep };
    struct Options {
        int minimum_length = 1;
        int maximum_length = std::numeric_limits<int>::max();
        Backend backend = Backend::Automatic;
    };
    // Bounds all flat int indices and all signed 128-bit tag/Fenwick moments.
    static constexpr int max_size = 1 << 26;

private:
    using W = Value;
    using I = Wide;
    using Ans = std::array<I,2>;
    using Q = Query;
    // Lazy tags integrate the old value before applying any assignment.
    class Tree{
        struct St{
            I cur=0,sum=0,kick=0;W val=0;
            int add=0;bool set=false;
        };
        int n=1;
        std::vector<std::array<St,2>> d;
        void tag(int i,int c,int size,bool set,W val,int mult,I kick){
            auto& x=d[i][c];x.sum+=x.cur*mult+kick*size;
            if(x.set)x.kick+=I(mult)*x.val;else x.add+=mult;
            x.kick+=kick;
            if(set){x.cur=I(val)*size;x.set=true;x.val=val;}
        }
        void push(int i,int l,int m,int r){
            for(int c=0;c<2;++c){
                auto& x=d[i][c];
                if(x.set||x.add||x.kick){
                    tag(i*2,c,m-l,x.set,x.val,x.add,x.kick);
                    tag(i*2+1,c,r-m,x.set,x.val,x.add,x.kick);
                    x.set=false;x.add=0;x.kick=0;
                }
            }
        }
        void pull(int i){for(int c=0;c<2;++c){d[i][c].cur=d[i*2][c].cur+d[i*2+1][c].cur;d[i][c].sum=d[i*2][c].sum+d[i*2+1][c].sum;}}
        void up(int i,int l,int r,int a,int b,int c,W x){
            if(a<=l&&r<=b){
                if(c>=0)tag(i,c,r-l,true,x,0,0);
                else {tag(i,0,r-l,false,0,1,0);tag(i,1,r-l,false,0,1,0);}
                return;
            }
            const int m=(l+r)/2;push(i,l,m,r);
            if(a<m)up(i*2,l,m,a,b,c,x);
            if(m<b)up(i*2+1,m,r,a,b,c,x);
            pull(i);
        }
        Ans get(int x,int l,int r,int a,int b){
            if(a<=l&&r<=b)return {d[x][0].sum,d[x][1].sum};
            const int m=(l+r)/2;push(x,l,m,r);
            Ans p{},q{};if(a<m)p=get(x*2,l,m,a,b);if(m<b)q=get(x*2+1,m,r,a,b);
            return {p[0]+q[0],p[1]+q[1]};
        }
    public:
        explicit Tree(int s){while(n<s)n*=2;d.resize(2*n);}
        void set(int l,int r,int c,W x){if(l<r)up(1,0,n,l,r,c,x);}
        void add(int l,int r){if(l<r)up(1,0,n,l,r,-1,0);}
        Ans ask(int l,int r){return l<r?get(1,0,n,l,r):Ans{};}
    };
    static std::vector<Ans> sweep(std::span<const W> a,std::span<const Q> qs,int K,int U){
        const int n=a.size();
        std::vector<int> first(n+1,-1),next(qs.size(),-1);std::vector<Ans> out(qs.size());
        for(int i=0;i<static_cast<int>(qs.size());++i){const auto [l,r]=qs[i];if(r-l>=K){next[i]=first[r];first[r]=i;}}
        Tree st(n);std::vector<std::pair<W,int>> s[2];
        for(int r=0;r<n;++r){
            const auto x=a[r];
            for(int c=0;c<2;++c){
                int l=r;
                while(!s[c].empty()&&(c?s[c].back().first<=x:s[c].back().first>=x)){l=s[c].back().second;s[c].pop_back();}
                s[c].emplace_back(x,l);st.set(l,r+1,c,x);
            }
            st.add(std::max(0,r+1-U),r-K+2);
            for(int i=first[r+1];i>=0;i=next[i])out[i]=st.ask(qs[i].l,r+1);
        }
        return out;
    }
    static I tri(int n){return n<=0?0:I(n)*(I(n)+1)/2;}
    // Each index owns the intervals for which it is the leftmost extremum.
    static std::vector<Ans> owner(std::span<const W> a,std::span<const Q> qs,int K,int U){
        int width=0;
        for(auto [l,r]:qs)width=std::max(width,r-l);
        std::vector<Ans> out(qs.size());
        std::vector<int> lo(width),hi(width),stk;stk.reserve(width);
        for(int q=0;q<static_cast<int>(qs.size());++q){
            const auto [l,r]=qs[q];
            const int m=r-l;
            if(m<K)continue;
            for(int c=0;c<2;++c){
                stk.clear();
                std::fill_n(hi.begin(),m,m);
                for(int j=0;j<m;++j){
                    while(!stk.empty()&&(c?a[l+stk.back()]<a[l+j]:a[l+stk.back()]>a[l+j])){
                        hi[stk.back()]=j;stk.pop_back();
                    }
                    lo[j]=stk.empty()?0:stk.back()+1;
                    stk.push_back(j);
                }
                I sum=0;
                for(int j=0;j<m;++j){
                    const int x=j-lo[j]+1,y=hi[j]-j;
                    const auto f=[&](int t){return tri(t)-tri(t-x)-tri(t-y)+tri(t-x-y);};
                    sum+=I(a[l+j])*(f(U)-f(K-1));
                }
                out[q][c]=sum;
            }
        }
        return out;
    }
    static std::vector<Ans> fixed(std::span<const W> a,std::span<const Q> qs,int K){
        const int n=a.size();std::vector<Ans> p(n+1),out(qs.size());
        for(int c=0;c<2;++c){
           std::deque<int> z;
           for(int i=0;i<n;++i){
              while(!z.empty()&&(c?a[z.back()]<=a[i]:a[z.back()]>=a[i]))z.pop_back();
              z.push_back(i);
              while(z.front()<=i-K)z.pop_front();
              if(i+1>=K){const int j=i+1-K;p[j+1][c]=p[j][c]+a[z.front()];}
           }
        }
        for(int i=0;i<static_cast<int>(qs.size());++i){
           const auto [l,r]=qs[i];
           if(r-l>=K){const int y=r-K+1;out[i]={p[y][0]-p[l][0],p[y][1]-p[l][1]};}
        }
        return out;
    }
    static std::vector<Ans> shared(std::span<const W> a,std::span<const Q> qs,bool by_right){
        const int n=static_cast<int>(a.size());
        const auto value=[&](int i){return a[by_right?n-1-i:i];};
        std::vector<Ans> p(n+1),out(qs.size());
        for(int c=0;c<2;++c){
            std::vector<std::pair<W,int>> s;I ending=0;
            for(int i=0;i<n;++i){
                const W x=value(i);
                int cnt=1;
                while(!s.empty()&&(c?s.back().first<=x:s.back().first>=x)){
                   auto [w,k]=s.back();s.pop_back();ending-=I(w)*k;cnt+=k;
                }
                s.emplace_back(x,cnt);ending+=I(x)*cnt;p[i+1][c]=p[i][c]+ending;
            }
        }
        for(int i=0;i<static_cast<int>(qs.size());++i)out[i]=p[by_right?n-qs[i].l:qs[i].r];
        return out;
    }
    class Past{
        struct E{I a=0,b=0;};std::vector<E> v;
        void add(int i,I z){const I p=z*i;for(++i;i<int(v.size());i+=i&-i){v[i].a+=z;v[i].b+=p;}}
    public:
        explicit Past(int n):v(n+2){}
        void range(int l,int r,I x){if(x){add(l,x);add(r,-x);}}
        I pre(int t)const{E a;for(int i=t;i;i-=i&-i){a.a+=v[i].a;a.b+=v[i].b;}return a.a*t-a.b;}
    };
    // Retired runs add their completed lifetime; live runs use two prefix moments.
    static std::vector<Ans> clock_fenwick(std::span<const W> a,std::span<const Q> qs){
       const int n=a.size();
       struct Run{int l,birth;W value;I pm,pt;};
       std::vector<int> first(n+1,-1),next(qs.size(),-1);std::vector<Ans> out(qs.size());
       for(int i=0;i<static_cast<int>(qs.size());++i){const auto [l,r]=qs[i];if(l<r){next[i]=first[r];first[r]=i;}}
       for(int c=0;c<2;++c){
          Past past(n);std::vector<Run> st;st.reserve(n);
          for(int r=0;r<n;++r){
             int l=r;const auto x=a[r];
             while(!st.empty()&&(c?st.back().value<=x:st.back().value>=x)){
                 const auto z=st.back();st.pop_back();
                 past.range(z.l,l,I(z.value)*(r-z.birth));l=z.l;
             }
             I pm=0,pt=0;
             if(!st.empty()){
                 const auto y=st.back();const I q=I(l-y.l)*y.value;pm=y.pm+q;pt=y.pt+q*y.birth;
             }
             st.push_back({l,r,x,pm,pt});
             if(first[r+1]<0)continue;
             const auto active=[&](Run h,int t){
                 const I x=I(t-h.l)*h.value;
                 return (r+1)*(h.pm+x)-h.pt-x*h.birth;
             };
             const I total=past.pre(r+1)+active(st.back(),r+1);
             for(int i=first[r+1];i>=0;i=next[i]){
                 const int lq=qs[i].l;
                 auto it=std::prev(std::upper_bound(st.begin(),st.end(),lq,[](int x,Run y){return x<y.l;}));
                 out[i][c]=total-past.pre(lq)-active(*it,lq);
             }
          }
       }
       return out;
    }

public:
    [[nodiscard]] static std::vector<Result>
    solve(std::span<const Value> a, std::span<const Query> queries, Options options) {
        if(a.size()>max_size || queries.size()>max_size)
            throw std::length_error("OfflineSubarrayExtremaRanges: size");
        const int K=options.minimum_length;
        if(K<1 || options.maximum_length<K)
            throw std::invalid_argument("OfflineSubarrayExtremaRanges: length interval");
        if(options.backend!=Backend::Automatic && options.backend!=Backend::Direct &&
           options.backend!=Backend::Sweep)
            throw std::invalid_argument("OfflineSubarrayExtremaRanges: backend");

        std::vector<Result> out(queries.size());
        std::vector<int> ids;
        std::vector<Query> work;
        int lo=static_cast<int>(a.size()), hi=0;
        Wide width_sum=0;
        const int size=static_cast<int>(a.size());
        for(int i=0;i<static_cast<int>(queries.size());++i){
            auto [l,r]=queries[i];
            if(l<0 || l>r || r>size)
                throw std::out_of_range("OfflineSubarrayExtremaRanges: query");
            if(r-l<K)continue;
            lo=std::min(lo,l);hi=std::max(hi,r);
            width_sum+=r-l;
            ids.push_back(i);work.push_back({l,r});
        }
        if(work.empty())return out;
        const int n=hi-lo,U=std::min(options.maximum_length,n);
        const bool unbounded=K==1 && U==n;
        bool same_left=true,same_right=true;
        for(auto& [l,r]:work){
            same_left &= l==lo;same_right &= r==hi;
            l-=lo;r-=lo;
        }
        const auto input=a.subspan(lo,n);
        std::vector<Ans> got;
        if(options.backend==Backend::Direct)
            got=owner(input,work,K,U);
        else if(options.backend==Backend::Sweep)
            got=sweep(input,work,K,U);
        else {
            const Wide linear_budget=Wide(n)+work.size();
            const Wide sweep_budget=linear_budget*std::bit_width(static_cast<unsigned>(n));
            if(width_sum <= ((K==U || (unbounded&&(same_left||same_right))) ?
                             linear_budget : sweep_budget*(unbounded?1:2)))
                got=owner(input,work,K,U);
            else if(K==U)
                got=fixed(input,work,K);
            else if(unbounded)
                got=(same_left||same_right)?shared(input,work,same_right&&!same_left):
                                            clock_fenwick(input,work);
            else
                got=sweep(input,work,K,U);
        }
        for(std::size_t i=0;i<got.size();++i)
            out[ids[i]]={got[i][0],got[i][1]};
        return out;
    }
    [[nodiscard]] static std::vector<Result>
    solve(std::span<const Value> a,std::span<const Query> queries) {
        return solve(a,queries,Options{});
    }
};

} // namespace eez::fast
