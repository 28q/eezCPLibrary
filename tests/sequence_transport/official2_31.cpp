#include "daily/algorithm/ConcaveFareReassignmentLoss.hpp"
#include "daily/algorithm/CyclicGroupCapacityRides.hpp"
#include "daily/algorithm/LateSectionAccelerations.hpp"
#include "daily/algorithm/NoPassingCruiseSpeed.hpp"
#include "daily/algorithm/BracketPathAttendancePurchases.hpp"
#include "daily/algorithm/IrredundantPositiveRoadMetric.hpp"
#include "daily/algorithm/LeafDeparturesUntilTarget.hpp"
#include "daily/algorithm/OneWayTransferExitOnLine.hpp"
#include "daily/algorithm/PriorityPrefixServiceLineup.hpp"
#include "daily/algorithm/CircularCapacityUnitHandoffs.hpp"
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();
    if(id=="abc074_d"){using P=IrredundantPositiveRoadMetric;vector<vector<P::U>>d(n,vector<P::U>(n));for(auto&r:d)for(auto&x:r)cin>>x;auto a=P::realize(d);if(a)cout<<a->total;else cout<<-1;}
    else if(id=="abc333_d"){vector<vector<int>>g(n);for(int i=1;i<n;++i){int a=I()-1,b=I()-1;g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t j=0;j<q.size();++j)for(int x:g[q[j]])if(x!=p[q[j]]){p[x]=q[j];q.push_back(x);}cout<<LeafDeparturesUntilTarget::counts(p)[0];}
    else if(id=="tele"){vector<OneWayTransferExitOnLine::Trip>v(n);for(auto&[a,b]:v)cin>>a>>b;cout<<OneWayTransferExitOnLine::minimum(v).total;}
    else if(id=="order"){int m=I();vector<vector<int>>v(m);for(auto&a:v){a.resize(I());for(auto&i:a)i=I()-1;}for(int x:PriorityPrefixServiceLineup::solve(n,v).order)cout<<x+1<<' ';}
    else if(id=="milk"){uint64_t k;string dir;cin>>k>>dir;vector<uint32_t>v(n);for(auto&i:v)cin>>i;cout<<CircularCapacityUnitHandoffs::remaining(v,dir,k);}
    else for(int t=1;t<=n;++t){cout<<"Case #"<<t<<": ";
        if(id=="tickets"){int l=I(),m=I();vector<ConcaveFareReassignmentLoss::Group>v(m);for(auto&[a,b,c]:v){a=I()-1;b=I()-1;cin>>c;}cout<<ConcaveFareReassignmentLoss::loss(l,v);}
        else if(id=="park"){uint64_t k,cap;cin>>k>>cap;vector<uint32_t>v(I());for(auto&i:v)cin>>i;cout<<CyclicGroupCapacityRides::run(v,cap,k).boardings;}
        else if(id=="boost"){int l=I();uint64_t time;cin>>time;int len=I(),c=I();vector<uint32_t>p(c),a(len);for(auto&i:p)cin>>i;for(int i=0;i<len;++i)a[i]=p[i%c];auto out=LateSectionAccelerations::twice_time(a,time,l);if(out%2)cout<<out/2<<".5";else cout<<out/2;}
        else if(id=="cruise"){auto d=uint32_t(I());int c=I();vector<NoPassingCruiseSpeed::Leader>a(c);for(auto&[x,v]:a)cin>>x>>v;auto out=NoPassingCruiseSpeed::maximum(d,a).value();cout<<fixed<<setprecision(6)<<double(out.first)/double(out.second);}
        else if(id=="cup"){int h=I(),len=1<<h;vector<int>m(len);for(auto&x:m)x=I();vector<uint32_t>prices(len-1);for(int l=len/2;l>0;l/=2)for(int i=0;i<l;++i)cin>>prices[l+i-1];cout<<BracketPathAttendancePurchases::minimum(m,prices);}else return 2;
        cout<<'\n';}
}