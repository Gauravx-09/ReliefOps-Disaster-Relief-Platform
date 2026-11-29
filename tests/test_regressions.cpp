#include "scenario_io.hpp"
#include "logistics.hpp"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <iostream>
using namespace relief;
static void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
template<class F> static void mustThrow(F f){bool threw=false;try{f();}catch(const std::exception&){threw=true;}require(threw,"Expected validation exception");}
int main(){
 namespace fs=std::filesystem;
 auto dir=fs::temp_directory_path()/"reliefops_csv_regression";fs::create_directories(dir);
 auto write=[&](const char* name,const std::string& body){std::ofstream out(dir/name);require(bool(out),"Cannot create fixture");out<<body;};
 write("shelters.csv","name,demand,priority\nA,8,5\nB,4,2\n");
 write("roads.csv","from,to,cost\n0,1,4\n1,0,4\n0,2,6\n2,0,6\n");
 auto s=loadScenarioCSV(dir.string());require(s.shelters.size()==2&&s.nodes==3&&s.stock==6,"CSV happy path");
 auto plan=planDeliveries(s,{{"Truck",4,2}},false);require(plan.totalDelivered<=s.stock,"Stock invariant");
 for(auto d:plan.deliveries)require(d.travelCost>=0,"Roundtrip must not overflow");
 write("shelters.csv","name,demand,priority\nA,8abc,5\n");mustThrow([&]{loadScenarioCSV(dir.string());});
 write("shelters.csv","name,demand,priority\nA,8,5\nB,4,2\nC,3,3\n");mustThrow([&]{loadScenarioCSV(dir.string());});
 write("shelters.csv","name,demand,priority\nA,2147483647,5\nB,1,2\n");mustThrow([&]{loadScenarioCSV(dir.string());});
 write("shelters.csv","name,demand,priority\nA,8,5\nB,4,2\n");
 write("roads.csv","from,to,cost\n0,1,4junk\n0,2,3\n");mustThrow([&]{loadScenarioCSV(dir.string());});
 auto big=normal();big.roads={{0,1,60000000},{1,0,60000000}};
 auto p=planDeliveries(big,{{"Truck",10,1}},false);
 require(p.deliveries.size()==1&&p.deliveries[0].travelCost==120000000LL,"Large roundtrip distance");
 fs::remove_all(dir);
 std::cout<<"CSV validation, node mapping, overflow and delivery regressions passed\n";
}
