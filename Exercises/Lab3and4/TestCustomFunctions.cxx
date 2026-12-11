#include <iostream>
#include <fstream>
#include <vector>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"

int main(int argc, char **argv){

  std::vector<double> data;
  std::ifstream in(argv[1]);
  if (!in){
    std::cerr << "Cannot open " << argv[1] << std::endl;
    return 1;
  }

  double x;


  while (in >> x) data.push_back(x);
  std::cout << "Read " << data.size() << " points" << std::endl;


  
  double mu = 1.0, sigma = 2.0; //normal
  double x0 = 1.0, gamma = 1.9; //cauchy lorentz
  double xbar = 1.0, sigma_cb = 2.0, alpha = 1.5, nCB = 3.0; //crystal ball


  //create objects
  NormalFunction fNormal(-10.0, 10.0, "Normal", mu, sigma);
  CauchyLorentzFunction fCauchy(-10.0, 10.0, "CauchyLorentz", x0, gamma);
  CrystalBallFunction fCB(-10.0, 10.0, "CrystalBall", xbar, sigma_cb, alpha, nCB);


  fNormal.integral(10000);
  fNormal.printInfo();
  fNormal.plotFunction();
  fNormal.plotData(data, 50, true);


  fCauchy.integral(10000);
  fCauchy.printInfo();
  fCauchy.plotFunction();
  fCauchy.plotData(data, 50, true);

  std::vector<double> samples = fCauchy.metropolisSample(100000, 4.0);
  fCauchy.plotData(samples, 50, false);

  fCB.integral(10000);
  fCB.printInfo();
  fCB.plotFunction();
  fCB.plotData(data, 50, true);

  return 0;
}