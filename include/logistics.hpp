#pragma once
#include "simulator.hpp"
#include <limits>
#include <queue>
#include <tuple>
#include <numeric>
namespace relief {
struct Vehicle {std::string name; int capacity; int trips;};
struct Delivery {int vehicle; int shelter; int units; long long travelCost;};
struct DeliveryPlan {std::vector<Delivery> deliveries; V delivered; int totalDelivered=0; long long travelCost=0; int unmet=0; double minimumCoverage=1; std::string note;};
inline V shortestRoutes(const Scenario& s,int source=0){
 if(s.nodes<1||source<0||source>=s.nodes)throw std::invalid_argument("invalid graph/source");
 for(auto e:s.roads)if(e.u<0||e.v<0||e.u>=s.nodes||e.v>=s.nodes||e.w<0)throw std::invalid_argument("invalid road endpoint or cost");
 return dijkstra(s.nodes,s.roads,source);
}
// Shelter i maps to road node i+1. This explicit mapping avoids silently treating an unreachable shelter as reachable.
inline DeliveryPlan planDeliveries(const Scenario&s,const std::vector<Vehicle>&fleet,bool fair){
 if(s.stock<0)throw std::invalid_argument("negative stock");
 auto dist=shortestRoutes(s);
 if(s.shelters.size()+1>static_cast<size_t>(s.nodes))throw std::invalid_argument("each shelter requires a distinct graph node (i+1)");
 for(auto v:fleet)if(v.capacity<=0||v.trips<0||v.trips>10000)throw std::invalid_argument("invalid vehicle capacity/trips");
 DeliveryPlan p;p.delivered.assign(s.shelters.size(),0);
 for(auto h:s.shelters)if(h.demand<0||h.priority<1||h.priority>10)throw std::invalid_argument("invalid shelter demand/priority");
 std::vector<int> order(s.shelters.size());std::iota(order.begin(),order.end(),0);
 // Priority mode maximizes urgency first; fairness mode repeatedly serves the lowest coverage ratio.
 if(!fair)std::stable_sort(order.begin(),order.end(),[&](int a,int b){return s.shelters[a].priority>s.shelters[b].priority;});
 int stock=s.stock;
 for(size_t vi=0;vi<fleet.size();++vi){for(int trip=0;trip<fleet[vi].trips && stock>0;++trip){
  int selected=-1;
  if(fair){double minRatio=2;for(int i:order){auto h=s.shelters[i];if(h.demand==0||p.delivered[i]>=h.demand||dist[i+1]>=INF)continue;double ratio=double(p.delivered[i])/h.demand;if(ratio<minRatio-1e-12||(std::abs(ratio-minRatio)<1e-12&&(selected<0||h.priority>s.shelters[selected].priority))){minRatio=ratio;selected=i;}}}
  else for(int i:order)if(p.delivered[i]<s.shelters[i].demand&&dist[i+1]<INF){selected=i;break;}
  if(selected<0)break;
  int amount=std::min({fleet[vi].capacity,stock,s.shelters[selected].demand-p.delivered[selected]});
  if(fair){ // bounded equalization: allocate no more than one quarter of demand per trip where possible
   amount=std::min(amount,std::max(1,(s.shelters[selected].demand+3)/4));
  }
  p.delivered[selected]+=amount;stock-=amount;p.totalDelivered+=amount;
  long long roundTrip=2LL*dist[selected+1];p.travelCost+=roundTrip;p.deliveries.push_back({int(vi),selected,amount,roundTrip});
 }}
 int positive=0;for(size_t i=0;i<s.shelters.size();++i){auto d=s.shelters[i].demand;p.unmet+=d-p.delivered[i];if(d){positive++;p.minimumCoverage=std::min(p.minimumCoverage,double(p.delivered[i])/d);}}
 p.note="One depot (node 0); shelter i at node i+1; round trips; one shelter per trip; vehicle trip limits; nonnegative road costs. Travel cost is distance, not fuel or a hard budget. Road throughput capacities and time windows are not modeled.";
 return p;
}
inline std::string deliveryReport(const Scenario&s,const std::vector<Vehicle>&fleet){
 auto urgent=planDeliveries(s,fleet,false),fair=planDeliveries(s,fleet,true);
 std::ostringstream o;o<<"VEHICLE DELIVERY COMPARISON: "<<s.name<<"\n";
 o<<"Fleet:";for(auto v:fleet)o<<" "<<v.name<<"("<<v.capacity<<" units x "<<v.trips<<" trips)";
 o<<"\nStrategy         Delivered    Unmet    Min coverage    Round-trip distance\n";
 auto row=[&](const char*name,const DeliveryPlan&p){o<<std::left<<std::setw(18)<<name<<std::right<<std::setw(8)<<p.totalDelivered<<std::setw(9)<<p.unmet<<std::setw(16)<<std::fixed<<std::setprecision(1)<<100*p.minimumCoverage<<"%"<<std::setw(18)<<p.travelCost<<"\n";};
 row("Priority",urgent);row("Coverage-first",fair);
 o<<"\nPriority trip manifest:\n";for(auto d:urgent.deliveries)o<<fleet[d.vehicle].name<<" -> "<<s.shelters[d.shelter].name<<" : "<<d.units<<" units, round-trip distance "<<d.travelCost<<"\n";
 o<<"\nMODEL LIMITS: "<<urgent.note<<"\n";return o.str();
}
inline std::vector<Vehicle> defaultFleet(){return {{"Truck A",8,3},{"Truck B",6,3},{"Van C",4,4}};}
}
