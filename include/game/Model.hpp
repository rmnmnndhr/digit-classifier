#pragma once
#include "simpleNN/simpleNN"
#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <atomic>
#include <vector>

class Model
{
private:
    simpleNN::LayerDense layer1{784, 128}, layer2{128, 64}, layer3{64, 10};
    simpleNN::ActivationReLU activation1, activation2;
    simpleNN::ActivationSoftMax activationSoftmax;
    simpleNN::SoftmaxCrossEntropy softmaxLoss;
    simpleNN::OptimizerSGD optimizer{0.85, 0.001};

    float learningRate, decayRate, momentum;
    int epoch;


    std::atomic<int> currentEpoch{0};
    std::atomic<int> totalEpochs{0};
    std::vector<float> losses;
    std::vector<float> accuracies;
    std::vector<float> lastProbabilities = std::vector<float>(10, 0.0f);
    std::mutex metricsMutex;



public:
    Model(const std::string & startSamplesDir);
    void train(int epoch, float learningRate, float decayRate, float momentum);
    std::pair<int, float> predict(Eigen::MatrixXd input);
    void loadModel(const std::string &filename);
    void saveModel(const std::string &filename);
    void saveSampleWithLabel(const Eigen::MatrixXd &matrix, int label, const std::string &filename);
    Eigen::MatrixXd samples;
    Eigen::RowVectorXi labels;

    int getCurrentEpoch() const { return this->currentEpoch.load(); }
    int getTotalEpochs() const { return this->totalEpochs.load(); }

    std::vector<float> getLosses() const { return this->losses;}
    std::vector<float> getAccuracies()  const{ return this->accuracies;}
    std::vector<float> getProbabilities() const { return this->lastProbabilities;}
    std::mutex& getMetricsMutex() { return this->metricsMutex;}


private:
    void loadSamplesAndLabels(const std::string &filename);

};
