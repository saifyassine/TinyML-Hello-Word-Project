# TinyML Hello World - Sine Wave Prediction

[![TensorFlow Lite Micro](https://img.shields.io/badge/TensorFlow%20Lite%20Micro-2.x-orange)](https://www.tensorflow.org/lite/micro)
[![Arduino](https://img.shields.io/badge/Arduino-IDE-blue)](https://www.arduino.cc/)

A complete TinyML project that demonstrates end-to-end machine learning on microcontrollers (Arduino Nano 33 BLE sense). This project trains a neural network to predict sine wave values and deploys it to an Arduino Nano board, controlling an LED's brightness based on the prediction.

## Overview

This project implements the classic "Hello World" of TinyML:
- **Training**: A small neural network learns the sine function
- **Conversion**: Model is converted to TensorFlow Lite format with quantization
- **Deployment**: Runs on Arduino using TensorFlow Lite Micro
- **Output**: LED brightness represents the predicted sine value

## How It Works

The model takes an `x` value (0 to 2π) and predicts `sin(x)`. The Arduino:
1. Generates sequential `x` values
2. Runs inference through the model
3. Maps the output (-1 to 1) to LED brightness (0 to 255)
4. Adjusts LED brightness accordingly

## Files Descriptions

| File | Description |
|------|-------------|
| `hello_world.ino` | Main Arduino sketch - runs inference loop, feeds x-values to model |
| `model.cpp` / `model.h` | Quantized TensorFlow Lite model as a C++ byte array (3.2 KB) |
| `constants.cpp` / `constants.h` | Configuration: `kInferencesPerCycle` (100) and `kXrange` (2π) |
| `output_handler.cpp` / `output_handler.h` | Controls LED brightness based on model output (-1 to 1 → 0 to 255) |
| `training.ipynb` | Jupyter notebook for training the sine wave model and exporting to TFLite |

##  Requirements

### Hardware
- Arduino board (Uno, Nano, or compatible)
- Built-in LED (most boards have one on pin 13)

### Software
- [Arduino IDE](https://www.arduino.cc/en/software) (1.8.19+)
- [TensorFlow Lite Micro library](https://www.arduino.cc/reference/en/libraries/tensorflow-lite-micro/)
- Python 3.8+ (for model training)

##  Installation

### 1. Clone the Repository
```bash
git clone https://github.com/yourusername/tinyml-hello-world.git
cd tinyml-hello-world
