#pragma once
#include <Eigen/Dense>
#include <cmath>

namespace simpleNN
{

class Loss
{
protected:
    Eigen::MatrixXd outputs;
    Eigen::MatrixXd dInputs;

public:
    double calculateLoss(const Eigen::RowVectorXi& y)
    {
        Eigen::VectorXd sampleLosses = this->outputs;
        return sampleLosses.array().mean();
    }

    double calculateAccuracy(const Eigen::MatrixXd& ypred, const Eigen::RowVectorXi& y)
    {
        unsigned int len = ypred.rows();

        double acc = 0;

        for(int i{0}; i < len; i++)
        {
            Eigen::Index maxIndex;
            ypred.row(i).maxCoeff(&maxIndex); 

            if (static_cast<int>(maxIndex) == y(i))
            {
                acc++;
            }
        }

        return acc/len;
    }

    //getter
    Eigen::MatrixXd getDInputs() const {return dInputs;}
    Eigen::MatrixXd getOutputs() const {return outputs;}


protected:
    //sparse
    virtual void forward(const Eigen::MatrixXd& y_pred, const Eigen::RowVectorXi& y_true) = 0;
    virtual void backward(const Eigen::MatrixXd& dValues, const Eigen::RowVectorXi& y_true) = 0;
    // 1 hot
    virtual void forward(const Eigen::MatrixXd& y_pred, const Eigen::MatrixXd& y_true) = 0;
    virtual void backward(const Eigen::MatrixXd& dValues, const Eigen::MatrixXd& y_true) = 0;



};

}