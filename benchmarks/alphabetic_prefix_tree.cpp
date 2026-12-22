#include "../daily/string/AlphabeticPrefixTree.hpp"
#include "../tests/alphabetic_prefix_tree_vector_reference.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>
#include <type_traits>
using S=eez::daily::AlphabeticPrefixTree;
using Base=eez::alphabetic_prefix_test_reference::AlphabeticPrefixTree;
using I=std::size_t;using U=std::uint64_t;using V=std::vector<U>;
static void same(const S& a,const Base& b){
    if(a.cost()!=b.cost() || a.root()!=b.root() || a.depths()!=b.depths() || a.nodes().size()!=b.nodes().size())std::abort();
    for(I i=0;i<a.nodes().size();++i){
        auto x=a.nodes()[i];auto y=b.nodes()[i];
        if(std::tie(x.left,x.right,x.parent)!=std::tie(y.left,y.right,y.parent))std::abort();
    }
}
static void stress(){
    std::mt19937_64 gen(946229);
    for(int kind=0;kind<3;++kind){
        V w(200000);
        for(I i=0;i<w.size();++i)w[i]=kind==0?gen()%1000000000:kind==1?0:i;
        auto begin=std::chrono::steady_clock::now();
        S a(w);
        auto end=std::chrono::steady_clock::now();
        if(a.nodes().size()!=2*w.size()-1 || a.nodes()[a.root()].parent!=S::npos)std::abort();
        __uint128_t weighted=0;
        std::vector<std::pair<I,I>> st{{a.root(),0}};
        I i=0,t=0;
        while(!st.empty()){
            auto [v,d]=st.back();st.pop_back();++t;
            if(v<w.size()){
                if(v!=i++ || a.depths()[v]!=d)std::abort();
                weighted+=__uint128_t(w[v])*d;
            }else{
                auto n=a.nodes()[v];
                if(a.nodes()[n.left].parent!=v || a.nodes()[n.right].parent!=v)std::abort();
                st.emplace_back(n.right,d+1);st.emplace_back(n.left,d+1);
            }
        }
        if(i!=w.size() || t!=a.nodes().size() || weighted!=a.cost())std::abort();
        std::cout<<"N=200000 kind="<<kind<<" "<<std::chrono::duration<double,std::milli>(end-begin).count()<<" ms\n";
    }
}
int main(int argc,char**){
    if(argc>1){stress();return 0;}
    std::mt19937_64 gen(935123);
    for(auto [n,kind,reps]:std::vector<std::tuple<int,int,int>>{
        {64,0,250},{1024,0,21},{4095,0,7},{4096,0,7},{4096,1,7},{4096,2,7},
        {4096,3,7},{4096,4,7},{12000,0,5},{32000,0,5}
    }){
        V w(n);
        for(int i=0;i<n;++i)w[i]=kind==0?gen()%1000000:kind==1?0:kind==2?U(i):kind==3?U(n-i):1;
        std::vector<double> ms[2];
        auto timed=[&]<class T>() {
            auto tic=std::chrono::steady_clock::now();T t(w);
            std::size_t idx=std::is_same_v<T,S>;
            ms[idx].push_back(std::chrono::duration<double,std::milli>(
                std::chrono::steady_clock::now()-tic).count());
            return t;
        };
        for(int r=0;r<reps;++r){
            if(r%2){
                auto a=timed.template operator()<S>();auto b=timed.template operator()<Base>();same(a,b);
            }else{
                auto b=timed.template operator()<Base>();auto a=timed.template operator()<S>();same(a,b);
            }
        }
        for(auto& x:ms)std::sort(x.begin(),x.end());
        std::cout<<"N "<<n<<" kind "<<kind<<" old "<<ms[0][reps/2]<<" ms guarded "<<ms[1][reps/2]<<" ms"<<std::endl;
    }
}
