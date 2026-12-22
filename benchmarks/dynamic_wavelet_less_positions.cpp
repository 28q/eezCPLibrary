#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {
using U=std::uint64_t;
using M=eez::DynamicWaveletMatrix<U,64>;
using Mask=std::vector<U>;
using Masks=std::vector<Mask>;
using Clock=std::chrono::steady_clock;
double ms(){
#if defined(CLOCK_THREAD_CPUTIME_ID)
    timespec t{};
    if(!clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t))return t.tv_sec*1000.0+t.tv_nsec*.000001;
#endif
    return 0;
}
double med(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}
Mask fill_prefix(int width,int count){
    Mask out((std::size_t(width)+63)/64);
    for(int i=0;i<count/64;++i)out[i]=~U(0);
    if(count&63)out[count/64]=(U(1)<<(count&63))-1;
    return out;
}
Mask pack(const U* a,int width,U bound){
    Mask out((std::size_t(width)+63)/64);
    for(int p=0;p<width;){
        const int k=std::min(64,width-p);
        U word=0;
        for(int j=0;j<k;++j)word|=U(a[p+j]<bound)<<j;
        out[p>>6]=word;p+=k;
    }
    return out;
}
Masks scan_pack(const M& w,int l,int r,const std::vector<U>& bounds,bool slice){
    // Reconstruct at most once for this entire query batch.
    const int width=r-l;
    std::vector<U> values;
    Masks out;
    bool loaded=false;
    for(U b:bounds){
        const int cnt=w.range_freq(l,r,b);
        if(cnt==0||cnt==width){out.push_back(fill_prefix(width,cnt));continue;}
        if(!loaded){
            if(slice){
                values.resize(width);
                std::array<int,256> ids;
                for(int p=0;p<width;){
                    const int k=std::min(256,width-p);
                    for(int j=0;j<k;++j)ids[j]=l+p+j;
                    w.access_many(ids.data(),std::size_t(k),values.data()+p);
                    p+=k;
                }
            }else values=w.to_vector();
            loaded=true;
        }
        out.push_back(pack(values.data()+(slice?0:l),width,b));
    }
    return out;
}
Masks sparse_index(const M& w,int l,int r,const std::vector<U>& bounds){
    const int width=r-l;
    Masks out;
    for(U b:bounds){
        const int cnt=w.range_freq(l,r,b);
        const bool lower=cnt<=width-cnt;
        auto mask=fill_prefix(width,lower?0:width);
        for(int k=lower?0:cnt,end=lower?cnt:width;k<end;){
            const auto item=w.kth_smallest_with_count(l,r,k);
            if(item.less!=k)throw std::logic_error("quantile tie handling");
            for(int j=0;j<item.equal;++j){
                const int p=w.range_select(l,r,item.value,j)-l;
                if(p<0||p>=width)throw std::logic_error("bad index");
                if(lower)mask[p>>6]|=U(1)<<(p&63);
                else mask[p>>6]&=~(U(1)<<(p&63));
            }
            k+=item.equal;
        }
        out.push_back(std::move(mask));
    }
    return out;
}
Masks sorted_index(const M& w,int l,int r,const std::vector<U>& bounds){
    Masks out;
    for(U b:bounds){
        int a=l,z=r;
        while(a<z){const int m=a+(z-a)/2;if(w.access(m)<b)a=m+1;else z=m;}
        out.push_back(fill_prefix(r-l,a-l));
    }
    return out;
}
void probe(const char* name,int n,int l,int r,int q,int prep,int shape){
    if(const char* cases=std::getenv("EEZ_WM_CASES");cases&&std::string_view(cases).find(name)==std::string_view::npos)return;
    std::mt19937_64 rng(106734709+unsigned(shape));
    std::vector<U> a(n),bounds;
    for(auto& x:a)x=shape==1?rng()|(U(1)<<63):shape==3?rng()%7:shape==4?33:rng();
    if(shape==1)for(int j=0;j<9;++j)a[l+(r-l-1)*j/8]=1+j;
    if(shape==2)std::sort(a.begin(),a.end());
    for(int t=0;t<q;++t)
        bounds.push_back(shape==1?64+U(t):shape==3?U(1+t%6):shape==4?U(33+t):
                         q==1?U(0x914932348901ac58):rng());
    if(shape==5&&q>=2){bounds[0]=0;bounds[1]=UINT64_MAX;a[n/2]=UINT64_MAX;}
    Masks want;
    for(U b:bounds)want.push_back(pack(a.data()+l,r-l,b));
    M matrix(a);
    if(prep!=2){
        for(int i=0;i<n;i+=std::max(1,n/512)){
            if(matrix.set(i,~a[i])!=a[i]||matrix.set(i,a[i])!=~a[i])
                throw std::logic_error("mutation mismatch");
        }
        if(prep==1)matrix.prepare_queries();
    }else matrix.prepare_quad_queries();
    std::vector<int> modes{0,4};
    if(r-l>256)modes.push_back(1); // Not competitive on a tiny proper slice.
    if(r-l!=n)modes.push_back(2);
    if(r-l<=64)modes.push_back(6);
    if(shape==1||shape==4)modes.push_back(3);
    if(shape==2)modes.push_back(5);
    const auto run=[&](int mode){
        if(mode==1)return scan_pack(matrix,l,r,bounds,false);
        if(mode==2)return scan_pack(matrix,l,r,bounds,true);
        if(mode==3)return sparse_index(matrix,l,r,bounds);
        if(mode==5)return sorted_index(matrix,l,r,bounds);
        if(mode==6){
            Masks masks;
            for(U b:bounds){
                U word=0; // Width at most 64: no intermediate array or rank precheck.
                for(int i=l;i<r;++i)word|=U(matrix.access(i)<b)<<(i-l);
                masks.push_back({word});
            }
            return masks;
        }
        Masks out;
        for(U b:bounds)
            out.push_back(mode==0?matrix.less_positions_packed(l,r,b):pack(a.data()+l,r-l,b));
        return out;
    };
    std::array<std::vector<double>,7> time,wall;
    const int rounds=std::getenv("EEZ_WM_QUICK")?3:5;
    const int reps=std::clamp(8000/((r-l)*q),1,80);
    for(int t=0;t<rounds;++t)for(std::size_t i=0;i<modes.size();++i){
        const int mode=modes[(std::size_t(t)+i)%modes.size()];
        std::vector<Masks> results(reps);
        const auto start=Clock::now();const double now=ms();
        for(auto& result:results)result=run(mode);
        const double cpu=(ms()-now)/reps,elapsed=std::chrono::duration<double,std::milli>(Clock::now()-start).count()/reps;
        for(const auto& result:results)if(result!=want)throw std::logic_error("threshold bitmap mismatch");
        time[mode].push_back(cpu);wall[mode].push_back(elapsed);
        if(std::getenv("EEZ_WM_RAW"))
            std::cout<<"raw "<<name<<" rep="<<t<<" mode="<<mode<<" cpu="<<cpu<<" wall="<<elapsed<<std::endl;
    }
    std::cout<<name<<" n="<<n<<" width="<<r-l<<" bounds="<<q;
    for(int m:modes)std::cout<<" r"<<m<<'='<<med(time[m])<<'/'<<med(wall[m]);
    std::cout<<" exact"<<std::endl;
}
}
int main(){
    probe("mutable-full",160000,0,160000,1,0,0);
    probe("mutable-subrange",160000,17977,90307,1,0,0);
    probe("binary-full",160000,0,160000,1,1,0);
    probe("prepared-full",160000,0,160000,1,2,0);
    probe("prepared-subrange",160000,313,129988,1,2,0);
    probe("prepared-repeated16",160000,0,160000,16,2,0);
    probe("prepared-repeated64",160000,0,160000,64,2,5);
    probe("mutable-repeated16",130000,0,130000,16,0,0);
    probe("prepared-sparse",160000,0,160000,1,2,1);
    probe("prepared-sorted",160000,0,160000,1,2,2);
    probe("prepared-lowalphabet",160000,0,160000,4,2,3);
    probe("prepared-uniform",160000,0,160000,2,2,4);
    probe("mutable-narrow17",160000,12811,12828,1,0,0);
    probe("prepared-narrow17",160000,12811,12828,1,2,0);
    probe("prepared-narrow4",160000,12811,12815,1,2,0);
}
