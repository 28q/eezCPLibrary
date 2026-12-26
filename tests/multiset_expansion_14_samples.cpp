#include "daily/algorithm/SynchronousCookieExchange.hpp"
#include "daily/algorithm/WholeDecimalProductPairs.hpp"
#include "daily/algorithm/ProportionalUrnRace.hpp"
#include "daily/algorithm/LimitedCardValueReplacements.hpp"
#include "daily/algorithm/SubsetExtremaProductTotal.hpp"
#include "daily/algorithm/TwoFacedDistinctDisplays.hpp"
#include "daily/algorithm/ContestPenaltyScoreboard.hpp"
#include "daily/algorithm/PancakeParallelEating.hpp"
#include "daily/algorithm/TruthfulAndClaimedWeightDuels.hpp"
#include "daily/algorithm/RentalMarketListings.hpp"
#include "daily/algorithm/YahtzeeCategoryScorecard.hpp"
#include "daily/algorithm/ResidueThreeStoneDuel.hpp"
#include <cassert>
#include <cstdio>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;using namespace eez::daily;
int main(int argc,char** argv){
 if(argc!=2)return 1;
 string id=argv[1];cout<<setprecision(18);
 if(id=="agc014_a"){array<uint64_t,3>a;for(auto&x:a)cin>>x;auto v=synchronous_cookie_exchange(a);cout<<(v?int(*v):-1);}
 else if(id=="agc047_a"){int n;cin>>n;vector<string>a(n);for(auto&x:a)cin>>x;cout<<whole_decimal_product_pairs(a);}
 else if(id=="abc184_d"){array<unsigned,3>a;for(auto&x:a)cin>>x;cout<<*proportional_urn_race(a,100);}
 else if(id=="abc127_d"){int n,m;cin>>n>>m;vector<uint32_t>a(n);for(auto&x:a)cin>>x;vector<pair<uint32_t,uint32_t>> b(m);for(auto&[x,y]:b)cin>>x>>y;cout<<limited_card_value_replacements(a,b).sum;}
 else if(id=="arc116_b"){int n;cin>>n;vector<int64_t>a(n);for(auto&x:a)cin>>x;cout<<subset_extrema_product_total(a);}
 else if(id=="arc111_b"){int n;cin>>n;vector<pair<int64_t,int64_t>> a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<two_faced_distinct_displays(a);}
 else if(id=="lc2029"){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<residue_three_stone_duel(a);}
 else if(id=="infinite_house_of_pancakes"){int t;cin>>t;for(int j=1;j<=t;++j){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<"Case #"<<j<<": "<<pancake_parallel_eating(a).minutes<<'\n';}}
 else if(id=="deceitful_war"){int t;cin>>t;for(int j=1;j<=t;++j){int n;cin>>n;vector<int64_t>a(n),b(n);for(auto p:{&a,&b})for(auto& x:*p){string s;cin>>s;auto i=s.find('.');assert(i!=string::npos);s.erase(i,1);while(s.size()<10)s+='0';x=stoll(s);}auto z=weight_duel_scores(a,b);cout<<"Case #"<<j<<": "<<z.claimed<<" "<<z.truthful<<'\n';}}
 else if(id=="uva10258"){int t;cin>>t;string line;getline(cin,line);getline(cin,line);while(t--){vector<ContestSubmission>a;
    while(getline(cin,line)&&!line.empty()){unsigned u=0,p=0,v=0;char s='?';if(sscanf(line.c_str(),"%u %u %u %c",&u,&p,&v,&s)!=4)return 1;a.push_back({u,p,v,s});}
    for(auto row:contest_penalty_scoreboard(a))cout<<row.team<<" "<<row.solved<<" "<<row.penalty<<'\n';}}
 else if(id=="lc1912"){int n,q;cin>>n;vector<array<uint32_t,3>> a(n);for(auto& row:a)for(auto&x:row)cin>>x;RentalMarketListings v(a);cin>>q;while(q--){char op;cin>>op;if(op=='S'){uint32_t m;cin>>m;for(auto s:v.available(m))cout<<s<<' ';cout<<'\n';}
    else if(op=='P'){for(auto [s,m]:v.rented())cout<<s<<' '<<m<<' ';cout<<'\n';}else{uint32_t s,m;cin>>s>>m;assert(op=='R'?v.rent(s,m):v.drop(s,m));}}}
 else if(id=="uva10149"){array<array<unsigned,5>,13>a;while(cin>>a[0][0]){for(int k=1;k<65;++k)cin>>a[k/5][k%5];
    auto z=yahtzee_scorecard(a);set<unsigned> ids;unsigned tot=0;for(unsigned k=0;k<13;++k){auto i=z.round[k];assert(i<13&&ids.insert(i).second);auto r=a[i];sort(r.begin(),r.end());unsigned val=0,sum=accumulate(r.begin(),r.end(),0u);auto same=[&](unsigned l){for(unsigned j=0;j+l<=5;++j)if(r[j]==r[j+l-1])return true;return false;};
        if(k<6)val=unsigned(count(r.begin(),r.end(),k+1))*(k+1);else if(k==6)val=sum;else if(k==7||k==8)val=same(k-4)?sum:0;else if(k==9)val=same(5)?50:0;else if(k==12)val=((r[0]==r[1]&&r[2]==r[4])||(r[0]==r[2]&&r[3]==r[4]))?40:0;
        else{auto u=unique(r.begin(),r.end());unsigned len=1,best=1;for(auto it=r.begin()+1;it!=u;++it){len=(*it==*(it-1)+1)?len+1:1;best=max(best,len);}val=best>=k-6?(k==10?25:35):0;}
        assert(val==z.score[k]);tot+=val;if(k==5){assert(z.bonus==(tot>=63?35u:0u));tot+=z.bonus;}}
    assert(tot==z.total);cout<<tot<<'\n';}}
 else return 1;
}
