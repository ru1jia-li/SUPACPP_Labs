#include <iostream>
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


void print_data(const std::vector<std::pair<double,double>>& data, int N) {
    if (N > (int)data.size()) {
        std::cout << "Warning: N is larger than the number of data points. Printing first 5 lines." << std::endl;
        N = 5;
    }
    for (int i = 0; i < N; i++) {   
        std::cout << data[i].first << ", " << data[i].second << std::endl;   // print it
    }

}

int main() {
    std::vector<std::pair<double,double>> data = read_data("input2D_float.txt");

    int n_lines = data.size(); 
    int N;
    
    while (true) {
        // let user specify no. of lines to print. if enters a negative number, then repeat.
        std::cout << "Enter N, the number of lines to print:";
        std::cin >> N;
            
        if (N > 0) {
            break;
        }
        else {
            // repeat if input negative or invalud
            std::cout << "N needs to be positive." << std::endl;
        }
    }
    print_data(data, N);
  
    return 0; 
}