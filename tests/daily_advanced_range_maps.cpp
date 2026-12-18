#include "../daily/data-structure/DenseSegmentTree2D.hpp"
#include "../daily/data-structure/OrderedFoldMap.hpp"
#include "../daily/data-structure/PersistentDistinctRange.hpp"
#include "../daily/data-structure/RollbackLazySegmentTree.hpp"
#include "../daily/data-structure/SparseBitPaint.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include <random>

using namespace eez::daily;
std::mt19937 g(2249175);
int rnd(int n){return static_cast<int>(g()%static_cast<unsigned>(n));}

void test_paint(){
    using U=std::uint64_t;
    constexpr auto mx=std::numeric_limits<U>::max();
    SparseBitPaint huge(mx,true);
    huge.flip(1,mx-1);
    assert(huge.rank(mx)==2&&huge.select(1)==mx-1&&huge.select(mx-3,false)==mx-2);
    huge.assign(0,mx,false);huge.assign(mx-32,mx,true);
    assert(huge.rank(mx)==32&&huge.select(31)==mx-1&&!huge.select(32));
    huge.flip(mx-31,mx-29);
    assert(huge.count(mx-32,mx)==30&&huge.select(0,false)==0);
    for(int it=0;it<550;++it){
        int n=rnd(220);bool init=rnd(2);
        SparseBitPaint p(n,init);std::vector<bool> a(n,init);
        for(int j=0;j<290;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            int op=rnd(6);
            if(op<2){p.assign(l,r,op);for(int i=l;i<r;++i)a[i]=op;}
            if(op==2){p.flip(l,r);for(int i=l;i<r;++i)a[i]=!a[i];}
            bool bit=rnd(2);
            assert(p.count(l,r,bit)==static_cast<U>(std::count(a.begin()+l,a.begin()+r,bit)));
            U k=static_cast<U>(rnd(n+1));std::optional<U> want;
            for(int i=0;i<n;++i)if(a[i]==bit){if(!k){want=i;break;}--k;}
            const U rank=want?static_cast<U>(std::count(a.begin(),a.begin()+*want,bit)):0;
            if(want)assert(p.select(rank,bit)==want);
            assert(!p.select(static_cast<U>(std::count(a.begin(),a.end(),bit)),bit));
        }
    }
}
void test_distinct(){
    for(int run=0;run<620;++run){
        int n=rnd(180),mod=1+rnd(50);std::vector<std::string>a(n);
        for(auto& x:a)x=std::to_string(rnd(mod));
        const PersistentDistinctRange table(a,std::greater<std::string>{});
        for(int j=0;j<170;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            std::set<std::string> b(a.begin()+l,a.begin()+r);
            assert(table.count(l,r)==b.size());
        }
    }
    const std::vector<bool> b{true,true,false,true};
    assert(PersistentDistinctRange(b).count(0,4)==2);
}
void test_dense(){
    auto op=[](int a,int b){return std::min(a,b);};
    for(int run=0;run<370;++run){
        int h=1+rnd(30),w=1+rnd(24);std::vector a(h,std::vector<int>(w));
        for(auto& row:a)for(auto& v:row)v=rnd(800)-400;
        DenseSegmentTree2D t(a,2000,op);
        for(int j=0;j<230;++j){
            int y=rnd(h),x=rnd(w),v=rnd(800)-400;
            if(rnd(3)==0){a[y][x]=v;t.set(y,x,v);}
            assert(t.get(y,x)==a[y][x]);
            int y0=rnd(h+1),y1=rnd(h+1),x0=rnd(w+1),x1=rnd(w+1);
            if(y0>y1)std::swap(y0,y1);
            if(x0>x1)std::swap(x0,x1);
            int want=2000;
            for(int i=y0;i<y1;++i)for(int j=x0;j<x1;++j)want=std::min(want,a[i][j]);
            assert(t.fold(y0,x0,y1,x1)==want);
        }
    }
    const DenseSegmentTree2D t(6,0,1000,op);
    assert(t.fold(0,0,6,0)==1000);
}
void test_map(){
    auto op=[](const std::string& a,const std::string& b){return a+b;};
    for(int it=0;it<300;++it){
        auto less=[it](int a,int b){return it%2?a>b:a<b;};
        OrderedFoldMap<int,std::string,decltype(op),decltype(less)> t("",op,less,g());
        std::map<int,std::string,decltype(less)> m(less);
        for(int j=0;j<600;++j){
            int p=rnd(170)-85;
            if(rnd(4)==0){assert(t.erase(p)==bool(m.erase(p)));}
            else{auto v=std::to_string(rnd(80))+":";m[p]=v;t.set(p,v);}
            int lo=rnd(175)-85,hi=rnd(175)-85;
            if(less(hi,lo))std::swap(lo,hi);
            std::string want;
            for(auto a=m.lower_bound(lo),b=m.lower_bound(hi);a!=b;++a)want+=a->second;
            assert(t.range_fold(lo,hi)==want);
            assert(t.order_of_key(p)==static_cast<std::size_t>(std::distance(m.begin(),m.lower_bound(p))));
            assert(t.size()==m.size());
            if(m.contains(p))assert(t.find(p)&&*t.find(p)==m.at(p));
            else assert(!t.find(p));
            auto k=static_cast<std::size_t>(rnd(static_cast<int>(m.size()+1)));
            auto entry=t.kth(k);
            if(k<m.size()) {
                auto it=std::next(m.begin(),k);assert(entry&&entry->first==it->first&&entry->second==it->second);
            }else assert(!entry);
        }
    }
}
void test_rollback(){
    using A=std::pair<long long,long long>;constexpr long long mod=101;
    auto op=[](long long a,long long b){return(a+b)%mod;};
    auto map=[](A f,long long a,std::size_t len){return(f.first*a+f.second*static_cast<long long>(len))%mod;};
    auto compose=[](A newer,A older){return A{newer.first*older.first%mod,(newer.first*older.second+newer.second)%mod};};
    for(int it=0;it<410;++it){
        int n=rnd(110);std::vector<long long>a(n);
        for(auto& x:a)x=rnd(101);
        RollbackLazySegmentTree<long long,A,decltype(op),decltype(map),decltype(compose)> t(a,0,op,map,compose);
        std::vector<std::pair<std::size_t,std::vector<long long>>> snaps{{t.snapshot(),a}};
        for(int j=0;j<350;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            int kind=rnd(8);
            if(kind<3){
                A f{rnd(101),rnd(101)};t.apply(l,r,f);
                for(int i=l;i<r;++i)a[i]=map(f,a[i],1);
            }
            if(kind==3&&n){int p=rnd(n),v=rnd(101);a[p]=v;t.set(p,v);}
            if(kind==4)snaps.emplace_back(t.snapshot(),a);
            if(kind==5){
                auto i=static_cast<std::size_t>(rnd(static_cast<int>(snaps.size())));
                t.rollback(snaps[i].first);a=snaps[i].second;snaps.resize(i+1);
            }
            if(kind==6){t.discard_history();snaps={{0,a}};}
            auto before=t.snapshot();
            assert(t.fold(l,r)==std::accumulate(a.begin()+l,a.begin()+r,0LL,op));
            assert(t.all_fold()==std::accumulate(a.begin(),a.end(),0LL,op));
            assert(t.snapshot()==before);
        }
    }
}
int main(){test_paint();test_distinct();test_dense();test_map();test_rollback();}
