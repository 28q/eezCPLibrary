#include "../fast/geometry/SubarrayLinearSupport.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using S=eez::fast::SubarrayLinearSupport;
using I=std::int64_t;
using P=S::Point;
using C=std::chrono::steady_clock;

struct Query {std::size_t l,r;P d;};
static S::Witness scan(const std::vector<P>& p,Query q){
    S::Witness out{0,0,{}};
    for(std::size_t i=q.l;i<q.r;i++){
        const S::Wide v=S::Wide(p[i].x)*q.d.x+S::Wide(p[i].y)*q.d.y;
        if(i==q.l||v>out.value)out={v,i,p[i]};
    }
    return out;
}

int main(){
    std::mt19937_64 gen(46382976);
    constexpr int n=32768,q=17000;
    for(int shape=0;shape<5;shape++){
        std::vector<P> p;
        for(int i=0;i<n;i++)
            p.push_back(shape==1?P{I(gen()%10000000)-5000000,I(gen()%10000000)-5000000}
                                :P{i,I(i)*i});
        std::shuffle(p.begin(),p.end(),gen);
        std::vector<Query> qs;
        for(int i=0;i<(shape==2?100000:shape==3?24:q);i++){
            const auto l=shape==4?1+gen()%32:gen()%(n/2);
            const auto r=shape==4?n-1-gen()%32:shape==2?l+1+gen()%12:n/2+1+gen()%(n/2);
            qs.push_back({l,r,shape==1?P{I(gen()%200001)-100000,I(gen()%200001)-100000}
                                     :P{I(2*(gen()%n)),-1}});
        }
        std::array<std::vector<double>,3> build,ask,all;
        std::vector<S::Witness> expected;
        for(auto v:qs)expected.push_back(scan(p,v));
        for(int run=0;run<5;run++)for(int j=0;j<3;j++){
            const int mode=(run+j)%3;
            std::vector<S::Witness> out;
            out.reserve(qs.size());
            auto start=C::now(),ready=start;
            if(mode){
                const S index(p,mode==1?S::Catalogs::binary_search:S::Catalogs::cascaded);
                ready=C::now();
                for(auto v:qs)out.push_back(*index.maximum(v.l,v.r,v.d));
                auto finish=C::now();
                build[mode].push_back(std::chrono::duration<double,std::milli>(ready-start).count());
                ask[mode].push_back(std::chrono::duration<double,std::milli>(finish-ready).count());
                all[mode].push_back(std::chrono::duration<double,std::milli>(finish-start).count());
            }else{
                for(auto v:qs)out.push_back(scan(p,v));
                auto finish=C::now();
                build[mode].push_back(0);
                ask[mode].push_back(std::chrono::duration<double,std::milli>(finish-ready).count());
                all[mode].push_back(std::chrono::duration<double,std::milli>(finish-start).count());
            }
            assert(out==expected);
        }
        const auto mid=[](auto& v){std::sort(v.begin(),v.end());return v[2];};
        std::cout<<"shape="<<shape<<" n="<<n<<" q="<<qs.size()<<" [build/query/total]ms";
        for(int k=0;k<3;k++)std::cout<<" "<<mid(build[k])<<"/"<<mid(ask[k])<<"/"<<mid(all[k]);
        std::cout<<'\n'<<std::flush;
    }
}
