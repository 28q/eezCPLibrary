#include "../fast/graph/WeightedBlossom.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>
using namespace eez::fast::weighted_blossom;
const Wide inf=Wide(1)<<115;
void certificate(int n,const std::vector<Edge>& e,const Result& z,int cap){
    assert(int(z.vertex_price.size())==n);
    assert(!z.frontier.empty()&&z.frontier.front()==0&&z.frontier.back()==z.weight);
    assert(z.frontier.size()==1+z.ids.size());
    assert(cap<0 ? z.cardinality_price==0 : int(z.ids.size())<=cap);
    std::vector<unsigned char> used(n);
    Wide obj=0,dual=z.cardinality_price*z.ids.size();
    for(auto y:z.vertex_price){assert(y>=0);dual+=y;}
    std::vector<std::vector<Wide>> odd(n,std::vector<Wide>(n));
    for(auto& o:z.odd_sets){
        assert(o.vertices.size()>=3&&o.vertices.size()%2&&o.price>=0);
        auto list=o.vertices;std::sort(list.begin(),list.end());
        assert(list.front()>=0&&list.back()<n&&std::adjacent_find(list.begin(),list.end())==list.end());
        dual+=o.price*(o.vertices.size()/2);
        for(int x:o.vertices)for(int y:o.vertices)odd[x][y]+=o.price;
    }
    for(int id:z.ids){
        assert(0<=id&&id<int(e.size()));
        auto [x,y,w]=e[id];assert(x!=y&&!used[x]&&!used[y]);used[x]=used[y]=true;
        obj+=w;
    }
    assert(obj==z.weight&&dual==2*obj);
    for(auto [x,y,w]:e)if(x!=y)assert(z.vertex_price[x]+z.vertex_price[y]+odd[x][y]+z.cardinality_price>=2*Wide(w));
}
std::vector<Wide> enumerate(int n,const std::vector<Edge>& edges){
    std::vector<std::vector<Wide>> w(n,std::vector<Wide>(n,-inf));
    for(auto [x,y,c]:edges)if(x!=y)w[x][y]=w[y][x]=std::max(w[x][y],Wide(c));
    std::vector<Wide> ans(n/2+1,-inf);
    auto go=[&](auto&& f,int mask,int k,Wide sum)->void{
        if(!mask){ans[k]=std::max(ans[k],sum);return;}
        int x=__builtin_ctz(unsigned(mask));mask^=1<<x;
        f(f,mask,k,sum);
        for(int tail=mask;tail;tail&=tail-1){
            int y=__builtin_ctz(unsigned(tail));
            if(w[x][y]!=-inf)f(f,mask^(1<<y),k+1,sum+w[x][y]);
        }
    };
    go(go,(1<<n)-1,0,0);
    return ans;
}
void check(int n,const std::vector<Edge>& e,int cap,const std::vector<Wide>& optimal){
    auto a=solve(n,e,cap);
    certificate(n,e,a,cap);
    int k=a.ids.size(),rank=0;
    for(int i=0;i<int(optimal.size());++i)if(optimal[i]!=-inf)rank=i;
    if(cap<0)assert(a.weight==*std::max_element(optimal.begin(),optimal.end()));
    else assert(k==std::min(cap,rank)&&a.weight==optimal[k]);
    for(int i=0;i<=k;++i)assert(a.frontier[i]==optimal[i]);
    for(int i:a.ids){
        auto [x,y,w]=e[i];
        for(int j=0;j<int(e.size());++j){
            auto [u,v,z]=e[j];
            if((x==u&&y==v)||(x==v&&y==u))assert(w>z||(w==z&&i<=j));
        }
    }
}
int main(){
    std::mt19937 rng(192487);
    for(int tc=0;tc<1450;++tc){
        int n=rng()%10;
        std::vector<Edge> e;
        for(int i=0;i<n;++i)for(int j=i;j<n;++j)if(rng()%4){
            long long w=int(rng()%35)-17;
            if(tc%17==0)w=rng()%2 ? LLONG_MAX : LLONG_MIN;
            e.push_back({i,j,w});
            if(rng()%4==0)e.push_back({j,i,rng()%2?w:7});
        }
        auto opt=enumerate(n,e);
        check(n,e,-1,opt);
        check(n,e,int(rng()%(n/2+3)),opt);
        if(tc%4==0)check(n,e,0,opt);
    }
    std::vector<Edge> odd;
    for(int i=0;i<11;++i)odd.push_back({i,(i+1)%11,10});
    auto z=solve(11,odd);
    assert(z.weight==50 && !z.odd_sets.empty());
    certificate(11,odd,z,-1);
    int bad=0;
    try{(void)solve(-1,{});}catch(const std::invalid_argument&){++bad;}
    try{(void)solve(1,{},-2);}catch(const std::invalid_argument&){++bad;}
    try{(void)solve(4097,{});}catch(const std::length_error&){++bad;}
    try{(void)solve(2,{{0,2,0}});}catch(const std::out_of_range&){++bad;}
    assert(bad==4);
}
