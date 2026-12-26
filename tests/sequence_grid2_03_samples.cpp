#include "../daily/algorithm/FerrersMarkedCanvas.hpp"
#include "../daily/algorithm/SparseWallCommandWalk.hpp"
#include "../daily/algorithm/OneDarkRectangleCompletion.hpp"
#include "../daily/algorithm/ToroidalTurningAnt.hpp"
#include "../daily/algorithm/TorusRayMaximumWord.hpp"
#include "../daily/algorithm/DiamondWallErasure.hpp"
#include "../daily/algorithm/CutPointPortions.hpp"
#include "../daily/algorithm/SlimeFrontierGrowth.hpp"
#include "../daily/algorithm/AlternatingAxisMaze.hpp"
#include "../daily/algorithm/TwoDiamondFacilities.hpp"
#include <iostream>
using namespace eez::daily::board;
int main(int argc,char** argv){
    if(argc!=2)return 1;
    std::string id=argv[1];int h,w;std::cin>>h;
    auto xy=[](){int r,c;std::cin>>r>>c;return Cell{r-1,c-1};};
    auto read=[](int h){Bits g(h);for(auto& row:g)std::cin>>row;return g;};
    if(id=="abc258_b"){std::cout<<torus_ray_maximum_word(read(h)).digits;return 0;}
    std::cin>>w;
    if(id=="abc386_d"){std::vector<Cell>b,wh;for(int i=0;i<w;++i){auto p=xy();char color;std::cin>>color;(color=='B'?b:wh).push_back(p);}
        std::cout<<(ferrers_marked_canvas(h,h,b,wh)?"Yes":"No");}
    else if(id=="abc273_d"){auto s=xy();int n,q;std::cin>>n;std::vector<Cell> walls(n);for(auto& p:walls)p=xy();std::cin>>q;
        std::vector<WallWalkCommand> cmd(q);for(auto& z:cmd)std::cin>>z.direction>>z.steps;
        for(auto [r,c]:sparse_wall_command_walk(h,w,walls,s,cmd))std::cout<<r+1<<' '<<c+1<<'\n';}
    else if(id=="abc390_c")std::cout<<(one_dark_rectangle_completion(read(h))?"Yes":"No");
    else if(id=="abc339_b"){int n;std::cin>>n;auto out=toroidal_turning_ant(Bits(h,std::string(w,'0')),{0,0},0,n);
        for(auto row:out.board){for(auto& c:row)c=c=='0'?'.':'#';std::cout<<row<<'\n';}}
    else if(id=="abc295_b"){auto g=read(h);std::vector<DiamondBrush> b;for(int i=0;i<h;++i)for(int j=0;j<w;++j){
        char& z=g[i][j];if(z>='1'&&z<='9'){b.push_back({{i,j},z-'0'});z='.';}}
        for(auto& row:diamond_wall_erasure(g,b))std::cout<<row<<'\n';}
    else if(id=="abc304_d"){int n,a,b;std::cin>>n;std::vector<Cell> points(n);for(auto& p:points)std::cin>>p.r>>p.c;
        std::cin>>a;std::vector<int> rs(a);for(auto& z:rs)std::cin>>z;std::cin>>b;std::vector<int> cs(b);for(auto& z:cs)std::cin>>z;
        auto [lo,hi]=cut_point_portions(h,w,rs,cs,points);std::cout<<lo<<' '<<hi;}
    else if(id=="abc384_e"){std::uint64_t x;std::cin>>x;auto s=xy();std::vector<std::vector<std::uint64_t>> a(h,std::vector<std::uint64_t>(w));
        for(auto& row:a)for(auto& v:row)std::cin>>v;
        std::cout<<slime_frontier_growth(a,s,x).volume;}
    else if(id=="abc387_d"){auto g=read(h);Cell s{},t{};for(int i=0;i<h;++i)for(int j=0;j<w;++j){char& z=g[i][j];if(z=='S'){s={i,j};z='.';}else if(z=='G'){t={i,j};z='.';}}
        auto p=alternating_axis_maze(g,s,t);std::cout<<(p?static_cast<int>(p->size())-1:-1);}
    else if(id=="abc383_b"){int d;std::cin>>d;std::cout<<two_diamond_facilities(read(h),d)->covered;}
    else return 1;
    std::cout<<'\n';
}
