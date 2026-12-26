#include "daily/algorithm/AssignedRoadPricesThreeStop.hpp"
#include "daily/algorithm/RepairOnlyOneShortestRoute.hpp"
#include "daily/algorithm/MinimumWeightShortestPathTree.hpp"
#include "daily/algorithm/TogglePortalLineCrossing.hpp"
#include "daily/algorithm/DegreeCappedLongestRoadTree.hpp"
#include "daily/algorithm/AllMarkedTreeRadiusCenters.hpp"
#include "daily/algorithm/AncestralDistanceLimitPruning.hpp"
#include "daily/algorithm/ThreeGroupAdjacentCityLabels.hpp"
#include "daily/algorithm/HeaviestChildTreePromotions.hpp"
#include "daily/algorithm/UnicyclicEscapeToLoop.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rng(27120);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    auto floyd=[](vector<V>&d){int n=int(d.size());for(int z=0;z<n;++z)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][z]+d[z][j]);};
    for(int rep=0;rep<320;++rep){int n=2+rr(5),m=rr(7);vector<P>e;vector<uint32_t>prices;for(int i=0;i<m;++i){int x=rr(n),y=(x+1+rr(n-1))%n;e.emplace_back(x,y);prices.push_back(rr(5));}
        int a=rr(n),b=rr(n),c=rr(n);auto three=assigned_road_prices_three_stop(n,e,prices,a,b,c);sort(prices.begin(),prices.end());int want=inf;
        do{vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;for(int j=0;j<m;++j){auto[x,y]=e[j];d[x][y]=d[y][x]=min(d[x][y],int(prices[j]));}
            floyd(d);if(d[a][b]<inf&&d[b][c]<inf)want=min(want,d[a][b]+d[b][c]);}while(next_permutation(prices.begin(),prices.end()));
        ok((want==inf&&!three)||(three&&*three==U(want)));
        vector<RepairableRouteEdge>roads;vector<RouteTreeRoad>weighted;for(auto[x,y]:e){roads.push_back({x,y,bool(rr(2))});weighted.push_back({x,y,1+unsigned(rr(7))});}
        int shortest=inf,flips=inf,all=1<<m;for(int mask=0;mask<all;++mask){V vis(n),q{a},deg(n);vector<V>g(n);int changed=0;
            for(int i=0;i<m;++i){bool on=mask>>i&1;changed+=on!=roads[i].open;if(on){auto[x,y]=e[i];++deg[x];++deg[y];g[x].push_back(y);g[y].push_back(x);}}
            vis[a]=1;for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(!vis[w]){q.push_back(w);vis[w]=1;}
            if(!vis[c])continue;
            bool path=true;for(int i=0;i<n;++i)if(deg[i]&&(!vis[i]||deg[i]!=(i==a||i==c?1:2)))path=false;
            int len=popcount(unsigned(mask));if((a==c&&len!=0)||!path)continue;
            if(len<shortest){shortest=len;flips=changed;}else if(len==shortest)flips=min(flips,changed);}
        auto repair=repair_only_one_shortest_route(n,roads,a,c);ok((!repair&&shortest==inf)||(repair&&int(repair->route.size())==shortest&&int(repair->edits.size())==flips));
        if(repair){V use(m);int here=a;for(int i:repair->route){ok(i>=0&&i<m&&!use[i]&&(roads[i].a==here||roads[i].b==here));use[i]=1;here=roads[i].a==here?roads[i].b:roads[i].a;}
            ok(here==c);for(auto[i,on]:repair->edits){ok(roads[i].open!=on);roads[i].open=on;}for(int i=0;i<m;++i)ok(roads[i].open==bool(use[i]));}
        auto wd=[&](int mask){vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;for(int j=0;j<m;++j)if(mask>>j&1){auto[x,y,w]=weighted[j];d[x][y]=d[y][x]=min(d[x][y],int(w));}floyd(d);return d[a];};
        V orig=wd(all-1);int cheap=inf;if(find(orig.begin(),orig.end(),inf)==orig.end())for(int mask=0;mask<all;++mask)if(popcount(unsigned(mask))==n-1&&wd(mask)==orig){
            int sum=0;for(int i=0;i<m;++i)if(mask>>i&1)sum+=weighted[i].length;cheap=min(cheap,sum);}
        auto tree=minimum_weight_shortest_path_tree(n,weighted,a);ok((cheap==inf&&!tree)||(tree&&tree->weight==U(cheap)));if(tree){int mask=0;for(int i=0;i<n;++i)if(i!=a){
                int id=tree->parent_edge[i];ok(id>=0&&id<m&&!(mask>>id&1)&&(e[id].first==i||e[id].second==i));mask|=1<<id;}
            ok(wd(mask)==orig);}
        int portals=rr(7),x=0;vector<LineTogglePortal>ps;map<int,int> at;V active;
        for(int j=0;j<portals;++j){x+=1+rr(3);bool state=rr(2);at[x]=j;active.push_back(state);ps.push_back({unsigned(x),unsigned(rr(x)),state});}
        int pos=0,time=0;while(pos<=x){auto it=at.find(pos);if(it!=at.end()){int j=it->second;active[j]^=1;
                if(!active[j]){pos=int(ps[j].back);continue;}}++pos;++time;ok(time<20000);}
        for(unsigned mod:{1u,7u,1009u,UINT32_MAX})ok(toggle_portal_line_crossing(ps,mod)==unsigned(time)%mod);
        V cap(n);for(int&i:cap)i=rr(n+1);int optimum=-1;V deg(n,1),pr;
        auto enumerate=[&](auto&&self,int left)->void{if(left){for(int j=0;j<n;++j){pr.push_back(j);++deg[j];self(self,left-1);--deg[j];pr.pop_back();}return;}
            for(int i=0;i<n;++i)if(deg[i]>cap[i])return;
            V tmp=deg;vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
            for(int j:pr){int v=int(find(tmp.begin(),tmp.end(),1)-tmp.begin());d[v][j]=d[j][v]=1;--tmp[v];--tmp[j];}
            V leaf;for(int i=0;i<n;++i)if(tmp[i]==1)leaf.push_back(i);d[leaf[0]][leaf[1]]=d[leaf[1]][leaf[0]]=1;
            floyd(d);for(auto&row:d)optimum=max(optimum,*max_element(row.begin(),row.end()));};
        enumerate(enumerate,n-2);auto maxTree=degree_capped_longest_road_tree(cap);ok((!maxTree&&optimum<0)||(maxTree&&maxTree->diameter==optimum));
        if(maxTree){V cnt(n);vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
            for(auto[u,v]:maxTree->edges){++cnt[u];++cnt[v];d[u][v]=d[v][u]=1;}floyd(d);int mx=0;for(int i=0;i<n;++i){ok(cnt[i]<=cap[i]);mx=max(mx,*max_element(d[i].begin(),d[i].end()));}ok(mx==optimum);}
        V p(n,-1),ew(n),mark;vector<uint32_t>lim(n);vector<V>d(n,V(n,inf));for(int i=0;i<n;++i){d[i][i]=0;if(rr(2))mark.push_back(i);lim[i]=rr(7);if(i){
                p[i]=rr(i);ew[i]=rr(12)-5;d[i][p[i]]=d[p[i]][i]=1;}}
        floyd(d);int radius=rr(n);V centers;for(int i=0;i<n;++i)if(all_of(mark.begin(),mark.end(),[&](int v){return d[i][v]<=radius;}))centers.push_back(i);
        ok(all_marked_tree_radius_centers(p,mark,radius)==centers);
        int keep=0;for(int mask=1;mask<1<<n;mask+=2){bool possible=true;for(int u=1;u<n;++u)if(mask>>u&1){if(!(mask>>p[u]&1))possible=false;int length=0;
                for(int v=u;p[v]>=0;v=p[v]){length+=ew[v];if(length>int(lim[u]))possible=false;}}
            if(possible)keep=max(keep,popcount(unsigned(mask)));}
        auto plan=ancestral_distance_limit_pruning(p,ew,lim);ok(int(plan.size())==n-keep);V live(n,1);
        for(int u:plan){for(int i=0;i<n;++i)ok(!live[i]||p[i]!=u);ok(live[u]);live[u]=0;}
        int n1=rr(n+1),n2=rr(n-n1+1);array<int,3>counts{n1,n2,n-n1-n2};int total=1;for(int i=0;i<n;++i)total*=3;
        auto valid=[&](const V&l){array<int,3>freq{};for(int v:l)++freq[v-1];return freq==counts&&all_of(e.begin(),e.end(),[&](P edge){return abs(l[edge.first]-l[edge.second])==1;});};
        bool exists=false;for(int code=0;code<total&&!exists;++code){int val=code;V l(n);for(int&v:l){v=1+val%3;val/=3;}exists=valid(l);}
        auto colors=three_group_adjacent_city_labels(n,e,counts);ok(bool(colors)==exists);if(colors)ok(valid(*colors));
        V w(n);for(int&i:w)i=rr(21)-10;HeaviestChildTreePromotions ds(p,w);V pa=p;
        for(int j=0;j<12;++j){V sizes(n),mass(n);for(int i=0;i<n;++i)for(int z=i;z>=0;z=pa[z]){++sizes[z];mass[z]+=w[i];}
            for(int i=0;i<n;++i)ok(ds.subtree_weight(i)==mass[i]&&ds.subtree_size(i)==sizes[i]&&ds.parent_of(i)==pa[i]);
            int u=rr(n),heavy=-1;for(int i=0;i<n;++i)if(pa[i]==u&&(heavy<0||sizes[i]>sizes[heavy]))heavy=i;
            ok(ds.promote(u)==heavy);if(heavy>=0){pa[heavy]=pa[u];pa[u]=heavy;}ok(pa[ds.root()]<0);}
    }
    for(int rep=0;rep<140;++rep){int n=3+rr(5),ring=3+rr(n-2);vector<P>e;vector<V>g(n);for(int j=0;j<n;++j){int a=j<ring?(j+1)%ring:rr(j);e.emplace_back(j,a);g[j].push_back(a);g[a].push_back(j);}for(int i=0;i<n;++i)g[i].push_back(i);
        vector<V>escape(n,V(n,1));for(int i=0;i<n;++i)escape[i][i]=0;bool changed=true;while(changed){auto next=escape;changed=false;
            for(int a=0;a<n;++a)for(int b=0;b<n;++b)if(escape[a][b]){bool safe=true;for(int u:g[a]){
                        bool response=false;for(int v:g[b])if(v!=u&&!(u==b&&v==a)&&escape[u][v])response=true;
                        if(!response)safe=false;}if(!safe){next[a][b]=0;changed=true;}}
            escape=std::move(next);}
        for(int a=0;a<n;++a)for(int b=0;b<n;++b)ok(unicyclic_escape_to_loop(n,e,a,b)==bool(escape[a][b]));}
    cout<<checks<<" independent comparisons passed\n";
}
