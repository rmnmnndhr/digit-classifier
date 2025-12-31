#pragma once
#include <Eigen/Dense>

namespace simpleNN{


class ActivationReLU
{
private:
    Eigen::MatrixXd outputs;
    Eigen::MatrixXd inputs;
    Eigen::MatrixXd dInputs; //the backward output

public:    
    void forward(const Eigen::MatrixXd& inputs)
    {
        this->inputs = inputs;
        this->outputs = inputs.cwiseMax(0.0);
    }    

    void backward(const Eigen::MatrixXd& dvalues)
    {
        this->dInputs = dvalues; 
        
        for (int i = 0; i < dInputs.rows(); i++)
            for (int j = 0; j < dInputs.cols(); j++)
                if (inputs(i, j) <= 0)
                    dInputs(i, j) = 0.0;

        //alt method            
        //this->dInputs.array() *= (this->input.array() > 0).cast<double>();

    }    

    //getter
    Eigen::MatrixXd getOutputs() const {return outputs;}
    Eigen::MatrixXd getDInputs() const {return dInputs;}
    
};

}