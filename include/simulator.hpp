#pragma once
#include "algorithms.hpp"
#include <sstream>
#include <iomanip>
namespace relief {
struct Shelter{std::string name;int demand,priority;};
struct Scenario{std::string name;int stock;std::vector<Shelter> shelters;std::vector<Edge> roads;int nodes;};
struct Result{int served=0,weighted=0,unmet=0;double fairness=0;V allocations;};
inline Result allocate(const Scenario&s,bool optimal){if(s.stock<0)throw std::invalid_argument("stock");int n=s.shelters.size();Result r;r.allocations.assign(n,0);V weights,values;for(auto&h:s.shelters){if(h.demand<0||h.priority<1)throw std::invalid_argument("shelter");weights.push_back(h.demand);values.push_back(h.demand*h.priority);}if(optimal&&s.stock<=5000&&n<=22){int masks=1<<n;int best=-1,bestMask=0;for(int mask=0;mask<masks;mask++){int w=0,v=0;for(int i=0;i<n;i++)if(mask&(1<<i)){w+=weights[i];v+=values[i];}if(w<=s.stock&&v>best){best=v;bestMask=mask;}}for(int i=0;i<n;i++)if(bestMask&(1<<i))r.allocations[i]=weights[i];}else{V ids(n);std::iota(ids.begin(),ids.end(),0);std::stable_sort(ids.begin(),ids.end(),[&](int a,int b){return s.shelters[a].priority>s.shelters[b].priority;});int left=s.stock;for(int i:ids){r.allocations[i]=std::min(left,weights[i]);left-=r.allocations[i];}}double minRatio=1;int positive=0;for(int i=0;i<n;i++){r.served+=r.allocations[i];r.weighted+=r.allocations[i]*s.shelters[i].priority;r.unmet+=weights[i]-r.allocations[i];if(weights[i]){positive++;minRatio=std::min(minRatio,double(r.allocations[i])/weights[i]);}}r.fairness=positive?minRatio:1;return r;}
inline Result allocateWholeGreedy(const Scenario&s){
 if(s.stock<0)throw std::invalid_argument("stock");
 Result r;r.allocations.assign(s.shelters.size(),0);V ids(s.shelters.size());std::iota(ids.begin(),ids.end(),0);
 for(auto h:s.shelters)if(h.demand<0||h.priority<1)throw std::invalid_argument("shelter");
 std::stable_sort(ids.begin(),ids.end(),[&](int a,int b){return s.shelters[a].priority>s.shelters[b].priority;});
 int left=s.stock;for(int i:ids){auto h=s.shelters[i];if(h.demand<=left){r.allocations[i]=h.demand;left-=h.demand;}}
 double coverage=1;int count=0;for(size_t i=0;i<s.shelters.size();++i){auto h=s.shelters[i];r.served+=r.allocations[i];r.weighted+=r.allocations[i]*h.priority;r.unmet+=h.demand-r.allocations[i];if(h.demand){++count;coverage=std::min(coverage,double(r.allocations[i])/h.demand);}}
 r.fairness=count?coverage:1;return r;
}
inline Scenario normal(){return {"Normal operations",24,{{"North Shelter",10,5},{"River Camp",8,4},{"Hill Shelter",12,3},{"Central Clinic",6,5}},{{0,1,4},{1,0,4},{0,2,7},{2,0,7},{1,3,3},{3,1,3},{2,3,2},{3,2,2},{3,4,5},{4,3,5},{2,4,8},{4,2,8}},5};}
inline Scenario shock(){auto s=normal();s.name="Capacity shock / blocked road";s.stock=15;s.roads.erase(std::remove_if(s.roads.begin(),s.roads.end(),[](Edge e){return (e.u==1&&e.v==3)||(e.u==3&&e.v==1);}),s.roads.end());return s;}
inline Scenario stress(){Scenario s{"Large data stress",750,{}, {},101};for(int i=0;i<100;i++)s.shelters.push_back({"Shelter "+std::to_string(i+1),5+(i*17)%24,1+i%5});for(int i=0;i<100;i++){s.roads.push_back({i,i+1,1+i%9});s.roads.push_back({i+1,i,1+i%9});}for(int i=0;i<180;i++){int u=(i*13+7)%101,v=(i*19+11)%101;if(u!=v)s.roads.push_back({u,v,2+i%15});}return s;}
inline std::string report(const Scenario&s){auto g=allocate(s,false),o=allocate(s,true),wg=allocateWholeGreedy(s);auto d=dijkstra(s.nodes,s.roads,0),b=bellmanFord(s.nodes,s.roads,0);std::ostringstream out;out<<"SCENARIO: "<<s.name<<"\nShelters: "<<s.shelters.size()<<" | Stock: "<<s.stock<<" | Road arcs: "<<s.roads.size()<<"\n\n";out<<"Strategy                 Served    Weighted priority    Unmet    Min coverage\n";auto row=[&](std::string name,Result r){out<<std::left<<std::setw(25)<<name<<std::right<<std::setw(7)<<r.served<<std::setw(20)<<r.weighted<<std::setw(9)<<r.unmet<<std::setw(15)<<std::fixed<<std::setprecision(2)<<r.fairness*100<<"%\n";};row("Partial priority greedy",g);row("Whole-shelter greedy",wg);row("Exact 0/1 / fallback",o);out<<"\nShortest routes from depot node 0:\n";for(int i=0;i<s.nodes;i++)out<<"Node "<<i<<": Dijkstra="<<(d[i]==INF?-1:d[i])<<", Bellman-Ford="<<(b[i]==INF?-1:b[i])<<"\n";out<<"\nNOTE: Exact 0/1 assigns complete shelter demands; greedy permits partial fulfillment. Compare whole-shelter greedy vs exact on small scenarios (same objective and constraints). Partial priority greedy is a different feasible model. For stress, exact uses documented partial-greedy fallback; it is NOT an exact result.\n";return out.str();}
}
