from torch import nn,optim

class CNN(nn.Module):
    def __init__(self):
        super(CNN, self).__init__()
        # 第一层输入1,输出8，kernel = (1,5), stride = 2, padding = 2？
        self.conv1 = nn.Sequential(       # input shape (1, 1024)
            nn.Conv2d(
                in_channels=1,  # input height
                out_channels=10,  # n_filters
                kernel_size=(2,3),  # filter size
                stride=(1,1),  # filter movement/step
                padding=(2,2),
                # if want same width and length of this image after con2d, padding=(kernel_size-1)/2 if stride=1
            ),  # output shape (512,1,8)
            nn.ReLU(),  # activation
            nn.MaxPool2d(kernel_size=(2,2)),  # choose max value in 2x2 area, output shape (1,256,8)
        )
        # 第二层输入8,输出16，kernel = (1,3), stride = 2, padding = 2？
        self.conv2 = nn.Sequential(  # input shape (1,256,8)
            nn.Conv2d(
                in_channels=10,  # input height
                out_channels=20,  # n_filters
                kernel_size=(2,3),  # filter size
                stride=(1,1),  # filter movement/step
                padding=(2,2),
                # if want same width and length of this image after con2d, padding=(kernel_size-1)/2 if stride=1
            ),  # output shape (1,128,16)
            nn.ReLU(),  # activation
            nn.MaxPool2d(kernel_size= (2,2)),  # output shape (1,64, 16)
            #nn.BatchNorm1d(16)
        )
        # 第二层输入8,输出16，kernel = (1,3), stride = 2, padding = 2？
        self.conv3 = nn.Sequential(  # input shape (1,256,8)
            nn.Conv2d(
                in_channels=20,  # input height
                out_channels=30,  # n_filters
                kernel_size=(2,3),  # filter size
                stride=(1,1),  # filter movement/step
                padding=(2,2),
                # if want same width and length of this image after con2d, padding=(kernel_size-1)/2 if stride=1
            ),  # output shape (1,128,16)
            nn.ReLU(),  # activation
            nn.MaxPool2d(kernel_size= (2,2)),  # output shape (1,64, 16)
            #nn.BatchNorm1d(16)
        )
        # 第二层输入8,输出16，kernel = (1,3), stride = 2, padding = 2？
        self.conv4 = nn.Sequential(  # input shape (1,256,8)
            nn.Conv2d(
                in_channels=30,  # input height
                out_channels=40,  # n_filters
                kernel_size=(2,3),  # filter size
                stride=(2,2),  # filter movement/step
                padding=(2,2),
                # if want same width and length of this image after con2d, padding=(kernel_size-1)/2 if stride=1
            ),  # output shape (1,128,16)
            nn.ReLU(),  # activation
            nn.MaxPool2d(kernel_size= (2,2)),  # output shape (1,64, 16)
            #nn.BatchNorm1d(16)
        )
        self.FC = nn.Linear(20 * 4 * 4, 20)  # fully connected layer, output 4 classes
        self.FC1 = nn.Linear(20, 10)
        #self.out = nn.Linear(1*128, 4)  # fully connected layer, output 4 classes
        self.softmax = nn.Softmax(dim=1)




    def forward(self, x):

        x1 = self.conv1(x)
        # print("经过一层CNN后:",x1.shape)   #50*8*256
        x2 = self.conv2(x1)
        # print("经过两层CNN后:", x2.shape)  #50*16*64
        # x3 = self.conv3(x2)
        # print("经过s三层CNN后:", x3.shape)  #50*32*16
        # x4 = self.conv4(x3)
        # print("经过四层CNN后:", x4.shape)   #50*64*4
        # x5 = self.conv5(x4)
        # # print("经过五层CNN后:", x5.shape)   #50*128*1

        #卷积或者池化之后的tensor的维度为(batchsize，channels，x，y)，其中x.size(0)指batchsize的值，
        # 最后通过x.view(x.size(0), -1)将tensor的结构转换为了(batchsize, channels*x*y)，
        # 即将（channels，x，y）拉直，然后就可以和fc层连接了


        result = x2.view(x2.size(0), -1)  # flatten the output of conv2 to (batch_size, 32 * 7 * 7)
       # print("result:", result.shape)
        FC = self.FC(result)
        FC1 = self.FC1(FC)
       # print("FC:", FC.shape)
        output = self.softmax(FC1)
        #print("output:", output.shape)

        return output # return x for visualization

