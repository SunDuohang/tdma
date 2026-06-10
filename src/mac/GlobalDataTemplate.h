/*
 * GlobalDataTemplate.h
 *
 *  Created on: 2022年5月16日
 *      Author: 45423
 */

#ifndef MAC_GLOBALDATATEMPLATE_H_
#define MAC_GLOBALDATATEMPLATE_H_
#include <stdio.h>
#include "inet/common/INETDefs.h"
using namespace inet;
using namespace std;
#define NODE_NUM 24
struct StreamPair{
    int srcNodeId;
    int destNodeId;
};

class GlobalDataTemplate{
protected:
    vector<StreamPair*> pair;//节点收发对
    vector<vector<int>> netLinkStatus;//网络连通状态
    vector<vector<int>> nodesOccupy;
public:
    void createNetworkGlobalFile();

    void addPair(StreamPair* pairStream){
        pair.push_back(pairStream);
    }
    void setLinkStatus(vector<vector<int>> linkStatus){
        netLinkStatus = linkStatus;
    }

    const vector<vector<int> >& getNodesOccupy() const {
        return nodesOccupy;
    }

    void setNodesOccupy(const vector<vector<int> > &nodesOccupy) {
        this->nodesOccupy = nodesOccupy;
    }
};


#endif /* MAC_GLOBALDATATEMPLATE_H_ */
