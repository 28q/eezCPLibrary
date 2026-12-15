#include "../fast/optimization/LatticeIndex2.hpp"
#include <cassert>
#include <limits>
#include <random>
#include <tuple>

using namespace eez::fast::ilp2;
using Z=Integer;
using I=long long;

void compare(const Box& box,const std::vector<Constraint>& rows,I p,I q) {
    const LatticeIndex2 idx(box,rows,p,q);
    std::vector<std::tuple<Z,I,I>> pts;
    if (box.xl<=box.xr && box.yl<=box.yr)
        for (I x=box.xl;;++x) {
            for (I y=box.yl;;++y) {
                bool ok=true;
                for (auto [a,b,c]:rows) if(Z(a)*x+Z(b)*y>c)ok=false;
                if(ok)pts.emplace_back(Z(p)*x+Z(q)*y,x,y);
                else assert(!idx.rank(x,y));
                if(y==box.yr)break;
            }
            if(x==box.xr)break;
        }
    std::sort(pts.begin(),pts.end());
    assert(idx.size()==pts.size());
    Z sum=0;
    for(std::size_t i=0;i<pts.size();++i) {
        const auto& [value,x,y]=pts[i];
        const auto got=idx.select(Z(i));
        assert(got && got->value==value && got->x==x && got->y==y);
        assert(idx.rank(x,y)==Integer(i));
        assert(idx.prefix_sum(Z(i))==sum);
        sum+=value;
        const auto before=std::lower_bound(pts.begin(),pts.end(),value,
            [](const auto& a,const Z& b){return std::get<0>(a)<b;});
        const auto after=std::upper_bound(pts.begin(),pts.end(),value,
            [](const Z& b,const auto& a){return b<std::get<0>(a);});
        assert(idx.count_less(value)==before-pts.begin());
        assert(idx.count_less(value+1)==after-pts.begin());
    }
    assert(idx.prefix_sum(idx.size())==sum);
    assert(!idx.select(-1) && !idx.select(idx.size()));
    assert(idx.count_less(-(Z(1)<<240))==0);
    assert(idx.count_less(Z(1)<<240)==idx.size());
}

int main() {
    constexpr I low=std::numeric_limits<I>::min(),high=std::numeric_limits<I>::max();
    compare({1,0,0,2},{},1,2);
    compare({-4,4,-7,7},{{0,0,-1}},0,0);
    compare({-4,4,1,3},{{0,1,2},{0,-1,-2}},1,-1);
    compare({-10,10,-12,10},{{3,-2,0},{-3,2,0}},-5,2);
    compare({-4,4,-4,4},{{4,-6,1},{-4,6,-1}},2,1);
    compare({low,low+5,high-5,high},{{low,low,-1}},low,high);
    compare({high-4,high,low,low+4},{{0,1,low+1}},high,low);
    compare({low,low+4,low,low+4},{},0,0);

    std::mt19937 rng(642218);
    for(int i=0;i<1500;++i){
        I xl=int(rng()%11)-5,yl=int(rng()%11)-5;
        I xr=xl+int(rng()%9)-1,yr=yl+int(rng()%9)-1;
        std::vector<Constraint> rows;
        for(int r=rng()%8;r>0;--r)
            rows.push_back({int(rng()%17)-8,int(rng()%17)-8,int(rng()%43)-21});
        if(i%3==0)rows={{3,-2,4},{-3,2,-4}};
        I p=int(rng()%37)-18,q=int(rng()%37)-18;
        if(i%5==0)p=0;
        if(i%7==0)q=0;
        compare({xl,xr,yl,yr},rows,p,q);
    }

    const Box full{low,high,low,high};
    const Z span=Z(1)<<64,half=Z(1)<<63,total=span*span;
    const LatticeIndex2 huge(full,{},high,0);
    assert(huge.size()==total);
    const auto a=huge.select(0),b=huge.select(total-1);
    assert(a && a->x==low && a->y==low && a->value==Z(high)*low);
    assert(b && b->x==high && b->y==high && b->value==Z(high)*high);
    assert(huge.rank(0,high)==half*span+span-1);
    assert(huge.rank(high,low)==total-span);
    assert(huge.count_less(0)==half*span);
    assert(huge.count_less(1)==(half+1)*span);
    assert(huge.prefix_sum(half*span)==-Z(high)*span*half*(half+1)/2);
    assert(huge.prefix_sum(total)==-Z(high)*span*half);

    const LatticeIndex2 reverse(full,{},low,0);
    const auto first=reverse.select(0);
    assert(first && first->x==high && first->y==low && first->value==Z(low)*high);
    assert(reverse.rank(0,low)==(half-1)*span);
    const LatticeIndex2 flat(full,{},0,0);
    assert(flat.size()==total && flat.count_less(0)==0 && flat.count_less(1)==total);
    assert(flat.prefix_sum(total-1)==0 && flat.rank(low,high)==span-1);
    const auto mid=flat.select(half*span);
    assert(mid && mid->x==0 && mid->y==low && mid->value==0);

    // For [0,hi]^2 and x+y, the increasing half has triangular
    // counts. Reflection through the box center reverses the entire order.
    const LatticeIndex2 diagonals({0,high,0,high},{},1,1);
    const Z kside=half, cut=half/3;
    const Z triangular=cut*(cut+1)/2;
    assert(diagonals.size()==kside*kside);
    assert(diagonals.count_less(cut)==triangular);
    assert(diagonals.count_less(Z(2)*high-cut+1)==kside*kside-triangular);
    assert(diagonals.prefix_sum(triangular)==cut*(cut-1)*(cut+1)/3);
    const auto last_in_tie=diagonals.select(triangular+cut);
    assert(last_in_tie && last_in_tie->x==cut && last_in_tie->y==0 && last_in_tie->value==cut);
    const I sx=cut.convert_to<I>();
    assert(diagonals.rank(0,sx)==triangular);
    assert(!diagonals.rank(-1,0));
    const auto reflect=diagonals.select(diagonals.size()-1-(triangular+cut));
    assert(reflect && reflect->x==high-sx && reflect->y==high);

    // 3x=2y forces (x,y)=(2t,3t); the objective is -4t.
    constexpr I T=(1LL<<60)-1;
    const LatticeIndex2 thin({-2*T,2*T,-3*T,3*T},{{3,-2,0},{-3,2,0}},-5,2);
    assert(thin.size()==Z(2)*T+1 && thin.count_less(0)==T);
    assert(thin.prefix_sum(T)==-Z(4)*T*(T+1)/2);
    const auto f=thin.select(T);
    assert(f && f->x==0 && f->y==0 && f->value==0);
    assert(thin.rank(-2*T,-3*T)==Z(2)*T);
    assert(!thin.rank(1,1));

    auto prefix_out_of_range=[](auto fn){
        try { fn(); } catch(const std::out_of_range&) {return;}
        assert(false);
    };
    prefix_out_of_range([&]{huge.prefix_sum(-1);});
    prefix_out_of_range([&]{huge.prefix_sum(total+1);});
    const LatticeIndex2 none({2,1,0,2},{},0,0);
    assert(none.size()==0 && none.prefix_sum(0)==0 && !none.rank(1,0));
    prefix_out_of_range([&]{none.prefix_sum(1);});
}
