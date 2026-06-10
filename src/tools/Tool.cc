#include "Tool.h"

cModule* retrieveNode(int moduleNodeId){
    cTopology topo("topo");
    topo.extractByProperty("networkNode");
    cModule *dhost = topo.getNode(moduleNodeId) -> getModule();
    return dhost;
}

double getPosX(int destNodeId){
    cModule* destNodeModule = retrieveNode(destNodeId);
    double destPosX = atof(destNodeModule->getDisplayString().getTagArg("p", 0));
    return destPosX;
}
double getPosY(int destNodeId){
    cModule* destNodeModule = retrieveNode(destNodeId);
    double destPosY = atof(destNodeModule->getDisplayString().getTagArg("p", 1));
    return destPosY;
}

const char* constructNodenameFromId(int nodeId){
    std::string pre("nodes["), su("]");
    std::string id = std::to_string(nodeId);
    std::string nodeName = pre + id + su;
    return nodeName.c_str();
//    return "nodes[" + std::to_string(nodeId) + "]";
}

int getNodeNum(){
    if(nodeNum == -1){
        cTopology topo("topo"); // cTopology 是 OMNeT++ 中用于表示网络拓扑的类
        topo.extractByProperty("networkNode");  // 只有设置了 networkNode 属性的模块才会被包含在拓扑中
        return topo.getNumNodes();
    }
    return nodeNum;
}

int getClusterNum(){
    if(clusterNum == -1){
        calculateClusterNum();
    }
    return clusterNum;
}

int calculateClusterNum(){
	int nodeNum = getNodeNum();
	clusterNum = 13;		// 设置默认值

	// 查找遍历表
	for (const auto& rule: CLUSTER_RULES){
		if (nodeNum <= rule.maxNodeNum){
			clusterNum = rule.clusterNum;
			break;
		}
	}
	return clusterNum;
}

MacAddress resolveMacAddress(const char* nodeMacAddr){
    MacAddress temp;
    for(int i = 0;i < getNodeNum(); i++){
        cModule *dhost = retrieveNode(i);
        if(strcmp(dhost->getFullName(), nodeMacAddr) == 0)
        {
            IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
            temp = (it->getInterface(1))->getMacAddress();
        }
    }
    return temp;
}

MacAddress resolveMacAddress(const int nodeId){
    MacAddress temp;
    for(int i = 0;i < getNodeNum(); i++){
        if(nodeId == i)
        {
            cModule *dhost = retrieveNode(i);
            IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
            temp = (it->getInterface(1))->getMacAddress();
        }
    }
    return temp;
}

Ipv4Address resolveIpv4Address(const char* nodeIpv4Addr){
    Ipv4Address temp;
    for(int i = 0;i < getNodeNum(); i++){
        cModule *dhost = retrieveNode(i);
        if(strcmp(dhost->getFullName(), nodeIpv4Addr) == 0)
        {
            IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
            temp = (it->getInterface(1))->getIpv4Address();
        }
    }
    return temp;
}
