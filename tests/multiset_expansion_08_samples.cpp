#include "daily/algorithm/ActiveCohortRewards.hpp"
#include "daily/algorithm/TargetCreditRoulette.hpp"
#include "daily/algorithm/OverlappingProductionStreams.hpp"
#include "daily/algorithm/BestNearbyBagTrade.hpp"
#include "daily/algorithm/DiscardConsecutiveResidues.hpp"
#include "daily/algorithm/ThresholdPatienceRemoval.hpp"
#include "daily/algorithm/DistinctLabelSubsets.hpp"
#include "daily/algorithm/FiniteDeckDigitDuel.hpp"
#include "daily/algorithm/GlobalBagSubstitutions.hpp"
#include "daily/algorithm/MovableGroupMaxima.hpp"
#include "daily/algorithm/ThreeCounterTransferPlan.hpp"
#include "daily/algorithm/FixedSubsetSpreadSum.hpp"
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;
int main(int argc,char**argv){if(argc!=2)return 1;using namespace eez::daily;std::string_view id=argv[1];U n,q;std::cin>>n;
    if(id=="abc347_e"){std::cin>>q;std::vector<U> t(q);for(auto&x:t){std::cin>>x;--x;}for(auto x:active_cohort_rewards(n,t))std::cout<<x<<' ';}
    else if(id=="abc314_e"){std::cin>>q;std::vector<TargetCreditWheel>w(n);for(auto&v:w){U k;std::cin>>v.price>>k;v.outcomes.resize(k);for(auto&x:v.outcomes)std::cin>>x;}
        std::cout<<std::setprecision(17)<<target_credit_roulette(w,q).value().cost.back();}
    else if(id=="abc303_f"){L goal;std::cin>>goal;std::vector<std::pair<U,U>> a(n);for(auto&[t,d]:a)std::cin>>t>>d;std::cout<<earliest_overlapping_production(a,goal).value();}
    else if(id=="abc302_d"){L d;std::cin>>q>>d;std::vector<W>a(n),b(q);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;auto v=best_nearby_bag_trade(a,b,d);std::cout<<(v?v->sum:W(-1));}
    else if(id=="abc277_d"){std::cin>>q;std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<minimum_residue_discard_remainder(a,q);}
    else if(id=="abc260_d"){std::cin>>q;std::vector<I>a(n);for(auto&x:a)std::cin>>x;auto s=threshold_patience_removal(a,q);std::vector<W>t(n,-1);
        for(U i=0;i<n;++i)if(s[i])t[std::size_t(a[i]-1)]=W(s[i]);
        for(auto x:t)std::cout<<x<<'\n';}
    else if(id=="abc252_d"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<distinct_label_subsets_exact(a,3).value();}
    else if(id=="abc193_d"){std::string s,t;std::cin>>s>>t;std::array<B,4>a{},b{};for(U i=0;i<4;++i){a[i]=B(s[i]-'0');b[i]=B(t[i]-'0');}auto [p,v]=finite_deck_digit_duel(n,a,b);std::cout<<std::setprecision(17)<<static_cast<long double>(p)/v;}
    else if(id=="abc171_d"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;GlobalBagSubstitutions stock(a);std::cin>>q;while(q--){U b,c;std::cin>>b>>c;std::cout<<stock.replace_all(b,c)<<'\n';}}
    else if(id=="abc170_e"){std::cin>>q;std::vector<std::pair<std::size_t,I>>m(n);std::size_t largest=0;for(auto&[g,r]:m){std::cin>>r>>g;--g;largest=std::max(g,largest);}
        std::vector<std::pair<std::size_t,std::size_t>>change(q);for(auto&[i,g]:change){std::cin>>i>>g;--i;--g;largest=std::max(g,largest);}
        MovableGroupMaxima group(largest+1,m);for(auto [i,g]:change)std::cout<<group.move(i,g).value()<<'\n';}
    else if(id=="abc166_f"){std::array<U,3> stock{};for(auto&x:stock)std::cin>>x;std::vector<std::pair<B,B>> pairs(n);
        for(auto&[x,y]:pairs){std::string s;std::cin>>s;x=B(s[0]-'A');y=B(s[1]-'A');}auto ans=three_counter_transfers(stock,pairs);if(!ans)std::cout<<"No";else{std::cout<<"Yes\n";for(auto x:*ans)std::cout<<char('A'+x)<<'\n';}}
    else if(id=="abc151_e"){std::cin>>q;std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<fixed_subset_spread_sum(a,q);}
    else return 1;
    std::cout<<'\n';
}
