#include <vector>
#include <string>
#include <utility>

std::vector<std::pair<double,double>> read_data(std::string path);
void print_data(const std::vector<std::pair<double,double>>& data, int N);
std::vector<double> get_magnitudes(const std::vector<std::pair<double,double>>& data);
void print_magnitudes(const std::vector<double>& mags);
std::string fit_line(const std::vector<std::pair<double,double>>& data);
