#include "../daily/algorithm/CircularCardRankProcesses.hpp"
#include "../daily/algorithm/StructuredPermutationSortStatistics.hpp"
#include <cassert>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily::arrangement;
using std::vector;
using std::pair;
static int checks=0;
static void ck(bool x){++checks;if(!x){std::cerr<<"check "<<checks<<'\n';std::abort();}}
static void circles(){
    for(int n=0;n<=85;++n){
        for(int extra:{0,1}){
            auto deck=ranked_circular_reveal_deck(n,extra?RevealRule::rotate_then_reveal:RevealRule::count_top);
            std::deque<int> q(deck.begin(),deck.end());
            for(int v=1;v<=n;++v){
                for(int j=1;j<v+extra;++j){int x=q.front();q.pop_front();q.push_back(x);}
                ck(q.front()==v);q.pop_front();
            }
        }
    }
    for(int n=1;n<=13;++n){
        for(int k=1;k<=16;++k){
            for(int m=1;m<=15;++m){
                auto rounds=two_cursor_ring_selection(n,k,m);
                vector<bool> live(n,true);int a=n-1,b=0,left=n,i=0;
                while(left){
                    for(int j=0;j<k;++j){do{a=(a+1)%n;}while(!live[a]);}
                    for(int j=0;j<m;++j){do{b=(b+n-1)%n;}while(!live[b]);}
                    ck(rounds.at(i++)==std::make_pair(a,b));live[a]=live[b]=false;left-=1+(a!=b);
                }
                ck(int(rounds.size())==i);
            }
            for(int st=0;st<n;++st){
                std::deque<int> q;for(int i=0;i<n;++i)q.push_back((i+st)%n);
                while(q.size()>1){
                    for(int j=1;j<k;++j){int x=q.front();q.pop_front();q.push_back(x);}
                    q.pop_front();auto i=(k-1)%q.size();int v=q[i];q.erase(q.begin()+static_cast<std::ptrdiff_t>(i));q.push_back(v);
                }
                ck(start_for_ring_replacement_survivor(n,k,q.front())==st);
            }
            std::deque<pair<int,int>> h;for(int i=0;i<n;++i)h.emplace_back(i,0);
            while(!std::all_of(h.begin(),h.end(),[&](auto x){return x.first==h.front().first;})){
                for(int j=1;j<k;++j){auto x=h.front();h.pop_front();h.push_back(x);}
                auto [i,t]=h.front();h.pop_front();if(!t){h.emplace_front(i,1);h.emplace_front(i,1);}else if(t==1)h.emplace_back(i,2);
            }
            ck(split_hand_circle_winner(n,k)==h.front().first);
        }
    }
}
static bool split(const vector<int>& p){
    if(p.size()<2)return true;
    int x=p[(p.size()-1)/2];vector<int> a,b;
    for(int y:p){if(y<x)a.push_back(y);else if(y>x)b.push_back(y);}
    return (a.empty()||b.empty())&&split(a)&&split(b);
}
static void ranks(){
    for(int n=0;n<=8;++n){
        vector<int> p(n);std::iota(p.begin(),p.end(),0);long long sum=0;
        do{
            ck(all_stable_lower_middle_pivots_are_extreme(p)==split(p));
            int c=0,u=-1;for(int i=0;i<n;++i){u=std::max(u,p[i]);c+=u==i;}sum+=c*c;
            if(n<=5){
                int best=minimum_expected_freeze_shuffle_rounds(p);bool equal=!best;
                for(int m=1;m<(1<<n);++m){
                    vector<int> pos,val;for(int i=0;i<n;++i)if(m&(1<<i)){pos.push_back(i);val.push_back(p[i]);}
                    std::sort(val.begin(),val.end());int sum2=0,k=0;
                    do{
                        auto q=p;for(int i=0;i<int(pos.size());++i)q[pos[i]]=val[i];
                        sum2+=minimum_expected_freeze_shuffle_rounds(q);++k;
                    }while(std::next_permutation(val.begin(),val.end()));
                    ck(k+sum2>=k*best);equal|=k+sum2==k*best;
                }
                ck(equal);
            }
        }while(std::next_permutation(p.begin(),p.end()));
        for(int m:{1,2,7,31,1000,1000000000})ck(squared_sortable_chunk_sum(n,m)==sum%m);
    }
    auto f=pure_subset_rank_counts(18);
    for(int n=2;n<=18;++n){
        int cnt=0;for(int m=0;m<(1<<(n-2));++m){
            vector<int> s;for(int i=2;i<n;++i)if(m&(1<<(i-2)))s.push_back(i);s.push_back(n);int x=n;
            while(x>1){auto it=std::find(s.begin(),s.end(),x);if(it==s.end())break;x=int(it-s.begin())+1;}
            cnt+=x==1;
        }
        ck(cnt%100003==f[n]);
    }
    for(int r=1;r<=8;++r){
        for(int s=1;s<=8;++s){
            int n=r*s;vector<int> a(n);for(int i=0;i<n;++i)a[i]=i%r;auto d=a;
            auto ops=shortest_rank_deck_top_pile_swaps(r,s);
            for(auto [x,y]:ops){ck(x>0&&y>0&&x+y<=n);std::rotate(d.begin(),d.begin()+x,d.begin()+x+y);}
            ck(std::is_sorted(d.begin(),d.end()));
            if(n<=9){
                std::deque<pair<vector<int>,int>> q{{a,0}};std::set<vector<int>> seen{a};int best=-1;
                while(!q.empty()){
                    auto [p,c]=q.front();q.pop_front();if(p==d){best=c;break;}
                    for(int i=1;i<n;++i){for(int j=i+1;j<=n;++j){auto v=p;std::rotate(v.begin(),v.begin()+i,v.begin()+j);if(seen.insert(v).second)q.emplace_back(v,c+1);}}
                }
                ck(best==int(ops.size()));
            }
        }
    }
    std::mt19937 gen(20261228);
    for(int test=0;test<3500;++test){
        int n=int(gen()%8);vector<pair<int,int>> a(n);for(auto& [x,y]:a){x=int(gen()%7);y=int(gen()%7);}
        std::optional<pair<std::int64_t,std::int64_t>> best;std::set<vector<int>> orders;
        for(int u=1;u<=13;++u){
            for(int v=1;v<=13;++v){
                vector<pair<int,int>> b;for(int i=0;i<n;++i)b.emplace_back(u*a[i].first+v*a[i].second,i);std::sort(b.begin(),b.end());
                bool strict=true;vector<int> order;for(int i=0;i<n;++i){order.push_back(b[i].second);if(i&&b[i].first==b[i-1].first)strict=false;}
                if(strict){orders.insert(order);if(!best&&std::is_sorted(order.begin(),order.end()))best={u,v};}
            }
        }
        ck(count_strict_positive_feature_orders(a)==static_cast<std::int64_t>(orders.size()));ck(smallest_strict_feature_order_weights(a)==best);
    }
    auto large=smallest_strict_feature_order_weights({ {999999999,0},{0,1},{1000000000,0} });
    ck(large && *large==std::make_pair(std::int64_t(2),std::int64_t(1999999999)));
}
int main(){circles();ranks();std::cout<<checks<<" independent comparisons passed\n";}
