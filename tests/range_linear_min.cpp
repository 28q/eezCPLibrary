#include "../fast/data-structure/RangeLinearMin.hpp"
#include <cassert>
#include <climits>
#include <random>

using F=eez::fast::RangeLinearMin;
using W=F::Wide;
static void compare(const F& f,const std::vector<W>& x,int l,int r,long long s){
    const auto z=f.minimum(l,r,s);
    if(l==r){assert(!z);return;}
    std::pair<W,int> best{x[l]+W(s)*l,l};
    for(int i=l+1;i<r;++i)best=std::min(best,std::pair{x[i]+W(s)*i,i});
    assert(z&&z->value==best.first&&z->index==best.second);
}
static W magnitude(W x){return x<0?-x:x;}
int main(){
    std::mt19937 rng(7529);
    for(int t=0;t<520;++t){
        const int n=1+int(rng()%83);
        std::vector<long long> raw(n);
        for(int i=0;i<n;++i)raw[i]=t%5==0?i*i:t%5==1?-i*i:int(rng()%41)-20;
        F f(raw);std::vector<W> x(raw.begin(),raw.end());
        for(int q=0;q<280;++q){
            int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);
            if(q%11==0){l=0;r=n;}
            long long a=int(rng()%31)-15,b=int(rng()%31)-15;
            if(q%59==0)a=q%2?LLONG_MIN:LLONG_MAX;
            if(q%67==0)b=q%2?LLONG_MAX:LLONG_MIN;
            auto before=f.remaining_budget();
            if(q%3==0){
                f.add(l,r,a,b);
                if(l!=r)before-=std::max(magnitude(b),magnitude(W(a)*(n-1)+b));
                for(int i=l;i<r;++i)x[i]+=W(a)*i+b;
            }else if(q%5==0){
                int i=int(rng()%n);f.set(i,b);x[i]=b;
            }
            assert(f.remaining_budget()==before);
            compare(f,x,l,r,a);
            compare(f,x,0,n,0);
        }
    }
    F unit({LLONG_MIN});
    const W left=unit.remaining_budget();
    unit.add(0,1,LLONG_MAX,0);
    assert(unit.remaining_budget()==left && unit.minimum(0,1,LLONG_MIN)->value==LLONG_MIN);
    F empty({});
    assert(!empty.minimum(0,0));
    const int n=140001;
    std::vector<long long> y(n);
    for(int i=0;i<n;++i)y[i]=1LL*i*i;
    F f(y);std::vector<W> z(y.begin(),y.end());
    W fee=W(LLONG_MAX)*(n-1);
    const auto initial=f.remaining_budget();
    int steps=0;
    while(f.remaining_budget()>=fee){
        f.add(0,n,(steps%2?-1:1)*LLONG_MAX,0);
        ++steps;
    }
    assert(f.remaining_budget()==initial-fee*steps);
    for(int i=0;i<n;++i)z[i]+=W(steps%2)*LLONG_MAX*i;
    try{f.add(0,n,LLONG_MAX,0);assert(false);}catch(const std::overflow_error&){}
    compare(f,z,0,n,LLONG_MIN);
    try{f.set(-1,0);assert(false);}catch(const std::out_of_range&){}
    try{(void)f.minimum(7,0);assert(false);}catch(const std::out_of_range&){}
}
