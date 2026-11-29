#pragma once
#include "simulator.hpp"
#include <fstream>
#include <sstream>
#include <climits>
#include <cctype>
namespace relief {
inline int csvInteger(const std::string& field){
 size_t start=field.find_first_not_of(" \t\r");
 if(start==std::string::npos)throw std::invalid_argument("Empty numeric CSV field");
 size_t end=field.find_last_not_of(" \t\r");
 std::string clean=field.substr(start,end-start+1);
 size_t used=0;long long number=std::stoll(clean,&used);
 if(used!=clean.size()||number<INT_MIN||number>INT_MAX)throw std::invalid_argument("Invalid integer CSV field");
 return static_cast<int>(number);
}
inline Scenario loadScenarioCSV(const std::string& folder){
 Scenario s{"Imported scenario",0,{}, {},0};std::ifstream shelters(folder+"/shelters.csv"),roads(folder+"/roads.csv");
 if(!shelters||!roads)throw std::runtime_error("Cannot open shelters.csv and roads.csv");
 std::string line;std::getline(shelters,line);int total=0;
 while(std::getline(shelters,line)){if(line.empty())continue;std::stringstream ss(line);std::string name,demand,priority;std::getline(ss,name,',');std::getline(ss,demand,',');std::getline(ss,priority,',');if(name.empty()||demand.empty()||priority.empty())throw std::invalid_argument("Invalid shelter CSV row");int d=csvInteger(demand),p=csvInteger(priority);if(d<0||p<1||p>10)throw std::invalid_argument("Invalid demand or priority");s.shelters.push_back({name,d,p});if(d>INT_MAX-total)throw std::invalid_argument("Total demand overflow");total+=d;if(s.shelters.size()>10000)throw std::invalid_argument("Too many shelters");}
 std::getline(roads,line);while(std::getline(roads,line)){if(line.empty())continue;std::stringstream ss(line);std::string u,v,w;std::getline(ss,u,',');std::getline(ss,v,',');std::getline(ss,w,',');if(u.empty()||v.empty()||w.empty())throw std::invalid_argument("Invalid road CSV row");int a=csvInteger(u),b=csvInteger(v),c=csvInteger(w);if(a<0||b<0||c<0||a>9999||b>9999)throw std::invalid_argument("Invalid road");s.roads.push_back({a,b,c});s.nodes=std::max(s.nodes,std::max(a,b)+1);}
 if(s.nodes==0)throw std::invalid_argument("Road graph is empty");if(s.shelters.size()+1>static_cast<size_t>(s.nodes))throw std::invalid_argument("Road graph must contain depot 0 and one node per shelter");s.stock=total/2;return s;
}
inline void saveReportCSV(const Scenario&s,const std::string& path){std::ofstream out(path);if(!out)throw std::runtime_error("Cannot write CSV");auto g=allocate(s,false),o=allocate(s,true);out<<"strategy,served,weighted_priority,unmet,min_coverage\n";for(auto entry:std::vector<std::pair<std::string,Result>>{{"priority_greedy",g},{"whole_shelter_exact_or_fallback",o}}){auto&r=entry.second;out<<entry.first<<","<<r.served<<","<<r.weighted<<","<<r.unmet<<","<<r.fairness<<"\n";}}
inline void saveReportJSON(const Scenario&s,const std::string&path){std::ofstream out(path);if(!out)throw std::runtime_error("Cannot write JSON");auto g=allocate(s,false),o=allocate(s,true);out<<"{\"stock\":"<<s.stock<<",\"shelter_count\":"<<s.shelters.size()<<",\"strategies\":[";bool first=true;for(auto r:{g,o}){if(!first)out<<",";first=false;out<<"{\"served\":"<<r.served<<",\"weighted\":"<<r.weighted<<",\"unmet\":"<<r.unmet<<",\"fairness\":"<<r.fairness<<"}";}out<<"]}\n";}
}
