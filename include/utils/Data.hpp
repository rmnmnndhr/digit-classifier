#pragma once
#include <Eigen/Dense>
#include <random>

void spiral_data(int samples, int classes, Eigen::MatrixXd& X, Eigen::RowVectorXi& y)
{
    X = Eigen::MatrixXd::Zero(samples * classes, 2);
    y.resize(samples * classes);

    std::default_random_engine rng(0);
    std::normal_distribution<double> normal_dist(0.0, 1.0);

    for (int class_number = 0; class_number < classes; ++class_number) {
        int start_ix = samples * class_number;

        for (int i = 0; i < samples; ++i) {
            double r = static_cast<double>(i) / (samples - 1);
            double t = class_number * 4.0 + (i * 4.0 / (samples - 1)) + normal_dist(rng) * 0.2;

            double x = r * sin(t * 2.5);
            double y_val = r * cos(t * 2.5);

            X.row(start_ix + i) << x, y_val;
            y[start_ix + i] = class_number;
        }
    }
}


void vertical_data(int samples, int classes, Eigen::MatrixXd& X, Eigen::RowVectorXi& y)
{
    X = Eigen::MatrixXd::Zero(samples * classes, 2);
    y.resize(samples * classes);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> dist(0.0, 0.1);

    for (int class_number = 0; class_number < classes; ++class_number)
    {
        int start = samples * class_number;
        int end   = samples * (class_number + 1);

        for (int i = start; i < end; ++i)
        {
            X(i, 0) = dist(gen) + static_cast<double>(class_number) / 3.0;
            X(i, 1) = dist(gen) + 0.5;
            y(i)    = class_number;
        }
    }
}