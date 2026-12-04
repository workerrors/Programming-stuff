#include <iostream>


int main() 
{
    
    double target = 10000;

    double weight = 6441.94;
    double weight2 = 2577.08;
    double weight3 = 3865.87;


    double input = 5;
    double input2 = 2;
    double input3 = 3;



    for (int i = 0; i < 10000; ++i) {
        double guess = input * weight + input2 * weight2 + input3 * weight3;
        double error = guess - target;

         weight = weight - (error * 0.001 * input);
         weight2 = weight2 - (error * 0.001 * input2);
         weight3 = weight3 - (error * 0.001 * input3);



        std::cout << "Guess: " << guess 
                  << "\tNew weight: " << weight 
                  << "\tNew weight: " << weight2
                  << "\tNew weight: " << weight3 << "\n";
    }

    double new_input = 9;
    double new_input2 = 2;
    double new_input3 = 7;

    double new_guess = new_input * weight + new_input2 * weight2 + new_input3 * weight3;
    std::cout << "Final guess: " << new_guess << "\n";

    return 0;
}
