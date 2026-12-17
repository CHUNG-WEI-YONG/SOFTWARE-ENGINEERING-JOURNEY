import torch 
from torch import nn

def comp_conv2d(conv2d,X):
    X=X.reshape((1,1)+X.shape)
    Y=conv2d(X)
    return Y.reshape(Y.shape[2:])

con2v=nn.Conv2d(1,1,kernel_size=(5,3),padding=(2,1),stride=2)
X=torch.randn(size=(8,8))
print(comp_conv2d(con2v,X).shape)
