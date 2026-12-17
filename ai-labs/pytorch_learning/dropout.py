import torch
from torch import nn
from torch.utils.data import DataLoader
from torchvision import datasets, transforms


def dropout_layer(X:torch.Tensor,dropout:float)->torch.tensor:
    assert 0.0<=dropout<=1.0
    if dropout==1.0:
        return torch.zeros_like(X)

    elif dropout==0.0:
        return X


    else:
        mask=(torch.rand(X.shape,device=X.device,dtype=X.dtype)>dropout).to(X.dtype)
    return mask*X/(1.0-dropout)

X = torch.arange(16, dtype=torch.float32).reshape((2, 8))
print("原始输出:\n", X)
print("p=0.5 丢弃后:\n", dropout_layer(X, 0.5))

num_inputs, num_outputs, num_hiddens1, num_hiddens2 = 784, 10, 256, 256
dropout1, dropout2 = 0.2, 0.5

class Net(nn.Module):
    def __init__(self,num_inputs, num_outputs, num_hiddens1, num_hiddens2, is_training=True):
        super(Net,self).__init__()
        self.num_inputs = num_inputs
        self.training = is_training
        self.lin1 = nn.Linear(num_inputs, num_hiddens1)
        self.lin2 = nn.Linear(num_hiddens1, num_hiddens2)
        self.lin3 = nn.Linear(num_hiddens2, num_outputs)
        self.relu = nn.ReLU()


    def forward(self,X):
        H1=self.relu(self.lin1(X.reshape((-1,self.num_inputs))))
        if self.training==True:
            H1=dropout_layer(H1,dropout1)
        H2=self.relu(self.lin2(H2))
        if self.training==True:
            H2=dropout_layer(H2,dropout2)

        out=self.lin3(H2)
        return out

net = Net(num_inputs, num_outputs, num_hiddens1, num_hiddens2)

transform = transforms.ToTensor()
train_data = datasets.FashionMNIST(root="./data", train=True, download=True, transform=transform)
test_data = datasets.FashionMNIST(root="./data", train=False, download=True, transform=transform)
train_iter = DataLoader(train_data, batch_size=256, shuffle=True)
test_iter = DataLoader(test_data, batch_size=256, shuffle=False)

# 5. Loss & Optimizer
loss_fn = nn.CrossEntropyLoss()
optimizer = torch.optim.SGD(net.parameters(), lr=0.5)

num=10
for i in range(num):
    net.train()
    train_loss, train_correct, total = 0.0, 0, 0

    for X,y in train_iter:
        optimizer.zero_grad()
        y_hat=net(X)
        loss=loss_fn(y_hat,y)
        loss.backward()
        optimizer.step()

        train_loss+=loss.item()*y.size(0)
        train_correct += (y_hat.argmax(dim=1) == y).sum().item()
        total += y.size(0)

    net.eval()
    test_correct,test_total=0,0
    with torch.no_grad():
        for X, y in test_iter:
            y_hat = net(X)
            test_correct += (y_hat.argmax(dim=1) == y).sum().item()
            test_total += y.size(0)

    print(f"Epoch {i + 1:2d} | Loss: {train_loss / total:.4f} | "
          f"Train Acc: {train_correct / total:.3f} | Test Acc: {test_correct / test_total:.3f}")
        

    