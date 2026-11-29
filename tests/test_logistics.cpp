#ifdef NDEBUG
#undef NDEBUG
#endif
#include "logistics.hpp"
#include <cassert>
#include <iostream>
using namespace relief;
int main(){
 auto s=normal();auto fleet=defaultFleet();for(bool fair:{false,true}){auto p=planDeliveries(s,fleet,fair);assert(p.totalDelivered<=s.stock);assert(p.delivered.size()==s.shelters.size());assert(p.totalDelivered+p.unmet==36);std::vector<int> used(fleet.size());for(auto d:p.deliveries){assert(d.vehicle>=0&&d.vehicle<int(fleet.size()));assert(d.shelter>=0&&d.shelter<int(s.shelters.size()));assert(d.units>0&&d.units<=fleet[d.vehicle].capacity);used[d.vehicle]++;}for(size_t i=0;i<used.size();++i)assert(used[i]<=fleet[i].trips);for(size_t i=0;i<p.delivered.size();++i)assert(p.delivered[i]<=s.shelters[i].demand);}
 auto blocked=s;blocked.roads.clear();blocked.roads={{0,1,2},{1,0,2}};auto p=planDeliveries(blocked,{{"T",100,3}},false);assert(p.delivered[1]==0&&p.delivered[2]==0&&p.delivered[3]==0);
 auto noStock=s;noStock.stock=0;assert(planDeliveries(noStock,fleet,true).totalDelivered==0);
 auto noVehicles=planDeliveries(s,{},false);assert(noVehicles.totalDelivered==0);
 auto stressPlan=planDeliveries(stress(),fleet,false);assert(stressPlan.totalDelivered<=750);
 bool threw=false;try{planDeliveries(s,{{"bad",0,1}},false);}catch(const std::invalid_argument&){threw=true;}assert(threw);
 threw=false;try{auto bad=s;bad.roads.push_back({0,999,1});planDeliveries(bad,fleet,false);}catch(const std::invalid_argument&){threw=true;}assert(threw);
 std::cout<<"Vehicle capacity, stock, unreachable shelters, shock, stress, invalid inputs passed\n";
}
