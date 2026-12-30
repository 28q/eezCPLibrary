---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/DynamicWaveletMatrix.hpp
    title: "\u52D5\u7684 Wavelet Matrix\uFF08\u633F\u5165\u30FB\u524A\u9664\u30FB\u533A\
      \u9593\u9806\u4F4D\u30FB\u5024\u57DF\u983B\u5EA6\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/fast_dynamic_wavelet_matrix.cpp\"\n#include <fast/data-structure/DynamicWaveletMatrix.hpp>\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iostream>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <tuple>\n#include <type_traits>\n#include <vector>\n\
    namespace {\nstd::uint64_t checks=0;\nvoid eq(bool ok, const char* what, int n=0,\
    \ int step=0) {\n    ++checks;\n    if(!ok){std::cerr<<what<<\" N=\"<<n<<\" step=\"\
    <<step<<'\\n';std::abort();}\n}\ntemplate<class T,int B> T random_value(std::mt19937_64&\
    \ g,int profile){\n    using U=std::make_unsigned_t<T>;\n    U m=std::numeric_limits<U>::max();\n\
    \    if constexpr(B<std::numeric_limits<U>::digits)m=(U{1}<<B)-1;\n    const U\
    \ r=U(g());\n    switch(profile%5) {\n    case 0:return T(r&m);\n    case 1:return\
    \ T(r&(m>>3)&31U);\n    case 2:return T(r%9==0?m:0);\n    case 3:return T(r%7==0?0:r%7==1?m:((r&(m>>4))|(m^(m>>4))));\n\
    \    default:return T((r&31U)&m);\n    }\n}\ntemplate<class T,int B> T threshold(std::mt19937_64&\
    \ g,int mode,int i){\n    if constexpr(std::is_signed_v<T>){ if(i%17==0)return\
    \ std::numeric_limits<T>::min(); }\n    if(i%19==0)return std::numeric_limits<T>::max();\n\
    \    if(i%23==0)return T(0);\n    if constexpr(B<std::numeric_limits<T>::digits)\n\
    \        if(i%11==0) return T(std::make_unsigned_t<T>{1}<<B);\n    return random_value<T,B>(g,mode);\n\
    }\ntemplate<class T,int B> void verify_wm(const eez::DynamicWaveletMatrix<T,B>&\
    \ w,\n        const std::vector<T>& a,std::mt19937_64& g,int profile,int step){\n\
    \    const int n=static_cast<int>(a.size());\n    eq(w.size()==n&&w.empty()==a.empty(),\"\
    size\",n,step);\n    const auto p=[&](){return int(g()%(unsigned(n)+1));};\n \
    \   int l=p(),r=p();if(l>r)std::swap(l,r);\n    if(step%5==0){l=0;r=n;}\n    if(step%13==0)r=l;\n\
    \    if(step%7==0&&l<n)r=l+1;\n    const T x=threshold<T,B>(g,profile,step), y=threshold<T,B>(g,profile,step+4);\n\
    \    int lo=0,hi=0,equal=0,lower_other=0,upper_other=0;\n    std::optional<T>\
    \ prev,next;\n    const auto [a0,b0]=std::minmax(x,y);\n    for(int i=l;i<r;++i){\n\
    \        if(a[i]<x){++lo;if(!prev||*prev<a[i])prev=a[i];}\n        else if(a[i]==x)++equal;\n\
    \        else ++hi;\n        if(a[i]>=x&&(!next||a[i]<*next))next=a[i];\n    \
    \    lower_other+=a[i]<a0;upper_other+=a[i]<b0;\n    }\n    eq(w.rank(x,l,r)==equal&&w.count(l,r,x)==equal,\"\
    exact rank\",n,step);\n    const auto c=w.rank_all(l,r,x);eq(c.less==lo&&c.equal==equal&&c.greater==hi,\"\
    rank all\",n,step);\n    eq(w.range_freq(l,r,x)==lo,\"upper bound\",n,step);\n\
    \    const auto cp=w.count_less_pair(l,r,a0,b0);\n    eq(cp==std::pair<int,int>{lower_other,upper_other},\"\
    paired less\",n,step);\n    eq(w.range_freq(l,r,a0,b0)==upper_other-lower_other&&w.range_freq(l,r,b0,a0)==0,\"\
    range count\",n,step);\n    auto nn=w.neighbors(l,r,x);\n    eq(nn.previous==prev&&nn.next==next&&w.prev_value(l,r,x)==prev&&w.next_value(l,r,x)==next,\"\
    neighbors\",n,step);\n    if(l<r){\n        const int k=step%4==0?0:step%4==1?r-l-1:int(g()%unsigned(r-l));\n\
    \        auto v=std::vector<T>(a.begin()+l,a.begin()+r);\n        std::nth_element(v.begin(),v.begin()+k,v.end());\n\
    \        const T best=v[k];\n        int less=0,eqc=0;\n        for(T z:v){less+=z<best;eqc+=z==best;}\n\
    \        const auto hit=w.kth_smallest_with_count(l,r,k);\n        eq(hit.value==best&&hit.less==less&&hit.equal==eqc,\"\
    kth witness\",n,step);\n        eq(w.kth_smallest(l,r,k)==best&&w.kth_largest(l,r,r-l-1-k)==best,\"\
    kth ordinal\",n,step);\n    }\n    if(n){\n        std::vector<int> ids(static_cast<std::size_t>(g()%24));\n\
    \        for(auto& j:ids)j=int(g()%unsigned(n));\n        if(ids.size()>=3){ids[0]=n-1;ids[1]=0;ids[2]=ids[0];}\n\
    \        const auto hits=w.access_many(ids);\n        for(std::size_t j=0;j<hits.size();++j)\n\
    \            eq(hits[j]==a[ids[j]]&&w.get(ids[j])==hits[j]&&w[ids[j]]==hits[j],\"\
    access batch\",n,step);\n    }\n}\ntemplate<class T,int B> void wm(int n,int profile,int\
    \ steps){\n    std::mt19937_64 g(5253491+3419*n+profile+911*B);\n    std::vector<T>\
    \ a(n);for(auto& x:a)x=random_value<T,B>(g,profile);\n    eez::DynamicWaveletMatrix<T,B>\
    \ w(a);\n    w.reserve(n+400);\n    verify_wm<T,B>(w,a,g,profile,0);\n    for(int\
    \ step=1;step<=steps;++step){\n        const int op=int(g()%15);\n        if(a.empty()||op<=2){\n\
    \            const int i=op==1?0:op==2?int(a.size()):int(g()%(a.size()+1));\n\
    \            const T x=random_value<T,B>(g,profile+step%4);\n            if(op==2)w.push_back(x);else\
    \ w.insert(i,x);a.insert(a.begin()+i,x);\n        }else if(op<=4){\n         \
    \   const int i=op==3?int(g()%a.size()):int(a.size()-1);\n            const T\
    \ got=op==3?w.erase(i):w.pop_back();\n            eq(got==a[i],\"erase result\"\
    ,n,step);a.erase(a.begin()+i);\n        }else if(op<=8){\n            const int\
    \ i=int(g()%a.size());\n            const T x=op==8?a[i]:random_value<T,B>(g,profile+step%5);\n\
    \            eq(w.set(i,x)==a[i],\"set result\",n,step);\n            a[i]=x;\n\
    \        }else if(op==9&&step%13==0){w.prepare_queries();}\n        else if(op==10&&step%17==0){w.prepare_quad_queries();}\n\
    \        else if(op==11&&step%61==0){\n            auto copy=w;w.clear();eq(w.empty(),\"\
    clear\");w=std::move(copy);\n        }else if(op==12&&step%79==0){w.build(a);}\n\
    \        if(n<=15000||step%4==0)verify_wm<T,B>(w,a,g,profile,step);\n    }\n \
    \   for(int mode=0;mode<3;++mode) {\n        if(!a.empty()){\n            w.set(int(a.size()/2),T(0));a[a.size()/2]=0;\n\
    \        }\n        if(mode==1)w.prepare_queries();\n        if(mode==2)w.prepare_quad_queries();\n\
    \        for(int rep=0;rep<37;++rep)verify_wm<T,B>(w,a,g,profile,rep);\n    }\n\
    }\nusing Bits=eez::DynamicBitVector;\nvoid bit_check(const Bits& b,const std::vector<std::uint8_t>&\
    \ v,std::mt19937_64& g,int step){\n    const int n=int(v.size());eq(b.size()==n&&b.empty()==v.empty(),\"\
    bit length\",n,step);\n    const auto pos=[&](){return int(g()%(unsigned(n)+1));};\n\
    \    int l=pos(),r=pos();if(l>r)std::swap(l,r);\n    switch(step%9){case 0:l=0;break;case\
    \ 1:r=n;break;case 2:r=l;break;case 3:if(l<n)r=l+1;break;default:break;}\n   \
    \ const int a=std::accumulate(v.begin(),v.begin()+l,0),z=std::accumulate(v.begin()+l,v.begin()+r,a);\n\
    \    eq(b.rank1_pair(l,r)==std::pair<int,int>{a,z}&&b.rank1(l)==a&&b.rank1(r)==z&&\n\
    \       b.count1(l,r)==z-a&&b.rank0(r)==r-z,\"bit rank endpoints\",n,step);\n\
    \    if(n){\n        const int i=step%5==0?n-1:int(g()%unsigned(n));\n       \
    \ const auto p0=std::accumulate(v.begin(),v.begin()+i,0);\n        eq(b.access(i)==bool(v[i])&&b.access_rank(i)==std::pair<bool,int>{bool(v[i]),p0},\"\
    bit access\",n,step);\n        const int ids[]{0,n-1,i,i};bool bv[4];int pr[4];b.access_rank_batch<4>(ids,bv,pr);\n\
    \        for(int j=0;j<4;++j)eq(bv[j]==bool(v[ids[j]])&&pr[j]==std::accumulate(v.begin(),v.begin()+ids[j],0),\"\
    bit batch\",n,step);\n    }\n}\nvoid bits(int n,int mode,int steps){\n    std::mt19937_64\
    \ g(719257+17*n+mode);\n    std::vector<std::uint8_t> v(n);\n    for(auto& x:v)x=std::uint8_t(mode==0?0:mode==1?1:g()%2);\n\
    \    Bits b;b.build(v,mode%2==0);\n    for(int step=0;step<steps;++step){\n  \
    \      const int op=int(g()%12),m=int(v.size());\n        const auto pr=[&](int\
    \ j){return std::accumulate(v.begin(),v.begin()+j,0);};\n        const bool bit=g()%2;\n\
    \        if(!m||op<=2){\n            const int at=op==0?0:op==1?m:int(g()%(unsigned(m)+1));\n\
    \            eq(b.insert_rank(at,bit)==pr(at),\"bit insert\",m,step);v.insert(v.begin()+at,std::uint8_t(bit));\n\
    \        }else if(op<=4){\n            const int at=op==3?m-1:int(g()%unsigned(m));\n\
    \            auto want=std::pair<bool,int>{bool(v[at]),pr(at)};\n            eq(b.erase_rank(at)==want,\"\
    bit erase\",m,step);v.erase(v.begin()+at);\n        }else if(op<=6){\n       \
    \     const int at=int(g()%unsigned(m));auto want=std::pair<bool,int>{bool(v[at]),pr(at)};\n\
    \            eq(b.set_rank(at,bit)==want,\"bit overwrite\",m,step);v[at]=std::uint8_t(bit);\n\
    \        }else if(op<=8){\n            const int from=int(g()%unsigned(m)),to=int(g()%unsigned(m));\n\
    \            auto want=std::pair<bool,int>{bool(v[from]),pr(from)};\n        \
    \    v.erase(v.begin()+from);const int rr=pr(to);v.insert(v.begin()+to,std::uint8_t(bit));\n\
    \            const auto q=b.move_rank(from,to,bit);\n            eq(q.previous==want.first&&q.old_rank==want.second&&q.new_rank==rr,\"\
    bit move\",m,step);\n        }else if(op==9&&step%23==0){b.prepare_queries();}\n\
    \        else if(op==10&&step%73==0){\n            auto a=b.export_packed();\n\
    \            for(int i=0;i<m;i+=1)eq(((a[unsigned(i)/64]>>(i%64))&1)==v[i],\"\
    bit packed\",m,step);\n            auto c=b;c.clear();c.build_packed(a,m,step%2==0);b=std::move(c);\n\
    \        }\n        bit_check(b,v,g,step);\n    }\n}\n\nvoid bit_boundaries(){\n\
    \    constexpr int words=EEZ_BV_WORDS,fan=EEZ_BV_FANOUT,clusters=fan*fan+1;\n\
    \    const int block=std::max(1,words*EEZ_BV_FILL/100)*64;\n    const int count=std::min(115000,clusters*block+73);\n\
    \    std::vector<std::uint8_t> v(count);\n    for(int i=0;i<count;++i)v[i]=std::uint8_t(((i*1709+17)^(i>>4))%31<14);\n\
    \    Bits b;b.build(v,false);\n    std::vector<int> at{0,1,31,32,63,64,65,count};\n\
    \    for(int k:{block,2*block,fan*block,fan*block+block,words*64})\n        for(int\
    \ z:{-1,0,1})if(k+z>=0&&k+z<=count)at.push_back(k+z);\n    for(int j=0;j<9;++j){\n\
    \        std::vector<int> prefix(v.size()+1);\n        for(std::size_t s=0;s<v.size();++s)prefix[s+1]=prefix[s]+v[s];\n\
    \        for(int l:at)for(int r:at)if(l<=r){\n            if(r>b.size())continue;\n\
    \            eq(b.rank1_pair(l,r)==std::pair<int,int>{prefix[l],prefix[r]},\"\
    exact subtree boundary\",count,j);\n        }\n        if(j%3==0)b.prepare_queries();\n\
    \        else if(j%3==1){\n            const auto from=std::min(b.size()-1,block-1+j/3*block);\n\
    \            const auto to=std::min(b.size()-1,block+j/3*block);\n           \
    \ const bool next=!v[from];\n            const bool old=v[from];\n           \
    \ const int pr=prefix[from];\n            v.erase(v.begin()+from);\n         \
    \   const auto rr=std::accumulate(v.begin(),v.begin()+to,0);\n            v.insert(v.begin()+to,std::uint8_t(next));\n\
    \            const auto got=b.move_rank(from,to,next);\n            eq(got.previous==old&&got.old_rank==pr&&got.new_rank==rr,\"\
    exact boundary move\",count,j);\n        }else{\n            const int at0=std::min(b.size()-1,block*fan-1);\n\
    \            b.erase(at0);v.erase(v.begin()+at0);\n            b.insert(at0,true);v.insert(v.begin()+at0,1);\n\
    \        }\n    }\n}\n\n\ntemplate<class T,int W> void bounded_frequency(std::vector<T>\
    \ a,const std::vector<T>& bounds){\n    const int n=int(a.size());\n    const\
    \ std::pair<int,int> windows[]{{0,0},{0,n},{0,64},{63,64},{63,65},{64,128},{127,128},{128,n}};\n\
    \    eez::DynamicWaveletMatrix<T,W> w(a);\n    const auto check=[&](int stage){\n\
    \        for(auto [l,r]:windows)for(T lo:bounds)for(T hi:bounds){\n          \
    \  int expected=0;\n            if(lo<hi)for(int i=l;i<r;++i)expected+=lo<=a[i]&&a[i]<hi;\n\
    \            eq(w.range_freq(l,r,lo,hi)==expected,\"prepared bounded frequency\"\
    ,n,stage);\n        }\n    };\n    check(0);\n    const T next=a[64]==a[0]?a[1]:a[0];\n\
    \    eq(w.set(64,next)==a[64],\"bounded frequency overwrite\",n);\n    a[64]=next;\n\
    \    check(1);\n    w.prepare_queries();check(2);\n    w.prepare_quad_queries();check(3);\n\
    }\nvoid bounded_frequency_cases(){\n    std::vector<int> small(129),close(1025);\n\
    \    for(int i=0;i<int(small.size());++i)small[i]=i%4;\n    for(int i=0;i<int(close.size());++i)close[i]=(1<<26)+(i%71);\n\
    \    bounded_frequency<int,2>(small,{-1,0,1,2,3,4});\n    bounded_frequency<int,31>(close,{-1,0,(1<<26)-1,1<<26,(1<<26)+1,(1<<26)+37,(1<<26)+71});\n\
    \    using U=std::uint64_t;\n    constexpr U top=U(1)<<63, last=std::numeric_limits<U>::max();\n\
    \    std::vector<U> wide(129);\n    const U values[]{0,1,top-1,top,top+1,last-1,last};\n\
    \    for(int i=0;i<int(wide.size());++i)wide[i]=values[i%7];\n    bounded_frequency<U,64>(wide,{0,1,2,top-1,top,top+1,last-1,last});\n\
    \    constexpr int e31=4<<27,f31=5<<27;\n    constexpr U e64=U(2)<<60,f64=U(3)<<60;\n\
    \    // 0100/0101 and 0010/0011 share 3 top bits, not 4. A lower\n    // boundary\
    \ inside either nibble exercises the relative-count route.\n    const int odd_split[]{e31,e31+1,f31-1,f31,f31+1};\n\
    \    const U even_split[]{e64,e64+1,f64-1,f64,f64+1};\n    std::vector<int> odd(129);\n\
    \    for(int i=0;i<int(odd.size());++i)odd[i]=odd_split[i%5];\n    for(int i=0;i<int(wide.size());++i)wide[i]=even_split[i%5];\n\
    \    bounded_frequency<int,31>(odd,{-1,e31,e31+1,f31-1,f31,f31+1,f31+2});\n  \
    \  bounded_frequency<U,64>(wide,{0,e64,e64+1,f64-1,f64,f64+1,f64+2});\n}\n\ntemplate<class\
    \ T,int W> void small_alphabet_build_cases(){\n    using U=std::uint64_t;\n  \
    \  constexpr U mask=~U(0)>>(64-W);\n    std::mt19937_64 rng(8275651937ULL+W);\n\
    \    std::array<T,9> symbols;\n    for(int i=0;i<9;++i)symbols[i]=T((U(i)<<(W-4))|(rng()&(mask>>4)));\n\
    \    for(int n:{4095,4096,4097,16383,16384,16385})for(int d:{1,2,3,6,8,9}){\n\
    \        std::vector<T> a(n);for(int i=0;i<n;++i)a[i]=symbols[rng()%d];\n    \
    \    eez::DynamicWaveletMatrix<T,W> w;\n        w.build_small_alphabet(a);\n \
    \       eq(w.to_vector()==a,\"small alphabet initial\",n,d);\n        const T\
    \ new_value=T(mask);\n        w.insert(64,new_value);a.insert(a.begin()+64,new_value);\n\
    \        eq(w.erase(63)==a[63],\"small alphabet arbitrary erase after build\"\
    ,n,d);\n        a.erase(a.begin()+63);\n        w.prepare_quad_queries();\n  \
    \      eq(w.to_vector()==a,\"small alphabet edit and refresh\",n,d);\n       \
    \ if(d==9){\n            for(int i=0;i<n;++i)a[i]=symbols[i%3];\n            for(int\
    \ j=3;j<9;++j)a[n-2-j]=symbols[j]; // outside the 24 sample positions\n      \
    \      w.build_small_alphabet(a);\n            eq(w.to_vector()==a,\"small alphabet\
    \ late ninth value\",n,d);\n        }\n    }\n}\n\nvoid quad_odd_compatibility(){\n\
    \    constexpr int n=65;\n    const std::vector<std::uint64_t> blocks{0x87fdacc993787008ULL,~std::uint64_t(0)};\n\
    \    eez::QuadIndex<std::uint32_t,1> index;\n    int ones=1;\n    for(int i=0;i<64;++i)ones+=int((blocks[0]>>i)&1);\n\
    \    index.append_binary(blocks,{},n,0,n-ones);\n    for(int i=0;i<n;++i)eq(index.access(i)==((blocks[unsigned(i)/64]>>(i%64))&1),\"\
    odd quad helper\",n,i);\n    eq(index.equal(1,0,n)==ones&&index.less(1,0,n)==n-ones,\"\
    odd quad helper totals\",n);\n}\n\n}\nint main(){\n    quad_odd_compatibility();\n\
    \    bounded_frequency_cases();\n    small_alphabet_build_cases<std::int32_t,31>();\n\
    \    small_alphabet_build_cases<std::uint64_t,64>();\n    bit_boundaries();\n\
    \    // Exercise native pairing at and just above its build threshold, even\n\
    \    // when this is the last pair and no stable scatter is required.\n    wm<std::uint32_t,2>(1024,0,75);\n\
    \    wm<std::uint64_t,2>(1025,0,75);\n    wm<std::uint32_t,3>(1026,0,75);\n  \
    \  wm<std::uint64_t,3>(1027,0,75);\n    const int n[]={0,1,2,7,63,64,65,127,128,129,255,256,257,1023,1024,1025,2048,3263,3264,3265,4095,4096,4097,53248};\n\
    \    for(int k:n)for(int d=0;d<3;++d)bits(k,d,k>20000?141:650);\n    for(std::size_t\
    \ i=0;i<sizeof(n)/sizeof(*n);++i){\n        const int k=n[i],pro=int(i%5);\n \
    \       wm<std::uint32_t,1>(k,pro,190);\n        wm<std::uint32_t,9>(k,pro,300);\n\
    \        wm<std::int32_t,17>(k,pro,300);\n        wm<std::uint32_t,32>(k,pro,190);\n\
    \        wm<std::uint64_t,64>(k,pro,151);\n    }\n    std::cout<<checks<<\" independent\
    \ bitvector and dynamic WM comparisons\\n\";\n}\n"
  code: "#include <fast/data-structure/DynamicWaveletMatrix.hpp>\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <cstdlib>\n#include <iostream>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <tuple>\n#include <type_traits>\n#include <vector>\nnamespace {\nstd::uint64_t\
    \ checks=0;\nvoid eq(bool ok, const char* what, int n=0, int step=0) {\n    ++checks;\n\
    \    if(!ok){std::cerr<<what<<\" N=\"<<n<<\" step=\"<<step<<'\\n';std::abort();}\n\
    }\ntemplate<class T,int B> T random_value(std::mt19937_64& g,int profile){\n \
    \   using U=std::make_unsigned_t<T>;\n    U m=std::numeric_limits<U>::max();\n\
    \    if constexpr(B<std::numeric_limits<U>::digits)m=(U{1}<<B)-1;\n    const U\
    \ r=U(g());\n    switch(profile%5) {\n    case 0:return T(r&m);\n    case 1:return\
    \ T(r&(m>>3)&31U);\n    case 2:return T(r%9==0?m:0);\n    case 3:return T(r%7==0?0:r%7==1?m:((r&(m>>4))|(m^(m>>4))));\n\
    \    default:return T((r&31U)&m);\n    }\n}\ntemplate<class T,int B> T threshold(std::mt19937_64&\
    \ g,int mode,int i){\n    if constexpr(std::is_signed_v<T>){ if(i%17==0)return\
    \ std::numeric_limits<T>::min(); }\n    if(i%19==0)return std::numeric_limits<T>::max();\n\
    \    if(i%23==0)return T(0);\n    if constexpr(B<std::numeric_limits<T>::digits)\n\
    \        if(i%11==0) return T(std::make_unsigned_t<T>{1}<<B);\n    return random_value<T,B>(g,mode);\n\
    }\ntemplate<class T,int B> void verify_wm(const eez::DynamicWaveletMatrix<T,B>&\
    \ w,\n        const std::vector<T>& a,std::mt19937_64& g,int profile,int step){\n\
    \    const int n=static_cast<int>(a.size());\n    eq(w.size()==n&&w.empty()==a.empty(),\"\
    size\",n,step);\n    const auto p=[&](){return int(g()%(unsigned(n)+1));};\n \
    \   int l=p(),r=p();if(l>r)std::swap(l,r);\n    if(step%5==0){l=0;r=n;}\n    if(step%13==0)r=l;\n\
    \    if(step%7==0&&l<n)r=l+1;\n    const T x=threshold<T,B>(g,profile,step), y=threshold<T,B>(g,profile,step+4);\n\
    \    int lo=0,hi=0,equal=0,lower_other=0,upper_other=0;\n    std::optional<T>\
    \ prev,next;\n    const auto [a0,b0]=std::minmax(x,y);\n    for(int i=l;i<r;++i){\n\
    \        if(a[i]<x){++lo;if(!prev||*prev<a[i])prev=a[i];}\n        else if(a[i]==x)++equal;\n\
    \        else ++hi;\n        if(a[i]>=x&&(!next||a[i]<*next))next=a[i];\n    \
    \    lower_other+=a[i]<a0;upper_other+=a[i]<b0;\n    }\n    eq(w.rank(x,l,r)==equal&&w.count(l,r,x)==equal,\"\
    exact rank\",n,step);\n    const auto c=w.rank_all(l,r,x);eq(c.less==lo&&c.equal==equal&&c.greater==hi,\"\
    rank all\",n,step);\n    eq(w.range_freq(l,r,x)==lo,\"upper bound\",n,step);\n\
    \    const auto cp=w.count_less_pair(l,r,a0,b0);\n    eq(cp==std::pair<int,int>{lower_other,upper_other},\"\
    paired less\",n,step);\n    eq(w.range_freq(l,r,a0,b0)==upper_other-lower_other&&w.range_freq(l,r,b0,a0)==0,\"\
    range count\",n,step);\n    auto nn=w.neighbors(l,r,x);\n    eq(nn.previous==prev&&nn.next==next&&w.prev_value(l,r,x)==prev&&w.next_value(l,r,x)==next,\"\
    neighbors\",n,step);\n    if(l<r){\n        const int k=step%4==0?0:step%4==1?r-l-1:int(g()%unsigned(r-l));\n\
    \        auto v=std::vector<T>(a.begin()+l,a.begin()+r);\n        std::nth_element(v.begin(),v.begin()+k,v.end());\n\
    \        const T best=v[k];\n        int less=0,eqc=0;\n        for(T z:v){less+=z<best;eqc+=z==best;}\n\
    \        const auto hit=w.kth_smallest_with_count(l,r,k);\n        eq(hit.value==best&&hit.less==less&&hit.equal==eqc,\"\
    kth witness\",n,step);\n        eq(w.kth_smallest(l,r,k)==best&&w.kth_largest(l,r,r-l-1-k)==best,\"\
    kth ordinal\",n,step);\n    }\n    if(n){\n        std::vector<int> ids(static_cast<std::size_t>(g()%24));\n\
    \        for(auto& j:ids)j=int(g()%unsigned(n));\n        if(ids.size()>=3){ids[0]=n-1;ids[1]=0;ids[2]=ids[0];}\n\
    \        const auto hits=w.access_many(ids);\n        for(std::size_t j=0;j<hits.size();++j)\n\
    \            eq(hits[j]==a[ids[j]]&&w.get(ids[j])==hits[j]&&w[ids[j]]==hits[j],\"\
    access batch\",n,step);\n    }\n}\ntemplate<class T,int B> void wm(int n,int profile,int\
    \ steps){\n    std::mt19937_64 g(5253491+3419*n+profile+911*B);\n    std::vector<T>\
    \ a(n);for(auto& x:a)x=random_value<T,B>(g,profile);\n    eez::DynamicWaveletMatrix<T,B>\
    \ w(a);\n    w.reserve(n+400);\n    verify_wm<T,B>(w,a,g,profile,0);\n    for(int\
    \ step=1;step<=steps;++step){\n        const int op=int(g()%15);\n        if(a.empty()||op<=2){\n\
    \            const int i=op==1?0:op==2?int(a.size()):int(g()%(a.size()+1));\n\
    \            const T x=random_value<T,B>(g,profile+step%4);\n            if(op==2)w.push_back(x);else\
    \ w.insert(i,x);a.insert(a.begin()+i,x);\n        }else if(op<=4){\n         \
    \   const int i=op==3?int(g()%a.size()):int(a.size()-1);\n            const T\
    \ got=op==3?w.erase(i):w.pop_back();\n            eq(got==a[i],\"erase result\"\
    ,n,step);a.erase(a.begin()+i);\n        }else if(op<=8){\n            const int\
    \ i=int(g()%a.size());\n            const T x=op==8?a[i]:random_value<T,B>(g,profile+step%5);\n\
    \            eq(w.set(i,x)==a[i],\"set result\",n,step);\n            a[i]=x;\n\
    \        }else if(op==9&&step%13==0){w.prepare_queries();}\n        else if(op==10&&step%17==0){w.prepare_quad_queries();}\n\
    \        else if(op==11&&step%61==0){\n            auto copy=w;w.clear();eq(w.empty(),\"\
    clear\");w=std::move(copy);\n        }else if(op==12&&step%79==0){w.build(a);}\n\
    \        if(n<=15000||step%4==0)verify_wm<T,B>(w,a,g,profile,step);\n    }\n \
    \   for(int mode=0;mode<3;++mode) {\n        if(!a.empty()){\n            w.set(int(a.size()/2),T(0));a[a.size()/2]=0;\n\
    \        }\n        if(mode==1)w.prepare_queries();\n        if(mode==2)w.prepare_quad_queries();\n\
    \        for(int rep=0;rep<37;++rep)verify_wm<T,B>(w,a,g,profile,rep);\n    }\n\
    }\nusing Bits=eez::DynamicBitVector;\nvoid bit_check(const Bits& b,const std::vector<std::uint8_t>&\
    \ v,std::mt19937_64& g,int step){\n    const int n=int(v.size());eq(b.size()==n&&b.empty()==v.empty(),\"\
    bit length\",n,step);\n    const auto pos=[&](){return int(g()%(unsigned(n)+1));};\n\
    \    int l=pos(),r=pos();if(l>r)std::swap(l,r);\n    switch(step%9){case 0:l=0;break;case\
    \ 1:r=n;break;case 2:r=l;break;case 3:if(l<n)r=l+1;break;default:break;}\n   \
    \ const int a=std::accumulate(v.begin(),v.begin()+l,0),z=std::accumulate(v.begin()+l,v.begin()+r,a);\n\
    \    eq(b.rank1_pair(l,r)==std::pair<int,int>{a,z}&&b.rank1(l)==a&&b.rank1(r)==z&&\n\
    \       b.count1(l,r)==z-a&&b.rank0(r)==r-z,\"bit rank endpoints\",n,step);\n\
    \    if(n){\n        const int i=step%5==0?n-1:int(g()%unsigned(n));\n       \
    \ const auto p0=std::accumulate(v.begin(),v.begin()+i,0);\n        eq(b.access(i)==bool(v[i])&&b.access_rank(i)==std::pair<bool,int>{bool(v[i]),p0},\"\
    bit access\",n,step);\n        const int ids[]{0,n-1,i,i};bool bv[4];int pr[4];b.access_rank_batch<4>(ids,bv,pr);\n\
    \        for(int j=0;j<4;++j)eq(bv[j]==bool(v[ids[j]])&&pr[j]==std::accumulate(v.begin(),v.begin()+ids[j],0),\"\
    bit batch\",n,step);\n    }\n}\nvoid bits(int n,int mode,int steps){\n    std::mt19937_64\
    \ g(719257+17*n+mode);\n    std::vector<std::uint8_t> v(n);\n    for(auto& x:v)x=std::uint8_t(mode==0?0:mode==1?1:g()%2);\n\
    \    Bits b;b.build(v,mode%2==0);\n    for(int step=0;step<steps;++step){\n  \
    \      const int op=int(g()%12),m=int(v.size());\n        const auto pr=[&](int\
    \ j){return std::accumulate(v.begin(),v.begin()+j,0);};\n        const bool bit=g()%2;\n\
    \        if(!m||op<=2){\n            const int at=op==0?0:op==1?m:int(g()%(unsigned(m)+1));\n\
    \            eq(b.insert_rank(at,bit)==pr(at),\"bit insert\",m,step);v.insert(v.begin()+at,std::uint8_t(bit));\n\
    \        }else if(op<=4){\n            const int at=op==3?m-1:int(g()%unsigned(m));\n\
    \            auto want=std::pair<bool,int>{bool(v[at]),pr(at)};\n            eq(b.erase_rank(at)==want,\"\
    bit erase\",m,step);v.erase(v.begin()+at);\n        }else if(op<=6){\n       \
    \     const int at=int(g()%unsigned(m));auto want=std::pair<bool,int>{bool(v[at]),pr(at)};\n\
    \            eq(b.set_rank(at,bit)==want,\"bit overwrite\",m,step);v[at]=std::uint8_t(bit);\n\
    \        }else if(op<=8){\n            const int from=int(g()%unsigned(m)),to=int(g()%unsigned(m));\n\
    \            auto want=std::pair<bool,int>{bool(v[from]),pr(from)};\n        \
    \    v.erase(v.begin()+from);const int rr=pr(to);v.insert(v.begin()+to,std::uint8_t(bit));\n\
    \            const auto q=b.move_rank(from,to,bit);\n            eq(q.previous==want.first&&q.old_rank==want.second&&q.new_rank==rr,\"\
    bit move\",m,step);\n        }else if(op==9&&step%23==0){b.prepare_queries();}\n\
    \        else if(op==10&&step%73==0){\n            auto a=b.export_packed();\n\
    \            for(int i=0;i<m;i+=1)eq(((a[unsigned(i)/64]>>(i%64))&1)==v[i],\"\
    bit packed\",m,step);\n            auto c=b;c.clear();c.build_packed(a,m,step%2==0);b=std::move(c);\n\
    \        }\n        bit_check(b,v,g,step);\n    }\n}\n\nvoid bit_boundaries(){\n\
    \    constexpr int words=EEZ_BV_WORDS,fan=EEZ_BV_FANOUT,clusters=fan*fan+1;\n\
    \    const int block=std::max(1,words*EEZ_BV_FILL/100)*64;\n    const int count=std::min(115000,clusters*block+73);\n\
    \    std::vector<std::uint8_t> v(count);\n    for(int i=0;i<count;++i)v[i]=std::uint8_t(((i*1709+17)^(i>>4))%31<14);\n\
    \    Bits b;b.build(v,false);\n    std::vector<int> at{0,1,31,32,63,64,65,count};\n\
    \    for(int k:{block,2*block,fan*block,fan*block+block,words*64})\n        for(int\
    \ z:{-1,0,1})if(k+z>=0&&k+z<=count)at.push_back(k+z);\n    for(int j=0;j<9;++j){\n\
    \        std::vector<int> prefix(v.size()+1);\n        for(std::size_t s=0;s<v.size();++s)prefix[s+1]=prefix[s]+v[s];\n\
    \        for(int l:at)for(int r:at)if(l<=r){\n            if(r>b.size())continue;\n\
    \            eq(b.rank1_pair(l,r)==std::pair<int,int>{prefix[l],prefix[r]},\"\
    exact subtree boundary\",count,j);\n        }\n        if(j%3==0)b.prepare_queries();\n\
    \        else if(j%3==1){\n            const auto from=std::min(b.size()-1,block-1+j/3*block);\n\
    \            const auto to=std::min(b.size()-1,block+j/3*block);\n           \
    \ const bool next=!v[from];\n            const bool old=v[from];\n           \
    \ const int pr=prefix[from];\n            v.erase(v.begin()+from);\n         \
    \   const auto rr=std::accumulate(v.begin(),v.begin()+to,0);\n            v.insert(v.begin()+to,std::uint8_t(next));\n\
    \            const auto got=b.move_rank(from,to,next);\n            eq(got.previous==old&&got.old_rank==pr&&got.new_rank==rr,\"\
    exact boundary move\",count,j);\n        }else{\n            const int at0=std::min(b.size()-1,block*fan-1);\n\
    \            b.erase(at0);v.erase(v.begin()+at0);\n            b.insert(at0,true);v.insert(v.begin()+at0,1);\n\
    \        }\n    }\n}\n\n\ntemplate<class T,int W> void bounded_frequency(std::vector<T>\
    \ a,const std::vector<T>& bounds){\n    const int n=int(a.size());\n    const\
    \ std::pair<int,int> windows[]{{0,0},{0,n},{0,64},{63,64},{63,65},{64,128},{127,128},{128,n}};\n\
    \    eez::DynamicWaveletMatrix<T,W> w(a);\n    const auto check=[&](int stage){\n\
    \        for(auto [l,r]:windows)for(T lo:bounds)for(T hi:bounds){\n          \
    \  int expected=0;\n            if(lo<hi)for(int i=l;i<r;++i)expected+=lo<=a[i]&&a[i]<hi;\n\
    \            eq(w.range_freq(l,r,lo,hi)==expected,\"prepared bounded frequency\"\
    ,n,stage);\n        }\n    };\n    check(0);\n    const T next=a[64]==a[0]?a[1]:a[0];\n\
    \    eq(w.set(64,next)==a[64],\"bounded frequency overwrite\",n);\n    a[64]=next;\n\
    \    check(1);\n    w.prepare_queries();check(2);\n    w.prepare_quad_queries();check(3);\n\
    }\nvoid bounded_frequency_cases(){\n    std::vector<int> small(129),close(1025);\n\
    \    for(int i=0;i<int(small.size());++i)small[i]=i%4;\n    for(int i=0;i<int(close.size());++i)close[i]=(1<<26)+(i%71);\n\
    \    bounded_frequency<int,2>(small,{-1,0,1,2,3,4});\n    bounded_frequency<int,31>(close,{-1,0,(1<<26)-1,1<<26,(1<<26)+1,(1<<26)+37,(1<<26)+71});\n\
    \    using U=std::uint64_t;\n    constexpr U top=U(1)<<63, last=std::numeric_limits<U>::max();\n\
    \    std::vector<U> wide(129);\n    const U values[]{0,1,top-1,top,top+1,last-1,last};\n\
    \    for(int i=0;i<int(wide.size());++i)wide[i]=values[i%7];\n    bounded_frequency<U,64>(wide,{0,1,2,top-1,top,top+1,last-1,last});\n\
    \    constexpr int e31=4<<27,f31=5<<27;\n    constexpr U e64=U(2)<<60,f64=U(3)<<60;\n\
    \    // 0100/0101 and 0010/0011 share 3 top bits, not 4. A lower\n    // boundary\
    \ inside either nibble exercises the relative-count route.\n    const int odd_split[]{e31,e31+1,f31-1,f31,f31+1};\n\
    \    const U even_split[]{e64,e64+1,f64-1,f64,f64+1};\n    std::vector<int> odd(129);\n\
    \    for(int i=0;i<int(odd.size());++i)odd[i]=odd_split[i%5];\n    for(int i=0;i<int(wide.size());++i)wide[i]=even_split[i%5];\n\
    \    bounded_frequency<int,31>(odd,{-1,e31,e31+1,f31-1,f31,f31+1,f31+2});\n  \
    \  bounded_frequency<U,64>(wide,{0,e64,e64+1,f64-1,f64,f64+1,f64+2});\n}\n\ntemplate<class\
    \ T,int W> void small_alphabet_build_cases(){\n    using U=std::uint64_t;\n  \
    \  constexpr U mask=~U(0)>>(64-W);\n    std::mt19937_64 rng(8275651937ULL+W);\n\
    \    std::array<T,9> symbols;\n    for(int i=0;i<9;++i)symbols[i]=T((U(i)<<(W-4))|(rng()&(mask>>4)));\n\
    \    for(int n:{4095,4096,4097,16383,16384,16385})for(int d:{1,2,3,6,8,9}){\n\
    \        std::vector<T> a(n);for(int i=0;i<n;++i)a[i]=symbols[rng()%d];\n    \
    \    eez::DynamicWaveletMatrix<T,W> w;\n        w.build_small_alphabet(a);\n \
    \       eq(w.to_vector()==a,\"small alphabet initial\",n,d);\n        const T\
    \ new_value=T(mask);\n        w.insert(64,new_value);a.insert(a.begin()+64,new_value);\n\
    \        eq(w.erase(63)==a[63],\"small alphabet arbitrary erase after build\"\
    ,n,d);\n        a.erase(a.begin()+63);\n        w.prepare_quad_queries();\n  \
    \      eq(w.to_vector()==a,\"small alphabet edit and refresh\",n,d);\n       \
    \ if(d==9){\n            for(int i=0;i<n;++i)a[i]=symbols[i%3];\n            for(int\
    \ j=3;j<9;++j)a[n-2-j]=symbols[j]; // outside the 24 sample positions\n      \
    \      w.build_small_alphabet(a);\n            eq(w.to_vector()==a,\"small alphabet\
    \ late ninth value\",n,d);\n        }\n    }\n}\n\nvoid quad_odd_compatibility(){\n\
    \    constexpr int n=65;\n    const std::vector<std::uint64_t> blocks{0x87fdacc993787008ULL,~std::uint64_t(0)};\n\
    \    eez::QuadIndex<std::uint32_t,1> index;\n    int ones=1;\n    for(int i=0;i<64;++i)ones+=int((blocks[0]>>i)&1);\n\
    \    index.append_binary(blocks,{},n,0,n-ones);\n    for(int i=0;i<n;++i)eq(index.access(i)==((blocks[unsigned(i)/64]>>(i%64))&1),\"\
    odd quad helper\",n,i);\n    eq(index.equal(1,0,n)==ones&&index.less(1,0,n)==n-ones,\"\
    odd quad helper totals\",n);\n}\n\n}\nint main(){\n    quad_odd_compatibility();\n\
    \    bounded_frequency_cases();\n    small_alphabet_build_cases<std::int32_t,31>();\n\
    \    small_alphabet_build_cases<std::uint64_t,64>();\n    bit_boundaries();\n\
    \    // Exercise native pairing at and just above its build threshold, even\n\
    \    // when this is the last pair and no stable scatter is required.\n    wm<std::uint32_t,2>(1024,0,75);\n\
    \    wm<std::uint64_t,2>(1025,0,75);\n    wm<std::uint32_t,3>(1026,0,75);\n  \
    \  wm<std::uint64_t,3>(1027,0,75);\n    const int n[]={0,1,2,7,63,64,65,127,128,129,255,256,257,1023,1024,1025,2048,3263,3264,3265,4095,4096,4097,53248};\n\
    \    for(int k:n)for(int d=0;d<3;++d)bits(k,d,k>20000?141:650);\n    for(std::size_t\
    \ i=0;i<sizeof(n)/sizeof(*n);++i){\n        const int k=n[i],pro=int(i%5);\n \
    \       wm<std::uint32_t,1>(k,pro,190);\n        wm<std::uint32_t,9>(k,pro,300);\n\
    \        wm<std::int32_t,17>(k,pro,300);\n        wm<std::uint32_t,32>(k,pro,190);\n\
    \        wm<std::uint64_t,64>(k,pro,151);\n    }\n    std::cout<<checks<<\" independent\
    \ bitvector and dynamic WM comparisons\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/DynamicWaveletMatrix.hpp
  isVerificationFile: false
  path: tests/fast_dynamic_wavelet_matrix.cpp
  requiredBy: []
  timestamp: '2026-12-22 22:48:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_dynamic_wavelet_matrix.cpp
layout: document
redirect_from:
- /library/tests/fast_dynamic_wavelet_matrix.cpp
- /library/tests/fast_dynamic_wavelet_matrix.cpp.html
title: tests/fast_dynamic_wavelet_matrix.cpp
---
