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
    // not infected
    {0.1, 0.2, 0.1, 0.0}, // fever
    {0.2, 0.1, 0.2, 0.0}, // heart rate
    {0.0, 0.3, 0.1, 0.0}, // bloodcell count

    // infected
    {0.9, 0.8, 0.9, 1.0}, // fever
    {0.8, 0.9, 0.8, 1.0}, // heart rate
    {1.0, 0.7, 0.9, 1.0} // bloodcell count


};



class neuralnetwork
{
private:
    double b1 = .5;
    double b2 = .5;
    double b3 = .5;
    double b4 = .5;

    double w1 = 0.1, w2 = 0.4, w3 = -0.2; 
    double w4 = -0.3, w5 = 0.2, w6 = 0.5; 
    double w7 = 0.6, w8 = -0.1; 
    double w9 = 0.3, w10 = 0.9;

public:
    double train(Datapoint data) {
        double h1_sum = (data.input * w1 + data.input2 * w2 + data.input3  * w3) + b1;
            double h1_guess = relu(h1_sum);
            



            double h2_sum = (data.input * w4 + data.input2 * w5 + data.input3 * w6) + b2;
            double h2_guess = relu(h2_sum);





            double score0 = (h1_guess * w7 + h2_guess * w8) + b3;
            double score1 = (h1_guess * w9 + h2_guess * w10) + b4;

            double exp0 = std::exp(score0);
            double exp1 = std::exp(score1);
            double sum_exp = exp0 + exp1;

            double prob0 = exp0 / sum_exp;
            double prob1 = exp1 / sum_exp;


            double target0 = (data.target == 0.0) ? 1.0 : 0.0;
            double target1 = (data.target == 1.0) ? 1.0 : 0.0;
            

            
            double output_delta0 = prob0 - target0;


            double output_delta1 = prob1 - target1;


            double h1_error = (output_delta0 * w7) + (output_delta1 * w9);
            double h2_error = (output_delta0 * w8) + (output_delta1 * w10);

            w7 = w7 - (output_delta0 * 0.1 * h1_guess);
            w8 = w8 - (output_delta0 * 0.1 * h2_guess);

            w9 = w9 - (output_delta1 * 0.1 * h1_guess);
            w10 = w10 - (output_delta1 * 0.1 * h2_guess);

            

            


            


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
            b3=b3-(output_delta0 * 0.1 * 1.0);
            b4=b4-(output_delta1 * 0.1 * 1.0);


    return prob1;
    }

public:
        double predict(double new_input1, double new_input2, double new_input3) {
            double h1_sum = (new_input1 * w1 + new_input2 * w2 + new_input3  * w3) + b1;
            double h1_guess = relu(h1_sum);


            double h2_sum = (new_input1 * w4 + new_input2 * w5 + new_input3 * w6) + b2;
            double h2_guess = relu(h2_sum);


            double score0 = (h1_guess * w7 + h2_guess * w8) + b3;
            double score1 = (h1_guess * w9 + h2_guess * w10) + b4;


            double exp0 = std::exp(score0);
            double exp1 = std::exp(score1);
            double sum_exp = exp0 + exp1;

            double prob0 = exp0 / sum_exp;
            double prob1 = exp1 / sum_exp;


            prob0 = exp0 / sum_exp;
            prob1 = exp1 / sum_exp;

        return prob1;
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

        double prob_infection = my_net.predict(f, hr, wbc);
        double prob_healthy = 1.0 - prob_infection;

        std::cout << "Health results: \n";
        std::cout << "Healthy: " << (prob_healthy * 100) << "%\n";
        std::cout << "Infection: " << (prob_infection * 100) << "%\n\n";




    }

        

    return 0;
}
