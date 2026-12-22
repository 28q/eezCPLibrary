#include <fast/data-structure/DynamicWaveletMatrix.hpp>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <tuple>
#include <type_traits>
#include <vector>
namespace {
std::uint64_t checks=0;
void eq(bool ok, const char* what, int n=0, int step=0) {
    ++checks;
    if(!ok){std::cerr<<what<<" N="<<n<<" step="<<step<<'\n';std::abort();}
}
template<class T,int B> T random_value(std::mt19937_64& g,int profile){
    using U=std::make_unsigned_t<T>;
    U m=std::numeric_limits<U>::max();
    if constexpr(B<std::numeric_limits<U>::digits)m=(U{1}<<B)-1;
    const U r=U(g());
    switch(profile%5) {
    case 0:return T(r&m);
    case 1:return T(r&(m>>3)&31U);
    case 2:return T(r%9==0?m:0);
    case 3:return T(r%7==0?0:r%7==1?m:((r&(m>>4))|(m^(m>>4))));
    default:return T((r&31U)&m);
    }
}
template<class T,int B> T threshold(std::mt19937_64& g,int mode,int i){
    if constexpr(std::is_signed_v<T>){ if(i%17==0)return std::numeric_limits<T>::min(); }
    if(i%19==0)return std::numeric_limits<T>::max();
    if(i%23==0)return T(0);
    if constexpr(B<std::numeric_limits<T>::digits)
        if(i%11==0) return T(std::make_unsigned_t<T>{1}<<B);
    return random_value<T,B>(g,mode);
}
template<class T,int B> void verify_wm(const eez::DynamicWaveletMatrix<T,B>& w,
        const std::vector<T>& a,std::mt19937_64& g,int profile,int step){
    const int n=static_cast<int>(a.size());
    eq(w.size()==n&&w.empty()==a.empty(),"size",n,step);
    const auto p=[&](){return int(g()%(unsigned(n)+1));};
    int l=p(),r=p();if(l>r)std::swap(l,r);
    if(step%5==0){l=0;r=n;}
    if(step%13==0)r=l;
    if(step%7==0&&l<n)r=l+1;
    const T x=threshold<T,B>(g,profile,step), y=threshold<T,B>(g,profile,step+4);
    int lo=0,hi=0,equal=0,lower_other=0,upper_other=0;
    std::optional<T> prev,next;
    const auto [a0,b0]=std::minmax(x,y);
    for(int i=l;i<r;++i){
        if(a[i]<x){++lo;if(!prev||*prev<a[i])prev=a[i];}
        else if(a[i]==x)++equal;
        else ++hi;
        if(a[i]>=x&&(!next||a[i]<*next))next=a[i];
        lower_other+=a[i]<a0;upper_other+=a[i]<b0;
    }
    eq(w.rank(x,l,r)==equal&&w.count(l,r,x)==equal,"exact rank",n,step);
    const auto c=w.rank_all(l,r,x);eq(c.less==lo&&c.equal==equal&&c.greater==hi,"rank all",n,step);
    eq(w.range_freq(l,r,x)==lo,"upper bound",n,step);
    const auto cp=w.count_less_pair(l,r,a0,b0);
    eq(cp==std::pair<int,int>{lower_other,upper_other},"paired less",n,step);
    eq(w.range_freq(l,r,a0,b0)==upper_other-lower_other&&w.range_freq(l,r,b0,a0)==0,"range count",n,step);
    auto nn=w.neighbors(l,r,x);
    eq(nn.previous==prev&&nn.next==next&&w.prev_value(l,r,x)==prev&&w.next_value(l,r,x)==next,"neighbors",n,step);
    if(l<r){
        const int k=step%4==0?0:step%4==1?r-l-1:int(g()%unsigned(r-l));
        auto v=std::vector<T>(a.begin()+l,a.begin()+r);
        std::nth_element(v.begin(),v.begin()+k,v.end());
        const T best=v[k];
        int less=0,eqc=0;
        for(T z:v){less+=z<best;eqc+=z==best;}
        const auto hit=w.kth_smallest_with_count(l,r,k);
        eq(hit.value==best&&hit.less==less&&hit.equal==eqc,"kth witness",n,step);
        eq(w.kth_smallest(l,r,k)==best&&w.kth_largest(l,r,r-l-1-k)==best,"kth ordinal",n,step);
    }
    if(n){
        std::vector<int> ids(static_cast<std::size_t>(g()%24));
        for(auto& j:ids)j=int(g()%unsigned(n));
        if(ids.size()>=3){ids[0]=n-1;ids[1]=0;ids[2]=ids[0];}
        const auto hits=w.access_many(ids);
        for(std::size_t j=0;j<hits.size();++j)
            eq(hits[j]==a[ids[j]]&&w.get(ids[j])==hits[j]&&w[ids[j]]==hits[j],"access batch",n,step);
    }
}
template<class T,int B> void wm(int n,int profile,int steps){
    std::mt19937_64 g(5253491+3419*n+profile+911*B);
    std::vector<T> a(n);for(auto& x:a)x=random_value<T,B>(g,profile);
    eez::DynamicWaveletMatrix<T,B> w(a);
    w.reserve(n+400);
    verify_wm<T,B>(w,a,g,profile,0);
    for(int step=1;step<=steps;++step){
        const int op=int(g()%15);
        if(a.empty()||op<=2){
            const int i=op==1?0:op==2?int(a.size()):int(g()%(a.size()+1));
            const T x=random_value<T,B>(g,profile+step%4);
            if(op==2)w.push_back(x);else w.insert(i,x);a.insert(a.begin()+i,x);
        }else if(op<=4){
            const int i=op==3?int(g()%a.size()):int(a.size()-1);
            const T got=op==3?w.erase(i):w.pop_back();
            eq(got==a[i],"erase result",n,step);a.erase(a.begin()+i);
        }else if(op<=8){
            const int i=int(g()%a.size());
            const T x=op==8?a[i]:random_value<T,B>(g,profile+step%5);
            eq(w.set(i,x)==a[i],"set result",n,step);
            a[i]=x;
        }else if(op==9&&step%13==0){w.prepare_queries();}
        else if(op==10&&step%17==0){w.prepare_quad_queries();}
        else if(op==11&&step%61==0){
            auto copy=w;w.clear();eq(w.empty(),"clear");w=std::move(copy);
        }else if(op==12&&step%79==0){w.build(a);}
        if(n<=15000||step%4==0)verify_wm<T,B>(w,a,g,profile,step);
    }
    for(int mode=0;mode<3;++mode) {
        if(!a.empty()){
            w.set(int(a.size()/2),T(0));a[a.size()/2]=0;
        }
        if(mode==1)w.prepare_queries();
        if(mode==2)w.prepare_quad_queries();
        for(int rep=0;rep<37;++rep)verify_wm<T,B>(w,a,g,profile,rep);
    }
}
using Bits=eez::DynamicBitVector;
void bit_check(const Bits& b,const std::vector<std::uint8_t>& v,std::mt19937_64& g,int step){
    const int n=int(v.size());eq(b.size()==n&&b.empty()==v.empty(),"bit length",n,step);
    const auto pos=[&](){return int(g()%(unsigned(n)+1));};
    int l=pos(),r=pos();if(l>r)std::swap(l,r);
    switch(step%9){case 0:l=0;break;case 1:r=n;break;case 2:r=l;break;case 3:if(l<n)r=l+1;break;default:break;}
    const int a=std::accumulate(v.begin(),v.begin()+l,0),z=std::accumulate(v.begin()+l,v.begin()+r,a);
    eq(b.rank1_pair(l,r)==std::pair<int,int>{a,z}&&b.rank1(l)==a&&b.rank1(r)==z&&
       b.count1(l,r)==z-a&&b.rank0(r)==r-z,"bit rank endpoints",n,step);
    if(n){
        const int i=step%5==0?n-1:int(g()%unsigned(n));
        const auto p0=std::accumulate(v.begin(),v.begin()+i,0);
        eq(b.access(i)==bool(v[i])&&b.access_rank(i)==std::pair<bool,int>{bool(v[i]),p0},"bit access",n,step);
        const int ids[]{0,n-1,i,i};bool bv[4];int pr[4];b.access_rank_batch<4>(ids,bv,pr);
        for(int j=0;j<4;++j)eq(bv[j]==bool(v[ids[j]])&&pr[j]==std::accumulate(v.begin(),v.begin()+ids[j],0),"bit batch",n,step);
    }
}
void bits(int n,int mode,int steps){
    std::mt19937_64 g(719257+17*n+mode);
    std::vector<std::uint8_t> v(n);
    for(auto& x:v)x=std::uint8_t(mode==0?0:mode==1?1:g()%2);
    Bits b;b.build(v,mode%2==0);
    for(int step=0;step<steps;++step){
        const int op=int(g()%12),m=int(v.size());
        const auto pr=[&](int j){return std::accumulate(v.begin(),v.begin()+j,0);};
        const bool bit=g()%2;
        if(!m||op<=2){
            const int at=op==0?0:op==1?m:int(g()%(unsigned(m)+1));
            eq(b.insert_rank(at,bit)==pr(at),"bit insert",m,step);v.insert(v.begin()+at,std::uint8_t(bit));
        }else if(op<=4){
            const int at=op==3?m-1:int(g()%unsigned(m));
            auto want=std::pair<bool,int>{bool(v[at]),pr(at)};
            eq(b.erase_rank(at)==want,"bit erase",m,step);v.erase(v.begin()+at);
        }else if(op<=6){
            const int at=int(g()%unsigned(m));auto want=std::pair<bool,int>{bool(v[at]),pr(at)};
            eq(b.set_rank(at,bit)==want,"bit overwrite",m,step);v[at]=std::uint8_t(bit);
        }else if(op<=8){
            const int from=int(g()%unsigned(m)),to=int(g()%unsigned(m));
            auto want=std::pair<bool,int>{bool(v[from]),pr(from)};
            v.erase(v.begin()+from);const int rr=pr(to);v.insert(v.begin()+to,std::uint8_t(bit));
            const auto q=b.move_rank(from,to,bit);
            eq(q.previous==want.first&&q.old_rank==want.second&&q.new_rank==rr,"bit move",m,step);
        }else if(op==9&&step%23==0){b.prepare_queries();}
        else if(op==10&&step%73==0){
            auto a=b.export_packed();
            for(int i=0;i<m;i+=1)eq(((a[unsigned(i)/64]>>(i%64))&1)==v[i],"bit packed",m,step);
            auto c=b;c.clear();c.build_packed(a,m,step%2==0);b=std::move(c);
        }
        bit_check(b,v,g,step);
    }
}

void bit_boundaries(){
    constexpr int words=EEZ_BV_WORDS,fan=EEZ_BV_FANOUT,clusters=fan*fan+1;
    const int block=std::max(1,words*EEZ_BV_FILL/100)*64;
    const int count=std::min(115000,clusters*block+73);
    std::vector<std::uint8_t> v(count);
    for(int i=0;i<count;++i)v[i]=std::uint8_t(((i*1709+17)^(i>>4))%31<14);
    Bits b;b.build(v,false);
    std::vector<int> at{0,1,31,32,63,64,65,count};
    for(int k:{block,2*block,fan*block,fan*block+block,words*64})
        for(int z:{-1,0,1})if(k+z>=0&&k+z<=count)at.push_back(k+z);
    for(int j=0;j<9;++j){
        std::vector<int> prefix(v.size()+1);
        for(std::size_t s=0;s<v.size();++s)prefix[s+1]=prefix[s]+v[s];
        for(int l:at)for(int r:at)if(l<=r){
            if(r>b.size())continue;
            eq(b.rank1_pair(l,r)==std::pair<int,int>{prefix[l],prefix[r]},"exact subtree boundary",count,j);
        }
        if(j%3==0)b.prepare_queries();
        else if(j%3==1){
            const auto from=std::min(b.size()-1,block-1+j/3*block);
            const auto to=std::min(b.size()-1,block+j/3*block);
            const bool next=!v[from];
            const bool old=v[from];
            const int pr=prefix[from];
            v.erase(v.begin()+from);
            const auto rr=std::accumulate(v.begin(),v.begin()+to,0);
            v.insert(v.begin()+to,std::uint8_t(next));
            const auto got=b.move_rank(from,to,next);
            eq(got.previous==old&&got.old_rank==pr&&got.new_rank==rr,"exact boundary move",count,j);
        }else{
            const int at0=std::min(b.size()-1,block*fan-1);
            b.erase(at0);v.erase(v.begin()+at0);
            b.insert(at0,true);v.insert(v.begin()+at0,1);
        }
    }
}


template<class T,int W> void bounded_frequency(std::vector<T> a,const std::vector<T>& bounds){
    const int n=int(a.size());
    const std::pair<int,int> windows[]{{0,0},{0,n},{0,64},{63,64},{63,65},{64,128},{127,128},{128,n}};
    eez::DynamicWaveletMatrix<T,W> w(a);
    const auto check=[&](int stage){
        for(auto [l,r]:windows)for(T lo:bounds)for(T hi:bounds){
            int expected=0;
            if(lo<hi)for(int i=l;i<r;++i)expected+=lo<=a[i]&&a[i]<hi;
            eq(w.range_freq(l,r,lo,hi)==expected,"prepared bounded frequency",n,stage);
        }
    };
    check(0);
    const T next=a[64]==a[0]?a[1]:a[0];
    eq(w.set(64,next)==a[64],"bounded frequency overwrite",n);
    a[64]=next;
    check(1);
    w.prepare_queries();check(2);
    w.prepare_quad_queries();check(3);
}
void bounded_frequency_cases(){
    std::vector<int> small(129),close(1025);
    for(int i=0;i<int(small.size());++i)small[i]=i%4;
    for(int i=0;i<int(close.size());++i)close[i]=(1<<26)+(i%71);
    bounded_frequency<int,2>(small,{-1,0,1,2,3,4});
    bounded_frequency<int,31>(close,{-1,0,(1<<26)-1,1<<26,(1<<26)+1,(1<<26)+37,(1<<26)+71});
    using U=std::uint64_t;
    constexpr U top=U(1)<<63, last=std::numeric_limits<U>::max();
    std::vector<U> wide(129);
    const U values[]{0,1,top-1,top,top+1,last-1,last};
    for(int i=0;i<int(wide.size());++i)wide[i]=values[i%7];
    bounded_frequency<U,64>(wide,{0,1,2,top-1,top,top+1,last-1,last});
    constexpr int e31=4<<27,f31=5<<27;
    constexpr U e64=U(2)<<60,f64=U(3)<<60;
    // 0100/0101 and 0010/0011 share 3 top bits, not 4. A lower
    // boundary inside either nibble exercises the relative-count route.
    const int odd_split[]{e31,e31+1,f31-1,f31,f31+1};
    const U even_split[]{e64,e64+1,f64-1,f64,f64+1};
    std::vector<int> odd(129);
    for(int i=0;i<int(odd.size());++i)odd[i]=odd_split[i%5];
    for(int i=0;i<int(wide.size());++i)wide[i]=even_split[i%5];
    bounded_frequency<int,31>(odd,{-1,e31,e31+1,f31-1,f31,f31+1,f31+2});
    bounded_frequency<U,64>(wide,{0,e64,e64+1,f64-1,f64,f64+1,f64+2});
}

template<class T,int W> void small_alphabet_build_cases(){
    using U=std::uint64_t;
    constexpr U mask=~U(0)>>(64-W);
    std::mt19937_64 rng(8275651937ULL+W);
    std::array<T,9> symbols;
    for(int i=0;i<9;++i)symbols[i]=T((U(i)<<(W-4))|(rng()&(mask>>4)));
    for(int n:{4095,4096,4097,16383,16384,16385})for(int d:{1,2,3,6,8,9}){
        std::vector<T> a(n);for(int i=0;i<n;++i)a[i]=symbols[rng()%d];
        eez::DynamicWaveletMatrix<T,W> w;
        w.build_small_alphabet(a);
        eq(w.to_vector()==a,"small alphabet initial",n,d);
        const T new_value=T(mask);
        w.insert(64,new_value);a.insert(a.begin()+64,new_value);
        eq(w.erase(63)==a[63],"small alphabet arbitrary erase after build",n,d);
        a.erase(a.begin()+63);
        w.prepare_quad_queries();
        eq(w.to_vector()==a,"small alphabet edit and refresh",n,d);
        if(d==9){
            for(int i=0;i<n;++i)a[i]=symbols[i%3];
            for(int j=3;j<9;++j)a[n-2-j]=symbols[j]; // outside the 24 sample positions
            w.build_small_alphabet(a);
            eq(w.to_vector()==a,"small alphabet late ninth value",n,d);
        }
    }
}

void quad_odd_compatibility(){
    constexpr int n=65;
    const std::vector<std::uint64_t> blocks{0x87fdacc993787008ULL,~std::uint64_t(0)};
    eez::QuadIndex<std::uint32_t,1> index;
    int ones=1;
    for(int i=0;i<64;++i)ones+=int((blocks[0]>>i)&1);
    index.append_binary(blocks,{},n,0,n-ones);
    for(int i=0;i<n;++i)eq(index.access(i)==((blocks[unsigned(i)/64]>>(i%64))&1),"odd quad helper",n,i);
    eq(index.equal(1,0,n)==ones&&index.less(1,0,n)==n-ones,"odd quad helper totals",n);
}

}
int main(){
    quad_odd_compatibility();
    bounded_frequency_cases();
    small_alphabet_build_cases<std::int32_t,31>();
    small_alphabet_build_cases<std::uint64_t,64>();
    bit_boundaries();
    // Exercise native pairing at and just above its build threshold, even
    // when this is the last pair and no stable scatter is required.
    wm<std::uint32_t,2>(1024,0,75);
    wm<std::uint64_t,2>(1025,0,75);
    wm<std::uint32_t,3>(1026,0,75);
    wm<std::uint64_t,3>(1027,0,75);
    const int n[]={0,1,2,7,63,64,65,127,128,129,255,256,257,1023,1024,1025,2048,3263,3264,3265,4095,4096,4097,53248};
    for(int k:n)for(int d=0;d<3;++d)bits(k,d,k>20000?141:650);
    for(std::size_t i=0;i<sizeof(n)/sizeof(*n);++i){
        const int k=n[i],pro=int(i%5);
        wm<std::uint32_t,1>(k,pro,190);
        wm<std::uint32_t,9>(k,pro,300);
        wm<std::int32_t,17>(k,pro,300);
        wm<std::uint32_t,32>(k,pro,190);
        wm<std::uint64_t,64>(k,pro,151);
    }
    std::cout<<checks<<" independent bitvector and dynamic WM comparisons\n";
}
