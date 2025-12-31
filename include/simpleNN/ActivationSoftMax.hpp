#pragma once
#include <Eigen/Dense>

namespace simpleNN
{

class ActivationSoftMax
{
private:
    Eigen::MatrixXd outputs;
    Eigen::MatrixXd dInputs;

public:
    void forward(const Eigen::MatrixXd& input)
    {
        Eigen::MatrixXd shifted = input;
        for (int i = 0; i < input.rows(); i++)
        {
            shifted.row(i) = input.row(i).array() - input.row(i).maxCoeff();
        }

        Eigen::MatrixXd exp_shifted = shifted.array().exp();

        Eigen::VectorXd row_sums = exp_shifted.rowwise().sum();
        outputs = exp_shifted.array().colwise() / row_sums.array();
    }

    void backward(const Eigen::MatrixXd& dvalues)
    {
        this->dInputs = Eigen::MatrixXd::Zero(dvalues.rows(), dvalues.cols());

        for (int i = 0; i < dvalues.rows(); i++)
        {
            Eigen::VectorXd single_output = this->outputs.row(i).transpose();

            Eigen::MatrixXd jacobian = single_output.asDiagonal().toDenseMatrix() - single_output * single_output.transpose();

            Eigen::VectorXd single_dvalues = dvalues.row(i).transpose();

            this->dInputs.row(i) = (jacobian * single_dvalues).transpose();
        }
    }

    //getter
    Eigen::MatrixXd getOutputs() const {return outputs;}
    Eigen::MatrixXd getDInputs() const {return dInputs;}

};

}