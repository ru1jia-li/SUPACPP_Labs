#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "FiniteFunctions.h"

int main(int argc, char **argv){

  // read one number per line
  std::vector<double> data;
  std::ifstream in(argv[1]);

  if (!in){
    std::cerr << "Cannot open " << argv[1] << std::endl;
    return 1;
  }
  
  double x;
  while (in >> x) 
    data.push_back(x);
    
  std::cout << "Read " << data.size() << " points" << std::endl;

  // range wide enough to cover the data
  FiniteFunction f(-10.0, 10.0, "DefaultFunction");
  f.printInfo();
  f.plotFunction();          // default function f(x) = 1/(1+x^2)
  f.plotData(data, 50, true);
  return 0;                  
}