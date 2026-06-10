/*
 * NetworkTool.h
 *
 *  Created on: 2023年4月3日
 *      Author: Zhou Yibo
 */

#ifndef TOOLS_TOOL_H_
#define TOOLS_TOOL_H_

#include <omnetpp.h>
#include "inet/linklayer/common/MacAddress.h"
#include "inet/networklayer/contract/ipv4/Ipv4Address.h"
#include "inet/networklayer/contract/IInterfaceTable.h"

using namespace omnetpp;
using namespace inet;

static int nodeNum = -1;
static int clusterNum = -1;

// 存储节点数上限和对应的簇数
struct ClusterRule{
	int maxNodeNum;		// 节点数上限（包含此数量值）
	int clusterNum;		// 对应的簇数
};

// 查找表（必须按照 maxNodeNum 升序排列）
static const std::vector<ClusterRule> CLUSTER_RULES = {
	{10, 2},		// nodeNum <= 10, clusterNum = 2
	{18, 3},		// ...
	{22, 4},		// ...
	{26, 5},		// ...
	{105, 13},		// ...

};

//get node module by nodeId
cModule* retrieveNode(int moduleNodeId);

//get node x coordinate in network simulation
double getPosX(int destNodeId);
//get node y coordinate in network simulation
double getPosY(int destNodeId);

//get node name from id
//example:1 -> "node[1]"
const char* constructNodenameFromId(int nodeId);

//get node num in network
int getNodeNum();

int getClusterNum();

int calculateClusterNum();

//resolve macAddr for given node
//nodeMacAddr : node name
MacAddress resolveMacAddress(const char* nodeMacAddr);
/**
 * resolve macAddr for given node
 * specially used in this network that all node has a unique nodeId
 * nodeId : nodeId
*/
MacAddress resolveMacAddress(const int nodeId);

//resolve ipAddr for given node
//nodeIpv4Addr : node name
Ipv4Address resolveIpv4Address(const char* nodeIpv4Addr);

#endif /* TOOLS_TOOL_H_ */
