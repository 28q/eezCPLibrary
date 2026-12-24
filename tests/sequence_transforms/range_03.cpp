#include "daily/algorithm/AppendCopyUnitEdit.hpp"
#include "daily/algorithm/BandedWalkCornerFlips.hpp"
#include "daily/algorithm/CircularUnitArcIncrements.hpp"
#include "daily/algorithm/DecimalThreeWindowTurns.hpp"
#include "daily/algorithm/DifferentNeighborsBitFlip.hpp"
#include "daily/algorithm/EnclosedRunInversion.hpp"
#include "daily/algorithm/FixedRampWindowStamps.hpp"
#include "daily/algorithm/MultiseedLineBroadcast.hpp"
#include "daily/algorithm/NeighborSupportedGrowth.hpp"
#include "daily/algorithm/SaturatingAdjacentAbsorption.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
using V=std::vector<int>;using U=std::size_t;using namespace eez::daily;
static int power(int b,int n){int s=1;while(n--)s*=b;return s;}
static V dec(int x,int n,int b){V v(n);for(auto &s:v){s=x%b;x/=b;}return v;}
static int enc(const V&v,int b){int s=0;for(U i=v.size();i--;)s=s*b+v[i];return s;}
static long long checked;
template<class F>static V bfs(int start,int n,F edges){
    V d(n,-1);std::queue<int> q;q.push(start);d[start]=0;
    while(!q.empty()){auto u=q.front();q.pop();edges(u,[&](int v){if(d[v]<0){d[v]=d[u]+1;q.push(v);}});}return d;
}
static void binary(){
    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){
        const auto p=dec(a,n,2);
        auto run=bfs(a,1<<n,[&](int b,auto next){auto v=dec(b,n,2);for(int i=0;i<n;){
            int j=i+1;while(j<n && v[j]==v[i])++j;
            if(i>0 && j<n)next(b^(((1<<(j-i))-1)<<i));
            i=j;
        }});
        auto flip=bfs(a,1<<n,[&](int b,auto next){auto v=dec(b,n,2);
            for(int i=1;i+1<n;++i)if(v[i-1]!=v[i+1])next(b^(1<<i));
        });
        auto broad=bfs(a,1<<n,[&](int b,auto next){
            auto visit=[&](auto&& self,int i,int x)->void{
                if(i==n){next(x);return;}self(self,i+1,x);
                if(b>>i&1){
                    if(i && !(b>>(i-1)&1))self(self,i+1,x|(1<<(i-1)));
                    if(i+1<n && !(b>>(i+1)&1))self(self,i+1,x|(1<<(i+1)));
                }
            };
            visit(visit,0,b);
        });
        for(int b=0;b<(1<<n);++b){auto q=dec(b,n,2);
            auto x=enclosed_run_inversion(p,q);assert((x?int(x->size()):-1)==run[b]);
            if(x){
                auto z=p;for(auto [l,r]:*x){
                    assert(l>0 && l<r && r<z.size() && z[l-1]!=z[l] && z[r-1]!=z[r]);
                    assert(std::all_of(z.begin()+l,z.begin()+r,[&](int t){return t==z[l];}));
                    for(U i=l;i<r;++i)z[i]^=1;
                }assert(z==q);
            }
            auto y=different_neighbors_bit_flip_distance(p,q);assert((y?*y:-1)==flip[b]);
            auto t=multiseed_line_broadcast(p,q);assert((t?int(t->rounds):-1)==broad[b]);
            if(t){
                V cur=p;
                for(U round=1;round<=t->rounds;++round){
                    V out=cur,used(n);
                    auto fire=[&](U from,U to){assert(cur[from] && !cur[to] && !used[from]);used[from]=1;out[to]=1;};
                    for(auto [i,l,r,lf]:t->seeds){
                        const U left_delay=lf?0:1,right_delay=lf?1:0;
                        if(round>left_delay && round-left_delay<=l){const auto step=round-left_delay;fire(i-step+1,i-step);}
                        if(round>right_delay && round-right_delay<=r){const auto step=round-right_delay;fire(i+step-1,i+step);}
                    }
                    cur.swap(out);
                }
                assert(cur==q);
            }
            checked+=3;
        }
    }
}
static void numeric(){
    for(int n=0;n<=5;++n){
        const int states=power(3,n);V zero(n);
        auto ring=bfs(0,states,[&](int s,auto next){
            auto u=dec(s,n,3);for(int i=0;i<n;++i){auto v=u;for(int k=0;k<n;++k){
                if(++v[(i+k)%n]>2)break;
                next(enc(v,3));
            }}
        });
        for(int b=0;b<states;++b){
            auto q=dec(b,n,3);auto a=circular_unit_arc_increments(zero,q);assert(a && a->moves==ring[b]);
            V v(n);std::int64_t cnt=0;for(auto [i,k,t]:a->arcs){
                assert(i<v.size() && k && k<=v.size() && t>0);cnt+=t;
                for(U j=0;j<k;++j)v[(i+j)%v.size()]+=int(t);
            }
            assert(cnt==a->moves && v==q);++checked;
        }
        for(int a=0;a<states;++a){
            const auto p=dec(a,n,3);
            auto d=bfs(a,states,[&](int s,auto next){
                auto u=dec(s,n,3);for(int i=0;i<n;++i)if(u[i]<2 && ((i>0 && u[i-1]>=u[i]) || (i+1<n && u[i+1]>=u[i]))){
                    auto v=u;++v[i];next(enc(v,3));
                }
            });
            for(int b=0;b<states;++b){
                auto ans=neighbor_supported_growth(p,dec(b,n,3));assert((ans?*ans:-1)==d[b]);++checked;
            }
        }
    }
    for(int n=0;n<=4;++n)for(int k=1;k<=n+1;++k){
        const int states=power(4,n);
        auto exact=bfs(0,states,[&](int s,auto next){
            auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){
                auto v=u;bool ok=true;for(int i=l;i<l+k;++i){v[i]+=i-l+1;if(v[i]>3)ok=false;}
                if(ok)next(enc(v,4));
            }
        });
        for(int b=0;b<states;++b){
            const auto q=dec(b,n,4);
            auto ge=bfs(0,states,[&](int s,auto next){
                auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){
                    auto v=u;for(int i=l;i<l+k;++i)v[i]=std::min(q[i],v[i]+i-l+1);
                    next(enc(v,4));
                }
            });
            for(auto mode:{RampGoal::exact,RampGoal::at_least}){
                auto a=fixed_ramp_window_stamps(V(n),q,k,mode);
                assert((a?a->moves:-1)==(mode==RampGoal::exact?exact[b]:ge[b]));
                if(a){
                    V v(n);std::int64_t cnt=0;for(int i=0;i<n;++i)if(a->times[i]){
                        assert(i+k<=n);cnt+=a->times[i];for(int j=0;j<k;++j)v[i+j]+=int(a->times[i])*(j+1);
                    }
                    for(int i=0;i<n;++i){assert(mode==RampGoal::exact?v[i]==q[i]:v[i]>=q[i]);}
                    assert(cnt==a->moves);
                }
                ++checked;
            }
        }
    }
}
static void copy(){
    for(int n=1;n<=3;++n){
        const int s=power(3,n),t=power(3,n+1);
        for(int a=0;a<s;++a){
            const V p=dec(a,n,3);
            auto d=bfs(a,s+t,[&](int state,auto next){
                bool longer=state>=s;V u=dec(longer?state-s:state,n+int(longer),3);
                if(!longer)for(auto y:u){auto v=u;v.push_back(y);next(s+enc(v,3));}
                for(U i=0;i<u.size();++i)for(int dir:{-1,1})if(u[i]+dir>=0 && u[i]+dir<3){
                    auto v=u;v[i]+=dir;next((longer?s:0)+enc(v,3));
                }
            });
            for(int b=0;b<t;++b){auto q=dec(b,n+1,3);auto x=append_copy_unit_edit(p,q);
                assert(x && x->moves==d[s+b] && x->source<p.size());
                auto v=p;auto diff=[](int a,int b){return std::abs(a-b);};int steps=1+diff(v[x->source],x->value_when_copied);
                v[x->source]=x->value_when_copied;v.push_back(v[x->source]);
                for(U i=0;i<v.size();++i){steps+=diff(v[i],q[i]);}assert(steps==x->moves);++checked;
            }
        }
    }
}
static void palette(){
    for(int n=0;n<=4;++n){
        int states=power(10,n);
        auto d=bfs(0,states,[&](int s,auto next){auto u=dec(s,n,10);
            for(int l=0;l<n;++l)for(int h:{1,9}){auto v=u;for(int i=l;i<n && i<l+3;++i){
                v[i]=(v[i]+h)%10;next(enc(v,10));
            }}
        });
        for(int b=0;b<states;++b){
            if(n==4 && b%17)continue;
            assert(decimal_three_window_turns(V(n),dec(b,n,10))==d[b]);++checked;
        }
    }
}
static void walk(){
    std::mt19937 rng(123);
    for(int n=1;n<=9;++n)for(int it=0;it<15;++it){
        V low(n,-n),high(n,n);for(int i=0;i<n;++i){
            if(rng()%4==0)low[i]=-int(rng()%(n+1));
            if(rng()%4==0)high[i]=int(rng()%(n+1));
        }
        std::vector<V> paths;std::map<V,int> index;
        for(int b=0;b<(1<<(n-1));++b){
            V v(n);bool ok=true;for(int i=1;i<n;++i){v[i]=v[i-1]+((b>>(i-1)&1)?1:-1);if(v[i]<low[i] || v[i]>high[i])ok=false;}
            if(ok){index.emplace(v,int(paths.size()));paths.push_back(v);}
        }
        for(U a=0;a<paths.size();a+=std::max<U>(1,paths.size()/6)){
            auto d=bfs(int(a),int(paths.size()),[&](int s,auto next){auto u=paths[s];
                for(int i=1;i+1<n;++i)if(u[i-1]==u[i+1]){
                    auto v=u;v[i]=2*v[i-1]-u[i];if(index.count(v))next(index.at(v));
                }
            });
            for(U b=0;b<paths.size();++b){auto x=banded_walk_corner_flip_distance(paths[a],paths[b],low,high);
                assert((x?*x:-1)==d[b]);++checked;
            }
        }
    }
}
static void absorb(){
    for(int n=0;n<=5;++n)for(int a=0;a<power(4,n);++a){
        auto p=dec(a,n,4);std::set<V> seen{p};std::queue<V>w;w.push(p);
        while(!w.empty()){
            auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i)for(int dir:{-1,1}){
                auto v=u;v[i]=std::max(0,(u[i]-u[i+1])*dir);v.erase(v.begin()+int(i+1));
                if(seen.insert(v).second)w.push(v);
            }
        }
        std::vector<V> targets(seen.begin(),seen.end());
        for(int m=0;m<=std::min(2,n);++m)for(int b=0;b<power(4,m);++b)targets.push_back(dec(b,m,4));
        for(auto& q:targets){
            auto ans=saturating_adjacent_absorption(p,q);assert(bool(ans)==seen.contains(q));
            if(ans){
                std::map<std::pair<U,U>,int> live;
                for(U i=0;i<p.size();++i)live[{i,i+1}]=p[i];
                for(auto [l,k,r,left,h]:*ans){
                    int x=live.at({l,k}),y=live.at({k,r});assert(h==std::max(0,left?x-y:y-x));
                    live.erase({l,k});live.erase({k,r});live[{l,r}]=h;
                }
                V got;for(auto [interval,h]:live){(void)interval;got.push_back(h);}assert(got==q);
            }++checked;
        }
    }
}
int main(){
    binary();numeric();copy();palette();walk();absorb();
    assert(!neighbor_supported_growth(V{0},V{1}));
    assert(!multiseed_line_broadcast(V{0,0,0},V{1,1,1}));
    assert(circular_unit_arc_increments(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);
    assert(!fixed_ramp_window_stamps(V{0},V{1},0));
    assert(!different_neighbors_bit_flip_distance(V{1},V{2}));
    assert(!enclosed_run_inversion(V{0},V{1}));
    assert(!decimal_three_window_turns(V{0},V{10}));
    assert(!banded_walk_corner_flip_distance(V{0,0},V{0,0},V(2,-2),V(2,2)));
    assert(!append_copy_unit_edit(V{},V{1}));
    bool limit=false;try{(void)saturating_adjacent_absorption(V{64},V{0});}catch(const std::length_error&){limit=true;}assert(limit);
    std::cout<<checked<<" independent oracle and replay checks passed\n";
}
