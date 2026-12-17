import random
import torch
import matplotlib.pyplot as plt

def synthetic_data(w,b,num_examples):
    x=torch.normal(0,1,(num_examples,len(w)))
    y=torch.matmul(w,x)+b
    y+=torch.normal(0,0.1,y.shape)
    return x, y.reshape((-1,1))

true_w=torch.tensor([2,-3.4])
true_b=4.2
features,labels=synthetic_data(true_w,true_b,1000)
print("features:",features[0],"labels:",labels[0])
plt.figure(figsize=(3.5,2.5))
plt.scatter(
    features[:, 1].detach().numpy(),
    labels.detach().numpy(),
    s=1
)
plt.show()

def data_iter(batch_size, features, labels):
    num_examples = len(features)
    indices = list(range(num_examples))
    # Randomly shuffle sample indices
    random.shuffle(indices)
    for i in range(0, num_examples, batch_size):
        batch_indices = torch.tensor(
            indices[i : min(i + batch_size, num_examples)]
        )
        yield features[batch_indices], labels[batch_indices]

# 3. Initialize Model Parameters
w = torch.normal(0, 0.01, size=(2, 1), requires_grad=True)
b = torch.zeros(1, requires_grad=True)

def linreg(x,w,b):
    return torch.matmul(x,w)+b

def loss_func(y_hat,y):
    return (y_hat-y.reshape(y_hat.shape))**2/2

def sgd(params,lr,batch_sz):
    with torch.no_grad():
        for param in params:
            param-=lr*param.grad/batch_sz
            param.grad.zero_()

lr=0.03
num_epoch=3
net=linreg
loss=loss_func
batch_size=10

for epoch in range(num_epoch):
    for x,y in data_iter(batch_size,features,labels):
        l=loss(net(x,w,b),y)
        l.sum().backward()
        sgd([w,b],lr,batch_size)

    with torch.no_grad():
        train_l=loss(net(features,w,b),labels)
        print(f"Epoch : {epoch+1} , loss : {float(train_l.mean()):.6f}")

