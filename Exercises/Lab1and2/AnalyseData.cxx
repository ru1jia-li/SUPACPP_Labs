#include <iostream>
#include "CustomFunctions.h"

int main() {
    std::vector<std::pair<double,double>> data = read_data("input2D_float.txt");

    std::cout << "Choose an option:" << std::endl 
                << "1: Print N lines of data" << std::endl 
                << "2: Print magnitude of every data point" << std::endl 
                << "3: Fit a straight line" << std::endl
                << "Enter 1, 2 or 3: ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        int N;
    
        while (true) {
            // let user specify no. of lines to print. if enters a negative number, then repeat.
            std::cout << "Enter N, the number of lines to print: ";
            std::cin >> N;
                
            if (N > 0) {
                break;
            }
            else {
                // repeat if input negative or invalud
                std::cout << "N needs to be positive." << std::endl;
            }
        }
        print_results(data, N);

    } 
    
    else if (choice == 2) {

    std::vector<double> mags = get_magnitudes(data);
    print_results(mags);

    }

    else if (choice == 3) {
        std::vector<std::pair<double,double>> errors = read_data("error2D_float.txt");
        fit_line(data, errors);
    }

    else {
        std::cout << "Invalid choice." << std::endl;
    }

    return 0; 
}