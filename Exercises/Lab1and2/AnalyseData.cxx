#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main() {

    
    

    // let user specify no. of lines to print. if enters a negative number, then repeat.
    int N;
    int n_lines = lines.size();   


    while (true) {
        std::cout << "Enter N, the number of lines to print:";
        std::cin >> N;

        if (N > n_lines){
            std::cout << "N exceeds total number of lines. Will only print the first 5 lines." << std::endl;
            N = 5;
            break;
        }
        else if (N > 0) {
            break;
        }
        else {
            std::cout << "N needs to be positive and less than " <<  n_lines << "." << std::endl;
        }
    }
    

    for (int i = 0; i < N; i++) {   
        std::cout << lines[i]  << std::endl;   // print it
    }


    file.close();
    return 0; 
}


std::vector<std::pair<double,double>> read_and_print(std::string path) {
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

    return data;

}