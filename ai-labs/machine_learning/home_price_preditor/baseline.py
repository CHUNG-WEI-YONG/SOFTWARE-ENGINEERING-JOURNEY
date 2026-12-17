from pathlib import Path
import pandas as pd

data_dir = Path(__file__).resolve().parent
train = pd.read_csv(data_dir / "train.csv.zip")
test = pd.read_csv(data_dir / "test.csv.zip")

listed_data=pd.to_datetime(train["Listed On"], format="mixed")
cutoff=pd.Timestamp("2020-09-20")

training=train.loc[listed_data<cutoff]
validation=train.loc[listed_data>=cutoff]

actual=validation["Sold Price"]
predict=validation["Listed Price"]
fallback=train["Sold Price"].median()
prediction_prcie=predict.where(predict>0,fallback)

abs_error=abs(prediction_prcie-actual)
print("Training rows:", len(training))
print("Validation rows:", len(validation))
print(f"Baseline MAE: {abs_error.mean():,.2f}")
print(f"Median absolute error: {abs_error.median():,.2f}")