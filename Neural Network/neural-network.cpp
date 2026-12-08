#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>


double sigmoid (double x) {
    return 1.0 / (1.0+std::exp(-x));
}


double relu(double y) {
    return std::max(0.0, y);
}



struct Datapoint {
        double input;
        double input2;
        double input3;
        double target;
    };



double train_network(Datapoint data, double &w1, double &w2, double &w3, double &w4, double &w5, double &w6, double &w7, double &w8, double &b1, double &b2, double &b3) {

    double h1_sum = (data.input * w1 + data.input2 * w2 + data.input3  * w3) + b1;
            double h1_guess = relu(h1_sum);
            



            double h2_sum = (data.input * w4 + data.input2 * w5 + data.input3 * w6) + b2;
            double h2_guess = relu(h2_sum);



            double h3_final = (h1_guess * w7 + h2_guess * w8) + b3;
            double guess = sigmoid(h3_final);

            

            double error = guess - data.target;
            double output_delta = error * (guess * (1.0 - guess));
            b3=b3-(output_delta*0.01*1.0);


            double h1_error = output_delta * w7;
            double h2_error = output_delta * w8;

            w7 = w7 - (output_delta * 0.01 * h1_guess);
            w8 = w8 - (output_delta * 0.01 * h2_guess);

            


            


            double relu_h1 = (h1_guess>0.0) ? 1.0 : 0.0;

            double relu_h2 = (h2_guess>0.0) ? 1.0 : 0.0;

            
            w1 = w1 - (h1_error * 0.01 * data.input * relu_h1);
            w2 = w2 - (h1_error * 0.01 * data.input2 * relu_h1);
            w3 = w3 - (h1_error * 0.01 * data.input3 * relu_h1);

            w4 = w4 - (h2_error * 0.01 * data.input * relu_h2);
            w5 = w5 - (h2_error * 0.01 * data.input2 * relu_h2);
            w6 = w6 - (h2_error * 0.01 * data.input3 * relu_h2);

            b1=b1-(h1_error * 0.01*1.0*relu_h1);
            b2=b2-(h2_error * 0.01*1.0*relu_h2);



    return guess;
    
    

}



std::vector<Datapoint> data = {

    {.2, .6, .4, 1},
    {.5, .1, .9, 0 },

};


int main() 
{
    
    


    double b1 = .5;
    double b2 = .5;
    double b3 = .5;

    Datapoint data1 = { .2, .6, .4, 1 };
    Datapoint data2 = { .5, .1, .9, 0};


    double w1 = .3, w2 = .2, w3 = .8; // input 1
    double w4 = .1, w5 = .4, w6 = .9; // input 2
    double w7 = .7, w8 = .5; // input 3






        for (int epoch = 0; epoch < 10000; ++epoch) {
            for (int i=0; i < data.size(); ++i) {
                double guess = train_network(data[i], w1, w2, w3, w4, w5, w6, w7, w8, b1, b2, b3);
                
                if (epoch%1000==0) {

                std::cout << "Epoch: " << epoch
                << " | data: " << i

                << " | Guess: " << guess << " Target\n"
                
                << " | Target: " << data[i].target<< "\n";
            }


        


        }
        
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

