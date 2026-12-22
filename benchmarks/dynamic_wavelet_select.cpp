// Build with -DEEZ_WM_SELECT_REFERENCE='"exact/base/header.hpp"' to compare
// against an independent copy of the actual incumbent in the same process.
#ifdef EEZ_WM_SELECT_REFERENCE
#define eez eez_select_reference
#include EEZ_WM_SELECT_REFERENCE
#undef eez
#endif
#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include "../daily/data-structure/DynamicBitVector.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

using U=std::uint64_t;
using Clock=std::chrono::steady_clock;
struct Op {int l,r,k;U x,old=0;};
struct Run {double build,ms,build_wall,wall;std::vector<int> answers;};

static double cpu_ms(){
#ifdef CLOCK_THREAD_CPUTIME_ID
    timespec t{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)==0)
        return double(t.tv_sec)*1000.0+double(t.tv_nsec)*1e-6;
#endif
    return std::chrono::duration<double,std::milli>(Clock::now().time_since_epoch()).count();
}

template<class M,class T>
static int rank_bisect(const M& w,int l,int r,T x,int k){
    if(k<0||k>=r-l)return -1;
    if(r-l==1)return w.access(l)==x?l:-1;
    const int right=w.rank(x,r);
    if(right<=k)return -1;
    const int left=l?w.rank(x,l):0;
    if(right-left<=k)return -1;
    if(right-left==r-l)return l+k;
    const int goal=left+k;
    for(--r;l<r;){
        const int m=l+(r-l)/2;
        if(w.rank(x,m+1)>goal)r=m;else l=m+1;
    }
    return l;
}

template<class M,class T>
static int direct_scan(const M& w,int l,int r,T x,int k){
    if(k<0||k>=r-l)return -1;
    for(int i=l;i<r;++i)if(w.access(i)==x&&k--==0)return i;
    return -1;
}

enum class Prepare { No, Binary, Quad };
template<int Method,class M,class T>
static Run run(const std::vector<T>& initial,const std::vector<Op>& ops,Prepare prep){
    const auto start=cpu_ms();
    const auto start_wall=Clock::now();
    M w(initial);
    if(prep!=Prepare::Quad){
        const auto x=w.erase(0);
        w.insert(0,x);
        if(prep==Prepare::Binary)w.prepare_queries();
    }else w.prepare_quad_queries();
    const auto built=cpu_ms();
    const auto built_wall=Clock::now();
    std::vector<int> ans;ans.reserve(ops.size());
    for(const auto& q:ops){
        if(q.k==-2){if(w.set(q.l,T(q.x))!=T(q.old))throw std::logic_error("update answer mismatch");continue;}
        if constexpr(Method==0)ans.push_back(rank_bisect(w,q.l,q.r,T(q.x),q.k));
        else if constexpr(Method==1)ans.push_back(w.range_select(q.l,q.r,T(q.x),q.k));
        else ans.push_back(direct_scan(w,q.l,q.r,T(q.x),q.k));
    }
    const auto wall=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
    return {built-start,cpu_ms()-built,wall(built_wall-start_wall),wall(Clock::now()-built_wall),std::move(ans)};
}

static double median(std::vector<double> a){
    std::sort(a.begin(),a.end());return a[a.size()/2];
}

template<class Replay>
static void measure(std::string_view name,int n,int q,int methods,const Replay& replay){
    const int rounds=std::getenv("EEZ_WM_SELECT_QUICK")?3:5;
    std::array<std::vector<double>,3> elapsed,wall,build,build_wall;
    for(int t=0;t<rounds;++t){
        std::array<Run,3> res;
        for(int j=0;j<methods;++j){
            const int z=(t+j)%methods;
            res[z]=replay(z);
        }
        for(int j=0;j<methods;++j){
            if(res[j].answers!=res[0].answers)throw std::logic_error("select answer mismatch");
            elapsed[j].push_back(res[j].ms);build[j].push_back(res[j].build);
            wall[j].push_back(res[j].wall);build_wall[j].push_back(res[j].build_wall);
            if(std::getenv("EEZ_WM_SELECT_RAW"))
                std::cout<<std::fixed<<std::setprecision(3)<<"raw "<<name<<" t="<<t<<" m="<<j
                         <<" cpu="<<res[j].ms<<" wall="<<res[j].wall
                         <<" build_cpu="<<res[j].build<<" build_wall="<<res[j].build_wall<<'\n';
        }
    }
    std::cout<<std::fixed<<std::setprecision(3)<<name<<" N="<<n<<" Q="<<q;
    for(int j=0;j<methods;++j)
        std::cout<<" m"<<j<<"(cpu="<<median(elapsed[j])<<" wall="<<median(wall[j])
                 <<" build_cpu="<<median(build[j])<<" build_wall="<<median(build_wall[j])<<")";
    std::cout<<" exact"<<std::endl;
}

template<class T,int W>
static void compare(std::string_view name,int n,int q,int colors,Prepare prep,int kind){
    if(const char* cases=std::getenv("EEZ_WM_SELECT_CASES");cases&&std::string_view(cases).find(name)==std::string_view::npos)return;
    using New=eez::DynamicWaveletMatrix<T,W>;
#ifdef EEZ_WM_SELECT_REFERENCE
    using Old=eez_select_reference::DynamicWaveletMatrix<T,W>;
#else
    using Old=New;
#endif
    constexpr U mask=~U(0)>>(64-std::min(W,std::numeric_limits<T>::digits));
    std::mt19937_64 rng(8210935137ull+W+n+q);
    const auto draw=[&]()->T{return T((colors?U(rng()%unsigned(colors)):rng())&mask);};
    std::vector<T> initial(n);
    for(auto& x:initial)x=draw();
    auto sample=initial;
    std::vector<Op> ops;
    for(int i=0;i<q;++i){
        if(kind==2&&i%5==0){
            const int p=int(rng()%unsigned(n));const T x=draw();
            ops.push_back({p,0,-2,U(x),U(sample[p])});
            sample[p]=x;
            continue;
        }
        int l=int(rng()%unsigned(n)),r=int(rng()%(U(n)+1));
        if(l>r)std::swap(l,r);
        if(i%7==0){l=0;r=n;}
        if(kind==1||kind==4)r=std::min(n,l+int(rng()%17));
        const T value=kind==3||kind==4?T((U(draw())+193)&mask):
            r!=l&&i%5 ? sample[l+int(rng()%unsigned(r-l))]:draw();
        const int k=kind==3?int(rng()%3):colors>0&&r-l>4*colors?
            int(rng()%unsigned((r-l)/(2*colors)+1)):int(i%11==0);
        ops.push_back({l,r,k,U(value)});
    }
    measure(name,n,q,kind==1||kind==4?3:2,[&](int z){
        if(z==0)return run<0,Old>(initial,ops,prep);
        if(z==1)return run<1,New>(initial,ops,prep);
        return run<2,Old>(initial,ops,prep);
    });
}

struct BitQuery {bool bit;int k;};
template<class B>
static int bit_rank_bisect(const B& bv,bool bit,int k){
    if(k<0)return -1;
    const int n=bv.size(),ones=bv.rank1(n),count=bit?ones:n-ones;
    if(k>=count)return -1;
    if(count==n)return k;
    int l=0,r=n-1;
    while(l<r){
        const int m=l+(r-l)/2,end=m+1,one=bv.rank1(end);
        if((bit?one:end-one)>k)r=m;else l=m+1;
    }
    return l;
}

template<int Method,class BV>
static Run run_bit(const std::vector<std::uint8_t>& a,const std::vector<bool>& bools,const std::vector<BitQuery>& ops,bool prep){
    const auto start=cpu_ms();
    const auto start_wall=Clock::now();
    const auto make=[&](){
        if constexpr(Method==2)return eez::daily::DynamicBitVector(bools);
        else {BV bv;bv.build(a,prep);return bv;}
    };
    const auto bv=make();
    const auto built=cpu_ms();
    const auto built_wall=Clock::now();
    std::vector<int> ans;ans.reserve(ops.size());
    for(const auto& q:ops){
        if constexpr(Method==0)ans.push_back(bit_rank_bisect(bv,q.bit,q.k));
        else if constexpr(Method==1)ans.push_back(q.bit?bv.select1(q.k):bv.select0(q.k));
        else {
            const auto got=q.k<0?std::nullopt:bv.select(std::size_t(q.k),q.bit);
            ans.push_back(got?int(*got):-1);
        }
    }
    const auto wall=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
    return {built-start,cpu_ms()-built,wall(built_wall-start_wall),wall(Clock::now()-built_wall),std::move(ans)};
}

static void compare_bit(std::string_view name,int n,int q,bool prep,int kind){
    if(const char* cases=std::getenv("EEZ_WM_SELECT_CASES");cases&&std::string_view(cases).find(name)==std::string_view::npos)return;
    using New=eez::DynamicBitVector;
#ifdef EEZ_WM_SELECT_REFERENCE
    using Old=eez_select_reference::DynamicBitVector;
#else
    using Old=New;
#endif
    std::mt19937_64 rng(600344001ull+n+q+kind);
    std::vector<std::uint8_t> a(n);
    std::vector<bool> bools(n);
    std::array<int,2> count{};
    for(int i=0;i<n;++i){const bool b=kind==0?(rng()&1)!=0:kind==1?rng()%1024==0:(i/32768)%2==0;a[i]=b;bools[i]=b;++count[b];}
    std::vector<BitQuery> ops;
    for(int i=0;i<q;++i){
        const bool b=(rng()&1)!=0;
        const int k=i%17==0?-1:i%17==1?count[b]:int(rng()%unsigned(std::max(1,count[b])));
        ops.push_back({b,k});
    }
    measure(name,n,q,3,[&](int z){
        if(z==0)return run_bit<0,Old>(a,bools,ops,prep);
        if(z==1)return run_bit<1,New>(a,bools,ops,prep);
        return run_bit<2,New>(a,bools,ops,prep);
    });
}

int main(){
    compare<std::uint32_t,31>("mutable-dupes",80000,12600,32,Prepare::No,0);
    compare<std::uint32_t,31>("binary-dupes",80000,12600,32,Prepare::Binary,0);
    compare<std::uint32_t,31>("quad-dupes",80000,12600,32,Prepare::Quad,0);
    compare<U,64>("mutable-wide",80000,9000,0,Prepare::No,0);
    compare<U,64>("quad-wide",80000,9000,0,Prepare::Quad,0);
    compare<std::uint32_t,31>("mixed-edits",68000,10000,8192,Prepare::No,2);
    compare<std::uint32_t,31>("tiny-narrow",96,18000,3,Prepare::Quad,1);
    compare<std::uint32_t,31>("narrow-quad",120000,14000,16,Prepare::Quad,1);
    compare<std::uint32_t,31>("miss-quad",80000,16000,16,Prepare::Quad,3);
    compare<std::uint32_t,31>("miss-mutable",80000,16000,16,Prepare::No,3);
    compare<std::uint32_t,31>("narrow-miss-quad",80000,16000,16,Prepare::Quad,4);
    compare<std::uint32_t,31>("uniform-quad",90000,10000,1,Prepare::Quad,0);
    compare_bit("bit-dense-mutable",190000,60000,false,0);
    compare_bit("bit-sparse-mutable",190000,60000,false,1);
    compare_bit("bit-clusters-prepared",190000,60000,true,2);
}
