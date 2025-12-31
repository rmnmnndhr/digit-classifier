#pragma once
#include <random>
#include <Eigen/Dense>

namespace simpleNN
{

class LayerDense
{
private:
    Eigen::MatrixXd momentumWeights;
    Eigen::RowVectorXd momentumBiases;
    Eigen::MatrixXd weights;
    Eigen::RowVectorXd biases;
    Eigen::MatrixXd outputs;
    Eigen::MatrixXd inputs;


    //output for the back propagation
    Eigen::MatrixXd dWeights;
    Eigen::RowVectorXd dBiases;
    Eigen::MatrixXd dInputs;



    //RNG
    std::mt19937 rng;
    std::normal_distribution<> dist;

public:
    LayerDense(unsigned int n_inputs, unsigned int n_neurons)
        :weights(n_inputs, n_neurons),
        biases(Eigen::RowVectorXd::Zero(n_neurons)),
        momentumWeights(Eigen::MatrixXd::Zero(n_inputs, n_neurons)),
        momentumBiases(Eigen::RowVectorXd::Zero(n_neurons)),
        rng(0),
        dist(0.0, 1.0)
    {
        for (int i = 0; i < weights.rows(); ++i) 
        {
            for (int j = 0; j < weights.cols(); ++j) 
            {
                this->weights(i, j) = 0.10 * this->dist(this->rng);
            }
        }
    }

    void forward(const Eigen::MatrixXd &inputs)
        {
        this->inputs = inputs;
        this->outputs = inputs * this->weights;
        outputs.rowwise() += this->biases;
    }

    void backward(const Eigen::MatrixXd &dvalues)
    {
        this->dWeights = this->inputs.transpose() * dvalues;

        this->dBiases = dvalues.colwise().sum();

        this->dInputs = dvalues * this->weights.transpose();
    }

    //Getters
    Eigen::MatrixXd getWeights() const { return weights; }
    Eigen::RowVectorXd getBiases() const { return biases; }
    Eigen::MatrixXd getOutputs() const { return outputs; }
    Eigen::MatrixXd getMomentumWeights() const { return momentumWeights; }
    Eigen::RowVectorXd getMomentumBiases() const { return momentumBiases; }

    Eigen::MatrixXd getDWeights() const { return dWeights; }
    Eigen::RowVectorXd getDBiases() const { return dBiases; }
    Eigen::MatrixXd getDInputs() const { return dInputs; }

    //Setters
    void setWeights(const Eigen::MatrixXd& _weights) { this->weights = _weights; }
    void setBiases(const Eigen::RowVectorXd& _biases) { this->biases = _biases; }

    void setMomentumWeights(const Eigen::MatrixXd& _momemtumWeights) { this->momentumWeights = _momemtumWeights; }
    void setMomentumBiases(const Eigen::RowVectorXd& _momentumBiases) { this->momentumBiases = _momentumBiases; }

};

}