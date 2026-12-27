#include "daily/algorithm/CommonForestRoadAugmentations.hpp"
#include "daily/algorithm/JumpAndSlideDepthItinerary.hpp"
#include "daily/algorithm/DailyLeafDistanceReattachments.hpp"
#include "daily/algorithm/TwoPassTreePaintingTour.hpp"
#include "daily/algorithm/ThreeEdgeJourneyStationScore.hpp"
#include "daily/algorithm/TreePathsWithOneInspectionStop.hpp"
#include "daily/algorithm/NearestCompatibleUpstreamStations.hpp"
#include "daily/algorithm/MaximumRouteLabelMultiplicity.hpp"
#include "daily/algorithm/OneWayTravelClassObservations.hpp"
#include "daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;
mt19937 rng(36091);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}
G net(int n,const vector<E>&e){G g(n);for(auto [u,v]:e){g[u].push_back(v);g[v].push_back(u);}return g;}
vector<int> distances(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}return d;}
bool isforest(int n,const vector<E>&e){auto g=net(n,e);vector<int>vis(n);int parts=0;for(int v=0;v<n;++v)if(!vis[v]){++parts;auto d=distances(g,v);for(int j=0;j<n;++j)vis[j]|=d[j]>=0;}return int(e.size())==n-parts;}
void forests(){for(int trial=0;trial<300;++trial){int n=1+R(5);vector<E>x,y,c;for(int i=1;i<n;++i){if(R(2))x.emplace_back(i,R(i));if(R(2))y.emplace_back(i,R(i));}for(int i=0;i<n;++i)for(int j=0;j<i;++j)c.emplace_back(i,j);
    int best=0;auto dfs=[&](auto&&f,int k,int a)->void{if(k==int(c.size())){best=max(best,a);return;}f(f,k+1,a);x.push_back(c[k]);y.push_back(c[k]);if(isforest(n,x)&&isforest(n,y))f(f,k+1,a+1);x.pop_back();y.pop_back();};dfs(dfs,0,0);
    auto z=CommonForestRoadAugmentations::maximum(n,x,y);for(E e:z){x.push_back(e);y.push_back(e);ck(isforest(n,x)&&isforest(n,y));}ck(int(z.size())==best);}}
int paint(const G&g,int a,int b){int n=int(g.size()),mask=(1<<n)-1;struct S{int a,b,r,f;};auto key=[&](S x){return ((x.a*n+x.b)*(mask+1)+x.r)*(mask+1)+x.f;};S start{a,b,1<<a,(a==b)<<a};vector<S>q{start};vector<int>d(n*n*(mask+1)*(mask+1),-1);d[key(start)]=0;
    for(size_t i=0;i<q.size();++i){auto s=q[i];if(s.f==mask)return d[key(s)];for(int u:g[s.a])for(int v:g[s.b]){int red=s.r|(1<<u),blue=s.f|(red&(1<<v));S z{u,v,red,blue};if(d[key(z)]<0){d[key(z)]=d[key(s)]+1;q.push_back(z);}}}return -1;}
void trees(){for(int t=0;t<720;++t){int n=1+R(10),c=1+R(5);vector<int>p(n,-1),mark(n),type(n);vector<E>e;vector<vector<int>>ok(c,vector<int>(c));for(auto&row:ok)for(int&x:row)x=R(2);
    for(int i=0;i<n;++i){if(i){p[i]=R(i);e.emplace_back(p[i],i);}mark[i]=R(2);type[i]=R(c);}auto g=net(n,e);vector<vector<int>>d;for(int i=0;i<n;++i)d.push_back(distances(g,i));
    if(n<=5){int a=R(n),b=R(n);ck(TwoPassTreePaintingTour::minimum(p,a,b)==paint(g,a,b));}
    auto nearest=NearestCompatibleUpstreamStations::find(p,type,ok);U ways=0;for(int v=0;v<n;++v){int a=p[v];while(a>=0&&!ok[type[v]][type[a]])a=p[a];ck(a==nearest[v]);for(int j=0;j<v;++j){int sum=0;for(int u=0;u<n;++u)if(d[v][u]+d[u][j]==d[v][j])sum+=mark[u];ways+=sum==1;}}ck(TreePathsWithOneInspectionStop::count(p,mark)==ways);
    
    if(n>=3){vector<int>target(15);for(int&x:target)x=2+R(n-2);auto z=DailyLeafDistanceReattachments::build(n,target);auto ed=z.edges;ck(isforest(n,ed)&&ed.size()==size_t(n-1));for(size_t i=0;i<target.size();++i){auto [u,old,to]=z.days[i];if(u>=0){auto it=find_if(ed.begin(),ed.end(),[&](E f){return minmax(f.first,f.second)==minmax(u,old);});ck(it!=ed.end());*it={u,to};}ck(isforest(n,ed));G h=net(n,ed);bool valid=false;for(int x=0;x<n;++x)if(h[x].size()==1){auto dd=distances(h,x);for(int j=0;j<n;++j)if(h[j].size()==1&&dd[j]==target[i])valid=true;}ck(valid);}}
}}
void road(){for(int t=0;t<900;++t){int n=1+R(9);vector<int>a(n+1),b(n+1);G h(n+1);for(int v=1;v<=n;++v){a[v]=R(v+1);b[v]=R(n-v+1);}for(int v=1;v<=n;++v)for(int j=v-a[v];j<=v;++j)h[v].push_back(j+b[j]);auto dd=distances(h,n);auto z=JumpAndSlideDepthItinerary::shortest(a,b);ck((!z&&dd[0]<0)||(z&&int(z->size())==dd[0]));if(z){int v=n;for(int j:*z){ck(v-a[v]<=j&&j<=v);v=j+b[j];}ck(v==0);}
    vector<E>e;vector<vector<int>>edge(n,vector<int>(n));vector<int32_t>w(n);for(int i=0;i<n;++i){w[i]=R(39)-19;for(int j=0;j<i;++j)if(R(2)){e.emplace_back(i,j);edge[i][j]=edge[j][i]=1;if(R(4)==0)e.emplace_back(j,i);}}
    auto ans=ThreeEdgeJourneyStationScore::best(w,e);int best=-100000;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(edge[i][j])for(int k=0;k<n;++k)if(edge[j][k]&&i!=k)for(int l=0;l<n;++l)if(edge[k][l]&&l!=i&&l!=j)best=max(best,w[i]+w[j]+w[k]+w[l]);ck(bool(ans)==(best!=-100000));if(ans){auto s=ans->stops;ck(set<int>(s.begin(),s.end()).size()==4&&edge[s[0]][s[1]]&&edge[s[1]][s[2]]&&edge[s[2]][s[3]]&&ans->score==best&&w[s[0]]+w[s[1]]+w[s[2]]+w[s[3]]==best);}
}}
void labels(){for(int t=0;t<500;++t){int n=1+R(8);vector<int>w(n);vector<E>e;G g(n);for(int i=0;i<n;++i){w[i]=R(4);for(int j=0;j<n;++j)if(R(9)==0){g[i].push_back(j);e.emplace_back(i,j);}}int best=0;bool cycle=false;vector<int>cnt(4),on(n);auto walk=[&](auto&&self,int v)->void{if(on[v]){cycle=true;return;}on[v]=1;best=max(best,++cnt[w[v]]);for(int j:g[v])self(self,j);--cnt[w[v]];on[v]=0;};for(int i=0;i<n;++i)walk(walk,i);auto z=MaximumRouteLabelMultiplicity::value(w,e);ck(cycle?!z:z==best);}}
void fares(){for(int t=0;t<280;++t){int n=1+R(6);vector<int>p(n,-1),total(n);vector<vector<int>>r;vector<uint32_t>home(n);for(int i=1;i<n;++i)p[i]=R(i);int people=R(5);while(people--){int end=R(n);++home[end];vector<int>path;for(int u=end;u>=0;u=p[u]){path.push_back(u);++total[u];}reverse(path.begin(),path.end());r.push_back(path);}
    vector<int>good(n);set<vector<int>>possible;auto dfs=[&](auto&&f,size_t i)->void{if(i==r.size()){possible.insert(good);return;}f(f,i+1);for(int v:r[i]){++good[v];f(f,i+1);}for(int v:r[i])--good[v];};dfs(dfs,0);
    for(int q=0;q<35;++q){vector<int64_t>h(n);vector<int>expect(n);bool parity=true;for(int i=0;i<n;++i){h[i]=R(2*total[i]+3)-total[i]-1;parity&=(total[i]+h[i])%2==0;expect[i]=int(total[i]+h[i])/2;}if(q==0){expect=*possible.begin();parity=true;for(int i=0;i<n;++i)h[i]=2*expect[i]-total[i];}auto z=OneWayTravelClassObservations::reconcile(p,home,h);ck(bool(z)==(parity&&possible.contains(expect)));if(z)for(int i=0;i<n;++i)ck((*z)[i]==unsigned(expect[i]));}
}}
void zones(){for(int trial=0;trial<500;++trial){int n=1+R(8),k=1+R(n);vector<int>z(n);iota(z.begin(),z.begin()+k,0);for(int i=k;i<n;++i)z[i]=R(k);shuffle(z.begin(),z.end(),rng);using API=ZeroFareInterchangeZoneMatrix;vector<API::Road>e;vector<vector<int>>d(n,vector<int>(n,100));for(int i=0;i<n;++i){d[i][i]=0;for(int j=0;j<i;++j)if(R(2)){int w=R(4);d[i][j]=d[j][i]=w;e.push_back({i,j,unsigned(w)});}}for(int h=0;h<n;++h)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][h]+d[h][j]);bool valid=true;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(z[i]==z[j]&&d[i][j]!=0)valid=false;auto a=API::build(z,k,e);ck(bool(a)==valid);if(a)for(int i=0;i<n;++i)for(int j=0;j<n;++j)ck((*a)[z[i]][z[j]]==(d[i][j]==100?-1:d[i][j]));}}
int main(){zones();forests();trees();road();labels();fares();cout<<checks<<" independent oracle comparisons\n";}
