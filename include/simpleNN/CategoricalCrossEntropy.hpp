#pragma once
#include "Loss.hpp"

namespace simpleNN
{

class CategoricalCrossEntropy : public Loss
{
public:
    //sparse label
    void forward(const Eigen::MatrixXd& yPred, const Eigen::RowVectorXi& yTrue) override
    {
        Eigen::MatrixXd yPredClipped = yPred.cwiseMin(1.0 - 1e-7).cwiseMax(1e-7);
        
        Eigen::MatrixXd losses(yTrue.size(), 1);

        for (int i{0}; i < yTrue.size(); i++)
        {
            losses(i) = -std::log(yPredClipped(i, yTrue(i)));

        }
        
        this->outputs = losses;
    }

    void backward(const Eigen::MatrixXd& dValues, const Eigen::RowVectorXi& yTrue) override
    {
        int samples = dValues.rows(); 
        int labels = dValues.cols();

        Eigen::MatrixXd yTrueOneHot = Eigen::MatrixXd::Zero(samples, labels);
        for (int i = 0; i < samples; i++)
        {
            yTrueOneHot(i, yTrue(i)) = 1.0;
        }

        this->dInputs = -yTrueOneHot.array() / dValues.array();

        this->dInputs /= static_cast<double>(samples);
    }

    //one hot label
    void forward(const Eigen::MatrixXd& yPred, const Eigen::MatrixXd& yTrue) override
    {
        Eigen::MatrixXd yPredClipped = yPred.cwiseMin(1.0 - 1e-7).cwiseMax(1e-7);
        Eigen::VectorXd losses = -(yTrue.array() * yPredClipped.array().log()).rowwise().sum();

        this->outputs = losses;
    }

    void backward(const Eigen::MatrixXd& dValues, const Eigen::MatrixXd& yTrue) override
    {
        int samples = dValues.rows(); 

        this->dInputs = -yTrue.array() / dValues.array();

        this->dInputs /= static_cast<double>(samples);
    }
};

}
