#include "../daily/algorithm/CircularCardRankProcesses.hpp"
#include "../daily/algorithm/StructuredPermutationSortStatistics.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
int main(int argc,char**argv){
    assert(argc==2);std::string tag=argv[1];int n=0,k=0,m=0,t=0;
    if(tag=="uva130"){
        while(std::cin>>n>>k&&n)std::cout<<1+start_for_ring_replacement_survivor(n,k)<<'\n';
        return 0;
    }
    if(tag=="uva133"){
        while(std::cin>>n>>k>>m&&n){
            bool first=true;
            for(auto [a,b]:two_cursor_ring_selection(n,k,m)){
                if(!first){std::cout<<',';}first=false;
                std::cout<<std::setw(3)<<a+1;if(a!=b)std::cout<<std::setw(3)<<b+1;
            }
            std::cout<<'\n';
        }
        return 0;
    }
    if(tag=="coconut"){std::cin>>k>>n;std::cout<<1+split_hand_circle_winner(n,k)<<'\n';return 0;}
    std::cin>>t;
    for(int h=1;h<=t;++h){
        std::cin>>n;
        if(tag=="cardtrick2"){
            for(int x:ranked_circular_reveal_deck(n,RevealRule::rotate_then_reveal))std::cout<<x<<' ';
            std::cout<<'\n';continue;
        }
        std::cout<<"Case #"<<h<<":";
        if(tag=="mousetrap"){auto a=ranked_circular_reveal_deck(n);std::cin>>m;while(m--){std::cin>>k;std::cout<<' '<<a.at(k-1);}}
        else if(tag=="gorosort"||tag=="kicksort"){
            std::vector<int> a(n);for(int&v:a){std::cin>>v;--v;}
            if(tag=="gorosort")std::cout<<' '<<std::fixed<<std::setprecision(6)<<double(minimum_expected_freeze_shuffle_rounds(a));
            else std::cout<<' '<<(all_stable_lower_middle_pivots_are_extreme(a)?"YES":"NO");
        }
        else if(tag=="your_rank_is_pure")std::cout<<' '<<pure_subset_rank_counts(n).at(n);
        else if(tag=="sherlock_and_permutation_sorting"){std::cin>>m;std::cout<<' '<<squared_sortable_chunk_sum(n,m);}
        else if(tag=="join_the_ranks"){
            std::cin>>m;std::vector<int> d(n*m);for(int i=0;i<int(d.size());++i)d[i]=i%n;
            auto ops=shortest_rank_deck_top_pile_swaps(n,m);for(auto [a,b]:ops){assert(a>0&&b>0&&a+b<=n*m);std::rotate(d.begin(),d.begin()+a,d.begin()+a+b);}
            assert(std::is_sorted(d.begin(),d.end()));std::cout<<' '<<ops.size();
        }else if(tag=="new_elements_part_1"||tag=="new_elements_part_2"){
            std::vector<std::pair<int,int>> points(n);for(auto& [x,y]:points)std::cin>>x>>y;
            if(tag=="new_elements_part_1")std::cout<<' '<<count_strict_positive_feature_orders(points);
            else{auto w=smallest_strict_feature_order_weights(points);if(w)std::cout<<' '<<w->first<<' '<<w->second;else std::cout<<" IMPOSSIBLE";}
        }else return 2;
        std::cout<<'\n';
    }
}
