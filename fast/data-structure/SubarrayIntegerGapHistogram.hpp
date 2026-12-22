// https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayIntegerGapHistogram.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayIntegerGapHistogram.hpp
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

// Number of nonempty subarrays by the number of missing integers between
// their minimum and maximum, supporting length and duplicate-surplus bounds.
struct SubarrayIntegerGapHistogram {
    using I64=std::int64_t;
    using Wide=__int128_t;
    using Seq=std::span<const I64>;
    struct Options {
        int min_length=1, max_length=std::numeric_limits<int>::max();
        int max_duplicate_surplus=std::numeric_limits<int>::max();
        std::uint64_t max_count_cells=32'000'000;
    };

private:
    struct Tree {
        int stride;
        std::vector<Wide> mn, lazy;
        std::vector<int> freq;
        Tree(int n,int k) : stride(k+1), mn(2*std::size_t(n)-1),
           lazy(mn.size()),freq(mn.size()*std::size_t(stride)) { init(0,0,n); }
        int* bins(std::size_t p) { return freq.data()+p*std::size_t(stride); }
        static std::size_t right(std::size_t p,int l,int m) {
            return p+2*std::size_t(m-l);
        }
        void init(std::size_t p,int l,int r){
            bins(p)[0]=r-l;
            if(r-l>1){
                int m=l+(r-l)/2;
                init(p+1,l,m);init(right(p,l,m),m,r);
            }
        }
        void push(std::size_t p,std::size_t a,std::size_t b){
            Wide v=lazy[p];
            if(v){mn[a]+=v;mn[b]+=v;lazy[a]+=v;lazy[b]+=v;lazy[p]=0;}
        }
        void pull(std::size_t p,std::size_t a,std::size_t b){
            Wide v=mn[p]=std::min(mn[a],mn[b]);
            if(mn[a]>mn[b])std::swap(a,b);
            int* out=bins(p);int* first=bins(a);int* second=bins(b);
            Wide shift=mn[b]-v;
            if(shift>=stride)std::copy_n(first,stride,out);
            else{
                int d=int(shift);
                std::copy_n(first,d,out);
                for(int j=d;j<stride;++j)out[j]=first[j]+second[j-d];
            }
        }
        void add(std::size_t p,int l,int r,int a,int b,Wide v) {
            if(a<=l && r<=b){mn[p]+=v;lazy[p]+=v;return;}
            int m=l+(r-l)/2;std::size_t q=right(p,l,m);
            push(p,p+1,q);
            if(a<m)add(p+1,l,m,a,b,v);
            if(m<b)add(q,m,r,a,b,v);
            pull(p,p+1,q);
        }
        void accumulate(std::size_t p,int l,int r,int a,int b,std::vector<I64>& out){
            if(a<=l && r<=b){
                if(mn[p]>=stride)return;
                int shift=int(mn[p]);const int* f=bins(p);
                for(int j=shift;j<stride;++j)out[j]+=f[j-shift];
                return;
            }
            int m=l+(r-l)/2;std::size_t q=right(p,l,m);
            push(p,p+1,q);
            if(a<m)accumulate(p+1,l,m,a,b,out);
            if(m<b)accumulate(q,m,r,a,b,out);
        }
    };

    static std::vector<I64> short_windows(Seq a,const std::vector<int>& ids,
          int domain,int k,const Options& o) {
        int n=int(a.size());
        std::vector<I64> ans(std::size_t(k)+1);
        std::vector<int> seen(domain,-1);
        for(int r=0;r<n;++r) {
            I64 low=a[r],high=low;int distinct=0;
            for(int l=r;l>=std::max(0,r-o.max_length+1);--l) {
                int id=ids[l];
                if(seen[id]!=r){seen[id]=r;++distinct;}
                int len=r-l+1;
                if(len-distinct>o.max_duplicate_surplus)break;
                low=std::min(low,a[l]);high=std::max(high,a[l]);
                Wide gap=Wide(high)-low+1-distinct;
                if(len>=o.min_length && gap<=k)++ans[int(gap)];
            }
        }
        return ans;
    }

    static std::vector<I64> small_domain(Seq a,const std::vector<int>& ids,
          int domain,int k,const Options& o) {
        int n=int(a.size());std::vector<I64> ans(std::size_t(k)+1),val(domain);
        std::vector<int> recent,last(domain,-1);recent.reserve(domain);
        for(int r=0;r<n;++r){
            const int id=ids[r];val[id]=a[r];
            auto it=std::find(recent.begin(),recent.end(),id);
            if(it!=recent.end())recent.erase(it);
            recent.insert(recent.begin(),id);last[id]=r;
            int right_start=r-o.min_length+1;
            int left_start=std::max(0,r-o.max_length+1);
            I64 lo=a[r],hi=lo;
            for(int j=0;j<int(recent.size());++j){
                int x=recent[j],d=j+1;
                lo=std::min(lo,val[x]);hi=std::max(hi,val[x]);
                Wide gap=Wide(hi)-lo+1-d;
                if(gap>k)continue;
                int lower=std::max(left_start,r-o.max_duplicate_surplus+1-d);
                if(d<int(recent.size()))lower=std::max(lower,last[recent[d]]+1);
                int upper=std::min(right_start,last[x]);
                if(lower<=upper)ans[int(gap)]+=upper-lower+1;
            }
        }
        return ans;
    }

public:
    static std::vector<I64> solve(Seq a,int k,Options o){
        constexpr int imax=std::numeric_limits<int>::max();
        if(k<0 || o.min_length<1 || o.max_length<o.min_length || o.max_duplicate_surplus<0)
            throw std::invalid_argument("invalid subarray integer gap options");
        if(a.size()>=std::size_t(imax) || k==imax)
            throw std::length_error("subarray integer gap index too large");
        int n=int(a.size());std::uint64_t bins=std::uint64_t(k)+1;
        if(bins>o.max_count_cells)throw std::length_error("subarray gap output exceeds count-cell limit");
        if(o.min_length>n)return std::vector<I64>(bins);
        o.max_length=std::min(o.max_length,n);
        o.max_duplicate_surplus=std::min(o.max_duplicate_surplus,n);
        const auto [min_value,max_value]=std::minmax_element(a.begin(),a.end());
        const Wide span=Wide(*max_value)-*min_value;
        const int effective=int(std::min(Wide(k),span));
        std::vector<int> ids(n);
        int domain=0;
        if(span<3*Wide(n) && span<std::numeric_limits<int>::max()){
            std::vector<int> rank(std::size_t(span)+1,-1);
            for(int i=0;i<n;++i){
                int& d=rank[std::size_t(Wide(a[i])-*min_value)];
                if(d<0)d=domain++;
                ids[i]=d;
            }
        }else{
            std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
            std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});
            for(int j=0;j<n;++j){
                if(!j || a[order[j]]!=a[order[j-1]])++domain;
                ids[order[j]]=domain-1;
            }
        }
        if(n<40 || o.max_length<=14)return short_windows(a,ids,domain,k,o);
        if(domain<=12 || (domain<=64 && domain<=4*(Wide(effective)+1)+2*std::bit_width(unsigned(n))))
            return small_domain(a,ids,domain,k,o);
        const bool limit=o.max_duplicate_surplus<n;
        const bool full=!limit && o.min_length==1 && o.max_length==n;
        std::vector<int> leftmost;
        if(limit){
            leftmost.resize(n);
            std::vector<int> count(domain);
            int l=0,excess=0;
            std::uint64_t work=0;
            for(int r=0;r<n;++r){
                if(++count[ids[r]]>1)++excess;
                while(excess>o.max_duplicate_surplus)if(--count[ids[l++]]>0)--excess;
                leftmost[r]=l;work+=std::min(o.max_length,r-l+1);
            }
            if(work<=std::uint64_t(n)*(effective>=32?128:64))
                return short_windows(a,ids,domain,k,o);
        }
        if(2*std::uint64_t(n)-1>(o.max_count_cells-bins)/(std::uint64_t(effective)+1))
            throw std::length_error("subarray gap histogram exceeds count-cell limit");
        Tree t(n,effective);
        std::vector<I64> ans(bins);
        std::vector<int> high,low,last(domain,-1);
        high.reserve(n);low.reserve(n);
        for(int r=0;r<n;++r){
            while(!high.empty() && a[high.back()]<=a[r]){
                int p=high.back();high.pop_back();
                Wide delta=Wide(a[r])-a[p];
                if(delta)t.add(0,0,n,high.empty()?0:high.back()+1,p+1,delta);
            }
            high.push_back(r);
            while(!low.empty() && a[low.back()]>=a[r]){
                int p=low.back();low.pop_back();
                Wide delta=Wide(a[p])-a[r];
                if(delta)t.add(0,0,n,low.empty()?0:low.back()+1,p+1,delta);
            }
            low.push_back(r);
            int seen=last[ids[r]];last[ids[r]]=r;
            if(seen+1<r)t.add(0,0,n,seen+1,r,-1);
            if(full){
                for(int j=0;j<=effective;++j)ans[j]+=t.bins(0)[j];
                ans[0]-=n-r-1;
            }else{
                int l=std::max(limit?leftmost[r]:0,r-o.max_length+1),u=r-o.min_length+2;
                if(l<u)t.accumulate(0,0,n,l,u,ans);
            }
        }
        return ans;
    }
    static std::vector<I64> solve(Seq a,int k){ return solve(a,k,Options{}); }
};
} // namespace eez::fast
