# offload2decompile
Program-Scale Neural Decompilation with Deterministic Data Reconstruction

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
