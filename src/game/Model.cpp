#include "game/Model.hpp"


Model::Model(const std::string &startSamplesDir)
{
    this->loadSamplesAndLabels(startSamplesDir);
}


void Model::train(int epoch, float learningRate, float decayRate, float momentum)
{
    this->optimizer = simpleNN::OptimizerSGD(learningRate, decayRate, momentum);
    totalEpochs = epoch;
    currentEpoch = 0;
    for (int i = 0; i < epoch; i++)
    {
        currentEpoch = i + 1;
        layer1.forward(this->samples);
        activation1.forward(layer1.getOutputs());
        layer2.forward(activation1.getOutputs());
        activation2.forward(layer2.getOutputs());
        layer3.forward(activation2.getOutputs());
        softmaxLoss.forward(layer3.getOutputs(), this->labels);

        {
            std::lock_guard<std::mutex> lock(metricsMutex);
            this->losses.push_back(softmaxLoss.getLoss());
            this->accuracies.push_back(softmaxLoss.getAccuracy() * 100);
        }
        
        softmaxLoss.backward(this->labels);
        layer3.backward(softmaxLoss.getDInputs());
        activation2.backward(layer3.getDInputs());
        layer2.backward(activation2.getDInputs());
        activation1.backward(layer2.getDInputs());
        layer1.backward(activation1.getDInputs());

        optimizer.preUpdate();
        optimizer.updateParameters(layer1);
        optimizer.updateParameters(layer2);
        optimizer.updateParameters(layer3);
        optimizer.postUpdate();
    }


}

std::pair<int, float> Model::predict(Eigen::MatrixXd input)
{

    layer1.forward(input);
    activation1.forward(layer1.getOutputs());
    layer2.forward(activation1.getOutputs());
    activation2.forward(layer2.getOutputs());
    layer3.forward(activation2.getOutputs());
    activationSoftmax.forward(layer3.getOutputs());


    Eigen::Index index;
    activationSoftmax.getOutputs().row(0).maxCoeff(&index);

    int predictedLabel = static_cast<int>(index);
    float confindence = activationSoftmax.getOutputs().row(0).maxCoeff() * 100;

    {
        std::lock_guard<std::mutex> lock(metricsMutex);
        // getOutputs() returns by value, so keep an owned copy here -- binding a
        // .row(0) view straight to a reference would dangle once the temporary
        // matrix it points into is destroyed at the end of the statement.
        Eigen::MatrixXd outputs = activationSoftmax.getOutputs();
        lastProbabilities.resize(outputs.cols());
        for (Eigen::Index i = 0; i < outputs.cols(); ++i)
            lastProbabilities[i] = static_cast<float>(outputs(0, i) * 100);
    }

    return std::pair<int, float>(predictedLabel, confindence);
}

void Model::loadModel(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Failed to open file for loading\n";
        return;
    }

    auto loadMatrix = [&](Eigen::MatrixXd &m) {
        int rows, cols;
        in >> rows >> cols;
        m.resize(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                in >> m(i, j);

    };

    auto loadVector = [&](Eigen::RowVectorXd& v) {
        int size;
    
        in >> size;
        v.resize(size);
        for (int i = 0; i < size; ++i)
            in >> v(i);
    };

    // Load all layers (same order as saved)
    Eigen::MatrixXd weights1;
    Eigen::MatrixXd weights2;
    Eigen::MatrixXd weights3;

    Eigen::RowVectorXd biases1;
    Eigen::RowVectorXd biases2;
    Eigen::RowVectorXd biases3;

    loadMatrix(weights1);
    loadVector(biases1);
    loadMatrix(weights2);
    loadVector(biases2);
    loadMatrix(weights3);
    loadVector(biases3);

    this->layer1.setWeights(weights1);
    this->layer1.setBiases(biases1);
    this->layer2.setWeights(weights2);
    this->layer2.setBiases(biases2);
    this->layer3.setWeights(weights3);
    this->layer3.setBiases(biases3);


    in.close();
    std::cout << "Model loaded from " << filename << "\n";
}

void Model::saveModel(const std::string& filename) {
    std::cout << filename <<std::endl;

    
    std::ofstream out(filename);

    if (!out.is_open()) {
        std::cerr << "Failed to open file for saving\n";
        return;
    }

    auto saveMatrix = [&](const Eigen::MatrixXd& m) {
        out << m.rows() << " " << m.cols() << "\n";
        for (int i = 0; i < m.rows(); ++i) {
            for (int j = 0; j < m.cols(); ++j)
                out << m(i, j) << " ";
            out << "\n";
        }
    };

    auto saveVector = [&](const Eigen::RowVectorXd& v) {
        out << v.size() << "\n";
        for (int i = 0; i < v.size(); ++i)
            out << v(i) << " ";
        out << "\n";
    };

    // Save all layers (example with 3 layers)
    saveMatrix(this->layer1.getWeights());
    saveVector(this->layer1.getBiases());
    saveMatrix(this->layer2.getWeights());
    saveVector(this->layer2.getBiases());
    saveMatrix(this->layer3.getWeights());
    saveVector(this->layer3.getBiases());




    out.close();
    std::cout << "Model saved to " << filename << "\n";
}


void Model::loadSamplesAndLabels(const std::string &filename)
{

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
    }
    
    int samplesRow = 0;
    std::string tmp;
    while (std::getline(file, tmp)) {
        ++samplesRow;
    }

    file.clear();
    file.seekg(0);
    

    this->samples.resize(samplesRow, 784);
    this->labels.resize(samplesRow);

    std::string line;
    int row = 0;

    while (std::getline(file, line)) {
        std::stringstream ss(line);

        ss >> labels(row);

        for (int col = 0; col < 784; ++col) {
            if (!(ss >> samples(row, col))) {
                std::cerr << "Bad data at row " << row
                        << ", col " << col << "\n";
            }
        }

        ++row;
    }

    file.close();

    std::cout <<  "Sample rows: " << this->samples.rows() << " Sample cols: " << this->samples.cols() << std::endl;
}

void Model::saveSampleWithLabel(const Eigen::MatrixXd &matrix, int label, const std::string &filename)
{
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << filename << std::endl;
        return;
    }

    file << label << " "; // write the label
    for (int i = 0; i < matrix.rows(); ++i)
    {
        for (int j = 0; j < matrix.cols(); ++j)
        {
            file << matrix(i, j);
            if (j != matrix.cols() - 1)
                file << " "; // space between elements
        }
        file << " ";
    }
    file << std::endl;
    file.close();
}
