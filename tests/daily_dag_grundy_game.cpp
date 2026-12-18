#include "../daily/graph/DAGGrundyGame.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(603611);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2700;++it) {
        const int n=1+r(12);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),gen);
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> g(n);
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(r(4)==0) {
            const auto u=order[i],v=order[j];
            edges.emplace_back(u,v);g[u].push_back(v);
            if(r(3)==0) edges.emplace_back(u,v);
        }
        const DAGGrundyGame dag(n,edges);
        std::vector<int> gnum(n,-1);
        auto mex=[&](auto self,int u)->int {
            if(gnum[u]>=0) return gnum[u];
            std::set<int> seen;
            for(int v:g[u]) seen.insert(self(self,v));
            int ans=0;
            while(seen.contains(ans)) ++ans;
            return gnum[u]=ans;
        };
        for(int v=0;v<n;++v) {
            assert(dag.grundy(v)==static_cast<unsigned>(mex(mex,v)));
            for(unsigned x=0;x<dag.grundy(v);++x) {
                const auto move=dag.reducing_move(v,x);
                assert(move && dag.grundy(move->to)==x);
                assert((edges.at(move->edge)==std::pair{v,move->to}));
            }
            assert(!dag.reducing_move(v,dag.grundy(v)));
        }
        for(int k=0;k<=3;++k) {
            int capacity=1;
            for(int z=0;z<k;++z) capacity*=n;
            std::vector<signed char> memo(capacity,-1);
            auto product=[&](auto self,std::vector<int>& positions)->bool {
                int id=0;
                for(int u:positions) id=id*n+u;
                if(memo[id]>=0) return memo[id]!=0;
                for(int& u:positions) {
                    const int old=u;
                    for(int v:g[old]) {
                        u=v;
                        const bool win=!self(self,positions);
                        u=old;
                        if(win) {memo[id]=1;return true;}
                    }
                }
                memo[id]=0;return false;
            };
            for(int q=0;q<8;++q) {
                std::vector<int> tokens(k);
                for(int& u:tokens) u=r(n);
                const bool actual=product(product,tokens);
                const auto result=dag.winning_move(tokens);
                assert(actual==(dag.nim_sum(tokens)!=0) && actual==bool(result));
                if(result) {
                    auto [token,u,v,e]=*result;
                    assert(tokens.at(token)==u && (edges.at(e)==std::pair{u,v}));
                    tokens[token]=v;
                    assert(!product(product,tokens));
                }
            }
        }
    }
    const std::vector<std::pair<int,int>> loop{ {0,0} },cycle{ {0,1}, {1,2}, {2,0} };
    try { (void)DAGGrundyGame(1,loop);assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)DAGGrundyGame(3,cycle);assert(false); }
    catch(const std::invalid_argument&) {}
    constexpr int n=180000;
    std::vector<std::pair<int,int>> chain;
    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);
    const DAGGrundyGame game(n,chain);
    assert(game.grundy(0)==1U && game.grundy(n-1)==0U);
    assert(game.winning_move(std::vector<int>{0,n-1})->edge==0);
    std::vector<std::pair<int,int>> staircase;
    for(int i=1;i<270;++i) for(int j=0;j<i;++j) staircase.emplace_back(i,j);
    assert(DAGGrundyGame(270,staircase).grundy(269)==269U);
}
