# Offload2Decompile
Program-Scale Neural Decompilation with Deterministic Data Reconstruction

## Overview
**Offload2Decompile** is an end-to-end neural decompilation framework designed to reconstruct human-readable C code from raw binary executables at program scale through a two-phase hybrid approach:
- **Neural Logic Recovery**: A T5-based model predicts the high-level program structure using only the `.text` section of the binary.
- **Deterministic Data Recovery**: A deterministic post-processing phase reconstructs literals and symbols using the remaining binary sections.

## Project Structure

```text
offload2decompile/
├── data/                       # Datasets for training and evaluation
│   ├── test/                   # Evaluation dataset
│   │   ├── bin/                # Compiled evaluation binaries
│   │   ├── src/                # Evaluation source files
│   │   └── Makefile            # Makefile to build the evaluation dataset
│   └── train/                  # Training dataset
│       ├── bin/                # Compiled training binaries
│       ├── src/                # Training source files
│       └── Makefile            # Makefile to build the training dataset
├── model/                      # Trained model checkpoints and configurations
├── preds/                      # Generated decompilation predictions
├── a.out                       # Compiled sample program
├── benchmark.py                # Script to evaluate generated predictions
├── filter.sh                   # Script to filter the dataset from unsupported features
├── flex_attention_patch.py     # Flex attention patch for T5
├── Makefile                    # Makefile for compiling the sample program
├── offload2decompile.ipynb     # Jupyter notebook for model training and experiments
├── predict.py                  # Script to generate decompilation predictions
├── predict_llm.py              # Script to generate predictions via LLM
├── standardize.sh              # Script to standardize the dataset
└── test.c                      # Sample C program
```

## Usage

### Training Dataset
`.c` sources should be provided in `data/train/src`.

Standardize and filter the dataset (ignore any errors during this step):
 ```bash
 ./standardize.sh
 ./filter.sh
 ```

Build the training dataset:
 ```bash
 cd data/train
 make
 cd ../..
 ```

### Training

Compile the sample program:
 ```bash
 make
 ```

Run the `offload2decompile.ipynb` Jupyter Notebook.

### Evaluation Dataset

The evaluation dataset is provided in `data/test/src`.

Build the evaluation dataset:
```bash
cd data/test
make
cd ../..
```

### Evaluation

Generate predictions:
```bash
python3 predict.py
```

Evaluate the predictions:
```bash
python3 benchmark.py
```
