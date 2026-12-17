import torch
from torch import nn

def pool2d(X,pool_size,mode='max'):
    p_h,p_w=pool_size
    y=torch.zeros(X.shape[0]-p_h+1,X.shape[1]-p_w+1)
    for i in range(y.shape[0]):
        for j in range(y.shape[1]):
            if mode=='max':
                y[i,j]=X[i:i+p_h,j:j+p_w].max()
            else:
                y[i,j]=X[i:i+p_h,j:j+p_w].mean()
    return y

x=torch.tensor([[0.0,1.0,2.0],[3.0,4.0,5.0],[6.0,7.0,8.0]])
print(pool2d(x,(2,2),'avg'))
