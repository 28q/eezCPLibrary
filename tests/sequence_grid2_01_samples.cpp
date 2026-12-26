#include "../daily/algorithm/CrossBlastWalls.hpp"
#include "../daily/algorithm/WatcherShadowRoute.hpp"
#include "../daily/algorithm/RefillMedicineRoute.hpp"
#include "../daily/algorithm/LetterTeleportRoute.hpp"
#include "../daily/algorithm/RowQuotaHarvest.hpp"
#include "../daily/algorithm/MonotoneSignedBoardGame.hpp"
#include "../daily/algorithm/WindowPaintExteriorColors.hpp"
#include "../daily/algorithm/StraightRunRepair.hpp"
#include "../daily/algorithm/FreeWalkSquareWarp.hpp"
#include <iostream>
using namespace eez::daily::board;
int main(int argc,char** argv){
    if(argc!=2)return 1;
    int h,w;std::cin>>h>>w;
    std::string id=argv[1];
    auto pos=[](){int r,c;std::cin>>r>>c;return Cell{r-1,c-1};};
    auto grid=[&](){Bits g(h);for(auto& row:g)std::cin>>row;return g;};
    auto endpoints=[&](Bits& g,char target){
        Cell s{-1,-1},t{-1,-1};
        for(int i=0;i<h;++i)for(int j=0;j<w;++j){char& x=g[i][j];
            if(x=='S'){x='.';s={i,j};}else if(x==target){x='.';t={i,j};}
        }
        return std::pair{s,t};
    };
    if(id=="abc370_d"){int q;std::cin>>q;std::vector<Cell> a;while(q--)a.push_back(pos());std::cout<<cross_blast_walls(h,w,a).back();}
    else if(id=="abc317_e"){std::cout<<watcher_shadow_route(grid());}
    else if(id=="abc348_d"){auto g=grid();auto [s,t]=endpoints(g,'T');int n;std::cin>>n;std::vector<BoardMedicine> m;
        while(n--){auto c=pos();int e;std::cin>>e;m.push_back({c,e});}std::cout<<(refill_medicine_route(g,s,t,m)?"Yes":"No");}
    else if(id=="abc184_e"){auto g=grid();auto [s,t]=endpoints(g,'G');std::cout<<letter_teleport_route(g,s,t);}
    else if(id=="abc175_e"){int n;std::cin>>n;Matrix a(h,std::vector<std::int32_t>(w));while(n--){auto [r,c]=pos();std::cin>>a[r][c];}
        std::cout<<row_quota_harvest(a,std::vector<int>(h,3));}
    else if(id=="abc201_d"){auto g=grid();Matrix a(h,std::vector<std::int32_t>(w));for(int i=0;i<h;++i)for(int j=0;j<w;++j)a[i][j]=(g[i][j]=='+')?1:-1;
        auto x=monotone_signed_board_game(a);std::cout<<(x>0?"Takahashi":x<0?"Aoki":"Draw");}
    else if(id=="abc278_e"){int n,kh,kw;std::cin>>n>>kh>>kw;Matrix a(h,std::vector<std::int32_t>(w));for(auto& row:a)for(auto& x:row)std::cin>>x;
        for(auto& row:window_paint_exterior_colors(a,kh,kw)){for(auto x:row)std::cout<<x<<' ';std::cout<<'\n';}}
    else if(id=="abc337_d"){int k;std::cin>>k;auto z=straight_run_repair(grid(),k);std::cout<<(z?z->repairs:-1);}
    else if(id=="abc176_d"){auto s=pos();auto t=pos();std::cout<<free_walk_square_warp(grid(),s,t);}
    else return 1;
    std::cout<<'\n';
}
