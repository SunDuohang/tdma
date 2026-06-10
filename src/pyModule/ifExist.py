
freList = [0,1,2,3,4]

def ifExist(nodeId,fre):
    flag = True
    for index, frequency in enumerate(freList):
         if(index!=nodeId and frequency==fre):
             fre = freList[nodeId]
             flag = False
             break
    if(fre==5 or fre==6):
        fre = freList[nodeId]
        flag = False
    if(flag):
        freList[nodeId] = fre
    return fre

def readFre(chId):
    return freList[chId]

def readAllCLuFre():
    return freList
            