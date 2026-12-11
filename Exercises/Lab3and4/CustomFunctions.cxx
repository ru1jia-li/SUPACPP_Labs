#include <cmath>
#include <iostream>
#include "CustomFunctions.h"

const double PI = 3.14159265358979323846;

NormalFunction::NormalFunction(double range_min, double range_max, std::string outfile,
                               double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile), m_mu(mu), m_sigma(sigma) {}

double NormalFunction::callFunction(double x){
  double z = (x - m_mu)/m_sigma;
  return std::exp(-0.5*z*z)/(m_sigma*std::sqrt(2.0*PI));
}

void NormalFunction::printInfo(){
  std::cout << "---- Normal ----" << std::endl;
  FiniteFunction::printInfo();
  std::cout << "mu: " << m_mu << ", sigma: " << m_sigma << std::endl;
}

CauchyLorentzFunction::CauchyLorentzFunction(double range_min, double range_max, std::string outfile,
                                             double x0, double gamma)
  : FiniteFunction(range_min, range_max, outfile), m_x0(x0), m_gamma(gamma) {}

double CauchyLorentzFunction::callFunction(double x){
  double z = (x - m_x0)/m_gamma;
  return 1.0/(PI*m_gamma*(1.0 + z*z));
}

void CauchyLorentzFunction::printInfo(){
  std::cout << "---- Cauchy-Lorentz ----" << std::endl;
  FiniteFunction::printInfo();
  std::cout << "x0: " << m_x0 << ", gamma: " << m_gamma << std::endl;
}

CrystalBallFunction::CrystalBallFunction(double range_min, double range_max, std::string outfile,
                                         double xbar, double sigma, double alpha, double n)
  : FiniteFunction(range_min, range_max, outfile),
    m_xbar(xbar), m_sigma(sigma), m_alpha(alpha), m_n(n) {
  setConstants();
}

void CrystalBallFunction::setConstants(){
  double a = std::fabs(m_alpha);
  m_A = std::pow(m_n/a, m_n)*std::exp(-0.5*a*a);
  m_B = m_n/a - a;
  double C = (m_n/a)*(1.0/(m_n - 1.0))*std::exp(-0.5*a*a);
  double D = std::sqrt(PI/2.0)*(1.0 + std::erf(a/std::sqrt(2.0)));
  m_N = 1.0/(m_sigma*(C + D));
}

double CrystalBallFunction::callFunction(double x){
  double t = (x - m_xbar)/m_sigma;
  if (t > -m_alpha) return m_N*std::exp(-0.5*t*t);
  return m_N*m_A*std::pow(m_B - t, -m_n);
}

void CrystalBallFunction::printInfo(){
  std::cout << "---- Crystal Ball ----" << std::endl;
  FiniteFunction::printInfo();
  std::cout << "xbar: " << m_xbar << ", sigma: " << m_sigma
            << ", alpha: " << m_alpha << ", n: " << m_n << std::endl;
}