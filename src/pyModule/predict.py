# import scipy.io as sio
# import torch
def predict(data):
    import torch
    import LSTM
    # 鐎规矮绠熺敮鎼佸櫤
    node_num = 1
    freq_num = 10
    seq_len = 20
    input_size = node_num * freq_num  # 鏉堟挸鍙嗙紒鏉戝
    hidden_num = 100  # 闂呮劘妫岀仦鍌滄畱缂佹潙瀹�
    layer_num = 1  # 娑擄拷閸忓崬鍤戠仦渚篠TM
    output_size = node_num * freq_num
    
    
    model = LSTM.LSTM(input_size, hidden_num, layer_num,output_size)
    model.load_state_dict(torch.load(r'D:\ProgramData\omnetpp-5.6.2\OMNetWorkspace\tdma-origin\src\pyModule\tfdata_lsdec.pth'))
    data = torch.tensor(data, dtype=torch.float32)
    data = data.reshape(seq_len,node_num * freq_num)
    data = data.float().unsqueeze(1)
    data = (data + 0.5) / 2
    # # print('data',data)
    freq = model(data)
    # # print('freq', freq)
    pre_unnom = ((freq * 2) - 0.5)
    # # print('pre_unnom', pre_unnom)
    pre = (pre_unnom.round()).long()
    # # print('pre', pre)
    fre_l = sum(pre.tolist(), [])
    # print(fre_l)
    return fre_l


# if __name__ == '__main__':
#     data = [1]*200
#
#     freq = decision(data)
#     print(freq)