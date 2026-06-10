/*
 * Distribution.h
 *
 *  Created on: 2023年4月11日
 *      Author: Zhou Yibo
 */

#ifndef DISTRIBUTION_DISTRIBUTION_H_
#define DISTRIBUTION_DISTRIBUTION_H_

#include <omnetpp.h>
#include <fstream>
#include "../tools/Tool.h"
#include "inet/mobility/single/DirectionalMobility.h"

using namespace omnetpp;


// node distribution mode
// 节点分布的方式，固定位置、用户指定位置、随机位置分布
enum DistributionMode{
    Fixed = 0, // fixed node position
    Designated = 1, // node position designated by user
    Random = 2 //generate node position randomly
};

/**
 * used to generate each nodes' position according to different distribution mode choice
 */
class Distribution : public cSimpleModule{
private:
    cModule** nodes;
    // 节点Mobility模块，节点初始化后仅修改displayString无法直接切换位置，需要通过mobility进行刷新。
    DirectionalMobility** mobility;
    // 节点Wlan模块，由于变节点数量后，部分参数无法在ini文件中直接指定，因此 需要在这里修改，
    cModule** wlan;
    bool readFromCache;

    void initNodesAndMobility();
    void initInterfereNodes();

    // select different distribution according to distribution mode
    void generateDistribution();

    void initWlanSetting();

    // set different fixed distribution according to node num
    void generateFixedDistribution();
    void generateFixedInterfereDistribution();
    // let user designated node position
    void generateDesignatedDistribution();
    // set random distribution according to node num
    void generateRandomDistribution();

    std::string getMobilityPath(cModule* node);
    std::string getWlanPath(cModule* node);
    std::string getPositionFilePath();
    std::string getDisplayStringFromPosition(int x, int y);
protected:
    void initialize() override;
    DistributionMode distributionMode;
    int nodeNum;
};


#endif /* DISTRIBUTION_DISTRIBUTION_H_ */

