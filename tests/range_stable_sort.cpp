#include "../fast/data-structure/RangeStableSort.hpp"
#include <cassert>
#include <limits>
#include <random>

struct Ops {
    struct value_type { std::uint64_t a,b; bool operator==(const value_type&) const = default; };
    value_type identity() const { return {1,0}; }
    value_type combine(value_type x,value_type y) const { return {x.a*y.a,y.a*x.b+y.b}; }
};
using F = eez::fast::RangeStableSort<Ops>;
using Item = F::Item;
static void verify(const F& f,const std::vector<Item>& a,int l,int r){
    auto z=Ops{}.identity();
    for(int i=l;i<r;++i)z=Ops{}.combine(z,a[i].second);
    assert(f.fold(l,r)==z);
}
int main(){
    std::mt19937_64 gen(38421);
    for(int t=0;t<500;++t){
        int n=int(gen()%80);
        auto item=[&]()->Item {
            F::Key key=int(gen()%13)-6;
            if(t%3==1)key=std::bit_cast<F::Key>(gen());
            if(t%3==2 && gen()%2)key=std::numeric_limits<F::Key>::min();
            return {key,{gen(),gen()}};
        };
        std::vector<Item> a;
        for(int i=0;i<n;++i)a.push_back(item());
        F f(a,Ops{});
        for(int q=0;q<330;++q){
            int l=int(gen()%(n+1)),r=int(gen()%(n+1));if(l>r)std::swap(l,r);
            if(n && q%5==0){
                int i=int(gen()%n);a[i]=item();f.set(i,a[i].first,a[i].second);
            }else if(q%3!=0){
                bool desc=bool(gen()%2);
                f.sort(l,r,desc);
                std::stable_sort(a.begin()+l,a.begin()+r,[&](const Item& x,const Item& y){
                    return desc?x.first>y.first:x.first<y.first;
                });
            }
            verify(f,a,l,r);
            if(n){int i=int(gen()%n);assert(f.get(i)==a[i]);}
            if(q%32==0)for(int i=0;i<n;++i)assert(f.get(i)==a[i]);
        }
    }
    const int n=100000;
    std::vector<Item> a;
    for(int i=0;i<n;++i)a.push_back({i%2,{2,std::uint64_t(i)}});
    F f(a,Ops{});
    f.sort(0,n,true);
    for(int i=0;i<n/2;++i){assert(f.get(i)==a[2*i+1]);assert(f.get(i+n/2)==a[2*i]);}
    for(int i=0;i<1000;++i)f.sort(0,n,i%2!=0);
    for(int i=0;i<n/2;++i)assert(f.get(i)==a[2*i+1]);
    try{f.sort(-1,1);assert(false);}catch(const std::out_of_range&){}
    try{(void)f.get(n);assert(false);}catch(const std::out_of_range&){}
    try{f.set(n,1,{3,2});assert(false);}catch(const std::out_of_range&){}
}
