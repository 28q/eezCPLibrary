#include "daily/algorithm/ClippedLightsOutLine.hpp"
#include "daily/algorithm/DictionarySetOneCover.hpp"
#include "daily/algorithm/DyadicIntervalFlipCost.hpp"
#include "daily/algorithm/EastFacilitatedFlips.hpp"
#include "daily/algorithm/EqualBitPairFlipDistance.hpp"
#include "daily/algorithm/FenceHorizontalVerticalStrokes.hpp"
#include "daily/algorithm/OrderedPointRepainting.hpp"
#include "daily/algorithm/StartAnchoredUnitIntervals.hpp"
#include "daily/algorithm/TwoEndedLiteralPainting.hpp"
#include "daily/algorithm/TwoEndedUnitIncrement.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <vector>
using namespace eez::daily;
using V=std::vector<int>;
using U=std::size_t;
static int power(int b,int e) {int a=1;while(e--) a*=b;return a;}
static V digits(int x,int n,int b=2) {V a(n);for(int &v:a){v=x%b;x/=b;}return a;}
static int code(const V&a,int b=2){int x=0;for(U i=a.size();i--;)x=x*b+a[i];return x;}
static long long queries;
template<class Neighbors>static V bfs(int st,int states,Neighbors neighbors){
    V d(states,-1);std::queue<int>w;w.push(st);d[st]=0;
    while(!w.empty()){int u=w.front();w.pop();neighbors(u,[&](int v){if(d[v]==-1){d[v]=d[u]+1;w.push(v);}});}return d;
}
static void local_binary(){
    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){
        auto p=digits(a,n);
        auto east=bfs(a,1<<n,[&](int x,auto go){for(int i=1;i<n;++i)if(x&(1<<(i-1)))go(x^(1<<i));});
        auto equal=bfs(a,1<<n,[&](int x,auto go){for(int i=1;i<n;++i)if(((x>>i)^(x>>(i-1)))%2==0)go(x^(3<<(i-1)));});
        for(int b=0;b<(1<<n);++b){auto q=digits(b,n),v=p;auto s=east_facilitated_flips(p,q);auto c=equal_bit_pair_flip_distance(p,q);
            assert((c?*c:-1)==equal[b] && (s?int(s->size()):-1)==east[b]);
            if(s){for(auto i:*s){assert(i>0 && i<v.size() && v[i-1]==1);v[i]^=1;}assert(v==q);}queries+=2;
        }
    }
}
static void subset_flips(){
    std::mt19937 rnd(71);
    for(int n=0;n<=8;++n)for(int it=0;it<16;++it){
        V cost(n);for(auto &c:cost)c=int(rnd()%6)-1;
        V opt(1<<n,INT_MAX);
        for(int m=0;m<(1<<n);++m){int out=0,d=0;bool ok=true;for(int i=0;i<n;++i){if(m>>i&1){
            if(cost[i]<0){ok=false;break;}d+=cost[i];
            for(int j=std::max(0,i-1);j<std::min(n,i+2);++j)out^=1<<j;
        }}
        if(ok)opt[out]=std::min(opt[out],d);}
        for(int b=0;b<(1<<n);++b){auto q=digits(b,n);auto a=clipped_lights_out_line(V(n),q,cost);
            assert((a?a->cost:INT_MAX)==opt[b]);if(a){V p(n);int d=0;for(auto i:a->centers){
                assert(i<p.size() && cost[i]>=0);d+=cost[i];for(int j=std::max(0,int(i)-1);j<std::min(n,int(i)+2);++j)p[j]^=1;
            }assert(p==q && d==a->cost);}++queries;}
    }
    for(int n:{1,2,4,8})for(int it=0;it<5;++it){
        V cost(2*n);for(auto &c:cost)c=int(rnd()%6)-1;
        V opt(1<<n,INT_MAX),where(2*n);
        for(int i=n;i<2*n;++i)where[i]=1<<(i-n);
        for(int i=n-1;i;--i)where[i]=where[2*i]|where[2*i+1];
        for(int m=0;m<(1<<(2*n-1));++m){int d=0,out=0;bool ok=true;for(int i=1;i<2*n;++i){if(m>>(i-1)&1){
            if(cost[i]<0){ok=false;break;}d+=cost[i];out^=where[i];}}
        if(ok)opt[out]=std::min(opt[out],d);}
        for(int b=0;b<(1<<n);++b){auto a=dyadic_interval_flip_cost(V(n),digits(b,n),cost);assert((a?a->cost:INT_MAX)==opt[b]);
            if(a){int x=0,d=0;for(auto v:a->heap_nodes){assert(v>0 && v<cost.size() && cost[v]>=0);d+=cost[v];x^=where[v];}assert(x==b && d==a->cost);}++queries;}
    }
    for(int it=0;it<5000;++it){int n=int(rnd()%8),m=int(rnd()%9);auto p=digits(int(rnd()%(1<<n)),n),q=digits(int(rnd()%(1<<n)),n);
        std::vector<SetOneOffer> offers;
        for(int j=0;j<m;++j){U l=rnd()%(n+1),r=rnd()%(n+1);if(l>r)std::swap(l,r);offers.push_back({l,r,int(rnd()%5)});}
        int best=INT_MAX;for(int mask=0;mask<(1<<m);++mask){V v=p;int c=0;for(int j=0;j<m;++j){if(mask>>j&1){
            auto [l,r,w]=offers[j];c+=w;std::fill(v.begin()+l,v.begin()+r,1);}}
        if(v==q)best=std::min(best,c);}
        auto a=dictionary_set_one_cover(p,q,offers);assert((a?a->cost:INT_MAX)==best);
        if(a){int c=0;for(auto id:a->ids){assert(id<offers.size());auto [l,r,w]=offers[id];c+=w;std::fill(p.begin()+l,p.begin()+r,1);}assert(p==q && c==a->cost);}++queries;}
}
static void paint(){
    for(int n=0;n<=4;++n){int states=power(3,n);
        for(int a=0;a<states;++a){auto p=digits(a,n,3);
            auto dp=bfs(a,states,[&](int x,auto go){auto v=digits(x,n,3);for(int i=0;i<n;++i)for(int c=0;c<3;++c){
                V u=v;std::fill(u.begin(),u.begin()+i+1,c);go(code(u,3));
                u=v;std::fill(u.begin()+i,u.end(),c);go(code(u,3));}});
            for(int b=0;b<states;++b){auto q=digits(b,n,3);auto ans=two_ended_literal_painting(p,q);assert(ans && int(ans->size())==dp[b]);
                V v=p;for(auto [l,r,c]:*ans){assert(l<r && r<=v.size() && (l==0 || r==v.size()));std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);++queries;}
        }
    }
    // Enumerate all chronological choices of positions (not a reverse greedy).
    for(int n=0;n<=3;++n)for(int a=0;a<(1<<n);++a)for(int m=0;m<=4;++m)for(int s=0;s<power(3,m);++s){
        auto p=digits(a,n),colors=digits(s,m,3);V reached(power(3,n));
        auto visit=[&](auto&& self,int k,V v)->void{if(k==m){reached[code(v,3)]=1;return;}
            for(int i=0;i<n;++i){V u=v;u[i]=colors[k];self(self,k+1,u);}};visit(visit,0,p);
        for(int b=0;b<power(3,n);++b){auto q=digits(b,n,3);auto ans=ordered_point_repainting(p,q,colors);assert(bool(ans)==bool(reached[b]));
            if(ans){V v=p;assert(ans->size()==colors.size());for(int j=0;j<m;++j){assert((*ans)[j]<v.size());v[(*ans)[j]]=colors[j];}assert(v==q);}++queries;}
    }
}
static void amounts(){
    std::mt19937 rnd(34);
    for(int n=0;n<=5;++n){int states=power(3,n);V zero(n);
        for(int it=0;it<50;++it){
            V end(n);for(int i=0;i<n;++i)end[i]=i+int(rnd()%(n-i+1));
            for(int mode=0;mode<(it?1:2);++mode){
                auto d=bfs(0,states,[&](int x,auto go){auto v=digits(x,n,3);for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){
                    if(mode==0?r!=end[l]:(l!=0 && r!=n))continue;
                    auto u=v;bool ok=true;for(int i=l;i<r;++i)if(++u[i]>2)ok=false;if(ok)go(code(u,3));
                }});
                for(int b=0;b<states;++b){V q=digits(b,n,3),v(n);
                    if(!mode){auto a=start_anchored_unit_intervals(zero,q,end);assert((a?a->moves:-1)==d[b]);
                        if(a){std::int64_t num=0;for(int i=0;i<n;++i){num+=a->times[i];for(int j=i;j<end[i];++j)v[j]+=int(a->times[i]);}assert(v==q && num==a->moves);}}
                    else {auto a=two_ended_unit_increment(zero,q);assert((a?a->moves:-1)==d[b]);
                        if(a){std::int64_t num=0;for(auto [l,r,k]:a->batches){assert(l<r && (l==0 || r==v.size()));num+=k;for(U j=l;j<r;++j)v[j]+=int(k);}assert(v==q && num==a->moves);}}
                    ++queries;
                }
            }
        }
        for(int b=0;b<states;++b){auto q=digits(b,n,3);auto d=bfs(0,states,[&](int x,auto go){auto v=digits(x,n,3);
            for(int l=0;l<n;++l){V u=v;u[l]=q[l];go(code(u,3));u=v;for(int r=l;r<n;++r){
                if(v[r]>=q[r])break;
                ++u[r];go(code(u,3));}}});
            auto a=fence_horizontal_vertical_strokes(zero,q);assert(a && int(a->moves)==d[b]);
            V v(n);std::int64_t num=0;for(auto [kind,l,r,k]:a->batches){assert(l<r && r<=v.size());num+=k;
                if(kind==FenceStrokeBatch::vertical){assert(r==l+1 && k==1);v[l]=q[l];}
                else for(U j=l;j<r;++j){v[j]+=int(k);assert(v[j]<=q[j]);}}
            assert(v==q && num==std::int64_t(a->moves));++queries;}
    }
}
int main(){
    // Codeforces 448C, the three published examples.
    for(auto [target,expect]:std::vector<std::pair<V,int>>{{{2,2,1,2,1},3},{{2,2},2},{{5},1}})
        assert(fence_horizontal_vertical_strokes(V(target.size()),target)->moves==U(expect));
    // Codeforces 1481C, all six published cases; the witness is not unique.
    auto sample=[](V src,V dst,V colors,bool feasible) {
        auto a=ordered_point_repainting(src,dst,colors);assert(bool(a)==feasible);
        if(a){assert(a->size()==colors.size());for(U j=0;j<colors.size();++j)src[a->at(j)]=colors[j];assert(src==dst);}
    };
    sample({1},{1},{1},true);
    sample({1,2,2,1,1},{1,2,2,1,1},{1,2},true);
    sample({2,2,2},{2,2,2},{2,3,2},true);
    sample({7,3,2,1,7,9,4,2,7,9},{9,9,2,1,4,9,4,2,3,9},{9,9,7,4,3},true);
    sample({1,2,2,1,1},{1,2,2,1,1},{3,3},false);
    sample({3,4,2,4,1,2},{2,3,1,3,1,1},{2,2,3,4},false);
    local_binary();subset_flips();paint();amounts();
    assert(!dyadic_interval_flip_cost(V(3),V(3),V(6)));
    assert(!dictionary_set_one_cover(V{0},V{1},std::vector<SetOneOffer>{{0,2,1}}));
    assert(!clipped_lights_out_line(V{2},V{0},V{0}));
    assert(!fence_horizontal_vertical_strokes(V{1},V{0}));
    assert(!start_anchored_unit_intervals(V{0},V{1},V{-1}));
    assert(!east_facilitated_flips(V{1},V{0}));
    assert(dyadic_interval_flip_cost(V{},V{},V{})->cost==0);
    assert(start_anchored_unit_intervals(V{INT_MIN},V{INT_MAX},V{1})->moves==4294967295LL);
    assert(two_ended_unit_increment(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);
    const int n=200000;V p(n),q(n);std::iota(q.begin(),q.end(),0);
    assert(fence_horizontal_vertical_strokes(p,q)->moves==U(n-1)); // no recursion on a degenerate Cartesian tree
    std::cout<<queries<<" bounded exhaustive / oracle comparisons passed\n";
}
