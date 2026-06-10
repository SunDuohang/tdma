
#include "inet/applications/udpapp/UdpBasicApp.h"
#include "MyUdpApp.h"

using namespace inet;

Define_Module(MyUdpApp);
/**
 *  自定义应用层模块，继承自UdpBasicApp
 *  */

//选择目的地址
L3Address MyUdpApp::chooseDestAddr(){
    int destAddrId = getDestAddrId();
    destIndex = checkDestId(destAddrId);
    if (destAddresses[destIndex].isUnspecified() || destAddresses[destIndex].isLinkLocal()) {
        L3AddressResolver().tryResolve(destAddressStr[destIndex].c_str(), destAddresses[destIndex]);
    }
    return destAddresses[destIndex];
}
//检查目的地地址索引是否合理
int MyUdpApp::checkDestId(int destId){
    if(destId<destAddresses.size() && destId>=0){
        return destId;
    }
    EV<<"wrong destId:"<<destId<<" , set to zero."<<endl;
    destId = 0;
    return destId;
}
//获取目的地址索引
int MyUdpApp::getDestAddrId(){
    //reset pointer to start point -1
    if(destAddrPointer>=destAddrs.size()){
        destAddrPointer=-1;
    }
    destAddrPointer++;
    return destAddrs[destAddrPointer];
}

