#ifdef NDEBUG
#undef NDEBUG
#endif
#include "scenario_io.hpp"
#include <cassert>
#include <random>
#include <filesystem>
#include <iostream>
using namespace relief;
int main(){std::mt19937 rng(2026);for(int n=1;n<=80;n++)for(int trial=0;trial<30;trial++){V a(n);for(auto &x:a)x=int(rng()%201)-100;V sorted=a;std::sort(sorted.begin(),sorted.end());auto m=a,q=a;mergeSort(m);quickSort(q,0,n-1);assert(m==sorted&&q==sorted);for(int x:{-101,0,101}){int idx=binaryIter(sorted,x);assert((idx<0)==(std::find(sorted.begin(),sorted.end(),x)==sorted.end()));if(idx>=0)assert(sorted[idx]==x);}}for(int n=1;n<=10;n++)for(int trial=0;trial<40;trial++){Scenario s{"oracle",int(rng()%35),{},{{0,1,1}},2};for(int i=0;i<n;i++)s.shelters.push_back({"S",1+int(rng()%12),1+int(rng()%5)});auto exact=allocate(s,true),greedy=allocateWholeGreedy(s);assert(exact.weighted>=greedy.weighted);int best=0;for(int mask=0;mask<(1<<n);mask++){int w=0,v=0;for(int i=0;i<n;i++)if(mask&(1<<i)){w+=s.shelters[i].demand;v+=s.shelters[i].demand*s.shelters[i].priority;}if(w<=s.stock)best=std::max(best,v);}assert(exact.weighted==best);}for(int n=2;n<=18;n++){std::vector<Edge> edges;for(int u=0;u<n;u++)for(int v=0;v<n;v++)if(u!=v&&rng()%3==0)edges.push_back({u,v,int(rng()%15)});assert(dijkstra(n,edges,0)==bellmanFord(n,edges,0));}auto folder=std::filesystem::temp_directory_path()/"reliefops_test_io";std::filesystem::create_directories(folder);{std::ofstream a(folder/"shelters.csv"),b(folder/"roads.csv");a<<"name,demand,priority\nClinic,10,5\nCamp,7,3\n";b<<"from,to,travel_cost\n0,1,4\n1,2,3\n";}auto s=loadScenarioCSV(folder.string());assert(s.shelters.size()==2&&s.nodes==3);saveReportCSV(s,(folder/"out.csv").string());saveReportJSON(s,(folder/"out.json").string());assert(std::filesystem::file_size(folder/"out.csv")>30);assert(std::filesystem::file_size(folder/"out.json")>30);std::filesystem::remove_all(folder);std::cout<<"Extended randomized/oracle/IO tests passed\n";}
