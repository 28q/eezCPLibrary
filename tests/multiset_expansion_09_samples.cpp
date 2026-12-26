#include "daily/algorithm/LiveLimitOrderBook.hpp"
#include "daily/algorithm/RecentFrequencyPops.hpp"
#include "daily/algorithm/ExactHalfSumCuts.hpp"
#include "daily/algorithm/ThreeNutrientFloor.hpp"
#include "daily/algorithm/MatchingFacePairGame.hpp"
#include "daily/algorithm/ThresholdTopBenefits.hpp"
#include "daily/algorithm/OrderedBagProductTriples.hpp"
#include "daily/algorithm/AnchorDistanceAllocation.hpp"
#include "daily/algorithm/FullPartialGardenScore.hpp"
#include "daily/algorithm/DiminishingItemKnapsack.hpp"
#include "daily/algorithm/PivotalVotingCoalitions.hpp"
#include "daily/algorithm/FloorInstallmentRepayment.hpp"
#include <iostream>
#include <numeric>
#include <string_view>
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;
int main(int argc,char**argv){using namespace eez::daily;if(argc!=2)return 1;std::string_view task=argv[1];
    if(task=="usaco_loan"){L n,k,m;std::cin>>n>>k>>m;std::cout<<floor_installment_repayment(n,k,m).divisor<<'\n';return 0;}
    U n,q;std::cin>>n;
    if(task=="abc390_e"){std::cin>>q;std::vector<NutrientFood> f(n);for(auto&i:f){U type;std::cin>>type>>i.amount>>i.cost;i.kind=std::uint8_t(type-1);}std::cout<<three_nutrient_floor(f,q);}
    else if(task=="abc354_e"){std::vector<std::pair<I,I>> a(n);for(auto&[x,y]:a)std::cin>>x>>y;std::cout<<(matching_face_pair_game(a).first_wins?"Takahashi":"Aoki");}
    else if(task=="abc249_d"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<ordered_bag_product_triples(a);}
    else if(task=="abc318_f"){std::vector<W>p(n),d(n);for(auto&x:p)std::cin>>x;for(auto&x:d)std::cin>>x;std::cout<<anchor_distance_allocation(p,d).count;}
    else if(task=="abc373_f"){std::cin>>q;std::vector<std::pair<U,U>> v(n);for(auto&[w,score]:v)std::cin>>w>>score;std::cout<<diminishing_item_knapsack(v,q);}
    else if(task=="lc1801"){LiveLimitOrderBook b;using S=LiveLimitOrderBook::Side;while(n--){U price,amount,side;std::cin>>price>>amount>>side;b.submit(side?S::sell:S::buy,price,amount);}std::cout<<b.outstanding()%1000000007;}
    else if(task=="lc895"){RecentFrequencyPops f;while(n--){I op;std::cin>>op;if(op<0)std::cout<<f.pop().value()<<' ';else f.push(op);}}
    else if(task=="lc2208"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<exact_half_sum_cuts(a).moves;}
    else if(task=="lc3478"){std::cin>>q;std::vector<std::pair<I,I>> a(n);for(auto&v:a)std::cin>>v.first;for(auto&v:a)std::cin>>v.second;for(auto v:threshold_top_benefits(a,q))std::cout<<v<<' ';}
    else if(task=="lc2234"){L extra;U target,full,partial;std::cin>>extra>>target>>full>>partial;std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<full_partial_garden_score(a,extra,target,full,partial);}
    else if(task=="uva435"){while(n--){std::cin>>q;std::vector<U>w(q);for(auto&x:w)std::cin>>x;for(auto v:pivotal_voting_coalitions(w,std::accumulate(w.begin(),w.end(),U(0))/2+1))std::cout<<v<<' ';}}
    else return 1;
    std::cout<<'\n';
}
