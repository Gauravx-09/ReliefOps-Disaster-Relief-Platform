#include "logistics.hpp"
#include <chrono>
#include <iostream>
#include <random>
using namespace relief;
template<class F> long long micros(F f){auto a=std::chrono::steady_clock::now();f();return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-a).count();}
int main(){std::mt19937 rng(2026);std::cout<<"category,algorithm,size,microseconds,correct_or_feasible,estimated_aux_bytes\n";
for(int n:{100,1000,10000,50000}){V base(n);for(auto &x:base)x=int(rng());V expected=base;std::sort(expected.begin(),expected.end());for(int method=0;method<2;method++){auto a=base;auto us=micros([&](){if(method==0)mergeSort(a);else quickSort(a,0,n-1);});std::cout<<"sort,"<<(method==0?"merge":"quick")<<","<<n<<","<<us<<","<<(a==expected)<<","<<(method==0?4LL*n:-1)<<"\n";}}
for(auto s:{normal(),shock(),stress()}){auto d=dijkstra(s.nodes,s.roads,0),b=bellmanFord(s.nodes,s.roads,0);for(int mode=0;mode<2;++mode){V out;auto us=micros([&](){out=mode?bellmanFord(s.nodes,s.roads,0):dijkstra(s.nodes,s.roads,0);});std::cout<<"route,"<<(mode?"bellman_ford":"dijkstra")<<","<<s.nodes<<","<<us<<","<<(out==d&&out==b)<<",-1\n";}for(int mode=0;mode<2;++mode){DeliveryPlan p;auto us=micros([&](){p=planDeliveries(s,defaultFleet(),mode);});bool valid=p.totalDelivered<=s.stock&&p.totalDelivered+p.unmet==std::accumulate(s.shelters.begin(),s.shelters.end(),0,[](int v,const Shelter&h){return v+h.demand;});std::cout<<"delivery,"<<(mode?"coverage_first":"priority")<<","<<s.shelters.size()<<","<<us<<","<<valid<<",-1\n";}}
}
