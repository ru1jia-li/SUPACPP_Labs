#include "CustomFunctions.h"
#include <iostream>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::pair<double,double>> read_data(std::string path) {
    std::vector<std::pair<double,double>> data;
    std::ifstream file(path);   

    if (!file.is_open()) {
        std::cout << "Could not open file" << std::endl;
        return {};
        //or can do exit(1)
    }

    // save file as vector of strings, count number of lines
    std::string line;  
    std::getline(file, line);  //skip header
    while (std::getline(file, line)) {
        std::stringstream ss(line); //stream the line the same way as if it were a file
        std::string xs, ys;
        std::getline(ss, xs, ',');         // text before the comma
        std::getline(ss, ys, ',');         // text after the comma
        data.push_back({std::stod(xs), std::stod(ys)});  // stod = string to double
    }
    file.close();
    return data;

}


std::vector<double> get_magnitudes(const std::vector<std::pair<double,double>>& data) {
    std::vector<double> mags;                
    for (const auto& point : data) {          
        double x = point.first;
        double y = point.second;

        mags.push_back(std::sqrt(x*x + y*y));  // add this point's magnitude
    }

    return mags;
}


std::string fit_line(const std::vector<std::pair<double,double>>& data,
                     const std::vector<std::pair<double,double>>& errors) {

    double N = data.size();      // number of data points

    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;


    for (const auto& point : data) {   // running totals
        double x = point.first;
        double y = point.second;
        sum_x  += x;
        sum_y  += y;
        sum_xy += x * y;
        sum_x2 += x * x;
    }

    double denom = N * sum_x2 - sum_x * sum_x;
    double p = (N * sum_xy - sum_x * sum_y) / denom;
    double q = (sum_x2 * sum_y - sum_xy * sum_x) / denom;


    //Chi_squared
    double chi2 = 0;

    for (int i = 0; i < (int)data.size(); i++) {

        double x = data[i].first;
        double y = data[i].second;

        double expected = p * x + q;          // E_i: value on the fitted line
        double sigma = errors[i].second;      // sigma_i: error on y
        chi2 += (y - expected) * (y - expected) / (sigma * sigma);

    }
    double chi2_ndof = chi2 / (N - 2);
    std::string result = "y = " + std::to_string(p) + "x + " + std::to_string(q)
                       + ", chi2/NDOF = " + std::to_string(chi2_ndof);
    print_results(result);
    std::ofstream outfile("fit_result.txt");
    outfile << result << std::endl;
    outfile.close();


    return result;
}

void print_results(const std::vector<std::pair<double,double>>& data, int N) {
    if (N > (int)data.size()) {
        std::cout << "Warning: N is larger than the number of data points. Printing first 5 lines." << std::endl;
        N = 5;
    }
    for (int i = 0; i < N; i++) {
        std::cout << data[i].first << ", " << data[i].second << std::endl;
    }
}


void print_results(const std::vector<double>& values) {
    for (int i = 0; i < (int)values.size(); i++) {
        std::cout << "Point " << i + 1 << ": " << values[i] << std::endl;
    }
}

void print_results(const std::string& text) {
    std::cout << text << std::endl;
}