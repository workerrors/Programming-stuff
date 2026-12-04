#include <iostream>
#include <cmath>

double sigmoid (double x) {
    return 1.0 / (1.0+std::exp(-x));
}







int main() 
{
    
    double target = 1;

    double weight = .5;
    double weight2 = .5;
    double weight3 = .5;


    double input = 0.2;
    double input2 = 0.6;
    double input3 = 0.4;


    // squash guess
    for (int i = 0; i < 10000; ++i) {
        double weighted_sum = input * weight + input2 * weight2 + input3 * weight3;
        double guess = sigmoid(weighted_sum);
        double error = guess - target;

        // update weights with based on how big individual input data is
         weight = weight - (error * 0.001 * input * (guess * (1.0 - guess)));
         weight2 = weight2 - (error * 0.001 * input2 * (guess * (1.0 - guess)));
         weight3 = weight3 - (error * 0.001 * input3 * (guess * (1.0 - guess)));



        std::cout << "Guess: " << guess 
                  << "\tNew weight: " << weight 
                  << "\tNew weight: " << weight2
                  << "\tNew weight: " << weight3 << "\n";
    }

    double new_input = 0.8;
    double new_input2 = 0.3;
    double new_input3 = 0.7;

    double weighted_guess = new_input * weight + new_input2 * weight2 + new_input3 * weight3;
    double final_guess = sigmoid(weighted_guess);
    std::cout << "Final guess: " << final_guess << "\n";

    return 0;
}

