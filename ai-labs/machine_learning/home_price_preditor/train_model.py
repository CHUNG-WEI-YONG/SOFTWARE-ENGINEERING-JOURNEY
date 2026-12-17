from pathlib import Path

import numpy as np
import pandas as pd
from sklearn.compose import TransformedTargetRegressor
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LinearRegression
from sklearn.neural_network import MLPRegressor
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from model import HousePrediictModel
import torch
from torch import nn

def make_features(rows, base_price):
    area = pd.to_numeric(rows["Total interior livable area"], errors="coerce")
    bedroom=pd.to_numeric(rows["Bedrooms"],errors="coerce")

    return pd.DataFrame({
        "log_base_price": np.log(base_price),
        "log_area": np.log(area.where(area > 0)),
        "bedroom":bedroom
    })


def log_rmse(actual, predicted):
    log_error = np.log(actual) - np.log(predicted)
    return np.sqrt(np.mean(log_error ** 2))


data_dir = Path(__file__).resolve().parent
train = pd.read_csv(data_dir / "train.csv.zip")

listed_date = pd.to_datetime(train["Listed On"], format="mixed")
cutoff = pd.Timestamp("2020-09-20")

training = train.loc[listed_date < cutoff]
validation = train.loc[listed_date >= cutoff]

fallback = training["Sold Price"].median()

train_listed = training["Listed Price"]
valid_listed = validation["Listed Price"]
train_base = train_listed.where(train_listed > 0, fallback)
valid_base = valid_listed.where(valid_listed > 0, fallback)

train_features = make_features(training, train_base)
valid_features = make_features(validation, valid_base)

preprocess=make_pipeline(
    SimpleImputer(strategy="median"),
    StandardScaler()
)

train_values = preprocess.fit_transform(train_features)
valid_values = preprocess.transform(valid_features)

train_inputs = torch.tensor(train_values, dtype=torch.float32)
valid_inputs = torch.tensor(valid_values, dtype=torch.float32)

train_ratio=training["Sold Price"].to_numpy()/train_base.to_numpy()

train_log_price = np.log(training["Sold Price"].to_numpy())
train_labels = torch.tensor(
    np.log(train_ratio),dtype=torch.float32
).reshape(-1, 1)



print(f"Training rows:   {len(training):,}")
print(f"Validation rows: {len(validation):,}")
print("Input shape:", train_inputs.shape)
print("Label shape:", train_labels.shape)

torch.manual_seed(42)
model = HousePrediictModel(train_inputs.shape[1])
loss_fn = nn.MSELoss()
optimizer = torch.optim.Adam(model.parameters(), lr=0.003)

checkpoint_path = data_dir / "house_checkpoint_bedroom.pt"
start_epoch = 1
end_epoch = 100
if checkpoint_path.exists():
    checkpoint = torch.load(checkpoint_path, map_location="cpu")
    model.load_state_dict(checkpoint["model_state"])
    optimizer.load_state_dict(checkpoint["optimizer_state"])
    start_epoch = checkpoint["epoch"] + 1
    end_epoch = checkpoint["epoch"] + 100
    print(f"Resuming from epoch {start_epoch}")



model.train()
for epoch in range(start_epoch, end_epoch + 1):
    optimizer.zero_grad()
    predictions = model(train_inputs)
    loss = loss_fn(predictions, train_labels)
    loss.backward()
    optimizer.step()

    if epoch % 20 == 0 or epoch == end_epoch:
        torch.save(
            {
                "epoch": epoch,
                "model_state": model.state_dict(),
                "optimizer_state": optimizer.state_dict(),
            },
            checkpoint_path,
        )
        print(f"Saved epoch {epoch} | Training loss: {loss.item():.5f}")

        model.eval()
        with torch.no_grad():
            valid_log_ratio = model(valid_inputs).squeeze(1).numpy()

        valid_prediction = valid_base.to_numpy() * np.exp(valid_log_ratio)
        valid_actual = validation["Sold Price"].to_numpy()
        valid_score = log_rmse(valid_actual, valid_prediction)
        print(f"Epoch {epoch} | Validation Log RMSE: {valid_score:.5f}")


model.eval()
with torch.no_grad():
    predicted_log_ratio = model(valid_inputs).squeeze(1).numpy()

predicted_price = valid_base.to_numpy() * np.exp(predicted_log_ratio)
actual = validation["Sold Price"].to_numpy()

print(f"Baseline Log RMSE:       {log_rmse(actual, valid_base.to_numpy()):.5f}")
print(f"Neural Network Log RMSE: {log_rmse(actual, predicted_price):.5f}")
