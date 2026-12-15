#pragma once
#include <cmath>
#include <algorithm>
#include <vector>



inline double sigmoid (double x) {
    return 1.0 / (1.0+std::exp(-x));
}


inline double relu(double y) {
    return std::max(0.0, y);
}



struct Datapoint {
        std::vector<double> inputs;
        double target;
    };



class neuralnetwork
{
private:
    int inputs{};
    int hidden{};
    int output{};
    std::vector<std::vector<double>> h_w;
    std::vector<std::vector<double>> o_w;
    std::vector<double> b_h;
    std::vector<double> b_o;






    

public:
        neuralnetwork(int in, int hid, int out) {
            inputs = in;
            hidden = hid;
            output = out;
            h_w.assign(hid, std::vector<double>(in,0.5));
            b_h.assign(hid,.5);


            o_w.assign(out, std::vector<double>(hid, 0.5));
            b_o.assign(out, .5);

            
        }

        
        


        

        


public:
        double predict(std::vector<double> new_inputs) {
            std::vector<double> h_out(h_w.size());
            for (int j=0; j < h_w.size(); ++j) {
                double sum = b_h[j];
                    for (int i=0; i < new_inputs.size(); ++i) {
                    sum += new_inputs[i] * h_w[j][i];
                    
                    
            }
                h_out[j] = relu(sum);
            }

            std::vector<double> scores(o_w.size());
            for (int k=0; k < o_w.size(); ++k) {
                double sum = b_o[k];
                    for (int j=0; j < h_out.size(); ++j) {
                    sum += h_out[j] * o_w[k][j];
                    
                    }
                    scores[k] = sum;
                }



                std::vector<double> exp_scores(scores.size());
                std::vector<double> probs(scores.size());
                double sum_exp = 0.0;
                

                for (int k=0; k < o_w.size(); ++k) {
                exp_scores[k] = std::exp(scores[k]);
                sum_exp += exp_scores[k];
                }
                
               for (int k=0; k < o_w.size(); ++k) {
                probs[k] = exp_scores[k] / sum_exp;
               }

               return probs[1];
                
            }


        


public:
        double train(Datapoint data) {
            std::vector<double> h_out(h_w.size());
            for (int j=0; j < h_w.size(); ++j) {
                double sum = b_h[j];
                    for (int i=0; i < data.inputs.size(); ++i) {
                    sum += data.inputs[i] * h_w[j][i];
                    }

                    h_out[j] = relu(sum);
                }


                std::vector<double> scores(o_w.size());
                for (int k=0; k < o_w.size(); ++k) {
                double sum = b_o[k];
                    for (int j=0; j < h_out.size(); ++j) {
                    sum += h_out[j] * o_w[k][j];
                    
                    }
                    scores[k] = sum;
                }


                std::vector<double> exp_scores(scores.size());
                std::vector<double> probs(scores.size());
                double sum_exp = 0.0;
                

                for (int k=0; k < o_w.size(); ++k) {
                exp_scores[k] = std::exp(scores[k]);
                sum_exp += exp_scores[k];
                }
                
               for (int k=0; k < o_w.size(); ++k) {
                probs[k] = exp_scores[k] / sum_exp;
               }
                
            


                        
            double lr = 0.1;

            
            std::vector<double> out_delta(output);
            for (int k = 0; k < output; ++k) {
                double target_k = (k == (int)data.target) ? 1.0 : 0.0;
                out_delta[k] = probs[k] - target_k;
            }

            
            std::vector<double> hid_delta(hidden);
            for (int j = 0; j < hidden; ++j) {
                double blame = 0.0;
                for (int k = 0; k < output; ++k) {
                    blame += out_delta[k] * o_w[k][j];
                }
                double relu_deriv = (h_out[j] > 0.0) ? 1.0 : 0.0;
                hid_delta[j] = blame * relu_deriv;
            }

            
            for (int k = 0; k < output; ++k) {
                b_o[k] -= lr * out_delta[k];
                for (int j = 0; j < hidden; ++j) {
                    o_w[k][j] -= lr * out_delta[k] * h_out[j];
                }
            }

            
            for (int j = 0; j < hidden; ++j) {
                b_h[j] -= lr * hid_delta[j];
                for (int i = 0; i < inputs; ++i) {
                    h_w[j][i] -= lr * hid_delta[j] * data.inputs[i];
                }
            }

            return probs[1];
        }
    };
