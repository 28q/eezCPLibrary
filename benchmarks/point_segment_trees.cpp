#include "../fast/data-structure/BitSegmentTree.hpp"
#include "../fast/data-structure/Int32MinTree.hpp"
#include <atcoder/segtree>
#include <algorithm>
#include <array>
#include <climits>
#include <type_traits>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>
struct Aff { unsigned a,b; };
Aff op(Aff x,Aff y){constexpr unsigned P=998244353;return {
    static_cast<unsigned>(1ull*x.a*y.a%P),
    static_cast<unsigned>((1ull*x.b*y.a+y.b)%P)};}
Aff id(){return {1,0};}
int mn(int a,int b){return std::min(a,b);}
int inf(){return INT_MAX;}
using inttree=atcoder::segtree<int,mn,inf>;
using bitint=eez::fast::BitSegmentTree<int,mn,inf>;
using acctree=atcoder::segtree<Aff,op,id>;
using bitacc=eez::fast::BitSegmentTree<Aff,op,id>;
using simd=eez::fast::Int32MinTree;
unsigned long long hashval(Aff a){return (1ull*a.a<<32)|a.b;}
unsigned long long hashval(int a){return static_cast<unsigned>(a);}
template<class T> T val(unsigned a,unsigned b);
template<> Aff val<Aff>(unsigned a,unsigned b){return{a%998244353,b%998244353};}
template<> int val<int>(unsigned a, unsigned){return static_cast<int>(a);}
struct Q{int l,r;unsigned a,b;int type;};
using C=std::chrono::steady_clock;
template<class F> auto run(F fn){
    auto t=C::now();auto h=fn();
    return std::pair{std::chrono::duration<double>(C::now()-t).count(),h};
}
template<class Tree,class T>
auto operate(const std::vector<T>& v,const std::vector<Q>& ts,std::vector<unsigned long long>& output){
    auto t0=C::now();Tree tree(v); double build=std::chrono::duration<double>(C::now()-t0).count();
    auto [time,h]=run([&]{
        unsigned long long check=0;
        int oi=0;
        for(auto q:ts){
            if(q.type==0){tree.set(q.l,val<T>(q.a,q.b));}
            else if(q.type==1){auto x=hashval(tree.prod(q.l,q.r));output[oi++]=x;check+=x;}
            else if constexpr(std::is_same_v<T,int>){
                if(q.type==2){
                    int lim=static_cast<int>(q.a),x=0;
                    if constexpr (std::is_same_v<Tree,simd>)x=tree.first_less(q.l,lim);
                    else x=tree.max_right(q.l,[&](int y){return y>=lim;});
                    output[oi++]=x;check+=x;
                }else{
                    int lim=static_cast<int>(q.a),x=0;
                    if constexpr (std::is_same_v<Tree,simd>)x=tree.last_less(q.r,lim)+1;
                    else x=tree.min_left(q.r,[&](int y){return y>=lim;});
                    output[oi++]=x;check+=x;
                }
            }
        }
        return check;
    });
    return std::array{build,time,static_cast<double>(h&0xffffu)};
}
int main(int argc,char**argv){
    if(argc<5)return 2;
    int n=std::atoi(argv[1]),ops=std::atoi(argv[2]),updates=std::atoi(argv[3]);
    std::string mode=argv[4];int seed=argc>5?std::atoi(argv[5]):3;
    std::mt19937 rng(seed);
    std::vector<Aff> av(n);std::vector<int> mv(n);
    for(int i=0;i<n;++i){auto a=rng(),b=rng();av[i]=val<Aff>(a,b);mv[i]=val<int>(a,b);}
    bool bad=mode=="minimum",search=mode=="search"||mode=="hit";
    if(bad) std::fill(mv.begin(),mv.end(),0);
    std::uniform_int_distribution<int> any(0,n-1);std::vector<Q> qs;qs.reserve(ops);
    for(int i=0;i<ops;++i){
        int l=any(rng),r=any(rng);if(l>r)std::swap(l,r);
        ++r;
        bool u=(rng()%100)<static_cast<unsigned>(updates);
        int type=u?0:1;
        if(mode=="short")r=std::min(n,l+1+static_cast<int>(rng()%32));
        if(mode=="prefix")l=0;
        if(mode=="dyadic"){int k=rng()%std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(n)))-1);l=(l>>k)<<k;r=std::min(n,l+(1<<k));}
        auto a=static_cast<unsigned>(rng()),b=static_cast<unsigned>(rng());
        if(u){l=any(rng);if(bad)l=n/2,a=(i&1)?0u:static_cast<unsigned>(-i-1);}
        else if (search){type=2+(rng()%2);if(mode=="search")a=static_cast<unsigned>(INT_MIN+(rng()%0x4000));}
        qs.push_back({l,r,a,b,type});
    }
    std::array<std::vector<unsigned long long>,5> output;
    for(auto& o:output)o.resize(ops);
    std::array<std::array<double,3>,5> times{};
    const bool affine=!search&&!bad;
    for(int j=0;j<5;++j){
        switch((seed+j)%5){
            case 0: if(affine)times[0]=operate<acctree>(av,qs,output[0]);break;
            case 1: if(affine)times[1]=operate<bitacc>(av,qs,output[1]);break;
            case 2: times[2]=operate<inttree>(mv,qs,output[2]);break;
            case 3: times[3]=operate<bitint>(mv,qs,output[3]);break;
            case 4: times[4]=operate<simd>(mv,qs,output[4]);break;
        }
    }
    if((affine&&output[0]!=output[1])||output[2]!=output[3]||output[2]!=output[4])std::abort();
    std::printf("%d,%d,%d,%s,%d",n,ops,updates,mode.c_str(),seed);
    for(auto row:times)std::printf(",%.9f,%.9f",row[0],row[1]);
    std::printf("\n");
}
