/*
 * DataTemplate.h
 *
 *  Created on: 2022年5月16日
 *      Author: 45423
 */

#ifndef MAC_DATATEMPLATE_H_
#define MAC_DATATEMPLATE_H_

#include <stdio.h>
#include "inet/common/INETDefs.h"
using namespace inet;
using namespace std;
#define FREQUENCY_TOTAL 10
#define FRAME_TOTAL 20

//节点位置
struct NodeLocation{
    double nodePosX;
    double nodePosY;
};
//时隙使用情况
struct SlotUsage{
    int frameIndex;
    int slotNum;
};
//包到达率
struct PacketDelivery{
    double time;
    double ratio;
};
//包投递时延
struct PacketDelay{
    int priorLevel;
    double time;
    double delay;
};

class DataTemplate{
protected:
    int nodeId;//节点编号
    int nodeRole;//节点身份
    NodeLocation nodeLocation;//节点位置
    double posx;
    double posY;
    int workStatus;//节点工作状态
    double accessTime;//入网时间
    int frequencyCurrent;//当前频段
    int currentCluster;//当前簇编号
    int frequencyDetect[FREQUENCY_TOTAL];//频谱感知
    int frequencyPredict[FREQUENCY_TOTAL];//频谱预测
    int frequencyDecision;//智能决策
    double load;//负载
    double energy;//电量
    double beamAzimuth;//波束方向
    double simTime;//仿真时间
    double dataRate;//发送速率
    int assignedSlots[FRAME_TOTAL];//已分时隙
    int remainingSlots[FRAME_TOTAL];//剩余时隙
    vector<PacketDelivery> totalPDR;//总投递率
    vector<PacketDelay> totalDelay;//总时延
    vector<PacketDelay> priorDelay;//各优先级时延
    vector<vector<double>> routingPath;//路由表

public:

    //创建文件
    void createNodeFile(int nodeNum);
    void createInterfereFile(int nodeNum);

    void setFrequencyDetect(int index,int frequency){
        frequencyDetect[index] = frequency;
    }

    void setFrequencyPredict(int index,int frequency){
        frequencyPredict[index] = frequency;
    }

    void setAssignedSlots(int index,int slotNum){
        assignedSlots[index] = slotNum;
    }

    void setRemainingSlots(int index,int slotNum){
        remainingSlots[index] = slotNum;
    }

    double getAccessTime() const {
        return accessTime;
    }

    void setAccessTime(double accessTime) {
        this->accessTime = accessTime;
    }


    double getBeamAzimuth() const {
        return beamAzimuth;
    }

    void setBeamAzimuth(double beamAzimuth) {
        this->beamAzimuth = beamAzimuth;
    }

    int getCurrentCluster() const {
        return currentCluster;
    }

    void setCurrentCluster(int currentCluster) {
        this->currentCluster = currentCluster;
    }

    double getDataRate() const {
        return dataRate;
    }

    void setDataRate(double dataRate) {
        this->dataRate = dataRate;
    }

    double getEnergy() const {
        return energy;
    }

    void setEnergy(double energy) {
        this->energy = energy;
    }

    int getFrequencyCurrent() const {
        return frequencyCurrent;
    }

    void setFrequencyCurrent(int frequencyCurrent) {
        this->frequencyCurrent = frequencyCurrent;
    }

    int getFrequencyDecision() const {
        return frequencyDecision;
    }

    void setFrequencyDecision(int frequencyDecision) {
        this->frequencyDecision = frequencyDecision;
    }

    double getLoad() const {
        return load;
    }

    void setLoad(double load) {
        this->load = load;
    }

    int getNodeId() const {
        return nodeId;
    }

    void setNodeId(int nodeId) {
        this->nodeId = nodeId;
    }

    const NodeLocation& getNodeLocation() const {
        return nodeLocation;
    }

    void setNodeLocation(const NodeLocation &nodeLocation) {
        this->nodeLocation = nodeLocation;
    }

    int getNodeRole() const {
        return nodeRole;
    }

    void setNodeRole(int nodeRole) {
        this->nodeRole = nodeRole;
    }

    vector<PacketDelay> getPriorDelay() const {
        return priorDelay;
    }

    void setPriorDelay(vector<PacketDelay> priorDelay) {
        this->priorDelay = priorDelay;
    }

    vector<vector<double> > getRoutingPath() const {
        return routingPath;
    }

    void setRoutingPath(vector<vector<double>> routingPath) {
        this->routingPath = routingPath;
    }

    double getSimTime() const {
        return simTime;
    }

    void setSimTime(double simTime) {
        this->simTime = simTime;
    }

    vector<PacketDelay> getTotalDelay() const {
        return totalDelay;
    }

    void setTotalDelay(vector<PacketDelay> totalDelay) {
        this->totalDelay = totalDelay;
    }

    vector<PacketDelivery> getTotalPdr() const {
        return totalPDR;
    }

    void setTotalPdr(vector<PacketDelivery> totalPdr) {
        totalPDR = totalPdr;
    }

    int getWorkStatus() const {
        return workStatus;
    }

    void setWorkStatus(int workStatus) {
        this->workStatus = workStatus;
    }

    double getPosY() const {
        return posY;
    }

    void setPosY(double posY) {
        this->posY = posY;
    }

    double getPosx() const {
        return posx;
    }

    void setPosx(double posx) {
        this->posx = posx;
    }
};



#endif /* MAC_DATATEMPLATE_H_ */
