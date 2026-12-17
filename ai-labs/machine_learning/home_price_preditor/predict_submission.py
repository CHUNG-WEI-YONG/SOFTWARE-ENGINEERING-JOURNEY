import argparse
from pathlib import Path

import numpy as np
import pandas as pd
import torch
from sklearn.impute import SimpleImputer
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from torch import nn


class HousePrediictModel(nn.Module):
    def __init__(self, input_count):
        super().__init__()
        self.first = nn.Linear(input_count, 8)
        self.relu = nn.ReLU()
        self.second = nn.Linear(8, 4)
        self.tanh = nn.Tanh()
        self.out = nn.Linear(4, 1)

    def forward(self, features):
        hidden = self.relu(self.first(features))
        hidden = self.tanh(self.second(hidden))
        return self.out(hidden)


def make_features(rows, fallback):
    listed = rows["Listed Price"]
    base = listed.where(listed > 0, fallback)
    area = pd.to_numeric(rows["Total interior livable area"], errors="coerce")
    features = pd.DataFrame({
        "log_base_price": np.log(base),
        "log_area": np.log(area.where(area > 0)),
    })
    return features, base


def main():
    parser = argparse.ArgumentParser(description="Predict prices from the saved two-feature model.")
    parser.add_argument("--data-dir", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    data_dir = args.data_dir
    output = args.output if args.output is not None else data_dir / "submission.csv"

    checkpoint_path = data_dir / "house_checkpoint1.pt"
    checkpoint = torch.load(checkpoint_path, map_location="cpu", weights_only=True)

    train = pd.read_csv(data_dir / "train.csv.zip")
    dates = pd.to_datetime(train["Listed On"], format="mixed")
    training = train.loc[dates < pd.Timestamp("2020-09-20")]
    fallback = training["Sold Price"].median()
    train_features, _ = make_features(training, fallback)

    preprocess = make_pipeline(SimpleImputer(strategy="median"), StandardScaler())
    preprocess.fit(train_features)

    test = pd.read_csv(data_dir / "test.csv.zip")
    test_features, test_base = make_features(test, fallback)
    test_values = preprocess.transform(test_features)
    inputs = torch.tensor(test_values, dtype=torch.float32)

    model = HousePrediictModel(inputs.shape[1])
    model.load_state_dict(checkpoint["model_state"])
    model.eval()
    with torch.no_grad():
        log_ratio = model(inputs).squeeze(1).numpy()

    prices = test_base.to_numpy() * np.exp(log_ratio.astype(np.float64))
    if not np.all(np.isfinite(prices) & (prices > 0)):
        raise ValueError("Every predicted price must be finite and positive.")

    submission = pd.DataFrame({"Id": test["Id"], "Sold Price": prices})
    try:
        submission.to_csv(output, index=False, mode="x")
    except FileExistsError:
        parser.exit(1, f"File already exists: {output}. Choose another path with --output.\n")

    print(f"Checkpoint: {checkpoint_path.name}, epoch {checkpoint['epoch']}")
    print(f"Saved {len(submission):,} predictions to {output}")


if __name__ == "__main__":
    main()
