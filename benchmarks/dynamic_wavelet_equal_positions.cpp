// Optional local archive of the unadapted same-output projection prototype.
#ifdef EEZ_WM_EQUAL_TRIAL_REFERENCE
#define eez eez_equal_mask_trial
#define EEZ_WM_EQUAL_MASK_TRIAL
#include EEZ_WM_EQUAL_TRIAL_REFERENCE
#undef EEZ_WM_EQUAL_MASK_TRIAL
#undef eez
#endif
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
using Clock=std::chrono::steady_clock;
using Mask=std::vector<U>;
double cpu_ms(){
#if defined(CLOCK_THREAD_CPUTIME_ID)
    timespec x{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&x)==0)return double(x.tv_sec)*1000+double(x.tv_nsec)*.000001;
#endif
    return 0;
}
double median(std::vector<double> a){std::sort(a.begin(),a.end());return a[a.size()/2];}
template<class T>
Mask pack(const std::vector<T>& a,int l,int r,T x){
    const auto size=std::size_t(r-l);
    Mask out((size+63)/64);
    for(std::size_t w=0;w<out.size();++w){
        const auto start=64*w,len=std::min(std::size_t(64),size-start);
        U bits=0;
        for(std::size_t j=0;j<len;++j)bits|=U(a[std::size_t(l)+start+j]==x)<<j;
        out[w]=bits;
    }
    return out;
}
template<class W,class T>
Mask from_select(const W& wm,int l,int r,T x){
    Mask out((std::size_t(r-l)+63)/64);
    const int count=wm.rank(x,l,r);
    for(int k=0;k<count;++k){
        const auto pos=wm.range_select(l,r,x,k)-l;
        if(pos<0)throw std::logic_error("select failure");
        out[std::size_t(pos)/64]|=U(1)<<(pos&63);
    }
    return out;
}
template<class W,class T>
Mask from_batch(const W& wm,int l,int r,T x){
    Mask out((std::size_t(r-l)+63)/64);
    std::array<int,256> ids;
    std::array<T,256> values;
    for(int pos=l;pos<r;){
        int len=std::min(int(ids.size()),r-pos);
        for(int j=0;j<len;++j)ids[j]=pos+j;
        wm.access_many(ids.data(),len,values.data());
        for(int j=0;j<len;++j)if(values[j]==x){
            const int index=pos+j-l;
            out[std::size_t(index)/64]|=U(1)<<(index&63);
        }
        pos+=len;
    }
    return out;
}
template<class W,class T>
W setup(const std::vector<T>& a,T valid_mask,int shape){
    W w(a);
    if(shape!=2){
        // Construction may already have installed a quad index. Invalidate
        // it with real edits first, then restore the original trace values.
        for(int k=0;k<int(a.size());k+=std::max(int(a.size())/512,1)){
            if(w.set(k,T(a[k]^valid_mask))!=a[k]||w.set(k,a[k])!=T(a[k]^valid_mask))
                throw std::logic_error("set mismatch");
        }
        if(shape==1)w.prepare_queries();
    }else w.prepare_quad_queries();
    return w;
}

template<class T,int Width>
void probe(const char* name,int n,int count,T target,T valid_mask,int phase,bool small=false,int l=0,int r=-1){
    if(r<0)r=n;
    if(const char* cases=std::getenv("EEZ_WM_CASES");cases&&std::string_view(cases).find(name)==std::string_view::npos)return;
    std::mt19937_64 rng(4188861+n);
    std::vector<T> values(n);
    for(auto& x:values){
        do{ x=T(rng()&U(valid_mask)); if(small)x=T(U(x)%7); }while(x==target);
    }
    std::fill(values.begin()+l,values.begin()+l+count,target);
    std::shuffle(values.begin()+l,values.begin()+r,rng);
    const auto answers=pack(values,l,r,target);
    using W=eez::DynamicWaveletMatrix<T,Width>;
    const auto w=setup<W>(values,valid_mask,phase);
#ifdef EEZ_WM_EQUAL_TRIAL_REFERENCE
    const auto ref=setup<eez_equal_mask_trial::DynamicWaveletMatrix<T,Width>>(values,valid_mask,phase);
#endif
    const auto run=[&](int mode)->Mask{
        if(mode==0)return w.equal_positions_packed(l,r,target);
        if(mode==1)return pack(w.to_vector(),l,r,target);
        if(mode==2)return from_select(w,l,r,target);
        if(mode==3)return from_batch(w,l,r,target);
        if(mode==4)return pack(values,l,r,target);
#ifdef EEZ_WM_EQUAL_TRIAL_REFERENCE
        if(mode==5)return eez_equal_mask_trial::detail::PackedEqualityTrial::get(ref,target);
#endif
        Mask out((std::size_t(r-l)+63)/64);
        for(int i=l;i<r;++i)if(w.access(i)==target)out[(i-l)>>6]|=U(1)<<((i-l)&63);
        return out;
    };
    std::vector<int> modes{0};
    if(r-l>256)modes.push_back(1);
    if(count<=3000)modes.push_back(2);
    if(r-l<=4096)modes.push_back(6);
    if(r-l<n)modes.push_back(3); // A fair baseline for slice-only reads.
    if(const char* more=std::getenv("EEZ_WM_BASELINES");more){
        const std::string_view m=more;
        if(m.find('3')!=m.npos&&r-l==n)modes.push_back(3);
        if(m.find('4')!=m.npos)modes.push_back(4);
#ifdef EEZ_WM_EQUAL_TRIAL_REFERENCE
        if(m.find('5')!=m.npos&&l==0&&r==n)modes.push_back(5);
#endif
    }
    const int k=std::clamp((r-l)?6000/(r-l):100,1,80);
    const int rounds=std::getenv("EEZ_WM_QUICK")?3:5;
    std::array<std::vector<double>,7> times,elapsed;
    for(int i=0;i<rounds;++i){
        for(std::size_t offset=0;offset<modes.size();++offset){
            const int mode=modes[(std::size_t(i)+offset)%modes.size()];
            std::vector<Mask> outputs(k);
            const auto ct=cpu_ms();const auto st=Clock::now();
            for(auto& m:outputs)m=run(mode);
            const double wall=std::chrono::duration<double,std::milli>(Clock::now()-st).count()/k,cpu=(cpu_ms()-ct)/k;
            for(const auto& m:outputs)if(m!=answers)throw std::logic_error("mask mismatch");
            times[mode].push_back(cpu);elapsed[mode].push_back(wall);
            if(std::getenv("EEZ_WM_RAW"))
                std::cout<<name<<" rep="<<i<<" mode="<<mode<<" cpu_ms="<<cpu<<" wall_ms="<<wall<<std::endl;
        }
    }
    std::cout<<name<<" n="<<n<<" matches="<<count<<" phase="<<phase<<" width="<<(r-l);
    for(int mode:modes)std::cout<<" r"<<mode<<'='<<median(times[mode])<<'/'<<median(elapsed[mode]);
    std::cout<<std::endl;
}
}

int main(){
    probe<U,64>("mutable-heavy",180000,171000,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-mid",180000,27000,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-128",180000,128,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-32",180000,32,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-16",180000,16,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-8",180000,8,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-4",180000,4,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-one",180000,1,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-zero",180000,0,UINT64_MAX,UINT64_MAX,0);
    probe<U,64>("mutable-all",180000,180000,UINT64_MAX,UINT64_MAX,0,true);
    probe<U,64>("mutable-smallalphabet",180000,45000,U(7),UINT64_MAX,0,true);
    probe<U,64>("prepared-heavy",180000,171000,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-indexed",180000,27000,UINT64_MAX,UINT64_MAX,1);
    probe<U,64>("prepared-mid",180000,27000,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-256",180000,256,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-32",180000,32,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-16",180000,16,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-8",180000,8,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-4",180000,4,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-one",180000,1,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("prepared-zero",180000,0,UINT64_MAX,UINT64_MAX,2);
    probe<U,64>("mutable-subrange",180000,23000,UINT64_MAX,UINT64_MAX,0,false,19013,103918);
    probe<U,64>("prepared-subrange",180000,27000,UINT64_MAX,UINT64_MAX,2,false,2993,130007);
    probe<U,64>("mutable-narrow4",180000,2,UINT64_MAX,UINT64_MAX,0,false,1773,1777);
    probe<U,64>("mutable-narrow17",180000,4,UINT64_MAX,UINT64_MAX,0,false,1773,1790);
    probe<U,64>("prepared-narrow4",180000,2,UINT64_MAX,UINT64_MAX,2,false,1773,1777);
    probe<U,64>("prepared-narrow17",180000,4,UINT64_MAX,UINT64_MAX,2,false,1773,1790);
    probe<U,64>("prepared-narrow65",180000,17,UINT64_MAX,UINT64_MAX,2,false,1773,1838);
    probe<int,31>("prepared-tiny",65,4,INT_MAX,INT_MAX,2);
    probe<int,31>("prepared-signed-outside",120000,0,-1,INT_MAX,2);
}
