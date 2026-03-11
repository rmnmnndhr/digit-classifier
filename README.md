# Digit Classifier Neural Network

This is a **digit classifier neural network built from scratch**. The program allows you to **draw digits**, label them, save the dataset, and train a model to recognize handwritten digits.  

All data can be **labeled directly in the program** using the built-in interface, and you can also use it to **label your own dataset**.

---

## Features

- **Canvas Drawing** – Draw digits on a 28×28 pixel canvas.
- **Labeling & Saving** – Assign labels to your drawings and save them for training.
- **Model Training & Visualization** – Change training settings and watch the training graph in real time.
- **Model Management** – Save your trained model or use a **pre-trained model** located at `assets/models/train.bin` (just enter `"train"` in the model field).  
- **Keyboard Shortcuts**:
  - `C` – Clear the canvas  
  - `S` – Save the digit with its label  

---

## Requirements

- [SDL2](https://www.libsdl.org/)  
- [SDL2_image](https://github.com/libsdl-org/SDL_image)  

Make sure both are installed on your system before building the project.

---

## Build Instructions

1. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```
2. Generate build files with CMake:
   ```bash
   cmake ..
   ```
3. Compile the project:
   ```bash
   make
   ```
4. Run the program:
   ```bash
   ./app
   ```

## Usage

- Draw a digit on the canvas.
- Assign a label and press S to save it.
- Press C to clear the canvas and draw another digit.
- Train your model with your dataset or load the pre-trained model.
- Observe training progress through the graph.
