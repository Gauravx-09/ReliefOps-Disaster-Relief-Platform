#include "route_planning.hpp"
#include <stdexcept>
#include <iostream>
using namespace relief;
void check(bool ok){if(!ok)throw std::runtime_error("route test failure");}
int main(){
 auto s=normal();
 for(int k=0;k<=4;k++){
  auto a=optimizeVisitRoute(s,k,false),b=optimizeVisitRoute(s,k,true);
  check(a.feasible&&b.feasible);check(b.distance<=a.distance);
  check(b.nodes.front()==0&&b.nodes.back()==0);
  check(b.nodes.size()==size_t(k+2-(k==0)));
 }
 auto isolated=normal();isolated.roads.clear();check(!optimizeVisitRoute(isolated,2,true).feasible);
 bool threw=false;try{optimizeVisitRoute(s,13,true);}catch(const std::invalid_argument&){threw=true;}check(threw);
 auto asymmetric=normal();asymmetric.roads={{0,1,2},{1,2,3},{2,0,4}};check(optimizeVisitRoute(asymmetric,2,true).distance==9);
 std::cout<<"route planning tests passed\n";
}
