import numpy as np
import pandas as pd 
from torch import nn

class HousePrediictModel(nn.Module):
    def __init__(self,input_count):
        super().__init__()
        self.first=nn.Linear(input_count,8)
        self.relu=nn.ReLU()
        self.second=nn.Linear(8,4)
        self.tanx=nn.Tanh()
        self.out=nn.Linear(4,1)

    def forward(self,features):
        first_values=self.first(features)
        first_values = self.first(features)
        first_activated = self.relu(first_values)

        second_values = self.second(first_activated)
        second_activated = self.tanx(second_values)

        return self.out(second_activated)