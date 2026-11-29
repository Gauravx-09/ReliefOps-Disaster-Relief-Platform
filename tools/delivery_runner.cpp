#include "logistics.hpp"
#include <iostream>
int main(){for(auto s:{relief::normal(),relief::shock(),relief::stress()})std::cout<<relief::deliveryReport(s,relief::defaultFleet())<<"\n";}
