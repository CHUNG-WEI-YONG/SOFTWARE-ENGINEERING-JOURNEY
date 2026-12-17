from pathlib import Path

import pandas as pd


data_dir = Path(__file__).resolve().parent
train = pd.read_csv(data_dir / "train.csv.zip")
test = pd.read_csv(data_dir / "test.csv.zip")

listed_date = pd.to_datetime(train["Listed On"], format="mixed")
training = train.loc[listed_date < pd.Timestamp("2020-09-20")]
fallback = training["Sold Price"].median()

listed_price = test["Listed Price"]
predicted_price = listed_price.where(listed_price > 0, fallback)

submission = pd.DataFrame({
    "Id": test["Id"],
    "Sold Price": predicted_price,
})

submission.to_csv(data_dir / "submission_listed_only.csv", index=False)
print(submission.head())
print(f"Predictions: {len(submission):,}")