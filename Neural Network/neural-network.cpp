#include <iostream>
#include <cmath>
#include <algorithm>


double sigmoid (double x) {
    return 1.0 / (1.0+std::exp(-x));
}


double relu(double y) {
    return std::max(0.0, y);
}



int main() 
{
    
    double target = 1;

    double weight = .5;
    double weight2 = .5;
    double weight3 = .5;


    double input = .2;
    double input2 = .6;
    double input3 = .4;



    double weight4 = .5;
    double weight5 = .2;


    double w1 = .5, w2 = .5, w3 = .5; // input 1
    double w4 = .5, w5 = .5, w6 = .5; // input 2
    double w7 = .5, w8 = .5; // input 3




    for (int i = 0; i < 10000; ++i) {

        double h1_sum = (input * w1 + input2 * w2 + input3  * w3);
        double h1_guess = relu(h1_sum);
        



        double h2_sum = (input * w4 + input2 * w5 + input3 * w6);
        double h2_guess = relu(h2_sum);



        double h3_final = (h1_guess * w7 + h2_guess * w8);
        double guess = sigmoid(h3_final);

        double error = guess - target;

        double output_delta = error * (guess * (1.0 - guess));


        /* update weights with based on how big individual input data is
         weight = weight - (error * 0.001 * input * (guess * (1.0 - guess)));
         weight2 = weight2 - (error * 0.001 * input2 * (guess * (1.0 - guess)));
         weight3 = weight3 - (error * 0.001 * input3 * (guess * (1.0 - guess))); */


         double h1_error = output_delta * w7;
         double h2_error = output_delta * w8;

         w7 = w7 - (output_delta * 0.001 * h1_guess);
         w8 = w8 - (output_delta * 0.001 * h2_guess);




        double relu_h1 = (h1_guess>0.0) ? 1.0 : 0.0;

        double relu_h2 = (h2_guess>0.0) ? 1.0 : 0.0;

        
        w1 = w1 - (h1_error * 0.001 * input * relu_h1);
        w2 = w2 - (h1_error * 0.001 * input2 * relu_h1);
        w3 = w3 - (h1_error * 0.001 * input3 * relu_h1);

        w4 = w4 - (h2_error * 0.001 * input * relu_h2);
        w5 = w5 - (h2_error * 0.001 * input2 * relu_h2);
        w6 = w6 - (h2_error * 0.001 * input3 * relu_h2);



        std::cout << "Guess: " << guess 
                  << "\tNew weight: " << w7 
                  << "\tNew weight: " << w8 << "\n"; 
                 

        
    }

    double new_input = .8;
    double new_input2 = .3;
    double new_input3 = .7;

    
    double n_h1 = relu(new_input * w1 + new_input2 * w2 + new_input3 * w3);
    double n_h2 = relu(new_input * w4 + new_input2 * w5 + new_input3 * w6);
    double final_guess = sigmoid(n_h1 * w7 + n_h2 * w8);

    std::cout << "Final guess: " << final_guess << "\n";

    return 0;
}
