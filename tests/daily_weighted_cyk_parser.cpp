#include "../daily/string/WeightedCykParser.hpp"
#include <cassert>
#include <algorithm>
#include <string>
#include <functional>
#include <random>
#include <vector>
using P=eez::daily::WeightedCykParser;
using I=P::Cost;
using Z=std::size_t;
int main() {
    std::mt19937 rng(31109);
    for (Z t=0;t<1600;++t) {
        const Z states=1+rng()%4,n=rng()%6, nt=rng()%11, nb=rng()%10;
        std::vector<int> text(n);
        for (auto& a:text) a=int(rng()%3)-1;
        std::vector<P::TerminalRule> terminal;
        std::vector<P::BinaryRule> binary;
        for (Z i=0;i<nt;++i) terminal.push_back({rng()%states,int(rng()%3)-1,int(rng()%11)-5});
        for (Z i=0;i<nb;++i) binary.push_back({rng()%states,rng()%states,rng()%states,int(rng()%11)-5});
        const P p(states,text,terminal,binary);
        auto brute=[&](auto&& self,Z l,Z r,Z a)->std::vector<I> {
            std::vector<I> out;
            if (r==l+1) for (auto q:terminal)
                if (q.head==a && q.token==text[l]) out.push_back(q.cost);
            for (auto q:binary) if (q.head==a)
                for (Z k=l+1;k<r;++k) {
                    const auto left=self(self,l,k,q.left),right=self(self,k,r,q.right);
                    for (auto x:left) for (auto y:right) out.push_back(x+y+q.cost);
                }
            return out;
        };
        for (Z a=0;a<states;++a) for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r) {
            const auto want=brute(brute,l,r,a);
            const auto best=p.cost(l,r,a);
            const auto tree=p.parse(l,r,a);
            assert(bool(best)==!want.empty() && bool(tree)==bool(best));
            if (!best) continue;
            assert(*best==*std::min_element(want.begin(),want.end()));
            assert(tree->size()==2*(r-l)-1);
            assert(tree->front().begin==l && tree->front().end==r && tree->front().state==a);
            I total=0;
            std::vector<int> parent_count(tree->size());
            for (Z i=0;i<tree->size();++i) {
                const auto x=(*tree)[i];
                if (x.terminal()) {
                    const auto q=terminal.at(x.rule);
                    assert(q.head==x.state && x.end==x.begin+1 && text[x.begin]==q.token);
                    total+=q.cost;
                } else {
                    const auto q=binary.at(x.rule);
                    const auto left=tree->at(x.left),right=tree->at(x.right);
                    assert(x.left>i && x.right>i);
                    assert(q.head==x.state && q.left==left.state && q.right==right.state);
                    assert(x.begin==left.begin && left.end==right.begin && right.end==x.end);
                    total+=q.cost;
                    ++parent_count[x.left]; ++parent_count[x.right];
                }
            }
            assert(total==*best && parent_count[0]==0);
            for (Z i=1;i<tree->size();++i) assert(parent_count[i]==1);
        }
    }
    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();
    const P::TerminalRule terminals[]={{1,255,hi},{2,0,hi},{3,255,lo}};
    const P::BinaryRule rules[]={{0,1,2,lo},{0,3,2,hi}};
    const char s[]={static_cast<char>(255),0};
    P extremes(4,std::string_view(s,2),terminals,rules);
    assert(extremes.cost(0,2,0)==hi-1);
    const P::BinaryRule overflow[]={{0,1,2,0}};
    try { P bad(4,std::string_view(s,2),terminals,overflow); assert(false); }
    catch (const std::overflow_error&) {}
    const P::TerminalRule t[]={{0,'x',1}};
    const P::BinaryRule b[]={{0,0,0,-1}};
    P dense(1,std::string(220,'x'),t,b);
    assert(dense.cost(0,220,0)==1 && dense.parse(0,220,0)->size()==439);
}
