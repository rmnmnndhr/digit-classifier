#pragma once
#include "simpleNN/simpleNN"
#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>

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

public:
    Model(const std::string & startSamplesDir);
    void train(int epoch);
    int predict(Eigen::MatrixXd input);
    void loadModel(const std::string &filename);
    void saveModel(const std::string &filename);
    void saveSampleWithLabel(const Eigen::MatrixXd &matrix, int label, const std::string &filename);
    Eigen::MatrixXd samples;
    Eigen::RowVectorXi labels;

private:
    void loadSamplesAndLabels(const std::string &filename);

};
