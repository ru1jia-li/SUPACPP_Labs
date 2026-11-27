#include <iostream>
#include "CustomFunctions.h"

int main() {
    std::vector<std::pair<double,double>> data = read_data("input2D_float.txt");

    bool running = true;
    while (running) {

        std::cout << "Choose an option:" << std::endl 
                    << "1: Print N lines of data" << std::endl 
                    << "2: Print magnitude of every data point" << std::endl 
                    << "3: Fit a straight line" << std::endl
                    << "4: Calculate x^y for every data point" << std::endl
                    << "5: Exit" << std::endl
                    << "Enter 1, 2, 3, 4 or 5: ";

        int choice;
        std::cin >> choice;

        switch (choice) {

            case 1: {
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
                break;
            }

            case 2: {
                // print out magnitudes of the whole data set
                std::vector<double> mags = get_magnitudes(data);
                print_results(mags);
                save_results(mags, "magnitudes.txt");
                break;
            }

            case 3: {
                // read the error on each data point, then fit a straight line using least squares
                // also calculates chi2/NDOF
                // prints the result  and saves to fit_result.txt
                std::vector<std::pair<double,double>> errors = read_data("error2D_float.txt");
                fit_line(data, errors);
                break;
            }

            case 4: {
                // calculate x^y for every data point using recursion, y rounded to nearest integer.

                std::vector<double> powers = get_powers(data);
                
                print_results(powers);
                save_results(powers, "powers.txt");
                break;
            }

            case 5:
                running = false;
                std::cout << "Exiting, Goodbye." << std::endl;
                break;

            default:
                std::cout << "Invalid choice." << std::endl;
        }

    }

    return 0; 
}