#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include "../daily/dp/CausalMongeDP.hpp"
using S=std::size_t;
using W=__int128_t;
int main(){
    std::mt19937 rng(11752);
    S cells=0,calls=0;
    double max_calls=0;
    for(int t=0;t<12500;++t){
        const S n=rng()%85;
        std::vector<W> a(n),b(n);
        std::vector<std::vector<W>> matrix(n,std::vector<W>(n));
        for(S i=0;i<n;++i){
            a[i]=int(rng()%21)-10;b[i]=int(rng()%17)-8;
            for(S j=0;j<n;++j)if(i && j){
                const int cross=t%7?int(rng()%6):0;
                matrix[i][j]=matrix[i][j-1]+matrix[i-1][j]-matrix[i-1][j-1]-cross;
            }
        }
        for(S i=0;i<n;++i)for(S j=0;j<n;++j)
            if(t%9)matrix[i][j]+=a[i]+b[j];
        auto weight=[&](S i,W x)->W{return t%3==0?x:i%2?-x+3:x-2;};
        std::vector<W> want(n),row(n);
        std::vector<S> pre(n,n);
        if(n)row[0]=weight(0,want[0]);
        for(S j=1;j<n;++j){
            pre[j]=0;want[j]=row[0]+matrix[0][j];
            for(S i=1;i<j;++i){
                const W y=row[i]+matrix[i][j];
                if(y<want[j]){want[j]=y;pre[j]=i;}
            }
            row[j]=weight(j,want[j]);
        }
        S known=0,used=0;
        const auto got=eez::daily::causal_monge_dp(n,W(0),[&](S i,S j){
            assert(i<known && i<j && j<n);++used;
            return matrix[i][j];
        },[&](S i,const W& x){assert(i==known++ && x==want[i]);return weight(i,x);});
        assert(known==n && got.values==want && got.predecessor==pre);
        assert(used<=32*n);
        if(n)max_calls=std::max(max_calls,double(used)/n);
        calls+=used;cells+=n;
    }
    const auto wide=eez::daily::causal_monge_dp(3,W(1)<<90,
        [](S,S){return W(1)<<80;},[](S,const W& x){return x;});
    assert(wide.values.back()==(W(1)<<90)+(W(1)<<80) && wide.predecessor.back()==0);
    std::cout<<cells<<" cells, "<<calls<<" cost calls, max "<<max_calls<<" per state\n";
}
