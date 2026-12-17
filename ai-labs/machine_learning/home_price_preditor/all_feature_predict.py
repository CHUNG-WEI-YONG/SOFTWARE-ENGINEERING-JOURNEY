from pathlib import Path

import numpy as np
import pandas as pd
import torch
from sklearn.compose import ColumnTransformer
from sklearn.impute import SimpleImputer
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import OneHotEncoder, StandardScaler
from torch import nn

from model import HousePrediictModel


FEATURE_SET = "zip"
EPOCHS = 400

EXTRA_NUMERIC = [
    "Bedrooms", "Bathrooms", "Full bathrooms",
    "Total spaces", "Garage spaces",
    "Elementary School Score", "Elementary School Distance",
    "Middle School Score", "Middle School Distance",
    "High School Score", "High School Distance",
]

EXTRA_CATEGORICAL = [
    "Type", "City", "Region", "State",
    "Heating", "Cooling", "Parking", "Flooring",
    "Elementary School", "Middle School", "High School",
]


def make_features(rows, fallback):
    listed = rows["Listed Price"]
    base = listed.where(listed > 0, fallback)
    area = pd.to_numeric(rows["Total interior livable area"], errors="coerce")

    features = pd.DataFrame({
        "log_base_price": np.log(base),
        "log_area": np.log(area.where(area > 0)),
    })

    numeric_columns = ["log_base_price", "log_area"]
    categorical_columns = ["Zip"]

    if FEATURE_SET == "all":
        features[EXTRA_NUMERIC] = rows[EXTRA_NUMERIC].apply(
            pd.to_numeric, errors="coerce"
        )

        listed_year = pd.to_datetime(rows["Listed On"], format="mixed").dt.year
        built_year = pd.to_numeric(rows["Year built"], errors="coerce")
        age = listed_year - built_year
        features["house_age"] = age.where(age.between(0, 300))

        numeric_columns += EXTRA_NUMERIC + ["house_age"]
        categorical_columns += EXTRA_CATEGORICAL

    for column in categorical_columns:
        features[column] = rows[column].astype("string").fillna("Unknown")

    return features, base, numeric_columns, categorical_columns


def main():
    torch.manual_seed(42)

    data_dir = Path(__file__).resolve().parent
    data = pd.read_csv(data_dir / "train.csv.zip", dtype={"Zip": "string"})

    listed_date = pd.to_datetime(data["Listed On"], format="mixed")
    cutoff = pd.Timestamp("2020-09-20")
    training = data.loc[listed_date < cutoff]
    validation = data.loc[listed_date >= cutoff]

    fallback = training["Sold Price"].median()
    train_features, train_base, numeric, categorical = make_features(
        training, fallback
    )
    valid_features, valid_base, _, _ = make_features(validation, fallback)

    preprocess = ColumnTransformer([
        ("numeric", make_pipeline(
            SimpleImputer(strategy="median"),
            StandardScaler(),
        ), numeric),
        ("categorical", OneHotEncoder(
            handle_unknown="ignore",
            min_frequency=20,
            sparse_output=False,
        ), categorical),
    ])

    train_inputs = torch.tensor(
        preprocess.fit_transform(train_features), dtype=torch.float32
    )
    valid_inputs = torch.tensor(
        preprocess.transform(valid_features), dtype=torch.float32
    )

    train_log_ratio = np.log(
        training["Sold Price"].to_numpy() / train_base.to_numpy()
    )
    train_labels = torch.tensor(
        train_log_ratio, dtype=torch.float32
    ).reshape(-1, 1)

    valid_log_ratio = np.log(
        validation["Sold Price"].to_numpy() / valid_base.to_numpy()
    )
    baseline_score = np.sqrt(np.mean(valid_log_ratio ** 2))

    model = HousePrediictModel(train_inputs.shape[1])
    loss_fn = nn.MSELoss()
    optimizer = torch.optim.Adam(model.parameters(), lr=0.003)

    print("Feature set:", FEATURE_SET)
    print("Input shape:", train_inputs.shape)
    print(f"Listed-price baseline Log RMSE: {baseline_score:.5f}")

    checkpoint_path = data_dir / f"house_ratio_{FEATURE_SET}_best.pt"
    best_score = float("inf")

    for epoch in range(1, EPOCHS + 1):
        model.train()
        optimizer.zero_grad()
        predictions = model(train_inputs)
        loss = loss_fn(predictions, train_labels)
        loss.backward()
        optimizer.step()

        if epoch == 1 or epoch % 20 == 0 or epoch == EPOCHS:
            model.eval()
            with torch.no_grad():
                predicted_log_ratio = model(valid_inputs).squeeze(1).numpy()

            score = float(np.sqrt(np.mean(
                (valid_log_ratio - predicted_log_ratio) ** 2
            )))
            print(f"Epoch {epoch:3d} | Validation Log RMSE: {score:.5f}")

            if score < best_score:
                best_score = score
                torch.save({
                    "epoch": epoch,
                    "validation_log_rmse": score,
                    "model_state": model.state_dict(),
                }, checkpoint_path)

            checkpoint = torch.load(checkpoint_path, map_location="cpu", weights_only=True)
    

    test = pd.read_csv(data_dir / "test.csv.zip", dtype={"Zip": "string"})
    test_features, test_base, _, _ = make_features(test, fallback)
    test_inputs = torch.tensor(
        preprocess.transform(test_features), dtype=torch.float32
    )

    model.eval()
    with torch.no_grad():
        test_log_ratio = model(test_inputs).squeeze(1).numpy()

    test_prices = test_base.to_numpy() * np.exp(test_log_ratio)

    submission = pd.DataFrame({
        "Id": test["Id"],
        "Sold Price": test_prices,
    })
    submission_path = data_dir / f"submission_{FEATURE_SET}.csv"
    submission.to_csv(submission_path, index=False)

    print(f"Best epoch: {checkpoint['epoch']}")
    print(f"Best validation Log RMSE: {checkpoint['validation_log_rmse']:.5f}")
    print(f"Saved {len(submission):,} predictions to {submission_path.name}")


if __name__ == "__main__":
    main()