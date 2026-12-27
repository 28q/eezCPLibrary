#include "daily/algorithm/DistinctPackCollector.hpp"
#include "daily/algorithm/ExposedCylinderSyrup.hpp"
#include "daily/algorithm/DailyCareerPercentages.hpp"
#include "daily/algorithm/UpgradeCookieFarms.hpp"
#include "daily/algorithm/ReservedSeatPromotions.hpp"
#include "daily/algorithm/EqualServingPieceCuts.hpp"
#include "daily/algorithm/ImageGroupMedianPrize.hpp"
#include "daily/algorithm/AsymmetricTeachingPairs.hpp"
#include "daily/algorithm/MentorRatingCeilings.hpp"
#include "daily/algorithm/FractionalTwoActivityFrontier.hpp"
#include "daily/algorithm/TimeDecayingEnergyStones.hpp"
#include "daily/algorithm/IsoscelesTrapezoidStickCounts.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
int main(int argc,char** argv){if(argc!=2)return 1;string id=argv[1];cout<<setprecision(18);
 if(id=="collecting_cards"){unsigned c,d;cin>>c>>d;cout<<*distinct_pack_collector(c,d);return 0;}
 if(id=="cookie_clicker_alpha"){long double c,f,x;cin>>c>>f>>x;cout<<upgrade_cookie_farms(c,f,x).time;return 0;}
 if(id=="ample_syrup"){unsigned n,k;cin>>n>>k;vector<pair<uint32_t,uint32_t>>a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<acos(-1.L)*exposed_cylinder_syrup(a,k)->area_over_pi;return 0;}
 if(id=="image_labeler"){unsigned n,m;cin>>n>>m;vector<int32_t>a(n);for(auto&x:a)cin>>x;cout<<*image_group_median_prize(a,m)/2.L;return 0;}
 int t;cin>>t;for(int j=1;j<=t;++j){cout<<"Case #"<<j<<": ";
    if(id=="freecell_statistics"){uint64_t n;unsigned d,a;cin>>n>>d>>a;cout<<(daily_career_percentages(n,d,a)?"Possible":"Broken");}
    else if(id=="roller_coaster_scheduling"){unsigned s,c,n;cin>>s>>c>>n;vector<pair<size_t,uint32_t>> a(n);for(auto&[p,b]:a){cin>>p>>b;--p;}auto z=reserved_seat_promotions(s,a);cout<<z.rides<<' '<<z.promotions;}
    else if(id=="oversized_pancake_choppers"){unsigned n,d;cin>>n>>d;vector<uint64_t>a(n);for(auto&x:a)cin>>x;cout<<equal_serving_piece_cuts(a,d)->cuts;}
    else if(id=="trapezoid_counting"){unsigned n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<isosceles_trapezoid_stick_count(a);}
    else if(id=="energy_stones"){unsigned n;cin>>n;vector<DecayingStone>a(n);for(auto&x:a)cin>>x.duration>>x.reward>>x.loss;cout<<time_decaying_energy_stones(a);}
    else if(id=="code-eat_switcher"){unsigned n,s;cin>>n>>s;vector<pair<uint32_t,uint32_t>>a(s);for(auto&[c,e]:a)cin>>c>>e;FractionalTwoActivityFrontier f(a);while(n--){uint64_t c,e;cin>>c>>e;cout<<(f.feasible(c,e)?'Y':'N');}}
    else if(id=="teach_me"){unsigned n,s;cin>>n>>s;vector<vector<uint32_t>> a(n);for(auto&v:a){unsigned c;cin>>c;v.resize(c);for(auto&x:v)cin>>x;}cout<<asymmetric_teaching_pairs(a);}
    else if(id=="students_and_mentors"){unsigned n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;for(auto x:mentor_rating_ceilings(a))cout<<(x?int64_t(a[*x]):-1)<<' ';}
    else return 1;
    cout<<'\n';}}
