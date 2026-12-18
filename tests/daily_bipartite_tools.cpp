#include "../daily/graph/BipartiteDegreeRealization.hpp"
#include "../daily/graph/BipartiteWeightedVertexCover.hpp"
#include "../daily/graph/DulmageMendelsohn.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    constexpr int L=4,R=3;
    bool possible[4*4*4*4*5*5*5]{};
    for(unsigned mask=0;mask<(1U<<(L*R));++mask) {
        int l[L]{},r[R]{};
        for(int i=0;i<L;++i) for(int j=0;j<R;++j) if(mask>>(i*R+j)&1U) {++l[i];++r[j];}
        int key=0;
        for(int x:l) key=key*4+x;
        for(int x:r) key=key*5+x;
        possible[key]=true;
    }
    for(int key=0;key<static_cast<int>(std::size(possible));++key) {
        int k=key;std::vector<int> l(L),r(R);
        for(int j=R;j-->0;) {r[j]=k%5;k/=5;}
        for(int i=L;i-->0;) {l[i]=k%4;k/=4;}
        assert(bipartite_degrees_feasible(l,r)==possible[key]);
        const auto ans=realize_bipartite_degrees(l,r);
        assert(bool(ans)==possible[key]);
        if(ans) {
            std::set<std::pair<int,int>> seen;
            for(auto [a,b]:*ans) {assert(seen.emplace(a,b).second);--l.at(a);--r.at(b);}
            assert(std::all_of(l.begin(),l.end(),[](int x){return x==0;}));
            assert(std::all_of(r.begin(),r.end(),[](int x){return x==0;}));
        }
    }
    const std::vector<int> z{0,0},neg{-1};
    assert(realize_bipartite_degrees({},z)->empty());
    assert(!realize_bipartite_degrees(neg,z));
    for(int nl=0;nl<=3;++nl) for(int nr=0;nr<=3;++nr) for(unsigned mask=0;mask<(1U<<(nl*nr));++mask) {
        std::vector<std::pair<int,int>> edges;
        for(int i=0;i<nl;++i) for(int j=0;j<nr;++j) if(mask>>(i*nr+j)&1U) edges.emplace_back(i,j);
        const auto x=dulmage_mendelsohn(nl,nr,edges);
        int best=-1;
        unsigned free_l=0,free_r=0,used=0;
        const unsigned all_l=(1U<<nl)-1,all_r=(1U<<nr)-1;
        for(unsigned s=0;s<(1U<<edges.size());++s) {
            unsigned taken_l=0,taken_r=0;
            bool match=true;
            for(std::size_t i=0;i<edges.size();++i) if(s>>i&1U) {
                auto [a,b]=edges[i];
                if((taken_l>>a&1U)||(taken_r>>b&1U)) {match=false;break;}
                taken_l|=1U<<a;taken_r|=1U<<b;
            }
            if(!match) continue;
            const int size=std::popcount(s);
            if(size>best) {best=size;free_l=free_r=used=0;}
            if(size==best) {free_l|=all_l^taken_l;free_r|=all_r^taken_r;used|=s;}
        }
        assert(x.matching.size()==static_cast<std::size_t>(best));
        std::vector<unsigned> group(nl+nr);
        for(int i=0;i<nl+nr;++i) group[i]=1U<<i;
        for(std::size_t i=0;i<edges.size();++i) {
            auto [a,b]=edges[i];
            assert(x.left_block[a]<=x.right_block[b]);
            if(used>>i&1U) {
                const unsigned join=group[a]|group[nl+b];
                for(unsigned& item:group) if(item&join) item=join;
            }
        }
        for(int i=0;i<nl;++i) {
            const auto& block=x.blocks[x.left_block[i]];
            assert((block.kind==DulmageMendelsohn::LeftDeficient)==bool(free_l>>i&1U));
            if(block.kind==DulmageMendelsohn::Balanced)
                for(int j=0;j<nl;++j) assert((x.left_block[i]==x.left_block[j])==(group[i]==group[j]));
        }
        for(int j=0;j<nr;++j) {
            const auto& block=x.blocks[x.right_block[j]];
            assert((block.kind==DulmageMendelsohn::RightDeficient)==bool(free_r>>j&1U));
            if(block.kind==DulmageMendelsohn::Balanced)
                for(int i=0;i<nl;++i) assert((x.left_block[i]==x.right_block[j])==(group[i]==group[nl+j]));
        }
        for(auto& b:x.blocks) {
            if(b.kind==DulmageMendelsohn::Balanced) assert(b.left.size()==b.right.size());
            else if(b.kind==DulmageMendelsohn::LeftDeficient) assert(b.left.size()>b.right.size());
            else assert(b.left.size()<b.right.size());
        }
    }
    std::mt19937 gen(98412);
    auto rand=[&](unsigned bound){return static_cast<int>(gen()%bound);};
    for(int it=0;it<2300;++it) {
        const int nl=rand(7),nr=rand(7);
        std::vector<long long> l(nl),r(nr);
        for(auto& x:l) x=rand(17);
        for(auto& x:r) x=rand(17);
        std::vector<std::pair<int,int>> e;
        if(nl&&nr) for(int m=rand(41);m>0;--m) e.emplace_back(rand(nl),rand(nr));
        long long best=100000,total=0;
        for(auto x:l) total+=x;
        for(auto x:r) total+=x;
        for(unsigned s=0;s<(1U<<(nl+nr));++s)
            if(std::all_of(e.begin(),e.end(),[&](auto edge) {
                auto [i,j]=edge;
                return (s>>i&1U) || (s>>(nl+j)&1U);
            })) {
                long long val=0;
                for(int i=0;i<nl;++i) if(s>>i&1U) val+=l[i];
                for(int j=0;j<nr;++j) if(s>>(nl+j)&1U) val+=r[j];
                best=std::min(best,val);
            }
        auto x=minimum_weight_bipartite_vertex_cover(l,r,e);
        assert(x.cover_cost==best && x.independent_weight==total-best);
        std::vector<bool> cover(nl+nr),independent(nl+nr);
        long long actual=0,witness=0;
        for(int i:x.left_cover) {assert(!cover[i]);cover[i]=true;actual+=l[i];}
        for(int j:x.right_cover) {assert(!cover[nl+j]);cover[nl+j]=true;actual+=r[j];}
        for(int i:x.left_independent) independent[i]=true;
        for(int j:x.right_independent) independent[nl+j]=true;
        for(int v=0;v<nl+nr;++v) assert(cover[v]!=independent[v]);
        for(std::size_t k=0;k<e.size();++k) {
            auto [i,j]=e[k];auto p=x.edge_packing.at(k);
            assert(cover[i] || cover[nl+j]);
            assert(p>=0);l[i]-=p;r[j]-=p;assert(l[i]>=0&&r[j]>=0);witness+=p;
        }
        assert(actual==best&&witness==best);
    }
    const std::vector<long long> l{std::numeric_limits<long long>::max()-2},r{1};
    const std::vector<std::pair<int,int>> e{{0,0}};
    assert(minimum_weight_bipartite_vertex_cover(l,r,e).cover_cost==1);
}
