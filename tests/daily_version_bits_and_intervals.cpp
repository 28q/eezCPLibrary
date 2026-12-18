#include "../daily/data-structure/DeletableIndexSet.hpp"
#include "../daily/data-structure/DynamicBitVector.hpp"
#include "../daily/data-structure/IntervalOverlapIndex.hpp"
#include "../daily/data-structure/MaxSubarrayTree.hpp"
#include "../daily/data-structure/PersistentLiChao.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <random>
#include <set>
#include <tuple>
#include <vector>
using namespace eez::daily;
std::mt19937 g(122077);
int rnd(int n){return static_cast<int>(g()%static_cast<unsigned>(n));}
void lines() {
    using P=PersistentLiChao;
    using I=P::I;
    for(int it=0;it<550;++it) {
        bool max=it%2;
        std::vector<I> x{0};for(int i=0,n=rnd(50);i<n;++i)x.push_back(rnd(201)-100);
        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
        P p(x,max);
        std::vector<std::vector<std::tuple<std::size_t,std::size_t,P::Line>>> states(1);
        for(int j=0;j<130;++j){
            int v=rnd(static_cast<int>(states.size()));
            std::size_t l=rnd(static_cast<int>(x.size()+1)),r=rnd(static_cast<int>(x.size()+1));
            if(l>r)std::swap(l,r);
            P::Line f{rnd(201)-100,rnd(201)-100,rnd(14)};
            auto s=states[v];s.emplace_back(l,r,f);
            assert(p.add_index_segment(v,l,r,f)==states.size());states.push_back(std::move(s));
            for(int k=0;k<3;++k){
                v=rnd(static_cast<int>(states.size()));
                auto i=static_cast<std::size_t>(rnd(static_cast<int>(x.size())));
                std::optional<P::Result> expected;
                for(auto [a,b,line]:states[v])if(a<=i&&i<b){
                    P::Result z{line.a*x[i]+line.b,line.id};
                    if(!expected||(max?z.value>expected->value:z.value<expected->value)||
                       (z.value==expected->value&&z.id<expected->id))expected=z;
                }
                auto got=p.query(v,x[i]);assert(bool(got)==bool(expected));
                if(got)assert(got->value==expected->value&&got->id==expected->id);
            }
        }
    }
    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    P p({lo,-1,0,hi});
    auto a=p.add_line(0,{1,0,1});
    auto b=p.add_index_segment(0,1,4,{-1,0,9});
    assert(p.query(a,lo)->value==lo&&!p.query(b,lo)&&p.query(b,hi)->value==-hi);
    bool err=false;
    try{(void)p.add_line(a,{-1,1,5});}catch(const std::overflow_error&){err=true;}
    assert(err&&p.versions()==3&&p.query(a,hi)->value==hi);
}
void bits(){
    for(int it=0;it<480;++it){
        std::vector<bool>a(rnd(45));for(std::size_t i=0;i<a.size();++i)a[i]=rnd(2);
        DynamicBitVector b(a,g());
        for(int j=0;j<430;++j){
            int n=static_cast<int>(a.size()),op=rnd(6);
            if(!n||op<2){int i=rnd(n+1);bool x=rnd(2);a.insert(a.begin()+i,x);b.insert(i,x);}
            else if(op==2){int i=rnd(n);assert(b.erase(i)==a[i]);a.erase(a.begin()+i);}
            else if(op==3){int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);b.flip(l,r);for(int i=l;i<r;++i)a[i]=!a[i];}
            n=static_cast<int>(a.size());
            int r=rnd(n+1),k=rnd(n+1);
            bool bit=rnd(2);
            assert(b.rank(r,bit)==static_cast<std::size_t>(std::count(a.begin(),a.begin()+r,bit)));
            std::optional<std::size_t>want;
            for(int i=0;i<n;++i)if(a[i]==bit&&k--==0){want=i;break;}
            const int query=want?static_cast<int>(std::count(a.begin(),a.begin()+*want,bit)):n;
            assert(b.select(query,bit)==want);
            if(n){int i=rnd(n);assert(b.get(i)==a[i]);}
        }
    }
}
void intervals(){
    using X=IntervalOverlapIndex::Coord;
    constexpr X lo=std::numeric_limits<X>::min(),hi=std::numeric_limits<X>::max();
    IntervalOverlapIndex wide;
    auto a=wide.insert(lo,hi),b=wide.insert(0,hi);
    assert(wide.first_overlap(hi-1,hi)->id==a);
    assert(wide.erase(a)&&wide.first_overlap(hi-1,hi)->id==b);
    assert(wide.overlaps(lo,0).empty()&&wide.overlaps(hi,hi).empty());
    for(int it=0;it<280;++it){
        IntervalOverlapIndex s(g());
        std::map<std::size_t,std::pair<X,X>> m;
        std::size_t issued=0;
        for(int j=0;j<450;++j){
            X l=rnd(350)-175,r=rnd(350)-175;if(l>r)std::swap(l,r);
            if(rnd(2)&&l<r){auto id=s.insert(l,r);assert(id==issued++);m.emplace(id,std::pair{l,r});}
            else{auto id=static_cast<std::size_t>(rnd(static_cast<int>(issued+1)));assert(s.erase(id)==bool(m.erase(id)));}
            int cap=rnd(12);
            std::vector<std::tuple<X,std::size_t,X>> want;
            if(l<r)for(auto [k,v]:m)if(v.first<r&&l<v.second)want.emplace_back(v.first,k,v.second);
            std::sort(want.begin(),want.end());
            auto first=s.first_overlap(l,r);if(want.empty())assert(!first);else assert(first&&first->id==std::get<1>(want[0]));
            auto out=s.overlaps(l,r,cap);
            assert(out.size()==std::min<std::size_t>(cap,want.size()));
            for(std::size_t i=0;i<out.size();++i)assert((std::tuple{out[i].begin,out[i].id,out[i].end}==want[i]));
        }
    }
}
void subarray(){
    using I=std::int64_t;
    for(int it=0;it<480;++it){
        int n=rnd(65);std::vector<I>a(n);for(auto& x:a)x=rnd(17)-8;
        MaxSubarrayTree tree(a);
        for(int j=0;j<240;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            int action=rnd(3);
            if(action==0){tree.negate(l,r);for(int i=l;i<r;++i)a[i]=-a[i];}
            if(action==1&&n){int i=rnd(n);a[i]=rnd(21)-10;tree.set(i,a[i]);}
            auto out=tree.fold(l,r);
            if(l==r){assert(!out);continue;}
            std::tuple<I,int,int>want_max{a[l],l,l+1},want_min=want_max;
            for(int i=l;i<r;++i){
                I sum=0;
                for(int k=i;k<r;++k){
                    sum+=a[k];
                    if(sum>std::get<0>(want_max))want_max={sum,i,k+1};
                    if(sum<std::get<0>(want_min))want_min={sum,i,k+1};
                }
            }
            assert(out&&out->total==std::accumulate(a.begin()+l,a.begin()+r,I{}));
            assert((std::tuple{out->maximum.sum,int(out->maximum.left),int(out->maximum.right)}==want_max));
            assert((std::tuple{out->minimum.sum,int(out->minimum.left),int(out->minimum.right)}==want_min));
        }
    }
}
void deletions(){
    for(int it=0;it<500;++it){
        int n=rnd(1900);DeletableIndexSet s(n);std::set<std::size_t> a;
        for(int i=0;i<n;++i)a.insert(i);
        for(int j=0;j<200;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            auto lower=a.lower_bound(l);
            if(lower==a.end())assert(s.next(l)==static_cast<std::size_t>(n));else assert(s.next(l)==*lower);
            auto previous=a.lower_bound(r);
            if(previous==a.begin())assert(!s.previous(r));else assert(s.previous(r)==*std::prev(previous));
            if(j<4||rnd(8)==0){
                std::vector<std::size_t>want(lower,a.lower_bound(r)),got;
                assert(s.erase_each(l,r,[&](auto i){got.push_back(i);})==want.size()&&want==got);
                for(auto x:got)a.erase(x);
            }else if(l<n)assert(s.erase(l)==bool(a.erase(l)));
            assert(s.remaining()==a.size());
        }
    }
}
int main(){lines();bits();intervals();subarray();deletions();}
