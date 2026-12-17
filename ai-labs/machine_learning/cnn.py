import torch 
from torch import nn

def corr2d(X,K):
    h,w=K.shape
    Y=torch.zeros((X.shape[0]-h+1,X.shape[1]-w+1))
    for i in range(Y.shape[0]):
        for j in range(Y.shape[1]):
            Y[i,j]=(X[i:i+h,j:j+w]*K).sum()

    return Y

class Conv2D(nn.Module):
    def __init__(self,kernel_size):
        super().__init__()
        self.weight=nn.Parameter(torch.randn(kernel_size))
        self.bias=nn.Parameter(torch.zeros(1))

    def forward(self,X):
        return corr2d(X,self.weight)+self.bias

X=torch.ones(6,8)
X[:,2:6]=0
k=torch.tensor([[1.0,-1.0]])
Y=corr2d(X,k)


con2v=nn.Conv2d(1,1,(1,2),bias=False)
X=(X.reshape(1,1,6,8))
Y=Y.reshape(1,1,6,7)

for i in range(10):
    Y_hat=con2v(X)
    l=(Y_hat-Y)**2
    con2v.zero_grad()
    l.sum().backward()
    con2v.weight.data[:]-=3e-2 * con2v.weight.grad
    if(i+1)%2==0:
        print(f'batch {i+1},loss {l.sum():3f}')

con2v.weight.data.reshape((1,2))

