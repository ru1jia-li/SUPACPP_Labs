#include <vector>
#include <string>
#include <utility>

std::vector<std::pair<double,double>> read_data(std::string path);
std::vector<double> get_magnitudes(const std::vector<std::pair<double,double>>& data);
std::string fit_line(const std::vector<std::pair<double,double>>& data,
                     const std::vector<std::pair<double,double>>& errors);
                     
void print_results(const std::vector<std::pair<double,double>>& data, int N);  // (x, y) data, first N lines
void print_results(const std::vector<double>& values);                          // list of numbers, e.g. magnitudes
void print_results(const std::string& text);    
