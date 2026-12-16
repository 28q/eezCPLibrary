#include <cassert>
#include <random>
#define EEZ_BINARY_CUT_TEST
#include "../verify/custom/binary_quadratic_cut.cpp"
int main(){
    std::mt19937 rng(417);
    int gaps=0;
    for(int k=0;k<3500;++k){
        const int n=1+rng()%5,m=rng()%18,c=int(rng()%11)-5;
        std::vector<std::int64_t> a(n);
        for(auto& x:a)x=int(rng()%17)-8;
        std::vector<Q::Term> es(m);
        for(auto& x:es)x={int(rng()%n),int(rng()%n),int(rng()%19)-9};
        const Q graph(a,es,c);
        const auto r=solve(graph);
        auto energy=[&](int mask){
            W z=c;
            for(int i=0;i<n;++i)if(mask>>i&1)z+=a[i];
            for(auto [u,v,b]:es)if((mask>>u&1)&&(mask>>v&1))z+=b;
            return z;
        };
        W best=W(1)<<120;
        for(int x=0;x<(1<<n);++x){
            best=std::min(best,energy(x));
            int y=x;
            for(int i=0;i<n;++i)if(r.labels[i]>=0)y=(y&~(1<<i))|(r.labels[i]<<i);
            assert(energy(y)<=energy(x));
            const int mask=graph.lifted()?x|(((1<<n)-1-x)<<n):x;
            W z=graph.offset();
            for(auto [u,v,cap]:graph.arcs())
                if((u==graph.source()||(mask>>u&1)) && !(mask>>v&1))z+=cap;
            assert(z==energy(x)*(graph.lifted()?2:1));
        }
        assert(r.twice_lower_bound<=2*best);
        if(r.twice_lower_bound<2*best)++gaps;
        if(!graph.lifted())assert(r.exact_value==best);
        if(r.exact_value)assert(*r.exact_value==best);
        W mincut=W(1)<<120;
        for(int mask=0;mask<(1<<graph.source());++mask){
            W z=graph.offset();
            for(auto [u,v,cap]:graph.arcs())
                if((u==graph.source()||(mask>>u&1)) && !(mask>>v&1))z+=cap;
            mincut=std::min(mincut,z);
        }
        assert(r.twice_lower_bound==mincut*(graph.lifted()?1:2));
    }
    const std::int64_t a[]={-2,-2,-2};
    const Q::Term b[]={{0,1,2},{1,2,2},{0,2,2}};
    const auto gap=solve(Q(a,b));
    assert(gap.twice_lower_bound==-6 && !gap.exact_value);
    const std::int64_t wide[]={INT64_MIN,INT64_MAX};
    const Q::Term cancel[]={{0,1,INT64_MAX},{1,0,-INT64_MAX},{0,0,INT64_MIN}};
    const Q graph(wide,cancel);
    assert(!graph.lifted() && solve(graph).exact_value==W(INT64_MIN)*2);
    std::vector<std::uint8_t> bad(graph.vertex_count(),1);
    std::vector<W> flow(graph.arcs().size());
    try{(void)graph.decode(bad,flow);assert(false);}catch(const std::invalid_argument&){}
    std::cout<<gaps<<" genuine random gaps\n";
}
