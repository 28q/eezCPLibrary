#include "daily/algorithm/DailyRelayRadius.hpp"
#include "daily/algorithm/GroupedArrivalQueue.hpp"
#include "daily/algorithm/MinimumDanceStage.hpp"
#include "daily/algorithm/RestStopLeadRewards.hpp"
#include "daily/algorithm/TwoNavigatorComplaints.hpp"
#include "daily/algorithm/TwoTravelerPiggyback.hpp"
#include "daily/algorithm/BoosterCheckpointTour.hpp"
#include "daily/algorithm/SignedTreeItinerary.hpp"
#include "daily/algorithm/NonpreemptiveSeniority.hpp"
#include "daily/algorithm/EscapeTreeBlockers.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <numeric>
using namespace eez::daily;
using V=std::vector<int>;using P=std::pair<int,int>;using E=std::vector<P>;
using U=std::uint32_t;using W=std::uint64_t;
static int checks=0;static void eq(bool b){assert(b);++checks;}
static std::mt19937 rng(20261227);static int rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}
static const int INF=1<<26;
static std::vector<V> distances(int n,const E& roads){
    std::vector<V>d(n,V(n,INF));for(int i=0;i<n;++i)d[i][i]=0;
    for(auto [a,b]:roads)d[a][b]=d[b][a]=1;
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
    return d;
}
static void relay(){
    for(int it=0;it<4000;++it){int n=1+rnd(10),D=rnd(8);std::vector<DailyRelayRoad>e;
        std::vector<V> d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;
        for(int a=0;a<n;++a)for(int b=a+1;b<n;++b)if(!rnd(4)){U w=rnd(8);e.push_back({a,b,w});d[a][b]=d[b][a]=w;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        V seed,ans(n,-1);for(int i=0;i<n;++i)if(!rnd(3)){seed.push_back(i);ans[i]=0;}
        std::vector<U> budgets(D);for(int k=1;k<=D;++k){budgets[k-1]=rnd(15);
            V next=ans;for(int i=0;i<n;++i)if(ans[i]>=0)for(int j=0;j<n;++j)
                if(next[j]<0&&static_cast<U>(d[i][j])<=budgets[k-1])next[j]=k;
            ans=std::move(next);
        }
        eq(daily_relay_radius(n,e,seed,budgets)==ans);
    }
}
static void grouped(){
    for(int it=0;it<300;++it){int n=1+rnd(10);GroupedArrivalQueue q(n);E line;
        for(int i=0;i<100;++i){
            if(rnd(2)){int t=rnd(n),pos=-1;
                for(int j=0;j<static_cast<int>(line.size());++j)if(line[j].first==t)pos=j+1;
                if(pos<0)line.emplace_back(t,i);else line.insert(line.begin()+pos,{t,i});q.enter(t,i);
            }else if(line.empty())eq(!q.leave());else{eq(q.leave()==line.front().second);line.erase(line.begin());}
        }
        for(auto [t,id]:line){(void)t;eq(q.leave()==id);}eq(!q.leave());
    }
}
static void stage(){
    for(int it=0;it<3500;++it){int n=rnd(16);std::vector<U>d(n);for(auto& w:d)w=rnd(14);
        int deadline=rnd(40);std::optional<int> best;if(n==0)best=0;
        for(int k=1;k<=n&&!best;++k){V t(k);
            for(int x:d){auto j=std::min_element(t.begin(),t.end());*j+=x;}
            if(*std::max_element(t.begin(),t.end())<=deadline)best=k;
        }eq(minimum_dance_stage(d,deadline)==best);
    }
}
static void rest(){
    for(int it=0;it<800;++it){int n=rnd(6),lead=rnd(4),pos=0;
        std::vector<std::pair<U,U>>s;for(int i=0;i<n;++i){pos+=1+rnd(3);s.emplace_back(pos,rnd(6));}
        auto rec=[&](auto&& self,int i,int used)->int{
            if(i==n)return 0;
            int best=0;
            for(int j=0;j<=static_cast<int>(s[i].first)*lead-used;++j)
                best=std::max(best,j*static_cast<int>(s[i].second)+self(self,i+1,used+j));
            return best;
        };
        auto a=rest_stop_lead_rewards(s,lead);eq(a.reward==static_cast<W>(rec(rec,0,0)));
        W total=0,reward=0;int last=-1;for(auto [i,d]:a.rests){eq(i>last);last=i;total+=d;
            eq(total<=s[i].first*lead);reward+=d*s[i].second;}eq(reward==a.reward);
    }
}
static void gps(){
    for(int it=0;it<1700;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n);std::vector<NavigatorRoad> e;
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(!rnd(5))e.push_back({i,j,U(1+rnd(6)),U(1+rnd(6))});
        auto floyd=[&](auto weight){std::vector<V>d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;
            for(auto a:e)d[a.u][a.v]=std::min(d[a.u][a.v],weight(a));
            for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
            return d;
        };
        auto a=floyd([](auto x){return int(x.a);}),b=floyd([](auto x){return int(x.b);});
        auto c=floyd([&](auto x){return int(a[x.u][t]!=a[x.v][t]+int(x.a))+int(b[x.u][t]!=b[x.v][t]+int(x.b));});
        eq(two_navigator_complaints(n,e,s,t)==(c[s][t]==INF?-1:c[s][t]));
    }
}
static void piggy(){
    for(int it=0;it<1000;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n),g=rnd(n),a=rnd(6),b=rnd(6),c=rnd(6);E e;
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(3))e.emplace_back(i,j);
        // Explicit product of independent traveler locations, plus a separate merged layer.
        int N=n*n+n;V d(N,INF);d[s*n+t]=0;
        for(int k=0;k<N;++k){for(int u=0;u<n;++u){d[n*n+u]=std::min(d[n*n+u],d[u*n+u]);
            for(auto [v,w]:e){
                d[u*n+w]=std::min(d[u*n+w],d[u*n+v]+b);d[u*n+v]=std::min(d[u*n+v],d[u*n+w]+b);
                d[w*n+u]=std::min(d[w*n+u],d[v*n+u]+a);d[v*n+u]=std::min(d[v*n+u],d[w*n+u]+a);
            }}
            for(auto [v,w]:e){d[n*n+w]=std::min(d[n*n+w],d[n*n+v]+c);d[n*n+v]=std::min(d[n*n+v],d[n*n+w]+c);}
        }
        auto p=two_traveler_piggyback(n,e,s,t,g,a,b,c);
        eq((p?static_cast<int>(p->first):INF)==d[n*n+g]);
        if(p){auto M=distances(n,e);eq(M[s][p->second]*a+M[t][p->second]*b+M[p->second][g]*c==d[n*n+g]);}
    }
}
static void booster(){
    for(int it=0;it<350;++it){int n=rnd(4),m=rnd(4);E r(n),b(m);
        for(auto* list:{&r,&b})for(auto& [x,y]:*list){x=rnd(9)-4;y=rnd(9)-4;}
        double best=1e18;
        for(int mask=0;mask<1<<m;++mask){V route(n);std::iota(route.begin(),route.end(),0);
            for(int j=0;j<m;++j)if(mask>>j&1)route.push_back(n+j);
            do{P loc{0,0};double elapsed=0.,speed=1.;
                for(int j:route){auto next=j<n?r[j]:b[j-n];elapsed+=std::hypot(next.first-loc.first,next.second-loc.second)/speed;
                    if(j>=n)speed*=2.;
                    loc=next;
                }
                best=std::min(best,elapsed+std::hypot(loc.first,loc.second)/speed);
            }while(std::next_permutation(route.begin(),route.end()));
        }eq(std::abs(booster_checkpoint_tour(r,b)-best)<1e-9);
    }
}
static void sign_and_block(){
    for(int it=0;it<650;++it){int n=1+rnd(9);E e;V p(n,-1),deg(n);for(int i=1;i<n;++i){
            p[i]=rnd(i);e.emplace_back(i,p[i]);++deg[i];++deg[p[i]];}
        auto d=distances(n,e);HeavyLightDecomposition h(n,e);
        V stops(rnd(9));for(int& v:stops)v=rnd(n);V cnt(n);
        for(std::size_t q=1;q<stops.size();++q)for(int v=1;v<n;++v)
            if(d[stops[q-1]][v]+1+d[p[v]][stops[q]]==d[stops[q-1]][stops[q]] ||
                d[stops[q-1]][p[v]]+1+d[v][stops[q]]==d[stops[q-1]][stops[q]])++cnt[v];
        int aim=rnd(31)-15;U mod=1+rnd(300),ways=0;
        for(int mask=0;mask<1<<(n-1);++mask){int x=0;for(int v=1;v<n;++v)x+=(mask>>(v-1)&1)?cnt[v]:-cnt[v];ways+=x==aim;}
        eq(signed_tree_itinerary(h,stops,aim,mod,100)==ways%mod);
        V leaves;for(int i=0;i<n;++i)if(deg[i]<=1)leaves.push_back(i);
        auto covers=[&](const V& guard){
            for(int leaf:leaves){bool ok=false;
                for(int u=leaf;u>=0;u=p[u])for(int v:guard)if(d[v][u]<=d[0][u])ok=true;
                if(!ok)return false;
            }return true;};
        int best=n;for(unsigned m=0;m<1u<<leaves.size();++m){V guard;
            for(std::size_t i=0;i<leaves.size();++i)if(m>>i&1)guard.push_back(leaves[i]);
            if(covers(guard))best=std::min(best,static_cast<int>(guard.size()));
        }
        auto x=escape_tree_blockers(p);eq(covers(x)&&int(x.size())==best);
    }
}
static void senior(){
    for(int it=0;it<1500;++it){int n=rnd(20);std::vector<std::pair<U,U>> jobs(n);
        for(auto& [a,d]:jobs){a=rnd(25);d=rnd(8);}
        V done(n);std::vector<W> start(n);U t=0,wait=0;
        for(int k=0;k<n;){int v=0;while(v<n&&(done[v]||jobs[v].first>t))++v;
            if(v==n){++t;continue;}start[v]=t;wait=std::max(wait,t-jobs[v].first);
            t+=jobs[v].second;done[v]=1;++k;}
        auto p=nonpreemptive_seniority(jobs);eq(p.start==start&&p.max_wait==wait);
    }
}
int main(){relay();grouped();stage();rest();gps();piggy();booster();sign_and_block();senior();
    std::cout<<checks<<" transport assertions passed\n";}
