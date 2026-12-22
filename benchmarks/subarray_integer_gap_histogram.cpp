#include "../fast/data-structure/SubarrayIntegerGapHistogram.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string_view>
using S=eez::fast::SubarrayIntegerGapHistogram;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
struct Labels{
    V keys;
    std::vector<int> id;
    explicit Labels(const V& a) : id(a.size()){
        if(a.empty())return;
        auto [lo,hi]=std::minmax_element(a.begin(),a.end());
        W span=W(*hi)-*lo;
        if(span<=W(a.size())*3){
            std::vector<int> rank(std::size_t(span)+1,-1);
            for(std::size_t i=0;i<a.size();++i){
                int& c=rank[std::size_t(W(a[i])-*lo)];
                if(c<0){c=int(keys.size());keys.push_back(a[i]);}
                id[i]=c;
            }
        }else{
            keys=a;
            std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
            for(std::size_t i=0;i<a.size();++i)id[i]=int(std::lower_bound(keys.begin(),keys.end(),a[i])-keys.begin());
        }
    }
};
static V enumerate(const V& a,int k,S::Options o){
    Labels z(a);
    V result(std::size_t(k)+1);
    int n=int(a.size());
    std::vector<int> last(z.keys.size(),-1);
    // Independent left-to-right exact enumeration with stamped distinctness.
    for(int l=0;l<n;++l){
        I mi=a[l],ma=a[l];int d=0;
        for(int r=l;r<n && r-l<o.max_length;++r){
            int key=z.id[r];
            if(last[key]!=l){last[key]=l;++d;}
            if(r-l+1-d>o.max_duplicate_surplus)break;
            mi=std::min(mi,a[r]);ma=std::max(ma,a[r]);
            W g=W(ma)-mi+1-d;
            if(r-l+1>=o.min_length && g<=k)++result[int(g)];
        }
    }
    return result;
}
static V groups(const V& a,int k,S::Options o){
    Labels z(a);
    int n=int(a.size()),m=int(z.keys.size()),head=-1;
    V result(std::size_t(k)+1);
    std::vector<int> prev(m,-1),next(m,-1),last(m,-1);
    for(int r=0;r<n;++r){
        int id=z.id[r];
        if(id!=head){
            if(prev[id]>=0)next[prev[id]]=next[id];
            if(next[id]>=0)prev[next[id]]=prev[id];
            prev[id]=-1; next[id]=head;
            if(head>=0)prev[head]=id;
            head=id;
        }
        last[id]=r;
        I low=a[r],high=low;
        int l_min=std::max(0,r-std::min(o.max_length,n)+1),l_max=r-o.min_length+1;
        int d=0;
        for(int i=head;i>=0 && last[i]>=l_min;i=next[i]){
            ++d;
            int l=std::max(l_min,r-std::min(o.max_duplicate_surplus,n)+1-d);
            int u=std::min(l_max,last[i]);
            if(next[i]>=0)l=std::max(l,last[next[i]]+1);
            low=std::min(low,z.keys[i]);high=std::max(high,z.keys[i]);
            W gap=W(high)-low+1-d;
            if(l<=u && gap<=k)result[int(gap)]+=u-l+1;
        }
    }
    return result;
}
static void bench(std::string_view name,const V& a,int k,S::Options opts){
    V control=S::solve(a,k,opts);
    std::vector<double> time[3];
    for(int t=0;t<5;++t)for(int j=0;j<3;++j){
        int method=(t+j)%3;
        auto start=std::chrono::steady_clock::now();
        V v=method==0?enumerate(a,k,opts):method==1?groups(a,k,opts):S::solve(a,k,opts);
        time[method].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
        if(v!=control)std::abort();
    }
    for(auto& v:time)std::sort(v.begin(),v.end());
    std::cout<<name<<" N="<<a.size()<<" K="<<k<<" enumeration="<<time[0][2]<<" ms groups="<<time[1][2]
        <<" ms auto="<<time[2][2]<<" ms best_ref_ratio="<<std::min(time[0][2],time[1][2])/time[2][2]<<std::endl;
}
int main(){
    std::mt19937 rng(671021);
    auto sample=[&](int n,int m){V a(n);for(auto& x:a)x=int(rng()%m)-m/2;return a;};
    bench("broad500-k0",sample(16000,500),0,{});
    bench("broad2300-k5",sample(16000,2300),5,{});
    bench("four-labels",sample(12000,4),2,{});
    bench("short",sample(16000,1600),6,{3,12,17});
    bench("length-duplicate-limits",sample(16000,1200),6,{11,1800,200});
    bench("broad-k32",sample(14000,1250),32,{});
    bench("medium-labels",sample(25000,24),64,{});
    bench("unique-window-limit",sample(15000,1024),32,{1,INT32_MAX,0});
    bench("very-wide-k",sample(6000,3000),1200,{});
}
