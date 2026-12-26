#include "daily/algorithm/FirstReturnColorTreePaths.hpp"
#include "daily/algorithm/MarkedRoadTupleItineraries.hpp"
#include "daily/algorithm/BoundedWeightDownchainPartition.hpp"
#include "daily/algorithm/EqualXorTreeCutBudget.hpp"
#include "daily/algorithm/MonochromeTreeFloodFlips.hpp"
#include "daily/algorithm/ObstaclePipelineLevelPlan.hpp"
#include "daily/algorithm/SpanBoundedConnectedTreeCrews.hpp"
#include "daily/algorithm/TwoHopSubwayDistanceTotal.hpp"
#include "daily/algorithm/AlternatingTreeTerritoryRace.hpp"
#include "daily/algorithm/BipartiteTeamGroupPairCount.hpp"
#include <bit>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using U=uint64_t;
int main(){
    mt19937 rng(280119); auto rd=[&](int k){return int(rng()%k);};
    int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int trial=0;trial<720;++trial){
        int n=1+rd(8),all=(1<<n)-1;V adj(n),p(n,-1),top,c(n),b(n),mark(n);
        vector<uint32_t>w(n);vector<U>x(n);vector<int32_t>h(n);
        for(int v=1;v<n;++v){int u=rd(v);adj[u]|=1<<v;adj[v]|=1<<u;}
        int r=rd(n);top.push_back(r);
        for(size_t i=0;i<top.size();++i){int v=top[i];for(int u=0;u<n;++u)if((adj[v]>>u&1) && u!=p[v]){p[u]=v;top.push_back(u);}}
        for(int v=0;v<n;++v){c[v]=rd(4)-2;b[v]=rd(2);mark[v]=(v==r?0:rd(2));w[v]=1+rd(5);x[v]=rd(6);h[v]=rd(8)-4;}
        vector<V> paths(n,V(n)),dist(n,V(n)),use(n,V(n));
        for(int s=0;s<n;++s){V vis{s};paths[s][s]=1<<s;
            for(size_t j=0;j<vis.size();++j){int v=vis[j];
                for(int u=0;u<n;++u)if((adj[v]>>u&1) && !paths[s][u]){
                    vis.push_back(u);paths[s][u]=paths[s][v]|(1<<u);dist[s][u]=dist[s][v]+1;use[s][u]=use[s][v]+mark[p[u]==v?u:v];
                }
            }
        }
        U colpaths=0,subway=0;
        for(int a=0;a<n;++a){V q{a},newdist(n,-1);newdist[a]=0;
            for(size_t i=0;i<q.size();++i)for(int j=0;j<n;++j)if(newdist[j]<0 && dist[q[i]][j]<=2){q.push_back(j);newdist[j]=newdist[q[i]]+1;}
            for(int b1=a+1;b1<n;++b1){subway+=newdist[b1];if(c[a]!=c[b1])continue;bool match=true;
                for(int j=0;j<n;++j)if(j!=a && j!=b1 && (paths[a][b1]>>j&1) && c[j]==c[a])match=false;
                colpaths+=match;
            }
        }
        ok(first_return_color_tree_paths(p,c)==colpaths);ok(two_hop_subway_distance_total(p)==subway);
        int k=rd(5);uint32_t mod=1+rd(90);U tours=0;
        auto tuple=[&](auto&& self,int i,int prev,bool hit)->void {
            if(i==k){tours+=hit;return;}
            for(int j=0;j<n;++j)self(self,i+1,j,hit || (i>0 && use[prev][j]>0));
        };
        tuple(tuple,0,0,false);ok(marked_road_tuple_itineraries(p,mark,k,mod)==tours%mod);
        int len=1+rd(n),cap=rd(15),K=1+rd(n+2),best=n+1;bool can=false;
        for(int cuts=0;cuts<=all;++cuts){
            if(cuts>>r&1)continue;
            V group(n),child_count(n),cnt(n),sum(n);vector<U> xs(n);
            bool valid=true;
            for(int v:top){bool newpart=v==r || (cuts>>v&1);group[v]=newpart?v:group[p[v]];
                if(!newpart && ++child_count[p[v]]>1)valid=false;
                ++cnt[group[v]];sum[group[v]]+=int(w[v]);xs[group[v]]^=x[v];
            }
            int pieces=0;bool equal=true;
            for(int v=0;v<n;++v)if(cnt[v]){++pieces;if(xs[v]!=xs[r])equal=false;if(cnt[v]>len || sum[v]>cap)valid=false;}
            if(valid)best=min(best,pieces);
            can|=pieces>=2 && pieces<=K && equal;
        }
        auto partition=bounded_weight_downchain_partition(p,w,len,cap);
        ok((partition?int(partition->size()):n+1)==best);
        if(partition){int seen=0;for(const auto&path:*partition){U sum=0;assert(!path.empty() && int(path.size())<=len);
                for(size_t i=0;i<path.size();++i){int v=path[i];assert(v>=0 && v<n && !(seen>>v&1));assert(i==0 || p[v]==path[i-1]);seen|=1<<v;sum+=w[v];}assert(sum<=U(cap));}assert(seen==all);}
        ok(equal_xor_tree_cut_budget(p,x,K)==can);
        auto flood=[&](int seed,int allowed){
            int old=0,seen=seed&allowed;
            while(old!=seen){old=seen;for(int u=0;u<n;++u)if(old>>u&1)seen|=adj[u]&allowed;}
            return seen;
        };
        int init=0;for(int v=0;v<n;++v)init|=b[v]<<v;
        V q{init},d(1<<n,-1);d[init]=0;
        int shortest=n;
        for(size_t i=0;i<q.size();++i){int mask=q[i];if(!mask || mask==all){shortest=d[mask];break;}
            for(int v=0;v<n;++v){int mask2=mask^flood(1<<v,(mask>>v&1)?mask:(all^mask));if(d[mask2]<0){q.push_back(mask2);d[mask2]=d[mask]+1;}}
        }
        ok(monochrome_tree_flood_flips(p,b)==shortest);
        int span=rd(6);U sets=0;
        for(int mask=1;mask<=all;++mask)if(flood(mask&-mask,mask)==mask){int low=10,high=-10;
            for(int v=0;v<n;++v)if(mask>>v&1){low=min(low,int(h[v]));high=max(high,int(h[v]));}
            sets+=(high-low<=span);
        }
        ok(span_bounded_connected_tree_crews(p,h,span,mod)==sets%mod);
        if(n>1){int first=rd(n),second=(first+1+rd(n-1))%n;
            auto play=[&](auto&& self,int me,int other)->bool{
                int move=0;for(int v=0;v<n;++v)if(me>>v&1)move|=adj[v];
                move&=all^ (me|other);
                while(move){int bit=move&-move;move-=bit;if(!self(self,other,me|bit))return true;}
                return false;
            };
            ok(alternating_tree_territory_race(p,first,second).first_wins()==play(play,1<<first,1<<second));
        }
        int groups=1+rd(6);V g(n);vector<pair<int,int>> edges;
        for(int v=0;v<n;++v){g[v]=rd(groups);for(int u=0;u<=v;++u)if(rd(u==v?20:4)==0)edges.emplace_back(u,v);}
        U good=0;for(int a=0;a<groups;++a)for(int b1=a+1;b1<groups;++b1){
            int active=0;for(int v=0;v<n;++v)if(g[v]==a || g[v]==b1)active|=1<<v;
            for(int mask=0;mask<=all;++mask){bool valid=true;for(auto[u,v]:edges)if((active>>u&1) && (active>>v&1) && ((mask>>u&1)==(mask>>v&1)))valid=false;
                if(valid){++good;break;}}
        }
        ok(bipartite_team_group_pair_count(groups,g,edges)==good);
    }
    for(int n=0;n<=8;++n)for(int m=0;m<(1<<n);++m)for(int a=0;a<=2;++a)for(int b=0;b<=2;++b){string s(n,'0');for(int i=0;i<n;++i)if(m>>i&1)s[i]='1';
        optional<U> best;for(int levels=0;levels<(1<<(n+1));++levels){
            if((levels&1) || (levels>>n&1))continue;
            U cost=b;bool valid=true;for(int i=0;i<n;++i){int x=(levels>>i)&1,y=(levels>>(i+1))&1;if(s[i]=='1' && (!x || !y))valid=false;
                cost+=a*(1+abs(x-y))+b*(1+y);}
            if(valid && (!best || cost<*best))best=cost;
        }
        ok(obstacle_pipeline_level_cost(s,a,b)==best);
    }
    cout<<checks<<" independent comparisons passed\n";
}
