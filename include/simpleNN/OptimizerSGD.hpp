#pragma once
#include <Eigen/Dense>
#include "LayerDense.hpp"


namespace simpleNN{

class OptimizerSGD
{
public:
    OptimizerSGD(double learningRate = 1.0, double decayRate = 0.0, float momentum = 0.0f) : 
        learningRate(learningRate), 
        decayRate(decayRate), 
        momentum(momentum)
    {currentLearningRate = learningRate;}

    void update_parameters(LayerDense &layer)
    {
        Eigen::MatrixXd weightUpdates;
        Eigen::RowVectorXd biasUpdates;
        if(this->momentum != 0.0f)
        {
            weightUpdates = this->momentum * layer.getMomentumWeights() - this->currentLearningRate * layer.getDWeights();
            layer.setMomentumWeights(weightUpdates);

            biasUpdates = this->momentum * layer.getMomentumBiases() - this->currentLearningRate * layer.getDBiases();
            layer.setMomentumBiases(biasUpdates);

        }
        else
        {
            weightUpdates = - this->currentLearningRate*layer.getDWeights();
            biasUpdates = -this->currentLearningRate*layer.getDBiases();
        }

        layer.setWeights(layer.getWeights() + weightUpdates);
        layer.setBiases(layer.getBiases() + biasUpdates);
    }

    void pre_update()
    {
        this->steps++;
    }
    void post_update()
    {
        if(this->decayRate != 0.0f)
        {
            this->currentLearningRate = this->learningRate * (1.0 / (1.0 + this->decayRate * this->steps));
        }
    }


    //getter
    double getLearningRate() const {return currentLearningRate;}

private:
    double learningRate;
    double currentLearningRate;
    float decayRate;
    float steps{0};
    float momentum;

};

}