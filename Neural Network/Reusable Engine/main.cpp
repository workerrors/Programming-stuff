#include "neuralhead.hpp"
#include <iostream>
#include <vector>


std::vector<Datapoint> data = {
    { {0.1, 0.2, 0.1}, 0.0 },
    { {0.2, 0.1, 0.2}, 0.0 },
    { {0.0, 0.3, 0.1}, 0.0 },
    { {0.9, 0.8, 0.9}, 1.0 },
    { {0.8, 0.9, 0.8}, 1.0 },
    { {1.0, 0.7, 0.9}, 1.0 }
};



int main() 
{
    
        neuralnetwork my_digit(3, 2, 2);





        for (int epoch = 0; epoch < 50000; ++epoch) {
            for (int i=0; i < data.size(); ++i) {
                double guess = my_digit.train(data[i]);
                if (epoch%1000==0) {

                std::cout << "Epoch: " << epoch
                << " | data: " << i

                << " | Guess: " << guess
                
                << " | Target: " << data[i].target << std::endl;
            }


        


        }
        
    }
    std::cout << "Medical Diagnosis" << "\n";
    double f, hr, wbc;

    while (true) {
        std::cout << "Enter fever (0-1): ";
        std::cin >> f;
            
        
        std::cout << "Enter heart rate (0-1): ";
        std::cin >> hr;
        
        std::cout << "Enter bloodcell count (0-1): ";
        std::cin >> wbc;


    
        if (std::cin.fail()) {
            std::cout << "Invalid input! Please use a period (.) for decimals.\n";
            std::cin.clear(); 
            std::cin.ignore(10000, '\n'); 
            continue; 
        }

        double prob_infection = my_digit.predict({f, hr, wbc});
        double prob_healthy = 1.0 - prob_infection;

        std::cout << "Health results: \n";
        std::cout << "Healthy: " << (prob_healthy * 100) << "%\n";
        std::cout << "Infection: " << (prob_infection * 100) << "%\n\n";




    }

        

    return 0;
}
