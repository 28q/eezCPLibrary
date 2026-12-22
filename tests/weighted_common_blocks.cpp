#include "../fast/string/WeightedCommonBlocks.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::WeightedCommonBlocks;using V=std::vector<S::I64>;using W=S::Wide;
static W enumerate(const V& a,const V& b,const V& x,const V& y,int k,int u,S::I64 bonus,int row=0,int col=0){
    W best=0;
    for(int i=row;i<(int)a.size();++i) for(int j=col;j<(int)b.size();++j) {
        W reward=bonus;
        for(int l=1;l<=u && i+l<=(int)a.size() && j+l<=(int)b.size();++l) {
            if(a[i+l-1]!=b[j+l-1]) break;
            reward+=W(x[i+l-1])+y[j+l-1];
            if(l>=k) best=std::max(best,reward+enumerate(a,b,x,y,k,u,bonus,i+l,j+l));
        }
    }
    return best;
}
static W grid(const V& a,const V& b,const V& x,const V& y,int k,int u,S::I64 bonus){
    const int n=int(a.size()),m=int(b.size());
    std::vector<std::vector<W>> d(n+1,std::vector<W>(m+1));
    for(int i=1;i<=n;++i)for(int j=1;j<=m;++j){
        W v=std::max(d[i-1][j],d[i][j-1]),r=bonus;
        for(int l=1;l<=std::min({u,i,j});++l){
            if(a[i-l]!=b[j-l]) break;
            r+=W(x[i-l])+y[j-l];
            if(l>=k)v=std::max(v,r+d[i-l][j-l]);
        }
        d[i][j]=v;
    }
    return d[n][m];
}
static void check(const V& a,const V& b,const V& x,const V& y,int k,int u,S::I64 bonus,W answer) {
    for(auto method:{S::Method::automatic,S::Method::sparse,S::Method::dense}) for(bool witness:{false,true}){
        auto r=S::solve(a,b,x,y,k,u,bonus,{method,witness});
        assert(r.score==answer);
        if(!witness){assert(r.blocks.empty());continue;}
        int row=0,col=0; W v=0;
        for(auto p:r.blocks) {
            assert(p.row>=row && p.col>=col && p.length>=k && p.length<=u);
            assert(p.row+p.length<=(int)a.size() && p.col+p.length<=(int)b.size());
            for(int t=0;t<p.length;++t){
                assert(a[p.row+t]==b[p.col+t]);v+=W(x[p.row+t])+y[p.col+t];
            }
            v+=bonus;row=p.row+p.length;col=p.col+p.length;
        }
        assert(v==answer);
    }
}
int main(){
    std::mt19937_64 rng(831201);
    for(int t=0;t<2200;++t){
        V a(rng()%8),b(rng()%8),x(a.size()),y(b.size());
        for(auto& p:a)p=rng()%3;
        for(auto& p:b)p=rng()%3;
        for(auto& p:x)p=int(rng()%11)-5;
        for(auto& p:y)p=int(rng()%11)-5;
        int k=1+rng()%5,u=k+rng()%7,bonus=int(rng()%19)-9;
        check(a,b,x,y,k,u,bonus,enumerate(a,b,x,y,k,u,bonus));
    }
    for(int t=0;t<340;++t){
        V a(15+rng()%65),b(12+rng()%93),x(a.size()),y(b.size());
        int sigma=1+rng()%5;
        for(auto& p:a)p=rng()%sigma;
        for(auto& p:b)p=rng()%sigma;
        for(auto& p:x)p=int(rng()%31)-17;
        for(auto& p:y)p=int(rng()%21)-8;
        if(t%9==0){a[0]=b[0]=INT64_MIN; a[1]=b[1]=INT64_MAX;x[0]=y[0]=INT64_MAX;x[1]=INT64_MIN;}
        int k=1+rng()%11,u=t%7==0?INT32_MAX:k+int(rng()%20);
        S::I64 bonus=t%13==1?INT64_MIN:t%13==2?INT64_MAX:int(rng()%21)-10;
        check(a,b,x,y,k,u,bonus,grid(a,b,x,y,k,u,bonus));
    }
    for(int k:{1,2,3,5,6,9,15}) {
        V a(63),b(72),x(a.size()),y(b.size());
        for(auto& p:a)p=rng()%20;
        for(auto& p:b)p=rng()%20;
        for(auto& p:x)p=int(rng()%29)-13;
        for(auto& p:y)p=int(rng()%23)-8;
        std::copy_n(a.begin()+5,20,b.begin()+12);
        std::copy_n(a.begin()+40,21,b.begin()+38);
        for(int u:{k,k+2,INT32_MAX})check(a,b,x,y,k,u,-13,grid(a,b,x,y,k,u,-13));
    }
    V a(112,7),b(103,7),x(a.size(),INT64_MAX),y(b.size(),INT64_MIN);
    check(a,b,x,y,2,INT32_MAX,INT64_MAX,grid(a,b,x,y,2,INT32_MAX,INT64_MAX));
    S::Options op; op.max_sparse_matches=0; op.max_dense_cells=20000;
    assert(S::solve(a,b,x,y,3,4,0,op).method==S::Method::dense);
    op.max_dense_cells=0; bool caught=false;
    try{(void)S::solve(a,b,x,y,3,4,0,op);}catch(const std::length_error&){caught=true;} assert(caught);
    op={S::Method::dense,false,3000000,0};caught=false;
    try{(void)S::solve(a,b,x,y,3,4,0,op);}catch(const std::length_error&){caught=true;} assert(caught);
    caught=false;try{(void)S::solve(a,b,x,{},0,3);}catch(const std::invalid_argument&){caught=true;}assert(caught);
    std::string_view s="xabcyde",t="abcZZde"; V w1(s.size(),1),w2(t.size());
    assert(S::longest(s,t,2,3).score==5 && S::solve(s,t,w1,w2,2,3).score==5);
    std::cout<<"2200 enumerated + 340 independent grids incl extremes; all route/witness controls passed\n";
}
