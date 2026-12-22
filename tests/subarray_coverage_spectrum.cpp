#include "../fast/data-structure/SubarrayCoverageSpectrum.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using S=eez::fast::SubarrayCoverageSpectrum;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
using R=std::vector<S::Requirement>;
struct Gold {I n=0;W l=0,sq=0,w=0;};
static void small(const V& a,const R& req,const V& left,const V& right){
    int n=int(a.size()),m=int(req.size());
    std::vector<Gold> gold(m+1);
    V mex(n+1);std::vector<W> weighted_mex(n+1);
    for(int l=0;l<n;++l){
        std::map<I,int> freq;
        for(int r=l;r<n;++r){
            ++freq[a[r]];
            int x=0;while(freq[x]>0)++x;
            W w=W(left[l])*right[r];
            ++mex[x];weighted_mex[x]+=w;
            for(int k=0;k<=m;++k){
                if(k && freq[req[k-1].symbol]<req[k-1].min_count)break;
                ++gold[k].n;gold[k].l+=r-l+1;
                gold[k].sq+=W(r-l+1)*(r-l+1);gold[k].w+=w;
            }
        }
    }
    assert(S::mex_histogram(a)==mex);
    assert(S::mex_weighted_histogram(a,left,right)==weighted_mex);
    auto count=S::count(a,req);auto moments=S::moments(a,req);
    auto w=S::weighted(a,req,left,right);
    for(int i=0;i<=m;++i){
        auto p=moments[i];auto g=gold[i];
        assert(count[i]==g.n && p.count==g.n && p.total_length==g.l && p.total_squared_length==g.sq && w[i]==g.w);
    }
}
static I sliding(const V& a,const R& req,int k) {
    std::map<I,int> want,have;for(int j=0;j<k;++j)want[req[j].symbol]=req[j].min_count;
    int remaining=k,r=0,n=int(a.size());I ans=0;
    for(int l=0;l<n;++l){
        while(r<n && remaining){
            const I x=a[r++];auto q=want.find(x);
            if(q!=want.end() && ++have[x]==q->second)--remaining;
        }
        if(remaining)break;
        ans+=n-std::max(l+1,r)+1;
        const I x=a[l];auto q=want.find(x);
        if(q!=want.end() && have[x]--==q->second)++remaining;
    }
    return ans;
}
int main(){
    for(int n=0;n<=7;++n)for(int mask=0;mask<(1<<n);++mask){
        V a(n),l(n),r(n);for(int i=0;i<n;++i){a[i]=(mask>>i)&1;l[i]=2-i;r[i]=a[i]?3:-2;}
        small(a,R{ {0,1},{1,1} },l,r);
        small(a,R{ {1,2},{0,2},{2,1} },l,r);
    }
    std::mt19937_64 gen(612122007);
    for(int t=0;t<1200;++t){
        int n=gen()%32,m=gen()%17,sigma=1+gen()%17;
        I origin=t%5==0?INT64_MIN:t%6==0?INT64_MAX-32:0;
        V a(n),l(n),r(n);R req(m);
        for(auto& x:a)x=origin+I(gen()%sigma);
        for(auto& x:l)x=I(gen()%15)-9;
        for(auto& x:r)x=I(gen()%19)-6;
        for(int j=0;j<m;++j)req[j]={origin+j,1+int(gen()%3)};
        std::shuffle(req.begin(),req.end(),gen);
        small(a,req,l,r);
    }
    for(int n:{64,65,4096,4097,8999,266221}){
        int sigma=n<100?5:35;
        V a(n);R req(sigma);
        for(auto& x:a)x=gen()%sigma;
        for(int j=0;j<sigma;++j)req[j]={j,1+int(gen()%5)};
        std::shuffle(req.begin(),req.end(),gen);
        auto v=S::count(a,req);auto moment=S::moments(a,req);
        auto mex=S::mex_histogram(a);
        for(int k=0;k<=sigma;++k){
            if(n>=100000 && k>8 && k<sigma-2)continue;
            assert(v[k]==sliding(a,req,k) && v[k]==moment[k].count);
        }
        if(n<100000){
            R labels(sigma);
            for(int j=0;j<sigma;++j)labels[j]={j,1};
            auto t=S::count(a,labels);
            for(int k=0;k<sigma;++k)assert(mex[k]==t[k]-t[k+1]);
            assert(mex[sigma]==t[sigma]);
        }
        assert(std::accumulate(mex.begin(),mex.end(),I(0))==I(n)*(n+1)/2);
    }
    small(V{0,1},R{ {0,1},{1,1} },V{1,-1},V{1,-1});
    small(V{0,0},R{ {0,2} },V{INT64_MAX,0},V{0,INT64_MIN});
    small(V{0,1},R{ {0,1},{1,1} },V{INT64_MIN,0},V{INT64_MAX,1});
    bool threw=false;
    try{(void)S::weighted(V{0,1},R{},V{INT64_MAX,INT64_MIN},V{INT64_MIN,INT64_MIN});}
        catch(const std::overflow_error&){threw=true;}
    assert(threw);threw=false;
    try{(void)S::count(V{},R{ {0,1},{0,2} });}catch(const std::invalid_argument&){threw=true;}
    assert(threw);threw=false;
    try{(void)S::moments(V{3},R{ {3,0} });}catch(const std::invalid_argument&){threw=true;}
    assert(threw);threw=false;
    try{(void)S::weighted(V{3},R{},V{2},V{});}catch(const std::invalid_argument&){threw=true;}
    assert(threw);
    std::cout<<"1710 exhaustive/signed/boundary oracles plus six multilevel-bitset sweeps passed\n";
}
