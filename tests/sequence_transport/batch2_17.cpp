#include "daily/algorithm/SemesterCappedPrerequisitePlan.hpp"
#include "daily/algorithm/MaximumAdjacentTierGrouping.hpp"
#include "daily/algorithm/FavoriteNeighborCircleInvites.hpp"
#include "daily/algorithm/ResendingNetworkIdleTime.hpp"
#include "daily/algorithm/BranchDivisibleServerPairs.hpp"
#include "daily/algorithm/NoRevisitTreeJumpProbability.hpp"
#include "daily/algorithm/OutdegreeOneRoadOrientations.hpp"
#include "daily/algorithm/UniformJumpPowerToReachAll.hpp"
#include "daily/algorithm/FewestFlightsRichestSouvenirs.hpp"
#include "daily/algorithm/OpposingShortestRoutesNoCollision.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){
    mt19937 rng(35815453);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int test=0;test<550;++test){int n=1+rd(7),all=(1<<n)-1;V p(n,-1),adj(n);vector<uint32_t>w(n);vector<P> tree;
        for(int i=1;i<n;++i){int u=rd(i);p[i]=u;adj[i]|=1<<u;adj[u]|=1<<i;w[i]=1+rd(7);tree.emplace_back(u,i);}
        vector<V>wd(n,V(n,1000)),ud(n,V(n,1000));for(int i=0;i<n;++i)wd[i][i]=ud[i][i]=0;
        for(int i=1;i<n;++i){wd[i][p[i]]=wd[p[i]][i]=w[i];ud[i][p[i]]=ud[p[i]][i]=1;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)wd[i][j]=min(wd[i][j],wd[i][k]+wd[k][j]);
        uint32_t speed=1+rd(5);vector<U> expected(n);
        for(int v=0;v<n;++v)for(int a=0;a<n;++a)for(int b=0;b<a;++b)if(a!=v && b!=v && wd[a][b]==wd[a][v]+wd[v][b] && wd[a][v]%speed==0 && wd[v][b]%speed==0)++expected[v];
        ok(branch_divisible_server_pairs(p,w,speed)==expected);
        int time=rd(n+3);vector<long double> pos(n);
        auto jump=[&](auto&& self,int v,int mask,int t,long double mass)->void{
            int moves=adj[v]&~mask;if(!t || !moves){pos[v]+=mass;return;}
            int cnt=popcount(unsigned(moves));for(int u=0;u<n;++u)if(moves>>u&1)self(self,u,mask|(1<<u),t-1,mass/cnt);
        };jump(jump,0,1,time,1.0L);
        for(int v=0;v<n;++v){auto prob=no_revisit_tree_jump_probability(p,v,time);ok(prob.positive==(pos[v]>0) && abs(prob.approximate()-pos[v])<1e-14L);}
        vector<P> e=tree;for(int j=0;j<2 && n>1;++j){int a=rd(n),b=(a+1+rd(n-1))%n;e.emplace_back(a,b);ud[a][b]=ud[b][a]=1;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)ud[i][j]=min(ud[i][j],ud[i][k]+ud[k][j]);
        vector<uint32_t> pat(n);for(int i=1;i<n;++i)pat[i]=1+rd(7);
        V replies(6*n+20);int end=0;
        for(int t=0;t<=2*n;++t)for(int v=1;v<n;++v){if(t>=2*ud[0][v])continue;if(uint32_t(t)%pat[v]==0)++replies[t+2*ud[0][v]];}
        for(int t=0;t<int(replies.size());++t)if(replies[t])end=t+1;
        ok(resending_network_idle_time(n,e,pat)==U(end));
        uint32_t mod=1+rd(43);U count=0;
        for(unsigned mask=0;mask<(1u<<e.size());++mask){V deg(n);for(size_t j=0;j<e.size();++j)++deg[(mask>>j&1)?e[j].first:e[j].second];
            if(all_of(deg.begin(),deg.end(),[](int x){return x==1;}))++count;}
        ok(outdegree_one_road_orientations(n,e,mod)==count%mod);
        if(n<=5){auto arcs=e;if(test%3==0)arcs.clear();auto z=maximum_adjacent_tier_grouping(n,arcs);
            V lab(n);int best=-1;auto assign=[&](auto&& self,int i)->void{
                if(i<n){for(int a=0;a<n;++a){lab[i]=a;self(self,i+1);}return;}
                for(auto[a,b]:arcs)if(abs(lab[a]-lab[b])!=1)return;
                int chosen=0;for(int v:lab)chosen|=1<<v;
                if((chosen&(chosen+1))==0)best=max(best,popcount(unsigned(chosen)));
            };assign(assign,0);ok((z?z->groups:-1)==best);
            if(z){for(auto[a,b]:arcs)assert(abs(z->tier[a]-z->tier[b])==1);
                V used(best);for(int a:z->tier){assert(a>=0 && a<best);++used[a];}assert(*min_element(used.begin(),used.end())>0);}
        }
        if(n>=2){V f(n);for(int v=0;v<n;++v)f[v]=(v+1+rd(n-1))%n;
            auto valid=[&](const V& circle){int sz=int(circle.size());if(sz<2)return false;
                for(int i=0;i<sz;++i)if(f[circle[i]]!=circle[(i+1)%sz] && f[circle[i]]!=circle[(i+sz-1)%sz])return false;
                return true;};
            int best=0;
            for(int mask=1;mask<=all;++mask){V circle;for(int v=0;v<n;++v)if(mask>>v&1)circle.push_back(v);if(int(circle.size())<=best)continue;
                do{if(valid(circle)){best=int(circle.size());break;}}while(next_permutation(circle.begin()+1,circle.end()));}
            auto ans=favorite_neighbor_circle_invites(f);ok(int(ans.size())==best && valid(ans));sort(ans.begin(),ans.end());assert(adjacent_find(ans.begin(),ans.end())==ans.end());
        }
        int cap=1+rd(n);vector<P> prereq;V req(n);
        for(int a=0;a<n;++a)for(int b=0;b<n;++b)if(a!=b && rd(10)==0){prereq.emplace_back(a,b);req[b]|=1<<a;}
        V dp(1<<n,n+1);dp[0]=0;for(int mask=1;mask<=all;++mask){
            for(int term=mask;term;term=(term-1)&mask){int before=mask^term;if(popcount(unsigned(term))>cap)continue;
                bool yes=true;for(int v=0;v<n;++v)if((term>>v&1) && (req[v]&~before))yes=false;
                if(yes)dp[mask]=min(dp[mask],1+dp[before]);}}
        auto semesters=semester_capped_prerequisite_plan(n,prereq,cap);ok((semesters?int(semesters->size()):n+1)==dp[all]);
        if(semesters){int complete=0;for(const auto& term:*semesters){int now=0;assert(int(term.size())<=cap);for(int v:term){assert(!(complete>>v&1) && !(now>>v&1) && !(req[v]&~complete));now|=1<<v;}complete|=now;}assert(complete==all);}
        vector<JumpPlatform> points(n);for(auto&x:points){x.x=rd(10)-5;x.y=rd(10)-5;x.power=1+rd(5);}
        auto reach=[&](int s,int gain){int vis=1<<s,last=-1;while(vis!=last){last=vis;for(int a=0;a<n;++a)if(last>>a&1)for(int b=0;b<n;++b)
                    if(abs(points[a].x-points[b].x)+abs(points[a].y-points[b].y)<=int(points[a].power)*gain)vis|=1<<b;}return vis;};
        int gain=0;for(;;++gain){bool yes=false;for(int s=0;s<n;++s)if(reach(s,gain)==all)yes=true;if(yes)break;}
        auto plan=uniform_jump_power_to_reach_all(points);ok(plan.first==U(gain) && reach(plan.second,gain)==all);
        vector<P> flights;V out(n);for(int a=0;a<n;++a)for(int b=0;b<n;++b)if(rd(4)==0){flights.emplace_back(a,b);out[a]|=1<<b;}
        vector<U> values(n);for(U& x:values)x=rd(9);
        FewestFlightsRichestSouvenirs trips(values,flights);
        for(int a=0;a<n;++a){V dist(n,n);vector<U> best(n);
            auto path=[&](auto&& self,int v,int mask,int len,U val)->void{
                if(dist[v]>len){dist[v]=len;best[v]=val;}else if(dist[v]==len)best[v]=max(best[v],val);
                for(int b=0;b<n;++b)if((out[v]>>b&1) && !(mask>>b&1))self(self,b,mask|(1<<b),len+1,val+values[b]);};
            path(path,a,1<<a,0,values[a]);for(int b=0;b<n;++b){auto query=trips.query(a,b);ok(query?(query->flights==dist[b] && query->value==best[b]):dist[b]==n);}}
        if(n>=2){vector<OpposingTripRoad>roads;for(auto[a,b]:e)roads.push_back({a,b,uint32_t(1+rd(5))});if(test%5==0)roads.clear();
            int src=rd(n),dst=(src+1+rd(n-1))%n;vector<V> paths;V trajectory{src};int minlen=10000;
            auto dfs=[&](auto&& self,int u,int mask)->void{
                if(u==dst){int len=int(trajectory.size());if(len<minlen){paths.clear();minlen=len;}if(len==minlen)paths.push_back(trajectory);return;}
                for(int j=0;j<int(roads.size());++j){auto [a,b,w]=roads[j];if(u!=a && u!=b)continue;int v=u==a?b:a;if(mask>>v&1)continue;
                    size_t old=trajectory.size();for(int tick=1;tick<2*int(w);++tick){int delta=u==a?tick:2*int(w)-tick;trajectory.push_back(n+32*j+delta);}
                    trajectory.push_back(v);self(self,v,mask|(1<<v));trajectory.resize(old);}
            };dfs(dfs,src,1<<src);U safe=0;for(const auto& x:paths)for(const auto& y:paths){bool ok_=true;
                for(size_t i=0;i<x.size();++i)if(x[i]==y[x.size()-1-i])ok_=false;
                safe+=ok_;}
            ok(opposing_shortest_routes_no_collision(n,roads,src,dst,mod)==safe%mod);
        }
    }
    cout<<checks<<" independent comparisons passed\n";
}
