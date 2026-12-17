import torch
import os
import pandas as pd

os.makedirs(os.path.join("..",'data'),exist_ok=True)
data_file=os.path.join("..","data","house_tiny.csv")
# with open (data_file,'w') as f:
#     f.write('NumRooms,Alley,Price\n')
#     f.write("NA,Pave,12500\n")
#     f.write("2,NA,12900\n")
#     f.write("1,NA,10000\n")
#     f.write("NA,NA,30000\n")

data=pd.read_csv(data_file)
print(data)
inputs , outpust=data.iloc[:,0:1],data.iloc[:,2]
name=data.iloc[:,1]
inputs=inputs.fillna(inputs.mean())
print(inputs)
name=pd.get_dummies(name,dummy_na=True)
print(name)
print(inputs.sum())
