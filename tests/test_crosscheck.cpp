#include "logistics.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
using namespace relief;
static void require(bool b,const char*m){if(!b)throw std::runtime_error(m);}
int main(){
 std::mt19937 rng(137);for(int n=1;n<=75;n++)for(int trial=0;trial<8;trial++){
 V a(n);for(int &x:a)x=int(rng()%201)-100;
 V expected=a;std::sort(expected.begin(),expected.end());V m=a,q=a;mergeSort(m);quickSort(q,0,n-1);
 require(m==expected&&q==expected,"sort oracle");
 for(int target=-100;target<=100;target+=25){int x=binaryIter(expected,target),y=binaryRec(expected,target,0,n-1);require((x<0)==(y<0),"binary search agreement");if(x>=0)require(expected[x]==target,"binary search value");}
 int best=-100000000;for(int i=0;i<n;i++){int sum=0;for(int j=i;j<n;j++){sum+=a[j];best=std::max(best,sum);}}require(maxSubarray(a)==best,"maximum subarray brute-force oracle");
 }
 for(int trial=0;trial<100;trial++){
 int n=2+int(rng()%10);std::vector<Edge> edges;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&rng()%4==0)edges.push_back({i,j,int(rng()%20)});
 require(dijkstra(n,edges,0)==bellmanFord(n,edges,0),"shortest path agreement");
 }
 for(int trial=0;trial<80;trial++){
 int n=1+int(rng()%10),cap=int(rng()%40);V w(n),v(n);for(int i=0;i<n;i++){w[i]=1+int(rng()%10);v[i]=int(rng()%25);}int best=0;
 for(int mask=0;mask<(1<<n);mask++){int weight=0,value=0;for(int i=0;i<n;i++)if(mask&(1<<i)){weight+=w[i];value+=v[i];}if(weight<=cap)best=std::max(best,value);}
 require(knapsack(w,v,cap)==best,"knapsack brute-force oracle");
 for(int mode=0;mode<3;mode++)require(branchBoundKnapsack(w,v,cap,mode)==best,"branch bound brute-force oracle");
 }
 for(int trial=0;trial<150;trial++){
 std::string text,pattern;for(int i=0;i<35;i++)text+=char('A'+rng()%4);for(int i=0;i<1+int(rng()%9);i++)pattern+=char('A'+rng()%4);
 auto oracle=naiveMatch(text,pattern);require(rabinKarp(text,pattern)==oracle,"Rabin-Karp oracle");require(kmp(text,pattern)==oracle,"KMP oracle");require(finiteAutomatonMatch(text,pattern)==oracle,"automaton oracle");
 }
 auto s=normal();auto fleet=defaultFleet();for(bool fair:{false,true}){auto p=planDeliveries(s,fleet,fair);int total=0;for(size_t i=0;i<p.delivered.size();i++){require(p.delivered[i]>=0&&p.delivered[i]<=s.shelters[i].demand,"demand cap");total+=p.delivered[i];}require(total==p.totalDelivered&&total<=s.stock,"stock conservation");}
 std::cout<<"Cross-checks passed: sorting, search, subarray, routing, knapsack, branch-bound, text search, logistics\n";
}
