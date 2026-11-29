#include "simulator.hpp"
#include <iostream>
int main(int argc,char**argv){try{std::string mode=argc>1?argv[1]:"normal";auto s=mode=="shock"?relief::shock():mode=="stress"?relief::stress():relief::normal();std::cout<<relief::report(s);return 0;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
