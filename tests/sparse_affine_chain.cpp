#include "../fast/dp/SparseAffineChain.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using S=eez::fast::SparseAffineChain;
using V=std::vector<S::Anchor>;
using W=S::Wide;
using I=S::I64;
static W loss(I from,I to,S::Gap g) {
    I skipped=to-from-1;
    assert(skipped>=0);
    return skipped ? W(g.open)+W(skipped-1)*g.extend : 0;
}
static W witness(const V& a,const std::vector<int>& idx,S::Gap x,S::Gap y){
    W v=0; int last=-1;
    for(int i:idx) {
        assert(i>=0 && i<(int)a.size());
        v+=a[i].score;
        if(last>=0) {
            assert(a[i].row>a[last].row && a[i].col>a[last].col);
            v-=loss(a[last].row,a[i].row,x);
            v-=loss(a[last].col,a[i].col,y);
        }
        last=i;
    }
    return v;
}
static std::vector<int> order(const V& a){
    std::vector<int> p(a.size()); std::iota(p.begin(),p.end(),0);
    std::stable_sort(p.begin(),p.end(),[&](int i,int j){return a[i].row<a[j].row;});
    return p;
}
static W masks(const V& a,S::Gap x,S::Gap y) {
    auto ids=order(a); W answer=0;
    for(int bits=1;bits<(1<<(int)a.size());++bits) {
        int last=-1; W s=0;
        bool ok=true;
        for(int i:ids) if((bits>>i)&1) {
            if(last!=-1) {
                if(a[last].col>=a[i].col || a[last].row>=a[i].row){ok=false;break;}
                W gap=loss(a[last].row,a[i].row,x)+loss(a[last].col,a[i].col,y);
                // Only used for small coordinates/weights, never on int64-extreme stress.
                s-=gap;
            }
            s+=a[i].score; last=i;
        }
        if(ok) answer=std::max(answer,s);
    }
    return answer;
}
static W quad(const V& a,S::Gap x,S::Gap y) {
    auto ids=order(a); std::vector<W> dp(a.size()); W answer=0;
    for(int i:ids){
        W best=0;
        for(int j:ids) {
            if(a[j].row>=a[i].row) break;
            if(a[j].col>=a[i].col || dp[j]<=0) continue;
            best=std::max(best,dp[j]-loss(a[j].row,a[i].row,x)-loss(a[j].col,a[i].col,y));
        }
        answer=std::max(answer,dp[i]=best+a[i].score);
    }
    return answer;
}
static void check(const V& a,S::Gap x,S::Gap y,W expected) {
    auto r=S::solve(a,x,y);
    assert(r.score==expected && witness(a,r.anchor_ids,x,y)==expected);
    auto s=S::solve(a,x,y,false); assert(s.score==expected && s.anchor_ids.empty());
}
int main(){
    std::mt19937_64 rng(20261222);
    for(int t=0;t<1000;++t){
        V a(rng()%12); for(auto& p:a) p={I(rng()%12),I(rng()%11),I(rng()%30)-12};
        S::Gap x{I(rng()%13),I(rng()%13)},y{I(rng()%13),I(rng()%13)};
        check(a,x,y,masks(a,x,y));
    }
    for(int t=0;t<1400;++t){
        V a(41+rng()%110);
        int d=10*(1+t%6); I o=t%7==0 ? INT64_MAX-800 : 0;
        for(auto& p:a) p={o+I(rng()%d),o+I(rng()%d),I(rng()%160)-65};
        S::Gap x{I(rng()%20),I(rng()%20)},y{I(rng()%20),I(rng()%20)};
        if(t%5==0) {x.open=x.extend;y.open=y.extend;}
        check(a,x,y,quad(a,x,y));
    }
    for(int i=0;i<6;++i) {
        V a(100); const I m=INT64_MAX;
        for(int j=0;j<100;++j) {
            I z=m-100+j;
            a[j]={z,z,(j%7==0 && i==1) ? INT64_MIN : m};
        }
        a[0]={0,0,m}; a[1]={0,m-90,m}; a[2]={m-80,0,m};
        std::shuffle(a.begin(),a.end(),rng);
        S::Gap x{m-i,m}, y{m,m-(i%2)};
        check(a,x,y,quad(a,x,y));
    }
    V a{ {0,0,10},{1,1,-1},{2,2,10} };
    check(a,{10,1},{10,1},19); // negative-reward anchor bridges two openings
    check({}, {2,0},{0,1},0);
    V none(100,{1,1,INT64_MIN}); check(none,{0,0},{0,0},0);
    bool caught=false;
    try { (void)S::solve({}, {-1,0},{1,1}); } catch(const std::invalid_argument&) { caught=true; }
    assert(caught); caught=false;
    try { (void)S::solve(V{ {-1,0,-1} }, {0,0},{0,0}); } catch(const std::invalid_argument&) { caught=true; }
    assert(caught);
    std::cout<<"1000 exhaustive + 1400 quadratic + signed-width/bridge/invalid controls passed\n";
}
