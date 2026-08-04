# Digit Classifier Neural Network

A **handwritten digit classifier neural network built from scratch** (no ML frameworks — just [Eigen](https://eigen.tuxfamily.org/) for linear algebra). The app lets you draw digits on a canvas, label and save them as training data, train a small dense network on that data, and watch it predict digits in real time.

Everything — drawing, labeling, training, and predicting — happens in a single [SDL3](https://www.libsdl.org/) + [Dear ImGui](https://github.com/ocornut/imgui) / [ImPlot](https://github.com/epezent/implot) desktop app.

---

## Features

- **Canvas Drawing** – Draw digits with a soft brush on a 28×28 pixel grid.
- **Labeling & Saving** – Enter a dataset name and a label, then save the current drawing as a training sample (`assets/dataset/<name>.bin`).
- **Model Training** – Tune epochs, learning rate, decay rate, and momentum, then train the network on the loaded dataset. Loss and accuracy are plotted live during training.
- **Prediction** – Run the trained model on your drawing to get the predicted digit, its confidence, and a bar chart of the predicted probability for every digit (0–9).
- **Model Management** – Save a trained model to `assets/models/<name>.bin`, or load an existing one (a pre-trained model ships at `assets/models/train.bin` — enter `train` in the model name field to load it).
- **Keyboard Shortcuts**:
  - `C` – Clear the canvas
  - `S` – Save the current drawing with its label (same as the *Save* button)

### The network

A simple fully-connected network implemented from scratch in [`include/simpleNN`](include/simpleNN):

```
784 (28×28 input) → Dense(128) → ReLU → Dense(64) → ReLU → Dense(10) → Softmax
```

trained with softmax cross-entropy loss and SGD (with learning-rate decay and momentum).

---

## Requirements

Everything the app needs — [SDL3](dependencies/SDL3), [SDL3_image](dependencies/SDL3_image), [Dear ImGui](dependencies/imgui), [ImPlot](dependencies/implot), and [Eigen](dependencies/Eigen) — is vendored under [`dependencies/`](dependencies), so no external packages need to be installed. You just need:

- CMake ≥ 3.16
- A C++17 compiler
- Standard SDL3 build dependencies for your platform (e.g. on Linux, X11/Wayland dev packages; SDL3's own CMake will report if anything is missing)

---

## Build Instructions

```bash
mkdir -p build
cd build
cmake ..
cmake --build . -j"$(nproc)"
```

Assets (`assets/`) are automatically copied next to the built binary. Run the app from the `build` directory:

```bash
./app
```

---

## Usage

1. **Draw** a digit on the canvas with the left mouse button.
2. Enter a **dataset** name and a **label** for the digit, then press **Save** (or `S`) to add it to `assets/dataset/<dataset>.bin`. Press `C` to clear the canvas between drawings.
3. Once you have enough labeled samples, set your training hyperparameters (epochs, learning rate, decay rate, momentum) and press **Train**. Watch the loss/accuracy graphs update live.
4. Enter a **model name** and press **Save Model** to persist the trained weights, or **Load Model** to restore a previously saved one (try `train` to load the bundled pre-trained model).
5. Draw a digit and press **Predict** to see the predicted digit, its confidence, and the per-digit probability bar chart.
6. Press **Clear Grid** at any time to start over.
