#include "daily/algorithm/LastDepartureTransitBlackout.hpp"
#include "daily/algorithm/TerminatingItineraryOffsetEdits.hpp"
#include "daily/algorithm/FarNeighborConnectivityProfile.hpp"
#include "daily/algorithm/UniformLayerBranchingDepotCenter.hpp"
#include "daily/algorithm/TreeRoadColoringWithExceptions.hpp"
#include "daily/algorithm/RootRouteCreditPrefixFares.hpp"
#include "daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp"
#include "daily/algorithm/BudgetedDagShowplaceItinerary.hpp"
#include "daily/algorithm/AcyclicCompletionOfRoadDirections.hpp"
#include "daily/algorithm/MinimumDiameterRingRoadRetirement.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;
mt19937 rng(3730);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}
vector<int>dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=1+d[q[i]];q.push_back(u);}return d;}
void time_and_edit(){for(int t=0;t<800;++t){int n=1+R(8),deadline=2+R(20),a=R(deadline),b=a+1+R(deadline-a);using API=LastDepartureTransitBlackout;vector<API::Road>e;for(int i=1;i<n;++i)for(int j=0;j<i;++j)if(R(3)==0)e.push_back({i,j,unsigned(1+R(8)),unsigned(1+R(8))});int dest=R(n);
    auto got=API::times(n,e,dest,deadline,a,b);vector<vector<int>>ok(deadline+1,vector<int>(n));for(int tm=deadline;tm>=0;--tm){ok[tm][dest]=1;if(tm<deadline)ok[tm]=ok[tm+1];for(auto [u,v,x,y]:e)for(int way=0;way<2;++way){int cost=int(way?x:y),end=tm+cost;if(end<=deadline&&(!way||end<=a||tm>=b)){if(ok[end][v])ok[tm][u]=1;if(ok[end][u])ok[tm][v]=1;}}}
    for(int v=0;v<n;++v){int latest=-1;for(int d=0;d<=deadline;++d)if(ok[d][v])latest=d;ck(got[v]==latest);}
    vector<int32_t>off(n);for(auto&x:off)x=R(2*n+1)-n;U expect=0;for(int i=0;i<n;++i)for(int y=-n;y<=n;++y){int v=0;vector<int>marked(n);while(v>=0&&v<n&&!marked[v]){marked[v]=1;v+=v==i?y:off[v];}expect+=v<0||v>=n;}ck(TerminatingItineraryOffsetEdits::count(off)==expect);
}}
void trees(){for(int t=0;t<750;++t){int n=1+R(10);vector<int>p(n,-1);G g(n);vector<uint32_t>credit(n),fare(n);for(int v=1;v<n;++v){int u=R(v);p[v]=u;g[u].push_back(v);g[v].push_back(u);credit[v]=R(7);fare[v]=R(7);}
    vector<vector<int>>d;for(int i=0;i<n;++i)d.push_back(dist(g,i));auto profile=FarNeighborConnectivityProfile::counts(p);for(int k=1;k<=n;++k){G h(n);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=k)h[i].push_back(j);int parts=0;vector<int>seen(n);for(int i=0;i<n;++i)if(!seen[i]){++parts;auto z=dist(h,i);for(int j=0;j<n;++j)seen[j]|=z[j]>=0;}ck(parts==profile[k-1]);}
    auto z=RootRouteCreditPrefixFares::counts(p,credit,fare);for(int v=0;v<n;++v){vector<int>path;unsigned w=0;for(int j=v;p[j]>=0;j=p[j]){path.push_back(j);w+=credit[j];}int c=0;for(auto it=path.rbegin();it!=path.rend()&&fare[*it]<=w;++it){w-=fare[*it];++c;}ck(c==z[v]);}
    for(int k=1;k<=3;++k){int b=2+R(3);set<int>good;for(int root=0;root<n;++root){bool ok=true;for(int v=0;v<n;++v){int child=0;for(int u:g[v])child+=d[root][u]==d[root][v]+1;ok&=child?(child>=b&&d[root][v]<k):d[root][v]==k;}if(ok)good.insert(root);}auto s=UniformLayerBranchingDepotCenter::find(p,k,b);ck(s?bool(good.count(*s)):good.empty());}
    int k=R(n+1);auto paint=TreeRoadColoringWithExceptions::minimum(p,k);auto legal=[&](const vector<int>&color){int bad=0;for(int v=0;v<n;++v){set<int>used;bool dup=false;for(int u:g[v]){auto id=p[v]==u?v:u;dup|=!used.insert(color[id]).second;}bad+=dup;}return bad<=k;};ck(legal(paint.color));for(int v=1;v<n;++v)ck(paint.color[v]>=0&&paint.color[v]<paint.palette);
    if(n<=7&&paint.palette>=2){vector<int>color(n);auto test=[&](auto&&self,int v)->bool{if(v==n)return legal(color);for(int c=0;c<paint.palette-1;++c){color[v]=c;if(self(self,v+1))return true;}return false;};ck(!test(test,1));}
}}
void paired(){for(int t=0;t<600;++t){int n=1+R(7);vector<E>e;for(int i=1;i<n;++i)for(int j=0;j<i;++j)if(R(4)==0&&e.size()<14)e.emplace_back(i,j);int m=int(e.size());vector<int>mem(1<<m,-1);auto valid=[&](auto&&self,int mask)->bool{if(!mask)return true;if(mem[mask]>=0)return mem[mask];int i=countr_zero(unsigned(mask));auto [a,b]=e[i];for(int j=i+1;j<m;++j)if(mask>>j&1){auto [u,v]=e[j];if((a==u||a==v||b==u||b==v)&&self(self,mask^(1<<i)^(1<<j))){mem[mask]=1;return true;}}mem[mask]=0;return false;};
    auto z=PartitionRoadsIntoTwoHopTrips::split(n,e);ck(bool(z)==valid(valid,(1<<m)-1));if(z){vector<int>used(m);for(auto[a,b,c,l,r]:*z){ck(a!=c&&minmax(a,b)==minmax(e[l].first,e[l].second)&&minmax(b,c)==minmax(e[r].first,e[r].second));++used[l];++used[r];}ck(all_of(used.begin(),used.end(),[](int x){return x==1;}));}
    using D=BudgetedDagShowplaceItinerary;vector<D::Arc>arc;vector<vector<E>>g(n);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(3)==0){unsigned cost=R(7);arc.push_back({i,j,cost});g[i].emplace_back(j,cost);}int s=R(n),v=R(n),budget=R(18),length=-1,tbest=-1;auto walk=[&](auto&&self,int u,int tm,int len)->void{if(tm>budget)return;if(u==v){if(length<len||(length==len&&tm<tbest)){length=len;tbest=tm;}return;}for(auto [next,w]:g[u])self(self,next,tm+w,len+1);};walk(walk,s,0,1);auto a=D::best(n,arc,s,v,budget);ck(bool(a)==(length>=1));if(a){int tm=0;for(size_t j=1;j<a->stations.size();++j){bool has=false;for(auto [to,w]:g[a->stations[j-1]])if(to==a->stations[j]){tm+=w;has=true;break;}ck(has);}ck(int(a->stations.size())==length&&a->stations.front()==s&&a->stations.back()==v&&tm==tbest&&a->time==unsigned(tm));}
}}
void orientation(){for(int t=0;t<480;++t){int n=1+R(8),m=R(9);using A=AcyclicCompletionOfRoadDirections;vector<A::Road>roads(m);for(auto&[a,b,k]:roads){a=R(n);b=R(n);k=R(2);}
    auto dag=[&](const vector<E>&e){vector<vector<int>>g(n,vector<int>(n));for(auto[u,v]:e)g[u][v]=1;for(int k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)g[a][b]|=g[a][k]&g[k][b];for(int i=0;i<n;++i)if(g[i][i])return false;return true;};
    bool possible=false;for(int mask=0;mask<(1<<m)&&!possible;++mask){vector<E>e;for(int i=0;i<m;++i){auto [a,b,k]=roads[i];if(!k&&(mask>>i&1))swap(a,b);e.emplace_back(a,b);}possible=dag(e);}auto z=A::orient(n,roads);ck(bool(z)==possible);if(z){ck(dag(*z));for(int i=0;i<m;++i){auto[a,b,k]=roads[i];ck((*z)[i]==E{a,b}||(!k&&(*z)[i]==E{b,a}));}}
}}
void retire(){for(int trial=0;trial<1100;++trial){using T=MinimumDiameterRingRoadRetirement;int n=1+R(12);vector<T::Road>e;for(int v=1;v<n;++v)e.push_back({v,R(v),unsigned(R(20))});e.push_back({R(n),R(n),unsigned(R(20))});shuffle(e.begin(),e.end(),rng);vector<int>val(n,-1);int best=10000;
    for(int ban=0;ban<n;++ban){vector<vector<int>>d(n,vector<int>(n,10000));for(int i=0;i<n;++i)d[i][i]=0;for(int i=0;i<n;++i)if(i!=ban){auto [a,b,w]=e[i];d[a][b]=d[b][a]=min(d[a][b],int(w));}for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int mx=0;for(auto&r:d)mx=max(mx,*max_element(r.begin(),r.end()));if(mx<10000){val[ban]=mx;best=min(best,mx);}}
    auto z=T::best(n,e);ck(z.road>=0&&z.road<n&&val[z.road]==best&&z.diameter==unsigned(best));
}}
int main(){time_and_edit();trees();paired();orientation();retire();cout<<checks<<" independent oracle comparisons\n";}
