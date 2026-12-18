#include "../fast/data-structure/Int32MinTree.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using T=eez::fast::Int32MinTree;
int main(){
    std::mt19937 rng(20261218);
    for(int n : {0,1,2,7,8,9,15,16,17,63,64,65,127,511,512,513,4095,4096,4097,131073}){
        for(int rep=0;rep<(n>4097?1:15);++rep){
            std::vector<int> a(n);
            for(int& x:a)x=rep%3==0?0:rep%3==1?static_cast<int>(rng()):INT_MAX;
            T t(a);
            const auto bound=[&](int k){
                if(k%5==0)return INT_MAX;
                if(k%5==1)return INT_MIN;
                if(k%5==2)return 0;
                if(k%5==3)return INT_MIN+10007;
                return static_cast<int>(rng());
            };
            for(int k=0;k<(n>4097?350:700);++k){
                int l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);
                if(n&&k%3!=1){
                    int i=rep%3==0?n/2:rng()%n;
                    t.set(i,a[i]=bound(k));assert(t.get(i)==a[i]);
                }
                const auto min=[](auto b,auto e){return b==e?INT_MAX:*std::min_element(b,e);};
                assert(t.prod(l,r)==min(a.begin()+l,a.begin()+r));
                if(k%7==0)assert(t.all_prod()==min(a.begin(),a.end()));
                int x=l,y=r-1,lim=bound(k+1);
                while(x<n&&a[x]>=lim)++x;
                while(y>=0&&a[y]>=lim)--y;
                assert(x==t.first_less(l,lim)&&y==t.last_less(r,lim));
            }
        }
    }
}
