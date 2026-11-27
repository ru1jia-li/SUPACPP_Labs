#include <iostream>
#include <fstream>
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


std::vector<std::string> read_and_print(std::string path) {
    std::ifstream file(path);   

    if (!file.is_open()) {
        std::cout << "Could not open file" << std::endl;
        return {};
        //or can do exit(1)
    }

    // save file as vector of strings, count number of lines
    std::vector<std::string> lines;  
    std::string line;

    while (std::getline(file, line)) {
        lines.push_back(line);        // add to the end, like lines.append(line)
    }

    return lines;

}