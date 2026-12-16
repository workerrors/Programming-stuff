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

    std::vector<double> weights = {.1, .4, -0.2, -0.3, .2, .5};

    std::vector<double> hidden_weights = {.6, -0.1, .3, .9};

    std::vector<double> bias = {.5,.5 ,.5, .5};


public:
    double train(Datapoint data) {
        double h1_sum = (data.input * weights[0] + data.input2 * weights[1] + data.input3  * weights[2]) + bias[0];
            double h1_guess = relu(h1_sum);
            



            double h2_sum = (data.input * weights[3] + data.input2 * weights[4] + data.input3 * weights[5]) + bias[1];
            double h2_guess = relu(h2_sum);





            double score0 = (h1_guess * hidden_weights[0] + h2_guess * hidden_weights[1]) + bias[2];
            double score1 = (h1_guess * hidden_weights[2] + h2_guess * hidden_weights[3]) + bias[3];

            double exp0 = std::exp(score0);
            double exp1 = std::exp(score1);
            double sum_exp = exp0 + exp1;

            double prob0 = exp0 / sum_exp;
            double prob1 = exp1 / sum_exp;


            double target0 = (data.target == 0.0) ? 1.0 : 0.0;
            double target1 = (data.target == 1.0) ? 1.0 : 0.0;
            

            
            double output_delta0 = prob0 - target0;


            double output_delta1 = prob1 - target1;


            double h1_error = (output_delta0 * hidden_weights[0]) + (output_delta1 * hidden_weights[2]);
            double h2_error = (output_delta0 * hidden_weights[1]) + (output_delta1 * hidden_weights[3]);

            hidden_weights[0] = hidden_weights[0] - (output_delta0 * 0.1 * h1_guess);
            hidden_weights[1] = hidden_weights[1] - (output_delta0 * 0.1 * h2_guess);

            hidden_weights[2] = hidden_weights[2] - (output_delta1 * 0.1 * h1_guess);
            hidden_weights[3] = hidden_weights[3] - (output_delta1 * 0.1 * h2_guess);

            

            


            


            double relu_h1 = (h1_guess>0.0) ? 1.0 : 0.0;

            double relu_h2 = (h2_guess>0.0) ? 1.0 : 0.0;

            
            weights[0] = weights[0] - (h1_error * 0.1 * data.input * relu_h1);
            weights[1] = weights[1] - (h1_error * 0.1 * data.input2 * relu_h1);
            weights[2] = weights[2] - (h1_error * 0.1 * data.input3 * relu_h1);

            weights[3] = weights[3] - (h2_error * 0.1 * data.input * relu_h2);
            weights[4] = weights[4] - (h2_error * 0.1 * data.input2 * relu_h2);
            weights[5] = weights[5] - (h2_error * 0.1 * data.input3 * relu_h2);

            bias[0]=bias[0]-(h1_error * 0.1*1.0*relu_h1);
            bias[1]=bias[1]-(h2_error * 0.1*1.0*relu_h2);
            bias[2]=bias[2]-(output_delta0 * 0.1 * 1.0);
            bias[3]=bias[3]-(output_delta1 * 0.1 * 1.0);


    return prob1;
    }

public:
        double predict(double new_input1, double new_input2, double new_input3) {
            double h1_sum = (new_input1 * weights[0] + new_input2 * weights[1] + new_input3  * weights[2]) + bias[0];
            double h1_guess = relu(h1_sum);


            double h2_sum = (new_input1 * weights[3] + new_input2 * weights[4] + new_input3 * weights[5]) + bias[1];
            double h2_guess = relu(h2_sum);


            double score0 = (h1_guess * hidden_weights[0] + h2_guess * hidden_weights[1]) + bias[2];
            double score1 = (h1_guess * hidden_weights[2] + h2_guess * hidden_weights[3]) + bias[3];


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
