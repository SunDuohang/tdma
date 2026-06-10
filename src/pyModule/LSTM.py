import torch.nn as nn
import torch
import numpy as np
import torch.nn as nn
import torch
import numpy as np
import torch.nn.functional as F

class LSTM(nn.Module):
    def __init__(self, input_size, hidden_num, layer_num,output_size):
        super(LSTM,self).__init__()
        self.hidden_dim = hidden_num
        self.layer_dim = layer_num

        self.lstm = nn.LSTM(input_size,hidden_num,layer_num,batch_first=False)
        self.fc1 = nn.Linear(hidden_num, output_size)
        self.sm = nn.Sigmoid()


    def forward(self,x):
        # print("原始数据：",x,x.shape)
        #初始化隐层状态全为0
        #(num_directions*layer_dim,batch_size,hidden_dim)
        h_0 = torch.zeros(self.layer_dim,x.size(1),self.hidden_dim).requires_grad_()
        #初始化cell state
        c_0 = torch.zeros(self.layer_dim,x.size(1),self.hidden_dim).requires_grad_()
        x = x.float()
        lstm_out ,( h_n,c_n ) = self.lstm(x, (h_0.detach() , c_0.detach()))

        fc1_out = self.fc1(lstm_out[-1,:,:])  #只需要最后一个输出状态

        result = self.sm(fc1_out)
        result = result.squeeze(-1)
        return result