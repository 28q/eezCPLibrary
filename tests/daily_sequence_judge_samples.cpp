// Original local adapters; public fixture sources:
// https://atcoder.jp/contests/arc136/tasks/arc136_b
// https://onlinejudge.org/external/5/514.pdf
// https://cses.fi/problemset/task/1162/
#include "../daily/algorithm/AdjacentTripleRotation.hpp"
#include "../daily/algorithm/SingleRailwayStack.hpp"
#include "../daily/algorithm/InversionCount.hpp"
#include "../daily/algorithm/MoveToEndTransform.hpp"
#include "../daily/algorithm/SingleElementRelocation.hpp"
#include "../daily/algorithm/SwapRearrangement.hpp"
#include <cassert>
#include <numeric>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string_view>
#include <vector>

static void arc136b(std::istream& in,std::ostream& out) {
    std::size_t n;
    if (!(in>>n)) return;
    std::vector<int> a(n),b(n);
    for(auto& x:a)in>>x;
    for(auto& x:b)in>>x;
    out<<(eez::daily::adjacent_triple_rotation_reachable(a,b)?"Yes":"No")<<'\n';
}
static void uva514(std::istream& in,std::ostream& out) {
    using Stack=eez::daily::SingleRailwayStack;
    std::size_t n,first;
    while(in>>n && n!=0) {
        while(in>>first && first!=0) {
            std::vector<std::size_t> q(n);
            q[0]=first-1;
            for(std::size_t i=1;i<n;++i){in>>q[i];--q[i];}
            out<<(Stack::from_permutation(q).state==Stack::State::feasible?"Yes":"No")<<'\n';
        }
        out<<'\n';
    }
}
static void cses1162(std::istream& in,std::ostream& out) {
    std::size_t n;if(!(in>>n))return;
    std::vector<int> p(n),q(n);for(auto& x:p)in>>x;
    std::iota(q.begin(),q.end(),1);
    using namespace eez::daily;
    auto sw=arbitrary_swap_plan(p,q);
    assert(sw && sw->minimum());
    out<<inversion_count(p)<<' '<<sw->swaps.size()<<' '
       <<SingleElementRelocation(p,q).min_moves().value()<<' '
       <<MoveToEndTransform(p,q).front_count().value()<<'\n';
}
int main(int argc,char** argv){
    if(argc==2){
        const std::string_view which=argv[1];
        if(which=="arc136b"){arc136b(std::cin,std::cout);return 0;}
        if(which=="cses1162"){cses1162(std::cin,std::cout);return 0;}
        if(which=="uva514"){uva514(std::cin,std::cout);return 0;}
        return 2;
    }
    auto check=[](auto run,const char* input,const char* output){
        std::istringstream in(input);std::ostringstream out;
        run(in,out);assert(out.str()==output);
    };
    check(cses1162,"8\n7 8 2 6 5 1 3 4\n","20 6 5 6\n");
    check(arc136b,"4\n3 1 4 5\n4 1 5 3\n","Yes\n");
    check(arc136b,"3\n1 2 2\n2 1 2\n","Yes\n");
    check(arc136b,"3\n1 2 3\n2 3 4\n","No\n");
    check(uva514,"5\n1 2 3 4 5\n5 4 1 2 3\n0\n6\n6 5 4 3 2 1\n0\n0\n","Yes\nNo\n\nYes\n\n");
    // Empty block still receives a blank line; final N=0 does not.
    check(uva514,"3\n0\n0\n","\n");check(uva514,"0\n","");
    std::cout<<"CSES 1162 (20 6 5 6), ARC136 B (3/3), UVa 514 (3/3 orders with official block formatting)\n";
}
