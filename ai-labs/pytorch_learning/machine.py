import torch 
from torch import nn
from d2l import torch as d2l
from torch.utils.data import DataLoader,TensorDataset

n_train , n_test , num_input , batch_sz=20,100,20,
true_w,true_b=torch.ones((num_input,1))*0.01,0.05

def generate_synthetic_data(w,b,num_examples):
    X=torch.normal(0,1,(num_examples,len(w)))
    y=torch.matmul(X,w)+b
    y+=torch.normal(0,0.01,y.shape)
    return X,y.reshape((-1,1))

def create_dataloader(data_arrays,batch_size,is_train=True):
    dataset=TensorDataset(*data_arrays)
    return DataLoader(dataset,batch_size=batch_size,shuffle=is_train)

train_data = generate_synthetic_data(true_w, true_b, n_train)
train_iter = create_dataloader(train_data, batch_sz, is_train=True)

test_data=generate_synthetic_data(true_w,true_b,n_test)
test_iter=create_dataloader(test_data,batch_sz,is_train=True)

def init_params():
    w=torch.normal(0,1,size=(num_input,1),requires_grad=True)
    b=torch.zeros(1,requires_grad=True)
    return [w,b]

def l2_penalty(w):
    return torch.sum(w.pow(2))/2


