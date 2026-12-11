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


std::vector<Datapoint> data = {

    {0.0, 0.0, 0.0, 0.0}, // Input 1, Input 2, Dummy Input 3, Target 0
    {0.0, 1.0, 0.0, 1.0}, // Target 1
    {1.0, 0.0, 0.0, 1.0}, // Target 1
    {1.0, 1.0, 0.0, 0.0}  // Target 0

};



class neuralnetwork
{
private:
    double b1 = .5;
    double b2 = .5;
    double b3 = .5;

    double w1 = 0.1, w2 = 0.4, w3 = -0.2; 
    double w4 = -0.3, w5 = 0.2, w6 = 0.5; 
    double w7 = 0.6, w8 = -0.1; 

public:
    double train(Datapoint data) {
        double h1_sum = (data.input * w1 + data.input2 * w2 + data.input3  * w3) + b1;
            double h1_guess = relu(h1_sum);
            



            double h2_sum = (data.input * w4 + data.input2 * w5 + data.input3 * w6) + b2;
            double h2_guess = relu(h2_sum);



            double h3_final = (h1_guess * w7 + h2_guess * w8) + b3;
            double guess = sigmoid(h3_final);

            

            double error = guess - data.target;
            double output_delta = error * (guess * (1.0 - guess));
            b3=b3-(output_delta*0.1*1.0);


            double h1_error = output_delta * w7;
            double h2_error = output_delta * w8;

            w7 = w7 - (output_delta * 0.1 * h1_guess);
            w8 = w8 - (output_delta * 0.1 * h2_guess);

            


            


            double relu_h1 = (h1_guess>0.0) ? 1.0 : 0.0;

            double relu_h2 = (h2_guess>0.0) ? 1.0 : 0.0;

            
            w1 = w1 - (h1_error * 0.1 * data.input * relu_h1);
            w2 = w2 - (h1_error * 0.1 * data.input2 * relu_h1);
            w3 = w3 - (h1_error * 0.1 * data.input3 * relu_h1);

            w4 = w4 - (h2_error * 0.1 * data.input * relu_h2);
            w5 = w5 - (h2_error * 0.1 * data.input2 * relu_h2);
            w6 = w6 - (h2_error * 0.1 * data.input3 * relu_h2);

            b1=b1-(h1_error * 0.1*1.0*relu_h1);
            b2=b2-(h2_error * 0.1*1.0*relu_h2);



    return guess;
    }

public:
        double predict(double new_input1, double new_input2, double new_input3) {
            double h1_sum = (new_input1 * w1 + new_input2 * w2 + new_input3  * w3) + b1;
            double h1_guess = relu(h1_sum);


            double h2_sum = (new_input1 * w4 + new_input2 * w5 + new_input3 * w6) + b2;
            double h2_guess = relu(h2_sum);


            double h3_final = (h1_guess * w7 + h2_guess * w8) + b3;
            double guess = sigmoid(h3_final);

        return guess;
        }


    
};




int main() 
{
    
        neuralnetwork my_net;





        for (int epoch = 0; epoch < 50000; ++epoch) {
            for (int i=0; i < data.size(); ++i) {
                double guess = my_net.train(data[i]);
                if (epoch%1000==0) {

                std::cout << "Epoch: " << epoch
                << " | data: " << i

                << " | Guess: " << guess
                
                << " | Target: " << data[i].target << std::endl;
            }


        


        }
        
    }

        std::cout << "0 XOR 0: " << my_net.predict(0.0, 0.0, 0.0) << "\n";
        std::cout << "0 XOR 1: " << my_net.predict(0.0, 1.0, 0.0) << "\n";
        std::cout << "1 XOR 0: " << my_net.predict(1.0, 0.0, 0.0) << "\n";
        std::cout << "1 XOR 1: " << my_net.predict(1.0, 1.0, 0.0) << "\n";
        
        
        double final_prediction = my_net.predict(0.8, 0.6, 0.3);

        std::cout << "Final guess: " << final_prediction << std::endl;

    


    return 0;
}
