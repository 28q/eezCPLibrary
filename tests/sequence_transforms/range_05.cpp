#include "daily/algorithm/BalloonErasureSurvivors.hpp"
#include "daily/algorithm/DyadicLiteralRepaint.hpp"
#include "daily/algorithm/LeftmostMinSumContractions.hpp"
#include "daily/algorithm/LowerNeighborErasure.hpp"
#include "daily/algorithm/MexContractionZeroCount.hpp"
#include "daily/algorithm/MonotonePointErasure.hpp"
#include "daily/algorithm/PricedIntervalToggles.hpp"
#include "daily/algorithm/StockedPricedIntervalSteps.hpp"
#include "daily/algorithm/SwapUnitValueAlignment.hpp"
#include "daily/algorithm/ThresholdWindowActivation.hpp"
#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;using V=std::vector<int>;using U=std::size_t;
static int power(int a,int b){int d=1;while(b--)d*=a;return d;}
static V dec(int s,int n,int b){V a(n);for(auto&x:a){x=s%b;s/=b;}return a;}
static int enc(const V&v,int b){int c=0;for(U i=v.size();i--;)c=c*b+v[i];return c;}
static long long checks;
template<class N>static V dij(int states,int first,N expand){
    V d(states,INT_MAX);using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> w;
    d[first]=0;w.emplace(0,first);
    while(!w.empty()){auto [cost,x]=w.top();w.pop();if(d[x]!=cost)continue;expand(x,[&](int y,int add){if(cost+add<d[y]){d[y]=cost+add;w.emplace(d[y],y);}});}return d;
}
static void windows(){
    std::mt19937 rng(455);
    for(int it=0;it<6000;++it){int n=int(rng()%7),m=int(rng()%8);auto p=dec(int(rng()%(1<<n)),n,2),q=dec(int(rng()%(1<<n)),n,2);
        std::vector<PricedToggleWindow> opts;std::vector<StockedIntervalStep> offers;
        for(int j=0;j<m;++j){int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);
            opts.push_back({l,r,int(rng()%6)});offers.push_back({l,r,(rng()%2?1:-1),int(rng()%3),int(rng()%5)});
        }
        int best=INT_MAX;for(int b=0;b<(1<<m);++b){
            auto v=p;int c=0;for(int j=0;j<m;++j)if(b>>j&1){auto [l,r,z]=opts[j];for(int i=l;i<r;++i)v[i]^=1;c+=z;}
            if(v==q)best=std::min(best,c);
        }
        auto x=priced_interval_toggles(p,q,opts);assert((x?x->cost:INT_MAX)==best);
        if(x){auto v=p;int c=0;for(auto j:x->ids){auto [l,r,z]=opts.at(j);c+=z;for(int i=l;i<r;++i)v[i]^=1;}assert(c==x->cost && v==q);}
        best=INT_MAX;auto search=[&](auto&& self,int j,V v,int cost)->void{
            if(j==m){if(v==q)best=std::min(best,cost);return;}
            auto [l,r,s,cap,z]=offers[j];for(int k=0;k<=cap;++k){self(self,j+1,v,cost+k*z);for(int i=l;i<r;++i)v[i]+=s;}
        };
        search(search,0,p,0);auto f=stocked_priced_interval_steps(p,q,offers);assert((f?f->cost:INT_MAX)==best);
        if(f){auto v=p;int c=0;for(int j=0;j<m;++j){auto [l,r,s,cap,z]=offers[j];auto k=f->uses[j];assert(k>=0 && k<=cap);
            c+=z*int(k);for(int i=l;i<r;++i)v[i]+=s*int(k);}assert(c==f->cost && v==q);}
        checks+=2;
    }
    V p(40),q(40);std::vector<PricedToggleWindow> o;
    for(int i=0;i<40;i+=2){o.push_back({i,i+1,1});q[i]=1;}
    assert(priced_interval_toggles(p,q,o)->cost==20); // 40 global terminals, 2 in each component
    for(int n=0;n<=7;++n)for(int k=1;k<=n+1;++k)for(int t=0;t<=k;++t)for(int a=0;a<(1<<n);a+=n>5?5:1){
        auto d=dij(1<<n,a,[&](int x,auto go){for(int l=0;l+k<=n;++l){
            auto mask=((1<<k)-1)<<l;if(std::popcount(unsigned(x&mask))>=t)go(x|mask,1);
        }});
        for(int b=0;b<(1<<n);++b){
            auto act=threshold_window_activation(dec(a,n,2),dec(b,n,2),U(k),U(t));assert(bool(act)==(d[b]!=INT_MAX));
            if(act){auto x=a;for(auto l:*act){int mask=((1<<k)-1)<<l;assert(std::popcount(unsigned(x&mask))>=t);x|=mask;}assert(x==b);}++checks;
        }
    }
}
static void edits(){
    std::mt19937 rng(96);
    for(int n=0;n<=4;++n){int states=power(3,n);
        for(int a=0;a<states;++a)for(int it=0;it<2;++it){
            int unit=int(rng()%4),sw=int(rng()%4);auto p=dec(a,n,3);
            auto d=dij(states,a,[&](int x,auto go){
                auto u=dec(x,n,3);for(int i=0;i<n;++i){
                    for(int s:{-1,1})if(u[i]+s>=0 && u[i]+s<3){auto v=u;v[i]+=s;go(enc(v,3),unit);}
                    if(i){auto v=u;std::swap(v[i-1],v[i]);go(enc(v,3),sw);}
                }
            });
            for(int b=0;b<states;++b){
                auto q=dec(b,n,3);auto w=swap_unit_value_alignment(p,q,unit,sw);assert(w && w->cost==d[b]);
                int cost=0;auto perm=w->source_for_target;for(int i=0;i<n;++i){
                    cost+=unit*std::abs(p[perm[i]]-q[i]);for(int j=0;j<i;++j)if(perm[j]>perm[i])cost+=sw;
                }
                std::sort(perm.begin(),perm.end());for(int i=0;i<n;++i)assert(perm[i]==U(i));assert(cost==w->cost);++checks;
            }
        }
    }
    for(int n:{1,2,4})for(int it=0;it<16;++it){
        V fee(2*n);for(auto& v:fee)v=int(rng()%7)-1;const int states=power(3,n);auto a=int(rng()%states);
        V lo(2*n),hi(2*n);for(int i=0;i<n;++i){lo[n+i]=i;hi[n+i]=i+1;}
        for(int i=n-1;i;--i){lo[i]=lo[2*i];hi[i]=hi[2*i+1];}
        auto p=dec(a,n,3);
        auto d=dij(states,a,[&](int x,auto go){
            auto u=dec(x,n,3);for(int i=1;i<2*n;++i)if(fee[i]>=0)for(int c=0;c<3;++c){
                auto v=u;std::fill(v.begin()+lo[i],v.begin()+hi[i],c);go(enc(v,3),fee[i]);
            }
        });
        for(int b=0;b<states;++b){auto q=dec(b,n,3);auto s=dyadic_literal_repaint(p,q,fee);assert((s?s->cost:INT_MAX)==d[b]);
            if(s){auto v=p;int cost=0;for(auto [node,c]:s->strokes){assert(fee[node]>=0);std::fill(v.begin()+lo[node],v.begin()+hi[node],c);cost+=fee[node];}assert(q==v && cost==s->cost);}++checks;
        }
    }
}
static void deletion(){
    for(int n=0;n<=6;++n)for(int a=0;a<power(3,n);++a){
        auto p=dec(a,n,3);std::map<V,int> coin;coin[p]=0;std::vector<std::set<V>> level(n+1);level[n].insert(p);
        std::set<V> lower{p},monotone{p};for(int len=n;len;--len){
            for(auto u:level[len])for(int i=0;i<len;++i){
                auto v=u;v.erase(v.begin()+i);level[len-1].insert(v);
                const int c=coin.at(u)+(i?u[i-1]:1)*u[i]*(i+1<len?u[i+1]:1);
                if(!coin.contains(v) || c>coin[v])coin[v]=c;
                if(lower.contains(u) && ((i && u[i-1]+1==u[i])||(i+1<len && u[i+1]+1==u[i])))lower.insert(v);
                if(monotone.contains(u) && i && i+1<len && std::min(u[i-1],u[i+1])<=u[i] && u[i]<=std::max(u[i-1],u[i+1]))monotone.insert(v);
            }
        }
        std::vector<V> goals;for(int m=0;m<=std::min(n,2);++m)for(int b=0;b<power(3,m);++b)goals.push_back(dec(b,m,3));
        for(const auto& [v,c]:coin){(void)c;goals.push_back(v);}
        for(const auto& q:goals){
            auto s=lower_neighbor_erasure(p,q);auto mono=monotone_point_erasure(p,q);auto b=balloon_erasure_survivors(p,q);
            assert(bool(s)==lower.contains(q) && bool(mono)==monotone.contains(q));
            assert((b?b->reward:-1)==(coin.contains(q)?coin.at(q):-1));
            for(int mode=0;mode<3;++mode){
                if((mode==0 && !s)||(mode==1 && !mono)||(mode==2 && !b))continue;
                std::vector<U> live(n);std::iota(live.begin(),live.end(),0);
                auto count=mode==0?s->size():mode==1?mono->size():b->erase.size();int reward=0;
                for(U t=0;t<count;++t){
                    auto i=mode==0?s->at(t).index:mode==1?mono->at(t):b->erase.at(t);
                    auto it=std::find(live.begin(),live.end(),i);assert(it!=live.end());
                    auto left=it==live.begin()?U(n):*(it-1),right=it+1==live.end()?U(n):*(it+1);
                    if(mode==0){auto j=s->at(t).donor;assert((j==left || j==right) && j<U(n) && p[j]+1==p[i]);}
                    if(mode==1){assert(left<U(n) && right<U(n) && std::min(p[left],p[right])<=p[i] && p[i]<=std::max(p[left],p[right]));}
                    if(mode==2)reward+=(left<U(n)?p[left]:1)*p[i]*(right<U(n)?p[right]:1);
                    live.erase(it);
                }
                V out;for(auto i:live)out.push_back(p[i]);assert(out==q);
                if(mode==2)assert(reward==b->reward);
            }
            checks+=3;
        }
    }
}
static void contraction(){
    for(int n=0;n<=5;++n)for(int a=0;a<power(3,n);++a){
        const auto p=dec(a,n,3);std::map<V,int> d;std::queue<V>w;d[p]=0;w.push(p);
        while(!w.empty()){
            auto u=w.front();w.pop();for(U l=0;l<u.size();++l){std::set<int> seen;for(U r=l;r<u.size();++r){
                seen.insert(u[r]);int mex=0;while(seen.contains(mex))++mex;
                auto v=u;v.erase(v.begin()+l+1,v.begin()+r+1);v[l]=mex;
                if(!d.contains(v)){d[v]=d[u]+1;w.push(v);}
            }}
        }
        for(int m=0;m<=n;++m){
            auto q=V(m);auto ans=mex_contraction_zero_count(p,U(m));assert((ans?int(ans->moves):-1)==(d.contains(q)?d.at(q):-1));
            if(ans){U pos=0,cost=0;for(auto [l,r,steps]:ans->blocks){assert(l==pos && l<r);pos=r;std::set<int> vals(p.begin()+l,p.begin()+r);
                if(steps==0){assert(r==l+1 && p[l]==0);}else if(steps==1){assert(!vals.contains(0));}
                else{assert(steps==2 && vals.contains(0) && r>l+1);}cost+=steps;
            }assert(cost==ans->moves && pos==p.size());}++checks;
        }
        std::vector<std::int64_t> v(p.begin(),p.end());V ids(n);std::iota(ids.begin(),ids.end(),0);U moves=0;
        for(;;){
            auto s=leftmost_min_sum_contractions(p,v);assert(s && s->size()==moves);
            if(!v.empty()){auto bad=v;++bad[0];assert(!leftmost_min_sum_contractions(p,bad));}
            if(v.size()<2)break;
            U i=0;for(U j=1;j+1<v.size();++j)if(v[j]+v[j+1]<v[i]+v[i+1])i=j;
            v[i]+=v[i+1];v.erase(v.begin()+i+1);ids.erase(ids.begin()+i+1);++moves;++checks;
        }
    }
}
int main(){
    windows();edits();deletion();contraction();
    assert(!threshold_window_activation(V{0},V{1},2,1));
    assert(!mex_contraction_zero_count(V{-1},1));
    assert(!priced_interval_toggles(V{0},V{1},std::vector<PricedToggleWindow>{{0,2,1}}));
    assert(!stocked_priced_interval_steps(V{0},V{1},std::vector<StockedIntervalStep>{{0,1,0,1,1}}));
    assert(!dyadic_literal_repaint(V(3),V(3),V(6)));
    std::cout<<checks<<" independent reference / replay checks passed\n";
}
