# import scipy.io as sio
# import torch
def decision(data):
    import torch
    import cnn
    import numpy as np
    # print(data)
    # model = torch.load('D:\project\omnetpp_workspace\tdma\src\pyModule\de_cnn.pth')
    model = cnn.CNN()
    model.load_state_dict(torch.load(r'D:\ProgramData\omnetpp-5.6.2\OMNetWorkspace\tdma-origin\src\pyModule\de_cnn.pth'))
    data = torch.tensor(data, dtype=torch.float32)
    data = data.reshape(8,10)
    # print('data',data)
    data = data.float().unsqueeze(0)
    data = data.unsqueeze(0)
    # print('data', data)
    freq_m = model(data)
    # print('freq_m', freq_m)
    freq = (freq_m.argmax(dim=1)).item()
    # print('freq', freq)
    return freq
    # return 0


# if __name__ == '__main__':
    # data = sio.loadmat(r'F:\my_py_project\cnn_decision\cnn_decision_data.mat')
    # train_data = torch.tensor(data['trainHdata'])
    # train_data = train_data.float().unsqueeze(1)
    # for i,data in enumerate(train_data):
    # #for i, data in enumerate(train_loader):
    #     inputs  = data
    #     # inputs = inputs.unsqueeze(1)
    #     freq = decision(data)
    #     print(freq)
