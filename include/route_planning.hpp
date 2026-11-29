#pragma once
#include "logistics.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <sstream>
namespace relief {
struct RoutePlan {std::vector<int> nodes; long long distance=0; bool feasible=false;};
// Small-instance route optimization: visit the first k shelters and return to depot.
// Road distances are shortest-path distances, so intermediate transit nodes are allowed.
inline RoutePlan optimizeVisitRoute(const Scenario& s,int k,bool exact){
 if(k<0||k>12||k>int(s.shelters.size())||k+1>s.nodes)throw std::invalid_argument("visit count must be 0..min(12,shelters)");
 std::vector<std::vector<int>> d(k+1);
 for(int i=0;i<=k;i++)d[i]=shortestRoutes(s,i);
 RoutePlan out;out.nodes.push_back(0);
 if(k==0){out.feasible=true;return out;}
 auto valid=[&](int a,int b){return d[a][b]<INF;};
 if(!exact){
  std::vector<bool> used(k+1,false);int at=0;
  for(int step=0;step<k;step++){
   int best=-1;for(int j=1;j<=k;j++)if(!used[j]&&valid(at,j)&&(best<0||d[at][j]<d[at][best]))best=j;
   if(best<0)return out;
   out.distance+=d[at][best];out.nodes.push_back(best);used[best]=true;at=best;
  }
  if(!valid(at,0))return out;
  out.distance+=d[at][0];out.nodes.push_back(0);out.feasible=true;return out;
 }
 const long long big=std::numeric_limits<long long>::max()/8;
 int count=1<<k;
 std::vector<std::vector<long long>> dp(count,std::vector<long long>(k,big));
 std::vector<std::vector<int>> parent(count,std::vector<int>(k,-1));
 for(int j=0;j<k;j++)if(valid(0,j+1))dp[1<<j][j]=d[0][j+1];
 for(int mask=1;mask<count;mask++)for(int j=0;j<k;j++)if(mask&(1<<j)){
  int prev=mask^(1<<j);if(!prev)continue;
  for(int t=0;t<k;t++)if((prev&(1<<t))&&dp[prev][t]<big&&valid(t+1,j+1)){
   long long candidate=dp[prev][t]+d[t+1][j+1];
   if(candidate<dp[mask][j]){dp[mask][j]=candidate;parent[mask][j]=t;}
  }
 }
 int full=count-1,last=-1;long long best=big;
 for(int j=0;j<k;j++)if(dp[full][j]<big&&valid(j+1,0)&&dp[full][j]+d[j+1][0]<best){best=dp[full][j]+d[j+1][0];last=j;}
 if(last<0)return out;
 std::vector<int> reverse;int mask=full;
 while(last>=0){reverse.push_back(last+1);int before=parent[mask][last];mask^=1<<last;last=before;}
 std::reverse(reverse.begin(),reverse.end());out.nodes.insert(out.nodes.end(),reverse.begin(),reverse.end());out.nodes.push_back(0);out.distance=best;out.feasible=true;return out;
}
inline std::string routeComparison(const Scenario&s,int k){
 auto a=optimizeVisitRoute(s,k,false),b=optimizeVisitRoute(s,k,true);
 std::ostringstream o;o<<"BOUNDED ROUTE OPTIMIZATION: "<<s.name<<"\nVisit first "<<k<<" shelters, then return to depot.\n";
 auto write=[&](const char*label,const RoutePlan&p){o<<label<<": ";if(!p.feasible){o<<"No feasible round trip\n";return;}o<<"distance="<<p.distance<<" | route=";for(size_t i=0;i<p.nodes.size();i++)o<<(i?" -> ":"")<<p.nodes[i];o<<"\n";};
 write("Nearest-neighbor heuristic",a);write("Held-Karp exact",b);
 o<<"\nShortest road paths connect consecutive stops; this is a small-instance TSP tour, NOT a capacitated vehicle-routing solution.\n";
 o<<"Held-Karp: O(k^2 2^k) time, O(k 2^k) space. Nearest neighbor: O(k^2) after shortest-path preprocessing.\n";
 return o.str();
}
}
