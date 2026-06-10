/*
 * DataTemplate.cc
 *
 *  Created on: 2022年5月16日
 *      Author: 45423
 */
#include "DataTemplate.h"
#include <fstream>
using namespace std;
void DataTemplate::createNodeFile(int nodeNum){
    ofstream ofs;
    ofs.open("../simulations/output/nodes_"+std::to_string(nodeNum)+"_data.txt",ios::trunc);

    ofs<<1<<endl;
    ofs<<nodeId<<endl;//节点编号
    ofs<<1<<endl;
    ofs<<nodeRole<<endl;//节点身份
    ofs<<1<<endl;
    ofs<<posx<<","<<-posY<<endl;//节点坐标
    ofs<<1<<endl;
    ofs<<workStatus<<endl;//工作状态
    ofs<<1<<endl;
    ofs<<accessTime<<endl;//入网时间
    ofs<<1<<endl;
    ofs<<frequencyCurrent<<endl;//当前频段
    ofs<<1<<endl;
    if(nodeId==11){
        ofs<<1<<endl;//当前簇编号
    }else if(nodeId==17){
        ofs<<4<<endl;//当前簇编号
    }else{
        ofs<<currentCluster<<endl;//当前簇编号
    }

    int detectFreSize = sizeof(frequencyDetect)/sizeof(frequencyDetect[0]);
    ofs<<1<<endl;
    for(int i=0;i<detectFreSize-1;i++){
        ofs<<frequencyDetect[i]<<",";
    }
    ofs<<frequencyDetect[detectFreSize-1]<<endl;//频谱感知

    int predictFreSize = sizeof(frequencyPredict)/sizeof(frequencyPredict[0]);
    ofs<<1<<endl;
    for(int i=0;i<predictFreSize-1;i++){
        ofs<<frequencyPredict[i]<<",";
    }
    ofs<<frequencyPredict[predictFreSize-1]<<endl;//频谱预测

    ofs<<1<<endl;
    ofs<<frequencyDecision<<endl;//智能决策
    ofs<<1<<endl;
    ofs<<load<<endl;//负载
    ofs<<1<<endl;
    ofs<<energy<<endl;//电量
    ofs<<1<<endl;
    ofs<<beamAzimuth<<endl;//波束方向
    ofs<<1<<endl;
    ofs<<simTime<<endl;//仿真时间
    ofs<<1<<endl;
    ofs<<dataRate<<endl;//发送速率

    int assignedSlotSize = sizeof(assignedSlots)/sizeof(assignedSlots[0]);
    ofs<<1<<endl;
    for(int i=0;i<assignedSlotSize-1;i++){
        ofs<<assignedSlots[i]<<",";
    }
    ofs<<assignedSlots[assignedSlotSize-1]<<endl;//已分时隙

    int remainingSlotSize = sizeof(remainingSlots)/sizeof(remainingSlots[0]);
    ofs<<1<<endl;
    for(int i=0;i<remainingSlotSize-1;i++){
        ofs<<(int)(remainingSlots[i]/4*3)<<",";
    }
    ofs<<(int)(remainingSlots[remainingSlotSize-1]/4*3)<<endl;//分给自己的时隙

    int totalPDRSize = totalPDR.size();
    if(totalPDRSize==0){
        ofs<<totalPDRSize<<endl;
    }else{
        ofs<<1<<endl;
        for(int i=0;i<totalPDRSize-1;i++){
            ofs<<totalPDR[i].ratio<<",";
        }
        ofs<<totalPDR[totalPDRSize-1].ratio<<endl;//总包到达率
    }

    int totalDelaySize = totalDelay.size();
    if(totalDelaySize==0){
        ofs<<totalDelaySize<<endl;
    }else{
        ofs<<1<<endl;
        for(int i=0;i<totalDelaySize-1;i++){
            ofs<<totalDelay[i].delay<<",";
        }
        ofs<<totalDelay[totalDelaySize-1].delay<<endl;//总时延
    }

    int priorDelaySize = priorDelay.size();
    ofs<<priorDelaySize<<endl;
    for(int i=0;i<priorDelaySize;i++){
        ofs<<priorDelay[i].priorLevel<<","<<priorDelay[i].delay<<endl;//各优先级时延
    }

    int rtPathSize = routingPath.size();
    ofs<<rtPathSize<<endl;
    for(int ivector=0;ivector<rtPathSize;ivector++){
        int vectorLength = routingPath[ivector].size();
        for(int ihop=0;ihop<vectorLength-1;ihop++){
            ofs<<routingPath[ivector][ihop]<<",";
        }
        ofs<<routingPath[ivector][vectorLength-1]<<endl;//路由信息
    }
}

void DataTemplate::createInterfereFile(int nodeNum){
    ofstream ofs;
    ofs.open("../simulations/output/nodes_"+std::to_string(nodeNum)+"_data.txt",ios::trunc);

    ofs<<1<<endl;
    ofs<<nodeId<<endl;//节点编号
    ofs<<1<<endl;
    ofs<<nodeRole<<endl;//节点身份
    ofs<<1<<endl;
    ofs<<posx<<","<<-posY<<endl;//节点坐标
    ofs<<1<<endl;
    ofs<<1<<endl;//工作状态
}
