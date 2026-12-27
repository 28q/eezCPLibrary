#include "daily/algorithm/SynchronousLeafClosureRounds.hpp"
#include "daily/algorithm/NondecreasingRootRouteGrants.hpp"
#include "daily/algorithm/BalancedSiblingPrizeRoutes.hpp"
#include "daily/algorithm/LeashedPairRequiredTreeTour.hpp"
#include "daily/algorithm/RootCreditByDescendantLevies.hpp"
#include "daily/algorithm/SingleRoadBreakPairLoss.hpp"
#include "daily/algorithm/ToggleCompleteStationPath.hpp"
#include "daily/algorithm/MountedStationRendezvous.hpp"
#include "daily/algorithm/LexicographicallyStrongConnectedRetention.hpp"
#include "daily/algorithm/LimitedSpecialStationTypeCount.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using P=pair<int,int>;using U=uint64_t;
int main(){int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(186976);auto R=[&](int n){return int(gen()%n);};
    for(int tt=0;tt<280;++tt){int n=1+R(9);V p(n,-1);M g(n),d(n,V(n,999));for(int i=0;i<n;++i){d[i][i]=0;if(i){int a=p[i]=R(i);g[i].push_back(a);g[a].push_back(i);d[a][i]=d[i][a]=1;}}
        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][h]+d[h][b]);
        SynchronousLeafClosureRounds round(p);V on(n,1);for(int day=1;day<=n+1;++day){ck(round.remaining(day-1)==accumulate(on.begin(),on.end(),0));V next=on;for(int i=0;i<n;++i)if(on[i]){
                int deg=0;for(int u:g[i])deg+=on[u];if(deg<=1){next[i]=0;ck(round.round[i]==day);}}
            on=next;}
        int close=R(n);auto z=lexicographically_strong_connected_retention(p,close);int mask=(1<<n)-1;for(int v:z)mask^=1<<v;
        auto connected=[&](int bits){if(!bits)return false;int s=countr_zero(unsigned(bits));V q{s};int visited=1<<s;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if((bits>>u&1) && !(visited>>u&1)){visited|=1<<u;q.push_back(u);}return visited==bits;};
        int best=0;for(int s=1;s<(1<<n);++s)if(popcount(unsigned(s))==n-close && connected(s))best=s;ck(mask==best && int(z.size())==close);
        V bits(n);for(auto& x:bits)x=R(2);ToggleCompleteStationPath index(p,bits);for(int q=0;q<21;++q){int s=0;for(int i=0;i<n;++i)s|=bits[i]<<i;bool path=false;
            for(int a=0;a<n;++a)for(int b=0;b<n;++b){int nodes=0;for(int v=0;v<n;++v)if(d[a][v]+d[v][b]==d[a][b])nodes|=1<<v;if(nodes==s)path=true;}
            ck(index.is_path()==path);int v=R(n);bits[v]^=1;index.toggle(v);}
    }
    for(int t=0;t<115;++t){int n=1+R(6);V p(n,-1);M ch(n);for(int i=1;i<n;++i){p[i]=R(i);ch[p[i]].push_back(i);}vector<uint32_t>a(n),lo(n),hi(n);for(int i=0;i<n;++i){a[i]=R(3);hi[i]=R(3);lo[i]=R(hi[i]+1);}
        vector<V> operations;for(int u=0;u<n;++u){V path;for(int v=u;v>=0;v=p[v])path.push_back(v);reverse(path.begin(),path.end());V val(n);
            auto genop=[&](auto&& self,int j,int lower)->void{if(j==int(path.size())){if(any_of(val.begin(),val.end(),[](int x){return x>0;}))operations.push_back(val);return;}
                int v=path[j];for(int x=lower;x<=int(hi[v]);++x){val[v]=x;self(self,j+1,x);}val[v]=0;};genop(genop,0,0);}
        set<V> visited;V zero(n);vector<pair<V,int>> q{{zero,0}};visited.insert(zero);int opt=-1;
        for(size_t ix=0;ix<q.size();++ix){auto [v,len]=q[ix];bool ok=true;for(int i=0;i<n;++i)if(v[i]<int(lo[i]))ok=false;if(ok){opt=len;break;}
            for(const auto& op:operations){auto w=v;bool valid=true;for(int i=0;i<n;++i){w[i]+=op[i];if(w[i]>int(hi[i]))valid=false;}if(valid && visited.insert(w).second)q.emplace_back(w,len+1);}}
        auto plan=nondecreasing_root_route_grants(p,lo,hi);ck(opt==int(plan.ends.size()));for(int i=0;i<n;++i)ck(lo[i]<=plan.balance[i] && plan.balance[i]<=hi[i]);
        M state{V(a.begin(),a.end())};set<V> seen{state[0]};int greatest=0;
        for(size_t j=0;j<state.size();++j){auto v=state[j];greatest=max(greatest,v[0]);for(int x=0;x<n;++x)if(!ch[x].empty()){auto w=v;++w[x];bool ok=true;
                for(int i=0;i<n;++i)if(i!=x){int u=i;while(u>=0 && u!=x)u=p[u];if(u==x && --w[i]<0)ok=false;}
                if(ok && seen.insert(w).second)state.push_back(w);}}
        ck(root_credit_by_descendant_levies(p,a)==U(greatest));int paths=R(4);vector<uint32_t>score(n);for(auto& v:score)v=R(6);
        auto validscore=[&](const V& end){V uses(n);for(int v:end)for(int u=v;u>=0;u=p[u])++uses[u];int sum=0;for(int u=0;u<n;++u){sum+=score[u]*uses[u];
                for(int i:ch[u])for(int j:ch[u])if(abs(uses[i]-uses[j])>1)return -1;}return sum;};
        V end(paths);int best=0;auto enumer=[&](auto&& self,int i)->void{if(i==paths){best=max(best,validscore(end));return;}for(int v=0;v<n;++v){end[i]=v;self(self,i+1);}};enumer(enumer,0);ck(balanced_sibling_prize_routes(p,score,paths)==U(best));
        int m=1+R(4),k=1+R(m),cap=R(n+1);V code(n);int ways=0;auto color=[&](auto&& self,int x,int used)->void{if(x==n){++ways;return;}for(int c=1;c<=m;++c){
                if(used+(c==k)>cap)continue;
                if(p[x]>=0 && ((code[p[x]]==k && c>=k)||(c==k && code[p[x]]>=k)))continue;
                code[x]=c;self(self,x+1,used+(c==k));}};color(color,0,0);uint32_t mod=1+R(60);ck(limited_special_station_type_count(p,m,k,cap,mod)==U(ways)%mod);
    }
    for(int t=0;t<140;++t){int n=1+R(5),d=R(n+1);V p(n,-1),a,b;M g(n),dist(n,V(n,99));int am=0,bm=0;for(int i=0;i<n;++i){dist[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);dist[i][p[i]]=dist[p[i]][i]=1;}if(R(2)){a.push_back(i);am|=1<<i;}if(R(2)){b.push_back(i);bm|=1<<i;}}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);
        using State=array<int,4>;State start{0,0,am&~1,bm&~1};set<State> visited{start};vector<pair<State,int>> q{{start,0}};int ans=-1;
        for(size_t i=0;i<q.size();++i){auto[z,len]=q[i];if(z[0]==0 && z[1]==0 && z[2]==0 && z[3]==0){ans=len;break;}
            for(int who=0;who<2;++who)for(int u:g[z[who]])if(dist[u][z[1-who]]<=d){auto next=z;next[who]=u;next[2+who]&=~(1<<u);if(visited.insert(next).second)q.emplace_back(next,len+1);}}
        auto r=leashed_pair_required_tree_tour(p,a,b,d);ck((r?int(*r):-1)==ans);
    }
    for(int t=0;t<270;++t){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));for(int j=R(8);j;--j)e.emplace_back(R(n),R(n));
        auto remain=[&](int no){M g(n);for(int i=0;i<int(e.size());++i)if(i!=no){auto[a,b]=e[i];g[a].push_back(b);g[b].push_back(a);}int sum=0;V seen(n);for(int i=0;i<n;++i)if(!seen[i]){V q{i};seen[i]=1;
                for(size_t j=0;j<q.size();++j)for(int u:g[q[j]])if(!seen[u]){seen[u]=1;q.push_back(u);}
                sum+=int(q.size())*(int(q.size())-1)/2;}
            return sum;};
        int opt=remain(-1);for(int j=0;j<int(e.size());++j)opt=min(opt,remain(j));auto [res,id]=single_road_break_pair_loss(n,e);ck(res==U(opt) && id>=-1 && id<int(e.size()) && remain(id)==opt);
    }
    for(int t=0;t<250;++t){int n=1+R(7),a=R(n),b=R(n),inf=999999;V horse(n);for(int& h:horse)h=R(2);vector<MountedRoad> roads;M d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
        for(int j=R(16);j;--j){int x=R(n),y=R(n),w=2*R(8);roads.push_back({x,y,uint32_t(w)});d[x][y]=d[y][x]=min(d[x][y],w);}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        auto travel=[&](int start,int h,int v){if(h<0)return d[start][v];if(!horse[h]||d[start][h]>=inf||d[h][v]>=inf)return inf;return d[start][h]+d[h][v]/2;};
        V time(n,inf);for(int v=0;v<n;++v)for(int x=-1;x<n;++x)for(int y=-1;y<n;++y)if(x<0 || x!=y)time[v]=min(time[v],max(travel(a,x,v),travel(b,y,v)));
        int best=*min_element(time.begin(),time.end());auto z=mounted_station_rendezvous(horse,roads,a,b);ck(bool(z)==(best<inf));if(z)ck(z->first==U(best) && time[z->second]==best);
    }
    cout<<checks<<" comparisons\n";
}