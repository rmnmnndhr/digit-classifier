#pragma once
#include <Eigen/Dense>
#include "CategoricalCrossEntropy.hpp"
#include "ActivationSoftMax.hpp"

namespace simpleNN
{

class SoftmaxCrossEntropy
{
private:
    CategoricalCrossEntropy categoricalCrossEntropy;
    ActivationSoftMax softmaxActivation;

    Eigen::MatrixXd outputs;
    Eigen::MatrixXd dInputs;
    float accuracy;
    float loss;

public:
    void forward(const Eigen::MatrixXd& inputs, const Eigen::RowVectorXi& yTrue)
    {
        this->softmaxActivation.forward(inputs);
        this->outputs = this->softmaxActivation.getOutputs();
        this->categoricalCrossEntropy.forward(this->outputs, yTrue);

        this->loss = this->categoricalCrossEntropy.calculateLoss(yTrue);
        this->accuracy = this->categoricalCrossEntropy.calculateAccuracy(this->outputs,yTrue);
    }


    void backward(const Eigen::RowVectorXi& yTrue)
    {
        int samples =yTrue.cols();
        this->dInputs = this->outputs; // same as the outpuut of the loss

        for (int i = 0; i < samples; ++i) {
            dInputs(i, yTrue(i)) -= 1.0;
        }

        dInputs /= samples;
        
    }


    void backward(const Eigen::MatrixXd& yTrue)
    {
        Eigen::RowVectorXi ySparse(yTrue.rows());

        for (int i = 0; i < yTrue.rows(); ++i) {
            Eigen::Index maxIndex;
            yTrue.row(i).maxCoeff(&maxIndex);
            ySparse(i) = static_cast<int>(maxIndex);
        }

        this->backward(ySparse);
    }

    //getters
    Eigen::MatrixXd getOutputs() const {return outputs;}
    Eigen::MatrixXd getDInputs() const {return dInputs;}
    float getLoss() const {return loss;}
    float getAccuracy() const {return accuracy;}

};

}
