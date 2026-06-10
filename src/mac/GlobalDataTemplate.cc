/*
 * GlobalDataTemplate.cc
 *
 *  Created on: 2022年5月16日
 *      Author: 45423
 */
#include "GlobalDataTemplate.h"
#include <fstream>
using namespace std;
void GlobalDataTemplate::createNetworkGlobalFile(){
    ofstream ofs;
    ofs.open("D:\\workspace\\OMNeT\\tdmaOrigin\\LinkConfigurationInformation\\gloabl_data.txt",ios::trunc);

    int pairLength = pair.size();
    ofs<<pairLength<<endl;
    for(int i=0;i<pairLength;i++){
        ofs<<pair[i]->srcNodeId<<","<<pair[i]->destNodeId<<endl;//节点收发对
    }

    ofs<<1<<endl;		// ?
    ofs<<0.916<<endl;   //一跳入网节点占比

    int linkStatusSize = netLinkStatus.size();
    ofs<<linkStatusSize<<endl;
    for(int ivector=0;ivector<linkStatusSize;ivector++){
        int vectorLength = netLinkStatus[ivector].size();
        for(int iedge=0;iedge<vectorLength-1;iedge++){
            ofs<<netLinkStatus[ivector][iedge]<<",";
        }
        ofs<<netLinkStatus[ivector][vectorLength-1]<<endl;//链路连通关系
    }

    int nodesOccupySize = nodesOccupy.size();
    ofs<<2<<endl;
    for(int ivector=0;ivector<2;ivector++){
        int vectorLength = nodesOccupy[ivector].size();
        for(int islot=0;islot<vectorLength-1;islot++){
            ofs<<nodesOccupy[ivector][islot]<<",";
        }
        ofs<<nodesOccupy[ivector][vectorLength-1]<<endl;//节点时隙占用
    }

}




