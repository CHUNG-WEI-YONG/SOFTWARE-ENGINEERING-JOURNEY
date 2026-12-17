import pandas as pd
from pathlib import Path

data_dir = Path(__file__).resolve().parent
train = pd.read_csv(data_dir / "train.csv.zip")
test = pd.read_csv(data_dir / "test.csv.zip")

listed_data=pd.to_datetime(train["Listed On"], format="mixed")
cutoff=pd.Timestamp("2020-09-20")

training=train.loc[listed_data<cutoff]
validation=train.loc[listed_data>=cutoff]

print("Size of training set", train.shape)
print("Size of test set", test.shape)
print(train[["Listed Price", "Sold Price"]].head())
