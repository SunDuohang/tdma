//
// Copyright (C) 2013 OpenSim Ltd
//
// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU Lesser General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this program; if not, see <http://www.gnu.org/licenses/>.
//
// author: Zoltan Bojthe
//

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fstream>
#include <algorithm>
#include "../scheduler/TdmaScheduler.h"
#include "TdmaMac.h"
#include "MacFrame_m.h"
#include "inet/common/INETUtils.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolGroup.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/acking/AckingMac.h"
#include "inet/linklayer/acking/AckingMacHeader_m.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/networklayer/contract/ipv4/Ipv4Address.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/common/packet/chunk/BitsChunk.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/physicallayer/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/unitdisk/UnitDiskPhyHeader_m.h"
//3.15
#include "inet/mobility/single/DirectionalMobility.h"

#include "inet/transportlayer/udp/UdpHeader_m.h"

using namespace inet;
using namespace inet::physicallayer;

Define_Module(TdmaMac);
/**
 * tdmamac类，包含各种包的收发处理、时隙调度安排、路由算法、分簇组网功能、干扰自规避功能�?
 *  */
TdmaMac::TdmaMac() {
}

TdmaMac::~TdmaMac() {
	schedule.clear();
	cancelAndDelete(transmissionSelfMessage);
	cancelAndDelete(inClusterTransmissionSelfMessage);
	cancelAndDelete(ctrlSelfMessage);
	cancelAndDelete(inClusterCtrlSelfMessage);
	cancelAndDelete(gapSelfMessage);

	cancelAndDelete(accessSelfMessage);
	cancelAndDelete(resetAccessSelfMessage);
	cancelAndDelete(setChannelMessage);

	cancelAndDelete(accessDirectedSelfMessage);
	cancelAndDelete(resetDirectedAccessSelfMessage);
	cancelAndDelete(transAccessFrameSelfMessage);
	cancelAndDelete(updateCHPicSelfMessage);
	cancelAndDelete(updatePicSelfMessage);
	cancelAndDelete(updateNodeToCHPicSelfMessage);

	cancelAndDelete(accessSidelobeSelfMessage);
	cancelAndDelete(resetSidelobeAccessSelfMessage);
	cancelAndDelete(transSidelobeAccessFrameSelfMessage);
	cancelAndDelete(updateSidelobeCHPicSelfMessage);
	cancelAndDelete(updateSidelobePicSelfMessage);

	cancelAndDelete(setNodesFrequencyToCommonMessage);
	cancelAndDelete(setNodesFrequencyToDesignedMessage);

	cancelAndDelete(updateSltAlocSelfMessage);
	cancelAndDelete(updateFormerSltAlocSelfMessage);
	cancelAndDelete(updateLaterSltAlocSelfMessage);
	cancelAndDelete(BRPSltAlocSelfMessage);
}

/**移植及修改动态资源分配相关的数据结构等内�?*/

//初始化网络各节点初始频段为公共频�?
void TdmaMac::initNodesFrequency() {
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	EV << "restore nodes[" << nodeId << "]'s channel number to common channel number[" << COMMON_FREQUENCY << "]." << endl;
	for (int i = 0; i < topo.getNumNodes(); i++) {
		cModule *dhost = topo.getNode(i)->getModule();
		const char *nodeIpv4Addr = ("nodes" + std::to_string(nodeId)).c_str();
		if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
			Ieee80211Radio *item = dynamic_cast<Ieee80211Radio*>(dhost->getModuleByPath(".wlan[0].radio"));
			item->setChannelNumber(COMMON_FREQUENCY); //初始化为公共频段
		}
	}
}
//设置节点编号为指定频段�?
void TdmaMac::setNodeFrequency(int currNodeId, int designedFrequency) {
	EV << "set nodes[" << currNodeId << "]'s channel number to designed number[" << designedFrequency << "]." << endl;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (int i = 0; i < topo.getNumNodes(); i++) {
		cModule *dhost = topo.getNode(i)->getModule();
		const char *nodeIpv4Addr = ("nodes" + std::to_string(currNodeId)).c_str();
		if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
			Ieee80211Radio *item = dynamic_cast<Ieee80211Radio*>(dhost->getModuleByPath(".wlan[0].radio"));
			item->setChannelNumber(designedFrequency); //设置为对应频�?
		}
	}
}
//初始化分簇结果表
//initialize nodeList
void TdmaMac::initNodeListForAccessing() {
	for (int i = 0; i < 7; i++) {
		nodeListForAccessing[i].clusterHeadId = INVALID_NODE_ENTRY; //簇头编号
		nodeListForAccessing[i].nodeOriginalId = INVALID_NODE_ENTRY; //节点原编�?
		nodeListForAccessing[i].virtualNodeId = i; //虚拟节点编号
		nodeListForAccessing[i].isValid = false; //是否有效
		nodeListForAccessing[i].isOneHop = false; //是否一跳节�?
	}
}
void TdmaMac::initNodeListForTC() {
	for (int i = 0; i < 7; i++) {
		nodeListForTC[i].clusterHeadId = INVALID_NODE_ENTRY;
		nodeListForTC[i].nodeOriginalId = INVALID_NODE_ENTRY;
		nodeListForTC[i].virtualNodeId = i;
		nodeListForTC[i].isValid = false;
		nodeListForTC[i].isOneHop = false;
	}
}
//展示分簇结果�?
//display nodeListForAccessing
void TdmaMac::displayNodeList() {
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			std::cout << "+++++++++++++++++++++++++++++++++++++++++" << endl;
			std::cout << "dispaly nodelist of nodeId:" << nodeId << endl;
			std::cout << "the virtual nodeId is:" << nodeListForAccessing[iEntry].virtualNodeId << endl;
			std::cout << "the original nodeId is:" << nodeListForAccessing[iEntry].nodeOriginalId << endl;
			std::cout << "the cluster nodeId is:" << nodeListForAccessing[iEntry].clusterHeadId << endl;
			if (nodeListForAccessing[iEntry].isOneHop) {
				std::cout << "this is a 1-hop node." << endl;
			} else {
				std::cout << "this is a 2-hop node." << endl;
			}
		} else {
			std::cout << "+++++++++++++++++++++++++++++++++++++++++" << endl;
			std::cout << "ignoring an inValid nodeEntry." << endl;
		}
	}
	std::cout << "+++++++++++++++++++++++++++++++++++++++++" << endl;
}
//将当前结果拷贝（暂时无用�?
void TdmaMac::copyNodeListInThisRound(int maxRound) {
	//get current frame index
	if (isClusterHead(nodeId)) {
		initInClusterNodeTab();
		for (int iEntry = 0; iEntry < 7; iEntry++) {
			nodeListForTC[iEntry].clusterHeadId = nodeListForAccessing[iEntry].clusterHeadId;
			nodeListForTC[iEntry].nodeOriginalId = nodeListForAccessing[iEntry].nodeOriginalId;
			nodeListForTC[iEntry].virtualNodeId = nodeListForAccessing[iEntry].virtualNodeId;
			nodeListForTC[iEntry].isValid = nodeListForAccessing[iEntry].isValid;
			nodeListForTC[iEntry].isOneHop = nodeListForAccessing[iEntry].isOneHop;
		}
		for (int iEntry = 0; iEntry < 7; iEntry++) {
			inClusterNode_Tab[iEntry].C_head_ID = nodeListForAccessing[iEntry].clusterHeadId;
			inClusterNode_Tab[iEntry].I_real_ID = nodeListForAccessing[iEntry].nodeOriginalId;
			inClusterNode_Tab[iEntry].I_virtual_ID = nodeListForAccessing[iEntry].virtualNodeId;
			inClusterNode_Tab[iEntry].I_SEQ = nodeListForAccessing[iEntry].clusterHeadId;
		}

		inClusterNode_Tab[7].C_head_ID = nodeId;
		inClusterNode_Tab[7].I_real_ID = nodeId;
		inClusterNode_Tab[7].I_virtual_ID = 7;
		inClusterNode_Tab[7].I_SEQ = nodeId;
	}
}
//各簇头将分簇结果发给调度�?
void TdmaMac::sendClusterNodesToScheduler() {
	vector<int> currentClusterNodes;
	EV << "------------------------------------------" << endl;
	EV << "nodes[" << nodeId << "] start sending cluster nodes to scheduler." << endl;
	currentClusterNodes.push_back(nodeId); //0号元素一定是簇首元素
	int count = 0;
	for (int inode = 0; inode < 7; inode++) {
		if (nodeListForAccessing[inode].isValid) {
			currentClusterNodes.push_back(nodeListForAccessing[inode].nodeOriginalId);
			EV << "node index:" << count + 1 << " is nodes[" << nodeListForAccessing[inode].nodeOriginalId << "]." << endl;
			count++;
		} else { //no more valid nodes
			break;
		}
	}
	EV << "nodes[" << nodeId << "] done sending cluster nodes to scheduler, num is:" << count + 1 << endl;
	scheduler->setClusterGroupNodes(nodeId, currentClusterNodes);
	EV << "------------------------------------------" << endl;
}

/**
 * 功能函数或者辅助函�?
 */
void TdmaMac::initialize(int stage) {
	MacProtocolBase::initialize(stage);
	if (stage == INITSTAGE_LOCAL) {
		//getting following parameters,some are default
		frameLength = par("frameLength");
		slotDuration = par("slotDuration");
		bitrate = par("bitrate");
		headerLength = par("headerLength");
		promiscuous = par("promiscuous");
		fullDuplex = par("fullDuplex");
		useAck = false;
		ackTimeout = par("ackTimeout");
		numRetries = par("numRetries");
		hopWeight = par("hopWeight");
		loadWeight = par("loadWeight");
		snrWeight = par("snrWeight");
		energyWeight = par("energyWeight");

		startTime = 0.5 * frameLength * slotDuration;

		// 初始化网络中节点�?
		nodeNum = getAncestorPar("nodeNum");	// N_ch + N_ord + N_interfere
		interfereId[0] = nodeNum - 2;
		interfereId[1] = nodeNum - 1;

		//subscribe radio and scheduler
		cModule *radioModule = gate("lowerLayerOut")->getPathEndGate()->getOwnerModule();
		radioModule->subscribe(IRadio::transmissionStateChangedSignal, this);
		radio = check_and_cast<IRadio*>(radioModule);
		transmissionState = IRadio::TRANSMISSION_STATE_UNDEFINED;
		//schedule queue used for sending pkts
		txQueue = check_and_cast<queueing::IPacketQueue*>(getSubmodule("queue"));
		schedule.resize(frameLength, -1);

		int nodeSlotSize = 40;
		space = 0;
		range = 300;

		slotAssignment.resize(nodeSlotSize, -1);
		scheduler = getModuleFromPar<TdmaScheduler>(par("scheduler"), this);
		//        3.15
		mobility = getModuleFromPar<DirectionalMobility>(par("mobility"), this);
		//        3.26
//        basegainMode =  getModuleFromPar<AxiallySymmetricAntenna>(par("basegainMode"), this);
//        basegainMode -> gotBaseGainMode(0);
		//TEST-use oringinal nodeId as the assigned nodeId
		const char *myId = getParentModule()->getParentModule()->getName();
		string myIdStr = myId;
		int myResolveId = atoi(myIdStr.substr(5).c_str());
//		std::cout << "myIdStr: " << myIdStr.c_str() << endl;
		cModule *node = getParentModule()->getParentModule();
		nodeId = node->par("nodeId");
		//Id of this mac layer as obtained by the scheduler
//		std::cout << "TdmaMac: Registered mac as Node myResolveId #" << myResolveId << endl;
//		std::cout << "TdmaMac: Registered mac as Node nodeId #" << nodeId << endl;
		nodeId = scheduler->registerClient(this, myResolveId, 0, 0, 0, 0);
//		std::cout << "TdmaMac: Registered mac as Node nodeId #" << nodeId << endl;

		clusterNum = getClusterNum();
		initClusterRole();

		//5-17 获取节点收发对并发送给scheduler存储
		int destNodeId = par("destNodeId");
		if (destNodeId != -1) {
//            cout<<"nodes["<<nodeId<<"]'s destNodeId is nodes["<<destNodeId<<"]."<<endl;
			scheduler->addStreamPair(nodeId, destNodeId);
		}
		//5-20
		if (nodeId == 4 || nodeId == 20) {        //仅初始化4�?0
			initSlotOccupy();
		}

		transmissionSelfMessage = new cMessage("transmission"); //Self message to recognize timeouts
		inClusterTransmissionSelfMessage = new cMessage("inClusterTransmission");
		ctrlSelfMessage = new cMessage("ctrlMsg");
		inClusterCtrlSelfMessage = new cMessage("inClusterCtrlMsg");
		gapSelfMessage = new cMessage("gapMsg");
		accessSelfMessage = new cMessage("accessMsg");
		resetAccessSelfMessage = new cMessage("resetMsg");
		setChannelMessage = new cMessage("setChannelMsg");
		setChannel2SelfMessage = new cMessage("setChannel2SelfMsg");

		accessDirectedSelfMessage = new cMessage("accessDirectedMsg");
		resetDirectedAccessSelfMessage = new cMessage("resetDirectedMsg");
		transAccessFrameSelfMessage = new cMessage("transDirectedMsg");

		updateCHPicSelfMessage = new cMessage("updateCHPic");
		updatePicSelfMessage = new cMessage("updatePic");
		updateNodeToCHPicSelfMessage = new cMessage("updatePicToCH");

		accessSidelobeSelfMessage = new cMessage("accessSidelobeMsg");
		resetSidelobeAccessSelfMessage = new cMessage("resetSidelobeMsg");
		transSidelobeAccessFrameSelfMessage = new cMessage("transSidelobeMsg");
		updateSidelobeCHPicSelfMessage = new cMessage("updateSidelobeCHPic");
		updateSidelobePicSelfMessage = new cMessage("updateSidelobePic");
		callPyForPreAndDecMessage = new cMessage("callPyForPreAndDec");

		// clean the route table wlan interface entry
		ift = getModuleFromPar<IInterfaceTable>(par("interfaceTableModule"), this);
		rt = getModuleFromPar<IIpv4RoutingTable>(par("routingTableModule"), this);

		//initialize nodelist
		initNodeListForAccessing();
		initNodeListForTC();
		Py_SetPythonHome(L"D:\\ProgramData\\anaconda\\envs\\omnetpython38");
		Py_Initialize();        //使用python之前，要调用Py_Initialize();这个函数进行初始�?

		//将路由表中所有表项初始化�?1
		for (int i = 0; i < 100; i++) {
			for (int j = 0; j < 2; j++) {
				RtTab[i][j] = -1;
			}
		}
		//与频段相关的调度指令
		//        initNodesFrequency();//初始化节点频段为公共 频段
		if (isClusterHead(nodeId)) {        //簇头频段为自�?
			assignedFrequency = nodeId;
		} else {
			if (nodeId == interfereId[0]) {
				assignedFrequency = 4;
//				std::cout << "nodes " << interfereId[0] << " assigned frequency to 4." << endl;
			} else if (nodeId == interfereId[1]) {
				assignedFrequency = 6;
//				std::cout << "nodes " << interfereId[1] << " assigned frequency to 6." << endl;
			} else {
				assignedFrequency = COMMON_FREQUENCY;
			}
		}

		for (int iret = 0; iret < 10; iret++) {
			ret[iret] = 0;
		}
		for (int i = 0; i < 10; i++) {
			frequencyPredict[i] = 0;
		}

		setNodesFrequencyToCommonMessage = new cMessage("setFrequencyToCommonMsg");
		setNodesFrequencyToDesignedMessage = new cMessage("setFrequencyToDesignedMsg");

		//新增动态资源分配算法相�?
		updateSltAlocSelfMessage = new cMessage("updateSltAlocMsg");
		updateFormerSltAlocSelfMessage = new cMessage("updateFormerSltAlocMsg");
		updateLaterSltAlocSelfMessage = new cMessage("updateLaterSltAlocMsg");
		BRPSltAlocSelfMessage = new cMessage("BRPSltAlocMsg");
		//init tabs
		initLocalTable();
		//        initFRETab();

		/**添加优先级队列相关数据结�?2022-2-27 by xjtutzh */
		//5-12 modified by xjtutzh
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			cQueue *tempDataQueue = new cQueue();
			dataQueues.push_back(tempDataQueue);
		}
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			cQueue *tempDataHopQueue = new cQueue();
			dataHopQueues.push_back(tempDataHopQueue);
		}
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			cQueue *tempDataHeadQueue = new cQueue();
			dataHeadHopQueues.push_back(tempDataHeadQueue);
		}
		/**添加优先级队列相关数据结�?2022-2-27 done */

		EV << "slotDuration: " << slotDuration << endl;
		EV << "frameLength: " << frameLength << endl;
		//        bubble("Going down!");

		//数据统计部分
		/**analysis by xjtutzh */
		delaytimeSignal = registerSignal("time"); //对观测信号进行注�?

		priorDelaySignal_1 = registerSignal("priorDelaySignal_1");
		priorDelaySignal_2 = registerSignal("priorDelaySignal_2");
		priorDelaySignal_3 = registerSignal("priorDelaySignal_3");
		priorDelaySignal_4 = registerSignal("priorDelaySignal_4");
		priorDelaySignal_5 = registerSignal("priorDelaySignal_5");
		priorDelaySignal_6 = registerSignal("priorDelaySignal_6");
		priorDelaySignal_7 = registerSignal("priorDelaySignal_7");
		priorDelaySignal_8 = registerSignal("priorDelaySignal_8");
		priorDelaySignal_9 = registerSignal("priorDelaySignal_9");

		pktDeliveryRaitonSignal = registerSignal("pktDeliveryRatio");
		pktRcvdCount = 0;
		// Calculate the packet loss rate
		pktArrivalRateSignal = registerSignal("pktArrivalRateSignal");

		priorRatioSignal_1 = registerSignal("priorRatioSignal_1");
		priorRcvdCount_1 = 0;
		priorRatioSignal_2 = registerSignal("priorRatioSignal_2");
		priorRcvdCount_2 = 0;
		priorRatioSignal_3 = registerSignal("priorRatioSignal_3");
		priorRcvdCount_3 = 0;
		priorRatioSignal_4 = registerSignal("priorRatioSignal_4");
		priorRcvdCount_4 = 0;
		priorRatioSignal_5 = registerSignal("priorRatioSignal_5");
		priorRcvdCount_5 = 0;
		priorRatioSignal_6 = registerSignal("priorRatioSignal_6");
		priorRcvdCount_6 = 0;
		priorRatioSignal_7 = registerSignal("priorRatioSignal_7");
		priorRcvdCount_7 = 0;
		priorRatioSignal_8 = registerSignal("priorRatioSignal_8");
		priorRcvdCount_8 = 0;
		priorRatioSignal_9 = registerSignal("priorRatioSignal_9");
		priorRcvdCount_9 = 0;


		//interference add by xjtutzh
		setFrequencyToFrame = new cMessage("setFrequencyToFrame");
		setBackFrequency = new cMessage("setBackFrequency");
		startInterferingMsg = new cMessage("startInterferingMsg");
		double frameDuration = slotDuration * frameLength;
		if (role == DEAD) {
			scheduleAt(frameDuration - 0.5 * slotDuration, startInterferingMsg);
		}
		startCalculatingMsg = new cMessage("startCalculatingMsg");

		frequencyDecision = 0;
		//4-8
		scheduleMode = par("scheduleMode");
		//4-16
		accessMode = par("accessMode");
	} else if (stage == INITSTAGE_LINK_LAYER) {
		radio->setRadioMode(fullDuplex ? IRadio::RADIO_MODE_TRANSCEIVER : IRadio::RADIO_MODE_RECEIVER);
		if (useAck) {
			ackTimeoutMsg = new cMessage("link-break");
		}
	}
	// 输出初始化后的MAC地址信息
//	InterfaceEntry *interfaceEntry = ift->findInterfaceByInterfaceModule(this);
//	if (interfaceEntry != nullptr) {
//		std::cout << "nodeId: " << nodeId << " MAC Address: " << interfaceEntry->getMacAddress() << endl;
//	} else {
//		std::cout << "MAC Address: Not yet assigned" << endl;
//	}
}
void TdmaMac::initClusterRole() {
	if (nodeId >= 0 && nodeId < clusterNum) {
		role = CH;
	} else {
		if (nodeId == interfereId[0] || nodeId == interfereId[1]) {
			role = DEAD;
		} else {
			role = SENSOR;
		}
	}
}

//mac层自消息处理函数
void TdmaMac::handleSelfMessage(cMessage *message) {
	//超时消息
	if (message == ackTimeoutMsg) {
		std::cout << "nodeId: " << nodeId << " AckingMac: timeout: " << currentTxFrame->getFullName() << endl;
		//drop the packet
		if (currentTransmissionAttemps + 1 > numRetries) {
			// packet lost
			emit(linkBrokenSignal, currentTxFrame);
			PacketDropDetails details;
			details.setReason(OTHER_PACKET_DROP);
			dropCurrentTxFrame(details);
			currentTransmissionAttemps = 0;	//reset to zero
			std::cout << "nodeId: " << nodeId << "AckingMac: Lost frame" << endl;
			//try to retransmission
		} else {
			std::cout << "nodeId: " << nodeId << "AckingMac: Retrying..." << endl;
			currentTransmissionAttemps++;
		}
	}
	//执行时隙分配算法消息
	else if (message == BRPSltAlocSelfMessage) {
		EV << "[MSG] BRPSltAlocSelfMessage!" << endl;
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		//        int frameIndex = ((currentFrameIndex%20-6)/10)*2;
		int frameIndex = (currentFrameIndex % 80 - 6) / 10;
		if (scheduler->searchCurrSAANode(nodeId, frameIndex)) {
			//应答节点开始调用时隙分配算�?
			EV << "[SAR handler] start assigning slots." << endl;
			InitSltRqtTab();	//初始化时隙请求表（应答节点）
			InitSltRspTab();	//初始化时隙应答表（应答节点）
			InitSltUsableTab();	//初始化通信节点对可用时隙信息表（应答节点）
			InitSltAlocRsltTab();	//初始化时隙分配结果表（应答节点）
			GenSltRqtTab();	//根据邻居用户请求信息表，计算时隙请求�?
			GenSltRspTab();	//根据本地节点状态表，计算时隙应答表
			GenSltUsableTab();	//根据时隙请求表及时隙应答表，计算通信节点对可用时隙信息表
			BRPSltAlocAlgorithm(BLK_PERCENT);	//执行时隙分配算法，计算时隙分配结果表s
		}
	}
	//执行本地时隙表更新消�?42时隙
	else if (message == updateFormerSltAlocSelfMessage) {
		EV << "[MSG] updateSltAlocSelfMessage!" << endl;
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int currentSlotIndex = currentGlobalSlotIndex % 50;
		int frameIndex = ((currentFrameIndex % 20 - 8) / 10) * 2;
		if (currentFrameIndex % 40 < 20) {
			//将本地时隙分配表更新，改为向应答节点对应时隙发�?
			if (currentSlotIndex == 42) {
				EV << "[MSG] former updateSltAlocSelfMessage!" << endl;
				UpdateLocSltAlocTab(getCurrSAANodeId());
				InitLocNodeStaTab();
				UpdateLocNodeStaTab();
			} else {
				EV << "[update self msg] UNEXPECTED SLOT INDEX." << endl;
			}
//			displayLocSltAlocTab();
		} else {
			if (currentSlotIndex == 42) {
				UpdateLocSltAlocTab(getCurrSAANodeId());
				InitLocNodeStaTab();
				UpdateLocNodeStaTab();
			} else {
				EV << "[update self msg] UNEXPECTED SLOT INDEX." << endl;
			}
//			displayLocSltAlocTab();
		}
	}
	//执行本地时隙表更新消�?44时隙
	else if (message == updateLaterSltAlocSelfMessage) {
		EV << "[MSG] updateSltAlocSelfMessage!" << endl;
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int currentSlotIndex = currentGlobalSlotIndex % 50;
		int frameIndex = ((currentFrameIndex % 20 - 8) / 10) * 2;
		if (currentFrameIndex % 40 < 20) {
			//将本地时隙分配表更新，改为向应答节点对应时隙发�?
			if (currentSlotIndex == 44) {
				EV << "[MSG] later updateSltAlocSelfMessage!" << endl;
				UpdateLocSltAlocTab(schedule[43]);	//44时隙更新43的应答结�?
				InitLocNodeStaTab();
				UpdateLocNodeStaTab();
			} else {
				EV << "[update self msg] UNEXPECTED SLOT INDEX." << endl;
			}
			displayLocSltAlocTab();
		} else {
			if (currentSlotIndex == 44) {
				EV << "[MSG] later updateSltAlocSelfMessage!" << endl;
				UpdateLocSltAlocTab(schedule[43]);	//44时隙更新43的应答结�?
				InitLocNodeStaTab();
				UpdateLocNodeStaTab();
			} else {
				EV << "[update self msg] UNEXPECTED SLOT INDEX." << endl;
			}
			displayLocSltAlocTab();
		}
	}
	//if it's transmission,pop and tranmitting
	//簇内数据传输消息
	else if (message == transmissionSelfMessage) {
//		std::cout << "transmissionSelfMessage nodeId: " << nodeId << endl;
		//get current assign node id for current slot
		Ipv4Address temp;
		const char *nodeIpv4Addr;
		int currSlot = getCurrentSlotIndex();
		int rspNodeId = Loc_Slt_Aloc_Tab[currSlot].NodeId;
		std::string nodeIpv4 = "nodes" + std::to_string(rspNodeId);
		nodeIpv4Addr = nodeIpv4.c_str();
//		std::cout << "[test]here is assigned nodeIpv4Addr:" << nodeIpv4Addr << endl;
		temp = resolveIpv4Address(nodeIpv4Addr);
//		std::cout << "ipv4 addr of current slot assigned node:" << temp << endl;
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
//		std::cout << "transmissionSelfMessage currentFrameIndex: " << currentFrameIndex << " ";
//		int numPkts = getLoadNums(1);
//		std::cout << " nodeId: " << nodeId << " || numPkts: " << numPkts << endl;
		//优先传输跳传队列中的优先数据
		if (hasDataToSend() && !hasCachedDataToSend()) {
			if (currentTxFrame == nullptr) {
				EV << "my pkts" << endl;

				// 先从队列中取出数据包
				Packet *frame = nullptr;
				if (hasPriorDataToSend(dataQueues)) {
					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
					EV << "[prior pkt send]: pop a prior pkt from dataQueues." << endl;
				} else {
					frame = txQueue->getPacket(0);
					popTxQueue();
				}
				currentTxFrame = frame;

				// 获取地址信息
				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
				auto destAddress = macAddressReq->getDestAddress();
				EV << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
				currentTxFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);

				EV << "[hopAddr test]:" << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;

				// 添加 MAC trailer
				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());

				// 创建并添加 MAC header
				auto macHeader = makeShared<AckingMacHeader>();
				macHeader->setChunkLength(B(headerLength));
				macHeader->setSrc(macAddressReq->getSrcAddress());
				macHeader->setDest(hopAsMacDestAddr);
				MacAddress dest = macAddressReq->getDestAddress();
				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
					macHeader->setSrcModuleId(-1);
				else
					macHeader->setSrcModuleId(getId());
				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
				currentTxFrame->insertAtFront(macHeader);
				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);

				// 设置天线方向
				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));

				// 添加物理层头并发送
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				currentTxFrame->insertAtFront(phyHeader);
				// =============== 过期检测 ========================
				double aliveTime = (simTime().dbl() - currentTxFrame->getCreationTime().dbl());
				if (aliveTime > maxPktLifeTime){
					std::cout << "[DROP-EXPIRED] nodeId: " << nodeId << " pkt= " << currentTxFrame->getFullName() << " aliveTime=" << aliveTime << "s, discard." << endl;
					delete currentTxFrame;
					currentTxFrame = nullptr;
					return;
				}

				std::cout << "[DEBUG] transmissionSelfMessage nodeId" << nodeId << " packet size for sending data: " << currentTxFrame->getTotalLength() << " simTime=" << simTime() << " currentGlobalSlotIndex: " << currentGlobalSlotIndex << endl;
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
			//get the firstFrame from queue to judge whether it should be transmit at current slot
			//according to slot assignment
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataQueues)->get(0));
////				std::cout << "[prior pkt send]: push a prior pkt from dataQueues." << endl;
//			} else {
//				firstFrame = txQueue->getPacket(0);
//			}
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
////			std::cout << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//
//			if (currentTxFrame == nullptr) {
////				std::cout << "nodeId: " << nodeId << " my pkts" << endl;
//
//				if (hasPriorDataToSend(dataQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
//				} else {
//					popTxQueue();
//				}
//
////				std::cout << "[hopAddr test]: " << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] transmissionSelfMessage nodeId" << nodeId << " packet size for sending data: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
			//                basegainMode -> gotBaseGainMode(1);
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());

			//4-8 按照模式指定
			if (scheduleMode == 0) {                //固定时隙分配
				if (hasFutureGrant(32)) {
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(32);
					scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
				}
			} else if (scheduleMode == 1) {                //动态时隙分�?
				if (hasDataFutureGrant()) {
					simtime_t nextTransmissionSlotTime = getNextSlotToTransmit();
					scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
				}
			} else {                //混合式时隙分�?
				double currentTime = simTime().dbl();
				int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
				int currentFrameIndex = currentGlobalSlotIndex / frameLength;
				int timer[] = { 1, 0 };                //1代表动态资源分配，0代表固定时隙分配
				int superFrameIndex = ((currentFrameIndex) / 20) / MODE_DURATION % 2;
				if (timer[superFrameIndex] == 0) {
					EV << "[TdmaMac:handleSelfMsg()] invoke fixed resource allocation." << endl;
					if (hasFutureGrant(32)) {
						simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(32);
						scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
					}
				} else {
					EV << "[TdmaMac:handleSelfMsg()] invoke dynamic resource allocation." << endl;
					if (hasDataFutureGrant()) {
						simtime_t nextTransmissionSlotTime = getNextSlotToTransmit();
						scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
					}
				}
			}
		}

		//transmit caching pkts
		//如果跳传队列为空再传输节点自身的数据
		else if (hasCachedDataToSend()) {
			//pop the matched frame for transmitting
			if (currentTxFrame == nullptr) {
				std::cout << "transmissionSelfMessage nodeId: " << nodeId << "has not my pkts" << endl;

				// 先从队列中取出数据包
				Packet *frame = nullptr;
				if (hasPriorDataToSend(dataHopQueues)) {
					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHopQueues)->pop());
					std::cout << "[prior pkt send]: pop a prior pkt from dataHopQueues." << endl;
				} else {
					frame = dynamic_cast<Packet*>(hopQueue.pop());
				}
				currentTxFrame = frame;

				std::cout << "[pkt infos]: " << currentTxFrame->str() << endl;

				// 获取地址信息
				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
				auto destAddress = macAddressReq->getDestAddress();
				std::cout << "[hopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
				currentTxFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);

				// 添加 MAC trailer
				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());

				// 创建并添加 MAC header
				auto macHeader = makeShared<AckingMacHeader>();
				macHeader->setChunkLength(B(headerLength));
				macHeader->setSrc(macAddressReq->getSrcAddress());
				macHeader->setDest(hopAsMacDestAddr);
				MacAddress dest = macAddressReq->getDestAddress();
				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
					macHeader->setSrcModuleId(-1);
				else
					macHeader->setSrcModuleId(getId());
				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
				currentTxFrame->insertAtFront(macHeader);
				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);

				// 设置天线方向
				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));

				// 添加物理层头并发送
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				currentTxFrame->insertAtFront(phyHeader);
				std::cout << "[DEBUG] nodeId" << nodeId << " packet size for sending data: " << currentTxFrame->getTotalLength() << " simTime=" << simTime() << " currentGlobalSlotIndex: " << currentGlobalSlotIndex << " Transmitting time:" << currentTxFrame->getBitLength() / bitrate << " s" << endl;
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
//			std::cout << "transmissionSelfMessage nodeId: " << nodeId << "has not my pkts" << endl;
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataHopQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataHopQueues)->get(0));
//				std::cout << "[prior pkt send]: push a prior pkt from dataHopQueues." << endl;
//			} else {
//				firstFrame = check_and_cast<Packet*>(hopQueue.get(0));
//			}
//			std::cout << "[pkt infos]: " << firstFrame->str() << endl;
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
//			std::cout << "[hopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//			//pop the matched frame for transmitting
//			if (currentTxFrame == nullptr) {
//				if (hasPriorDataToSend(dataHopQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHopQueues)->pop());
//				} else {
//					currentTxFrame = dynamic_cast<Packet*>(hopQueue.pop());
//				}
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] nodeId" << nodeId << " packet size for sending data: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
//				//                basegainMode -> gotBaseGainMode(1);
//			}
			//            }
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
			//4-8 按照模式指定
			if (scheduleMode == 0) {            //固定时隙分配
				if (hasFutureGrant(32)) {
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(32);
					scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
				}
			} else if (scheduleMode == 1) {            //动态时隙分�?
				if (hasDataFutureGrant()) {
					simtime_t nextTransmissionSlotTime = getNextSlotToTransmit();
					scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
				}
			} else {            //混合式时隙分�?
				double currentTime = simTime().dbl();
				int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
				int currentFrameIndex = currentGlobalSlotIndex / frameLength;
				int timer[] = { 1, 0 };            //1代表动态资源分配，0代表固定时隙分配
				int superFrameIndex = ((currentFrameIndex) / 20) / MODE_DURATION % 2;
				if (timer[superFrameIndex] == 0) {
					EV << "[TdmaMac:handleSelfMsg()] invoke fixed resource allocation." << endl;
					if (hasFutureGrant(32)) {
						simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(32);
						scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
					}
				} else {
					EV << "[TdmaMac:handleSelfMsg()] invoke dynamic resource allocation." << endl;
					if (hasDataFutureGrant()) {
						simtime_t nextTransmissionSlotTime = getNextSlotToTransmit();
						scheduleAt(nextTransmissionSlotTime, transmissionSelfMessage);
					}
				}
			}

		}
	}
	//簇间数据传输消息
	else if (message == inClusterTransmissionSelfMessage) {
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		if (currentTime > 15.5)
			std::cout << "inClusterTransmissionSelfMessage current time " << currentTime << endl;
		int numPkts = getLoadNums(1);
		std::cout << " nodeId: " << nodeId << " || numPkts: " << numPkts << endl;
		//transmitting my pkts (sending hop pkts in advance)
		if (hasDataToSend() && !hasCachedHeadDataToSend()) {
			if (currentTxFrame == nullptr) {
				EV << "my pkts" << endl;

				// 先从队列中取出数据包
				Packet *frame = nullptr;
				if (hasPriorDataToSend(dataQueues)) {
					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
					EV << "[prior pkt send]: pop a prior pkt from dataQueues." << endl;
				} else {
					frame = txQueue->getPacket(0);
					popTxQueue();
				}
				currentTxFrame = frame;

				// 获取地址信息
				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
				auto destAddress = macAddressReq->getDestAddress();
				EV << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
				currentTxFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);

				EV << "[head hopAddr test]:" << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;

				// 添加 MAC trailer
				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());

				// 创建并添加 MAC header
				auto macHeader = makeShared<AckingMacHeader>();
				macHeader->setChunkLength(B(headerLength));
				macHeader->setSrc(macAddressReq->getSrcAddress());
				macHeader->setDest(hopAsMacDestAddr);
				MacAddress dest = macAddressReq->getDestAddress();
				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
					macHeader->setSrcModuleId(-1);
				else
					macHeader->setSrcModuleId(getId());
				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
				currentTxFrame->insertAtFront(macHeader);
				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);

				// 设置天线方向
				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
				// 对准天线

				// 添加物理层头并发送
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				currentTxFrame->insertAtFront(phyHeader);
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
			//still scheduling
			if (hasFutureGrant(40)) {
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
				scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
			}
		}
		//transmit caching pkts
		else if (hasCachedHeadDataToSend()) {
			// 【关键修改 1】获取 Radio 的传输状态
			// 假设你在 initialize() 中已经获取了 radio 模块指针： IRadio *radio;
			auto radioState = radio->getTransmissionState();

			// 如果 Radio 不处于空闲状态，不仅不能发，还要做处理
			if (radioState != inet::physicallayer::IRadio::TRANSMISSION_STATE_IDLE) {
				EV_WARN << "Node " << nodeId << " skipping slot at " << simTime() << " because Radio is BUSY (State: " << radioState << ")" << endl;

				// 策略 A: 直接放弃这个 Slot，等待下一次调度（简单）
				// 策略 B: 如果时隙很长，可以设置一个小定时器过几微秒再试（复杂，容易导致死循环）

				// 策略A 依然需要维持调度循环，否则链条会断掉
//				if (hasFutureGrant(40)) {
//					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
//					if (!inClusterTransmissionSelfMessage->isScheduled()) {
//						scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//					}
//				}
//				return; // 直接退出，保护 Radio
				//策略B 延迟发送：等待一小段时间后重试
				reSendInterCluster += 1;
				if (reSendInterCluster < 3)
					scheduleAt(simTime() + slotDuration * 0.1, inClusterTransmissionSelfMessage);
				return;
			}
			//pop the matched frame for transmitting
			std::cout << "inClusterTransmissionMessage not my pkts" << endl;
			std::cout << "nodeId: " << nodeId << " has " << getHeadHopQueueLength() << " packets." << endl;
			if (currentTxFrame == nullptr) {

				// 先从队列中取出数据包
				Packet *frame = nullptr;
				if (hasPriorDataToSend(dataHeadHopQueues)) {
					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->pop());
					std::cout << "nodeId: " << nodeId << " [prior pkt send]: pop a prior pkt from dataHeadHopQueues." << endl;
				} else {
					frame = dynamic_cast<Packet*>(headHopQueue.pop());
				}
				currentTxFrame = frame;

				std::cout << "nodeId: " << nodeId << " [pkt infos]: " << currentTxFrame->str() << endl;

				// 获取地址信息
				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
				auto destAddress = macAddressReq->getDestAddress();
				EV << "[headhopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
				currentTxFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);

				// 添加 MAC trailer
				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());

				// 创建并添加 MAC header
				auto macHeader = makeShared<AckingMacHeader>();
				macHeader->setChunkLength(B(headerLength));
				macHeader->setSrc(macAddressReq->getSrcAddress());
				macHeader->setDest(hopAsMacDestAddr);
				MacAddress dest = macAddressReq->getDestAddress();
				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
					macHeader->setSrcModuleId(-1);
				else
					macHeader->setSrcModuleId(getId());
				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
				currentTxFrame->insertAtFront(macHeader);
				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);

				// 设置天线方向
				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));

				// 添加物理层头并发送
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				currentTxFrame->insertAtFront(phyHeader);
				take(currentTxFrame);
				std::cout << "[DEBUG] inClustertransmitting time: " << currentTxFrame->getBitLength() / bitrate << " s, SlotDuration: " << slotDuration << "s, packet size: " << currentTxFrame->getTotalLength() << " currentGlobalSlotIndex: " << currentGlobalSlotIndex << " simTime:" << simTime().dbl() << endl;
				send(currentTxFrame, "lowerLayerOut");
				reSendInterCluster = 0;
				currentTxFrame = nullptr;
			}
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
			//still scheduling
			if (hasFutureGrant(40)) {
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
				if (!inClusterTransmissionSelfMessage->isScheduled()) {
					scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
				}
			}
		}
//		if (hasDataToSend() && !hasCachedHeadDataToSend()) {
//			//get the firstFrame from queue to judge whether it should be transmit at current slot
//			//according to slot assignment
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataQueues)->get(0));
//				EV << "[prior pkt send]: push a prior pkt from dataQueues." << endl;
//			} else {
//				firstFrame = txQueue->getPacket(0);
//			}
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
//			EV << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//
//			if (currentTxFrame == nullptr) {
//				EV << "my pkts" << endl;
//
//				if (hasPriorDataToSend(dataQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
//				} else {
//					popTxQueue();
//				}
//
//				EV << "[head hopAddr test]:" << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] nodeId" << nodeId << " 发送数据包大小: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
//				//                basegainMode -> gotBaseGainMode(1);
//			}
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(40)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
//				scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//			}
//		}
//		//transmit caching pkts
//		else if (hasCachedHeadDataToSend()) {
//			std::cout << "inClusterTransmissionMessage not my pkts" << endl;
//			std::cout << "nodeId: " << nodeId << " has " << getHeadHopQueueLength() << " packets." << endl;
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataHeadHopQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->get(0));
//				std::cout << "[prior pkt send]: push a prior pkt from dataHeadHopQueues." << endl;
//			} else {
//				firstFrame = check_and_cast<Packet*>(headHopQueue.get(0));
//			}
//
//			std::cout << "[pkt infos]: " << firstFrame->str() << endl;
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
//			std::cout << "[headhopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//			//pop the matched frame for transmitting
//			if (currentTxFrame == nullptr) {
//				if (hasPriorDataToSend(dataHeadHopQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->pop());
//				} else {
//					currentTxFrame = dynamic_cast<Packet*>(headHopQueue.pop());
//				}
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] nodeId" << nodeId << " 发送数据包大小: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
//				//                basegainMode -> gotBaseGainMode(1);
//			}
//			//            }
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(40)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
//				if (!inClusterTransmissionSelfMessage->isScheduled()) {
//					scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//				}
//			}
//		}
	}
	//簇间传输开始之前各簇头先切�?
	else if (message == setChannelMessage) {
		//get current frame index
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
//		if (currentTime >= 15.5)
//			std::cout << "nodeId: " << nodeId << " setChannel to Common currentSlotIndex: " << currentGlobalSlotIndex << " simTime: " <<  currentTime << endl;
		//32时隙切到公共频段
		if (nodeId < clusterNum) {
			cTopology topo("topo");
			topo.extractByProperty("networkNode");
			for (int i = 0; i < topo.getNumNodes(); i++) {
				cModule *dhost = topo.getNode(i)->getModule();
				const char *nodeIpv4Addr = ("nodes" + std::to_string(nodeId)).c_str();
				if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
					Ieee80211Radio *item = dynamic_cast<Ieee80211Radio*>(dhost->getModuleByPath(".wlan[0].radio"));
					item->setChannelNumber(COMMON_FREQUENCY + 1);
				}
			}
		}
		simtime_t resetTime = (currentGlobalSlotIndex + 8) * slotDuration;
		scheduleAt(resetTime, setChannel2SelfMessage);			// change by sdh
		//40时隙切回簇内频段
//		else if (currentSlotIndex == 40) {
//			if (currentTime >= 15.5)
//				std::cout << "nodeId: " << nodeId << " setChannel to Self currentSlotIndex: " << currentGlobalSlotIndex << " simTime: " <<  currentTime << endl;
//			if (nodeId < clusterNum) {
//				cTopology topo("topo");
//				topo.extractByProperty("networkNode");
//				for (int i = 0; i < topo.getNumNodes(); i++) {
//					cModule *dhost = topo.getNode(i)->getModule();
//					const char *nodeIpv4Addr = ("nodes" + std::to_string(nodeId)).c_str();
//					if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
//						Ieee80211Radio *item = dynamic_cast<Ieee80211Radio*>(dhost->getModuleByPath(".wlan[0].radio"));
//						EV << item->getFullName() << endl;
//						item->setChannelNumber(assignedFrequency);
//					}
//				}
//			}
//		}
	}
	else if (message == setChannel2SelfMessage){		// add by sdh
		//40时隙切回簇内频段
		//get current frame index
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
//		if (currentTime >= 15.5)
//			std::cout << "nodeId: " << nodeId << " setChannel to Self currentSlotIndex: " << currentGlobalSlotIndex << " simTime: " <<  currentTime << endl;
		if (nodeId < clusterNum) {
			cTopology topo("topo");
			topo.extractByProperty("networkNode");
			for (int i = 0; i < topo.getNumNodes(); i++) {
				cModule *dhost = topo.getNode(i)->getModule();
				const char *nodeIpv4Addr = ("nodes" + std::to_string(nodeId)).c_str();
				if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
					Ieee80211Radio *item = dynamic_cast<Ieee80211Radio*>(dhost->getModuleByPath(".wlan[0].radio"));
					EV << item->getFullName() << endl;
					item->setChannelNumber(assignedFrequency);
				}
			}
		}
	}
	//信令段控制信息传输，根据当前帧类型发不同类型的信令包
	else if (message == ctrlSelfMessage) {
		//get current frame index
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
//		int currentSuperFrameIndex = (currentFrameIndex / 20) % 5;
		EV << "current frame:" << currentFrameIndex % 20 << endl;
		EV << "current slot index:" << currentSlotIndex << endl;

		//根据帧结构发hello�?
		if ((superFrameIndex % 4 < 2) && (currentFrameIndex % 20 == 1 || currentFrameIndex % 20 == 2)) {
			//        3.30 HELLO包广播阶段，全旁瓣模�?
			//            basegainMode -> gotBaseGainMode(1);

			//create a hello pkt and send
			MacFrameType frameType = HELLO;
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
		}
		//根据帧结构发REPLY�?
		//send REPLY
		else if ((superFrameIndex % 4 > 1) && (currentFrameIndex % 20 == 11 || currentFrameIndex % 20 == 12)) {
			//        3.30 REPLY包广播阶段，全旁瓣模�?
			//            basegainMode -> gotBaseGainMode(1);

			MacFrameType frameType = REPLY;
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
		}
		//根据帧结构发sar�?
		//send sar
		else if (currentFrameIndex % 10 >= 3 && currentFrameIndex % 10 <= 6) {
			int currentRspNodeId;
			Packet *hopFirstFrame = nullptr;
			//首先决定该向哪个节点申请时隙（优先级高的数据优先�?
			if (hasCachedDataToSend()) {
				if (hasPriorDataToSend(dataHopQueues)) {
					hopFirstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataHopQueues)->get(0));
					EV << "[prior pkt send]: push a prior pkt from dataHopQueues." << endl;
				} else {
					hopFirstFrame = check_and_cast<Packet*>(hopQueue.get(0));
				}
				Ipv4Address hopIpAddr = hopFirstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				currentRspNodeId = getIdByIpv4Addr(hopIpAddr);
			} else if (hasDataToSend()) {
				if (hasPriorDataToSend(dataQueues)) {
					hopFirstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataQueues)->get(0));
					EV << "[prior pkt send]: push a prior pkt from dataQueues." << endl;
				} else {
					hopFirstFrame = txQueue->getPacket(0);
				}
				Ipv4Address hopIpAddr = hopFirstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
				currentRspNodeId = getIdByIpv4Addr(hopIpAddr);
			} else {
				currentRspNodeId = nodeId;
			}

			EV << nodeId << "---------" << currentRspNodeId << endl;

			if (Neigh_Info_Tab[currentRspNodeId].IsValid) {
				//        3.30 SAR�?单播 主瓣模式
				//                basegainMode -> gotBaseGainMode(0);
				int destNodeId = currentRspNodeId;
				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
				//  调整天线

				MacFrameType frameType = SAR;
				currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, currentRspNodeId));
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
				//3.30 单播完切回旁�?
				//                basegainMode -> gotBaseGainMode(1);
			}
			if (currentRspNodeId == nodeId) {                //向邻居申�?
				MacFrameType frameType = SAR;
				currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, currentRspNodeId));
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
		}
		//根据帧结构发saa�?
		//send saa
		else if (currentFrameIndex % 10 == 8) {
			//            basegainMode -> gotBaseGainMode(1);

			MacFrameType frameType = SAA;
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
		}
		//根据帧结构发TC�?
		//send TC
		else if (currentFrameIndex % 10 == 9) {
			if (currentSlotIndex == 41) {
				//create a TC pkt and send
				MacFrameType frameType = TC;
				//        3.30 TC包广播阶段，全旁瓣模�?
				//                basegainMode -> gotBaseGainMode(1);

				currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
				//report buffer status
				scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
				scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
				scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
				scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
			}
			//根据帧结构发CN�?
			else if (currentSlotIndex == 42) {
				//        3.30 CN包广播阶段，全旁瓣模�?
				//                basegainMode -> gotBaseGainMode(1);

				//create a CN pkt and send
				MacFrameType frameType = CN;
				//                MacFrameType frameType = FRE;
				currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
				//report buffer status
				scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
				scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
				scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
				scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());

			}
			//根据帧结构发FRE�?
			else {
				//        3.30 FRE包广播阶段，全旁瓣模�?
				//                basegainMode -> gotBaseGainMode(1);
				MacFrameType frameType = FRE;
				currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
				//report buffer status
				scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
				scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
				scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
				scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
			}
		}
		//still scheduling
		if (hasFutureGrant(44)) {
			simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(44);
			scheduleAt(nextTransmissionSlotTime, ctrlSelfMessage);
		}

	}
	//簇间信令包传输指�?
	else if (message == inClusterCtrlSelfMessage) {
		//get current frame index
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
		int currentSuperFrameIndex = (currentFrameIndex / 20) % 5;

		if (currentSlotIndex == 33) {                //�?3时隙进行簇首间HELLO包和REPLY的发�?
			//        3.30 HELLO包广播阶段，全旁瓣模�?
			//            basegainMode -> gotBaseGainMode(1);
			MacFrameType frameType;
			if (superFrameIndex % 2 == 0) {
				frameType = HELLO;
			} else {
				frameType = REPLY;
			}
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			// 获取包的比特长度 (假设 getBitLength() 可用)
			// 注意：这里只是估算，实际物理层会有额外开销
//			std::cout << "准备发送包: " << frameType
//			   << ", 预计传输时间(估算): " << currentTxFrame->getBitLength() / bitrate // 需要你�?bitrate 变量
//			   << "s, �?SlotDuration �? " << slotDuration << "s" << endl;
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
		} else if (currentSlotIndex == 34) {            //�?4时隙进行簇首间CN包的发�?
			//        3.30 CN包广播阶段，全旁瓣模�?
			//            basegainMode -> gotBaseGainMode(1);

			//create a CN pkt and send
			MacFrameType frameType = CN;
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			// 获取包的比特长度 (假设 getBitLength() 可用)
			// 注意：这里只是估算，实际物理层会有额外开销
//			std::cout << "准备发送包: " << frameType
//			   << ", 预计传输时间(估算): " << currentTxFrame->getBitLength() / bitrate // 需要你�?bitrate 变量
//			   << "s, �?SlotDuration �? " << slotDuration << "s" << endl;
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
//			std::cout << "currentSlotIndex: " << currentSlotIndex << " frameType: " << frameType << endl;

		} else if (currentSlotIndex == 35) {            //�?5时隙进行簇首间ICH包的发�?
			//        3.30 ICH包广播阶段，全旁瓣模�?
			//            basegainMode -> gotBaseGainMode(1);
			//            create a ICH pkt and send
			MacFrameType frameType = ICH;
			currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
			take(currentTxFrame);
			// 获取包的比特长度 (假设 getBitLength() 可用)
			// 注意：这里只是估算，实际物理层会有额外开销
//			std::cout << "准备发送包: " << frameType
//			   << ", 预计传输时间(估算): " << currentTxFrame->getBitLength() / bitrate // 需要你�?bitrate 变量
//			   << "s, �?SlotDuration �? " << slotDuration << "s" << endl;
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//report buffer status
			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
//			std::cout << "currentSlotIndex: " << currentSlotIndex << " frameType: " << frameType << endl;
		}
		//still scheduling
		if (hasFutureGrant(36)) {
			simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(36);
			scheduleAt(nextTransmissionSlotTime, inClusterCtrlSelfMessage);
		}
	}
	//信标端数据传�?
	//if it's gapmsg
	else if (message == gapSelfMessage) {
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		// change by sdh
		//transmitting my pkts (sending hop pkts in advance)
//		std::cout << "inClusterTransmissionSelfMessage currentFrameIndex: " << currentFrameIndex << " ";
//		int numPkts = getLoadNums(1);
//		std::cout << " nodeId: " << nodeId << " || numPkts: " << numPkts << endl;
//		if (hasDataToSend() && !hasCachedHeadDataToSend()) {
//			if (currentTxFrame == nullptr) {
//				EV << "my pkts" << endl;
//
//				// 先从队列中取出数据包
//				Packet *frame = nullptr;
//				if (hasPriorDataToSend(dataQueues)) {
//					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
//					EV << "[prior pkt send]: pop a prior pkt from dataQueues." << endl;
//				} else {
//					frame = txQueue->getPacket(0);
//					popTxQueue();
//				}
//				currentTxFrame = frame;
//
//				// 获取地址信息
//				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
//				auto destAddress = macAddressReq->getDestAddress();
//				EV << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//				currentTxFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//
//				EV << "[head hopAddr test]:" << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;
//
//				// 添加 MAC trailer
//				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//
//				// 创建并添加 MAC header
//				auto macHeader = makeShared<AckingMacHeader>();
//				macHeader->setChunkLength(B(headerLength));
//				macHeader->setSrc(macAddressReq->getSrcAddress());
//				macHeader->setDest(hopAsMacDestAddr);
//				MacAddress dest = macAddressReq->getDestAddress();
//				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//					macHeader->setSrcModuleId(-1);
//				else
//					macHeader->setSrcModuleId(getId());
//				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
//				currentTxFrame->insertAtFront(macHeader);
//				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//
//				// 设置天线方向
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				// 添加物理层头并发送
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//			}
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(40)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(40);
//				scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//			}
//		}
//		//transmit caching pkts
//		else if (hasCachedHeadDataToSend()) {
//			//pop the matched frame for transmitting
////			std::cout << "inClusterTransmissionMessage not my pkts" << endl;
////			std::cout << "nodeId: " << nodeId << " has " << getHeadHopQueueLength() << " packets." << endl;
//			if (currentTxFrame == nullptr) {
//				std::cout << "not my pkts" << endl;
//
//				// 先从队列中取出数据包
//				Packet *frame = nullptr;
//				if (hasPriorDataToSend(dataHeadHopQueues)) {
//					frame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->pop());
////					std::cout << "nodeId: " << nodeId << " [prior pkt send]: pop a prior pkt from dataHeadHopQueues." << endl;
//				} else {
//					frame = dynamic_cast<Packet*>(headHopQueue.pop());
//				}
//				currentTxFrame = frame;
//
////				std::cout << "nodeId: " << nodeId << " [pkt infos]: " << currentTxFrame->str() << endl;
//
//				// 获取地址信息
//				auto macAddressReq = currentTxFrame->getTag<MacAddressReq>();
//				auto destAddress = macAddressReq->getDestAddress();
//				EV << "[headhopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//				Ipv4Address hopIpAddr = currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//				MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//				currentTxFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//
//				// 添加 MAC trailer
//				currentTxFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//
//				// 创建并添加 MAC header
//				auto macHeader = makeShared<AckingMacHeader>();
//				macHeader->setChunkLength(B(headerLength));
//				macHeader->setSrc(macAddressReq->getSrcAddress());
//				macHeader->setDest(hopAsMacDestAddr);
//				MacAddress dest = macAddressReq->getDestAddress();
//				if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//					macHeader->setSrcModuleId(-1);
//				else
//					macHeader->setSrcModuleId(getId());
//				macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(currentTxFrame->getTag<PacketProtocolTag>()->getProtocol()));
//				currentTxFrame->insertAtFront(macHeader);
//				currentTxFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//
//				// 设置天线方向
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				// 添加物理层头并发送
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
////				std::cout << "[DEBUG] nodeId" << nodeId << " 发送数据包大小: "
////						<< currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//			}
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(49)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(49);
//				if (!inClusterTransmissionSelfMessage->isScheduled()) {
//					scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//				}
//			}
//		}
//		if (hasDataToSend() && !hasCachedHeadDataToSend()) {
//			//get the firstFrame from queue to judge whether it should be transmit at current slot
//			//according to slot assignment
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataQueues)->get(0));
//				EV << "[prior pkt send]: push a prior pkt from dataQueues." << endl;
//			} else {
//				firstFrame = txQueue->getPacket(0);
//			}
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
//			EV << "[txQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->getTag<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//
//			if (currentTxFrame == nullptr) {
//				EV << "my pkts" << endl;
//
//				if (hasPriorDataToSend(dataQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataQueues)->pop());
//				} else {
//					popTxQueue();
//				}
//
//				EV << "[head hopAddr test]:" << currentTxFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4() << endl;
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] nodeId" << nodeId << " 发送数据包大小: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
//				//                basegainMode -> gotBaseGainMode(1);
//			}
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(49)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(49);
//				scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//			}
//		}
//		//transmit caching pkts
//		else if (hasCachedHeadDataToSend()) {
//			std::cout << "gapSelfMessahge not my pkts" << endl;
//			std::cout << "nodeId: " << nodeId << " has " << getHeadHopQueueLength() << " packets." << endl;
//			Packet *firstFrame = nullptr;
//			if (hasPriorDataToSend(dataHeadHopQueues)) {
//				firstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->get(0));
//				std::cout << "[prior pkt send]: push a prior pkt from dataHeadHopQueues." << endl;
//			} else {
//				firstFrame = check_and_cast<Packet*>(headHopQueue.get(0));
//			}
//
//			std::cout << "[pkt infos]: " << firstFrame->str() << endl;
//			auto macAddressReq = firstFrame->getTag<MacAddressReq>();
//			auto destAddress = macAddressReq->getDestAddress();
//			std::cout << "[headhopQueue] TdmaMac: knowing the ipv4 address from firstFrame: " << destAddress << endl;
//			Ipv4Address hopIpAddr = firstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//			MacAddress hopAsMacDestAddr = resolveMacAddress(("nodes" + std::to_string(getIdByIpv4Addr(hopIpAddr))).c_str());
//			firstFrame->addTagIfAbsent<MacAddressReq>()->setDestAddress(hopAsMacDestAddr);
//			firstFrame->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
//			auto macHeader = makeShared<AckingMacHeader>();
//			macHeader->setChunkLength(B(headerLength));
//			macHeader->setSrc(macAddressReq->getSrcAddress());
//			macHeader->setDest(hopAsMacDestAddr);
//			MacAddress dest = macAddressReq->getDestAddress();
//			if (dest.isBroadcast() || dest.isMulticast() || dest.isUnspecified())
//				macHeader->setSrcModuleId(-1);
//			else
//				macHeader->setSrcModuleId(getId());
//			macHeader->setNetworkProtocol(ProtocolGroup::ethertype.getProtocolNumber(firstFrame->getTag<PacketProtocolTag>()->getProtocol()));
//			firstFrame->insertAtFront(macHeader);
//			firstFrame->getTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
//			//pop the matched frame for transmitting
//			if (currentTxFrame == nullptr) {
//				if (hasPriorDataToSend(dataHeadHopQueues)) {
//					currentTxFrame = dynamic_cast<Packet*>(getPriorQueuePkt(dataHeadHopQueues)->pop());
//				} else {
//					currentTxFrame = dynamic_cast<Packet*>(headHopQueue.pop());
//				}
//				//        3.30 业务数据�?单播 主瓣模式
//				//                basegainMode -> gotBaseGainMode(0);
//				int destNodeId = getIdByMacAddr(hopAsMacDestAddr);
//				mobility->getDestPosition(getPosX(destNodeId), getPosY(destNodeId));
//
//				auto phyHeader = makeShared<UnitDiskPhyHeader>();
//				phyHeader->setChunkLength(B(4));
//				phyHeader->setPayloadProtocol(&Protocol::manet);
//				currentTxFrame->insertAtFront(phyHeader);
//				take(currentTxFrame);
//				// 在 send(currentTxFrame, "lowerLayerOut") 之前添加
//				std::cout << "[DEBUG] nodeId" << nodeId << " 发送数据包大小: "
//				          << currentTxFrame->getTotalLength() << " simTime=" << simTime() << endl;
//				send(currentTxFrame, "lowerLayerOut");
//				currentTxFrame = nullptr;
//				//3.30 单播完切回旁�?
//				//                basegainMode -> gotBaseGainMode(1);
//			}
//			//            }
//			//report buffer status
//			scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
//			scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
//			scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
//			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
//			//still scheduling
//			if (hasFutureGrant(49)) {
//				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot(49);
//				if (!inClusterTransmissionSelfMessage->isScheduled()) {
//					scheduleAt(nextTransmissionSlotTime, inClusterTransmissionSelfMessage);
//				}
//			}
//		}
	}

	//fullplex
	//全向组网入口
	else if (message == accessSelfMessage) {
		std::cout << "nodeId: " << nodeId << " selfElection()." << endl;
		selfElection();
//		selfElectionGeneral();
	}
	//全向组网-每一轮将分簇结果发送给调度器并完成入网重置
	else if (message == resetAccessSelfMessage) {
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		std::cout << "nodeId: " << nodeId << " resetAccessSelfMessage currentFrameIndex: " <<  currentFrameIndex << endl;
//		if (nodeId < clusterNum)
		displayNodeList();
		//to-do
		//完成对当前节点的拷贝、簇头发给对应的调度�?
		//        copyNodeListInThisRound(8);
		if (isClusterHead(nodeId)) {
			sendClusterNodesToScheduler();
		}
		reset();
	}
	//directed
	//定向组网入口
	else if (message == accessDirectedSelfMessage) {
		if (nodeNum < 50)
			roundStart();
		else
			roundStart100();
	}
	//定向组网-每一轮将分簇结果发送给调度器并完成入网重置
	else if (message == resetDirectedAccessSelfMessage) {
		displayNodeList();
		//to-do
		//完成对当前节点的拷贝、簇头发给对应的调度�?
		//        copyNodeListInThisRound(23);
		if (isClusterHead(nodeId)) {
			sendClusterNodesToScheduler();
		}
		resetDirected();
	}
	//定向波束切换，发连续时隙内的入网控制�?
	else if (message == transAccessFrameSelfMessage) {
		sendAccessPktsInBuffer();
	}
	//用于更新簇头波束动画图片  待优�?
	else if (message == updateCHPicSelfMessage) {
		double currentTime = simTime().dbl();
		std::cout << "nodeId: " << nodeId << " updateCHPicSelfMessage simTime: " << currentTime << endl;
		if (nodeId < clusterNum)				// change by sdh
			setBeamColor(nodeId);
		if (hasFutureGrant()) {        //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
			simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
			scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage);    //簇头更新波束朝向
		} else {
			if (nodeId < clusterNum){ // change by sdh
				setClusterHeadColor(nodeId);
			}
		}
	}
	else if (message == updateNodeToCHPicSelfMessage){
		double currentTime = simTime().dbl();
		std::cout << "nodeId: " << nodeId << " updateNodeToCHPicSelfMessage simTime" << currentTime << endl;
		//TO-DO
		if (CH_id != -1){
			double CH_x = getPosX(CH_id);
			double CH_y = getPosY(CH_id);
			double sx = getPosX(nodeId);
			double sy = getPosY(nodeId);
			int angle = (int)calculateAndMatchAngle(sx, sy, CH_x, CH_y);
			cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
			std::string picPath = "i=misc/beam" + std::to_string(angle) + "_s";
			dispStr.updateWith(picPath.c_str());
			if (hasFutureGrant()) {        //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
				simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
				scheduleAt(nextUpdatePicSlot, updatePicSelfMessage);      //簇头更新波束朝向
			} else {
				dispStr.updateWith("i=misc/j20s1_s");
			}
		}
	}
	//用于更新波束动画图片
	else if (message == updatePicSelfMessage) {
		double currentTime = simTime().dbl();
//		std::cout << "nodeId: " << nodeId << " updatePicSelfMessage simTime" << currentTime << endl;
		//TO-DO
		int currentSlot = getCurrentSlotIndex();
		cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
		std::string picPath = "i=misc/beam" + std::to_string(currentSlot / 2 + 1) + "_s";
		dispStr.updateWith(picPath.c_str());
		if (hasFutureGrant()) {        //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
			simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
			scheduleAt(nextUpdatePicSlot, updatePicSelfMessage);      //簇头更新波束朝向
		} else {
			dispStr.updateWith("i=misc/j20s1_s");
		}
	}
	//sidelobe self message
	//旁瓣组网入口
	else if (message == accessSidelobeSelfMessage) {
		roundStartSidelobe();
	}
	//旁瓣组网-发送分簇结果及入网状态重�?
	else if (message == resetSidelobeAccessSelfMessage) {
		displayNodeList();
		//to-do
		//完成对当前节点的拷贝、簇头发给对应的调度�?
		//        copyNodeListInThisRound(10);
		if (isClusterHead(nodeId)) {
			sendClusterNodesToScheduler();
		}
		resetSidelobe();
	} else if (message == transSidelobeAccessFrameSelfMessage) {
		sendAccessPktsInBufferSidelobe();
	}
	//旁瓣组网-用于更新簇头波束动画图片
	else if (message == updateSidelobeCHPicSelfMessage) {
//		int currentSlot = getCurrentSlotIndex();
//		cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
//		std::string picPath = "i=misc/beam";
//		//        3.29广播阶段，全旁瓣模式
//		//        basegainMode -> gotBaseGainMode(1);
//
//		if (currentSlot % 4 == 0) {
//			picPath = picPath + "angle25";
//
//		} else {
//			picPath = picPath + "angle115";
//		}
//		if (nodeId == 0) {
//			std::string nodes0PicPath = picPath + "_s,red";
//			dispStr.updateWith(nodes0PicPath.c_str());
//		} else if (nodeId == 1) {
//			std::string nodes1PicPath = picPath + "_s,green";
//			dispStr.updateWith(nodes1PicPath.c_str());
//		} else if (nodeId == 2) {
//			std::string nodes2PicPath = picPath + "_s,yellow";
//			dispStr.updateWith(nodes2PicPath.c_str());
//		} else if (nodeId == 3) {
//			std::string nodes3PicPath = picPath + "_s,blue";
//			dispStr.updateWith(nodes3PicPath.c_str());
//		} else if (nodeId == 4) {
//			std::string nodes4PicPath = picPath + "_s,magenta";
//			dispStr.updateWith(nodes4PicPath.c_str());
//		}
		// change by sdh
		setClusterHeadColor(nodeId);

		if (hasFutureGrant()) {        //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
			simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
			scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
		} else {
			// change by sdh
			if (nodeId < clusterNum){
				setClusterHeadColor(nodeId);
			}
		}
	}
	//用于更新簇头波束动画图片
	else if (message == updateSidelobePicSelfMessage) {
		int currentSlot = getCurrentSlotIndex();
		cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
		std::string picPath = "i=misc/beam";
		//        3.29广播阶段 全旁瓣模�?
		//        basegainMode -> gotBaseGainMode(1);
		//        3.22
		double angleSlot = currentSlot * M_PI / 3;
		if (currentSlot % 4 == 0) {
			picPath = picPath + "angle25_s";
		} else {
			picPath = picPath + "angle115_s";
		}
		dispStr.updateWith(picPath.c_str());
		if (hasFutureGrant()) {        //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
			simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
			scheduleAt(nextUpdatePicSlot, updateSidelobePicSelfMessage); //簇头更新波束朝向
		} else {
			dispStr.updateWith("i=misc/j20s1_s");
		}
	}
	//切频语句-切到对应频段
	else if (message == setNodesFrequencyToDesignedMessage) { //每个接入帧的49时隙，切频到指定频段，由节点自身存储
		//        //4-3 add done
		if (!isClusterHead(nodeId)) {
			int head = findCH(nodeId);
			string filename = "..\\simulations\\output\\nodes_" + std::to_string(head) + "_data.txt";
			string frequency = ReadLine(filename, 12);
			assignedFrequency = stoi(frequency);
			string currDecFre = ReadLine(filename, 20);
			frequencyDecision = stoi(currDecFre);
//            string currPreFre = ReadLine(filename, 18);
			string currPreFre = ReadLine(filename, 18);
			const char *pre_chr = currPreFre.c_str();
			int count = 0;
			for (int i = 0; i < currPreFre.length(); i++) {
				if (pre_chr[i] != ',') {
					frequencyPredict[count++] = pre_chr[i] - '0';
				}
			}
		}
		setNodeFrequency(nodeId, assignedFrequency);
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
		std::cout << "nodeId: " << nodeId << "setNodesFrequencyToDesignedMessage currentFrameIndex: " << currentFrameIndex << endl;
		if (superFrameIndex % 4 == 0 && currentFrameIndex % 20 == 0) { //发送簇内hello包的超帧�?接入�?
			initIcnbTab();
		}
		if (superFrameIndex % 4 == 2 && currentFrameIndex % 20 == 0) { //发送簇内reply包的超帧�?接入�?
			initInbTab();
		}
		if (superFrameIndex % 2 == 0 && currentFrameIndex % 20 == 0) { //发送簇间hello包的超帧�?接入�?
			initEcnbTab();
		}
		if (superFrameIndex % 2 == 1 && currentFrameIndex % 20 == 0) { //发送簇间reply包的超帧�?接入�?
			initEnbTab();
		}
		if (superFrameIndex % 8 == 0 && currentFrameIndex % 20 == 0) {
			//打印簇间邻居表测试结�?
			EV << "display enbtab" << endl;
			for (int i = 0; i < enbseq; i++) {
				EV << Enb_Tab[i].NB_ID << endl;
			}
			//打印簇内邻居表测试结�?
			EV << "display inbtab" << endl;
			for (int i = 0; i < inbseq; i++) {
				EV << Inb_Tab[i].NB_ID << endl;
			}
			updateInbToTl();
			updateEnbToEtl();
			printTL();
			printETL();
		}
		if (currentFrameIndex % 20 == 10) {        //超帧�?0接入�?对簇内和簇间拓扑表进行更�?
			checkTLSign();
			checkETLSign();
			updateTLTabForTLSign();
			copyTlToTc();
			copyEtlToEtc();
			printfTcTab();
			printfEtcTab();
		}
		std::cout << "nodeId: " << nodeId << "setNodesFrequencyToDesignedMessage end." << endl;
	}
	//切频语句-切到公频
	else if (message == setNodesFrequencyToCommonMessage) {        //切频到公共频�?
		initNodesFrequency();
	} else if (message == setFrequencyToFrame) {
		EV << "change all nodes' frequency to get interfered" << endl;
		//        error("stop and check");
		//先获取帧编号
		//get current frame index
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		//1-9帧切�?-8频段
		if (currentFrameIndex % 20 >= 1 && currentFrameIndex % 20 <= 9) {
			setNodeFrequency(nodeId, currentFrameIndex % 20 - 1);
		}
		//11帧切�?频段
		if (currentFrameIndex % 20 == 11) {
			setNodeFrequency(nodeId, 9);
		}
	} else if (message == setBackFrequency) {
		//�?8时隙切回
		setNodeFrequency(nodeId, assignedFrequency);
	}
	//干扰节点产生干扰
	else if (message == startInterferingMsg) {
		if (role == DEAD) {
			return;
		}
//        generateInterfere();
	}
	//节点计算干扰
	else if (message == startCalculatingMsg) {
		//        computeInterference(nodeId);//节点开始计算干扰，传入参数为当前节点编�?
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
		if (superFrameIndex < 60) {
			compute2ndBandInterference(nodeId);
		} else {
			computeMultiBandInterference(nodeId);
		}

	}
	//调用python模块进行决策
	else if (message == callPyForPreAndDecMessage) { //所有节点计算到别的节点的路由，触发决策网络和预测网络，�?s的最后一个TC帧触发一�?决策网络仅簇头触发，预测网络各个节点均触�?
		//5.18 add by lyy,calculate the linkStatus per second
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
		int superFrameIndex = currentFrameIndex / superFrameNum;
		if (currentFrameIndex % 20 == 19 && nodeId == 0) {
			vector<vector<int>>().swap(linkStatus);
			for (int i = 0; i < (nodeNum - 2); i++) {
				vector<int> link;
				for (int j = 0; j < (nodeNum - 2); j++) {
					link.push_back(isCurrentLinkTransmissionPossible(i, j));
				}
				linkStatus.push_back(link);
				vector<int>().swap(link);
			}
			//5-19
			scheduler->setLinkStatus(linkStatus);
		}

		//7�?5�?2�?9...重新计算路由
		if (superFrameIndex % 8 == 7) {
//            if(superFrameIndex<30){
//                hopWeight = 1.0;
//                loadWeight = 0.0;
//                snrWeight = 0.0;
//                energyWeight = 0.0;
//            }else if(superFrameIndex<50){
//                hopWeight = 0.0;
//                loadWeight = 1.0;
//                snrWeight = 0.0;
//                energyWeight = 0.0;
//            }else if(superFrameIndex<70){
//                hopWeight = 1.0;
//                loadWeight = 0.0;
//                snrWeight = 0.0;
//                energyWeight = 2.5;
//            }else{
//                hopWeight = 1.0;
//                loadWeight = 0.0;
//                snrWeight = 2.5;
//                energyWeight = 0.0;
		}
		initGlobalTopology(hopWeight, loadWeight, snrWeight, energyWeight);
		calcuRoute(nodeId);
//		std::cout << "------------ nodeId " << nodeId << " RtTab --------------" << endl;
//		printRtTab();
		// currentFrameIndex % 160 == 159 && currentFrameIndex / 800 == nodeId  change by sdh
		if (currentFrameIndex % 1600 == 1599 && currentFrameIndex / 800 == nodeId) { //每8s的最后一个TC帧&&currentFrameIndex/160==nodeId
			int num = 0;	// change 0109 dont change frequency
//			if (isClusterHead(nodeId)) {        //是簇首并且已经获得所有簇内节点的干扰信息,触发决策网络
//				int tmp[80];
//				for (int i = 0; i < fre_no; i++) {
//					for (int j = 0; j < 10; j++) {
//						tmp[i * 10 + j] = fre_tab[i].frequency[j];
//					}
//				}
//				int currIndex = 0;
//				for (int i = 0; i < fre_no; i++) {
//					if (fre_tab[i].F_node_id == nodeId) {
//						currIndex = i;
//						break;
//					}
//				}
//				for (int i = fre_no; i < 8; i++) {
//					for (int j = 0; j < 10; j++) {
//						tmp[i * 10 + j] = fre_tab[currIndex].frequency[j];
//					}
//				}
//				getAllClusterFre();
//				for (int i = 0; i < 5; i++) {
//					for (int j = 0; j < 8; j++) {
//						if (i != nodeId) {
//							tmp[j * 10 + cluFre[i]] = 1;
//						}
//					}
//				}
//				for (int i = 0; i < 8; i++) {
//					//                    tmp[i*10+2] = 1;
//					tmp[i * 10 + 4] = 1;
//					tmp[i * 10 + 5] = 1;
//					tmp[i * 10 + 6] = 1;
//				}
//				//                assignedFrequency = callPythonFunc(matrix);
//				int frequency = callPyForDecision(tmp);
//				if (frequency == -1) {
//                    std::cerr <<"decision error"<<endl;
//					frequency = 0;
//				}
//                cout<<frequency<<endl;
				//后续进行频段决策的同学需要注意，2号簇频段的结果值返回不正常，暂时去掉了频段预测改变
//				if (nodeId == 2) {
//					assignedFrequency = getFrequency(nodeId, frequency + 1);
//				} else {
//					assignedFrequency = getFrequency(nodeId, frequency);
//				}
//				frequencyDecision = assignedFrequency;
//                cout<<"node:"<<nodeId<<endl;
//                cout << "frequency:"<<assignedFrequency<< endl;
//				fre_no = 0;
//			}
//			if (pre_len == 20) {                //预测网络所需要的数据已经足够，触发预测网�?
//				int array[200];
//				int count = 0;
//				for (int i = pre_loc; i < 20; i++) {
//					for (int j = 0; j < 10; j++) {
//						array[count++] = predictData[i][j];
//					}
//				}
//				for (int i = 0; i < pre_loc; i++) {
//					for (int j = 0; j < 10; j++) {
//						array[count++] = predictData[i][j];
//					}
//				}
//				callPyForPrediction(array);
//			}
		}
	}
	//if it's other self msg
	else {
		MacProtocolBase::handleSelfMessage(message);
	}
}

/**添加优先级队列相关数据结�?2022-2-27 by xjtutzh */
//该方法用于获得数据包的目标端口号
int TdmaMac::getPktPrior(Packet *packet) {
	//get dest port id to classify pkts
	EV << "check datagram method[str()]:" << packet->str() << endl;
	EV << "check datagram method[getName()]:" << packet->getName() << endl;

	//4-1 add
	bool hasPrior = true;                //仅当指示有优先级时才对包进行优先级分�?

	auto &header = packet->removeAtFront<Ipv4Header>();
	string str = packet->getName();
	EV << "str-appendix: " << str[str.length() - 2] << str[str.length() - 1] << endl;
	int reservePortId = 3000;
	if (hasPrior
			&& ((str[str.length() - 1] == '0' && str[str.length() - 2] == '-') || (str[str.length() - 1] != '0' && str[str.length() - 2] == '-')
					|| str.length() <= 23)) {        //前面的条件语句为�?0’切片后面的为�?1’数据包
		auto &udpheader = packet->removeAtFront<UdpHeader>();
		int portId = udpheader->getDestPort();
		reservePortId = portId;                //当读到新的�?’号包重新识别端口号以进行数据包的分�?
		EV << "UDP destport Id:" << portId << endl;
		packet->insertAtFront(udpheader);
	} else {
		EV << "fragment without udpheader, using default destport id:" << reservePortId << endl;
	}
	packet->insertAtFront(header);
	return reservePortId;
}
//该方法将端口号映射为数据包的优先�?
int TdmaMac::dispatchPktByPrior(int destPortId) {
	int priorQueueId = 0;                //默认优先级为0，入基础队列，否则给出对应的优先级下�?1
	if (destPortId == 3000) {
		priorQueueId = 0;
	} else {
		priorQueueId = destPortId - 3000;            //如端�?001入队列的编号�?001-3000-1
	}
	return priorQueueId;
}
//判断是否有业务数据包（来自于上层）需要发�?
bool TdmaMac::hasDataToSend() {
	int priorPkts = 0;
	for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
		priorPkts += dataQueues[iqueue]->getLength();
	}
	if (!txQueue->isEmpty() || priorPkts != 0) {
		return true;
	}
	return false;
}
//判断是否有业务数据包（来自于簇内跳传）需要发�?
bool TdmaMac::hasCachedDataToSend() {
	int priorCachedPkts = 0;
	for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
		priorCachedPkts += dataHopQueues[iqueue]->getLength();
	}
	if (!hopQueue.isEmpty() || priorCachedPkts != 0) {
		return true;
	}
	return false;
}
//判断是否有业务数据包（来自于簇头间跳传）需要发�?
bool TdmaMac::hasCachedHeadDataToSend() {
	int priorHeadCachedPkts = getClusterHeadPacketNumber();
	if (!headHopQueue.isEmpty() || priorHeadCachedPkts != 0) {
		return true;
	}
	return false;
}
// get the number of data packets of the cluster head node
int TdmaMac::getClusterHeadPacketNumber(){
	int priorHeadCachedPkts = 0;
	for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
		priorHeadCachedPkts += dataHeadHopQueues[iqueue]->getLength();
	}
	return priorHeadCachedPkts;
}
int TdmaMac::getHeadHopQueueLength() {
    return headHopQueue.getLength();
}
//判断是否有优先队列数据包需要发�?
bool TdmaMac::hasPriorDataToSend(vector<cQueue*> queues) {
	int priorPkts = 0;
	for (int iqueue = 0; iqueue < queues.size(); iqueue++) {
		priorPkts += queues[iqueue]->getLength();
	}
	if (priorPkts != 0) {
		return true;
	}
	return false;
}
//判断哪个优先队列数据包需要优先发�?
cQueue* TdmaMac::getPriorQueuePkt(vector<cQueue*> queues) {
	for (int iqueue = queues.size() - 1; iqueue >= 0; iqueue--) { //倒序遍历，表示优先级从高到低
		if (queues[iqueue]->getLength() != 0) {
			return queues[iqueue];
		}
	}
	throw cRuntimeError("[getPriorQueuePkt()] no prior pkts to send");
}
/**添加优先级队列相关数据结�?2022-2-27 done */

//节点处理上层数据包（ip包）
//getting upper packet and schedule
void TdmaMac::handleUpperPacket(Packet *packet) {
	if (role == DEAD) {
		EV << "I'm interfered nodes, i can't involve with pkt handles." << endl;
		return;
	}

	//getting src, dest, next infos
	//get dest port id to classify pkts
	int priorLevel = dispatchPktByPrior(getPktPrior(packet)); //调用时间在移除ipv4header之前，移除ackheader之后
	auto &header = packet->removeAtFront<Ipv4Header>();    //remember to release
	int srcId = getIdByIpv4Addr(header->getSrcAddress());
	int destId = getIdByIpv4Addr(header->getDestAddress());
//	if (srcId == 17 && destId == 6) {
//		cModule *currNodeModule = retrieveNode(nodeId);
//		currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_up");
//	}
	//set the hop nodeMac
	int nextId = RtTab[destId][1];
	packet->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(resolveIpv4Address(("nodes" + std::to_string(nextId)).c_str()));
	packet->insertAtFront(header);
	Ipv4Address test = packet->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
//	std::cout << "srcId:" << srcId << " destId:" << destId << " nextId:" << nextId << " [test]here is node-nextIpv4Addr:" << test << endl;
	if (priorLevel == 0) {
		txQueue->pushPacket(packet);
	} else {
		dataQueues[priorLevel - 1]->insert(packet);
		std::cout << "[(handleUpperPacket) queue control]: push priorLevel [" << priorLevel << "] into queue." << endl;
	}
	//count pkts num in queue
	scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
	scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
	scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
	scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
}
//节点处理下层数据包（从radio来的包）
//caching the packet or send to upper layer
void TdmaMac::handleLowerPacket(Packet *packet) {
	if (role == DEAD) {
		EV << "I'm interfered nodes, i can't involve with pkt handles." << endl;
		return;
	}
	//drop packet with bit error
	if (packet->hasBitError()) {
//		std::cout << "nodeId: " << nodeId << " Received frame '" << packet->getName() << "' contains bit errors or collision, dropping it" << endl;
		PacketDropDetails details;
		details.setReason(INCORRECTLY_RECEIVED);
		emit(packetDroppedSignal, packet, &details);
		delete packet;
		return;
	}
	//handle Hello Packet
	if (packet->isName("HELLO")) {
		handlePkt(HELLO, packet);
	}
	//handle GAPSAR packet
	else if (packet->isName("BeaconSAR")) {
		handlePkt(GAPSAR, packet);
	} else if (packet->isName("REPLY")) {
		handlePkt(REPLY, packet);
	} else if (packet->isName("SAA")) {
		handlePkt(SAA, packet);
	} else if (packet->isName("SAR")) {
		handlePkt(SAR, packet);
	} else if (packet->isName("ERROR")) {
		std::cout << "[pkt infos]: ERROR packet, why?" << endl;
	} else if (packet->isName("TC")) {
		handlePkt(TC, packet);
	}
	//handle CNFrame packet
	else if (packet->isName("CN")) {
		handlePkt(CN, packet);
	}
	//handle ICH packet
	else if (packet->isName("ICH")) {
		handlePkt(ICH, packet);
	} else if (packet->isName("FRE")) {
		handlePkt(FRE, packet);
	} else if (packet->isName("SAR")) {
		handlePkt(SAR, packet);
	} else if (packet->isName("M_ADV")) {
		handlePkt(M_ADV, packet);
	} else if (packet->isName("M_IN_ADV")) {
		handlePkt(M_IN_ADV, packet);
	} else if (packet->isName("M_JOIN")) {
		handlePkt(M_JOIN, packet);
	} else if (packet->isName("M_FOR_RELAY")) {
		handlePkt(M_FOR_RELAY, packet);
	} else if (packet->isName("M_RELAY")) {
		handlePkt(M_RELAY, packet);
	} else if (packet->isName("M_RREPLY")) {
		handlePkt(M_RREPLY, packet);
	} else if (packet->isName("M_SCHEDULE")) {
		handlePkt(M_SCHEDULE, packet);
	} else if (packet->isName("M_ADV_D")) {
		handlePkt(M_ADV_D, packet);
	} else if (packet->isName("M_JOIN_D")) {
		handlePkt(M_JOIN_D, packet);
	} else if (packet->isName("M_SCHEDULE_D")) {
		handlePkt(M_SCHEDULE_D, packet);
	} else if (packet->isName("M_IN_ADV_D")) {
		handlePkt(M_IN_ADV_D, packet);
	} else if (packet->isName("M_FOR_RELAY_D")) {
		handlePkt(M_FOR_RELAY_D, packet);
	} else if (packet->isName("M_RELAY_D")) {
		handlePkt(M_RELAY_D, packet);
	} else if (packet->isName("M_RREPLY_D")) {
		handlePkt(M_RREPLY_D, packet);
	} else if (packet->isName("M_ADV_S")) {
		handlePkt(M_ADV_S, packet);
	} else if (packet->isName("M_JOIN_S")) {
		handlePkt(M_JOIN_S, packet);
	} else if (packet->isName("M_SCHEDULE_S")) {
		handlePkt(M_SCHEDULE_S, packet);
	} else if (packet->isName("M_IN_ADV_S")) {
		handlePkt(M_IN_ADV_S, packet);
	} else if (packet->isName("M_FOR_RELAY_S")) {
		handlePkt(M_FOR_RELAY_S, packet);
	} else if (packet->isName("M_RELAY_S")) {
		handlePkt(M_RELAY_S, packet);
	} else if (packet->isName("M_RREPLY_S")) {
		handlePkt(M_RREPLY_S, packet);
	} else if (packet->isName("INTERFERE")) {
		EV << "receive a interfere pkt from nodes24 or 25." << endl;
	}	//if do not drop, then check whether it should be cached or sendup
	else if (!dropFrameNotForUs(packet)) {
		//handle application datagram
		std::cout << "handleLowerPacket nodeId: " << nodeId << " SimTime: " << simTime().dbl() <<endl;
		std::cout << "nodeId: " << nodeId << " [pkt infos]: " << packet->str() << endl;
		auto &ackHeader = packet->removeAtFront<AckingMacHeader>();
		std::cout << "nodeId: " << nodeId << "[pkt infos]: " << ackHeader->info() << endl;

	    // 添加调试：统计节点16发来的数据包
//	    if (nodeId == 4) {
//	        static int receivedFromNode16 = 0;
//	        static int droppedFromNode16 = 0;
//
//	        // 检查是否来自节点16
//			auto &macHeader = packet->removeAtFront<AckingMacHeader>();
//			int srcId = getIdByMacAddr(macHeader->getSrc());
//
//	        if (srcId == 23) {
//	            if (packet->hasBitError()) {
//	                droppedFromNode16++;
//	                std::cout << "[DEBUG] 节点4: 丢弃来自节点23的数据包 #" << droppedFromNode16
//	                          << " (BitError), 时间=" << simTime().dbl() << endl;
//	            } else {
//	                receivedFromNode16++;
//	                std::cout << "[DEBUG] 节点4: 成功接收来自节点23的数据包 #" << receivedFromNode16
//	                          << ", 时间=" << simTime().dbl() << endl;
//	            }
//	        }
//	    }

		int currSrcId = getIdByMacAddr(ackHeader->getSrc());
		int currDestId = getIdByMacAddr(ackHeader->getDest());
		int pktPriorLevel = dispatchPktByPrior(getPktPrior(packet));	//调用时间在移除ipv4header之前，移除ackheader之后
//		std::cout << "nodeId: " << nodeId << "[pkt infos] currsrcId:" << currSrcId << " currdestId:" << currDestId << " priorLevel is:["
//				<< pktPriorLevel << "]" << endl;

		auto &ipv4Header = packet->removeAtFront<Ipv4Header>();
//		std::cout << "nodeId: " << nodeId << "[pkt infos]: " << ipv4Header->info() << endl;

		int srcId = getIdByIpv4Addr(ipv4Header->getSrcAddress());
		int destId = getIdByIpv4Addr(ipv4Header->getDestAddress());
		if (srcId == 17 && destId == 6) {
			cModule *currNodeModule = retrieveNode(nodeId);
			if (nodeId == 3) {
				currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_yellow");
			} else {
				currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_green");
			}
		}
		//set the hop nodeMac
		int nextId = getIdByMacAddr(ackHeader->getDest());
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int currentSlotIndex = currentGlobalSlotIndex % frameLength;
//		std::cout << "slot: " << currentSlotIndex << " currentFrameIndex: " << currentFrameIndex << endl;
//		std::cout << "[pkt infos] srcId:" << srcId << " nextId:" << nextId << " destId:" << destId << endl;
		//if it's my own packet, then sendup
		if (destId == nodeId && nextId == destId) {
			cModule *currNodeModule = retrieveNode(nodeId);
			currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_down");

			//            error("stop and check");
			packet->insertAtFront(ipv4Header);
			packet->insertAtFront(ackHeader);
			std::cout << "nodeId: " << nodeId << " [arrived] Passing up contained packet '" << packet->getName() << "' to higher layer" << endl;
			decapsulate(packet);
			sendUp(packet);
			//            error("check directed-receiving");
			//5-12 by xjtutzh
			execDataAnalysis(packet, pktPriorLevel);
		} else if (nextId == nodeId) {    //if not my pkt, then update the hopId
			//replace the next addr with new nodeMac  change by sdh
			int hopId = RtTab[destId][1];
//			std::cout << "nodeId: " << nodeId << " [pkt infos] nextHopId:" << hopId << endl;
//			if (hopId == -1 && nodeId >= clusterNum) {
//				return;
//			}
			// 如果路由表中没有到目的节点的下一跳
			if (hopId == -1) {
				if (nodeId >= clusterNum) {
					// 非簇头节点：无法找到下一跳路由，直接丢弃包
					std::cout << "nodeId: " << nodeId << " [DROP] No route to destId:" << destId << ", dropping packet." << endl;
					return;
				} else {
					// 簇头节点：找距离最近的簇头节点作为下一跳
					int nearestCH = -1;
					double minDist = DBL_MAX;
					double myX = getPosX(nodeId);
					double myY = getPosY(nodeId);

					// 遍历所有簇头节点，找距离最近的
					for (int i = 0; i < clusterNum; i++) {
						if (i == nodeId)
							continue;  // 跳过自己

						double chX = getPosX(i);
						double chY = getPosY(i);
						double dist = sqrt((myX - chX) * (myX - chX) + (myY - chY) * (myY - chY));

						if (dist < minDist) {
							minDist = dist;
							nearestCH = i;
						}
					}

					if (nearestCH != -1) {
						hopId = nearestCH;
						std::cout << "nodeId: " << nodeId << " [ROUTE] destId:" << destId << " -> via nearest CH:" << nearestCH << " (distance=" << minDist << ")" << endl;
					} else {
						// 找不到最近的簇头，丢弃数据包
						std::cout << "nodeId: " << nodeId << " [DROP] Cannot find nearest CH for destId:" << destId << endl;
						return;
					}
				}
			}

			packet->insertAtFront(ipv4Header);
			MacAddress nextHopMacAddr = resolveMacAddress(("nodes" + std::to_string(hopId)).c_str());
			//push into hopQueue and wait for retrans
			std::cout << "nodeId: " << nodeId << "[hopping] Packet is not destined to us, but caching '" << packet->getName() << "' it to retransmit"
					<< endl;

			packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::ipv4);
			packet->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(resolveIpv4Address(("nodes" + std::to_string(hopId)).c_str()));
			packet->addTagIfAbsent<MacAddressReq>()->setDestAddress(resolveMacAddress(("nodes" + std::to_string(destId)).c_str()));
			packet->addTagIfAbsent<MacAddressReq>()->setSrcAddress(resolveMacAddress(("nodes" + std::to_string(srcId)).c_str()));

			//数据包分拣按照优先级入队�?
			int priorLevel = dispatchPktByPrior(getPktPrior(packet));		//调用时间在添加ackheader之后
			if (nodeId < clusterNum && hopId < clusterNum) {            //簇首之间数据包有单独的缓存队�?change by sdh
				if (priorLevel == 0) {
					headHopQueue.insert(packet);
				} else {
					dataHeadHopQueues[priorLevel - 1]->insert(packet);
					EV << "[(handleLowerPacket) queue control]: push priorLevel [" << priorLevel << "] into head hop queue." << endl;
					//                    error("check head-hop-datagram dispacth.");
				}
			} else {            //簇内数据包的缓存队列
				if (priorLevel == 0) {
					hopQueue.insert(packet);
				} else {
					dataHopQueues[priorLevel - 1]->insert(packet);
					EV << "[(handleLowerPacket) queue control]: push priorLevel [" << priorLevel << "] into hop queue." << endl;
				}
			}
			scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
			scheduler->reportHopBufferStatus(nodeId, headHopQueue.getLength());
		}
	}
//7-13
//    delete packet;
}

void TdmaMac::handleMessageWhenDown(cMessage *message) {
	return;
}

void TdmaMac::acked(Packet *frame) {
	Enter_Method_Silent();
	ASSERT(useAck);
	if (currentTxFrame == nullptr) {
		throw cRuntimeError("Unexpected ACK received");
	}
	std::cout << "AckingMac::acked(" << frame->getFullName() << ") is accepted" << endl;
	cancelEvent(ackTimeoutMsg);
	deleteCurrentTxFrame();
	//count pkts num in queue
	//report buffer status
	scheduler->reportBufferStatus(nodeId, txQueue->getNumPackets());
	scheduler->reportCtrlBufferStatus(nodeId, ctrlQueue.getLength());
	scheduler->reportGapBufferStatus(nodeId, gapQueue.getLength());
	scheduler->reportHopBufferStatus(nodeId, hopQueue.getLength());
	currentTransmissionAttemps = 0;
}

void TdmaMac::receiveSignal(cComponent *source, simsignal_t signalID, intval_t value, cObject *details) {
	EV << "TdmaMac: Ignoring radio initiated transmission" << endl;
}

//get "my" next slot
//获取下一个可用时�?
simtime_t TdmaMac::getNextTransmissionSlot() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;
	// Loop through the schedule and see if there is a grant
	for (int i = startIndex; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			return (currentGlobalSlotIndex + i - currentSlotIndex) * slotDuration;
		}
	}
	throw cRuntimeError("TdmaMac thinks we have a next grant but can't find it");
	return 0;
}

//get "my" next slot within given range [startIndex,endIndex)
//获取指定范围内的下一个可用时�?
simtime_t TdmaMac::getNextTransmissionSlot(int endIndex) {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;
	// Loop through the schedule and see if there is a grant
	for (int i = startIndex; i < endIndex; i++) {
		if (schedule[i] == nodeId) {
			return (currentGlobalSlotIndex + i - currentSlotIndex) * slotDuration;
		}
	}
	throw cRuntimeError("TdmaMac thinks we have a next grant but can't find it");
	return 0;
}

//getting next slot schedule frame
//获取下一帧的第一个可用时�?
simtime_t TdmaMac::getFirstSlotInNextFrame() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength;
	int nextFrameindex = currentFrameIndex + 1;    //next frame id
	for (int i = 0; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			return (nextFrameindex * frameLength + i) * slotDuration;
		}
	}
	throw cRuntimeError("TdmaMac thinks we have a grant but can't find it");
	return 0;
}

//getting next slot schedule frame within given range [startIndex,endIndex)
simtime_t TdmaMac::getFirstSlotInNextFrame(int startIndex, int endIndex) {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength;
	int nextFrameindex = currentFrameIndex + 1;    //next frame id

	for (int i = startIndex; i < endIndex; i++) {
		if (schedule[i] == nodeId) {
			return (nextFrameindex * frameLength + i) * slotDuration;
		}
	}
	throw cRuntimeError("TdmaMac thinks we have a grant but can't find it");
	return 0;
}

//return current slot index
int TdmaMac::getCurrentSlotIndex() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	return currentSlotIndex;
}
//get current frame index
int TdmaMac::getCurrentFrameIndex() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = (currentGlobalSlotIndex / frameLength);
	return currentFrameIndex;
}
//find node id by its mac addr
//通过节点编号获取节点mac地址
int TdmaMac::getIdByMacAddr(MacAddress nodeMacAddr) {
	int nodeId;
	const char *nodeNameStr;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (nodeId = 0; nodeId < topo.getNumNodes(); nodeId++) {
		nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
		if (resolveMacAddress(nodeNameStr) == nodeMacAddr) {
			return nodeId;
		}
	}
	return nodeId;
}

//find node id by its ipv4 addr
//通过节点编号获取节点ip地址
int TdmaMac::getIdByIpv4Addr(Ipv4Address nodeIpv4Addr) {
	int nodeId;
	const char *nodeNameStr;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (nodeId = 0; nodeId < topo.getNumNodes(); nodeId++) {
		nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
		if (resolveIpv4Address(nodeNameStr) == nodeIpv4Addr) {
			return nodeId;
		}
	}
	return nodeId;
}

//check whether there is a assigned slot, grant the slot when it's matched
//Check if there are any available time slots for the current node
//It is only called in setSchedule
bool TdmaMac::hasGrant() {
	for (int i = 0; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			return true;
		}
	}
	return false;
}

//check whether there is a assigned slot within given range [startIndex,endIndex)
//Check whether there are available time slots for the current node within the specified range
bool TdmaMac::hasGrant(int startIndex, int endIndex) {
	for (int i = startIndex; i < endIndex; i++) {
		if (schedule[i] == nodeId) {
			return true;
		}
	}
	return false;
}

//check if there is more slots to grant
//Check if there are any available time slots for the current node in the future
bool TdmaMac::hasFutureGrant() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;
//	EV << "CurrentSlotIndex: " << currentSlotIndex << " (" << currentGlobalSlotIndex << ")" << endl;
	//get the next matched slot
	for (int i = startIndex; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			EV << "Next grant @ slot " << i << endl;
			return true;
		}
	}
	EV << "No future grant, will wait until next scheduling" << endl;
	return false;
}

//check if there is more slots to grant within given range [startIndex,endIndex)
//查看后续指定范围内是否有当前节点的可用时�?
bool TdmaMac::hasFutureGrant(int endIndex) {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;

//	EV << "CurrentSlotIndex: " << currentSlotIndex << " (" << currentGlobalSlotIndex << ")" << endl;
	//get the next matched slot
	for (int i = startIndex; i < endIndex; i++) {
		if (schedule[i] == nodeId) {
			EV << "Next grant @ slot " << i << endl;
			return true;
		}
	}
	EV << "No future grant, will wait until next scheduling" << endl;
	return false;
}

//resolve macAddr for given node
//将对应字符串映射为mac地址
MacAddress TdmaMac::resolveMacAddress(const char *nodeMacAddr) {
	MacAddress temp;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (int i = 0; i < topo.getNumNodes(); i++) {
		cModule *dhost = topo.getNode(i)->getModule();
		if (strcmp(dhost->getFullName(), nodeMacAddr) == 0) {
			IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
			temp = (it->getInterface(1))->getMacAddress();
		}
	}
	return temp;
}

//resolve ipAddr for given node
//将对应字符串映射为ip地址
Ipv4Address TdmaMac::resolveIpv4Address(const char *nodeIpv4Addr) {
	Ipv4Address temp;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (int i = 0; i < topo.getNumNodes(); i++) {
		cModule *dhost = topo.getNode(i)->getModule();
		if (strcmp(dhost->getFullName(), nodeIpv4Addr) == 0) {
			IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
			temp = (it->getInterface(1))->getIpv4Address();
		}
	}
	return temp;
}

//get frame type by super frame structure
//获取当前的帧类型
MacFrameType TdmaMac::getFrameType() {
	//get current frameType
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;

	EV << "current frame index is:" << currentFrameIndex << endl;
	EV << "current super frame index is:" << currentFrameIndex / 20 << endl;

	MacFrameType currentFrameType;
	TimeFrameType currentType = (TimeFrameType) superFrame[currentFrameIndex % 20];
	switch (currentType) {
	case HelloFrame:
		EV << "[frame info]current frame type is: HELLO frame from node[" << nodeId << "]" << endl;
		currentFrameType = HELLO;
		break;
	case ReplyFrame:
		EV << "[frame info]current frame type is: REPLY frame from node[" << nodeId << "]" << endl;
		currentFrameType = REPLY;
		break;
	case SARTimeFrame:
		EV << "[frame info]current frame type is: SAR frame from node[" << nodeId << "]" << endl;
		currentFrameType = SAR;
		break;
	case SAATimeFrame:
		EV << "[frame info]current frame type is: SAA frame from node[" << nodeId << "]" << endl;
		currentFrameType = SAA;
		break;
	case PathFrame:
		EV << "[frame info]current frame type is: PATH frame from node[" << nodeId << "]" << endl;
		currentFrameType = ICR;
		break;
	case TopFrame:
		EV << "[frame info]current frame type is: TOP frame from node[" << nodeId << "]" << endl;
		currentFrameType = TC;
		break;
	default:
		currentFrameType = HELLO;
		break;
	}
	return currentFrameType;
}

/**
 * 数据结构打印函数
 */
void TdmaMac::displayNodeLoadTab() {
	EV << "TdmaMac: display nodeLoadTab of nodes" << nodeId << endl;
	EV << "          nodeMac          |          nodeLoad          " << endl;
	EV << "---------------------------+----------------------------" << endl;
	//foreach map nodeLoadTab key-value(nodeMac-nodeLoad)
	for (auto nodeLoadIt = nodeLoadTab.begin(); nodeLoadIt != nodeLoadTab.end(); ++nodeLoadIt) {
		EV << "     " << nodeLoadIt->first << "     |     " << nodeLoadIt->second << "      " << endl;
	}
	EV << "---------------------------+----------------------------" << endl;
}

void TdmaMac::displayNodeSchedule() {
	if (nodeId < clusterNum) {
		std::cout << "---------nodeId" << nodeId << "---------" << endl;
		std::cout << "------------+--------------" << endl;
		for (int i = 0; i < schedule.size(); i++) {
			std::cout << "       " << i << "    |   " << schedule[i] << endl;
		}
		std::cout << "------------+--------------" << endl;
	}
}
// Cluster head nodes display scheduling
void TdmaMac::displayClusterNodeTab() {
	std::cout << "---------nodeId" << nodeId << "---------" << endl;
	std::cout << "------------+--------------" << endl;
	int index = 0;
	for (auto ctrlIt = clusterNodeTab.begin(); ctrlIt != clusterNodeTab.end(); ++ctrlIt) {
		if (ctrlIt->second) {
			std::cout << "Element[" << index << "] is nodes[" << ctrlIt->first << "]" << endl;
		}
		index++;
	}
	std::cout << "------------+--------------" << endl;
}

//print NbTab of node i
void TdmaMac::displayNbTab() {
	EV << "TdmaMac: display NbTab of nodes" << nodeId << endl;
	EV << "                        NegihborNodeId                          " << endl;
	EV << "---------------------------+----------------------------" << endl;
	for (int i = 0; i < inbseq; i++) {
		EV << Inb_Tab[i].NB_ID << "||" << Inb_Tab[i].NB_LOAD << "||" << Inb_Tab[i].createTime << endl;
	}
	EV << "---------------------------+----------------------------" << endl;

}

//print TcTab of node i
void TdmaMac::printfTcTab() {
	std::cout << "....TC_Tab of node " << nodeId << "...." << endl;
    // 2. 检查tc_no的合理性
    std::cout << "Debug: tc_no = " << tc_no << std::endl;
    if (tc_no > 100) {
        std::cerr << "ERROR: tc_no is non-positive: " << tc_no << std::endl;
        return;
    }
	for (int i = 0; i < tc_no; i++) {
		std::cout << "destId:" << Tc_Tab[i].T_dest_ID << "||lastId:" << Tc_Tab[i].T_last_ID << "||LOAD:" << Tc_Tab[i].T_LOAD << "||SIR:" << Tc_Tab[i].SNR
					<< "||isValid:" << Tc_Tab[i].isValid << endl;
	}
	std::cout << "----------- end --------------------"<< endl;
}
void TdmaMac::printfEtcTab() {
	std::cout << "....ETC_Tab of node " << nodeId << "...." << endl;
	for (int i = 0; i < etc_no; i++) {
		std::cout << "destId:" << Etc_Tab[i].T_dest_ID << "||lastId:" << Etc_Tab[i].T_last_ID << "||LOAD:" << Etc_Tab[i].T_LOAD << "||SIR:" << Etc_Tab[i].SNR
					<< "||isValid:" << Etc_Tab[i].isValid << endl;
	}
	std::cout << "----------- end --------------------" << endl;
}

//print a globalTopology
void TdmaMac::printGlobalTopology() {
	EV << "The globalTopology of the node:" << endl;
	for (int i = 0; i < 100; i++) {
		for (int j = 0; j < 100; j++) {
			EV << globalTopology[i][j] << endl;
		}
	}
}

//print RtTab of node i
void TdmaMac::printRtTab() {
//	std::cout << "=====desId=====||=====nextHop=====" << endl;
//	for (int i = 0; i < 100; i++) {
//		std::cout << "=====" << RtTab[i][0] << "=====||=====" << RtTab[i][1] << "=====" << endl;
//	}
	std::cout << "desID:   ";
	for (int i = 0; i < 100; i++) {
		std::cout << RtTab[i][0] << "   ";
	}
	std::cout << endl;
	std::cout << "nextHop: ";
	for (int i = 0; i < 100; i++) {
		std::cout << RtTab[i][1] << "   ";
	}
	std::cout << endl;
}

void TdmaMac::displayCNbTab() {
	EV << "TdmaMac: display CNbTab of nodes" << nodeId << endl;
	EV << "                        ClusterHeadNegihborNodeId                          " << endl;
	EV << "---------------------------+----------------------------" << endl;
	for (int i = 0; i < enbseq; i++) {
		EV << Enb_Tab[i].NB_ID << "||" << Enb_Tab[i].NB_LOAD << "||" << Enb_Tab[i].isValid << endl;
	}
	EV << "---------------------------+----------------------------" << endl;

}

void TdmaMac::displayInClusterNodeTab() {
	EV << "TdmaMac: display InClusterNodeTab of nodes" << nodeId << endl;
	EV << "chId || virtualId || realId || seq" << endl;
	EV << "---------------------------+----------------------------" << endl;
	for (int i = 0; i < in_cn_no; i++) {
		EV << inClusterNode_Tab[i].C_head_ID << "||" << inClusterNode_Tab[i].I_virtual_ID << "||" << inClusterNode_Tab[i].I_real_ID << "||"
					<< inClusterNode_Tab[i].I_SEQ << endl;
	}
	EV << "---------------------------+----------------------------" << endl;
}

void TdmaMac::printfICHTab() {

}

/**
 * 收到包之后的处理函数
 */
//handle packets,not used by 12-13(xjtutzh)
void TdmaMac::handlePkt(MacFrameType frameType, Packet *packet) {
	switch (frameType) {
	case SAR:
		handleSARFrame(packet);
		break;
	case SAA:
		handleSAAFrame(packet);
		break;
	case HELLO:
		handleHelloFrame(packet);
		break;
	case GAPSAR:
		handleGAPSARFrame(packet);
		break;
	case GAPSAA:
		handleGAPSAAFrame(packet);
		break;
	case REPLY:
		handleReplyFrame(packet);
		break;
	case TC:
		handleTcFrame(packet);
		break;
	case ICR:
		//        handleICR(packet);
		break;
	case CN:
		handleCnFrame(packet);
		break;
	case ICH:
		handleIchFrame(packet);
		break;
	case FRE:
		handleFreFrame(packet);
		break;
	case M_ADV:
		handleMAdvFrame(packet);
		break;
	case M_IN_ADV:
		handleMInAdvFrame(packet);
		break;
	case M_JOIN:
		handleMJoinFrame(packet);
		break;
	case M_FOR_RELAY:
		handleMForRelayFrame(packet);
		break;
	case M_RELAY:
		handleMRelayFrame(packet);
		break;
	case M_RREPLY:
		handleMRReplyFrame(packet);
		break;
	case M_SCHEDULE:
		handleMScheduleFrame(packet);
		break;
	case M_ADV_D:
		handleMAdvDirectedFrame(packet);
		break;
	case M_JOIN_D:
		handleMJoinDirectedFrame(packet);
		break;
	case M_SCHEDULE_D:
		handleMScheduleDirectedFrame(packet);
		break;
	case M_IN_ADV_D:
		handleMInAdvDirectedFrame(packet);
		break;
	case M_FOR_RELAY_D:
		handleMForRelayDirectedFrame(packet);
		break;
	case M_RELAY_D:
		handleMRelayDirectedFrame(packet);
		break;
	case M_RREPLY_D:
		handleMRReplyDirectedFrame(packet);
		break;
	case M_ADV_S:
		handleMAdvSidelobeFrame(packet);
		break;
	case M_JOIN_S:
		handleMJoinSidelobeFrame(packet);
		break;
	case M_SCHEDULE_S:
		handleMScheduleSidelobeFrame(packet);
		break;
	case M_IN_ADV_S:
		handleMInAdvSidelobeFrame(packet);
		break;
	case M_FOR_RELAY_S:
		handleMForRelaySidelobeFrame(packet);
		break;
	case M_RELAY_S:
		handleMRelaySidelobeFrame(packet);
		break;
	case M_RREPLY_S:
		handleMRReplySidelobeFrame(packet);
		break;
	default:
		break;
	}
}

void TdmaMac::handleHelloFrame(Packet *HelloFrame) {
	//get current frame index
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = int(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int superFrameIndex = currentFrameIndex / superFrameNum;
	EV << "[hellomac frame]:" << HelloFrame->info() << endl;
	HelloFrame->trimFront();
	HelloFrame->trimBack();
	HelloFrame->removeAtFront<UnitDiskPhyHeader>();

	auto helloData = HelloFrame->peekAtFront<HELLOFrame>();
	EV << "[pkt infos]: " << HelloFrame->str() << endl;
	int srcNodeId = getIdByMacAddr(helloData->getHELLOSrc());
	EV << "receive a HELLO packet from: nodes[" << srcNodeId << "]." << endl;

	if (currentSlotIndex == 33) {    //簇首间的邻居发现过程，在业务数据段的33时隙进行
		/*
		 * 首先判断簇间候选邻居节点中是否已经存在该节�?
		 */
		bool newecnbTablist = true;    //新节点的标志�?
		for (int i = 0; i < ecnbseq; i++) {
			//如果存在该节点，需要对于节点的信息进行更新
			if (Ecnb_Tab[i].can_nb_ID == getIdByMacAddr(helloData->getHELLOSrc()) && newecnbTablist) {
				newecnbTablist = false;
				Ecnb_Tab[i].can_nb_LOAD = helloData->getLoad();
				Ecnb_Tab[i].createTime = superFrameIndex;
				Ecnb_Tab[i].can_nb_SNR = computeLinkSIRwithMultiBandInterference(nodeId, getIdByMacAddr(helloData->getHELLOSrc()));
				Ecnb_Tab[i].energy = helloData->getEnergy();
				break;
			}
		}
		//如果节点不存在则将该节点添加到簇内候选邻居信息表�?
		if (newecnbTablist) {
			//            Icnb_Tab[icnbseq].Local_ID = nodeId;
			Ecnb_Tab[ecnbseq].can_nb_ID = getIdByMacAddr(helloData->getHELLOSrc());
			Ecnb_Tab[ecnbseq].can_nb_LOAD = helloData->getLoad();
			Ecnb_Tab[ecnbseq].createTime = superFrameIndex;
			Ecnb_Tab[ecnbseq].isValid = 1;
			Ecnb_Tab[ecnbseq].can_nb_SNR = computeLinkSIRwithMultiBandInterference(nodeId, getIdByMacAddr(helloData->getHELLOSrc()));
			Ecnb_Tab[ecnbseq].energy = helloData->getEnergy();
			ecnbseq++;
		}

		EV << "display the ecnbtab" << endl;
		for (int i = 0; i < ecnbseq; i++) {
			EV << Ecnb_Tab[i].can_nb_ID << endl;
		}
	} else {
		bool newcnbTablist = true;    //新节点的标志�?
		for (int i = 0; i < icnbseq; i++) {
			//如果存在该节点，需要对于节点的信息进行更新
			if (Icnb_Tab[i].can_nb_ID == getIdByMacAddr(helloData->getHELLOSrc()) && newcnbTablist) {
				newcnbTablist = false;
				Icnb_Tab[i].can_nb_LOAD = helloData->getLoad();
				Icnb_Tab[i].createTime = superFrameIndex;
				Icnb_Tab[i].can_nb_SNR = computeSIR(nodeId, Icnb_Tab[i].can_nb_ID, assignedFrequency);
				Icnb_Tab[i].energy = helloData->getEnergy();
				break;
			}
		}
		//如果节点不存在则将该节点添加到簇内候选邻居信息表�?
		if (newcnbTablist) {
			//            Icnb_Tab[icnbseq].Local_ID = nodeId;
			Icnb_Tab[icnbseq].can_nb_ID = getIdByMacAddr(helloData->getHELLOSrc());
			Icnb_Tab[icnbseq].can_nb_LOAD = helloData->getLoad();
			Icnb_Tab[icnbseq].createTime = superFrameIndex;
			Icnb_Tab[icnbseq].isValid = 1;
			Icnb_Tab[icnbseq].can_nb_SNR = computeSIR(nodeId, getIdByMacAddr(helloData->getHELLOSrc()), assignedFrequency);
			Icnb_Tab[icnbseq].energy = helloData->getEnergy();
			icnbseq++;
		}
		//测试
		EV << "display the icnbtab" << endl;
		for (int i = 0; i < icnbseq; i++) {
			EV << Icnb_Tab[i].can_nb_ID << endl;
		}
	}
}

void TdmaMac::handleTcFrame(Packet *TcFrame) {
	TcFrame->trimFront();
	TcFrame->trimBack();
	TcFrame->removeAtFront<UnitDiskPhyHeader>();

	auto tcData = TcFrame->peekAtFront<TCFrame>();
//	std::cout << "nodeId: " << nodeId << " [pkt infos]: " << TcFrame->str() << endl;
//	std::cout << "receive a TC packet from: nodes[" << getIdByMacAddr(tcData->getSrc()) << "]." << endl;
	bool find_it = false;
	// 8 indicates 8 topological blocks, which should represent the maximum of 8 nodes within a cluster.
	for (int i = 0; i < 8; i++) {
		find_it = false;
		for (int j = 0; j < tl_no; j++) {
			if (tcData->getTCB(i).getOriginal_ID() == Tl_Tab[j].TLId) { //拓扑表中存在该选项，进行更�?
				find_it = true;
				if (tcData->getTCB(i).getTCBlock_Seq() > Tl_Tab[j].TLSeq) { //序列号更大时才更�?
					Tl_Tab[j].TLSeq = tcData->getTCB(i).getTCBlock_Seq();
					Tl_Tab[j].TLSign = 100;
					Tl_Tab[j].TLId = tcData->getTCB(i).getOriginal_ID();
					Tl_Tab[j].TLNbCnt = tcData->getTCB(i).getNb_Cnt();
					for (int k = 0; k < Tl_Tab[j].TLNbCnt; k++) {
						Tl_Tab[j].TL_NB[k].TL_NB_ID = tcData->getTCB(i).getNB_BL(k).getNb_ID();
						Tl_Tab[j].TL_NB[k].TL_NB_LOAD = tcData->getTCB(i).getNB_BL(k).getNB_Load();
						Tl_Tab[j].TL_NB[k].TL_NB_ENERGY = tcData->getTCB(i).getNB_BL(k).getEnergy();
						Tl_Tab[j].TL_NB[k].TL_NB_SNR = tcData->getTCB(i).getNB_BL(k).getSNR();
					}
					break;
				} else {
					continue;
				}
			}
		}
		if (find_it == false) {    //没有找到该表�?
			Tl_Tab[tl_no].TLSeq = tcData->getTCB(i).getTCBlock_Seq();
			Tl_Tab[tl_no].TLSign = 100;
			Tl_Tab[tl_no].TLId = tcData->getTCB(i).getOriginal_ID();
			Tl_Tab[tl_no].TLNbCnt = tcData->getTCB(i).getNb_Cnt();
			for (int k = 0; k < Tl_Tab[tl_no].TLNbCnt; k++) {
				Tl_Tab[tl_no].TL_NB[k].TL_NB_ID = tcData->getTCB(i).getNB_BL(k).getNb_ID();
				Tl_Tab[tl_no].TL_NB[k].TL_NB_LOAD = tcData->getTCB(i).getNB_BL(k).getNB_Load();
				Tl_Tab[tl_no].TL_NB[k].TL_NB_ENERGY = tcData->getTCB(i).getNB_BL(k).getEnergy();
				Tl_Tab[tl_no].TL_NB[k].TL_NB_SNR = tcData->getTCB(i).getNB_BL(k).getSNR();
			}
			tl_no++;
		}
	}
//	std::cout << "nodeId: "  << nodeId << "  tl_no: " << tl_no << endl;
}

void TdmaMac::handleReplyFrame(Packet *ReplyFrame) {
	EV << "[reply mac frame]:" << ReplyFrame->info() << endl;
	ReplyFrame->trimFront();
	ReplyFrame->trimBack();
	ReplyFrame->removeAtFront<UnitDiskPhyHeader>();
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = int(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int superFrameIndex = currentFrameIndex / superFrameNum;
	if (currentSlotIndex == 33) {    //簇间reply�?
		auto replyData = ReplyFrame->peekAtFront<REPLYFrame>();
		int srcNodeId = replyData->getRE_ID();
		EV << "[pkt infos]: " << ReplyFrame->str() << endl;
		EV << "receive a REPLY packet from: nodes[" << srcNodeId << "]." << endl;
		bool isBreakloop = true;
		bool newlist = true;
		for (int i = 0; i < enbseq && newlist; i++) {
			if (Enb_Tab[i].NB_ID == srcNodeId) {    //邻居列表中已有该节点
				Enb_Tab[i].Local_ID = nodeId;
				newlist = false;
				break;
			} else {
				continue;
			}
		}
		if (newlist) {
			// The meaning of "16" is that 16 cluster heads have been reserved.
			for (int i = 0; i < 16 && isBreakloop; i++) {
				if (Ecnb_Tab[i].can_nb_ID == srcNodeId) {    //对方节点为本节点的待确认节点
					for (int j = 0; j < replyData->getCnbCnt(); j++) {
						if (replyData->getCnb(j) == nodeId) {  //本节点也是对方节点的待确认节�?
							Enb_Tab[enbseq].Local_ID = nodeId;
							Enb_Tab[enbseq].NB_ID = srcNodeId;
							Enb_Tab[enbseq].NB_LOAD = Ecnb_Tab[i].can_nb_LOAD;
							Enb_Tab[enbseq].SNR = Ecnb_Tab[i].can_nb_SNR;
							Enb_Tab[enbseq].createTime = Ecnb_Tab[i].createTime;
							Enb_Tab[enbseq].isValid = Ecnb_Tab[i].isValid;
							Enb_Tab[enbseq].energy = Ecnb_Tab[i].energy;
							enbseq++;
							isBreakloop = false;
							break;
						} else {    // 本节点非对方节点待确认节�?
							continue;
						}
					}
				} else {
					continue;
				}
			}
		}
		EV << "display the enbtab" << endl;
		for (int i = 0; i < enbseq; i++) {
			EV << Enb_Tab[i].NB_ID << endl;
		}
	} else {    //簇内reply�?
		auto replyData = ReplyFrame->peekAtFront<REPLYFrame>();
		int srcNodeId = replyData->getRE_ID();
		EV << "[pkt infos]: " << ReplyFrame->str() << endl;
		EV << "receive a REPLY packet from: nodes[" << srcNodeId << "]." << endl;
		//update nodeLoadTab
		const char *srcNodeMacStr = ("nodes" + std::to_string(srcNodeId)).c_str();
		MacAddress srcNodeMacAddr = resolveMacAddress(srcNodeMacStr);
		map<MacAddress, int>::iterator iter = nodeLoadTab.find(srcNodeMacAddr);
		if (iter != nodeLoadTab.end()) {
			nodeLoadTab[srcNodeMacAddr] = replyData->getRE_Load();
		} else {
			nodeLoadTab.insert(make_pair(srcNodeMacAddr, replyData->getRE_Load()));
		}
		//        displayNodeLoadTab();

		//update neigh info tab
		if (Neigh_Info_Tab[srcNodeId].IsValid) {
			EV << "[REPLY handler] neigh info update." << endl;
			Neigh_Info_Tab[srcNodeId].nodeLoad = replyData->getRE_Load();
		} else {
			EV << "[REPLY handler] neigh info add." << endl;
			Neigh_Info_Tab[srcNodeId].IsValid = TAB_VALID;
			Neigh_Info_Tab[srcNodeId].nodeLoad = replyData->getRE_Load();
		}

		bool isBreakloop = true;
		bool newlist = true;
		for (int i = 0; i < inbseq && newlist; i++) {
			if (Inb_Tab[i].NB_ID == srcNodeId) {    //邻居列表中已有该节点
				Inb_Tab[i].Local_ID = nodeId;
				newlist = false;
				break;
			} else {
				continue;
			}
		}
		if (newlist) {
			for (int i = 0; i < 8 && isBreakloop; i++) {
				if (Icnb_Tab[i].can_nb_ID == srcNodeId) {    //对方节点为本节点的待确认节点
					for (int j = 0; j < replyData->getCnbCnt(); j++) {
						if (replyData->getCnb(j) == nodeId) {  //本节点也是对方节点的待确认节�?
							Inb_Tab[inbseq].Local_ID = nodeId;
							Inb_Tab[inbseq].NB_ID = srcNodeId;
							Inb_Tab[inbseq].NB_LOAD = Icnb_Tab[i].can_nb_LOAD;
							Inb_Tab[inbseq].SNR = Icnb_Tab[i].can_nb_SNR;
							Inb_Tab[inbseq].createTime = Icnb_Tab[i].createTime;
							Inb_Tab[inbseq].isValid = Icnb_Tab[i].isValid;
							Inb_Tab[inbseq].energy = Icnb_Tab[i].energy;
							inbseq++;
							isBreakloop = false;
							break;
						} else {    // 本节点非对方节点待确认节�?
							continue;
						}
					}
				} else {
					continue;
				}
			}
		}
		EV << "display the inbtab" << endl;
		for (int i = 0; i < inbseq; i++) {
			EV << Inb_Tab[i].NB_ID << endl;
		}
	}
}

void TdmaMac::handleCnFrame(Packet *CnFrame) {
	CnFrame->trimFront();
	CnFrame->trimBack();
	CnFrame->removeAtFront<UnitDiskPhyHeader>();

	auto cnData = CnFrame->peekAtFront<CNFrame>();
	EV << "[pkt infos]: " << CnFrame->str() << endl;
	EV << "receive a CN packet from: nodes[" << getIdByMacAddr(cnData->getSrc()) << "]." << endl;

	bool isBreakloop = true;
	for (int i = 0; i < cnData->getCN_Cnt(); i++) {
		int realId = cnData->getCNB(i).getRealId();
		isBreakloop = true;
		for (int j = 0; j < in_cn_no && isBreakloop; j++) {    //簇内节点表项的遍�?
			if (realId == inClusterNode_Tab[j].I_real_ID) {    //更新簇内节点相应表项
				isBreakloop = false;
				break;
			}
		}
		if (isBreakloop) {    //添加新条�?
			std::cout << "handleCnFrame isBreakloop" << endl;
			inClusterNode_Tab[in_cn_no].C_head_ID = cnData->getCNB(i).getChId();
			inClusterNode_Tab[in_cn_no].I_real_ID = cnData->getCNB(i).getRealId();
			inClusterNode_Tab[in_cn_no].I_virtual_ID = cnData->getCNB(i).getVirtualId();
			inClusterNode_Tab[in_cn_no].I_SEQ = cnData->getCNB(i).getCNB_Seq();
			in_cn_no++;
		} else {
			continue;
		}
	}
	sortInClusterNodeTab();
	//    displayInClusterNodeTab();
}

void TdmaMac::handleIchFrame(Packet *IchFrame) {
	IchFrame->trimFront();
	IchFrame->trimBack();
	IchFrame->removeAtFront<UnitDiskPhyHeader>();

	auto ichData = IchFrame->peekAtFront<ICHFrame>();
	EV << "[pkt infos]: " << IchFrame->str() << endl;
	EV << "receive a ICH packet from: nodes[" << getIdByMacAddr(ichData->getSrc()) << "]." << endl;

	bool find_it = false;
	for (int i = 0; i < 16; i++) {
		find_it = false;
		for (int j = 0; j < etl_no; j++) {
			if (ichData->getICHB(i).getOriginal_ID() == Etl_Tab[j].ETLId) { //拓扑表中存在该选项
				find_it = true;
				if (ichData->getICHB(i).getICHBlock_Seq() > Etl_Tab[j].ETLSeq) { //序列号更大时才进行更�?
					Etl_Tab[j].ETLSeq = ichData->getICHB(i).getICHBlock_Seq();
					Etl_Tab[j].ETLSign = 100;
					Etl_Tab[j].ETLId = ichData->getICHB(i).getOriginal_ID();
					Etl_Tab[j].ETLNbCnt = ichData->getICHB(i).getNb_Cnt();
					for (int k = 0; k < Etl_Tab[j].ETLNbCnt; k++) {
						Etl_Tab[j].ETL_NB[k].ETL_NB_ID = ichData->getICHB(i).getNB_BL(k).getNB_Id();
						Etl_Tab[j].ETL_NB[k].ETL_NB_LOAD = ichData->getICHB(i).getNB_BL(k).getNB_Load();
						Etl_Tab[j].ETL_NB[k].ETL_NB_ENERGY = ichData->getICHB(i).getNB_BL(k).getEnergy();
						Etl_Tab[j].ETL_NB[k].ETL_NB_SNR = ichData->getICHB(i).getNB_BL(k).getSIR();
					}
					break;
				} else {
					continue;
				}
			}
		}
		if (find_it == false) {    //没有找到该表�?
			Etl_Tab[etl_no].ETLSeq = ichData->getICHB(i).getICHBlock_Seq();
			Etl_Tab[etl_no].ETLSign = 100;
			Etl_Tab[etl_no].ETLId = ichData->getICHB(i).getOriginal_ID();
			Etl_Tab[etl_no].ETLNbCnt = ichData->getICHB(i).getNb_Cnt();
			for (int k = 0; k < Etl_Tab[etl_no].ETLNbCnt; k++) {
				Etl_Tab[etl_no].ETL_NB[k].ETL_NB_ID = ichData->getICHB(i).getNB_BL(k).getNB_Id();
				Etl_Tab[etl_no].ETL_NB[k].ETL_NB_LOAD = ichData->getICHB(i).getNB_BL(k).getNB_Load();
				Etl_Tab[etl_no].ETL_NB[k].ETL_NB_ENERGY = ichData->getICHB(i).getNB_BL(k).getEnergy();
				Etl_Tab[etl_no].ETL_NB[k].ETL_NB_SNR = ichData->getICHB(i).getNB_BL(k).getSIR();
			}
			etl_no++;
		}
	}
	printETL();
}

void TdmaMac::handleFreFrame(Packet *FreFrame) {
	FreFrame->trimFront();
	FreFrame->trimBack();
	FreFrame->removeAtFront<UnitDiskPhyHeader>();

	auto freData = FreFrame->peekAtFront<FREFrame>();
	EV << "[pkt infos]: " << FreFrame->str() << endl;
	EV << "receive a FRE packet from: nodes[" << getIdByMacAddr(freData->getSrc()) << "]." << endl;
	if (fre_no == 0) {
		initFRETab();
	}

	bool isBreakloop = true;
	for (int i = 0; i < freData->getFRE_Cnt(); i++) {
		isBreakloop = true;
		for (int k = 0; k < fre_no && isBreakloop; k++) {    //拓扑表条目遍�?
			if (freData->getFREB(i).getNode_Id() == fre_tab[k].F_node_id) { //更新拓扑条目
				isBreakloop = false;
				break;
			}
		}
		if (isBreakloop) {    //添加新条�?
			fre_tab[fre_no].F_node_id = freData->getFREB(i).getNode_Id();
			for (int j = 0; j < 10; j++) {
				fre_tab[fre_no].frequency[j] = freData->getFREB(i).getFrequency(j);
			}
			fre_no++;
		} else {
			continue;
		}
	}
}

void TdmaMac::handleSARFrame(Packet *SarFrame) {
	EV << "[SAR mac frame]:" << SarFrame->info() << endl;
	SarFrame->trimFront();
	SarFrame->trimBack();
	SarFrame->removeAtFront<UnitDiskPhyHeader>();

	auto sarData = SarFrame->peekAtFront<SARFrame>();
	int destNodeId = getIdByMacAddr(sarData->getDest());
	if (destNodeId == nodeId || sarData->getDest().isBroadcast()) {
		int srcNodeId = getIdByMacAddr(sarData->getSrc());
		EV << "[pkt infos]: " << SarFrame->str() << endl;
		EV << "receive a SAR packet from: nodes[" << srcNodeId << "]." << endl;
		//update neigh slt rqt tab
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].IsValid = TAB_VALID;
		for (int islot = 0; islot < SLOTNUM; islot++) {
			Neigh_Slt_Rqt_Info_Tab[srcNodeId].Status.setNsStatus(islot, sarData->getSARNodeStat().getNsStatus(islot));
		}
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].RqtSltNum = sarData->getSARSlotRequestNum();
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].NeighNodeNum = sarData->getSARNeighNum();
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].IsGPSValid = sarData->getSARGPSFlag();
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].AbsLoc = sarData->getSARAbsLocation();
		Neigh_Slt_Rqt_Info_Tab[srcNodeId].RelLoc = sarData->getSARReLocation();

	} else {
		EV << "[pkt infos]: not destined to me,drop." << endl;
	}
}

void TdmaMac::handleSAAFrame(Packet *SaaFrame) {
	EV << "[SAA mac frame]:" << SaaFrame->info() << endl;
	SaaFrame->trimFront();
	SaaFrame->trimBack();
	SaaFrame->removeAtFront<UnitDiskPhyHeader>();

	auto saaData = SaaFrame->peekAtFront<SAAFrame>();
	int srcNodeId = getIdByMacAddr(saaData->getSrc());

	EV << "[pkt infos]: " << SaaFrame->str() << endl;
	EV << "receive a SAA packet from: nodes[" << srcNodeId << "]." << endl;

	//check if still neigh node
	bool isNeigh = false;
	int inode = 0;
	for (inode = 0; inode < NEIGH_NODENUM; inode++) {
		if (saaData->getSAANoStatus().getNoStatus(inode) == nodeId) { //本节点还在应答节点的邻居列表中，并给出了下一次请求下顺序
			isNeigh = true;
			break;
		}
	}

	if (isNeigh) {
		//update slt aloc rslt tab and rqt ord tab
		for (int islot = 0; islot < SLOTNUM; islot++) {
			Slt_Aloc_Rslt_Tab.RsltNodeID[islot] = saaData->getSAANaStatus().getNaStatus(islot);
		}
		Rqt_Ord_Tab[srcNodeId].IsValid = TAB_VALID;
		for (int index = 0; index < NEIGH_NODENUM; index++) {
			Rqt_Ord_Tab[srcNodeId].OrdSeq[index] = saaData->getSAANoStatus().getNoStatus(index);
		}
		Rqt_Ord_Tab[srcNodeId].IsRqtSlt = TAB_VALID;
		Rqt_Ord_Tab[srcNodeId].IsValid = inode;
	}
}

void TdmaMac::handleGAPSARFrame(Packet *GAPSARFrame) {
	//handlePkt(GAPSAR);
	GAPSARFrame->trimFront();
	GAPSARFrame->trimBack();
	GAPSARFrame->removeAtFront<UnitDiskPhyHeader>();

	auto gapSARData = GAPSARFrame->peekAtFront<gapSARFrame>();
	bool fireCtrl = gapSARData->getFireCtrlSignal();
	EV << "[pkt infos]: " << GAPSARFrame->str() << endl;
	EV << "receive a BeaconSAR packet from: nodes[" << getIdByMacAddr(gapSARData->getSrc()) << "]." << endl;
	if (fireCtrl) {
		EV << "Premission accepted, fire now!" << endl;
	} else {
		EV << "Premission denied, hold fire!" << endl;
	}
}

void TdmaMac::handleGAPSAAFrame(Packet *GAPSAAFrame) {

}

void TdmaMac::handleMAdvFrame(Packet *MAdvFrame) {
	MAdvFrame->trimFront();
	MAdvFrame->trimBack();
	MAdvFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mAdvData = MAdvFrame->peekAtFront<mAdvFrame>();
	EV << "[pkt infos]: " << MAdvFrame->str() << endl;
//	std::cout << nodeId << " receive a M_ADV packet from: nodes[" << getIdByMacAddr(mAdvData->getSrc()) << "]." << endl;

	// 增加检查：只有在Round 0或者还没有选择簇头时才接收M_ADV
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
	int currentSuperFrameIndex = (currentFrameIndex / 20);
	int relativeRound = currentSuperFrameIndex % 8;

	if (role == SENSOR && !isClusterHead(nodeId) && CH_id == -1) {
		msgBuf.push_back(MAdvFrame);
	}
}

void TdmaMac::handleMInAdvFrame(Packet *MInAdvFrame) {
	MInAdvFrame->trimFront();
	MInAdvFrame->trimBack();
	MInAdvFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mInAdvData = MInAdvFrame->peekAtFront<mInAdvFrame>();
	EV << "[pkt infos]: " << MInAdvFrame->str() << endl;
	EV << "receive a M_IN_ADV packet from: nodes[" << getIdByMacAddr(mInAdvData->getSrc()) << "]." << endl;

	if (role == SENSOR && !isClusterHead(nodeId)) {
		msgBuf.push_back(MInAdvFrame);
	}
}

void TdmaMac::handleMJoinFrame(Packet *MJoinFrame) {
	MJoinFrame->trimFront();
	MJoinFrame->trimBack();
	MJoinFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mJoinData = MJoinFrame->peekAtFront<mJoinFrame>();
	EV << "[pkt infos]: " << MJoinFrame->str() << endl;
	EV << "receive a M_JOIN packet from: nodes[" << getIdByMacAddr(mJoinData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mJoinData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MJoinFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMForRelayFrame(Packet *MForRelayFrame) {
	MForRelayFrame->trimFront();
	MForRelayFrame->trimBack();
	MForRelayFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mForRelayData = MForRelayFrame->peekAtFront<mForRelayFrame>();
	EV << "[pkt infos]: " << MForRelayFrame->str() << endl;
	EV << "receive a M_FOR_RELAY packet from: nodes[" << getIdByMacAddr(mForRelayData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mForRelayData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MForRelayFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

//CH handle relay from relay nodes
void TdmaMac::handleMRelayFrame(Packet *MRelayFrame) {
	MRelayFrame->trimFront();
	MRelayFrame->trimBack();
	MRelayFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRelayData = MRelayFrame->peekAtFront<mRelayFrame>();
	EV << "[pkt infos]: " << MRelayFrame->str() << endl;
	EV << "receive a M_RELAY packet from: nodes[" << getIdByMacAddr(mRelayData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mRelayData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MRelayFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMRReplyFrame(Packet *MRReplyFrame) {
	MRReplyFrame->trimFront();
	MRReplyFrame->trimBack();
	MRReplyFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRReplyData = MRReplyFrame->peekAtFront<mRReplyFrame>();
	EV << "[pkt infos]:" << MRReplyFrame->str() << endl;

	//relay nodes check whether themselves have been scheduled
	for (int ipair = 0; ipair < mRReplyData->getReplyContentArraySize(); ipair++) {
		if (nodeId == mRReplyData->getReplyContent(ipair).getRid()) {
			EV << "receive a M_RREPLY packet from: nodes[" << mRReplyData->getClusterId() << "]." << endl;
			msgBuf.push_back(MRReplyFrame);
			break;
		}
	}
}

//handle mSchedule pkt from CH (i.e. in cluster ack)
void TdmaMac::handleMScheduleFrame(Packet *MScheduleFrame) {
	MScheduleFrame->trimFront();
	MScheduleFrame->trimBack();
	MScheduleFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mScheduleData = MScheduleFrame->peekAtFront<mScheduleFrame>();
	EV << "[pkt infos]:" << MScheduleFrame->str() << endl;

	//check whether i'm scheduled in current mSchedule frame
	bool isScheduled = false;
	for (int inode = 0; inode < mScheduleData->getDestIdsArraySize(); inode++) {
		if (nodeId == mScheduleData->getDestIds(inode)) {
			isScheduled = true;
			break;
		}
	}
	if (isScheduled) {
//		std::cout << nodeId << " receive a M_SCHDULE packet from: nodes[" << (int) mScheduleData->getCH_ID() << "]." << endl;

		CH_id = mScheduleData->getCH_ID();
		space = mScheduleData->getInspace();
		int RC_id = mScheduleData->getRC_ID();
		CH_dist = distance(CH_id);

		cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
		if (CH_id == 0 || RC_id == 0) {
			dispStr.updateWith("i=misc/j20s1_s,red");
		} else if (CH_id == 1 || RC_id == 1) {
			dispStr.updateWith("i=misc/j20s1_s,green");
		} else if (CH_id == 2 || RC_id == 2) {
			dispStr.updateWith("i=misc/j20s1_s,yellow");
		} else if (CH_id == 3 || RC_id == 3) {
			dispStr.updateWith("i=misc/j20s1_s,blue");
		} else if (CH_id == 4 || RC_id == 4) {
			dispStr.updateWith("i=misc/j20s1_s,magenta");
		} else if (CH_id == 5 || RC_id == 5) {
			dispStr.updateWith("i=misc/j20s1_s,orange");
		} else if (CH_id == 6 || RC_id == 6) {
			dispStr.updateWith("i=misc/j20s1_s,cyan");
		} else if (CH_id == 7 || RC_id == 7) {
			dispStr.updateWith("i=misc/j20s1_s,gold");
		} else if (CH_id == 8 || RC_id == 8) {
			dispStr.updateWith("i=misc/j20s1_s,maroon");
		} else if (CH_id == 9 || RC_id == 9) {
			dispStr.updateWith("i=misc/j20s1_s,navy");
		} else if (CH_id == 10 || RC_id == 10) {
			dispStr.updateWith("i=misc/j20s1_s,brown");
		} else if (CH_id == 11 || RC_id == 11) {
			dispStr.updateWith("i=misc/j20s1_s,pink");
		} else if (CH_id == 12 || RC_id == 12) {
			dispStr.updateWith("i=misc/j20s1_s,black");
		} else if (CH_id == 13 || RC_id == 13) {
			dispStr.updateWith("i=misc/j20s1_s,cerise");
		}

		role = IN_CLUSTER;
		cModule *currNodeModule = retrieveNode(nodeId);

		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
		int currentSuperFrameIndex = (currentFrameIndex / 20);
		int roundTimes = currentSuperFrameIndex / 8;

		char buf[1];
		simtime_t t = simTime();
		double time = t.dbl();
		double relativeTime = time - 0.05;
		//5-12 by xjtutzh
		relativeTime = setAccessTime(relativeTime);
		//5-12 done
		assignedFrequency = mScheduleData->getFrequency();
		sprintf(buf, "%.2f,[%d]", relativeTime, assignedFrequency);
		currNodeModule->getDisplayString().setTagArg("t", 0, buf);
		if (CH_id >= 0 && CH_id <= 5) {
			currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_check");
		} else {
			currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_excl");
		}
	} else { //update inner 'space' param according to CH_id though not scheduled
		if (CH_id == mScheduleData->getCH_ID()) { //indicating mSchedule source CH
			EV << nodeId << "[pkt infos]: current mSchedule pkt not destined to me, only updating." << endl;
			if (space < mScheduleData->getInspace()) {
				space = mScheduleData->getInspace();
			}
		}
	}
}

//handle M_ADV_D pkts
void TdmaMac::handleMAdvDirectedFrame(Packet *MAdvDirectedFrame) {
	MAdvDirectedFrame->trimFront();
	MAdvDirectedFrame->trimBack();
	MAdvDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mAdvDirectedData = MAdvDirectedFrame->peekAtFront<mAdvertisementDirected>();
	EV << "[pkt infos]:" << MAdvDirectedFrame->str() << endl;
	EV << nodeId << " receive a M_ADV_D packet from: nodes[" << getIdByMacAddr(mAdvDirectedData->getSrc()) << "]." << endl;

	if (role == SENSOR && !isClusterHead(nodeId)) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MAdvDirectedFrame);
	}

}

void TdmaMac::handleMJoinDirectedFrame(Packet *MJoinDirectedFrame) {
	MJoinDirectedFrame->trimFront();
	MJoinDirectedFrame->trimBack();
	MJoinDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mJoinDirectedData = MJoinDirectedFrame->peekAtFront<mJoinDirected>();
	EV << "[pkt infos]: " << MJoinDirectedFrame->str() << endl;
	EV << "receive a M_JOIN_D packet from: nodes[" << getIdByMacAddr(mJoinDirectedData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mJoinDirectedData->getDest());
	if (destNodeId == nodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MJoinDirectedFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMScheduleDirectedFrame(Packet *MScheduleDirectedFrame) {
	MScheduleDirectedFrame->trimFront();
	MScheduleDirectedFrame->trimBack();
	MScheduleDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mScheduleDirectedData = MScheduleDirectedFrame->peekAtFront<mScheduleDirected>();
	EV << "[pkt infos]:" << MScheduleDirectedFrame->str() << endl;
	int destNodeId = getIdByMacAddr(mScheduleDirectedData->getDest());
	if (nodeId == destNodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		role = IN_CLUSTER;
		//        3.29 接受完毕 改为全旁�?以便下一次接�?
		//        basegainMode -> gotBaseGainMode(1);

		CH_id = mScheduleDirectedData->getCHId();
		space = mScheduleDirectedData->getInspace();
        cModule* currNodeModule = retrieveNode(nodeId);
        cDisplayString& dispStr = currNodeModule->getDisplayString();
		if (CH_id == 0) {
			dispStr.updateWith("i=misc/j20s1_s,red");
		} else if (CH_id == 1) {
			dispStr.updateWith("i=misc/j20s1_s,green");
		} else if (CH_id == 2) {
			dispStr.updateWith("i=misc/j20s1_s,yellow");
		} else if (CH_id == 3) {
			dispStr.updateWith("i=misc/j20s1_s,blue");
		} else if (CH_id == 4) {
			dispStr.updateWith("i=misc/j20s1_s,magenta");
		} else if (CH_id == 5) {
			dispStr.updateWith("i=misc/j20s1_s,orange");
		} else if (CH_id == 6) {
			dispStr.updateWith("i=misc/j20s1_s,cyan");
		} else if (CH_id == 7) {
			dispStr.updateWith("i=misc/j20s1_s,gold");
		} else if (CH_id == 8) {
			dispStr.updateWith("i=misc/j20s1_s,maroon");
		} else if (CH_id == 9) {
			dispStr.updateWith("i=misc/j20s1_s,navy");
		} else if (CH_id == 10) {
			dispStr.updateWith("i=misc/j20s1_s,brown");
		} else if (CH_id == 11) {
			dispStr.updateWith("i=misc/j20s1_s,pink");
		} else if (CH_id == 12) {
			dispStr.updateWith("i=misc/j20s1_s,black");
		} else if (CH_id == 13) {
			dispStr.updateWith("i=misc/j20s1_s,cerise");
		}
		char buf[1];
		simtime_t t = simTime();
		double time = t.dbl();
		double relativeTime = time - 0.05;
		//5-12 by xjtutzh
		relativeTime = setAccessTime(relativeTime);
		//5-12 done
		sprintf(buf, "%.2f,[%d]", relativeTime, assignedFrequency);
		currNodeModule->getDisplayString().setTagArg("t", 0, buf);
		currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_check");
		cancelAndDelete(MScheduleDirectedFrame);

		//设置节点频段
		assignedFrequency = mScheduleDirectedData->getFrequency();
	} else {
		//        EV<<"[pkt infos]: not destined to me, drop."<<endl;
		if (CH_id == mScheduleDirectedData->getCHId()) { //indicating mSchedule source CH
			EV << nodeId << "[pkt infos]: current mSchedule pkt not destined to me, only updating." << endl;
			if (space < mScheduleDirectedData->getInspace()) {
				space = mScheduleDirectedData->getInspace();
			}
		}
	}
}

void TdmaMac::handleMInAdvDirectedFrame(Packet *MInAdvDirectedFrame) {
	MInAdvDirectedFrame->trimFront();
	MInAdvDirectedFrame->trimBack();
	MInAdvDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mInAdvDirectedData = MInAdvDirectedFrame->peekAtFront<mInAdvDirected>();
	EV << "[pkt infos]:" << MInAdvDirectedFrame->str() << endl;
	EV << nodeId << " receive a M_IN_ADV_D packet from: nodes[" << getIdByMacAddr(mInAdvDirectedData->getSrc()) << "]." << endl;

	if (role == SENSOR && !isClusterHead(nodeId)) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MInAdvDirectedFrame);
	}
}

void TdmaMac::handleMForRelayDirectedFrame(Packet *MForRelayDirectedFrame) {
	MForRelayDirectedFrame->trimFront();
	MForRelayDirectedFrame->trimBack();
	MForRelayDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mForRelayDirectedData = MForRelayDirectedFrame->peekAtFront<mForRelayDirected>();
	EV << "[pkt infos]: " << MForRelayDirectedFrame->str() << endl;
	EV << "receive a M_FOR_RELAY_D packet from: nodes[" << getIdByMacAddr(mForRelayDirectedData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mForRelayDirectedData->getDest());

	if (destNodeId == nodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MForRelayDirectedFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMRelayDirectedFrame(Packet *MRelayDirectedFrame) {
	MRelayDirectedFrame->trimFront();
	MRelayDirectedFrame->trimBack();
	MRelayDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRelayDirectedData = MRelayDirectedFrame->peekAtFront<mRelayDirected>();
	EV << "[pkt infos]: " << MRelayDirectedFrame->str() << endl;
	EV << "receive a M_RELAY_D packet from: nodes[" << getIdByMacAddr(mRelayDirectedData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mRelayDirectedData->getDest());
	if (destNodeId == nodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MRelayDirectedFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMRReplyDirectedFrame(Packet *MRReplyDirectedFrame) {
	MRReplyDirectedFrame->trimFront();
	MRReplyDirectedFrame->trimBack();
	MRReplyDirectedFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRReplyDirectedData = MRReplyDirectedFrame->peekAtFront<mRReplyDirected>();
	EV << "[pkt infos]: " << MRReplyDirectedFrame->str() << endl;
	EV << "receive a M_RREPLY_D packet from: nodes[" << getIdByMacAddr(mRReplyDirectedData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mRReplyDirectedData->getDest());

	if (destNodeId == nodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MRReplyDirectedFrame);

	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMAdvSidelobeFrame(Packet *MAdvSidelobeFrame) {
	MAdvSidelobeFrame->trimFront();
	MAdvSidelobeFrame->trimBack();
	MAdvSidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mAdvSidelobeData = MAdvSidelobeFrame->peekAtFront<mAdvertisementSidelobe>();
	EV << "[pkt infos]: " << MAdvSidelobeFrame->str() << endl;
	EV << nodeId << " receive a M_ADV_Sidelobe packet from: nodes[" << getIdByMacAddr(mAdvSidelobeData->getSrc()) << "]." << endl;

	if (role == SENSOR && !isClusterHead(nodeId)) {
		msgBuf.push_back(MAdvSidelobeFrame);
	}
}

void TdmaMac::handleMJoinSidelobeFrame(Packet *MJoinSFrame) {
	MJoinSFrame->trimFront();
	MJoinSFrame->trimBack();
	MJoinSFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mJoinSData = MJoinSFrame->peekAtFront<mJoinSidelobe>();
	EV << "[pkt infos]: " << MJoinSFrame->str() << endl;
	EV << "receive a M_JOIN_S packet from: nodes[" << getIdByMacAddr(mJoinSData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mJoinSData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MJoinSFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMScheduleSidelobeFrame(Packet *MScheduleSidelobeFrame) {

	MScheduleSidelobeFrame->trimFront();
	MScheduleSidelobeFrame->trimBack();
	MScheduleSidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mScheduleSidelobeData = MScheduleSidelobeFrame->peekAtFront<mScheduleSidelobe>();
	EV << "[pkt infos]:" << MScheduleSidelobeFrame->str() << endl;
	int destNodeId = getIdByMacAddr(mScheduleSidelobeData->getDest());
	if (nodeId == destNodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		role = IN_CLUSTER;
		CH_id = mScheduleSidelobeData->getCHId();
		space = mScheduleSidelobeData->getInspace();
        cModule* currNodeModule = retrieveNode(nodeId);
        cDisplayString& dispStr = currNodeModule->getDisplayString();
		if (CH_id == 0) {
			dispStr.updateWith("i=misc/j20s1_s,red");
		} else if (CH_id == 1) {
			dispStr.updateWith("i=misc/j20s1_s,green");
		} else if (CH_id == 2) {
			dispStr.updateWith("i=misc/j20s1_s,yellow");
		} else if (CH_id == 3) {
			dispStr.updateWith("i=misc/j20s1_s,blue");
		} else if (CH_id == 4) {
			dispStr.updateWith("i=misc/j20s1_s,magenta");
		} else if (CH_id == 5) {
			dispStr.updateWith("i=misc/j20s1_s,orange");
		} else if (CH_id == 6) {
			dispStr.updateWith("i=misc/j20s1_s,cyan");
		} else if (CH_id == 7) {
			dispStr.updateWith("i=misc/j20s1_s,gold");
		} else if (CH_id == 8) {
			dispStr.updateWith("i=misc/j20s1_s,maroon");
		} else if (CH_id == 9) {
			dispStr.updateWith("i=misc/j20s1_s,navy");
		} else if (CH_id == 10) {
			dispStr.updateWith("i=misc/j20s1_s,brown");
		} else if (CH_id == 11) {
			dispStr.updateWith("i=misc/j20s1_s,pink");
		} else if (CH_id == 12) {
			dispStr.updateWith("i=misc/j20s1_s,black");
		} else if (CH_id == 13) {
			dispStr.updateWith("i=misc/j20s1_s,cerise");
		}
		char buf[1];
		simtime_t t = simTime();
		double time = t.dbl();
		double relativeTime = time - 0.05;
		//5-12 by xjtutzh
		relativeTime = setAccessTime(relativeTime);
		//5-12 done
		//set frequency
		assignedFrequency = mScheduleSidelobeData->getFrequency();

		sprintf(buf, "%.2f,[%d]", relativeTime, assignedFrequency);
		currNodeModule->getDisplayString().setTagArg("t", 0, buf);
		currNodeModule->getDisplayString().setTagArg("i2", 0, "old/x_check");
	} else {
		//        EV<<"[pkt infos]: not destined to me, drop."<<endl;
		if (CH_id == mScheduleSidelobeData->getCHId()) { //indicating mSchedule source CH
			EV << nodeId << "[pkt infos]: current mSchedule pkt not destined to me, only updating." << endl;
			if (space < mScheduleSidelobeData->getInspace()) {
				space = mScheduleSidelobeData->getInspace();
			}
		}
	}
}

void TdmaMac::handleMInAdvSidelobeFrame(Packet *MInAdvSidelobeFrame) {
	MInAdvSidelobeFrame->trimFront();
	MInAdvSidelobeFrame->trimBack();
	MInAdvSidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mInAdvSidelobeData = MInAdvSidelobeFrame->peekAtFront<mInAdvSidelobe>();
	EV << "[pkt infos]: " << MInAdvSidelobeFrame->str() << endl;
	EV << "receive a M_IN_ADV_Sidelobe packet from: nodes[" << getIdByMacAddr(mInAdvSidelobeData->getSrc()) << "]." << endl;

	if (role == SENSOR && !isClusterHead(nodeId)) {
		msgBuf.push_back(MInAdvSidelobeFrame);
	}
}

void TdmaMac::handleMForRelaySidelobeFrame(Packet *MForRelaySidelobeFrame) {
	MForRelaySidelobeFrame->trimFront();
	MForRelaySidelobeFrame->trimBack();
	MForRelaySidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mForRelaySidelobeData = MForRelaySidelobeFrame->peekAtFront<mForRelaySidelobe>();
	EV << "[pkt infos]: " << MForRelaySidelobeFrame->str() << endl;
	EV << "receive a M_FOR_RELAY_Sidelobe packet from: nodes[" << getIdByMacAddr(mForRelaySidelobeData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mForRelaySidelobeData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MForRelaySidelobeFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMRelaySidelobeFrame(Packet *MRelaySidelobeFrame) {
	MRelaySidelobeFrame->trimFront();
	MRelaySidelobeFrame->trimBack();
	MRelaySidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRelaySidelobeData = MRelaySidelobeFrame->peekAtFront<mRelaySidelobe>();
	EV << "[pkt infos]: " << MRelaySidelobeFrame->str() << endl;
	EV << "receive a M_RELAY_Sidelobe packet from: nodes[" << getIdByMacAddr(mRelaySidelobeData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mRelaySidelobeData->getDest());
	if (destNodeId == nodeId) {
		msgBuf.push_back(MRelaySidelobeFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

void TdmaMac::handleMRReplySidelobeFrame(Packet *MRReplySidelobeFrame) {
	MRReplySidelobeFrame->trimFront();
	MRReplySidelobeFrame->trimBack();
	MRReplySidelobeFrame->removeAtFront<UnitDiskPhyHeader>();
	auto mRReplySidelobeData = MRReplySidelobeFrame->peekAtFront<mRReplySidelobe>();
	EV << "[pkt infos]: " << MRReplySidelobeFrame->str() << endl;
	EV << "receive a M_RREPLY_D packet from: nodes[" << getIdByMacAddr(mRReplySidelobeData->getSrc()) << "]." << endl;
	int destNodeId = getIdByMacAddr(mRReplySidelobeData->getDest());

	if (destNodeId == nodeId) {
		EV << "---------------------" << nodeId << "---------------------" << endl;
		msgBuf.push_back(MRReplySidelobeFrame);
	} else {
		EV << "[pkt infos]: not destined to me, drop." << endl;
	}
}

bool TdmaMac::dropFrameNotForUs(Packet *packet) {
	packet->trim();
	packet->removeAtFront<UnitDiskPhyHeader>();
	auto macHeader = packet->peekAtFront<AckingMacHeader>();
	// Current implementation does not support the configuration of multicast
	// MAC address groups. We rather accept all multicast frames (just like they were
	// broadcasts) and pass it up to the higher layer where they will be dropped
	// if not needed.
	// All frames must be passed to the upper layer if the interface is
	// in promiscuous mode.
//	std::cout << "dropFrameNotForUs macHeader->getDest(): " << macHeader->getDest();
//	std::cout << " interfaceEntry->getMacAddress() " << interfaceEntry->getMacAddress() << endl;
	if (macHeader->getDest().equals(interfaceEntry->getMacAddress()))
		return false;

	if (macHeader->getDest().isBroadcast())
		return false;

	if (promiscuous || macHeader->getDest().isMulticast())
		return false;

//	std::cout << "nodeId: " << nodeId << " Frame '" << packet->getName() << "' not destined to us, discarding" << endl;
	PacketDropDetails details;
	details.setReason(NOT_ADDRESSED_TO_US);
	emit(packetDroppedSignal, packet, &details);
	delete packet;
	return true;

}

/**
 * 各种包的创建函数
 */

//ATTENTION: invoke with default param
Packet* TdmaMac::createPkt(MacFrameType frameType, int destNodeId, int forRelayId) {
	switch (frameType) {
	case SAR:
		EV << "create a SAR pkt and send." << endl;
		return createSAR(destNodeId);
		break;
	case SAA:
		EV << "create a SAA pkt and send." << endl;
		return createSAA();
	case HELLO:
		EV << "create a HELLO pkt and send." << endl;
		return createHELLO();
	case REPLY:
		EV << "create a REPLY pkt and send." << endl;
		return createREPLY();
	case GAPSAR:
		EV << "create a BeaconSAR pkt and send." << endl;
		return createGAPSAR();
	case GAPSAA:
		EV << "create a BeaconSAA pkt and send." << endl;
		return createGAPSAA();
	case TC:
		EV << "create a TC pkt and send." << endl;
		return createTC();
	case M_ADV:
		EV << "create a M_ADV pkt and send." << endl;
		return createMAdvFrame();
	case M_IN_ADV:
		EV << "create a M_IN_ADV pkt and send." << endl;
		return createMInAdvFrame();
	case M_JOIN:
		EV << "create a M_JOIN pkt and send." << endl;
		return createMJoinFrame(destNodeId);
	case M_FOR_RELAY:
		EV << "create a M_FOR_RELAY pkt and send." << endl;
		return createMForRelayFrame(destNodeId);
		//Directed clustering
	case M_ADV_D:
		EV << "create a M_ADV_D pkt and send." << endl;
		return createMAdvDirectedFrame();
	case M_JOIN_D:
		EV << "create a M_JOIN_D pkt and send." << endl;
		return createMJoinDirectedFrame(destNodeId);
	case M_SCHEDULE_D:
		EV << "create a M_SCHEDULE_D pkt and send." << endl;
		return createMScheduleDirectedFrame(destNodeId);
	case M_IN_ADV_D:
		EV << "create a M_IN_ADV_D pkt and send." << endl;
		return createMInAdvDirectedFrame();
	case M_FOR_RELAY_D:
		EV << "create a M_FOR_RELAY_D pkt and send." << endl;
		return createMForRelayDirectedFrame(destNodeId);
	case M_RELAY_D:
		EV << "create a M_RELAY_D pkt and send." << endl;
		return createMRelayDirectedFrame(destNodeId, forRelayId);
	case M_RREPLY_D:
		EV << "create a M_RREPLY_D pkt and send." << endl;
		return createMRReplyDirectedFrame(destNodeId, forRelayId);

		//Sidelobe clustring
	case M_ADV_S:
		EV << "create a M_ADV_S pkt and send." << endl;
		return createMAdvSidelobeFrame();
	case M_JOIN_S:
		EV << "create a M_JOIN_S pkt and send." << endl;
		return createMJoinSidelobeFrame(destNodeId);
	case M_SCHEDULE_S:
		EV << "create a M_SCHEDULE_S pkt and send." << endl;
		return createMScheduleSidelobeFrame(destNodeId);
	case M_IN_ADV_S:
		EV << "create a M_IN_ADV_S pkt and send." << endl;
		return createMInAdvSidelobeFrame();
	case M_FOR_RELAY_S:
		EV << "create a M_FOR_RELAY_S pkt and send." << endl;
		return createMForRelaySidelobeFrame(destNodeId);
	case M_RELAY_S:
		EV << "create a M_RELAY_S pkt and send." << endl;
		return createMRelaySidelobeFrame(destNodeId, forRelayId);
	case M_RREPLY_S:
		EV << "create a M_RREPLY_S pkt and send." << endl;
		return createMRReplySidelobeFrame(destNodeId, forRelayId);
	case CN:
		EV << "create a CN pkt and send." << endl;
		return createCNFrame();
	case ICH:
		EV << "create a ICH pkt and send." << endl;
		return createICHFrame();
	case FRE:
		EV << "create a FRE pkt and send." << endl;
		return createFREFrame();
	case INTERFERE:
		EV << "create a INTERFERE pkt and send." << endl;
		return createInterfereFrame();
	default:
		Packet *tempPacket = new Packet("ERROR");
		return tempPacket;
		break;
	}
	Packet *tempPacket = new Packet("ERROR");
	return tempPacket;
}

//create a SAR pkt with default setting
Packet* TdmaMac::createSAR(int rspNodeId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = nullptr;
	MacAddress destMacAddress;
	if (rspNodeId == nodeId) {
		destMacAddress = MacAddress::BROADCAST_ADDRESS;
	} else {
		destNodeMacStr = ("nodes" + std::to_string(rspNodeId)).c_str();
		destMacAddress = resolveMacAddress(destNodeMacStr);
	}

	auto sarPkt = makeShared<SARFrame>();
	sarPkt->setFcLength(42);
	sarPkt->setFc_type(SAR);
	sarPkt->setSrc(srcAddress);
	sarPkt->setDest(destMacAddress);

	nodeStat SARNodeStat = nodeStat();
	for (int islot = 0; islot < SLOTNUM; islot++) {
		SARNodeStat.setNsStatus(islot, Loc_Node_Sta_Tab[rspNodeId].Status[islot]);
	}
	sarPkt->setSARNodeStat(SARNodeStat);
	//    sarPkt->setSARSlotRequestNum(5);//采用此固定�?
	int slotNums = getLoadNums(0);
	if (slotNums <= 5) {
		slotNums += 3;
	}
	if (slotNums >= 30) {
		slotNums = slotNums - 5;
	}
	sarPkt->setSARSlotRequestNum(slotNums);    //根据自身的负载进行请求，由收端决定分配方�?

	sarPkt->setSARNeighNum(CalNeighNodeNum());
	sarPkt->setSARGPSFlag(0);

	absLocinfo absLocationInfo = absLocinfo();
	sarPkt->setSARAbsLocation(absLocationInfo);
	reLocinfo reLocationInfo = reLocinfo();
	sarPkt->setSARReLocation(reLocationInfo);

	sarPkt->setChunkLength(B(42));

	Packet *sarPacket = new Packet("SAR", sarPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	sarPacket->insertAtFront(phyHeader);
	sarPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	sarPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	sarPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	InitRqtOrdTab(rspNodeId);
	InitSltAlocRsltTab();

	return sarPacket;
}

//create a SAA pkt with default setting
Packet* TdmaMac::createSAA() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto saaPkt = makeShared<SAAFrame>();
	saaPkt->setFcLength(105);
	saaPkt->setFc_type(SAA);
	saaPkt->setSrc(srcAddress);
	saaPkt->setDest(destBroadcast);

	int islot = 0;
	int inode, jnode = 0;
	int flag = 0;
	int i, j, t;    //冒泡排序�?
	int num_rqtnode = 0;    //本次时隙分配向本节点发送SAR的节点数
	int num_remnode = 0; //本次时隙分配本节点广播SAA前，最初发送了SAR的节点还在本节点本地邻居信息表中的个数（应答节点从接收到SAR到广播SAA期间，其本地邻居信息表可能发生改变）
	int num_newnode = 0;    //在时隙分配期间替换的或新增加的邻居节点数
	uint8_t aray_rqtnode[NEIGH_NODENUM] = { 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe };
	uint8_t aray_remnode[NEIGH_NODENUM] = { 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe, 0xfe };
//	std::cout << "createSAA: displaySltAlocRsltTab " << endl;
//	displaySltAlocRsltTab();
	nodeAssignedStat SAANaStatus = nodeAssignedStat();
	for (int index = 0; index < SLOTNUM; index++) {
		SAANaStatus.setNaStatus(index, Slt_Aloc_Rslt_Tab.RsltNodeID[index]);
	}
	saaPkt->setSAANaStatus(SAANaStatus);

	nodeOrderStat SAANoStatus = nodeOrderStat();
	for (int index = 0; index < NEIGH_NODENUM; index++) {
		SAANoStatus.setNoStatus(index, 0xfe);
	}
	for (inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Slt_Rqt_Info_Tab[inode].IsValid) {
			aray_rqtnode[num_rqtnode] = inode;
			num_rqtnode++;
		}
	}
	if (num_rqtnode != 0) {
		for (inode = 0; inode < num_rqtnode; inode++) {
			if (Neigh_Info_Tab[aray_rqtnode[inode]].IsValid) {
				aray_remnode[num_remnode] = aray_rqtnode[inode];
				num_remnode++;
			}
		}
		for (j = 0; j < num_remnode - 1; j++) {    //按请求节点邻居节点个数由大到小排�?
			for (i = 0; i < num_remnode - 1 - j; i++) {
				if (Neigh_Slt_Rqt_Info_Tab[aray_remnode[i]].NeighNodeNum < Neigh_Slt_Rqt_Info_Tab[aray_remnode[i + 1]].NeighNodeNum) {
					t = aray_remnode[i];
					aray_remnode[i] = aray_remnode[i + 1];
					aray_remnode[i + 1] = t;
				}
			}
		}
		for (int index = 0; index < NEIGH_NODENUM; index++) {
			SAANoStatus.setNoStatus(index, aray_remnode[index]);
		}
	}
	for (inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Info_Tab[inode].IsValid) {
			if (num_rqtnode != 0) {
				for (jnode = 0; jnode < num_remnode; jnode++) {
					if (aray_remnode[jnode] == inode) {
						flag = 1;
						break;
					}
				}
			}
			if (flag) {
				flag = 0;
				continue;
			} else {
				num_newnode++;
				SAANoStatus.setNoStatus(num_remnode - 1 + num_newnode, inode);
			}
		}
	}
	for (int index = 0; index < NEIGH_NODENUM; index++) {
		Rqt_Ord_Aloc_Rslt_Tab.OrdSeq[index] = SAANoStatus.getNoStatus(index);
	}
	saaPkt->setSAANoStatus(SAANoStatus);
	saaPkt->setSAAValidFlag(0);
	saaPkt->setSAAHopCount(0);
	saaPkt->setSAACurrentSource(srcAddress);
	saaPkt->setSAANextAddress(destBroadcast);
	saaPkt->setChunkLength(B(105));

	Packet *saaPacket = new Packet("SAA", saaPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	saaPacket->insertAtFront(phyHeader);
	saaPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	//saaPacket->addTagIfAbsent<DispatchProtocolReq>()->setProtocol(&Protocol::ipv4);
	saaPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	saaPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	InitNeighSltRqtInfoTab();

	return saaPacket;
}

//create a HELLO pkt with default setting
Packet* TdmaMac::createHELLO() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto helloPkt = makeShared<HELLOFrame>();
	helloPkt->setFcLength(60);
	helloPkt->setFc_type(HELLO);
	helloPkt->setSrc(srcAddress);
	helloPkt->setDest(destBroadcast);
	helloPkt->setHELLOSrc(srcAddress);
	helloPkt->setHELLOId(0);
	helloPkt->setHELLOTTL(1);
	helloPkt->setLoad(getLoad());
	helloPkt->setEnergy(computeNodeRemainingEnergy(nodeId) * 1000);
	helloPkt->setChunkLength(B(24));
	helloPkt->enableImplicitChunkSerialization = true;
	Packet *helloPacket = new Packet("HELLO", helloPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	helloPacket->insertAtFront(phyHeader);
	helloPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	helloPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	helloPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	helloPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return helloPacket;
}
//create a REPLY pkt with default setting
Packet* TdmaMac::createREPLY() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int superFrameIndex = currentFrameIndex / superFrameNum;
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto replyPkt = makeShared<REPLYFrame>();
	replyPkt->setFcLength(34);
	replyPkt->setFc_type(REPLY);
	replyPkt->setSrc(srcAddress);
	replyPkt->setDest(destBroadcast);
	if (currentSlotIndex == 33) {
		replyPkt->setRE_ID(nodeId);
		replyPkt->setRE_Load(getLoad());
		replyPkt->setRE_CanNbCnt(nodeLoadTab.size());
		//        cout<<nodeId<<"||"<<ecnbseq<<endl;
		replyPkt->setCnbCnt(ecnbseq);
		int nodeNum = 0;
		//foreach items in nodeLoadTab and add to reply pkt
		for (auto nodeLoadIt = nodeLoadTab.begin(); nodeLoadIt != nodeLoadTab.end(); ++nodeLoadIt) {
			NodeBlock replyNB = NodeBlock();
			int nodeIndex = getIdByMacAddr(nodeLoadIt->first);
			replyNB.setRE_CanNbID(nodeIndex);
			replyNB.setRE_CanNbSNR(0);
			replyPkt->setRE_NB(nodeNum, replyNB);
			nodeNum++;
		}
		for (int j = 0; j < ecnbseq; j++) {
			replyPkt->setCnb(j, Ecnb_Tab[j].can_nb_ID);
		}

		replyPkt->setChunkLength(B(34));

	} else {
		replyPkt->setRE_ID(nodeId);
		replyPkt->setRE_Load(getLoad());
		replyPkt->setRE_CanNbCnt(nodeLoadTab.size());
		replyPkt->setCnbCnt(icnbseq);
		int nodeNum = 0;
		//foreach items in nodeLoadTab and add to reply pkt
		for (auto nodeLoadIt = nodeLoadTab.begin(); nodeLoadIt != nodeLoadTab.end(); ++nodeLoadIt) {
			NodeBlock replyNB = NodeBlock();
			int nodeIndex = getIdByMacAddr(nodeLoadIt->first);
			replyNB.setRE_CanNbID(nodeIndex);
			replyNB.setRE_CanNbSNR(0);
			replyPkt->setRE_NB(nodeNum, replyNB);
			nodeNum++;
		}
//		cout << nodeId << "||" << icnbseq << endl;
		for (int j = 0; j < icnbseq; j++) {
			replyPkt->setCnb(j, Icnb_Tab[j].can_nb_ID);
		}

		replyPkt->setChunkLength(B(34));
	}

	Packet *replyPacket = new Packet("REPLY", replyPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	replyPacket->insertAtFront(phyHeader);
	replyPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	replyPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	replyPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	replyPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return replyPacket;
}
//create a GAPSAR pkt with default setting
Packet* TdmaMac::createGAPSAR() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto gapSARPkt = makeShared<gapSARFrame>();
	gapSARPkt->setFcLength(82);
	gapSARPkt->setFc_type(GAPSAR);
	gapSARPkt->setSrc(srcAddress);
	gapSARPkt->setDest(destBroadcast);
	nodeStat SARNodeStat = nodeStat();
	gapSARPkt->setSARNodeStat(SARNodeStat);
	gapSARPkt->setSARSlotRequestNum(2);
	gapSARPkt->setSARNeighNum(8);
	gapSARPkt->setSARGPSFlag(0);

	absLocinfo absLocationInfo = absLocinfo();
	gapSARPkt->setSARAbsLocation(absLocationInfo);
	reLocinfo reLocationInfo = reLocinfo();
	gapSARPkt->setSARReLocation(reLocationInfo);
	gapSARPkt->setFireCtrlSignal(0);
	gapSARPkt->setChunkLength(B(43));
	Packet *gapSARPacket = new Packet("BeaconSAR", gapSARPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	gapSARPacket->insertAtFront(phyHeader);
	gapSARPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	gapSARPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	gapSARPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	gapSARPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return gapSARPacket;
}

//create a GAPSAA pkt with default setting
Packet* TdmaMac::createGAPSAA() {

	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto gapSAAPkt = makeShared<gapSAAFrame>();
	gapSAAPkt->setFcLength(130);
	gapSAAPkt->setFc_type(GAPSAA);
	gapSAAPkt->setSrc(srcAddress);
	gapSAAPkt->setDest(destBroadcast);
	nodeAssignedStat SAANaStatus = nodeAssignedStat();
	gapSAAPkt->setSAANaStatus(SAANaStatus);
	nodeOrderStat SAANoStatus = nodeOrderStat();
	gapSAAPkt->setSAANoStatus(SAANoStatus);
	angleIndic SAAAngleIndic = angleIndic();
	gapSAAPkt->setSAAAngleIndic(SAAAngleIndic);
	gapSAAPkt->setSAAValidFlag(0);
	gapSAAPkt->setSAAHopCount(0);
	gapSAAPkt->setSAACurrentSource(srcAddress);
	gapSAAPkt->setSAANextAddress(destBroadcast);
	gapSAAPkt->setFireCtrlSignal(true);
	gapSAAPkt->setChunkLength(B(16));

	Packet *gapSAAPacket = new Packet("BeaconSAA", gapSAAPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	gapSAAPacket->insertAtFront(phyHeader);
	gapSAAPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	gapSAAPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	gapSAAPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	gapSAAPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return gapSAAPacket;
}

//create a TC pkt with default setting
Packet* TdmaMac::createTC() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto tcPkt = makeShared<TCFrame>();
	tcPkt->setFcLength(107);
	tcPkt->setFc_type(TC);
	tcPkt->setSrc(srcAddress);
	tcPkt->setDest(destBroadcast);
	tcPkt->setChunkLength(B(91));
	for (int i = 0; i < tl_no; i++) {
		TC_Block tcBlock = TC_Block();
		tcBlock.setTCBlock_Seq(Tl_Tab[i].TLSeq);
		tcBlock.setOriginal_ID(Tl_Tab[i].TLId);
		tcBlock.setNb_Cnt(Tl_Tab[i].TLNbCnt);
		for (int j = 0; j < Tl_Tab[i].TLNbCnt; j++) {
			TC_NB nbBlock = TC_NB();
			nbBlock.setNb_ID(Tl_Tab[i].TL_NB[j].TL_NB_ID);
			nbBlock.setNB_Load(Tl_Tab[i].TL_NB[j].TL_NB_LOAD);
			nbBlock.setSNR(Tl_Tab[i].TL_NB[j].TL_NB_SNR);
			nbBlock.setEnergy(Tl_Tab[i].TL_NB[j].TL_NB_ENERGY);
			tcBlock.setNB_BL(j, nbBlock);
		}
		tcPkt->setTCB(i, tcBlock);
	}
	Packet *tcPacket = new Packet("TC", tcPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	tcPacket->insertAtFront(phyHeader);
	tcPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	tcPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	tcPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	tcPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return tcPacket;
}

//create a CN pkt with default setting
Packet* TdmaMac::createCNFrame() {
	EV << "TdmaMac::createCNFrame() begin  in_cn_no: " << in_cn_no << endl;
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto cnPkt = makeShared<CNFrame>();
	cnPkt->setCNBSize(in_cn_no);
	cnPkt->setFcLength(107);
	cnPkt->setFc_type(CN);
	cnPkt->setSrc(srcAddress);
	cnPkt->setDest(destBroadcast);
	cnPkt->setCN_Seq(nodeId);
	cnPkt->setChunkLength(B(69));
	for (int i = 0; i < in_cn_no; i++) {
		EV << "createCNFrame  i= " << i << endl;
		CN_Block cnBlock = CN_Block();
		EV << "createCNFrame  setCNB_Seq(i)" << endl;
		cnBlock.setCNB_Seq(i);
		cnBlock.setChId(inClusterNode_Tab[i].C_head_ID);
		cnBlock.setVirtualId(inClusterNode_Tab[i].I_virtual_ID);
		cnBlock.setRealId(inClusterNode_Tab[i].I_real_ID);
		cnPkt->setCN_Cnt(i + 1);
		cnPkt->setCNB(i, cnBlock);
	}
	Packet *cnPacket = new Packet("CN", cnPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	cnPacket->insertAtFront(phyHeader);
	cnPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	cnPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	cnPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	cnPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return cnPacket;
}

//create a ICH pkt with default setting
Packet* TdmaMac::createICHFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto ichPkt = makeShared<ICHFrame>();
	ichPkt->setFcLength(107);
	ichPkt->setFc_type(ICH);
	ichPkt->setSrc(srcAddress);
	ichPkt->setDest(destBroadcast);
	ichPkt->setChunkLength(B(2127));
	for (int i = 0; i < etl_no; i++) {
		ICH_Block ichBlock = ICH_Block();
		ichBlock.setICHBlock_Seq(Etl_Tab[i].ETLSeq);
		ichBlock.setOriginal_ID(Etl_Tab[i].ETLId);
		ichBlock.setNb_Cnt(Etl_Tab[i].ETLNbCnt);
		for (int j = 0; j < Etl_Tab[i].ETLNbCnt; j++) {
			ICH_NB nbBlock = ICH_NB();
			nbBlock.setNB_Id(Etl_Tab[i].ETL_NB[j].ETL_NB_ID);
			nbBlock.setNB_Load(Etl_Tab[i].ETL_NB[j].ETL_NB_LOAD);
			nbBlock.setSIR(Etl_Tab[i].ETL_NB[j].ETL_NB_SNR);
			nbBlock.setEnergy(Etl_Tab[i].ETL_NB[j].ETL_NB_ENERGY);
			ichBlock.setNB_BL(j, nbBlock);
		}
		ichPkt->setICHB(i, ichBlock);
	}
	Packet *ichPacket = new Packet("ICH", ichPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	ichPacket->insertAtFront(phyHeader);
	ichPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	ichPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	ichPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	ichPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return ichPacket;
}

Packet* TdmaMac::createFREFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;
	auto frePkt = makeShared<FREFrame>();
	frePkt->setFcLength(107);
	frePkt->setFc_type(FRE);
	frePkt->setSrc(srcAddress);
	frePkt->setDest(destBroadcast);
	frePkt->setChunkLength(B(69));
	if (fre_no == 0) {
		initFRETab();
	}
	int count = 0;
	for (int i = 0; i < fre_no; i++) {
		FRE_Block freBlock = FRE_Block();
		freBlock.setNode_Id(fre_tab[i].F_node_id);
		for (int j = 0; j < 10; j++) {
			freBlock.setFrequency(j, fre_tab[i].frequency[j]);
		}
		frePkt->setFRE_Cnt(count + 1);
		frePkt->setFREB(count, freBlock);
		count++;
	}
	Packet *frePacket = new Packet("FRE", frePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	frePacket->insertAtFront(phyHeader);
	frePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	frePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	frePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	frePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return frePacket;
}

//create a mAdvPkt and send
Packet* TdmaMac::createMAdvFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mAdvPkt = makeShared<mAdvFrame>();
	mAdvPkt->setFcLength(217);
	mAdvPkt->setFc_type(M_ADV);
	mAdvPkt->setSrc(srcAddress);
	mAdvPkt->setDest(destBroadcast);
	mAdvPkt->setContentSize(nodeNum);

	mAdvPkt->setCH_ID(nodeId);

	double ADV_MAX_dist = 1500;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (int inode = 0; inode < topo.getNumNodes(); inode++) {
		double dist = distance(inode);
		mAdvClause mAdvContent = mAdvClause();
		if (dist < ADV_MAX_dist) {
			mAdvContent.setDist(dist);
			mAdvPkt->setMAdvContent(inode, mAdvContent);
		} else {
			mAdvContent.setDist(UINT16_MAX);
			mAdvPkt->setMAdvContent(inode, mAdvContent);
		}
	}
	mAdvPkt->setChunkLength(B(217));
	mAdvPkt->enableImplicitChunkSerialization = true;
	Packet *mAdvPacket = new Packet("M_ADV", mAdvPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mAdvPacket->insertAtFront(phyHeader);
	mAdvPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mAdvPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mAdvPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mAdvPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mAdvPacket;
}

Packet* TdmaMac::createMInAdvFrame() {

	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mInAdvPkt = makeShared<mInAdvFrame>();
	mInAdvPkt->setFcLength(218);
	mInAdvPkt->setFc_type(M_IN_ADV);
	mInAdvPkt->setSrc(srcAddress);
	mInAdvPkt->setDest(destBroadcast);
	mInAdvPkt->setDistSize(nodeNum);

	mInAdvPkt->setCurrNodeId(nodeId);
	mInAdvPkt->setInspace(space);
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	for (int inode = 0; inode < topo.getNumNodes(); inode++) {
		mInAdvPkt->setDist(inode, distance(inode));
	}
	mInAdvPkt->setChunkLength(B(218));

	Packet *mInAdvPacket = new Packet("M_IN_ADV", mInAdvPkt);

	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mInAdvPacket->insertAtFront(phyHeader);

	mInAdvPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mInAdvPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mInAdvPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mInAdvPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mInAdvPacket;
}

Packet* TdmaMac::createMJoinFrame(int destCHId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destCHId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mJoinPkt = makeShared<mJoinFrame>();
	mJoinPkt->setFcLength(18);
	mJoinPkt->setFc_type(M_JOIN);
	mJoinPkt->setSrc(srcAddress);
	mJoinPkt->setDest(destMacAddress);

	mJoinPkt->setNodeId(nodeId);    //current nodeId
	double dist = distance(destCHId);
	mJoinPkt->setDist(dist);

	mJoinPkt->setChunkLength(B(18));
	mJoinPkt->enableImplicitChunkSerialization = true;

	Packet *mJoinPacket = new Packet("M_JOIN", mJoinPkt);

	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mJoinPacket->insertAtFront(phyHeader);
	mJoinPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mJoinPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mJoinPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mJoinPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mJoinPacket;
}

Packet* TdmaMac::createMForRelayFrame(int destRelayId) {

	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destRelayId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mForRelayPkt = makeShared<mForRelayFrame>();
	mForRelayPkt->setFcLength(18);
	mForRelayPkt->setFc_type(M_FOR_RELAY);
	mForRelayPkt->setSrc(srcAddress);
	mForRelayPkt->setDest(destMacAddress);

	mForRelayPkt->setNodeId(nodeId);
	double dist = distance(destRelayId);
	mForRelayPkt->setDist(dist);

	mForRelayPkt->setChunkLength(B(18));
	mForRelayPkt->enableImplicitChunkSerialization = true;
	Packet *mForRelayPacket = new Packet("M_FOR_RELAY", mForRelayPkt);

	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mForRelayPacket->insertAtFront(phyHeader);

	mForRelayPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mForRelayPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mForRelayPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mForRelayPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mForRelayPacket;

}

//create mADV_D pkt
Packet* TdmaMac::createMAdvDirectedFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mAdvDirectedPkt = makeShared<mAdvertisementDirected>();
	mAdvDirectedPkt->setFcLength(19);
	mAdvDirectedPkt->setFc_type(M_ADV_D);
	mAdvDirectedPkt->setSrc(srcAddress);
	mAdvDirectedPkt->setDest(destBroadcast);

	mAdvDirectedPkt->setState(1);
	mAdvDirectedPkt->setNodeId(nodeId);
	mAdvDirectedPkt->setInspace(space);
	mAdvDirectedPkt->setFrequency(COMMON_FREQUENCY); //reserve for frequency division

	mAdvDirectedPkt->setChunkLength(B(19));
	mAdvDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mAdvDirectedPacket = new Packet("M_ADV_D", mAdvDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mAdvDirectedPacket->insertAtFront(phyHeader);
	mAdvDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mAdvDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mAdvDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mAdvDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mAdvDirectedPacket;
}

//create a M_JOIN_D pkt and send
Packet* TdmaMac::createMJoinDirectedFrame(int destCHId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destCHId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mJoinDirectedPkt = makeShared<mJoinDirected>();
	mJoinDirectedPkt->setFcLength(18);
	mJoinDirectedPkt->setFc_type(M_JOIN_D);
	mJoinDirectedPkt->setSrc(srcAddress);
	mJoinDirectedPkt->setDest(destMacAddress);

	mJoinDirectedPkt->setState(0);
	mJoinDirectedPkt->setNodeId(nodeId);
	int azimuth = computeAzimuth(CH_id);
	mJoinDirectedPkt->setAzimuth(azimuth);
	EV << "CHOOSED CH id is " << CH_id << " | Azimuth is " << azimuth << "/n";

	mJoinDirectedPkt->setChunkLength(B(18));
	mJoinDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mJoinDirectedPacket = new Packet("M_JOIN_D", mJoinDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mJoinDirectedPacket->insertAtFront(phyHeader);
	mJoinDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mJoinDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mJoinDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mJoinDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mJoinDirectedPacket;
}

//create mScheduleD pkt by unicast
Packet* TdmaMac::createMScheduleDirectedFrame(int destNodeId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNameStr = ("nodes" + std::to_string(destNodeId)).c_str();
	MacAddress destAddress = resolveMacAddress(destNameStr);

	auto mScheduleDirectedPkt = makeShared<mScheduleDirected>();
	mScheduleDirectedPkt->setFcLength(19);
	mScheduleDirectedPkt->setFc_type(M_SCHEDULE_D);
	mScheduleDirectedPkt->setSrc(srcAddress);
	mScheduleDirectedPkt->setDest(destAddress);

	mScheduleDirectedPkt->setState(1);
	mScheduleDirectedPkt->setCHId(nodeId);
	mScheduleDirectedPkt->setInspace(space);
	int channelNum;
	if (nodeId < clusterNum) {
		channelNum = nodeId;
	} else {
		channelNum = CH_id;
	}
	mScheduleDirectedPkt->setFrequency(channelNum);    //约定各簇内频段为簇首编号

	mScheduleDirectedPkt->setChunkLength(B(19));

	EV << "[One-hop] sending to " << destNodeId << " | Its CH id is " << (int) mScheduleDirectedPkt->getCHId() << endl;

	Packet *mScheduleDirectedPacket = new Packet("M_SCHEDULE_D", mScheduleDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mScheduleDirectedPacket->insertAtFront(phyHeader);
	mScheduleDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mScheduleDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mScheduleDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mScheduleDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destAddress);

	return mScheduleDirectedPacket;
}

Packet* TdmaMac::createMInAdvDirectedFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mInAdvDirectedPkt = makeShared<mInAdvDirected>();
	mInAdvDirectedPkt->setFcLength(20);
	mInAdvDirectedPkt->setFc_type(M_IN_ADV_D);
	mInAdvDirectedPkt->setSrc(srcAddress);
	mInAdvDirectedPkt->setDest(destBroadcast);

	mInAdvDirectedPkt->setState(0);
	mInAdvDirectedPkt->setNodeId(nodeId);
	mInAdvDirectedPkt->setCHId(CH_id);
	mInAdvDirectedPkt->setInspace(space);
	mInAdvDirectedPkt->setFrequency(COMMON_FREQUENCY);

	mInAdvDirectedPkt->setChunkLength(B(20));
	mInAdvDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mInAdvDirectedPacket = new Packet("M_IN_ADV_D", mInAdvDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mInAdvDirectedPacket->insertAtFront(phyHeader);
	mInAdvDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mInAdvDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mInAdvDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mInAdvDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mInAdvDirectedPacket;

}

Packet* TdmaMac::createMForRelayDirectedFrame(int destRelayId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destRelayId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mForRelayDirectedPkt = makeShared<mForRelayDirected>();
	mForRelayDirectedPkt->setFcLength(18);
	mForRelayDirectedPkt->setFc_type(M_FOR_RELAY_D);
	mForRelayDirectedPkt->setSrc(srcAddress);
	mForRelayDirectedPkt->setDest(destMacAddress);

	mForRelayDirectedPkt->setState(0);
	mForRelayDirectedPkt->setNodeId(nodeId);
	int azimuth = computeAzimuth(RELAY_id);
	mForRelayDirectedPkt->setAzimuth(azimuth);

	mForRelayDirectedPkt->setChunkLength(B(18));
	mForRelayDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mForRelayDirectedPacket = new Packet("M_FOR_RELAY_D", mForRelayDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mForRelayDirectedPacket->insertAtFront(phyHeader);
	mForRelayDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mForRelayDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mForRelayDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mForRelayDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mForRelayDirectedPacket;
}

Packet* TdmaMac::createMRelayDirectedFrame(int destCHId, int forRelayId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destCHId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mRelayDirectedPkt = makeShared<mRelayDirected>();
	mRelayDirectedPkt->setFcLength(18);
	mRelayDirectedPkt->setFc_type(M_RELAY_D);
	mRelayDirectedPkt->setSrc(srcAddress);
	mRelayDirectedPkt->setDest(destMacAddress);

	mRelayDirectedPkt->setState(0);
	mRelayDirectedPkt->setNodeId(nodeId);
	mRelayDirectedPkt->setForrelayid(forRelayId);

	mRelayDirectedPkt->setChunkLength(B(18));
	mRelayDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mRelayDirectedPacket = new Packet("M_RELAY_D", mRelayDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mRelayDirectedPacket->insertAtFront(phyHeader);
	mRelayDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mRelayDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mRelayDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mRelayDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mRelayDirectedPacket;
}

Packet* TdmaMac::createMRReplyDirectedFrame(int destRelayId, int forRelayId) {

	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destRelayId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mRReplyDirectedPkt = makeShared<mRReplyDirected>();
	mRReplyDirectedPkt->setFcLength(20);
	mRReplyDirectedPkt->setFc_type(M_RREPLY_D);
	mRReplyDirectedPkt->setSrc(srcAddress);
	mRReplyDirectedPkt->setDest(destMacAddress);

	mRReplyDirectedPkt->setState(1);
	mRReplyDirectedPkt->setNodeId(nodeId);
	mRReplyDirectedPkt->setFrid(forRelayId);
	mRReplyDirectedPkt->setInspace(space);
	mRReplyDirectedPkt->setFrequency(assignedFrequency);

	mRReplyDirectedPkt->setChunkLength(B(20));
	mRReplyDirectedPkt->enableImplicitChunkSerialization = true;

	Packet *mRReplyDirectedPacket = new Packet("M_RREPLY_D", mRReplyDirectedPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mRReplyDirectedPacket->insertAtFront(phyHeader);
	mRReplyDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mRReplyDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mRReplyDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mRReplyDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mRReplyDirectedPacket;
}

Packet* TdmaMac::createMAdvSidelobeFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mAdvSidelobePkt = makeShared<mAdvertisementSidelobe>();
	mAdvSidelobePkt->setFcLength(19);
	mAdvSidelobePkt->setFc_type(M_ADV_S);
	mAdvSidelobePkt->setSrc(srcAddress);
	mAdvSidelobePkt->setDest(destBroadcast);

	mAdvSidelobePkt->setState(1);
	mAdvSidelobePkt->setNodeId(nodeId);
	mAdvSidelobePkt->setInspace(space);
	mAdvSidelobePkt->setFrequency(COMMON_FREQUENCY); //reserve for frequency division

	mAdvSidelobePkt->setChunkLength(B(19));
	mAdvSidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mAdvSidelobePacket = new Packet("M_ADV_S", mAdvSidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mAdvSidelobePacket->insertAtFront(phyHeader);
	mAdvSidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mAdvSidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mAdvSidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mAdvSidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mAdvSidelobePacket;
}

Packet* TdmaMac::createMJoinSidelobeFrame(int destCHId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destCHId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mJoinSidelobePkt = makeShared<mJoinSidelobe>();
	mJoinSidelobePkt->setFcLength(18);
	mJoinSidelobePkt->setFc_type(M_JOIN_S);
	mJoinSidelobePkt->setSrc(srcAddress);
	mJoinSidelobePkt->setDest(destMacAddress);

	mJoinSidelobePkt->setState(0);
	mJoinSidelobePkt->setNodeId(nodeId);
	int azimuth = computeAzimuthSidelobe(CH_id);
	mJoinSidelobePkt->setAzimuth(azimuth);
	EV << "CHOOSED CH id is " << CH_id << " | Azimuth is " << azimuth << endl;

	mJoinSidelobePkt->setChunkLength(B(18));
	mJoinSidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mJoinSidelobePacket = new Packet("M_JOIN_S", mJoinSidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mJoinSidelobePacket->insertAtFront(phyHeader);
	mJoinSidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mJoinSidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mJoinSidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mJoinSidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mJoinSidelobePacket;
}

Packet* TdmaMac::createMScheduleSidelobeFrame(int destNodeId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNameStr = ("nodes" + std::to_string(destNodeId)).c_str();
	MacAddress destAddress = resolveMacAddress(destNameStr);

	auto mScheduleSidelobePkt = makeShared<mScheduleSidelobe>();
	mScheduleSidelobePkt->setFcLength(19);
	mScheduleSidelobePkt->setFc_type(M_SCHEDULE_S);
	mScheduleSidelobePkt->setSrc(srcAddress);
	mScheduleSidelobePkt->setDest(destAddress);

	mScheduleSidelobePkt->setState(1);
	mScheduleSidelobePkt->setCHId(nodeId);
	mScheduleSidelobePkt->setInspace(space);
	int channelNum;
	mScheduleSidelobePkt->setFrequency(assignedFrequency);
//    int channelNum;
//    if(nodeId<5){
//        if(nodeId==2){
//            channelNum = 7;
//        }else{
//            channelNum = nodeId;
//        }
//    }else{
//        channelNum = CH_id;
//    }
//    mScheduleSidelobePkt->setFrequency(channelNum);//约定各簇内频段为簇首编号

	mScheduleSidelobePkt->setChunkLength(B(19));

	EV << "[One-hop] sending to " << destNodeId << " | Its CH id is " << (int) mScheduleSidelobePkt->getCHId() << endl;

	Packet *mScheduleSidelobePacket = new Packet("M_SCHEDULE_S", mScheduleSidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mScheduleSidelobePacket->insertAtFront(phyHeader);
	mScheduleSidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mScheduleSidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mScheduleSidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mScheduleSidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destAddress);

	return mScheduleSidelobePacket;
}

Packet* TdmaMac::createMInAdvSidelobeFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto mInAdvSidelobePkt = makeShared<mInAdvSidelobe>();
	mInAdvSidelobePkt->setFcLength(20);
	mInAdvSidelobePkt->setFc_type(M_IN_ADV_S);
	mInAdvSidelobePkt->setSrc(srcAddress);
	mInAdvSidelobePkt->setDest(destBroadcast);

	mInAdvSidelobePkt->setState(0);
	mInAdvSidelobePkt->setNodeId(nodeId);
	mInAdvSidelobePkt->setCHId(CH_id);
	mInAdvSidelobePkt->setInspace(space);
	mInAdvSidelobePkt->setFrequency(COMMON_FREQUENCY);

	mInAdvSidelobePkt->setChunkLength(B(20));
	mInAdvSidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mInAdvSidelobePacket = new Packet("M_IN_ADV_S", mInAdvSidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mInAdvSidelobePacket->insertAtFront(phyHeader);
	mInAdvSidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mInAdvSidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mInAdvSidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mInAdvSidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return mInAdvSidelobePacket;
}

Packet* TdmaMac::createMForRelaySidelobeFrame(int destRelayId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destRelayId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mForRelaySidelobePkt = makeShared<mForRelaySidelobe>();
	mForRelaySidelobePkt->setFcLength(18);
	mForRelaySidelobePkt->setFc_type(M_FOR_RELAY_S);
	mForRelaySidelobePkt->setSrc(srcAddress);
	mForRelaySidelobePkt->setDest(destMacAddress);

	mForRelaySidelobePkt->setState(0);
	mForRelaySidelobePkt->setNodeId(nodeId);
	int azimuth = computeAzimuthSidelobe(RELAY_id);
	mForRelaySidelobePkt->setAzimuth(azimuth);

	mForRelaySidelobePkt->setChunkLength(B(18));
	mForRelaySidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mForRelaySidelobePacket = new Packet("M_FOR_RELAY_S", mForRelaySidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mForRelaySidelobePacket->insertAtFront(phyHeader);
	mForRelaySidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mForRelaySidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mForRelaySidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mForRelaySidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mForRelaySidelobePacket;
}

Packet* TdmaMac::createMRelaySidelobeFrame(int destCHId, int forRelayId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destCHId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mRelaySidelobePkt = makeShared<mRelaySidelobe>();
	mRelaySidelobePkt->setFcLength(18);
	mRelaySidelobePkt->setFc_type(M_RELAY_S);
	mRelaySidelobePkt->setSrc(srcAddress);
	mRelaySidelobePkt->setDest(destMacAddress);

	mRelaySidelobePkt->setState(0);
	mRelaySidelobePkt->setNodeId(nodeId);
	mRelaySidelobePkt->setForrelaynum(forRelayId);

	mRelaySidelobePkt->setChunkLength(B(18));
	mRelaySidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mRelaySidelobePacket = new Packet("M_RELAY_S", mRelaySidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mRelaySidelobePacket->insertAtFront(phyHeader);
	mRelaySidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mRelaySidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mRelaySidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mRelaySidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mRelaySidelobePacket;
}

Packet* TdmaMac::createMRReplySidelobeFrame(int destRelayId, int forRelayId) {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNodeMacStr = ("nodes" + std::to_string(destRelayId)).c_str();
	MacAddress destMacAddress = resolveMacAddress(destNodeMacStr);

	auto mRReplySidelobePkt = makeShared<mRReplySidelobe>();
	mRReplySidelobePkt->setFcLength(20);
	mRReplySidelobePkt->setFc_type(M_RREPLY_S);
	mRReplySidelobePkt->setSrc(srcAddress);
	mRReplySidelobePkt->setDest(destMacAddress);

	mRReplySidelobePkt->setState(1);
	mRReplySidelobePkt->setNodeId(nodeId);
	mRReplySidelobePkt->setInnum(forRelayId);
	mRReplySidelobePkt->setInspace(space);
	mRReplySidelobePkt->setFrequency(assignedFrequency);

	mRReplySidelobePkt->setChunkLength(B(20));
	mRReplySidelobePkt->enableImplicitChunkSerialization = true;

	Packet *mRReplySidelobePacket = new Packet("M_RREPLY_S", mRReplySidelobePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mRReplySidelobePacket->insertAtFront(phyHeader);
	mRReplySidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mRReplySidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mRReplySidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mRReplySidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destMacAddress);

	return mRReplySidelobePacket;
}

/**
 * 入网相关的功能函�?
 */
//get node module by nodeId
cModule* TdmaMac::retrieveNode(int moduleNodeId) {
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	cModule *dhost = topo.getNode(moduleNodeId)->getModule();
	return dhost;
}

//3.15
double TdmaMac::getPosX(int destNodeId) {
	cModule *destNodeModule = retrieveNode(destNodeId);
	double destPosX = atof(destNodeModule->getDisplayString().getTagArg("p", 0));
	return destPosX;
}
double TdmaMac::getPosY(int destNodeId) {
	cModule *destNodeModule = retrieveNode(destNodeId);
	double destPosY = atof(destNodeModule->getDisplayString().getTagArg("p", 1));
	return destPosY;
}

// 计算角度并匹配最近的角度值
double TdmaMac::calculateAndMatchAngle(double x1, double y1, double x2, double y2) {
    // 计算两点间的角度
    double dx = x2 - x1;
    double dy = y2 - y1;

    // 使用atan2计算角度（弧度），然后转换为度
    double angleDeg = atan2(dy, dx) * 180.0 / M_PI;

    // 将角度转换为0-360度范围
    if (angleDeg < 0) angleDeg += 360.0;

    // 查找最近的角度
    double minDistance = 360.0;
    double nearestAngle = angleTable[0];

    for (double refAngle : angleTable) {
        // 计算角度差（考虑角度循环）
        double diff = std::abs(angleDeg - refAngle);
        double distance = std::min(diff, 360.0 - diff);

        if (distance < minDistance) {
            minDistance = distance;
            nearestAngle = refAngle;
        }
    }

    return nearestAngle;
}

//get distance from currNode to destNode
double TdmaMac::distance(int destNodeId) {
	cModule *currNodeModule = retrieveNode(nodeId);
	double currPosX = atof(currNodeModule->getDisplayString().getTagArg("p", 0));
	double currPosY = atof(currNodeModule->getDisplayString().getTagArg("p", 1));
	cModule *destNodeModule = retrieveNode(destNodeId);
	double destPosX = atof(destNodeModule->getDisplayString().getTagArg("p", 0));
	double destPosY = atof(destNodeModule->getDisplayString().getTagArg("p", 1));
	return sqrt(pow(currPosX - destPosX, 2) + pow(currPosY - destPosY, 2));
}

//get distance from 2 pointed node
double TdmaMac::distance(int pointId1, int pointId2) {
	cModule *pointNodeModule1 = retrieveNode(pointId1);
	double posX1 = atof(pointNodeModule1->getDisplayString().getTagArg("p", 0));
	double posY1 = atof(pointNodeModule1->getDisplayString().getTagArg("p", 1));
	cModule *pointNodeModule2 = retrieveNode(pointId2);
	double posX2 = atof(pointNodeModule2->getDisplayString().getTagArg("p", 0));
	double posY2 = atof(pointNodeModule2->getDisplayString().getTagArg("p", 1));
	return sqrt(pow(posX1 - posX2, 2) + pow(posY1 - posY2, 2));
}
//========================================================================
// Initialize the number of Access frames for each stage of
// the election cycle (calculated only upon the first invocation)
//
// Based on the formula to calculate the total number of Access frames (8 stages):
// TotalAccessFrames = ⌈N_num/50�?   // Phase 1: Cluster head broadcast + one-hop join request
//                   + ⌈N_ch/50�?    // Phase 2: Cluster head response
//                   + ⌈N_num/50�?   // Phase 3: Cluster head broadcast + one-hop join request (second round)
//                   + ⌈N_ch/50�?    // Phase 4: Cluster head response (second round)
//                   + ⌈N_ord/50�?   // Phase 5: One-hop node broadcast
//                   + ⌈N_ord/50�?   // Phase 6: Two-hop join request for nodes not yet in cluster
//                   + ⌈N_ord/50�?   // Phase 7: Relay
//                   + ⌈N_num/50�?   // Phase 8: Data transmission (relay + cluster head + transmission)
//
// Where: N_num = number of ordinary nodes, N_ch = number of cluster heads,
//  N_ord = number of nodes already in clusters (estimated)
//
// Each superframe has 2 Access frames (00 subframe and 10 subframe)
// Total number of superframes = ⌈TotalAccessFrames / 2�?
// ===================================================================
void TdmaMac::initElectionFrames() {
	if (isElectionFramesInitialized) {
		return; // 已初始化，直接返�?
	}

	// Network parameters:
	int N_ch = clusterNum;                        // 簇头节点数量
	int N_num = nodeNum - clusterNum - 2;         // 普通节点数量（减去干扰节点�?
	int N_ord = N_num;                            // 已入簇节点数量（估计值，最坏情况等于N_num�?

	// 辅助函数：向上取整除�?⌈a/b�?= (a + b - 1) / b
	auto ceilDiv = [](int a, int b) { return (a + b - 1) / b; };

	// 各阶段需要的 Access帧数
	int phase1_access = ceilDiv(N_num, 50);  // Phase 1: 簇头广播 + 一跳入网请�?
	int phase2_access = ceilDiv(N_ch, 50);   // Phase 2: 簇头节点应答
	int phase3_access = ceilDiv(N_num, 50);  // Phase 3: 簇头广播 + 一跳入网请�?(第二�?
	int phase4_access = ceilDiv(N_ch, 50);   // Phase 4: 簇头节点应答 (第二�?
	int phase5_access = ceilDiv(N_ord, 50);  // Phase 5: 一跳节点广�?
	int phase6_access = ceilDiv(N_ord, 50);  // Phase 6: 未入簇节点二跳入簇请�?
	int phase7_access = ceilDiv(N_ord, 50);  // Phase 7: 中继
	int phase8_access = ceilDiv(N_num, 50);  // Phase 8: 数据传输 (中继+簇头+传输)

	// �?Access帧数（一个完整周期）
	totalElectionFrames = phase1_access + phase2_access + phase3_access + phase4_access
	                    + phase5_access + phase6_access + phase7_access + phase8_access;

	// 阶段边界计算（累�?Access帧索引）
	electionBoundary1 = phase1_access;
	electionBoundary2 = electionBoundary1 + phase2_access;
	electionBoundary3 = electionBoundary2 + phase3_access;
	electionBoundary4 = electionBoundary3 + phase4_access;
	electionBoundary5 = electionBoundary4 + phase5_access;
	electionBoundary6 = electionBoundary5 + phase6_access;
	electionBoundary7 = electionBoundary6 + phase7_access;
	// boundary8 = totalElectionFrames

	isElectionFramesInitialized = true;

	std::cout << "============================================" << endl;
	std::cout << "[initElectionFrames] Network parameters:" << endl;
	std::cout << "  N_ch=" << N_ch << ", N_num=" << N_num << ", N_ord=" << N_ord << endl;
	std::cout << "[initElectionFrames] Number of Access frames at each stage:" << endl;
	std::cout << "  Phase1=" << phase1_access << ", Phase2=" << phase2_access
	          << ", Phase3=" << phase3_access << ", Phase4=" << phase4_access << endl;
	std::cout << "  Phase5=" << phase5_access << ", Phase6=" << phase6_access
	          << ", Phase7=" << phase7_access << ", Phase8=" << phase8_access << endl;
	std::cout << "[initElectionFrames] Total number of Access frames=" << totalElectionFrames
	          << ", Total frame count=" << ((totalElectionFrames + 1) / 2) << endl;
	std::cout << "[initElectionFrames] Stage boundary (Access frame index)=["
	          << electionBoundary1 << "," << electionBoundary2 << ","
	          << electionBoundary3 << "," << electionBoundary4 << ","
	          << electionBoundary5 << "," << electionBoundary6 << ","
	          << electionBoundary7 << "," << totalElectionFrames << "]" << endl;
	std::cout << "============================================" << endl;
}
// ===================================================================
// General election function - applicable to networks of any size
//
// Time structure:
// - Each superframe contains superFrameNum (20) frames
// - Each superframe has 2 Access frames: 00 subframe (frame index % 20 == 0) and 10 subframe (frame index % 20 == 10)
// - Access frame index = superframe index × 2 + (is 10 subframe ? 1 : 0)
// ===================================================================
void TdmaMac::selfElectionGeneral() {
	// Initialize phase frame counts on first call (only calculated once)
	if (!isElectionFramesInitialized) {
		initElectionFrames();
	}

	// ==================== Time calculation ====================
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration) + 1;
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
	int currentSuperFrameIndex = currentFrameIndex / superFrameNum;
	int frameInSuperFrame = currentFrameIndex % superFrameNum;

	// Determine whether it is the 00 subframe or the 10 subframe at present.
	bool is00SubFrame = (frameInSuperFrame == 0);
	bool is10SubFrame = (frameInSuperFrame == 10);

	// If it is not an Access frame, do not execute election logic
	if (!is00SubFrame && !is10SubFrame) {
		return;
	}

	// Calculate total number of superframes (one complete election cycle)
	int totalSuperFrames = (totalElectionFrames + 1) / 2;

	// Calculate current relative superframe index (within election cycle)
	int relativeSuperFrameIndex = currentSuperFrameIndex % totalSuperFrames;

	// Calculate current Access frame index
	int accessFrameIndex = relativeSuperFrameIndex * 2 + (is10SubFrame ? 1 : 0);

	// Modulo total Access frames (handle boundary case: last superframe may have only 1 Access frame)
	if (accessFrameIndex >= totalElectionFrames) {
		accessFrameIndex = accessFrameIndex % totalElectionFrames;
	}

	// ==================== Debug output ====================
	std::cout << "[selfElectionGeneral] Time information:" << endl;
	std::cout << "  currentFrameIndex=" << currentFrameIndex
	          << ", currentSuperFrameIndex=" << currentSuperFrameIndex << endl;
	std::cout << "  frameInSuperFrame=" << frameInSuperFrame
	          << ", is00SubFrame=" << is00SubFrame << ", is10SubFrame=" << is10SubFrame << endl;
	std::cout << "  relativeSuperFrameIndex=" << relativeSuperFrameIndex
	          << ", accessFrameIndex=" << accessFrameIndex << endl;
	std::cout << "  nodeId=" << nodeId << ", role=" << role
	          << ", msgBuf.size()=" << msgBuf.size() << endl;

	if (role == DEAD) {
		return;
	}

	// ==================== Phase 1: Cluster head broadcast + one-hop network request ====================
	// Note: Cluster heads first broadcast ADV, ordinary nodes choose cluster heads and send Join after receiving ADV
	// Since it is the same Access frame, the ordinary node's chooseCH() will process the previously received ADV messages
	if (accessFrameIndex < electionBoundary1) {
		std::cout << "[Phase 1] Cluster head broadcast + one-hop network request (accessFrame=" << accessFrameIndex << ")" << endl;
		if (isClusterHead(nodeId)) {
			// 簇头：设置颜色并广播 Advertisement
			setClusterHeadColor(nodeId);
			if (role == CH_FULL) {
				std::cout << "  Cluster " << nodeId << " is full!" << endl;
			} else {
				std::cout << "  Node " << nodeId << " is cluster head, broadcasting Advertisement" << endl;
				advertisementPhase();
			}
		} else if (role != IN_CLUSTER) {
			// 普通节点（未入簇）：选择簇头并发�?Join 请求
			std::cout << "  Node " << nodeId << " attempts to choose cluster head, currently received " << msgBuf.size() << " ADV messages" << endl;
			chooseCH();
		}
	}
	// ==================== Phase 2: Cluster head response ====================
	else if (accessFrameIndex < electionBoundary2) {
		std::cout << "[Phase 2] Cluster head response (accessFrame=" << accessFrameIndex << ")" << endl;
		if (isClusterHead(nodeId)) {
			int joinRequests = msgBuf.size();
			if (joinRequests > 0) {
				std::cout << "  Cluster head " << nodeId << " processes " << joinRequests << " join requests" << endl;
				createTXSched();  // 时隙分配，作�?mJoin �?ACK
			} else {
				std::cout << "  Cluster head " << nodeId << " did not receive any join requests" << endl;
			}
		}
	}
	// ==================== Phase 3: Cluster head broadcast + one-hop network request (second round) ====================
	else if (accessFrameIndex < electionBoundary3) {
		std::cout << "[Phase 3] Cluster head broadcast + one-hop network request (second round) (accessFrame=" << accessFrameIndex << ")" << endl;
		if (isClusterHead(nodeId)) {
			setClusterHeadColor(nodeId);
			if (role == CH_FULL) {
				std::cout << "  Cluster " << nodeId << " is full!" << endl;
			} else {
				std::cout << "  Node " << nodeId << " is cluster head, broadcasting Advertisement (second round)" << endl;
				advertisementPhase();
			}
		} else if (role != IN_CLUSTER) {
			// Ordinary node (not in cluster): choose cluster head and send Join request
			std::cout << "  Node " << nodeId << " attempts to choose cluster head (second round), currently received " << msgBuf.size() << " ADV messages" << endl;
			chooseCH();
		}
	}
	// ==================== Phase 4: Cluster head response (second round) ====================
	else if (accessFrameIndex < electionBoundary4) {
		std::cout << "[Phase 4] Cluster head response (second round) (accessFrame=" << accessFrameIndex << ")" << endl;
		if (isClusterHead(nodeId)) {
			int joinRequests = msgBuf.size();
			if (joinRequests > 0) {
				std::cout << "  Cluster head " << nodeId << " processes " << joinRequests << " join requests (second round)" << endl;
				createTXSched();
			} else {
				std::cout << "  Cluster head " << nodeId << " did not receive any join requests (second round)" << endl;
			}
		}
	}
	// ==================== Phase 5: One-hop node broadcast ====================
	else if (accessFrameIndex < electionBoundary5) {
		std::cout << "[Phase 5] One-hop node broadcast (accessFrame=" << accessFrameIndex << ")" << endl;
		if (role == IN_CLUSTER) {
			std::cout << "  IN_CLUSTER node " << nodeId << " broadcasts relay capability" << endl;
			broadcastIN();
		}
	}
	// ==================== Phase 6: Two-hop network request from non-clustered nodes ====================
	else if (accessFrameIndex < electionBoundary6) {
		std::cout << "[Phase 6] Two-hop network request from non-clustered nodes (accessFrame=" << accessFrameIndex << ")" << endl;
		if (role != IN_CLUSTER && !isClusterHead(nodeId)) {
			std::cout << "  Node " << nodeId << " chooses relay node, received " << msgBuf.size() << " IN_ADV messages" << endl;
			chooseRELAY();
		}
	}
	// ==================== Phase 7: Relay ====================
	// Note: IN_CLUSTER nodes forward received two-hop join requests to cluster heads
	else if (accessFrameIndex < electionBoundary7) {
		std::cout << "[Phase 7] Relay (accessFrame=" << accessFrameIndex << ")" << endl;
		if (role == IN_CLUSTER) {
			int relayRequests = msgBuf.size();
			if (relayRequests > 0) {
				std::cout << "  Relay node " << nodeId << " forwards " << relayRequests << " relay requests to cluster head" << endl;
				RELAYtoCH();
			} else {
				std::cout << "  Relay node " << nodeId << " has no relay requests to forward" << endl;
			}
		}
	}
	// ==================== Phase 8: Data transmission (relay + cluster head + transmission) ====================
	else {
		std::cout << "[Phase 8] Data transmission (accessFrame=" << accessFrameIndex << ")" << endl;
		if (role == CH || role == CH_FULL || role == CH_VACANT) {			// Cluster head: respond to relay nodes
			int relayMsgs = msgBuf.size();
			if (relayMsgs > 0) {
				std::cout << "  Cluster head " << nodeId << " responds to " << relayMsgs << " relay requests" << endl;
				CHtoRELAY();
			} else {
				std::cout << "  Cluster head " << nodeId << " has no relay requests to respond to" << endl;
			}
		} else if (role == IN_CLUSTER) {
			// Relay node: allocate time slots for remote nodes
			int remoteMsgs = msgBuf.size();
			if (remoteMsgs > 0) {
				std::cout << "  Relay node " << nodeId << " creates time slot schedule for " << remoteMsgs << " remote nodes" << endl;
				RelayCreateTXSched();
			} else {
				std::cout << "  Relay node " << nodeId << " has no remote nodes to schedule" << endl;
			}
		}
	}
}


// Auxiliary function: Set the display color based on the cluster head ID
void TdmaMac::setClusterHeadColor(int chId) {
	cDisplayString &dispStr = retrieveNode(chId)->getDisplayString();

	// 预定�?3种颜色，循环使用
	const char* colors[] = {
		"red", "green", "yellow", "blue", "magenta",
		"orange", "cyan", "gold", "maroon", "navy",
		"brown", "pink", "black"
	};
	int numColors = 13;

	char colorStr[64];
	sprintf(colorStr, "i=misc/j20s1_s,%s", colors[chId % numColors]);
	dispStr.updateWith(colorStr);
}
void TdmaMac::setBeamColor(int chId) {
	int currentSlot = getCurrentSlotIndex();
	cDisplayString &dispStr = retrieveNode(chId)->getDisplayString();
	// 预定�?3种颜色，循环使用
	const char* colors[] = {
		"red", "green", "yellow", "blue", "magenta",
		"orange", "cyan", "gold", "maroon", "navy",
		"brown", "pink", "black"
	};
	int numColors = 13;
	char colorStr[64];
	if (currentSlot % 4 == 0) {
		sprintf(colorStr, "i=misc/beamangle25,%s", colors[chId % numColors]);
	} else {
		sprintf(colorStr, "i=misc/beamangle115,%s", colors[chId % numColors]);
	}
	dispStr.updateWith(colorStr);
}

void TdmaMac::selfElection() {
	//get current super frame at first (aka.round)
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	int currentSuperFrameIndex = (currentFrameIndex / superFrameNum);	//
	std::cout << "[access schedule msg]: current super frame index:" << currentSuperFrameIndex << " slotDuration: " << slotDuration << " simTime:" << currentTime << endl;

	int relativeRound = currentSuperFrameIndex % 8;  //loop every 8 super frames
//	std::cout << "[access schedule msg]: current relative round:" << relativeRound << endl;

//	std::cout << " selfElection | msgBuf.size(): " << msgBuf.size() << "| node: " << nodeId << endl;

	if (role != DEAD) {
		//round 0&2: CH send mAdv, non-CH send mJoin
		if (relativeRound == 0 || relativeRound == 2) {
			//CH send mAdvertisment (broadcast)
			//other nodes send mJoin (unicast)
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			if (isClusterHead(nodeId)) {            //change cluster head color
				setClusterHeadColor(nodeId);		// change by sdh
				if (role == CH_FULL) {
//					std::cout << "My Cluster is FULL! " << endl;
				} else {
//					std::cout << "I am Cluster-Head! " << endl;
					advertisementPhase();
				}
			} else {            //not CH node
				if (role != IN_CLUSTER && !isClusterHead(nodeId)) {
					chooseCH();
					std::cout << "chooseCH() msgBuf.size() " << (int) msgBuf.size() << endl;
				}
			}
		}
		//round 1&3: CH send mSchedule, non-CH do nothing
		if (relativeRound == 1 || relativeRound == 3) {
//			std::cout << "[relativeRound] " << relativeRound ;
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			//can only be exec by cluster node
			if (isClusterHead(nodeId)) {
				if (msgBuf.size() > 0) {
					createTXSched(); //slot assignment, can also be regarded as ACK to mJoin
				} else {            //no mJoin msg
					EV << "NO JOIN!" << endl;
				}
			}
		}
		if (relativeRound == 4) {
//			std::cout << "[relativeRound] " << relativeRound ;
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			if (role == IN_CLUSTER) {         //in cluster node broadcast mInAdv
				broadcastIN();
			}
		}
		if (relativeRound == 5) {
//			std::cout << "[relativeRound] " << relativeRound ;
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			if (role != IN_CLUSTER && !isClusterHead(nodeId)) { //non-in-cluster node send mForRelay
				chooseRELAY();
			}
		}
		if (relativeRound == 6) {
//			std::cout << "[relativeRound] " << relativeRound ;
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			if (msgBuf.size() > 0) { //only relay node has caching pkt : mForRelay
				RELAYtoCH();
			} else {
				EV << "NO RELAY!" << endl;
			}
		}
		if (relativeRound == 7) {
//			std::cout << "[relativeRound] " << relativeRound ;
			std::cout << "[selfElection] currentFrameIndex=" << currentFrameIndex
			          << ", relativeFrame=" << relativeRound << endl;
			std::cout << "[selfElection] nodeId=" << nodeId << ", role=" << role
			          << ", msgBuf.size()=" << msgBuf.size() << endl;
			if (role == CH || role == CH_FULL || role == CH_VACANT) { //CH nodes send mRReply to relay nodes
				if (msgBuf.size() > 0) {
					CHtoRELAY();
				} else {
					EV << "NO REPLY!" << endl;
				}
			} else {            //relay nodes send mSchedule
				if (role == IN_CLUSTER) {
					if (msgBuf.size() > 0) {
						RelayCreateTXSched();
					} else {
						EV << "NO RELAY!" << endl;
					}
				}
			}

		}
	}

}

// 中继节点存储中继消息容器定义
// 预分�?00个ForRelay容器，通过 ForRelayVectors[nodeId] 直接访问
std::vector<std::vector<std::pair<int, double>>> ForRelayVectors(100);

// 比较函数
bool pairCompareBoth(const std::pair<double, double> &firstEl, const std::pair<double, double> &secondEl) {
	return ((firstEl.first < secondEl.first) && (firstEl.second < secondEl.second));
}
bool pairCompareDist(const std::pair<double, double> &firstEl, const std::pair<double, double> &secondEl) {
	return (firstEl.first < secondEl.first);
}
bool pairCompareEnergy(const std::pair<double, double> &firstEl, const std::pair<double, double> &secondEl) {
	return (firstEl.second < secondEl.second);
}
bool pairCompareId(const std::pair<int, int> &firstEl, const std::pair<int, int> &secondEl) {
	return (firstEl.second < secondEl.second);
}
bool pairCompareInDist(const std::pair<int, double> &firstEl, const std::pair<int, double> &secondEl) {
	return (firstEl.second < secondEl.second);
}
bool pairCompareInCombinedDist(const std::pair<std::pair<int, double>, int> &firstEl, const std::pair<std::pair<int, double>, int> &secondEl) {
	return (firstEl.first.second < secondEl.first.second);
}

/**
 * version 1: full clustering 2021-12-23 by xjtutzh
 */
//CH node braodcast
//全向-簇头广播
void TdmaMac::advertisementPhase() {
	alreadyCH = true;   // 如果当前节点是簇�?
	role = CH_VACANT;

	broadcastADV();     // 广播
}

//CH node broadcast m_ADV
//全向-簇头广播
void TdmaMac::broadcastADV() {

	if (role != CH_FULL) {     //advertise when current cluster is not full
		//create a mADV pkt with CHid and CHdist
		MacFrameType frameType = M_ADV;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
		//        startTransmitting();
	}
}

//1 hop-in nodes select CH node
//全向-入簇请求
void TdmaMac::chooseCH() {
	CH_dist = std::numeric_limits<double>::infinity();    // 返回编译器允许的double类型最大�?
	CH_id = -1;                                                       // 簇头id
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mAdvPkt = msgBuf[ipkt];
		EV << "[mADV mac frame]:" << mAdvPkt->info() << endl;
		mAdvPkt->trimFront();
		//get closet cluster head id and distance, then record locally
		auto mAdvData = mAdvPkt->peekAtFront<mAdvFrame>();
		double dist = distance(mAdvData->getCH_ID());
		if (dist < CH_dist) {
			CH_dist = dist;
			CH_id = mAdvData->getCH_ID();
		}
		// 显示广播消息来自哪个节点，距离是多少
        std::cout <<"ADV received from cluster nodes["<< CH_id<<"] distance is"<< dist <<endl;
		cancelAndDelete(mAdvPkt);
	}
	// 循环结束后CH_id为距离最小的簇头id，CH_dist为对应的距离
	if (CH_id > -1) {                                          //received CH pkt
//		std::cout << "CH designed is: nodes[" << CH_id << "]." << endl;
		msgBuf.clear();                                        //clear pkt cache
		//create a mJoin pkt and send
		MacFrameType frameType = M_JOIN;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, CH_id)); //send mJoin to CH_id
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	} else {
		if (role == SENSOR) {
			EV << "[ORPHAN NODE] No ADV has been received." << endl;
		}
	}
}

//CH send mSchedule as ACK to 1 hop-in nodes
//全向-一跳应�?
void TdmaMac::createTXSched() {
	clusterN = msgBuf.size();        //cluster node nums
	//traditional LEACH strategy: CH send mSchedule msg
	std::vector<std::pair<int, double>> Distlist;
	int nodeCount = 0;
	//for each CH msgBuf
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mJoinPkt = msgBuf[ipkt];
		EV << "[mJoin mac frame]:" << mJoinPkt->info() << endl;
		mJoinPkt->trimFront();
		mJoinPkt->trimBack();

		auto mJoinData = mJoinPkt->peekAtFront<mJoinFrame>();
		double rssi = distance(mJoinData->getNodeId());
		//定义一个list容器，键值对�?nodeId-nodeDist
		std::pair<int, double> list(mJoinData->getNodeId(), rssi);
		//将list存入Distlist后进行排�?
		//only push_back nodes that is not in cluster
		Distlist.push_back(list);
		std::sort(Distlist.begin(), Distlist.end(), pairCompareInDist);

	}
	//对Distlist中的数据按照从小到大顺序输出
	for (int ilist = 0; ilist < Distlist.size(); ilist++) {
		EV << "Id: " << Distlist[ilist].first << " RSSI: " << Distlist[ilist].second << endl;
	}
	//get current super frame at first (aka.round)
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	int currentSuperFrameIndex = (currentFrameIndex / 20);
	int relativeRound = currentSuperFrameIndex % 8;  //loop every 8 super frames

	// ==================== Time calculation ====================
//	double currentTime = simTime().dbl();
//	int currentGlobalSlotIndex = (int) (currentTime / slotDuration) + 1;
//	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
//	int currentSuperFrameIndex = currentFrameIndex / superFrameNum;
//	int frameInSuperFrame = currentFrameIndex % superFrameNum;
//
//	// Determine whether it is the 00 subframe or the 10 subframe at present.
//	bool is00SubFrame = (frameInSuperFrame == 0);
//	bool is10SubFrame = (frameInSuperFrame == 10);
//
//	// If it is not an Access frame, do not execute election logic
//	if (!is00SubFrame && !is10SubFrame) {
//		return;
//	}
//
//	// Calculate total number of superframes (one complete election cycle)
//	int totalSuperFrames = (totalElectionFrames + 1) / 2;
//
//	// Calculate current relative superframe index (within election cycle)
//	int relativeSuperFrameIndex = currentSuperFrameIndex % totalSuperFrames;
//
//	// Calculate current Access frame index
//	int accessFrameIndex = relativeSuperFrameIndex * 2 + (is10SubFrame ? 1 : 0);
//
//	// Modulo total Access frames (handle boundary case: last superframe may have only 1 Access frame)
//	if (accessFrameIndex >= totalElectionFrames) {
//		accessFrameIndex = accessFrameIndex % totalElectionFrames;
//	}
	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	//round 0&1, aka superframe 1&3
	if (relativeRound == 1) {  //一跳入网情�?
		//clear clusterNodeTab
		if (Distlist.size() < 7) {
			role = CH_VACANT;
			space = Distlist.size();        //nodes num in my cluster
//			std::cout << "create a M_SCHEDULE pkt and send." << endl;
			//use broadcast to implement multicast
			const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
			MacAddress srcAddress = resolveMacAddress(nodeNameStr);
			MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

			auto mSchedulePkt = makeShared<mScheduleFrame>();
			mSchedulePkt->setFcLength(26);
			mSchedulePkt->setFc_type(M_SCHEDULE);
			mSchedulePkt->setSrc(srcAddress);
			mSchedulePkt->setDest(destBroadcast);

			mSchedulePkt->setCH_ID(nodeId);
			mSchedulePkt->setRC_ID(INVALID_ID);
			mSchedulePkt->setInspace(space);

			int itDist;
			for (itDist = 0; itDist < Distlist.size(); itDist++) {
				mSchedulePkt->setDestIds(itDist, Distlist[itDist].first);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[itDist].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
			//initialize other nodes, UINT8_MAX indicates not designed
			while (itDist < CLUSTER_SPACE) {
				mSchedulePkt->setDestIds(itDist, INVALID_ID);
				itDist++;
			}
			for (int index = 0; index < CLUSTER_SPACE; index++) {
				EV << nodeId << " send mSchedule to nodes " << (int) mSchedulePkt->getDestIds(index) << endl;
			}
			mSchedulePkt->setFrequency(nodeId);

			mSchedulePkt->setChunkLength(B(26));

			Packet *mSchedulePacket = new Packet("M_SCHEDULE", mSchedulePkt);

			auto phyHeader = makeShared<UnitDiskPhyHeader>();
			phyHeader->setChunkLength(B(4));
			phyHeader->setPayloadProtocol(&Protocol::manet);
			mSchedulePacket->insertAtFront(phyHeader);
			mSchedulePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
			mSchedulePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
			mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
			mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

			currentTxFrame = mSchedulePacket;
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;

		} else {        //CH_FULL
			role = CH_FULL;
			space = 7;
			EV << "create a M_SCHEDULE pkt and send." << endl;
			//use broadcast to implement multicast
			const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
			MacAddress srcAddress = resolveMacAddress(nodeNameStr);
			MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

			auto mSchedulePkt = makeShared<mScheduleFrame>();
			mSchedulePkt->setFcLength(26);
			mSchedulePkt->setFc_type(M_SCHEDULE);
			mSchedulePkt->setSrc(srcAddress);
			mSchedulePkt->setDest(destBroadcast);

			mSchedulePkt->setCH_ID(nodeId);
			mSchedulePkt->setRC_ID(INVALID_ID);
			mSchedulePkt->setInspace(space);

			//initialize former 7 nodes as in cluster
			for (int inode = 0; inode < 7; inode++) {
				mSchedulePkt->setDestIds(inode, Distlist[inode].first);
				//往簇头节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[inode].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
			mSchedulePkt->setFrequency(nodeId);
			mSchedulePkt->setChunkLength(B(26));

			Packet *mSchedulePacket = new Packet("M_SCHEDULE", mSchedulePkt);
			auto phyHeader = makeShared<UnitDiskPhyHeader>();
			phyHeader->setChunkLength(B(4));
			phyHeader->setPayloadProtocol(&Protocol::manet);
			mSchedulePacket->insertAtFront(phyHeader);

			mSchedulePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
			mSchedulePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
			mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
			mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

			currentTxFrame = mSchedulePacket;
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			for (int inode = 7; inode < Distlist.size(); inode++) {
				EV << "nodes[" << Distlist[inode].first << "] not in nodes[" << nodeId << "]'s cluster." << endl;
			}
			EV << "Cluster center on nodes[" << nodeId << "] is full!" << endl;

		}
		//clear cluster head's cache
		msgBuf.clear();
	}
	//round 0&1, aka superframe 1&3
	if (relativeRound == 3) {        //一跳入网第二轮情形
//	if (electionBoundary2 < accessFrameIndex && accessFrameIndex < electionBoundary4){ //change by sdh
		if (space < 7) {
			role = CH_VACANT;
			int restSpace = 7 - space;        //rest space in this cluster
			if (restSpace < Distlist.size()) {
				role = CH_FULL;
				space = 7;
				//create a mSchedule pkt and send
				//use broadcast to implement multicast
				const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
				MacAddress srcAddress = resolveMacAddress(nodeNameStr);
				MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

				auto mSchedulePkt = makeShared<mScheduleFrame>();
				mSchedulePkt->setFcLength(26);
				mSchedulePkt->setFc_type(M_SCHEDULE);
				mSchedulePkt->setSrc(srcAddress);
				mSchedulePkt->setDest(destBroadcast);

				mSchedulePkt->setCH_ID(nodeId);
				mSchedulePkt->setRC_ID(INVALID_ID);
				mSchedulePkt->setInspace(space);

				//initialize rest nodes as in cluster
				for (int iRestNode = 0; iRestNode < restSpace; iRestNode++) {
					mSchedulePkt->setDestIds(iRestNode, Distlist[iRestNode].first);
					//往簇头节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[iRestNode].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
					//                    clusterNodeTab.insert(make_pair(Distlist[iRestNode].first,true));
				}
				mSchedulePkt->setFrequency(nodeId);
				mSchedulePkt->setChunkLength(B(26));

				Packet *mSchedulePacket = new Packet("M_SCHEDULE", mSchedulePkt);
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				mSchedulePacket->insertAtFront(phyHeader);

				mSchedulePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
				mSchedulePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
				mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
				mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

				currentTxFrame = mSchedulePacket;
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
			if (restSpace > Distlist.size()) {
				space = space + Distlist.size();
				//create a mSchedule pkt and send
				//use broadcast to implement multicast
				const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
				MacAddress srcAddress = resolveMacAddress(nodeNameStr);
				MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

				auto mSchedulePkt = makeShared<mScheduleFrame>();
				mSchedulePkt->setFcLength(26);
				mSchedulePkt->setFc_type(M_SCHEDULE);
				mSchedulePkt->setSrc(srcAddress);
				mSchedulePkt->setDest(destBroadcast);

				mSchedulePkt->setCH_ID(nodeId);
				mSchedulePkt->setRC_ID(INVALID_ID);
				mSchedulePkt->setInspace(space);

				int iRestNode;
				//initialize rest nodes as in cluster
				for (iRestNode = 0; iRestNode < Distlist.size(); iRestNode++) {
					mSchedulePkt->setDestIds(iRestNode, Distlist[iRestNode].first);
					//往簇头节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[iRestNode].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
				//initialize other nodes, UINT8_MAX indicates not designed
				while (iRestNode < CLUSTER_SPACE) {
					mSchedulePkt->setDestIds(iRestNode, INVALID_ID);
					iRestNode++;
				}
				mSchedulePkt->setFrequency(nodeId);
				mSchedulePkt->setChunkLength(B(26));

				Packet *mSchedulePacket = new Packet("M_SCHEDULE", mSchedulePkt);
				auto phyHeader = makeShared<UnitDiskPhyHeader>();
				phyHeader->setChunkLength(B(4));
				phyHeader->setPayloadProtocol(&Protocol::manet);
				mSchedulePacket->insertAtFront(phyHeader);

				mSchedulePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
				mSchedulePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
				mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
				mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

				currentTxFrame = mSchedulePacket;
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
		}
		if (space == 7) {
			EV << "Cluster center on nodes[" << nodeId << "] is full!" << endl;
		}
		//clear cluster head's cache
		msgBuf.clear();
	}
	Distlist.clear();
	cModule *currNodeModule = retrieveNode(nodeId);
	char buf[1];
	sprintf(buf, "space: %d", space);
}

//in cluster broadcast
//全向-一跳广�?
void TdmaMac::broadcastIN() {
	double INADV_MAX_dist = 500;
	cTopology topo("topo");
	topo.extractByProperty("networkNode");
	//一跳入网节点更新簇内节点个�?已在收到mSchedule包时进行了处�?
	EV << "I'm in cluster!" << endl;
	EV << "My CH id is " << CH_id << ", " << space << " nodes in my cluster!" << endl;
	//create a mInAdv pkt and send
	MacFrameType frameType = M_IN_ADV;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}

//2 hop-in nodes select relay node
//全向-二跳中继请求
void TdmaMac::chooseRELAY() {
	//    throw cRuntimeError("TdmaMac: check here!");
	RELAY_id = -1;
	int RELAY_space;
	std::vector<std::pair<int, int>> IdSpace;    //record relay_id & relay_space
	//screen relay nodes by space
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mInAdvPkt = msgBuf[ipkt];
		EV << "[mInAdv mac frame]:" << mInAdvPkt->info() << endl;
		mInAdvPkt->trimFront();
		mInAdvPkt->trimBack();

		auto mInAdvData = mInAdvPkt->peekAtFront<mInAdvFrame>();

		RELAY_id = mInAdvData->getCurrNodeId();
		double dist = distance(RELAY_id);
		RELAY_space = mInAdvData->getInspace();
		EV << "INADV received from " << RELAY_id << ", distance is " << dist << ", num. in cluster is" << RELAY_space << endl;

		if (RELAY_space < 7) {    //筛选中继节点，将未满簇的节点id和簇内节点个数存起来
			std::pair<int, int> is(mInAdvData->getCurrNodeId(), mInAdvData->getInspace());
			IdSpace.push_back(is);
		}
		cancelAndDelete(mInAdvPkt);
	}
	//screen relay nodes by dist
	std::vector<std::pair<int, double>> Iddist;    //record relay_id & dist
	for (int inode = 0; inode < IdSpace.size(); inode++) {
		double dist = distance(IdSpace[inode].first);
		std::pair<int, double> dd(IdSpace[inode].first, dist);
		Iddist.push_back(dd);
		EV << "alternative relay_id is " << Iddist[inode].first << ", distance is " << Iddist[inode].second << endl;
	}
	std::sort(Iddist.begin(), Iddist.end(), pairCompareInDist);   //sort by dist
	if (IdSpace.size() != 0) {  //select the closet and vacant cluster for relay
		RELAY_id = Iddist[0].first;
		EV << "RELAY designed is " << RELAY_id << endl;
		msgBuf.clear();    //clear mInAdv cache

		//create a mForRelay pkt and send(unicast)
		MacFrameType frameType = M_FOR_RELAY;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, RELAY_id));
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	} else {
		if (role == SENSOR) {    //still no relay and CH
			EV << "No Relay has been chosen." << endl;
			//            throw cRuntimeError("TdmaMac: No Relay has been chosen.");
		}
	}

	IdSpace.clear();
	Iddist.clear();
}

//relay node send mRelay to CH
//全向-一跳中继上�?
void TdmaMac::RELAYtoCH() {
	std::vector<std::pair<int, double>> ForRelay;
//    if (cmessage->getId() == 120805)
//    	EV << "break here." << endl;

	//send received relay to CH
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mForRelayPkt = msgBuf[ipkt];
		mForRelayPkt->trimFront();
//		std::cout << "RELAYtoCH() 1" << endl;
		mForRelayPkt->trimBack();
		std::cout << "[mForRelay mac frame]:" << mForRelayPkt->info() << endl;
		auto mForRelayData = mForRelayPkt->peekAtFront<mForRelayFrame>();
//		std::cout << "RELAYtoCH() 2" << endl;
		double dist = distance(mForRelayData->getNodeId());
//		std::cout << "RELAYtoCH() 3" << endl;

		//define a forre pair containing relay:nodeId-nodeDist
		std::pair<int, double> forre(mForRelayData->getNodeId(), dist);
		ForRelay.push_back(forre);
		std::sort(ForRelay.begin(), ForRelay.end(), pairCompareInDist);
	}
	//create a mRelay pkt and send to CH
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	const char *destNameStr = ("nodes" + std::to_string(CH_id)).c_str();
	MacAddress destAddress = resolveMacAddress(destNameStr);
	std::cout << "RELAYtoCH() after for" << endl;
	auto mRelayPkt = makeShared<mRelayFrame>();
	mRelayPkt->setFcLength(320);
	mRelayPkt->setFc_type(M_RELAY);
	mRelayPkt->setSrc(srcAddress);
	mRelayPkt->setDest(destAddress);
	mRelayPkt->setRelayIdSize(nodeNum);
	mRelayPkt->setRelayDistSize(nodeNum);

	mRelayPkt->setNodeId(nodeId);
	if (CH_id != -1) {
		mRelayPkt->setDist(distance(CH_id));
	} else {
		mRelayPkt->setDist(0);
	}

	int ipair;
	for (ipair = 0; ipair < ForRelay.size(); ipair++) {
		std::cout << "Relay request from " << ForRelay[ipair].first << ", distance is " << ForRelay[ipair].second << endl;
		mRelayPkt->setForRelayId(ipair, ForRelay[ipair].first);
		mRelayPkt->setForRelayDist(ipair, ForRelay[ipair].second);
	}
	while (ipair < nodeNum) {    //init other nodes
		mRelayPkt->setForRelayId(ipair, INVALID_ID);
		mRelayPkt->setForRelayDist(ipair, UINT16_MAX);
		ipair++;
	}

	mRelayPkt->setChunkLength(B(320));

	msgBuf.clear();
	mRelayPkt->enableImplicitChunkSerialization = true;
	Packet *mRelayPacket = new Packet("M_RELAY", mRelayPkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	mRelayPacket->insertAtFront(phyHeader);

	mRelayPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	mRelayPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	mRelayPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	mRelayPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destAddress);

	currentTxFrame = mRelayPacket;
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;

	ForRelay.clear();
}

//CH node send mRReply to relay nodes
//全向-簇头回应一跳中�?
void TdmaMac::CHtoRELAY() {
	std::vector<std::pair<int, int>> TransRelay;
	int nodeCount = 0;
	//send received relay to CH nodes
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRelayPkt = msgBuf[ipkt];
		EV << "[mRelay mac frame]:" << mRelayPkt->info() << endl;
		mRelayPkt->trimFront();
		mRelayPkt->trimBack();

		auto mRelayData = mRelayPkt->peekAtFront<mRelayFrame>();
		for (int iRelayNode = 0; iRelayNode < mRelayData->getForRelayIdArraySize(); iRelayNode++) {
			if (mRelayData->getForRelayId(iRelayNode) != INVALID_ID) { //valid nodeId
				std::pair<int, int> transre(mRelayData->getNodeId(), mRelayData->getForRelayId(iRelayNode));
				//do not push in mRelay from already existed nodes
				TransRelay.push_back(transre);
			} else {
				break;
			}
		}
	}
	std::sort(TransRelay.begin(), TransRelay.end(), pairCompareId); //sort by forRelayId
	for (int ipair = 0; ipair < TransRelay.size(); ipair++) {
		EV << TransRelay[ipair].first << " received a relay request from " << TransRelay[ipair].second << endl;
	}

	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	if (role != CH_FULL) {
		int restSpace = 7 - space;
		//restSpace is enough for designing to 2-hop in nodes
		if (restSpace >= TransRelay.size()) {    //剩余空间数大于收到请求数
			space = space + TransRelay.size();    //update CH space
					//create a mRReply pkt and send to relay nodes
			const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
			MacAddress srcAddress = resolveMacAddress(nodeNameStr);
			MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

			auto mRReplyPkt = makeShared<mRReplyFrame>();
			mRReplyPkt->setFcLength(31);
			mRReplyPkt->setFc_type(M_RREPLY);
			mRReplyPkt->setSrc(srcAddress);
			mRReplyPkt->setDest(destBroadcast);

			mRReplyPkt->setClusterId(nodeId);

			int ifrnode;
			for (ifrnode = 0; ifrnode < TransRelay.size(); ifrnode++) {
				mRReplyClause mRReplyContent = mRReplyClause();
				mRReplyContent.setRid(TransRelay[ifrnode].first);
				mRReplyContent.setFrid(TransRelay[ifrnode].second);
				mRReplyPkt->setReplyContent(ifrnode, mRReplyContent);

				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = TransRelay[ifrnode].second;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = false;
				currCount++;
			}
			while (ifrnode < CLUSTER_SPACE) {
				mRReplyClause mRReplyContent = mRReplyClause();
				mRReplyContent.setRid(INVALID_ID);
				mRReplyContent.setFrid(INVALID_ID);
				mRReplyPkt->setReplyContent(ifrnode, mRReplyContent);
				ifrnode++;
			}
			mRReplyPkt->setFrequency(nodeId);
			mRReplyPkt->setChunkLength(B(31));
			mRReplyPkt->enableImplicitChunkSerialization = true;
			Packet *mRReplyPacket = new Packet("M_RREPLY", mRReplyPkt);
			auto phyHeader = makeShared<UnitDiskPhyHeader>();
			phyHeader->setChunkLength(B(4));
			phyHeader->setPayloadProtocol(&Protocol::manet);
			mRReplyPacket->insertAtFront(phyHeader);
			mRReplyPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
			mRReplyPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
			mRReplyPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
			mRReplyPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

			currentTxFrame = mRReplyPacket;
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
		if (restSpace < TransRelay.size()) {            //剩余空间数小于收到的请求�?
			role = CH_FULL;
			space = 7;
			const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
			MacAddress srcAddress = resolveMacAddress(nodeNameStr);
			MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

			auto mRReplyPkt = makeShared<mRReplyFrame>();
			mRReplyPkt->setFcLength(31);
			mRReplyPkt->setFc_type(M_RREPLY);
			mRReplyPkt->setSrc(srcAddress);
			mRReplyPkt->setDest(destBroadcast);

			mRReplyPkt->setClusterId(nodeId);

			int ifrnode;
			for (ifrnode = 0; ifrnode < restSpace; ifrnode++) {
				mRReplyClause mRReplyContent = mRReplyClause();
				mRReplyContent.setRid(TransRelay[ifrnode].first);
				mRReplyContent.setFrid(TransRelay[ifrnode].second);
				mRReplyPkt->setReplyContent(ifrnode, mRReplyContent);

				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = TransRelay[ifrnode].second;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = false;
				currCount++;
			}
			while (ifrnode < CLUSTER_SPACE) {
				mRReplyClause mRReplyContent = mRReplyClause();
				mRReplyContent.setRid(INVALID_ID);
				mRReplyContent.setFrid(INVALID_ID);
				mRReplyPkt->setReplyContent(ifrnode, mRReplyContent);
				ifrnode++;
			}
			mRReplyPkt->setFrequency(nodeId);
			mRReplyPkt->setChunkLength(B(31));
			mRReplyPkt->enableImplicitChunkSerialization = true;
			Packet *mRReplyPacket = new Packet("M_RREPLY", mRReplyPkt);
			auto phyHeader = makeShared<UnitDiskPhyHeader>();
			phyHeader->setChunkLength(B(4));
			phyHeader->setPayloadProtocol(&Protocol::manet);
			mRReplyPacket->insertAtFront(phyHeader);
			mRReplyPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
			mRReplyPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
			mRReplyPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
			mRReplyPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

			currentTxFrame = mRReplyPacket;
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	} else {
		EV << "My cluster is full!" << endl;
	}
	cModule *currNodeModule = retrieveNode(nodeId);
	char buf[1];
	sprintf(buf, "space: %d", space);
	msgBuf.clear();
	TransRelay.clear();
}
//全向-一跳中继回�?
void TdmaMac::RelayCreateTXSched() {
	std::vector<std::pair<int, int>> Distlist;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRReplyPkt = msgBuf[ipkt];
		EV << "[mRReply mac frame]:" << mRReplyPkt->info() << endl;
		mRReplyPkt->trimFront();
		mRReplyPkt->trimBack();

		auto mRReplyData = mRReplyPkt->peekAtFront<mRReplyFrame>();
		//push_back all that r_relay to me from CH
		for (int ipair = 0; ipair < mRReplyData->getReplyContentArraySize(); ipair++) {
			if (nodeId == mRReplyData->getReplyContent(ipair).getRid()) {
				//pair: froRelay-id & CH-id
				std::pair<int, int> list(mRReplyData->getReplyContent(ipair).getFrid(), mRReplyData->getClusterId());
				Distlist.push_back(list);
			}
		}

		//create a mSchedule pkt and send
		const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
		MacAddress srcAddress = resolveMacAddress(nodeNameStr);
		MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

		auto mSchedulePkt = makeShared<mScheduleFrame>();
		mSchedulePkt->setFcLength(26);
		mSchedulePkt->setFc_type(M_SCHEDULE);
		mSchedulePkt->setSrc(srcAddress);
		mSchedulePkt->setDest(destBroadcast);

		mSchedulePkt->setCH_ID(nodeId);            //给簇头发数据指示，对于二跳节点而言其簇头为中继节点
		mSchedulePkt->setRC_ID(CH_id);            //real-final CH nodeId
		mSchedulePkt->setInspace(space);

		int ilist;
		for (ilist = 0; ilist < Distlist.size(); ilist++) {
			mSchedulePkt->setDestIds(ilist, Distlist[ilist].first);
		}
		while (ilist < CLUSTER_SPACE) {
			mSchedulePkt->setDestIds(ilist, INVALID_ID);
			ilist++;
		}
		for (int index = 0; index < CLUSTER_SPACE; index++) {
			EV << nodeId << " send mSchedule to nodes " << (int) mSchedulePkt->getDestIds(index) << endl;
		}
		mSchedulePkt->setFrequency(CH_id);
		mSchedulePkt->setChunkLength(B(26));

		Packet *mSchedulePacket = new Packet("M_SCHEDULE", mSchedulePkt);
		auto phyHeader = makeShared<UnitDiskPhyHeader>();
		phyHeader->setChunkLength(B(4));
		phyHeader->setPayloadProtocol(&Protocol::manet);
		mSchedulePacket->insertAtFront(phyHeader);
		mSchedulePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
		mSchedulePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
		mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
		mSchedulePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

		currentTxFrame = mSchedulePacket;
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;

	}
	msgBuf.clear();
}
//全向-入网重置
void TdmaMac::reset() {
	cModule *currNodeModule = retrieveNode(nodeId);
	currNodeModule->getDisplayString().removeTag("i2");
	if (nodeId >= 0 && nodeId < clusterNum) {
		role = CH;
	} else {
		if (nodeId == interfereId[0] || nodeId == interfereId[1]) {
			role = DEAD;
		} else {
			role = SENSOR;
		}
	}
	retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s, white");

	msgBuf.clear();                                   // 清除缓存
	CH_id = -1;                                       // 簇头id
	RELAY_id = -1;
	clusterN = 0;                                     // 簇内节点个数
	space = 0;
	initNodeListForAccessing(); //完成拷贝后，清空簇内节点�?
}

//whether it's a cluster head or not (when numNodes=100)
//ATTENTION:NEEDS FIXING!
bool TdmaMac::isClusterHead(int currNodeId) {
	if (currNodeId >= 0 && currNodeId < clusterNum) {
		return true;
	}
	return false;
}

/**
 * version 2: directed clustering 2021-12-23 by xjtutzh
 */
int TdmaMac::computeAzimuth(int destNodeId) {
	cModule *currentSensor = retrieveNode(nodeId);
	double currentX = atof(currentSensor->getDisplayString().getTagArg("p", 0));
	double currentY = atof(currentSensor->getDisplayString().getTagArg("p", 1));
	cModule *destSensor = retrieveNode(destNodeId);
	double destPosX = atof(destSensor->getDisplayString().getTagArg("p", 0));
	double destPosY = atof(destSensor->getDisplayString().getTagArg("p", 1));

	double dx = currentX - destPosX;
	double dy = currentY - destPosY;
	float angle;
	//分象限讨�?
	if (dx > 0 && dy < 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
	}
	if (dx > 0 && dy > 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 180 - angle;
	}
	if (dx < 0 && dy > 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 180 + angle;
	}
	if (dx < 0 && dy < 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 360 - angle;
	}
	int start = 0;
	int end = start + 10;
	EV << "angle: " << angle << "/n";
	int level = ceil(angle / 10);
	return level;
}

//directed clustering progress
//定向-入网
void TdmaMac::roundStart() {
	//get superframe and check if 00 or 10
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int currentSuperFrameIndex = currentFrameIndex / 20;
	EV << "current frame:" << currentFrameIndex % 20 << endl;
	EV << "current slot index:" << currentSlotIndex << endl;
	EV << "[access schedule msg]: current super frame index:" << currentSuperFrameIndex << endl;
	int relativeRound = currentSuperFrameIndex % 23; //loop every 23 super frames
	EV << "[access schedule msg]: current relative round:" << relativeRound << endl;

	//0~6超帧，共�?个超帧，用于完成一跳入网工�?
	if (relativeRound == 0) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超帧的00帧，簇头0发入网广�?
			if (nodeId == 0) {
				role = CH_VACANT;
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,red");
				//                throw cRuntimeError("TdmaMac:stop here and check");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
				//                dispStr.parse("i=misc/j20s1_s,red");
			}
		} else { //�?个超帧的10帧，簇头1发入网广�?
			if (nodeId == 1) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,green");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 1) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?超帧�?0帧，簇头2发入网广�?
			if (nodeId == 2) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,yellow");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		} else { //�?超帧�?0帧，簇头3发入网广�?
			if (nodeId == 3) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,blue");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		}
	} else if (relativeRound == 2) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?超帧�?0帧，簇头4发入网广�?
			if (nodeId == 4) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,magenta");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (role == SENSOR) {
				EV << "---------------------" << nodeId << "---------------------" << endl;
				chooseCHDirected();
				if (CH_id != -1) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = ((currentFrameIndex + 1) * frameLength + 48) * slotDuration;
					scheduleAt(nextUpdatePicSlot, updateNodeToCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 3) { //�?个超�?簇头回应一跳入簇请�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧簇头回应一跳请�?
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		} else { //�?个超�?0帧簇头广�?
			if (nodeId == 0) {
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,red");

				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}

	} else if (relativeRound == 4) { //�?个超帧，分给簇头1�?
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 1) {
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,green");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 2) {
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,yellow");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 5) { //�?个超帧，分给簇头3�?
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 3) {
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,blue");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 4) {
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,magenta");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 6) { //�?个超帧，00帧分给普通节点，10帧分给簇头节�?
		if ((currentFrameIndex % 20) < 10) { //�?个超帧，00帧分给普通节点，10帧分给簇头节�?
			if (role == SENSOR) {
				chooseCHDirected();
				if (CH_id != -1) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = ((currentFrameIndex + 1) * frameLength + 48) * slotDuration;
					scheduleAt(nextUpdatePicSlot, updateNodeToCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { //�?个超帧，10帧分给簇头节�?
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		}
	}

	//7~22超帧用于两跳入网
	//7~15超帧处理，依次分配给5�?~21�?2
	else if (relativeRound >= 7 && relativeRound <= 15) {
		int currNode = (relativeRound - 7) * 2 + 5;
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == currNode) {
				if (role == IN_CLUSTER) {
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "-------------------------" << endl;
					EV << "I'm sensor!" << endl;
				}
			}
		} else {    //�?个超�?0帧，节点6发簇内广�?
			if (nodeId == currNode + 1) {
				if (role == IN_CLUSTER) {
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "-------------------------" << endl;
					EV << "I'm sensor!" << endl;
				}
			}
		}
	} else if (relativeRound == 16) {    //16超帧00帧分给节�?3,10帧分给普通节点发送两跳入簇请�?
		if ((currentFrameIndex % 20) < 10) {
			int currNode = (relativeRound - 7) * 2 + 5;
			if (nodeId == currNode) {
				if (role == IN_CLUSTER) {
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "-------------------------" << endl;
					EV << "I'm sensor!" << endl;
				}
			}
		} else {
			EV << "my nodeId is :" << nodeId << " and my msgBuf size is: " << msgBuf.size() << endl;
			if (role == SENSOR && msgBuf.size() > 0) {
				chooseRELAYDirected();
			}
		}
	} else if (relativeRound == 17) {    //17超帧�?0帧分给普通节�?~12,10帧分给普通节�?3~20
		if ((currentFrameIndex % 20) < 10) {    //17超帧�?0帧分给普通节�?~12
			if (nodeId >= 5 && nodeId <= 12) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //10帧分给普通节�?3~20
			if (nodeId >= 13 && nodeId <= 20) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 18) {    //18超帧�?0帧分给普通节�?1~23,10帧分给簇头节�?
		if ((currentFrameIndex % 20) < 10) {    //18超帧�?0帧分给普通节�?1~23
			if (nodeId >= 21 && nodeId <= 23) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //10帧分给簇头节�?
			if (nodeId == 0) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 19) {    //19超帧�?0帧�?0帧分给簇头节�?�?
		if ((currentFrameIndex % 20) < 10) {    //19超帧�?0帧簇头节�?
			if (nodeId == 1) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //19超帧�?0帧分给簇头节�?
			if (nodeId == 2) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 20) {    //20超帧�?0帧�?0帧分给簇头节�?�?
		if ((currentFrameIndex % 20) < 10) {    //20超帧�?0帧分给簇头节�?
			if (nodeId == 3) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //20超帧�?0帧分给簇头节�?
			if (nodeId == 4) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 21) {    //21超帧�?0帧分给普通节�?~12�?0帧分给普通节�?3~20
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 5 && nodeId <= 12) {
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 13 && nodeId <= 20) {
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 22) { //22超帧�?0帧分给普通节�?1~23�?0帧可以不分、当前用于reset();
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 21 && nodeId <= 23) {
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	}

}

//directed clustering progress
//定向-入网  13个簇头 87个普通节点
void TdmaMac::roundStart100() {
	//get superframe and check if 00 or 10
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int currentSuperFrameIndex = currentFrameIndex / 20;
	EV << "current frame:" << currentFrameIndex % 20 << endl;
	EV << "current slot index:" << currentSlotIndex << endl;
	EV << "[access schedule msg]: current super frame index:" << currentSuperFrameIndex << endl;
	int relativeRound = currentSuperFrameIndex % 80; //loop every 23 super frames
	EV << "[access schedule msg]: current relative round:" << relativeRound << endl;

	//0~6超帧，共计7个超帧，用于完成一跳入网工作
	if (relativeRound == 0) { //第0个超帧
		if ((currentFrameIndex % 20) < 10) { //第0个超帧的00帧，簇头0发入网广播
			if (nodeId == 0) {
				role = CH_VACANT;
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,red");
				//                throw cRuntimeError("TdmaMac:stop here and check");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
				//                dispStr.parse("i=misc/j20s1_s,red");
			}
		} else { //第0个超帧的10帧，簇头1发入网广播
			if (nodeId == 1) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,green");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 1) { //第1个超帧
		if ((currentFrameIndex % 20) < 10) { //第1超帧的00帧，簇头2发入网广播
			if (nodeId == 2) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,yellow");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		} else { //第1超帧的00帧，簇头3发入网广播
			if (nodeId == 3) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,blue");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		}
	} else if (relativeRound == 2) { //第2个超帧
		if ((currentFrameIndex % 20) < 10) { //第2超帧的00帧，簇头4发入网广播
			if (nodeId == 4) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,magenta");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { // 第2个超帧的10帧，簇头5发入网广播
			if (nodeId == 5) {
				role = 	CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,orange");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 3) { //第3个超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 6) {	// 第3个超帧的00帧，簇头6发入网广播
				role = 	CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,cyan");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 7) { // 第3个超帧的10帧，簇头7发入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,gold");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 4) { //第4个超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 8) { // 第4个超帧的00帧，簇头8发送入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,maroon");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 9) { // 第4个超帧的10帧，簇头9发送入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,navy");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 5) { //第5个超帧
		if ((currentFrameIndex % 20) < 10) { // 第5个超帧的00帧，簇头10发入网广播
			if (nodeId == 10) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,brown");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 11) { // 第5个超帧的10帧，簇头11发入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,pink");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 6) { //第6个超帧
		if ((currentFrameIndex % 20) < 10) { //第6个超帧的00帧，簇头12发入网广播
			if (nodeId == 12) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,black");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { //第6个超帧的10帧 普通节点选择簇头
			if (role == SENSOR){
				EV << "---------------------" << nodeId << "---------------------" << endl;
				chooseCHDirected();
			}
		}
	}
	else if (relativeRound == 7) { // 第7个超帧
		if ((currentFrameIndex % 20) < 10) { // 第7个超帧的00帧，普通节点选择簇头
			if (role == SENSOR)
				EV << "---------------------" << nodeId << "---------------------" << endl;
				chooseCHDirected();
		} else { // 第7个超帧的10帧，簇头回应一跳入簇请求。（0-4节点）
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		}
	}
	else if (relativeRound == 8) { // 第8个超帧
		if ((currentFrameIndex % 20) < 10) { // 第8个超帧的00帧，簇头节点回应一跳入簇请求 （5-9节点）
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		} else { // 第8个超帧的10帧，簇头节点回应一跳入簇请求（10-12节点）
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		}
	}
	//-----------------第二轮一跳入网---------------------
	else if (relativeRound == 9) { //第9个超帧
		if ((currentFrameIndex % 20) < 10) { //第9个超帧的00帧，簇头0发入网广播
			if (nodeId == 0) {
				role = CH_VACANT;
				broadcastADVDirected();
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,red");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
				//                dispStr.parse("i=misc/j20s1_s,red");
			}
		} else { //第9个超帧的10帧，簇头1发入网广播
			if (nodeId == 1) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,green");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 10) { //第10个超帧
		if ((currentFrameIndex % 20) < 10) { //第10超帧的00帧，簇头2发入网广播
			if (nodeId == 2) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,yellow");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		} else { //第10超帧的00帧，簇头3发入网广播
			if (nodeId == 3) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,blue");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}

			}
		}
	} else if (relativeRound == 11) { //第11个超帧
		if ((currentFrameIndex % 20) < 10) { //第11超帧的00帧，簇头4发入网广播
			if (nodeId == 4) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,magenta");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { // 第11个超帧的10帧，簇头5发入网广播
			if (nodeId == 5) {
				role = 	CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,orange");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 12) { //第12个超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 6) {	// 第12个超帧的00帧，簇头6发入网广播
				role = 	CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,cyan");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 7) { // 第12个超帧的10帧，簇头7发入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,gold");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 13) { //第13个超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 8) { // 第13个超帧的00帧，簇头8发送入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,maroon");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 9) { // 第13个超帧的10帧，簇头9发送入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,navy");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 14) { //第14个超帧
		if ((currentFrameIndex % 20) < 10) { // 第14个超帧的00帧，簇头10发入网广播
			if (nodeId == 10) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,brown");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else {
			if (nodeId == 11) { // 第14个超帧的10帧，簇头11发入网广播
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,pink");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		}
	} else if (relativeRound == 15) { //第15个超帧
		if ((currentFrameIndex % 20) < 10) { //第15个超帧的00帧，簇头12发入网广播
			if (nodeId == 12) {
				role = CH_VACANT;
				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				dispStr.updateWith("i=misc/beam1_s,black");
				broadcastADVDirected();
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { //第15个超帧的10帧 普通节点选择簇头
			if (role == SENSOR){
				EV << "---------------------" << nodeId << "---------------------" << endl;
				chooseCHDirected();
			}
		}
	}
	else if (relativeRound == 16) { // 第16个超帧
		if ((currentFrameIndex % 20) < 10) { // 第16个超帧的00帧，普通节点选择簇头
			if (role == SENSOR)
				EV << "---------------------" << nodeId << "---------------------" << endl;
				chooseCHDirected();
		} else { // 第16个超帧的10帧，簇头回应一跳入簇请求。
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		}
	}
	else if (relativeRound == 17) { // 第17个超帧
		if ((currentFrameIndex % 20) < 10) { // 第17个超帧的00帧，簇头节点回应一跳入簇请求
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		} else { // 第17个超帧的10帧，簇头节点回应一跳入簇请求
			if (role == CH_VACANT) {
				int relRound = relativeRound;
				OnehopResponse100(relRound);
			}
			if (role == CH_FULL) {
				EV << "My cluster is Full!" << endl;
			}
			if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
				simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
				scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
			}
		}
	}

	//18~60超帧用于两跳入网
	//18~60超帧处理，依次分配给13、14~97、98
	else if (relativeRound >= 18 && relativeRound <= 60) {
		int currNode = (relativeRound - 18) * 2 + 13;
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == currNode) { // 第18个超帧00帧，节点currNode发簇内广播
				if (role == IN_CLUSTER) { // currNode
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "-------------------------" << endl;
					EV << "I'm sensor!" << endl;
				}
			}
		} else {    //第18个超帧10帧，节点currNode+1发簇内广播
			if (nodeId == currNode + 1) {
				if (role == IN_CLUSTER) {
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "-------------------------" << endl;
					EV << "I'm sensor!" << endl;
				}
			}
		}
	} else if (relativeRound == 61) {    //第61超帧00帧分给节点99,10帧分给普通节点发送两跳入簇请求
		if ((currentFrameIndex % 20) < 10) {
			int currNode = (relativeRound - 18) * 2 + 13;
			if (nodeId == currNode) {
				if (role == IN_CLUSTER) {
					broadcastINDirected();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) {    //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updatePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << endl;
					EV << "I'm IN Cluster!" << endl;
				}
				if (role == SENSOR) {
					EV << "------------I'm sensor!-------------" << endl;
				}
			}
		} else {
			EV << "my nodeId is :" << nodeId << " and my msgBuf size is: " << msgBuf.size() << endl;
			if (role == SENSOR && msgBuf.size() > 0) {
				chooseRELAYDirected();
			}
		}
	} else if (relativeRound == 62) {    //第62超帧
		if ((currentFrameIndex % 20) < 10) {    //第62超帧的00帧，普通节点发送两跳入簇请求
			EV << "my nodeId is :" << nodeId << " and my msgBuf size is: " << msgBuf.size() << endl;
			if (role == SENSOR && msgBuf.size() > 0) {
				chooseRELAYDirected();
			}
		} else {    //10帧分给普通节点13~20，转发两跳请求
			if (nodeId >= 13 && nodeId <= 20) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 63) {    //第63超帧的00帧，普通节点（21-28）转发两跳请求
		if ((currentFrameIndex % 20) < 10) {    //第63超帧的00帧，普通节点（21-28）转发两跳请求
			if (nodeId >= 21 && nodeId <= 28) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //第63超帧的00帧，普通节点（29-36）转发两跳请求
			if (nodeId >= 29 && nodeId <= 36) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 64) {    //第64超帧
		if ((currentFrameIndex % 20) < 10) {    //第64超帧的00帧，普通节点（37-44）转发两跳请求
			if (nodeId >= 37 && nodeId <= 44) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //第64超帧的10帧，普通节点（45-52）转发两跳请求
			if (nodeId >= 45 && nodeId <= 52) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 65) {    //第65超帧
		if ((currentFrameIndex % 20) < 10) {    //第65超帧的00帧，普通节点（53-60）转发两跳请求
			if (nodeId >= 53 && nodeId <= 60) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {    //第65超帧的10帧，普通节点（61-68）转发两跳请求
			if (nodeId >= 61 && nodeId <= 68) {
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 66) {    //第66超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 69 && nodeId <= 76) { //第66超帧的10帧，普通节点（69-76）转发两跳请求
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 77 && nodeId <= 84) { //第66超帧的10帧，普通节点（77-84）转发两跳请求
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 67) { //第67超帧
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 85 && nodeId <= 92) { //第67超帧的10帧，普通节点（85-92）转发两跳请求
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 93 && nodeId <= 99) { // 第67超帧的10帧，普通节点（93-99）转发两跳请求
				if (msgBuf.size() > 0) {
					RELAYtoCHDirected();
				} else {
					EV << "No Two-hop request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 68) { // 第68超帧
		if ((currentFrameIndex % 20) < 10) { // 第68超帧00帧，分给簇头节点0
			if (nodeId == 0) {
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 1) {	// 第68超帧10帧，分给簇头节点1
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 69) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 2) { // 第69超帧的00帧，分给簇头2
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 3) { // 第69超帧的00帧，分给簇头3
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 70) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 4) { // 第70超帧的00帧，分给簇头4
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 5) { // 第70超帧的00帧，分给簇头5
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 71) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 6) { // 第71超帧的00帧，分给簇头2
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 7) { // 第71超帧的00帧，分给簇头3
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 72) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 8) { // 第72超帧的00帧，分给簇头8
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 9) { // 第72超帧的00帧，分给簇头9
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 73) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 10) { // 第73超帧的00帧，分给簇头10
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId == 11) { // 第69超帧的00帧，分给簇头11
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 74) {
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId == 12) { // 第74超帧的00帧，分给簇头12
				if (msgBuf.size() > 0) {
					CHtoREALYDirected();
				} else {
					EV << "No forwarding relay request was received! " << endl;
				}
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 13 && nodeId <= 20) { // 第74超帧的10帧，分给普通节点13-20
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 75){
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 21 && nodeId <= 28) { // 第75超帧的10帧，分给普通节点21-28
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 29 && nodeId <= 36) { // 第74超帧的10帧，分给普通节点29-36
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 76){
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 37 && nodeId <= 44) { // 第76超帧的10帧，分给普通节点37-44
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 45 && nodeId <= 52) { // 第76超帧的10帧，分给普通节点45-52
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 77){
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 53 && nodeId <= 60) { // 第77超帧的10帧，分给普通节点53-60
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 61 && nodeId <= 68) { // 第77超帧的10帧，分给普通节点61-68
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 78){
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 69 && nodeId <= 76) { // 第78超帧的10帧，分给普通节点69-76
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 77 && nodeId <= 84) { // 第78超帧的10帧，分给普通节点77-84
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 79){
		if ((currentFrameIndex % 20) < 10) {
			if (nodeId >= 85 && nodeId <= 92) { // 第79超帧的10帧，分给普通节点85-92
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else {
			if (nodeId >= 93 && nodeId <= 99) { // 第79超帧的10帧，分给普通节点93-99
				TwohopResponse();
				if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续发
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	}
}

//簇头发送入网通知，切36次发�?
void TdmaMac::broadcastADVDirected() {
	//create a mADV_D pkt
	MacFrameType frameType = M_ADV_D;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}
//定向入网-一跳请�?
void TdmaMac::chooseCHDirected() {
	CH_id = -1;
	std::vector<std::pair<int, double>> CHvacant;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mAdvDirectedPkt = msgBuf[ipkt];
		EV << "mAdvD mac frame:" << mAdvDirectedPkt->info() << endl;
		mAdvDirectedPkt->trimFront();
		mAdvDirectedPkt->trimBack();

		auto mAdvDirectedData = mAdvDirectedPkt->peekAtFront<mAdvertisementDirected>();
		double dist = distance(mAdvDirectedData->getNodeId());
		EV << "mAdvD received from: " << mAdvDirectedData->getNodeId() << " |distance: " << dist << " | " << mAdvDirectedData->getInspace()
					<< " nodes in this cluster." << endl;
		if (mAdvDirectedData->getInspace() < 7) {
			std::pair<int, double> chv(mAdvDirectedData->getNodeId(), dist);
			CHvacant.push_back(chv);
		}
		std::sort(CHvacant.begin(), CHvacant.end(), pairCompareInDist);
		for (int ipair = 0; ipair < CHvacant.size(); ipair++) {
			EV << "alternative CH_id is " << CHvacant[ipair].first << " | distance is " << CHvacant[ipair].second << endl;
		}
		cancelAndDelete(mAdvDirectedPkt);

	}
	if (CHvacant.size() > 0) {
		CH_id = CHvacant[0].first;
		CH_dist = CHvacant[0].second;
	}
	if (CH_id > -1) {
		msgBuf.clear();

		MacFrameType frameType = M_JOIN_D;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, CH_id)); //send mJoinD to CH_id
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	} else {
		EV << "No optional cluster heads. /n";
	}
}

//簇头回应一跳请求，第一个时隙产生所有包并存入队列，后续进行读取即可  13个簇头
void TdmaMac::OnehopResponse(int relRound) {
	clusterN = msgBuf.size();    //cluster node nums
	//traditional LEACH strategy: CH send mSchedule msg
	std::vector<std::pair<int, double>> Distlist;
	//for each CH msgBuf
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mJoinDirectedPkt = msgBuf[ipkt];
		EV << "[mJoinD mac frame]:" << mJoinDirectedPkt->info() << endl;
		mJoinDirectedPkt->trimFront();
		mJoinDirectedPkt->trimBack();

		auto mJoinDirectedData = mJoinDirectedPkt->peekAtFront<mJoinDirected>();
		double rssi = distance(mJoinDirectedData->getNodeId());
		//定义一个list容器，键值对�?nodeId-nodeDist
		std::pair<int, double> list(mJoinDirectedData->getNodeId(), rssi);
		//将list存入Distlist后进行排�?
		Distlist.push_back(list);
		std::sort(Distlist.begin(), Distlist.end(), pairCompareInDist);
	}
	for (int ilist = 0; ilist < Distlist.size(); ilist++) {
		EV << "Id: " << Distlist[ilist].first << " | RSSI: " << Distlist[ilist].second << "/n";
	}
	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	if (relRound == 3) {    //第一跳一轮入�?
		if (Distlist.size() < 7) {
			role = CH_VACANT;
			space = Distlist.size();
			//产生mScheduleD放入队列中，并取其中一个进行发送，后续的包由后续时隙发�?
			for (int ipair = 0; ipair < Distlist.size(); ipair++) {
				MacFrameType frameType = M_SCHEDULE_D;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[ipair].first));
				accessQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[ipair].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
		} else {
			role = CH_FULL;
			space = 7;
			for (int h = 0; h < 7; h++) {
				MacFrameType frameType = M_SCHEDULE_D;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[h].first));
				accessQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[h].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
			for (int h = 7; h < Distlist.size(); h++) {
				EV << "node[" << Distlist[h].first << "] not in " << nodeId << " cluster" << "/n";
			}
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessQueue.isEmpty()) {    //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	} else if (relRound == 6) {
		if (space < 7) {
			role = CH_VACANT;
			int sr = 7 - space;    //rest space
			if (sr < Distlist.size()) {    //剩余空间小于请求个数
				role = CH_FULL;
				space = 7;
				for (int m = 0; m < sr; m++) {
					MacFrameType frameType = M_SCHEDULE_D;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
			if (sr > Distlist.size()) {    //剩余空间大于请求个数
				space = space + Distlist.size();
				for (int m = 0; m < Distlist.size(); m++) {
					MacFrameType frameType = M_SCHEDULE_D;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
		}
		if (space == 7) {
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessQueue.isEmpty()) {    //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	}
	cModule *currNodeModule = retrieveNode(nodeId);
	char buf[1];
	sprintf(buf, "space: %d", space);
	//    currNodeModule->getDisplayString().setTagArg("t", 0, buf);

}

//簇头回应一跳请求，第一个时隙产生所有包并存入队列，后续进行读取即可
void TdmaMac::OnehopResponse100(int relRound) {
	clusterN = msgBuf.size();    //cluster node nums
	//traditional LEACH strategy: CH send mSchedule msg
	std::vector<std::pair<int, double>> Distlist;
	//for each CH msgBuf
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mJoinDirectedPkt = msgBuf[ipkt];
		EV << "[mJoinD mac frame]:" << mJoinDirectedPkt->info() << endl;
		mJoinDirectedPkt->trimFront();
		mJoinDirectedPkt->trimBack();

		auto mJoinDirectedData = mJoinDirectedPkt->peekAtFront<mJoinDirected>();
		double rssi = distance(mJoinDirectedData->getNodeId());
		//定义一个list容器，键值对�?nodeId-nodeDist
		std::pair<int, double> list(mJoinDirectedData->getNodeId(), rssi);
		//将list存入Distlist后进行排�?
		Distlist.push_back(list);
		std::sort(Distlist.begin(), Distlist.end(), pairCompareInDist);
	}
	for (int ilist = 0; ilist < Distlist.size(); ilist++) {
		EV << "Id: " << Distlist[ilist].first << " | RSSI: " << Distlist[ilist].second << "/n";
	}
	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	if (relRound == 7 || relRound == 8) {    //第一跳一轮入网
		if (Distlist.size() < 7) {
			role = CH_VACANT;
			space = Distlist.size();
			//产生mScheduleD放入队列中，并取其中一个进行发送，后续的包由后续时隙发�?
			for (int ipair = 0; ipair < Distlist.size(); ipair++) {
				MacFrameType frameType = M_SCHEDULE_D;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[ipair].first));
				accessQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[ipair].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
		} else {
			role = CH_FULL;
			space = 7;
			for (int h = 0; h < 7; h++) {
				MacFrameType frameType = M_SCHEDULE_D;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[h].first));
				accessQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[h].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
			for (int h = 7; h < Distlist.size(); h++) {
				EV << "node[" << Distlist[h].first << "] not in " << nodeId << " cluster" << "/n";
			}
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessQueue.isEmpty()) {    //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	} else if (relRound == 16 || relRound == 17) {
		if (space < 7) {
			role = CH_VACANT;
			int sr = 7 - space;    //rest space
			if (sr < Distlist.size()) {    //剩余空间小于请求个数
				role = CH_FULL;
				space = 7;
				for (int m = 0; m < sr; m++) {
					MacFrameType frameType = M_SCHEDULE_D;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
			if (sr > Distlist.size()) {    //剩余空间大于请求个数
				space = space + Distlist.size();
				for (int m = 0; m < Distlist.size(); m++) {
					MacFrameType frameType = M_SCHEDULE_D;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
		}
		if (space == 7) {
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessQueue.isEmpty()) {    //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	}
	cModule *currNodeModule = retrieveNode(nodeId);
	char buf[1];
	sprintf(buf, "space: %d", space);
	//    currNodeModule->getDisplayString().setTagArg("t", 0, buf);
}

//多个时隙实现多播效果，包存在队列中，在除第一个时隙外调用该方法，直至没有时隙或者队列为�?
void TdmaMac::sendAccessPktsInBuffer() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = (currentGlobalSlotIndex / frameLength) - 1;
	EV << "[node frame index] current frame index is:" << currentFrameIndex << endl;
	EV << "[node frame index] current super frame index is:" << currentFrameIndex / 20 << endl;
	EV << "[node slot index] current slot index is:" << currentGlobalSlotIndex % 50 << endl;
	//send other pkts in queue
	EV << "--------------------------------------------" << endl;
	EV << "it's still slot used by nodes[" << nodeId << "], continue sending pkts" << endl;
	EV << "--------------------------------------------" << endl;
	currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
	//    3.29 单播阶段 主瓣模式
	//    basegainMode -> gotBaseGainMode(0);
//    Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//    temp->trimFront();
//    temp->trimBack();
//    temp->removeAtFront<UnitDiskPhyHeader>();
//    auto mData = temp->peekAtFront<mScheduleSidelobe>();
//    int destNodeId = getIdByMacAddr(mData->getDest());
//    mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//    dropAndDelete(temp); // 删除数据�?

	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;

	//3.30 单播完切回旁�?
	//    basegainMode -> gotBaseGainMode(1);

	if (!accessQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
		simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
		scheduleAt(nextTransmissionSlotTime, transAccessFrameSelfMessage); //transAccessFrameSelfMsg
	}
}

//簇头节点发簇内广播，�?6次波�?
void TdmaMac::broadcastINDirected() {

	EV << "I'm IN Cluster! " << "/n";
	EV << "My CH id is " << CH_id << ", " << space << " nodes in my cluster " << "/n";

	MacFrameType frameType = M_IN_ADV_D;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}
//定向入网-请求一跳中�?
void TdmaMac::chooseRELAYDirected() {
	RELAY_id = -1;
	std::vector<std::pair<int, double>> Iddist;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mInAdvDirectedPkt = msgBuf[ipkt];
		EV << "[mInAdvD mac frame]:" << mInAdvDirectedPkt->info() << endl;
		mInAdvDirectedPkt->trimFront();
		mInAdvDirectedPkt->trimBack();

		auto mInAdvDirectedData = mInAdvDirectedPkt->peekAtFront<mInAdvDirected>();

		double dist = distance(mInAdvDirectedData->getNodeId());
		int RELAY_space = mInAdvDirectedData->getInspace();
		EV << "mInAdvD received from " << mInAdvDirectedData->getNodeId() << ", distance is " << dist << ", num. in cluster is " << RELAY_space
					<< "/n";
		if (RELAY_space < 7) {    //将未满簇的节点id和距离存储起�?
			std::pair<int, double> is(mInAdvDirectedData->getNodeId(), dist);
			Iddist.push_back(is);
		}
		cancelAndDelete(mInAdvDirectedPkt);
	}
	std::sort(Iddist.begin(), Iddist.end(), pairCompareInDist);
	RELAY_id = Iddist[0].first;
	EV << "RELAY designed is " << RELAY_id << "/n";
	msgBuf.clear();
	if (RELAY_id > -1) {    //分配了中继节�?
		MacFrameType frameType = M_FOR_RELAY_D;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, RELAY_id)); //send mJoinD to CH_id
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	} else {
		if (role == SENSOR) {
			EV << "No Relay has been choosed. /n";
		}
	}
}
//定向入网-一跳中继上�?
void TdmaMac::RELAYtoCHDirected() {
	std::vector<std::pair<int, double>> ForRelay;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mForRelayDirectedPkt = msgBuf[ipkt];
		EV << "[mForRelayD mac frame]:" << mForRelayDirectedPkt->info() << endl;
		mForRelayDirectedPkt->trimFront();
		mForRelayDirectedPkt->trimBack();

		auto mForRelayDirectedData = mForRelayDirectedPkt->peekAtFront<mForRelayDirected>();
		double dist = distance(mForRelayDirectedData->getNodeId());

		//节点id-节点dist
		std::pair<int, double> forre(mForRelayDirectedData->getNodeId(), dist);
		ForRelay.push_back(forre);
	}
	std::sort(ForRelay.begin(), ForRelay.end(), pairCompareInDist);
	for (int j = 0; j < ForRelay.size(); j++) {
		EV << "Relay Requset from " << ForRelay[j].first << " | distance is " << ForRelay[j].second << "/n";
	}

	for (int ipair = 0; ipair < ForRelay.size(); ipair++) {
		EV << "TwoHop Requset node: node[" << ForRelay[ipair].first << "] | Relay to CH: " << CH_id << "/n";
		MacFrameType frameType = M_RELAY_D;
		Packet *iMRelayD = dynamic_cast<Packet*>(createPkt(frameType, CH_id, ForRelay[ipair].first));
		accessQueue.insert(iMRelayD);
	}
	msgBuf.clear();
	if (!accessQueue.isEmpty()) {    //send a mRelayD pkt in this slot
		currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	}
	ForRelay.clear();
}
//定向入网-簇头回应一�?
void TdmaMac::CHtoREALYDirected() {
	typedef std::pair<std::pair<int, double>, int> TransElement;
	std::vector<TransElement> TransRelay;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRelayDirectedPkt = msgBuf[ipkt];
		EV << "[mRelayD mac frame]:" << mRelayDirectedPkt->info() << endl;
		mRelayDirectedPkt->trimFront();
		mRelayDirectedPkt->trimBack();

		auto mRelayDirectedData = mRelayDirectedPkt->peekAtFront<mRelayDirected>();

		double dist = distance(mRelayDirectedData->getForrelayid());
		//请求节点的id和dist,以及中继节点id
		std::pair<int, double> transre(mRelayDirectedData->getForrelayid(), dist);
		TransElement trans(transre, mRelayDirectedData->getNodeId());
		TransRelay.push_back(trans);
	}
	std::sort(TransRelay.begin(), TransRelay.end(), pairCompareInCombinedDist);

	for (int iCombined = 0; iCombined < TransRelay.size(); iCombined++) {
		TransElement element = TransRelay[iCombined];
		int frid = element.first.first;
		double dist = element.first.second;
		int rid = element.second;
		EV << " TwoHop Request node:" << frid << " || Relay node: " << rid << " || distance: " << dist << "/n";
	}
	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	int sr = 7 - space;
	if (sr >= TransRelay.size()) {    //剩余空间数大于收到请求数
		space = space + TransRelay.size();
		for (int m = 0; m < TransRelay.size(); m++) {
			TransElement tempTrans = TransRelay[m];    //获取当前三元�?
			int frid = tempTrans.first.first;
			int rid = tempTrans.second;
			//产生mRReplyD包放入缓存队�?
			MacFrameType frameType = M_RREPLY_D;
			Packet *iMRReplyD = dynamic_cast<Packet*>(createPkt(frameType, rid, frid));    //中继节点id，请求中继节点id
			accessQueue.insert(iMRReplyD);
			//往簇内节点列表插入条目
			nodeListForAccessing[currCount].clusterHeadId = nodeId;
			nodeListForAccessing[currCount].nodeOriginalId = frid;
			nodeListForAccessing[currCount].virtualNodeId = currCount;
			nodeListForAccessing[currCount].isValid = true;
			nodeListForAccessing[currCount].isOneHop = false;
			currCount++;
		}
		if (role != CH_FULL) {
			if (!accessQueue.isEmpty()) {    //send a mRReplyD pkt in this slot
				currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
		} else {
			EV << "My Cluster is FULL! " << "/n";
			accessQueue = nullptr;
		}
	}
	if (sr < TransRelay.size()) {    //剩余空间小于收到请求�?
		space = 7;
		for (int m = 0; m < sr; m++) {
			TransElement tempTrans = TransRelay[m];    //获取当前三元�?
			int frid = tempTrans.first.first;
			int rid = tempTrans.second;
			//产生mRReplyD包放入缓存队�?
			MacFrameType frameType = M_RREPLY_D;
			Packet *iMRReplyD = dynamic_cast<Packet*>(createPkt(frameType, rid, frid));    //中继节点id，请求中继节点id
			accessQueue.insert(iMRReplyD);
			//往簇内节点列表插入条目
			nodeListForAccessing[currCount].clusterHeadId = nodeId;
			nodeListForAccessing[currCount].nodeOriginalId = frid;
			nodeListForAccessing[currCount].virtualNodeId = currCount;
			nodeListForAccessing[currCount].isValid = true;
			nodeListForAccessing[currCount].isOneHop = false;
			currCount++;
		}
		if (role != CH_FULL) {
			if (!accessQueue.isEmpty()) {    //send a mRReplyD pkt in this slot
				currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
		} else {
			EV << "My Cluster is FULL! " << "/n";
			accessQueue = nullptr;
		}
	}

	cModule *currNodeModule = retrieveNode(nodeId);
	char buf[1];
	sprintf(buf, "space: %d", space);
	msgBuf.clear();
	TransRelay.clear();

}

//中继节点向普通节点发送入簇应�?
void TdmaMac::TwohopResponse() {
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRReplyDirectedPkt = msgBuf[ipkt];
		EV << "[mRREplyD mac frame]:" << mRReplyDirectedPkt->info() << endl;
		mRReplyDirectedPkt->trimFront();
		mRReplyDirectedPkt->trimBack();

		auto mRReplyDirectedData = mRReplyDirectedPkt->peekAtFront<mRReplyDirected>();
		int designedCHId = mRReplyDirectedData->getNodeId();
		int designenCHSpace = mRReplyDirectedData->getInspace();
		int designedFrequency = mRReplyDirectedData->getFrequency();
		int destNodeId = mRReplyDirectedData->getFrid();

		const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
		MacAddress srcAddress = resolveMacAddress(nodeNameStr);
		const char *destNameStr = ("nodes" + std::to_string(destNodeId)).c_str();
		MacAddress destAddress = resolveMacAddress(destNameStr);

		auto mScheduleDirectedPkt = makeShared<mScheduleDirected>();
		mScheduleDirectedPkt->setFcLength(19);
		mScheduleDirectedPkt->setFc_type(M_SCHEDULE_D);
		mScheduleDirectedPkt->setSrc(srcAddress);
		mScheduleDirectedPkt->setDest(destAddress);

		mScheduleDirectedPkt->setState(0);
		mScheduleDirectedPkt->setCHId(designedCHId);
		mScheduleDirectedPkt->setInspace(designenCHSpace);
		mScheduleDirectedPkt->setFrequency(designedFrequency);

		mScheduleDirectedPkt->setChunkLength(B(19));

		EV << "[Tne-hop] sending to " << destNodeId << " | Its CH id is " << mScheduleDirectedPkt->getCHId() << "/n";

		Packet *mScheduleDirectedPacket = new Packet("M_SCHEDULE_D", mScheduleDirectedPkt);
		auto phyHeader = makeShared<UnitDiskPhyHeader>();
		phyHeader->setChunkLength(B(4));
		phyHeader->setPayloadProtocol(&Protocol::manet);
		mScheduleDirectedPacket->insertAtFront(phyHeader);
		mScheduleDirectedPacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
		mScheduleDirectedPacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
		mScheduleDirectedPacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
		mScheduleDirectedPacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destAddress);
		//产生包放入队�?
		accessQueue.insert(mScheduleDirectedPacket);
	}
	msgBuf.clear();
	if (!accessQueue.isEmpty()) {    //send a mRReplyD pkt in this slot
		currentTxFrame = dynamic_cast<Packet*>(accessQueue.pop());
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	}
}
//获取下一个切波束图片的时�?
simtime_t TdmaMac::getNextUpdatePicSlot() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;

	// Loop through the schedule and see if there is a grant
	for (int i = startIndex; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			return (currentGlobalSlotIndex + i - currentSlotIndex + 1) * slotDuration;    //注意�?控制步长
		}
	}

	throw cRuntimeError("TdmaMac thinks we have a next grant but can't find it");
	return 0;
}
//定向-入网重置
void TdmaMac::resetDirected() {
	cModule *currNodeModule = retrieveNode(nodeId);
	currNodeModule->getDisplayString().removeTag("i2");
	if (nodeId >= 0 && nodeId < clusterNum) {
		role = CH;
	} else {
		if (nodeId == interfereId[0] || nodeId == interfereId[1]) {
			role = DEAD;
		} else {
			role = SENSOR;
		}
	}
	msgBuf.clear();                                   // 清除缓存
	CH_id = -1;                                       // 簇头id
	RELAY_id = -1;
	clusterN = 0;                                     // 簇内节点个数
	space = 0;
	accessQueue = nullptr;                                     //清空缓存队列
	initNodeListForAccessing(); //完成拷贝后，清空簇内节点�?
}

/**
 * version 3: sidelobe clustering 2021-12-25 by xjtutzh
 */
//旁瓣组网-入网重置
void TdmaMac::resetSidelobe() {
	cModule *currNodeModule = retrieveNode(nodeId);
	currNodeModule->getDisplayString().removeTag("i2");
	if (nodeId >= 0 && nodeId < clusterNum) {
		role = CH;
	} else {
		if (nodeId == interfereId[0] || nodeId == interfereId[1]) {
			role = DEAD;
		} else {
			role = SENSOR;
		}
	}
	msgBuf.clear();                                   // 清除缓存
	CH_id = -1;                                       // 簇头id
	RELAY_id = -1;
	clusterN = 0;                                     // 簇内节点个数
	space = 0;
	accessSidelobeQueue = nullptr;                                     //清空缓存队列
	initNodeListForAccessing(); //完成拷贝后，清空簇内节点�?
	// 清空所�?ForRelay 容器
	for (auto& forRelay : ForRelayVectors) {
		forRelay.clear();
	}
}
//计算旁瓣波束角度
int TdmaMac::computeAzimuthSidelobe(int destNodeId) {
	cModule *currentSensor = retrieveNode(nodeId);
	double currentX = atof(currentSensor->getDisplayString().getTagArg("p", 0));
	double currentY = atof(currentSensor->getDisplayString().getTagArg("p", 1));
	cModule *destSensor = retrieveNode(destNodeId);
	double destPosX = atof(destSensor->getDisplayString().getTagArg("p", 0));
	double destPosY = atof(destSensor->getDisplayString().getTagArg("p", 1));

	double dx = currentX - destPosX;
	double dy = currentY - destPosY;
	float angle;
	if (dx > 0 && dy < 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
	}
	if (dx > 0 && dy > 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 180 - angle;
	}
	if (dx < 0 && dy > 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 180 + angle;
	}
	if (dx < 0 && dy < 0) {
		angle = atan(fabs(dx / dy)) * 180 / 3.14159265;
		angle = 360 - angle;
	}
	int start = 0;
	int end = start + 10;
	EV << "angle: " << angle << "/n";
	int level = ceil(angle / 10);
	return level;
}
//旁瓣入网缓存包的发�?
void TdmaMac::sendAccessPktsInBufferSidelobe() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = (currentGlobalSlotIndex / frameLength) - 1;
	EV << "[node frame index] current frame index is:" << currentFrameIndex << endl;
	EV << "[node frame index] current super frame index is:" << currentFrameIndex / 20 << endl;
	EV << "[node slot index] current slot index is:" << currentGlobalSlotIndex % 50 << endl;
	//send other pkts in queue
	EV << "--------------------------------------------" << endl;
	EV << "it's still slot used by nodes[" << nodeId << "], continue sending pkts" << endl;
	EV << "--------------------------------------------" << endl;
	currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());
	//    3.22
//    Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//    temp->trimFront();
//    temp->trimBack();
//    temp->removeAtFront<UnitDiskPhyHeader>();
//    auto mData = temp->peekAtFront<mScheduleSidelobe>();
//    int destNodeId = getIdByMacAddr(mData->getDest());
//    //    mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//    dropAndDelete(temp); // 删除数据�?

	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
	if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
		simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
		scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
	}
}
//旁瓣入网-入网
void TdmaMac::roundStartSidelobe() {
	//get superframe and check if 00 or 10
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	int currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int currentSuperFrameIndex = currentFrameIndex / 20;
	EV << "current frame:" << currentFrameIndex % 20 << endl;
	EV << "current slot index:" << currentSlotIndex << endl;
	EV << "[access schedule msg]: current super frame index:" << currentSuperFrameIndex << endl;
	int relativeRound = currentSuperFrameIndex % 10; //loop every 10 super frames
	EV << "[access schedule msg]: current relative round:" << relativeRound << endl;

	//0~10超帧，共�?0个超帧，用于完成一跳入网工�?
	if (relativeRound == 0) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超帧的00帧，簇头0发入网广�?
			switch (nodeId) {
			case 0:
				role = CH_VACANT;
				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s,red");
				broadcastADVSidelobe();

				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/beam1_s,red");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}

				break;
			case 1:
				role = CH_VACANT;
				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s,green");
				broadcastADVSidelobe();

				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/beam1_s,green");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}
				break;
			case 2:
				role = CH_VACANT;
				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s,yellow");
				broadcastADVSidelobe();

				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/beam1_s,yellow");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}
				break;
			case 3:
				role = CH_VACANT;
				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s,blue");
				broadcastADVSidelobe();

				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/beam1_s,blue");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}
				break;
			case 4:
				role = CH_VACANT;
				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/j20s1_s,magenta");
				broadcastADVSidelobe();

				retrieveNode(nodeId)->getDisplayString().updateWith("i=misc/beam1_s,magenta");
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}
				break;
			}
		} else { //�?个超帧的10帧，簇头1发入网广播，一跳节点入�?
			if (role == SENSOR) {
				chooseCHSidelobe();
			}
		}
	} else if (relativeRound == 1) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?超帧�?0帧，id=0-2的簇头一跳回�?
			if (nodeId >= 0 && nodeId < 3) {
				if (role == CH_VACANT) {
					int relRound = relativeRound;
					OnehopResponseSidelobe(relRound);
				}
				if (role == CH_FULL) {
					EV << "My Cluster is FULL!" << "/n";
				}
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else { //�?超帧�?0帧，id=3�?的簇头一跳回�?
			if (nodeId >= 3 && nodeId < 5) {
				if (role == CH_VACANT) {
					int relRound = relativeRound;
					OnehopResponseSidelobe(relRound);
				}
				if (role == CH_FULL) {
					EV << "My Cluster is FULL!" << "/n";
				}
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 2) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?超帧�?0帧，簇头4发入网广�?
			if (nodeId >= 0 && nodeId < 5) {
				broadcastADVSidelobe();

				cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
				if (nodeId == 0) {
					dispStr.updateWith("i=misc/beam1_s,red");
				} else if (nodeId == 1) {
					dispStr.updateWith("i=misc/beam1_s,green");
				} else if (nodeId == 2) {
					dispStr.updateWith("i=misc/beam1_s,yellow");
				} else if (nodeId == 3) {
					dispStr.updateWith("i=misc/beam1_s,blue");
				} else if (nodeId == 4) {
					dispStr.updateWith("i=misc/beam1_s,magenta");
				}
				if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
					simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
					scheduleAt(nextUpdatePicSlot, updateSidelobeCHPicSelfMessage); //簇头更新波束朝向
				}
			}
		} else { //�?超帧�?0帧，除簇头外其他节点发一跳请�?定向)
			if (role == SENSOR) {
				chooseCHSidelobe();
			}
		}
	} else if (relativeRound == 3) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0�?id=0-2的簇头一跳回�?
			if (nodeId >= 0 && nodeId < 3) {
				if (role == CH_VACANT) {
					int relRound = relativeRound;
					OnehopResponseSidelobe(relRound);
				}
				if (role == CH_FULL) {
					EV << "My Cluster is FULL!" << "/n";
				}
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else { //�?个超�?0�?id=3�?的簇头一跳回�?
			if (nodeId >= 0 && nodeId < 3) {
				if (role == CH_VACANT) {
					int relRound = relativeRound;
					OnehopResponseSidelobe(relRound);
				}
				if (role == CH_FULL) {
					EV << "My Cluster is FULL!" << "/n";
				}
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}

	} else if (relativeRound == 4) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0�?id=5-12广播,如果是簇内节点，广播；如果不是，不广播，显示是sensor
			if (nodeId >= 5 && nodeId < 13) {
				if (role == IN_CLUSTER) {
					broadcastINSidelobe();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updateSidelobePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << "/n";
					EV << "I'm IN Cluster!" << "/n";
				}
				if (role == SENSOR) {
					EV << "-------------------------" << "/n";
					EV << "I'm IN Cluster!" << "/n";
				}
			}

		} else { //�?个超�?0�?id=13-20广播,如果是簇内节点，广播；如果不是，不广播，显示是sensor
			if (nodeId >= 13 && nodeId < 21) {
				if (role == IN_CLUSTER) {
					broadcastINSidelobe();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updateSidelobePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << "/n";
					EV << "I'm IN Cluster!" << "/n";
				}
				if (role == SENSOR) {
					EV << "-------------------------" << "/n";
					EV << "I'm IN Cluster!" << "/n";
				}
			}

		}
	} else if (relativeRound == 5) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧，id=21-23广播,如果是簇内节点，广播；如果不是，不广播，显示是sensor
			if (nodeId >= 21 && nodeId < 24) {
				if (role == IN_CLUSTER) {
					broadcastINSidelobe();
					cDisplayString &dispStr = retrieveNode(nodeId)->getDisplayString();
					dispStr.updateWith("i=misc/beam1_s");
					if (hasFutureGrant()) { //当前簇头节点广播阶段还有可用时隙，仅更新图层,进行波束切换
						simtime_t nextUpdatePicSlot = getSidelobeNextUpdatePicSlot();
						scheduleAt(nextUpdatePicSlot, updateSidelobePicSelfMessage); //簇头更新波束朝向
					}
					EV << "-------------------------" << "/n";
					EV << "I'm IN Cluster!" << "/n";
				}
				if (role == SENSOR) {
					EV << "-------------------------" << "/n";
					EV << "I'm sensor!" << "/n";
				}
			}

		} else { //�?个超�?0帧，两跳请求(定向)
			if (role == SENSOR) {
				if (msgBuf.size() > 0) {
					chooseRELAYSidelobe();
				} else
					EV << "No INADV was received! " << "/n";
			}
		}
	} else if (relativeRound == 6) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧，所有簇内节点如果收到两跳请求RELAYtoCH;如果没收到在自己的时隙EV
			if (nodeId >= 5 && nodeId <= 23) {
				if (msgBuf.size() > 0) {
					RELAYtoCHSidelobe();
				} else
					EV << "No Two-hop request was received! " << "/n";
			}
		} else { //�?个超�?0帧，簇头id=0~2回复两跳请求
			if (nodeId >= 0 && nodeId < 3) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("[CH TO RELAY]TdmaMac:stop here and check");
					CHtoREALYSidelobe();
				} else
					EV << "No forwarding relay request was received! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 7) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧，簇头id=3�?回复两跳请求
			if (nodeId >= 3 && nodeId < 5) {
				if (msgBuf.size() > 0)
					CHtoREALYSidelobe();
				else
					EV << "No forwarding relay request was received! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else { //�?个超�?0帧，id=5-8的节点下发两跳确�?
			if (nodeId >= 5 && nodeId < 9) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("TdmaMac:stop here and check");
					TwohopResponseSidelobe();
				} else
					EV << "No  relay request was agree! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}

			}

		}
	} else if (relativeRound == 8) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧，id=9-12的节点下发两跳确�?

			if (nodeId >= 9 && nodeId < 13) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("TdmaMac:stop here and check");
					TwohopResponseSidelobe();
				} else
					EV << "No  relay request was agree! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else { //�?个超�?0�?id=13-16的节点下发两跳确�?
			if (nodeId >= 13 && nodeId < 17) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("TdmaMac:stop here and check");
					TwohopResponseSidelobe();
				} else
					EV << "No  relay request was agree! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	} else if (relativeRound == 9) { //�?个超�?
		if ((currentFrameIndex % 20) < 10) { //�?个超�?0帧，id=17-20的节点下发两跳确�?
			if (nodeId >= 17 && nodeId < 21) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("TdmaMac:stop here and check");
					TwohopResponseSidelobe();
				} else
					EV << "No  relay request was agree! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		} else { //�?个超�?0帧，id=21-23的节点下发两跳确�?
			if (nodeId >= 21 && nodeId < 24) {
				if (msgBuf.size() > 0) {
					//                    throw cRuntimeError("TdmaMac:stop here and check");
					TwohopResponseSidelobe();
				} else
					EV << "No  relay request was agree! " << "/n";
				if (!accessSidelobeQueue.isEmpty() && hasFutureGrant()) { //当队列中存在积压的应答包时，查看是否有后续时隙，有则继续�?
					simtime_t nextTransmissionSlotTime = getNextTransmissionSlot();
					scheduleAt(nextTransmissionSlotTime, transSidelobeAccessFrameSelfMessage); //transAccessFrameSelfMsg
				}
			}
		}
	}

}
//旁瓣组网-一跳广�?
void TdmaMac::broadcastADVSidelobe() {
	//create a mADV_S pkt
	MacFrameType frameType = M_ADV_S;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}
//旁瓣组网-一跳申�?
void TdmaMac::chooseCHSidelobe() {
	CH_id = -1;
	std::vector<std::pair<int, double>> CHvacant;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mAdvSidelobePkt = msgBuf[ipkt];
		EV << "mAdvS mac frame:" << mAdvSidelobePkt->info() << endl;
		mAdvSidelobePkt->trimFront();
		mAdvSidelobePkt->trimBack();

		auto mAdvSidelobedData = mAdvSidelobePkt->peekAtFront<mAdvertisementSidelobe>();
		double dist = distance(mAdvSidelobedData->getNodeId());
		EV << "mAdvS received from: " << mAdvSidelobedData->getNodeId() << " |distance: " << dist << " | " << mAdvSidelobedData->getInspace()
					<< " nodes in this cluster." << endl;
		if (mAdvSidelobedData->getInspace() != 7) {
			std::pair<int, double> chv(mAdvSidelobedData->getNodeId(), dist);
			CHvacant.push_back(chv);
		}
		cancelAndDelete(mAdvSidelobePkt);
	}
	std::sort(CHvacant.begin(), CHvacant.end(), pairCompareInDist);
	for (int ipair = 0; ipair < CHvacant.size(); ipair++) {
		EV << "alternative CH_id is " << CHvacant[ipair].first << " | distance is " << CHvacant[ipair].second << endl;
	}
	if (CHvacant.size() > 0) {
		CH_id = CHvacant[0].first;
		CH_dist = CHvacant[0].second;
	}
	if (CH_id > -1) {
		//此处待查�?
		msgBuf.clear();
		MacFrameType frameType = M_JOIN_S;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, CH_id)); //send mJoinD to CH_id

		mobility->getDestPosition(getPosX(CH_id), getPosY(CH_id));
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
		//3.30 单播完切回旁�?
		//        basegainMode -> gotBaseGainMode(1);
	} else {
		EV << "No optional cluster heads. /n";
	}
}
//旁瓣组网-一跳应�?
void TdmaMac::OnehopResponseSidelobe(int relativeRound) {
	clusterN = msgBuf.size();
	std::vector<std::pair<double, double>> Distlist;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mJoinSidelobePkt = msgBuf[ipkt];
		EV << "[mJoinS mac frame]:" << mJoinSidelobePkt->info() << endl;
		mJoinSidelobePkt->trimFront();
		mJoinSidelobePkt->trimBack();

		auto mJoinSidelobeData = mJoinSidelobePkt->peekAtFront<mJoinSidelobe>();
		double rssi = distance(mJoinSidelobeData->getNodeId());
		//定义一个list容器，键值对�?nodeId-nodeDist
		std::pair<int, double> list(mJoinSidelobeData->getNodeId(), rssi);
		//将list存入Distlist后进行排�?
		Distlist.push_back(list);
		std::sort(Distlist.begin(), Distlist.end(), pairCompareInDist);
	}

	for (int j = 0; j < Distlist.size(); j++) {
		EV << "Id: " << Distlist[j].first << " | RSSI: " << Distlist[j].second << "/n";
	}

	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	if (relativeRound == 1) {
		if (Distlist.size() < 7) {
			role = CH_VACANT;
			space = Distlist.size();
			for (int m = 0; m < Distlist.size(); m++) {
				MacFrameType frameType = M_SCHEDULE_S;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
				accessSidelobeQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
		} else {
			role = CH_FULL;
			space = 7;
			for (int h = 0; h < 7; h++) {
				MacFrameType frameType = M_SCHEDULE_S;
				Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[h].first));
				accessSidelobeQueue.insert(iMScheduleD);
				//往节点列表中添加条�?
				nodeListForAccessing[currCount].clusterHeadId = nodeId;
				nodeListForAccessing[currCount].nodeOriginalId = Distlist[h].first;
				nodeListForAccessing[currCount].virtualNodeId = currCount;
				nodeListForAccessing[currCount].isValid = true;
				nodeListForAccessing[currCount].isOneHop = true;
				currCount++;
			}
			for (int h = 7; h < Distlist.size(); h++) {
				EV << "node[" << Distlist[h].first << "] not in " << nodeId << " cluster" << "/n";
			}
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessSidelobeQueue.isEmpty()) { //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());

//            Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//            temp->trimFront();
//            temp->trimBack();
//            temp->removeAtFront<UnitDiskPhyHeader>();
//            auto mData = temp->peekAtFront<mScheduleSidelobe>();
//            int destNodeId = getIdByMacAddr(mData->getDest());
//            mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//            dropAndDelete(temp); // 删除数据�?

			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;

		}
	}
	if (relativeRound == 3) {
		if (space < 7) {
			role = CH_VACANT;
			int sr = 7 - space;                               // 剩余空间
			if (sr < Distlist.size()) {                       // 剩余空间小于请求个数
				role = CH_FULL;
				space = 7;
				for (int m = 0; m < sr; m++) {
					MacFrameType frameType = M_SCHEDULE_S;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessSidelobeQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
			if (sr > Distlist.size()) {                       // 剩余空间大于请求个数
				space = space + Distlist.size();
				for (int m = 0; m < Distlist.size(); m++) {
					MacFrameType frameType = M_SCHEDULE_S;
					Packet *iMScheduleD = dynamic_cast<Packet*>(createPkt(frameType, Distlist[m].first));
					accessSidelobeQueue.insert(iMScheduleD);
					//往节点列表中添加条�?
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = Distlist[m].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = true;
					currCount++;
				}
			}
		}
		if (space == 7) {
			EV << "My Cluster is FULL!" << "/n";
		}
		msgBuf.clear();
		if (!accessSidelobeQueue.isEmpty()) { //send a mScheduleD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());
			//            3.29 单播阶段 主瓣模式
			//            basegainMode -> gotBaseGainMode(0);
//            Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//            temp->trimFront();
//            temp->trimBack();
//            temp->removeAtFront<UnitDiskPhyHeader>();
//            auto mData = temp->peekAtFront<mScheduleSidelobe>();
//            int destNodeId = getIdByMacAddr(mData->getDest());
//            mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//            dropAndDelete(temp); // 删除数据�?

			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
			//3.30 单播完切回旁�?
			//            basegainMode -> gotBaseGainMode(1);
		}
	}
	char buf[1];
	sprintf(buf, "space: %d", space);
}
//旁瓣组网-一跳广�?
void TdmaMac::broadcastINSidelobe() {
	EV << "I'm IN Cluster! " << "/n";
	EV << "My CH id is " << CH_id << ", " << space << " nodes in my cluster " "/n";
	MacFrameType frameType = M_IN_ADV_S;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}
//旁瓣组网-二跳请求
void TdmaMac::chooseRELAYSidelobe() {
	RELAY_id = -1;
	std::vector<std::pair<int, double>> Iddist;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mInAdvSidelobePkt = msgBuf[ipkt];
		EV << "[mInAdvS mac frame]:" << mInAdvSidelobePkt->info() << endl;
		mInAdvSidelobePkt->trimFront();
		mInAdvSidelobePkt->trimBack();

		auto mInAdvSidelobeData = mInAdvSidelobePkt->peekAtFront<mInAdvSidelobe>();

		int mayid = mInAdvSidelobeData->getNodeId();
		double dist = distance(mayid);
		int RELAY_space = mInAdvSidelobeData->getInspace();
		EV << "ADVinSidelobe received from " << mayid << ", distance is " << dist << ", num. in cluster is " << RELAY_space << "/n";
		if (RELAY_space < 7) {    // 把未满簇的节点id和距离存起来
			std::pair<int, double> is(mayid, dist);    // 一个容器，存储广播的簇内节点id和距�?
			Iddist.push_back(is);
		}
	}
	std::sort(Iddist.begin(), Iddist.end(), pairCompareInDist);
	RELAY_id = Iddist[0].first;
	EV << "RELAY designed is " << RELAY_id << "/n";
	msgBuf.clear();
	if (RELAY_id > -1) {
		MacFrameType frameType = M_FOR_RELAY_S;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, RELAY_id)); //send mJoinD to CH_id
		//        3.29 单播阶段 主瓣模式
		//        basegainMode -> gotBaseGainMode(0);
		mobility->getDestPosition(getPosX(RELAY_id), getPosY(RELAY_id));
		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
		//3.30 单播完切回旁�?
		//        basegainMode -> gotBaseGainMode(1);
	} else {
		if (role == SENSOR)
			EV << "No Relay has been choosed. /n";
	}
}
//旁瓣组网-一跳上�?
void TdmaMac::RELAYtoCHSidelobe() {
	std::vector<std::pair<int, double>> ForRelay;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mForRelaySidelobePkt = msgBuf[ipkt];
		EV << "[mForRelayS mac frame]:" << mForRelaySidelobePkt->info() << endl;
		mForRelaySidelobePkt->trimFront();
		mForRelaySidelobePkt->trimBack();

		auto mForRelaySidelobeData = mForRelaySidelobePkt->peekAtFront<mForRelaySidelobe>();
		double dist = distance(mForRelaySidelobeData->getNodeId());

		//节点id-节点dist
		std::pair<int, double> forre(mForRelaySidelobeData->getNodeId(), dist);
		ForRelay.push_back(forre);
	}
	std::sort(ForRelay.begin(), ForRelay.end(), pairCompareInDist);
	for (int j = 0; j < ForRelay.size(); j++)
		EV << "Relay Requset from " << ForRelay[j].first << " | distance is " << ForRelay[j].second << "/n";
	// 新增逻辑：中继节点按照请求节点到自己的距离排序，选择前“簇内空缺个”节点上报。上报只上报个数，不上报节点id�?
	int sr = 7 - space;
	if (ForRelay.size() <= sr) {           // 如果收到两跳请求个数 小于 簇内剩余个数
		MacFrameType frameType = M_RELAY_S;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, CH_id, ForRelay.size()));           //send mJoinD to CH_id
		//        3.29 单播阶段 主瓣模式
		//        basegainMode -> gotBaseGainMode(0);
//        Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//        temp->trimFront();
//        temp->trimBack();
//        temp->removeAtFront<UnitDiskPhyHeader>();
//        auto mData = temp->peekAtFront<mRelaySidelobe>();
//        int destNodeId = getIdByMacAddr(mData->getDest());
//        mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//        dropAndDelete(temp); // 删除数据�?

		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
		//3.30 单播完切回旁�?
		//        basegainMode -> gotBaseGainMode(1);
		EV << "TwoHop Requset node number: " << ForRelay.size() << " | Relay to CH: " << CH_id << "/n";
	}
	if (ForRelay.size() > sr) {           // 如果收到两跳请求个数 大于 簇内剩余个数
		MacFrameType frameType = M_RELAY_S;
		currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType, CH_id, sr)); //send mJoinD to CH_id
		//        3.29 单播阶段 主瓣模式
		//        basegainMode -> gotBaseGainMode(0);
//        Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//        temp->trimFront();
//        temp->trimBack();
//        temp->removeAtFront<UnitDiskPhyHeader>();
//        auto mData = temp->peekAtFront<mRelaySidelobe>();
//        int destNodeId = getIdByMacAddr(mData->getDest());
//        mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//        dropAndDelete(temp); // 删除数据�?

		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
		//3.30 单播完切回旁�?
		//        basegainMode -> gotBaseGainMode(1);
		EV << "TwoHop Requset node number: " << ForRelay.size() << " | Relay to CH: " << CH_id << "/n";
	}
	msgBuf.clear();
	// 直接通过 nodeId 索引存储数据  修改
	if (nodeId > clusterNum && nodeId < (int)ForRelayVectors.size()) {
		std::copy(ForRelay.begin(), ForRelay.end(), std::back_inserter(ForRelayVectors[nodeId]));
	}
}
//旁瓣组网-簇头回应一�?
void TdmaMac::CHtoREALYSidelobe() {

	std::vector<std::pair<int, int>> TransRelay;
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRelaySidelobePkt = msgBuf[ipkt];
		EV << "[mRelayS mac frame]:" << mRelaySidelobePkt->info() << endl;
		mRelaySidelobePkt->trimFront();
		mRelaySidelobePkt->trimBack();

		auto mRelaySidelobeData = mRelaySidelobePkt->peekAtFront<mRelaySidelobe>();

		std::pair<int, int> transre(mRelaySidelobeData->getNodeId(), mRelaySidelobeData->getForrelaynum());
		TransRelay.push_back(transre);
	}
	// 按照节点id从大到小排序
	std::sort(TransRelay.begin(), TransRelay.end(), pairCompareId);
	int sum = 0;
	for (int j = 0; j < TransRelay.size(); j++) {
		sum = sum + TransRelay[j].second; // 计算收到请求总个�?
		EV << " Relay node id:" << TransRelay[j].first << " || Relay num: " << TransRelay[j].second << "/n";
		EV << " Sum relay num:" << sum << "/n";
	}

	//计算当前簇内节点列表中有效的节点数，currCount指示第一个可分配列表条目索引
	int currCount = 0;
	for (int iEntry = 0; iEntry < 7; iEntry++) {
		if (nodeListForAccessing[iEntry].isValid) {
			currCount++;
		} else {
			break;
		}
	}

	int sr = 7 - space;
	if (sr >= sum) {   //  剩余空间数大于收到请求数：则所有中继节点收到的所有请求都同意入簇
		space = space + sum;    // 更新簇内节点个数
		for (int m = 0; m < TransRelay.size(); m++) {
			MacFrameType frameType = M_RREPLY_S;
			Packet *iMRReplyD = dynamic_cast<Packet*>(createPkt(frameType, TransRelay[m].first, TransRelay[m].second)); //send mJoinD to CH_id
			accessSidelobeQueue.insert(iMRReplyD);
			EV << "Send Reply to node[" << TransRelay[m].first << "] | Agreed number: " << TransRelay[m].second << "/n";

			int index = 0;
			int forRelayIndex = TransRelay[m].first;
			if (ForRelayVectors[forRelayIndex].size() > 0) {
				while (index < TransRelay[m].second) {
					//往簇内节点列表插入条目
					nodeListForAccessing[currCount].clusterHeadId = nodeId;
					nodeListForAccessing[currCount].nodeOriginalId = ForRelayVectors[forRelayIndex][index].first;
					nodeListForAccessing[currCount].virtualNodeId = currCount;
					nodeListForAccessing[currCount].isValid = true;
					nodeListForAccessing[currCount].isOneHop = false;
					currCount++;
					index++;
				}
			}

		}
		if (role != CH_FULL) {
			if (!accessSidelobeQueue.isEmpty()) { //send a mRReplyD pkt in this slot
				currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());

//                Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//                temp->trimFront();
//                temp->trimBack();
//                temp->removeAtFront<UnitDiskPhyHeader>();
//                auto mData = temp->peekAtFront<mRReplySidelobe>();
//                int destNodeId = getIdByMacAddr(mData->getDest());
//                mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//                dropAndDelete(temp); // 删除数据�?

				take(currentTxFrame);
				send(currentTxFrame, "lowerLayerOut");
				currentTxFrame = nullptr;
			}
		} else {
			EV << "My Cluster is FULL! " << "/n";
			accessSidelobeQueue = nullptr;
		}

	}
	if (sr < sum) {  // 剩余空间数小于收到请求数
		space = 7;
		for (int m = 0; m < TransRelay.size(); m++) {
			if (sr == 0) {
				EV << "My Cluster is FULL! " << "/n";
			} else {
				if (TransRelay[m].second > sr) {   // 中继节点收到的请求个�?大于 簇内剩余空间
					MacFrameType frameType = M_RREPLY_S;
					Packet *iMRReplyD = dynamic_cast<Packet*>(createPkt(frameType, TransRelay[m].first, sr)); //send mJoinD to CH_id
					accessSidelobeQueue.insert(iMRReplyD);
					EV << "Send Reply to node[" << TransRelay[m].first << "] | Agree num: " << sr << "/n";

					int index = 0;
					int forRelayIndex = TransRelay[m].first;
					if (ForRelayVectors[forRelayIndex].size() > 0) {
						while (index < sr) {
							//往簇内节点列表插入条目
							nodeListForAccessing[currCount].clusterHeadId = nodeId;
							nodeListForAccessing[currCount].nodeOriginalId = ForRelayVectors[forRelayIndex][index].first;
							nodeListForAccessing[currCount].virtualNodeId = currCount;
							nodeListForAccessing[currCount].isValid = true;
							nodeListForAccessing[currCount].isOneHop = false;
							currCount++;
							index++;
						}
					}
				}
				if (TransRelay[m].second <= sr) {   // 中继节点收到的请求个�?小于 簇内剩余空间
					MacFrameType frameType = M_RREPLY_S;
					Packet *iMRReplyD = dynamic_cast<Packet*>(createPkt(frameType, TransRelay[m].first, TransRelay[m].second)); //send mJoinD to CH_id
					accessSidelobeQueue.insert(iMRReplyD);
					sr = sr - TransRelay[m].second;                  // 更新簇内剩余空间
					EV << "Send Reply to node[" << TransRelay[m].first << "] | Agree num: " << TransRelay[m].second << "/n";

					int index = 0;
					int forRelayIndex = TransRelay[m].first;
					if (ForRelayVectors[forRelayIndex].size() > 0) {
						while (index < TransRelay[m].second) {
							//往簇内节点列表插入条目
							nodeListForAccessing[currCount].clusterHeadId = nodeId;
							nodeListForAccessing[currCount].nodeOriginalId = ForRelayVectors[forRelayIndex][index].first;
							nodeListForAccessing[currCount].virtualNodeId = currCount;
							nodeListForAccessing[currCount].isValid = true;
							nodeListForAccessing[currCount].isOneHop = false;
							currCount++;
							index++;
						}
					}
				}
			}

		}
		if (!accessSidelobeQueue.isEmpty()) { //send a mRReplyD pkt in this slot
			currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());
			//            3.29 单播阶段 主瓣模式
			//            basegainMode -> gotBaseGainMode(0);
//            Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//            temp->trimFront();
//            temp->trimBack();
//            temp->removeAtFront<UnitDiskPhyHeader>();
//            auto mData = temp->peekAtFront<mRReplySidelobe>();
//            int destNodeId = getIdByMacAddr(mData->getDest());
//            mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//            dropAndDelete(temp); // 删除数据�?

			take(currentTxFrame);
			send(currentTxFrame, "lowerLayerOut");
			currentTxFrame = nullptr;
		}
	}
	msgBuf.clear();
}
//旁瓣组网-二跳应答
void TdmaMac::TwohopResponseSidelobe() {
	for (int ipkt = 0; ipkt < msgBuf.size(); ipkt++) {
		Packet *mRReplySidelobePkt = msgBuf[ipkt];
		EV << "[mRREplyS mac frame]:" << mRReplySidelobePkt->info() << endl;
		mRReplySidelobePkt->trimFront();
		mRReplySidelobePkt->trimBack();

		auto mRReplySidelobeData = mRReplySidelobePkt->peekAtFront<mRReplySidelobe>();
		int CHInnum = mRReplySidelobeData->getInnum();
		for (int i = 0; i < CHInnum; i++) {
			const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str();
			MacAddress srcAddress = resolveMacAddress(nodeNameStr);

			auto mScheduleSidelobePkt = makeShared<mScheduleSidelobe>();
			mScheduleSidelobePkt->setFcLength(19);
			mScheduleSidelobePkt->setFc_type(M_SCHEDULE_S);
			mScheduleSidelobePkt->setSrc(srcAddress);
			mScheduleSidelobePkt->setState(0);
			mScheduleSidelobePkt->setCHId(mRReplySidelobeData->getNodeId());
			mScheduleSidelobePkt->setInspace(mRReplySidelobeData->getInspace());
			mScheduleSidelobePkt->setFrequency(mRReplySidelobeData->getFrequency());
			mScheduleSidelobePkt->setChunkLength(B(19));
			int destNodeId;
			if (ForRelayVectors[nodeId].size() > 0) {
				destNodeId = ForRelayVectors[nodeId][i].first;
				EV << "[Two-hop Response] sending to " << destNodeId << ", and its CH_id is " << mRReplySidelobeData->getNodeId() << "/n";
			}
			const char *destNameStr = ("nodes" + std::to_string(destNodeId)).c_str();
			MacAddress destAddress = resolveMacAddress(destNameStr);
			mScheduleSidelobePkt->setDest(destAddress);

			Packet *mScheduleSidelobePacket = new Packet("M_SCHEDULE_S", mScheduleSidelobePkt);
			auto phyHeader = makeShared<UnitDiskPhyHeader>();
			phyHeader->setChunkLength(B(4));
			phyHeader->setPayloadProtocol(&Protocol::manet);
			mScheduleSidelobePacket->insertAtFront(phyHeader);
			mScheduleSidelobePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
			mScheduleSidelobePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
			mScheduleSidelobePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
			mScheduleSidelobePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destAddress);

			accessSidelobeQueue.insert(mScheduleSidelobePacket);
		}
	}
	msgBuf.clear();
	if (!accessSidelobeQueue.isEmpty()) {   //send a mScheduleS pkt in this slot
		currentTxFrame = dynamic_cast<Packet*>(accessSidelobeQueue.pop());
		//        3.29 单播阶段 主瓣模式
		//        basegainMode -> gotBaseGainMode(0);
//        Packet* temp = currentTxFrame -> dup(); // 复制数据�?
//        temp->trimFront();
//        temp->trimBack();
//        temp->removeAtFront<UnitDiskPhyHeader>();
//        auto mData = temp->peekAtFront<mScheduleSidelobe>();
//        int destNodeId = getIdByMacAddr(mData->getDest());
//        mobility -> getDestPosition(getPosX(destNodeId),getPosY(destNodeId));
//        dropAndDelete(temp); // 删除数据�?

		take(currentTxFrame);
		send(currentTxFrame, "lowerLayerOut");
		currentTxFrame = nullptr;
	}
}
//获取旁瓣组网下一个切波束图片时隙
simtime_t TdmaMac::getSidelobeNextUpdatePicSlot() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;

	// Loop through the schedule and see if there is a grant
	for (int i = startIndex; i < schedule.size(); i++) {
		if (schedule[i] == nodeId) {
			return (currentGlobalSlotIndex + i - currentSlotIndex + 1) * slotDuration;        //注意�?控制步长
		}
	}

	throw cRuntimeError("TdmaMac thinks we have a next grant but can't find it");
	return 0;
}

/**
 *路由相关函数
 */
//initialize a TcTab
void TdmaMac::initTcTab() {
	tc_no = 0;
}

void TdmaMac::initInbTab() {
	inbseq = 0;
}

void TdmaMac::initIcnbTab() {
	icnbseq = 0;
}
void TdmaMac::initEnbTab() {
	enbseq = 0;
}
void TdmaMac::initEcnbTab() {
	ecnbseq = 0;
}
// initialize a globalTopology
void TdmaMac::initGlobalTopology(double hopWeight, double loadWeight, double snrWeight, double energyWeight) {
	//首先初始化所有节点间的距离为DBL_MAX,表示无穷�?
	for (int i = 0; i < 128; i++) {
		for (int j = 0; j < 128; j++) {
			globalTopology[i][j] = DBL_MAX;
		}
	}
	for (int i = 0; i < 128; i++) {
		for (int j = 0; j < 2; j++) {
			RtTab[i][j] = -1;
		}
	}
	for (int i = 0; i < tc_no; i++) {
		if (snrWeight == 0 && energyWeight == 0) {
			globalTopology[Tc_Tab[i].T_last_ID][Tc_Tab[i].T_dest_ID] = 1 * hopWeight + Tc_Tab[i].T_LOAD * loadWeight;
		}
		if (snrWeight != 0) {
			globalTopology[Tc_Tab[i].T_last_ID][Tc_Tab[i].T_dest_ID] = (1 * hopWeight + Tc_Tab[i].T_LOAD * loadWeight) * 1000 / Tc_Tab[i].SNR;
		}
		if (energyWeight != 0) {
//            cout<<"energy:"<<Tc_Tab[i].energy<<endl;
//            error("stop");
			globalTopology[Tc_Tab[i].T_last_ID][Tc_Tab[i].T_dest_ID] = (1 * hopWeight + Tc_Tab[i].T_LOAD * loadWeight) * 1000 / Tc_Tab[i].energy;
		}
	}
	for (int i = 0; i < etc_no; i++) {
		if (snrWeight == 0 && energyWeight == 0) {
			globalTopology[Etc_Tab[i].T_last_ID][Etc_Tab[i].T_dest_ID] = 1 * hopWeight + Etc_Tab[i].T_LOAD * loadWeight;
		} else if (energyWeight == 0) {
			globalTopology[Etc_Tab[i].T_last_ID][Etc_Tab[i].T_dest_ID] = (1 * hopWeight + Etc_Tab[i].T_LOAD * loadWeight) * 1000 / Etc_Tab[i].SNR;
		} else {
			globalTopology[Etc_Tab[i].T_last_ID][Etc_Tab[i].T_dest_ID] = (1 * hopWeight + Etc_Tab[i].T_LOAD * loadWeight) * 1000 / Etc_Tab[i].energy;
		}
	}
//	std::cout << "---------------------initGlobalTopology nodeId" << nodeId << "globalTopology -----------------------" << endl;
//	for (int i = 0; i < nodeNum; i++) {
//		std::cout << i << " ";
//		for (int j = 0; j < nodeNum; j++){
//			std::cout << globalTopology[i][j] << " ";
//		}
//		std::cout << endl;
//	}
//	std::cout << "---------------------------initGlobalTopology globalTopology --------------------------------" << endl;
}

void TdmaMac::initICHTab() {
}

void TdmaMac::initInClusterNodeTab() {
	//首先初始化一下簇内节点表，这个是暂时的初始化，只是为了呈现路由的效果罢了
	if (nodeNum == 26) {        //maintain old 26 node version
		inClusterNode_Tab[0].C_head_ID = 0;
		inClusterNode_Tab[0].I_virtual_ID = 0;
		inClusterNode_Tab[0].I_real_ID = 0;
		inClusterNode_Tab[0].I_SEQ = 0;
		inClusterNode_Tab[1].C_head_ID = 1;
		inClusterNode_Tab[1].I_virtual_ID = 0;
		inClusterNode_Tab[1].I_real_ID = 1;
		inClusterNode_Tab[1].I_SEQ = 1;
		inClusterNode_Tab[2].C_head_ID = 2;
		inClusterNode_Tab[2].I_virtual_ID = 0;
		inClusterNode_Tab[2].I_real_ID = 2;
		inClusterNode_Tab[2].I_SEQ = 2;
		inClusterNode_Tab[3].C_head_ID = 3;
		inClusterNode_Tab[3].I_virtual_ID = 0;
		inClusterNode_Tab[3].I_real_ID = 3;
		inClusterNode_Tab[3].I_SEQ = 3;
		inClusterNode_Tab[4].C_head_ID = 4;
		inClusterNode_Tab[4].I_virtual_ID = 0;
		inClusterNode_Tab[4].I_real_ID = 4;
		inClusterNode_Tab[4].I_SEQ = 4;
		inClusterNode_Tab[5].C_head_ID = 1;
		inClusterNode_Tab[5].I_virtual_ID = 3;
		inClusterNode_Tab[5].I_real_ID = 5;
		inClusterNode_Tab[5].I_SEQ = 5;
		inClusterNode_Tab[6].C_head_ID = 0;
		inClusterNode_Tab[6].I_virtual_ID = 1;
		inClusterNode_Tab[6].I_real_ID = 6;
		inClusterNode_Tab[6].I_SEQ = 6;
		inClusterNode_Tab[7].C_head_ID = 0;
		inClusterNode_Tab[7].I_virtual_ID =2;
		inClusterNode_Tab[7].I_real_ID = 7;
		inClusterNode_Tab[7].I_SEQ = 7;
		inClusterNode_Tab[8].C_head_ID = 1;
		inClusterNode_Tab[8].I_virtual_ID = 4;
		inClusterNode_Tab[8].I_real_ID = 8;
		inClusterNode_Tab[8].I_SEQ = 8;
		inClusterNode_Tab[9].C_head_ID = 0;
		inClusterNode_Tab[9].I_virtual_ID = 3;
		inClusterNode_Tab[9].I_real_ID = 9;
		inClusterNode_Tab[9].I_SEQ = 9;
		inClusterNode_Tab[10].C_head_ID = 1;
		inClusterNode_Tab[10].I_virtual_ID = 1;
		inClusterNode_Tab[10].I_real_ID = 10;
		inClusterNode_Tab[10].I_SEQ = 10;
		inClusterNode_Tab[11].C_head_ID = 1;
		inClusterNode_Tab[11].I_virtual_ID = 5;
		inClusterNode_Tab[11].I_real_ID = 11;
		inClusterNode_Tab[11].I_SEQ = 11;
		inClusterNode_Tab[12].C_head_ID = 2;
		inClusterNode_Tab[12].I_virtual_ID = 2;
		inClusterNode_Tab[12].I_real_ID = 12;
		inClusterNode_Tab[12].I_SEQ = 12;
		inClusterNode_Tab[13].C_head_ID = 2;
		inClusterNode_Tab[13].I_virtual_ID = 1;
		inClusterNode_Tab[13].I_real_ID = 13;
		inClusterNode_Tab[13].I_SEQ = 13;
		inClusterNode_Tab[14].C_head_ID = 1;
		inClusterNode_Tab[14].I_virtual_ID = 2;
		inClusterNode_Tab[14].I_real_ID = 14;
		inClusterNode_Tab[14].I_SEQ = 14;
		inClusterNode_Tab[15].C_head_ID = 3;
		inClusterNode_Tab[15].I_virtual_ID = 2;
		inClusterNode_Tab[15].I_real_ID = 15;
		inClusterNode_Tab[15].I_SEQ = 15;
		inClusterNode_Tab[16].C_head_ID = 4;
		inClusterNode_Tab[16].I_virtual_ID = 4;
		inClusterNode_Tab[16].I_real_ID = 16;
		inClusterNode_Tab[16].I_SEQ = 16;
		inClusterNode_Tab[17].C_head_ID = 4;
		inClusterNode_Tab[17].I_virtual_ID = 6;
		inClusterNode_Tab[17].I_real_ID = 17;
		inClusterNode_Tab[17].I_SEQ = 17;
		inClusterNode_Tab[18].C_head_ID = 3;
		inClusterNode_Tab[18].I_virtual_ID = 1;
		inClusterNode_Tab[18].I_real_ID = 18;
		inClusterNode_Tab[18].I_SEQ = 18;
		inClusterNode_Tab[19].C_head_ID = 3;
		inClusterNode_Tab[19].I_virtual_ID = 3;
		inClusterNode_Tab[19].I_real_ID = 19;
		inClusterNode_Tab[19].I_SEQ = 19;
		inClusterNode_Tab[20].C_head_ID = 4;
		inClusterNode_Tab[20].I_virtual_ID = 2;
		inClusterNode_Tab[20].I_real_ID = 20;
		inClusterNode_Tab[20].I_SEQ = 20;
		inClusterNode_Tab[21].C_head_ID = 4;
		inClusterNode_Tab[21].I_virtual_ID = 5;
		inClusterNode_Tab[21].I_real_ID = 21;
		inClusterNode_Tab[21].I_SEQ = 21;
		inClusterNode_Tab[22].C_head_ID = 4;
		inClusterNode_Tab[22].I_virtual_ID = 3;
		inClusterNode_Tab[22].I_real_ID = 22;
		inClusterNode_Tab[22].I_SEQ = 22;
		inClusterNode_Tab[23].C_head_ID = 4;
		inClusterNode_Tab[23].I_virtual_ID = 1;
		inClusterNode_Tab[23].I_real_ID = 23;
		inClusterNode_Tab[23].I_SEQ = 23;
		in_cn_no = 24;
	} else{
		std::vector<std::vector<int>> config = { { 0, 13, 26, 39, 52, 65, 78, 91 },
									   { 1, 14, 27, 40, 53, 66, 79, 92 },
									   { 2, 15, 28, 41, 54, 67, 80, 93 },
									   { 3, 16, 29, 42, 55, 68, 81, 94 },
									   { 4, 17, 30, 43, 56, 69, 82, 95 },
									   { 5, 18, 31, 44, 57, 70, 83, 96 },
									   { 6, 19, 32, 45, 58, 71, 84, 97 },
									   { 7, 20, 33, 46, 59, 72, 85, 98 },
									   { 8, 21, 34, 47, 60, 73, 86, 99 },
									   { 9, 22, 35, 48, 61, 74, 87, 64 },
									   { 10, 23, 36, 49, 62, 75, 88, 77 },
									   { 11, 24, 37, 50, 63, 76, 89, 90 },
									   { 12, 25, 38, 51, -1, -1, -1, -1 } };

		int idx = 0;
		for (const auto &cluster : config) {
			if (cluster.empty()) {
				continue;
			}
			int headId = cluster[0];
			for (size_t vId = 0; vId < 8; ++vId) {
				int realId = cluster[vId];
				if (realId < 0) {
					continue;
				}
				inClusterNode_Tab[idx].C_head_ID = headId;
				inClusterNode_Tab[idx].I_virtual_ID = static_cast<int>(vId);
				inClusterNode_Tab[idx].I_real_ID = realId;
				inClusterNode_Tab[idx].I_SEQ = realId;
				idx++;
			}
		}
        in_cn_no = nodeNum - 2; //2 means the num of interfere node num
//        for(int i = 0; i < in_cn_no; i++){
//            inClusterNode_Tab[i].C_head_ID = i % clusterNum;
//            inClusterNode_Tab[i].I_real_ID = i;
//            inClusterNode_Tab[i].I_virtual_ID = (int)(i / clusterNum);
//            inClusterNode_Tab[i].I_SEQ = i;
//        }
//        inClusterNode_Tab[0].C_head_ID = 0;
//        inClusterNode_Tab[0].I_virtual_ID = 0;
//        inClusterNode_Tab[0].I_real_ID = 0;
//        inClusterNode_Tab[0].I_SEQ = 0;
//        inClusterNode_Tab[1].C_head_ID = 1;
//        inClusterNode_Tab[1].I_virtual_ID = 0;
//        inClusterNode_Tab[1].I_real_ID = 1;
//        inClusterNode_Tab[1].I_SEQ = 1;
//        inClusterNode_Tab[2].C_head_ID = 2;
//        inClusterNode_Tab[2].I_virtual_ID = 0;
//        inClusterNode_Tab[2].I_real_ID = 2;
//        inClusterNode_Tab[2].I_SEQ = 2;
//        inClusterNode_Tab[3].C_head_ID = 3;
//        inClusterNode_Tab[3].I_virtual_ID = 0;
//        inClusterNode_Tab[3].I_real_ID = 3;
//        inClusterNode_Tab[3].I_SEQ = 3;
//        inClusterNode_Tab[4].C_head_ID = 4;
//        inClusterNode_Tab[4].I_virtual_ID = 0;
//        inClusterNode_Tab[4].I_real_ID = 4;
//        inClusterNode_Tab[4].I_SEQ = 4;
//        inClusterNode_Tab[5].C_head_ID = 5;
//        inClusterNode_Tab[5].I_virtual_ID = 0;
//        inClusterNode_Tab[5].I_real_ID = 5;
//        inClusterNode_Tab[5].I_SEQ = 5;
//        inClusterNode_Tab[6].C_head_ID = 6;
//        inClusterNode_Tab[6].I_virtual_ID = 0;
//        inClusterNode_Tab[6].I_real_ID = 6;
//        inClusterNode_Tab[6].I_SEQ = 6;
//        inClusterNode_Tab[7].C_head_ID = 7;
//        inClusterNode_Tab[7].I_virtual_ID = 0;
//        inClusterNode_Tab[7].I_real_ID = 7;
//        inClusterNode_Tab[7].I_SEQ = 7;
//        inClusterNode_Tab[8].C_head_ID = 8;
//        inClusterNode_Tab[8].I_virtual_ID = 0;
//        inClusterNode_Tab[8].I_real_ID = 8;
//        inClusterNode_Tab[8].I_SEQ = 8;
//        inClusterNode_Tab[9].C_head_ID = 9;
//        inClusterNode_Tab[9].I_virtual_ID = 0;
//        inClusterNode_Tab[9].I_real_ID = 9;
//        inClusterNode_Tab[9].I_SEQ = 9;
//        inClusterNode_Tab[10].C_head_ID = 10;
//        inClusterNode_Tab[10].I_virtual_ID = 0;
//        inClusterNode_Tab[10].I_real_ID = 10;
//        inClusterNode_Tab[10].I_SEQ = 10;
//        inClusterNode_Tab[11].C_head_ID = 11;
//        inClusterNode_Tab[11].I_virtual_ID = 0;
//        inClusterNode_Tab[11].I_real_ID = 11;
//        inClusterNode_Tab[11].I_SEQ = 11;
//        inClusterNode_Tab[12].C_head_ID = 12;
//        inClusterNode_Tab[12].I_virtual_ID = 0;
//        inClusterNode_Tab[12].I_real_ID = 12;
//        inClusterNode_Tab[12].I_SEQ = 12;
//        inClusterNode_Tab[13].C_head_ID = 0;
//        inClusterNode_Tab[13].I_virtual_ID = 1;
//        inClusterNode_Tab[13].I_real_ID = 13;
//        inClusterNode_Tab[13].I_SEQ = 13;
//        inClusterNode_Tab[14].C_head_ID = 0;
//        inClusterNode_Tab[14].I_virtual_ID = 2;
//        inClusterNode_Tab[14].I_real_ID = 14;
//        inClusterNode_Tab[14].I_SEQ = 14;
//        inClusterNode_Tab[15].C_head_ID = 0;
//        inClusterNode_Tab[15].I_virtual_ID = 3;
//        inClusterNode_Tab[15].I_real_ID = 15;
//        inClusterNode_Tab[15].I_SEQ = 15;
//        inClusterNode_Tab[16].C_head_ID = 0;
//        inClusterNode_Tab[16].I_virtual_ID = 4;
//        inClusterNode_Tab[16].I_real_ID = 16;
//        inClusterNode_Tab[16].I_SEQ = 16;
//        inClusterNode_Tab[17].C_head_ID = 0;
//        inClusterNode_Tab[17].I_virtual_ID = 5;
//        inClusterNode_Tab[17].I_real_ID = 17;
//        inClusterNode_Tab[17].I_SEQ = 17;
//        inClusterNode_Tab[18].C_head_ID = 0;
//        inClusterNode_Tab[18].I_virtual_ID = 6;
//        inClusterNode_Tab[18].I_real_ID = 18;
//        inClusterNode_Tab[18].I_SEQ = 18;
//        inClusterNode_Tab[19].C_head_ID = 0;
//        inClusterNode_Tab[19].I_virtual_ID = 7;
//        inClusterNode_Tab[19].I_real_ID = 19;
//        inClusterNode_Tab[19].I_SEQ = 19;
//        inClusterNode_Tab[20].C_head_ID = 1;
//        inClusterNode_Tab[20].I_virtual_ID = 1;
//        inClusterNode_Tab[20].I_real_ID = 20;
//        inClusterNode_Tab[20].I_SEQ = 20;
//        inClusterNode_Tab[21].C_head_ID = 1;
//        inClusterNode_Tab[21].I_virtual_ID = 2;
//        inClusterNode_Tab[21].I_real_ID = 21;
//        inClusterNode_Tab[21].I_SEQ = 21;
//        inClusterNode_Tab[22].C_head_ID = 1;
//        inClusterNode_Tab[22].I_virtual_ID = 3;
//        inClusterNode_Tab[22].I_real_ID = 22;
//        inClusterNode_Tab[22].I_SEQ = 22;
//        inClusterNode_Tab[23].C_head_ID = 1;
//        inClusterNode_Tab[23].I_virtual_ID = 4;
//        inClusterNode_Tab[23].I_real_ID = 23;
//        inClusterNode_Tab[23].I_SEQ = 23;
//        inClusterNode_Tab[24].C_head_ID = 1;
//        inClusterNode_Tab[24].I_virtual_ID = 5;
//        inClusterNode_Tab[24].I_real_ID = 24;
//        inClusterNode_Tab[24].I_SEQ = 24;
//        inClusterNode_Tab[25].C_head_ID = 1;
//        inClusterNode_Tab[25].I_virtual_ID = 6;
//        inClusterNode_Tab[25].I_real_ID = 25;
//        inClusterNode_Tab[25].I_SEQ = 25;
//        inClusterNode_Tab[26].C_head_ID = 1;
//        inClusterNode_Tab[26].I_virtual_ID = 7;
//        inClusterNode_Tab[26].I_real_ID = 26;
//        inClusterNode_Tab[26].I_SEQ = 26;
//        inClusterNode_Tab[27].C_head_ID = 2;
//        inClusterNode_Tab[27].I_virtual_ID = 1;
//        inClusterNode_Tab[27].I_real_ID = 27;
//        inClusterNode_Tab[27].I_SEQ = 27;
//        inClusterNode_Tab[28].C_head_ID = 2;
//        inClusterNode_Tab[28].I_virtual_ID = 2;
//        inClusterNode_Tab[28].I_real_ID = 28;
//        inClusterNode_Tab[28].I_SEQ = 28;
//        inClusterNode_Tab[29].C_head_ID = 2;
//        inClusterNode_Tab[29].I_virtual_ID = 3;
//        inClusterNode_Tab[29].I_real_ID = 29;
//        inClusterNode_Tab[29].I_SEQ = 29;
//        inClusterNode_Tab[30].C_head_ID = 2;
//        inClusterNode_Tab[30].I_virtual_ID = 4;
//        inClusterNode_Tab[30].I_real_ID = 30;
//        inClusterNode_Tab[30].I_SEQ = 30;
//        inClusterNode_Tab[31].C_head_ID = 2;
//        inClusterNode_Tab[31].I_virtual_ID = 5;
//        inClusterNode_Tab[31].I_real_ID = 31;
//        inClusterNode_Tab[31].I_SEQ = 31;
//        inClusterNode_Tab[32].C_head_ID = 2;
//        inClusterNode_Tab[32].I_virtual_ID = 6;
//        inClusterNode_Tab[32].I_real_ID = 32;
//        inClusterNode_Tab[32].I_SEQ = 32;
//        inClusterNode_Tab[33].C_head_ID = 2;
//        inClusterNode_Tab[33].I_virtual_ID = 7;
//        inClusterNode_Tab[33].I_real_ID = 33;
//        inClusterNode_Tab[33].I_SEQ = 33;
//        inClusterNode_Tab[34].C_head_ID = 3;
//        inClusterNode_Tab[34].I_virtual_ID = 1;
//        inClusterNode_Tab[34].I_real_ID = 34;
//        inClusterNode_Tab[34].I_SEQ = 34;
//        inClusterNode_Tab[35].C_head_ID = 3;
//        inClusterNode_Tab[35].I_virtual_ID = 2;
//        inClusterNode_Tab[35].I_real_ID = 35;
//        inClusterNode_Tab[35].I_SEQ = 35;
//        inClusterNode_Tab[36].C_head_ID = 3;
//        inClusterNode_Tab[36].I_virtual_ID = 3;
//        inClusterNode_Tab[36].I_real_ID = 36;
//        inClusterNode_Tab[36].I_SEQ = 36;
//        inClusterNode_Tab[37].C_head_ID = 3;
//        inClusterNode_Tab[37].I_virtual_ID = 4;
//        inClusterNode_Tab[37].I_real_ID = 37;
//        inClusterNode_Tab[37].I_SEQ = 37;
//        inClusterNode_Tab[38].C_head_ID = 3;
//        inClusterNode_Tab[38].I_virtual_ID = 5;
//        inClusterNode_Tab[38].I_real_ID = 38;
//        inClusterNode_Tab[38].I_SEQ = 38;
//        inClusterNode_Tab[39].C_head_ID = 3;
//        inClusterNode_Tab[39].I_virtual_ID = 6;
//        inClusterNode_Tab[39].I_real_ID = 39;
//        inClusterNode_Tab[39].I_SEQ = 39;
//        inClusterNode_Tab[40].C_head_ID = 3;
//        inClusterNode_Tab[40].I_virtual_ID = 7;
//        inClusterNode_Tab[40].I_real_ID = 40;
//        inClusterNode_Tab[40].I_SEQ = 40;
//        inClusterNode_Tab[41].C_head_ID = 4;
//        inClusterNode_Tab[41].I_virtual_ID = 1;
//        inClusterNode_Tab[41].I_real_ID = 41;
//        inClusterNode_Tab[41].I_SEQ = 41;
//        inClusterNode_Tab[42].C_head_ID = 4;
//        inClusterNode_Tab[42].I_virtual_ID = 2;
//        inClusterNode_Tab[42].I_real_ID = 42;
//        inClusterNode_Tab[42].I_SEQ = 42;
//        inClusterNode_Tab[43].C_head_ID = 4;
//        inClusterNode_Tab[43].I_virtual_ID = 3;
//        inClusterNode_Tab[43].I_real_ID = 43;
//        inClusterNode_Tab[43].I_SEQ = 43;
//        inClusterNode_Tab[44].C_head_ID = 4;
//        inClusterNode_Tab[44].I_virtual_ID = 4;
//        inClusterNode_Tab[44].I_real_ID = 44;
//        inClusterNode_Tab[44].I_SEQ = 44;
//        inClusterNode_Tab[45].C_head_ID = 4;
//        inClusterNode_Tab[45].I_virtual_ID = 5;
//        inClusterNode_Tab[45].I_real_ID = 45;
//        inClusterNode_Tab[45].I_SEQ = 45;
//        inClusterNode_Tab[46].C_head_ID = 4;
//        inClusterNode_Tab[46].I_virtual_ID = 6;
//        inClusterNode_Tab[46].I_real_ID = 46;
//        inClusterNode_Tab[46].I_SEQ = 46;
//        inClusterNode_Tab[47].C_head_ID = 4;
//        inClusterNode_Tab[47].I_virtual_ID = 7;
//        inClusterNode_Tab[47].I_real_ID = 47;
//        inClusterNode_Tab[47].I_SEQ = 47;
//        inClusterNode_Tab[48].C_head_ID = 5;
//        inClusterNode_Tab[48].I_virtual_ID = 1;
//        inClusterNode_Tab[48].I_real_ID = 48;
//        inClusterNode_Tab[48].I_SEQ = 48;
//        inClusterNode_Tab[49].C_head_ID = 5;
//        inClusterNode_Tab[49].I_virtual_ID = 2;
//        inClusterNode_Tab[49].I_real_ID = 49;
//        inClusterNode_Tab[49].I_SEQ = 49;
//        inClusterNode_Tab[50].C_head_ID = 5;
//        inClusterNode_Tab[50].I_virtual_ID = 3;
//        inClusterNode_Tab[50].I_real_ID = 50;
//        inClusterNode_Tab[50].I_SEQ = 50;
//        inClusterNode_Tab[51].C_head_ID = 5;
//        inClusterNode_Tab[51].I_virtual_ID = 4;
//        inClusterNode_Tab[51].I_real_ID = 51;
//        inClusterNode_Tab[51].I_SEQ = 51;
//        inClusterNode_Tab[52].C_head_ID = 5;
//        inClusterNode_Tab[52].I_virtual_ID = 5;
//        inClusterNode_Tab[52].I_real_ID = 52;
//        inClusterNode_Tab[52].I_SEQ = 52;
//        inClusterNode_Tab[53].C_head_ID = 5;
//        inClusterNode_Tab[53].I_virtual_ID = 6;
//        inClusterNode_Tab[53].I_real_ID = 53;
//        inClusterNode_Tab[53].I_SEQ = 53;
//        inClusterNode_Tab[54].C_head_ID = 5;
//        inClusterNode_Tab[54].I_virtual_ID = 7;
//        inClusterNode_Tab[54].I_real_ID = 54;
//        inClusterNode_Tab[54].I_SEQ = 54;
//        inClusterNode_Tab[55].C_head_ID = 6;
//        inClusterNode_Tab[55].I_virtual_ID = 1;
//        inClusterNode_Tab[55].I_real_ID = 55;
//        inClusterNode_Tab[55].I_SEQ = 55;
//        inClusterNode_Tab[56].C_head_ID = 6;
//        inClusterNode_Tab[56].I_virtual_ID = 2;
//        inClusterNode_Tab[56].I_real_ID = 56;
//        inClusterNode_Tab[56].I_SEQ = 56;
//        inClusterNode_Tab[57].C_head_ID = 6;
//        inClusterNode_Tab[57].I_virtual_ID = 3;
//        inClusterNode_Tab[57].I_real_ID = 57;
//        inClusterNode_Tab[57].I_SEQ = 57;
//        inClusterNode_Tab[58].C_head_ID = 6;
//        inClusterNode_Tab[58].I_virtual_ID = 4;
//        inClusterNode_Tab[58].I_real_ID = 58;
//        inClusterNode_Tab[58].I_SEQ = 58;
//        inClusterNode_Tab[59].C_head_ID = 6;
//        inClusterNode_Tab[59].I_virtual_ID = 5;
//        inClusterNode_Tab[59].I_real_ID = 59;
//        inClusterNode_Tab[59].I_SEQ = 59;
//        inClusterNode_Tab[60].C_head_ID = 6;
//        inClusterNode_Tab[60].I_virtual_ID = 6;
//        inClusterNode_Tab[60].I_real_ID = 60;
//        inClusterNode_Tab[60].I_SEQ = 60;
//        inClusterNode_Tab[61].C_head_ID = 6;
//        inClusterNode_Tab[61].I_virtual_ID = 7;
//        inClusterNode_Tab[61].I_real_ID = 61;
//        inClusterNode_Tab[61].I_SEQ = 61;
//        inClusterNode_Tab[62].C_head_ID = 7;
//        inClusterNode_Tab[62].I_virtual_ID = 1;
//        inClusterNode_Tab[62].I_real_ID = 62;
//        inClusterNode_Tab[62].I_SEQ = 62;
//        inClusterNode_Tab[63].C_head_ID = 7;
//        inClusterNode_Tab[63].I_virtual_ID = 2;
//        inClusterNode_Tab[63].I_real_ID = 63;
//        inClusterNode_Tab[63].I_SEQ = 63;
//        inClusterNode_Tab[64].C_head_ID = 7;
//        inClusterNode_Tab[64].I_virtual_ID = 3;
//        inClusterNode_Tab[64].I_real_ID = 64;
//        inClusterNode_Tab[64].I_SEQ = 64;
//        inClusterNode_Tab[65].C_head_ID = 7;
//        inClusterNode_Tab[65].I_virtual_ID = 4;
//        inClusterNode_Tab[65].I_real_ID = 65;
//        inClusterNode_Tab[65].I_SEQ = 65;
//        inClusterNode_Tab[66].C_head_ID = 7;
//        inClusterNode_Tab[66].I_virtual_ID = 5;
//        inClusterNode_Tab[66].I_real_ID = 66;
//        inClusterNode_Tab[66].I_SEQ = 66;
//        inClusterNode_Tab[67].C_head_ID = 7;
//        inClusterNode_Tab[67].I_virtual_ID = 6;
//        inClusterNode_Tab[67].I_real_ID = 67;
//        inClusterNode_Tab[67].I_SEQ = 67;
//        inClusterNode_Tab[68].C_head_ID = 7;
//        inClusterNode_Tab[68].I_virtual_ID = 7;
//        inClusterNode_Tab[68].I_real_ID = 68;
//        inClusterNode_Tab[68].I_SEQ = 68;
//        inClusterNode_Tab[69].C_head_ID = 8;
//        inClusterNode_Tab[69].I_virtual_ID = 1;
//        inClusterNode_Tab[69].I_real_ID = 69;
//        inClusterNode_Tab[69].I_SEQ = 69;
//        inClusterNode_Tab[70].C_head_ID = 8;
//        inClusterNode_Tab[70].I_virtual_ID = 2;
//        inClusterNode_Tab[70].I_real_ID = 70;
//        inClusterNode_Tab[70].I_SEQ = 70;
//        inClusterNode_Tab[71].C_head_ID = 8;
//        inClusterNode_Tab[71].I_virtual_ID = 3;
//        inClusterNode_Tab[71].I_real_ID = 71;
//        inClusterNode_Tab[71].I_SEQ = 71;
//        inClusterNode_Tab[72].C_head_ID = 8;
//        inClusterNode_Tab[72].I_virtual_ID = 4;
//        inClusterNode_Tab[72].I_real_ID = 72;
//        inClusterNode_Tab[72].I_SEQ = 72;
//        inClusterNode_Tab[73].C_head_ID = 8;
//        inClusterNode_Tab[73].I_virtual_ID = 5;
//        inClusterNode_Tab[73].I_real_ID = 73;
//        inClusterNode_Tab[73].I_SEQ = 73;
//        inClusterNode_Tab[74].C_head_ID = 8;
//        inClusterNode_Tab[74].I_virtual_ID = 6;
//        inClusterNode_Tab[74].I_real_ID = 74;
//        inClusterNode_Tab[74].I_SEQ = 74;
//        inClusterNode_Tab[75].C_head_ID = 8;
//        inClusterNode_Tab[75].I_virtual_ID = 7;
//        inClusterNode_Tab[75].I_real_ID = 75;
//        inClusterNode_Tab[75].I_SEQ = 75;
//        inClusterNode_Tab[76].C_head_ID = 9;
//        inClusterNode_Tab[76].I_virtual_ID = 1;
//        inClusterNode_Tab[76].I_real_ID = 76;
//        inClusterNode_Tab[76].I_SEQ = 76;
//        inClusterNode_Tab[77].C_head_ID = 9;
//        inClusterNode_Tab[77].I_virtual_ID = 2;
//        inClusterNode_Tab[77].I_real_ID = 77;
//        inClusterNode_Tab[77].I_SEQ = 77;
//        inClusterNode_Tab[78].C_head_ID = 9;
//        inClusterNode_Tab[78].I_virtual_ID = 3;
//        inClusterNode_Tab[78].I_real_ID = 78;
//        inClusterNode_Tab[78].I_SEQ = 78;
//        inClusterNode_Tab[79].C_head_ID = 9;
//        inClusterNode_Tab[79].I_virtual_ID = 4;
//        inClusterNode_Tab[79].I_real_ID = 79;
//        inClusterNode_Tab[79].I_SEQ = 79;
//        inClusterNode_Tab[80].C_head_ID = 9;
//        inClusterNode_Tab[80].I_virtual_ID = 5;
//        inClusterNode_Tab[80].I_real_ID = 80;
//        inClusterNode_Tab[80].I_SEQ = 80;
//        inClusterNode_Tab[81].C_head_ID = 9;
//        inClusterNode_Tab[81].I_virtual_ID = 6;
//        inClusterNode_Tab[81].I_real_ID = 81;
//        inClusterNode_Tab[81].I_SEQ = 81;
//        inClusterNode_Tab[82].C_head_ID = 9;
//        inClusterNode_Tab[82].I_virtual_ID = 7;
//        inClusterNode_Tab[82].I_real_ID = 82;
//        inClusterNode_Tab[82].I_SEQ = 82;
//        inClusterNode_Tab[83].C_head_ID = 10;
//        inClusterNode_Tab[83].I_virtual_ID = 1;
//        inClusterNode_Tab[83].I_real_ID = 83;
//        inClusterNode_Tab[83].I_SEQ = 83;
//        inClusterNode_Tab[84].C_head_ID = 10;
//        inClusterNode_Tab[84].I_virtual_ID = 2;
//        inClusterNode_Tab[84].I_real_ID = 84;
//        inClusterNode_Tab[84].I_SEQ = 84;
//        inClusterNode_Tab[85].C_head_ID = 10;
//        inClusterNode_Tab[85].I_virtual_ID = 3;
//        inClusterNode_Tab[85].I_real_ID = 85;
//        inClusterNode_Tab[85].I_SEQ = 85;
//        inClusterNode_Tab[86].C_head_ID = 10;
//        inClusterNode_Tab[86].I_virtual_ID = 4;
//        inClusterNode_Tab[86].I_real_ID = 86;
//        inClusterNode_Tab[86].I_SEQ = 86;
//        inClusterNode_Tab[87].C_head_ID = 10;
//        inClusterNode_Tab[87].I_virtual_ID = 5;
//        inClusterNode_Tab[87].I_real_ID = 87;
//        inClusterNode_Tab[87].I_SEQ = 87;
//        inClusterNode_Tab[88].C_head_ID = 10;
//        inClusterNode_Tab[88].I_virtual_ID = 6;
//        inClusterNode_Tab[88].I_real_ID = 88;
//        inClusterNode_Tab[88].I_SEQ = 88;
//        inClusterNode_Tab[89].C_head_ID = 10;
//        inClusterNode_Tab[89].I_virtual_ID = 7;
//        inClusterNode_Tab[89].I_real_ID = 89;
//        inClusterNode_Tab[89].I_SEQ = 89;
//        inClusterNode_Tab[90].C_head_ID = 11;
//        inClusterNode_Tab[90].I_virtual_ID = 1;
//        inClusterNode_Tab[90].I_real_ID = 90;
//        inClusterNode_Tab[90].I_SEQ = 90;
//        inClusterNode_Tab[91].C_head_ID = 11;
//        inClusterNode_Tab[91].I_virtual_ID = 2;
//        inClusterNode_Tab[91].I_real_ID = 91;
//        inClusterNode_Tab[91].I_SEQ = 91;
//        inClusterNode_Tab[92].C_head_ID = 11;
//        inClusterNode_Tab[92].I_virtual_ID = 3;
//        inClusterNode_Tab[92].I_real_ID = 92;
//        inClusterNode_Tab[92].I_SEQ = 92;
//        inClusterNode_Tab[93].C_head_ID = 11;
//        inClusterNode_Tab[93].I_virtual_ID = 4;
//        inClusterNode_Tab[93].I_real_ID = 93;
//        inClusterNode_Tab[93].I_SEQ = 93;
//        inClusterNode_Tab[94].C_head_ID = 11;
//        inClusterNode_Tab[94].I_virtual_ID = 5;
//        inClusterNode_Tab[94].I_real_ID = 94;
//        inClusterNode_Tab[94].I_SEQ = 94;
//        inClusterNode_Tab[95].C_head_ID = 11;
//        inClusterNode_Tab[95].I_virtual_ID = 6;
//        inClusterNode_Tab[95].I_real_ID = 95;
//        inClusterNode_Tab[95].I_SEQ = 95;
//        inClusterNode_Tab[96].C_head_ID = 11;
//        inClusterNode_Tab[96].I_virtual_ID = 7;
//        inClusterNode_Tab[96].I_real_ID = 96;
//        inClusterNode_Tab[96].I_SEQ = 96;
//        inClusterNode_Tab[97].C_head_ID = 12;
//        inClusterNode_Tab[97].I_virtual_ID = 1;
//        inClusterNode_Tab[97].I_real_ID = 97;
//        inClusterNode_Tab[97].I_SEQ = 97;
//        inClusterNode_Tab[98].C_head_ID = 12;
//        inClusterNode_Tab[98].I_virtual_ID = 2;
//        inClusterNode_Tab[98].I_real_ID = 98;
//        inClusterNode_Tab[98].I_SEQ = 98;
//        inClusterNode_Tab[99].C_head_ID = 12;
//        inClusterNode_Tab[99].I_virtual_ID = 3;
//        inClusterNode_Tab[99].I_real_ID = 99;
//        inClusterNode_Tab[99].I_SEQ = 99;
    }

}

//最短路径的迪杰斯特拉算法实�?
void TdmaMac::Dijkstra(int src) {
	for (int i = 0; i < 100; i++) {
		visited[i] = 0;
		path[i] = -1;
		dis[i] = globalTopology[src][i];
	}
	visited[src] = 1;
	dis[src] = 0;
	for (int i = 0; i < 100; i++) {
		int p = 99;
		double min = DBL_MAX;
		for (int j = 0; j < 100; j++) {
			if (!visited[j] && globalTopology[src][j] < min) {
				p = j;
				min = globalTopology[src][j];
			}
		}
		visited[p] = 1;
		for (int j = 0; j < 100 && p < 100; j++) {
			if (!visited[j] && globalTopology[src][p] + globalTopology[p][j] < globalTopology[src][j]) {
				globalTopology[src][j] = globalTopology[src][p] + globalTopology[p][j];    // globalTopology 发生改变
				path[j] = p;
			}
		}
	}
//	std::cout << "----------------------Dijkstra src " << src << "--------------------" <<endl;
//	std::cout << "i:    ";
//	for (int i = 0; i < 100; i++) {
//		std::cout << i << " ";
//	}
//	std::cout << endl;
//	std::cout << "path: ";
//	for (int i = 0; i < 100; i++) {
//		std::cout << path[i] << " ";
//	}
//	std::cout << endl;

//	std::cout << "---------------------Dijkstra src" << src << "globalTopology -----------------------" << endl;
//	for (int i = 0; i < nodeNum; i++) {
//		std::cout << i << " ";
//		for (int j = 0; j < nodeNum; j++){
//			std::cout << globalTopology[i][j] << " ";
//		}
//		std::cout << endl;
//	}
//	std::cout << "---------------------------Dijkstra globalTopology --------------------------------" << endl;

//    for(int i=0; i<100; i++)
//    {
//        int p=99;
//        double min=DBL_MAX;
//        for(int j=0; j<100; j++){
//            if(!visited[j] && dis[j]<min){
//                p=j;
//                min=dis[j];
//            }
//        }
//        visited[p]=1;
//        for(int j=0; j<100&&p<100; j++){
//            if(!visited[j] && min+globalTopology[p][j]<dis[j]){
//                dis[j]=min+globalTopology[p][j];
//                path[j]=p;
//            }
//        }
//    }
	return;
}

//节点到其他所有节点路由的计算
void TdmaMac::calcuRoute(int nodeId) {
	//在每次计算路由之前清空当前节点路由表中的所有表项，在后续重新计算路�?
	Ipv4Route *entry;
//	for (int i = rt->getNumRoutes() - 1; i >= 0; i--) {
//		entry = rt->getRoute(i);
//		const InterfaceEntry *ie = entry->getInterface();
//		if (strstr(ie->getInterfaceName(), "wlan") != nullptr) {
//			// 获取目的地址
//			Ipv4Address destAddr = entry->getDestination();
//			bool shouldDelete = true;
//			std::cout << "calcuRoute destAddr: " << destAddr.str() << endl;
//			// 从IP地址中提取节点ID（假设地址格式为 10.0.0.x，节点ID为x）
//			int destNodeId = destAddr.getDByte(3);
//
//			// 检查目的节点是否为簇头
//			if (isClusterHead(destNodeId)) {
//				// 计算当前节点到目的节点的距离
//				double distance = globalTopology[nodeId][destNodeId];
//				std::cout << "calcuRoute  nodeId: " << nodeId << " desId: " << destNodeId << " " << distance << endl;
//				// 如果距离小于等于1500，保留该路由
//				if (distance <= 1500) {
//					shouldDelete = false;
//				}
//			}
//
//			if (shouldDelete) {
//				rt->deleteRoute(entry);
//			}
//		}
//	}
	for (int i = rt->getNumRoutes() - 1; i >= 0; i--) {
		entry = rt->getRoute(i);
		const InterfaceEntry *ie = entry->getInterface();
		if (strstr(ie->getInterfaceName(), "wlan") != nullptr)
			rt->deleteRoute(entry);
	}

	//利用迪杰斯特拉算法重新计算当前节点到其他节点的最短路径的路由信息
	Dijkstra(nodeId);
	//获得最短路径的下一跳地址，并存入RtTab�?
	//这里其实计算出一条路径后，该路径上所有节点到达目的节点的下一跳地址全部计算完成，在后续不用重复计算了，后期有待优化
	vector<vector<double>>().swap(routingPath);
//    vector<int> path;
	for (int i = 0; i < nodeNum - 2; i++) {
//        minEnergy = 1.0;
//        double currEnergy = 1.0;
		pathList.push_back(i);
//        minEnergy  = minEnergy<computeNodeRemainingEnergy(i)?minEnergy:computeNodeRemainingEnergy(i);
		int p = i;
		while (path[p] != -1) {
			p = path[p];
//            currEnergy = computeNodeRemainingEnergy(p);
//            minEnergy  = minEnergy<currEnergy?minEnergy:currEnergy;
			//这里可以将整条路径的节点统统写到文件中，待传输方式确定后再做编码工作
			pathList.push_back(p);
		}
//        minEnergy  = minEnergy<computeNodeRemainingEnergy(nodeId)?minEnergy:computeNodeRemainingEnergy(nodeId);
		pathList.push_back(nodeId);
		reverse(pathList.begin(), pathList.end());
		pathList.push_back(getEnergy());
//        path.push_back(0.5);//添加当前路径的最小剩余电量，该电量暂时无法获�?
		//添加路径
		routingPath.push_back(pathList);
		vector<double>().swap(pathList);
		if (globalTopology[nodeId][i] < DBL_MAX) {
			RtTab[i][0] = i;
			RtTab[i][1] = p;
			cTopology topo("topo");
			topo.extractByProperty("networkNode");
			for (int i = 0; i < topo.getNumNodes(); i++) {
				cModule *dhost = topo.getNode(i)->getModule();
				if (strcmp(dhost->getFullName(), ("nodes" + std::to_string(nodeId)).c_str()) == 0) {
					IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
					interface80211ptr = it->getInterface(1);
				}
			}
			Ipv4Address des = resolveIpv4Address(("nodes" + std::to_string(i)).c_str());

			//adds new information to routing table according to information in hello message
			{
//				std::cout << "==========" << nodeId << endl;
				Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
				Ipv4Route *e = new Ipv4Route();
				e->setDestination(des);
				e->setNetmask(netmask);
				e->setGateway(resolveIpv4Address(("nodes" + std::to_string(RtTab[i][1])).c_str()));
				e->setInterface(interface80211ptr);
				e->setSourceType(IRoute::MANET);
				e->setMetric(1);
				rt->addRoute(e);
			}
		} else { //对于在迪杰斯特拉算法中没有计算出来的路由(一般都是簇内到另一簇内�?，在此处根据簇内簇间进行区分
			int next = -1;
			if (!isRoutable(nodeId, i) && findCH(i) != -1) { //如果两个节点之间是不可路由的，则将下一跳地址设为当前节点到簇首的下一�?
				if (nodeId < clusterNum && RtTab[findCH(i)][0] != -1) {
					next = RtTab[findCH(i)][1];
				} else if (RtTab[findCH(nodeId)][0] != -1) { //如果到自己簇首的路由还没有计算的话，那么这个下一跳就一直没办法计算，所以在整体计算完成之后要重新计�?
					next = RtTab[findCH(nodeId)][1];
				}
			}
			if (next != -1) {
				RtTab[i][0] = i;
				RtTab[i][1] = next;
				cTopology topo("topo");
				topo.extractByProperty("networkNode");
				for (int j = 0; j < topo.getNumNodes(); j++) {
					cModule *dhost = topo.getNode(j)->getModule();
					if (strcmp(dhost->getFullName(), ("nodes" + std::to_string(nodeId)).c_str()) == 0) {
						IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
						interface80211ptr = it->getInterface(1);
					}
				}
				Ipv4Address des = resolveIpv4Address(("nodes" + std::to_string(i)).c_str());
				//adds new information to routing table according to information in hello message
				{
//					std::cout << "==========" << nodeId << endl;
					Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
					Ipv4Route *e = new Ipv4Route();
					e->setDestination(des);
					e->setNetmask(netmask);
					e->setGateway(resolveIpv4Address(("nodes" + std::to_string(RtTab[i][1])).c_str()));
					e->setInterface(interface80211ptr);
					e->setSourceType(IRoute::MANET);
					e->setMetric(1);
					rt->addRoute(e);
				}
			}
		}
		for (int i = 0; i < 100; i++) {
			if (RtTab[i][0] == -1) {
				int next = -1;
				if (!isRoutable(nodeId, i) && findCH(i) != -1) { //如果两个节点之间是不可路由的，则将下一跳地址设为当前节点到簇首的下一�?
					if (nodeId < clusterNum && RtTab[findCH(i)][0] != -1) {
						next = RtTab[findCH(i)][1];
					} else if (RtTab[findCH(nodeId)][0] != -1) {
						next = RtTab[findCH(nodeId)][1];
					}
				}
				if (next != -1) {
					RtTab[i][0] = i;
					RtTab[i][1] = next;
					cTopology topo("topo");
					topo.extractByProperty("networkNode");
					for (int j = 0; j < topo.getNumNodes(); j++) {
						cModule *dhost = topo.getNode(j)->getModule();
						if (strcmp(dhost->getFullName(), ("nodes" + std::to_string(nodeId)).c_str()) == 0) {
							IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
							interface80211ptr = it->getInterface(1);
						}
					}
					Ipv4Address des = resolveIpv4Address(("nodes" + std::to_string(i)).c_str());
					Ipv4Route *entrada_routing = rt->findBestMatchingRoute(des);
					//remove old entry
					if (entrada_routing != nullptr)
						rt->deleteRoute(entrada_routing);
					//adds new information to routing table according to information in hello message
					{
//						std::cout << "==========" << nodeId << endl;
						Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
						Ipv4Route *e = new Ipv4Route();
						e->setDestination(des);
						e->setNetmask(netmask);
						e->setGateway(resolveIpv4Address(("nodes" + std::to_string(RtTab[i][1])).c_str()));
						e->setInterface(interface80211ptr);
						e->setSourceType(IRoute::MANET);
						e->setMetric(1);
						rt->addRoute(e);
					}
				}
			}

		}
	}
	//get current frame index
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1; //ATTENTION!
	if (currentFrameIndex > 800) {
		int chId = findCH(nodeId);
		if (chId != -1 && chId != nodeId) {
			// 检查是否已存在到簇头的路由
			Ipv4Address chDes = resolveIpv4Address(("nodes" + std::to_string(chId)).c_str());
			Ipv4Route *existingRoute = rt->findBestMatchingRoute(chDes);
			if (existingRoute == nullptr) {
				// 获取当前节点的网络接口
				cTopology topo("topo");
				topo.extractByProperty("networkNode");
				for (int j = 0; j < topo.getNumNodes(); j++) {
					cModule *dhost = topo.getNode(j)->getModule();
					if (strcmp(dhost->getFullName(), ("nodes" + std::to_string(nodeId)).c_str()) == 0) {
						IInterfaceTable *it = dynamic_cast<IInterfaceTable*>(dhost->getSubmodule("interfaceTable"));
						interface80211ptr = it->getInterface(1);
					}
				}
				// 构建到簇头的路由表项
				Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS;
				Ipv4Route *chRoute = new Ipv4Route();
				chRoute->setDestination(chDes);
				chRoute->setNetmask(netmask);
				chRoute->setGateway(chDes);  // 直接以簇头为网关（下一跳）
				chRoute->setInterface(interface80211ptr);
				chRoute->setSourceType(IRoute::MANET);
				chRoute->setMetric(1);
				rt->addRoute(chRoute);
				EV << "Added route to cluster head: " << chId << endl;
			}
		}
	}
}
//void TdmaMac::calcuRoute(int nodeId){
//    //在每次计算路由之前清空当前节点路由表中的所有表项，在后续重新计算路�?
//    Ipv4Route *entry;
//    for (int i = rt->getNumRoutes() - 1; i >= 0; i--)
//    {
//        entry = rt->getRoute(i);
//        const InterfaceEntry *ie = entry->getInterface();
//        if (strstr(ie->getInterfaceName(), "wlan") != nullptr)
//            rt->deleteRoute(entry);
//    }
//    //利用迪杰斯特拉算法重新计算当前节点到其他节点的最短路径的路由信息
//    Dijkstra(nodeId);
//    //获得最短路径的下一跳地址，并存入RtTab�?
//    //这里其实计算出一条路径后，该路径上所有节点到达目的节点的下一跳地址全部计算完成，在后续不用重复计算了，后期有待优化
//    vector<vector<double>>().swap(routingPath);
////    vector<int> path;
//    for(int i=0;i<24;i++){
////        minEnergy = 1.0;
////        double currEnergy = 1.0;
//        pathList.push_back(i);
////        minEnergy  = minEnergy<computeNodeRemainingEnergy(i)?minEnergy:computeNodeRemainingEnergy(i);
//        int p=i;
//        while(path[p]!=-1){
//            p=path[p];
////            currEnergy = computeNodeRemainingEnergy(p);
////            minEnergy  = minEnergy<currEnergy?minEnergy:currEnergy;
//            //这里可以将整条路径的节点统统写到文件中，待传输方式确定后再做编码工作
//            pathList.push_back(p);
//        }
////        minEnergy  = minEnergy<computeNodeRemainingEnergy(nodeId)?minEnergy:computeNodeRemainingEnergy(nodeId);
//        pathList.push_back(nodeId);
//        reverse(pathList.begin(),pathList.end());
//        pathList.push_back(getEnergy());
////        path.push_back(0.5);//添加当前路径的最小剩余电量，该电量暂时无法获�?
//        //添加路径
//        routingPath.push_back(pathList);
//        vector<double>().swap(pathList);
//        if(dis[i]>0){
//            RtTab[i][0]=i;
//            RtTab[i][1]=p;
//            cTopology topo("topo");
//            topo.extractByProperty("networkNode");
//            for(int i = 0;i < topo.getNumNodes(); i++){
//                cModule *dhost = topo.getNode(i) -> getModule();
//                if(strcmp(dhost->getFullName(), ("nodes"+std::to_string(nodeId)).c_str()) == 0)
//                {
//                    IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
//                    interface80211ptr = it->getInterface(1);
//                }
//            }
//            Ipv4Address des = resolveIpv4Address(("nodes"+std::to_string(i)).c_str());
//
//            //adds new information to routing table according to information in hello message
//            {
//                EV << "==========" << nodeId << endl;
//                Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
//                Ipv4Route *e = new Ipv4Route();
//                e->setDestination(des);
//                e->setNetmask(netmask);
//                e->setGateway(resolveIpv4Address(("nodes"+std::to_string(RtTab[i][1])).c_str()));
//                e->setInterface(interface80211ptr);
//                e->setSourceType(IRoute::MANET);
//                e->setMetric(1);
//                rt->addRoute(e);
//            }
//        }
//        else
//        {//对于在迪杰斯特拉算法中没有计算出来的路由(一般都是簇内到另一簇内�?，在此处根据簇内簇间进行区分
//            int next = -1;
//            if(!isRoutable(nodeId,i)&&findCH(i)!=-1){//如果两个节点之间是不可路由的，则将下一跳地址设为当前节点到簇首的下一�?
//                if(nodeId<5&&RtTab[findCH(i)][0]!=-1){
//                    next = RtTab[findCH(i)][1];
//                }
//                else if(RtTab[findCH(nodeId)][0]!=-1){//如果到自己簇首的路由还没有计算的话，那么这个下一跳就一直没办法计算，所以在整体计算完成之后要重新计�?
//                    next = RtTab[findCH(nodeId)][1];
//                }
//            }
//            if(next!=-1)
//            {
//                RtTab[i][0]=i;
//                RtTab[i][1]=next;
//                cTopology topo("topo");
//                topo.extractByProperty("networkNode");
//                for(int j = 0;j < topo.getNumNodes(); j++){
//                    cModule *dhost = topo.getNode(j) -> getModule();
//                    if(strcmp(dhost->getFullName(), ("nodes"+std::to_string(nodeId)).c_str()) == 0)
//                    {
//                        IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
//                        interface80211ptr = it->getInterface(1);
//                    }
//                }
//                Ipv4Address des = resolveIpv4Address(("nodes"+std::to_string(i)).c_str());
//                //adds new information to routing table according to information in hello message
//                {
//                    EV << "==========" << nodeId << endl;
//                    Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
//                    Ipv4Route *e = new Ipv4Route();
//                    e->setDestination(des);
//                    e->setNetmask(netmask);
//                    e->setGateway(resolveIpv4Address(("nodes"+std::to_string(RtTab[i][1])).c_str()));
//                    e->setInterface(interface80211ptr);
//                    e->setSourceType(IRoute::MANET);
//                    e->setMetric(1);
//                    rt->addRoute(e);
//                }
//            }
//        }
//        for(int i=0;i<100;i++){
//            if(RtTab[i][0]==-1){
//                int next = -1;
//                if(!isRoutable(nodeId,i)&&findCH(i)!=-1){//如果两个节点之间是不可路由的，则将下一跳地址设为当前节点到簇首的下一�?
//                    if(nodeId<5&&RtTab[findCH(i)][0]!=-1){
//                        next = RtTab[findCH(i)][1];
//                    }
//                    else if(RtTab[findCH(nodeId)][0]!=-1){
//                        next = RtTab[findCH(nodeId)][1];
//                    }
//                }
//                if(next!=-1)
//                {
//                    RtTab[i][0]=i;
//                    RtTab[i][1]=next;
//                    cTopology topo("topo");
//                    topo.extractByProperty("networkNode");
//                    for(int j = 0;j < topo.getNumNodes(); j++){
//                        cModule *dhost = topo.getNode(j) -> getModule();
//                        if(strcmp(dhost->getFullName(), ("nodes"+std::to_string(nodeId)).c_str()) == 0)
//                        {
//                            IInterfaceTable *it = dynamic_cast<IInterfaceTable *>(dhost->getSubmodule("interfaceTable"));
//                            interface80211ptr = it->getInterface(1);
//                        }
//                    }
//                    Ipv4Address des = resolveIpv4Address(("nodes"+std::to_string(i)).c_str());
//                    Ipv4Route *entrada_routing = rt->findBestMatchingRoute(des);
//                    //remove old entry
//                    if (entrada_routing != nullptr)
//                        rt->deleteRoute(entrada_routing);
//                    //adds new information to routing table according to information in hello message
//                    {
//                        EV << "==========" << nodeId << endl;
//                        Ipv4Address netmask = Ipv4Address::ALLONES_ADDRESS; // Ipv4Address(par("netmask").stringValue());
//                        Ipv4Route *e = new Ipv4Route();
//                        e->setDestination(des);
//                        e->setNetmask(netmask);
//                        e->setGateway(resolveIpv4Address(("nodes"+std::to_string(RtTab[i][1])).c_str()));
//                        e->setInterface(interface80211ptr);
//                        e->setSourceType(IRoute::MANET);
//                        e->setMetric(1);
//                        rt->addRoute(e);
//                    }
//                }
//            }
//
//        }
//    }
//}

int TdmaMac::getFirstRouteNode(int src, int des) {
	return RtTab[des][1];
}

void TdmaMac::sortTcTab() {
}

void TdmaMac::sortICHTab() {
}

void TdmaMac::sortInClusterNodeTab() {
	for (int i = 0; i < in_cn_no - 1; i++) {
		for (int j = i + 1; j < in_cn_no; j++) {
			if (inClusterNode_Tab[i].C_head_ID > inClusterNode_Tab[j].C_head_ID) {
				int tempCh = inClusterNode_Tab[i].C_head_ID;
				int tempVirtual = inClusterNode_Tab[i].I_virtual_ID;
				int tempReal = inClusterNode_Tab[i].I_real_ID;
				int tempSeq = inClusterNode_Tab[i].I_SEQ;
				inClusterNode_Tab[i].C_head_ID = inClusterNode_Tab[j].C_head_ID;
				inClusterNode_Tab[i].I_virtual_ID = inClusterNode_Tab[j].I_virtual_ID;
				inClusterNode_Tab[i].I_real_ID = inClusterNode_Tab[j].I_real_ID;
				inClusterNode_Tab[i].I_SEQ = inClusterNode_Tab[j].I_SEQ;
				inClusterNode_Tab[j].C_head_ID = tempCh;
				inClusterNode_Tab[j].I_virtual_ID = tempVirtual;
				inClusterNode_Tab[j].I_real_ID = tempReal;
				inClusterNode_Tab[j].I_SEQ = tempSeq;
			}
		}
	}
}

bool TdmaMac::isRoutable(int start, int end) { //如果两个节点在同一个簇或者说两个节点都是簇首，那么两个节点就一定是可路由的
	if (start < clusterNum && end < clusterNum) {
		return true;
	} else if (findCH(start) == findCH(end)) {
		return true;
	} else {
		return false;
	}

}

int TdmaMac::findCH(int node) {
	int ch = -1;
	//    vector<vector<int>> clusterNodes = scheduler->getClusterNodes();//从调度器获取分簇结果
	//    for(int icluster=0;icluster<clusterNodes.size();icluster++){
	//        for(int inode=0;inode<8;inode++){
	//            int nodeIndex = clusterNodes[icluster][inode];
	//            if(node==nodeIndex){//找到了该节点
	//                 ch = clusterNodes[icluster][0];
	//                 return ch;
	//            }
	//        }
	//    }
	for (int i = 0; i < in_cn_no; i++) {
		if (inClusterNode_Tab[i].I_real_ID == node) {
			ch = inClusterNode_Tab[i].C_head_ID;
			break;
		}
	}
	return ch;
}

void TdmaMac::initFRETab() {
	fre_tab[0].F_node_id = nodeId;
	for (int i = 0; i < 10; i++) {
		fre_tab[0].frequency[i] = ret[i];
	}
	fre_no = 1;
}

/**
 * 调度函数
 */
//set a global schedule from scheduler
void TdmaMac::setSchedule(vector<int> newSchedule) {
	Enter_Method_Silent();
	schedule = newSchedule;
	bubbleSlotUsage();
//	displayNodeSchedule();
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength;
	TimeFrameType currentType = (TimeFrameType) superFrame[currentFrameIndex % 20];
	//5-6 by xjtutzh,获取当前帧的时隙占用情况
	int currFrameSlotNums = 0;
	bool isAccessFrame = true;
	if (currentType != AcessFrame) {
		isAccessFrame = false;
	} else {
	}
	if (scheduleMode == 0) {    // Fixed time slot allocation
		currFrameSlotNums = getCurrentFrameSlotUsage(FIXED, isAccessFrame);
	} else {
		currFrameSlotNums = getCurrentFrameSlotUsage(DYNAMIC, isAccessFrame);
	}
	setAccumulatedSlotUsage(currFrameSlotNums);
	//5-6 done
	//5-17 add by xjtutzh
	// The number of time slots allocated for the current frame
	int currAssignedSlots = getCurrAssignedSlots();
	assignedSlots[currentFrameIndex % 20] = currAssignedSlots;
	// The remaining time slot number of the current frame
	int currRemainingSlots = getCurrRemainingSlots();
	remainingSlots[currentFrameIndex % 20] = currRemainingSlots;

	//5-19 node create file
//    if(currentFrameIndex%20==0){//每隔1s
	if (currentFrameIndex % 1 == 0) {    //每个帧都要产生一次数�?
		if (nodeId >= 0 && nodeId < nodeNum - 2) {
//			createFile();
			sendOccupyToScheduler();
		} else if (role == DEAD) {
			createNoiseFile();
		}
	}
	//5-19 done
	if (transmissionSelfMessage->isScheduled()) {
		cancelEvent(transmissionSelfMessage);
	}
	if (inClusterTransmissionSelfMessage->isScheduled()) {
		cancelEvent(inClusterTransmissionSelfMessage);
	}
	if (ctrlSelfMessage->isScheduled()) {
		cancelEvent(ctrlSelfMessage);
	}
	if (inClusterCtrlSelfMessage->isScheduled()) {
		cancelEvent(inClusterCtrlSelfMessage);
	}
	if (gapSelfMessage->isScheduled()) {
		cancelEvent(gapSelfMessage);
	}
	//fullplex
	if (accessSelfMessage->isScheduled()) {
		cancelEvent(accessSelfMessage);
	}
	if (setChannelMessage->isScheduled()) {
		cancelEvent(setChannelMessage);
	}
	//directed
	if (accessDirectedSelfMessage->isScheduled()) {
		cancelEvent(resetAccessSelfMessage);
	}
	if (transAccessFrameSelfMessage->isScheduled()) {
		cancelEvent(transAccessFrameSelfMessage);
	}
	if (updateCHPicSelfMessage->isScheduled()) {
		cancelEvent(updateCHPicSelfMessage);
	}
	if (updatePicSelfMessage->isScheduled()) {
		cancelEvent(updatePicSelfMessage);
	}
	if (updateNodeToCHPicSelfMessage->isScheduled()){
		cancelEvent(updateNodeToCHPicSelfMessage);
	}
	//sidelobe
	if (accessSidelobeSelfMessage->isScheduled()) {
		cancelEvent(accessSidelobeSelfMessage);
	}
	if (transSidelobeAccessFrameSelfMessage->isScheduled()) {
		cancelEvent(transSidelobeAccessFrameSelfMessage);
	}
	if (updateSidelobeCHPicSelfMessage->isScheduled()) {
		cancelEvent(updateSidelobeCHPicSelfMessage);
	}
	if (updateSidelobePicSelfMessage->isScheduled()) {
		cancelEvent(updateSidelobePicSelfMessage);
	}
	//if has grant, schedule it at simtime
	if (currentType != AcessFrame) {
		//4-8 按照模式切换
		if (scheduleMode == 0) {    //固定时隙
			if (hasGrant(0, nodeSection)) {
				simtime_t nextTransmissionTime = getFirstSlotInNextFrame(0, nodeSection);
				scheduleAt(nextTransmissionTime, transmissionSelfMessage);
			}
		} else if (scheduleMode == 1) {    //动态时�?
			if (hasDataGrant()) {
				simtime_t nextTransmissionTime = getSlotInFrameToTransmit();
				scheduleAt(nextTransmissionTime, transmissionSelfMessage);
			}
		} else {    //混合模式
			int timer[] = { 1, 0 };    //1代表动态资源分配，0代表固定时隙分配
			int superFrameIndex = ((currentFrameIndex + 1) / 20) / MODE_DURATION % 2;
			if (timer[superFrameIndex] == 0) {
				EV << "superFrameIndex-[TdmaMac:setSchedule()] invoke fixed resource allocation." << endl;
				if (hasGrant(0, nodeSection)) {
					simtime_t nextTransmissionTime = getFirstSlotInNextFrame(0, nodeSection);
					scheduleAt(nextTransmissionTime, transmissionSelfMessage);
				}
			} else {
				EV << "superFrameIndex-[TdmaMac:setSchedule()] invoke dynamic resource allocation." << endl;
				if (hasDataGrant()) {
					simtime_t nextTransmissionTime = getSlotInFrameToTransmit();
					scheduleAt(nextTransmissionTime, transmissionSelfMessage);
				}
			}
		}
		// change 4 if (xxx)
		if (hasGrant(nodeSection + 1, nodeSection + 4) && nodeId < clusterNum) {
			simtime_t nextTransmissionTime = getFirstSlotInNextFrame(nodeSection + 1, nodeSection + 4);
			scheduleAt(nextTransmissionTime, inClusterCtrlSelfMessage);
		}
		if (hasGrant(nodeSection + 4, nodeSection + 8) && nodeId < clusterNum) { // nodeSection + 8
			simtime_t nextTransmissionTime = getFirstSlotInNextFrame(nodeSection + 4, nodeSection + 8);
//			std::cout << "nodeId: " << nodeId << " set inClusterTransmissionSelfMessage time: " << nextTransmissionTime << endl;
			scheduleAt(nextTransmissionTime, inClusterTransmissionSelfMessage);
		}
		if (hasGrant(nodeSection + 9, nodeSection + 9 + ctrlSection)) {
			simtime_t nextTransmissionTime = getFirstSlotInNextFrame(nodeSection + 9, nodeSection + 9 + ctrlSection);
			scheduleAt(nextTransmissionTime, ctrlSelfMessage);
		}
		// change by sdh
		if (hasGrant(nodeSection+ctrlSection + 9, nodeSection+ctrlSection + 9 + gapSection)) {
//			 nodeSection + ctrlSection + 1, nodeSection + ctrlSection + 1 + gapSection (old version)
			simtime_t nextTransmissionTime = getFirstSlotInNextFrame(nodeSection+ctrlSection + 9, nodeSection + ctrlSection + 9 + gapSection);
			scheduleAt(nextTransmissionTime, gapSelfMessage);
		}
	} else {    //access frame logic
//		EV << "it's turn for acessing!" << endl;
		if (accessMode == 0) {
			//used for fullplex clustering
			if (hasGrant()) {
				simtime_t nextTransmissionTime = getFirstSlotInNextFrame();
//				std::cout << " set accessMode Schedule currentFrameIndex " << currentFrameIndex
//						<< " nextTransmissionTime " << nextTransmissionTime << endl;
				scheduleAt(nextTransmissionTime, accessSelfMessage); //define a access msg
			}
		} else if (accessMode == 1) {
			//used for directed clustering
			if (hasGrant()) {
				simtime_t nextTransmissionTime = getFirstSlotInNextFrame();
//				std::cout << " set accessDirectedSelfMessage Schedule currentFrameIndex " << currentFrameIndex
//						<< " nextTransmissionTime " << nextTransmissionTime << endl;
				scheduleAt(nextTransmissionTime, accessDirectedSelfMessage); //define a access msg
			}
		} else {
			//used for sidelobe clustering
			if (hasGrant()) {
				simtime_t nextTransmissionTime = getFirstSlotInNextFrame();
//				std::cout << " set accessSidelobeSelfMessage Schedule currentFrameIndex " << currentFrameIndex
//						<< " nextTransmissionTime " << nextTransmissionTime << endl;
				scheduleAt(nextTransmissionTime, accessSidelobeSelfMessage); //define a access msg
			}
		}
	}
}
// It is a scheduled task scheduling function,
// which is called by the scheduler (TdmaScheduler) at the beginning of each new frame.
void TdmaMac::callTimer() {
	if (role == DEAD) {
		return;
	}
	Enter_Method_Silent
	();

	// ======== Time calculation (uniformly calculated once at the beginning of the function) ==========
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength;
	int currentSlotIndex = (currentGlobalSlotIndex + 1) % frameLength;
	int nextFrameIndex = currentFrameIndex + 1;

	TimeFrameType currentFrameType = (TimeFrameType) superFrame[currentFrameIndex % 20];
	// ======== Cancel all scheduled private messages ====================
	if (resetAccessSelfMessage->isScheduled()) {
		cancelEvent(resetAccessSelfMessage);
	}
	if (resetDirectedAccessSelfMessage->isScheduled()) {
		cancelEvent(resetDirectedAccessSelfMessage);
	}
	if (resetSidelobeAccessSelfMessage->isScheduled()) {
		cancelEvent(resetSidelobeAccessSelfMessage);
	}
	// Frequency-switching related instructions
	if (setNodesFrequencyToCommonMessage->isScheduled()) {
		cancelEvent(setNodesFrequencyToCommonMessage);
	}
	if (setNodesFrequencyToDesignedMessage->isScheduled()) {
		cancelEvent(setNodesFrequencyToDesignedMessage);
	}
	if (updateSltAlocSelfMessage->isScheduled()) {
		cancelEvent(updateSltAlocSelfMessage);
	}
	if (updateFormerSltAlocSelfMessage->isScheduled()) {
		cancelEvent(updateFormerSltAlocSelfMessage);
	}
	if (updateLaterSltAlocSelfMessage->isScheduled()) {
		cancelEvent(updateLaterSltAlocSelfMessage);
	}
	if (BRPSltAlocSelfMessage->isScheduled()) {
		cancelEvent(BRPSltAlocSelfMessage);
	}
	if (startCalculatingMsg->isScheduled()) {
		cancelEvent(startCalculatingMsg);
	}
	if (callPyForPreAndDecMessage->isScheduled()) {
		//Instructions that trigger the decision network and the prediction network
		cancelEvent(callPyForPreAndDecMessage);
	}

	// ============ Frequency management based on frame type ====================
	// In the last time slot of the AcessFrame, the frequency is cut to the specified frequency band of the node
	if (currentFrameType == AcessFrame) {
		simtime_t setTime = (nextFrameIndex * frameLength + 49) * slotDuration;
		scheduleAt(setTime, setNodesFrequencyToDesignedMessage);
	}

	//在TC�?TopFrame)处理：切换到公共频段 + 触发Python预测/决策
	if (currentFrameType == TopFrame) {
		// Switch to the public band at the 49th time slot
		simtime_t setTimeFrequency = (nextFrameIndex * frameLength + 49) * slotDuration;
		scheduleAt(setTimeFrequency, setNodesFrequencyToCommonMessage);

		// The decision network and prediction network are triggered at the 44th time slot
		simtime_t setTimePython = (nextFrameIndex * frameLength + 44) * slotDuration;
		scheduleAt(setTimePython, callPyForPreAndDecMessage);
	}

	// ============ Dispatch update instructions and algorithm execution instructions ========
	if (currentFrameIndex % 10 == 8) {    //时隙应答帧调度更新指�?
		simtime_t nextTransmissionTime = (nextFrameIndex * frameLength + 42) * slotDuration;    //42 slot 各节点更新SAA传输的时隙分配结�?
		scheduleAt(nextTransmissionTime, updateFormerSltAlocSelfMessage);
	}
	if (currentFrameIndex % 10 == 6) {    //时隙请求帧的最后一个时隙执行BRP
		simtime_t nextTransmissionTime = (nextFrameIndex * frameLength + 49) * slotDuration;    //49 slot 当前应答节点（两个）执行BRP算法
		scheduleAt(nextTransmissionTime, BRPSltAlocSelfMessage);
	}

	// ============ Cluster head channel switching ==================================
	if (currentFrameIndex % 10 != 0 && nodeId < clusterNum) {
		simtime_t setTime = (nextFrameIndex * frameLength + 32) * slotDuration;
		scheduleAt(setTime, setChannelMessage);
	}

	// ============ Cluster reset (depending on the access mode) ====================
	if (currentFrameIndex % 20 == 10) {  // 在超帧的�?1帧检查是否需要重�?
		if (accessMode == 0 && (currentFrameIndex / 20) % 8 == 7) {
			// 全向模式：每160帧重置一�?
			simtime_t resetTime = (nextFrameIndex * frameLength + 49) * slotDuration;
			scheduleAt(resetTime, resetAccessSelfMessage);
		} else if (accessMode == 1 && (currentFrameIndex / 20) % 23 == 22) {
			// 定向模式：每460帧重置一�?
			simtime_t resetTime = (nextFrameIndex * frameLength + 49) * slotDuration;
			scheduleAt(resetTime, resetDirectedAccessSelfMessage);
		} else if (accessMode == 2 && (currentFrameIndex / 20) % 10 == 9) {
			// 旁瓣模式：每200帧重置一�?
			simtime_t resetTime = (nextFrameIndex * frameLength + 49) * slotDuration;
			scheduleAt(resetTime, resetSidelobeAccessSelfMessage);
		}
	}

	// ==================== Computate interference trigger ====================
	if (currentFrameIndex % 20 == 1 && (currentFrameIndex / 20) % 8 == 0) {    //当前是hello�?
		simtime_t calcuInterferenceTime = (nextFrameIndex * frameLength + 44) * slotDuration;
		scheduleAt(calcuInterferenceTime, startCalculatingMsg);
	}
}
//4.2
void TdmaMac::computeInterference(int IdNum) {
	EV << "start computing interference." << endl;

	//    GHz(2.412),    // 1
	//    GHz(2.417),    // 2
	//    GHz(2.422),    // 3
	//    GHz(2.427),    // 4
	//    GHz(2.432),    // 5
	//    GHz(2.437),    // 6
	//    GHz(2.442),    // 7
	//    GHz(2.447),    // 8
	//    GHz(2.452),    // 9
	//    GHz(2.457),    // 10
	double transmissionPower = 0.08;                //传输功率80mW
	double minReceptionPower = 3.16228 * 0.000000000001; //最小接收功�?.16228pW
	double propagationSpeed = 300000000;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0

	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double pathloss;                   //pathloss表示节点到干扰节点的路径损耗系�?
	double interpower;                 //interpower表示节点获取干扰节点的接收功率（干扰功率�?
	for (int iret = 0; iret < 10; iret++) {
		ret[iret] = 0;
	}
	double dist = distance(IdNum, interfereId[0]);
	//�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int InterferenceBandIdx = 3; //InterferenceBandIdx表示干扰节点发包信道�? �?rand() % 10：等概率获取0-9之间的一个数
	double wavelength = waveLength[InterferenceBandIdx];
	pathloss = dist == 0.0 ? 1.0 : (wavelength * wavelength) / (16 * M_PI * M_PI * systemLoss * pow(dist, alpha));
	interpower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * pathloss * obstacleLoss);
	if (interpower < minReceptionPower) {
		ret[InterferenceBandIdx] = 0;
	} else {
		ret[InterferenceBandIdx] = 1;
		/////////////////////////////////////////////// 04-02-add /////////////////////////////////////////////
		int currentCHId = findCH(IdNum);
		if (currentCHId == 0) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}                //如簇头做出切频智能决策，需将ret[BandIdx]=1赋值语句中BandIdx改为邻居簇切频后的频带序�?
		if (currentCHId == 1) {
			ret[1] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 2) {
			ret[1] = 1;
			ret[1] = 1;
			ret[3] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 3) {
			ret[1] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 4) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
	}

}

//4.3
double TdmaMac::computeCHLinkSIR(int nodeCHId, int NeighbornodeCHId) {
	EV << "start computing SIR for pathfinding and route construction." << endl;
	double transmissionPower = 0.08;                //传输功率80mW
	double intertransmissionPower = 0.008;                //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double CHLinkSIR = 0.0;

	double InterferenceDist = distance(NeighbornodeCHId, 25); // add node 25 for interfering the CH nodes
//�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int InterferenceBandIdx = 6; // node 25 is supposed to emit interference in the agreed common band
	double InterferenceWavelength = waveLength[InterferenceBandIdx];
	double InterferencePathloss =
			InterferenceDist == 0.0 ?
					1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
	double interpower = intertransmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);

	int IntraCHBandIdx = InterferenceBandIdx;
	double IntraCHDist = distance(nodeCHId, NeighbornodeCHId); // nodeCHId, NeighbornodeCHId

	double IntraCHWavelength = waveLength[IntraCHBandIdx];
	double IntraCHPathloss =
			IntraCHDist == 0.0 ? 1.0 : (IntraCHWavelength * IntraCHWavelength) / (16 * M_PI * M_PI * systemLoss * pow(IntraCHDist, alpha));
	double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * IntraCHPathloss * obstacleLoss);
//	cout << "receivepower:" << receivepower << "||interpower:" << interpower << endl;

	if (receivepower > minReceptionPower) {
		if (interpower > minInterferencePower) {
			double iiSIR = receivepower / interpower;
			if (iiSIR <= SNIRsnirThreshold) {
				CHLinkSIR = -1;
			} else {
				CHLinkSIR = iiSIR;
			}
		} else {
			CHLinkSIR = receivepower / minInterferencePower;
		}
	}
	if (receivepower <= minReceptionPower) {
		CHLinkSIR = -1;
	}
	if (CHLinkSIR == -1) {
		CHLinkSIR = 1;
	}
//	cout << "compute CHLink SIR:" << CHLinkSIR << endl;
	return CHLinkSIR;
}

//用于所有节点（含干扰节点）统一�?5�?8时隙切频
void TdmaMac::getInterfere() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameIndex = currentGlobalSlotIndex / frameLength;
	int currentSlotIndex = (currentGlobalSlotIndex + 1) % frameLength;
	if (setFrequencyToFrame->isScheduled()) {
		cancelEvent(setFrequencyToFrame);
	}
	if (setBackFrequency->isScheduled()) {
		cancelEvent(setBackFrequency);
	}
	//3-23 interference
	//45时隙切换�?~9频段
	if ((currentFrameIndex % 20 >= 1 && currentFrameIndex % 20 <= 9) || currentFrameIndex % 20 == 11) {
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength;
		int nextFrameindex = currentFrameIndex + 1;    //next frame id
		simtime_t setFrequencyTime = (nextFrameindex * frameLength + 45) * slotDuration;
		scheduleAt(setFrequencyTime, setFrequencyToFrame);
		//48时隙切回
		simtime_t setBackFrequencyTime = (nextFrameindex * frameLength + 48) * slotDuration;
		scheduleAt(setBackFrequencyTime, setBackFrequency);
	}
}

//用于干扰节点，进入循环判断产生调�?
void TdmaMac::generateInterfere() {
	if (role != DEAD) {
		EV << "unexpected nodeId to generate interference." << endl;
		error("[TdmaMac::generateInterfere()] stop and check.");
	}
	//仿真开始时间和结束时间
	double startTime = 0.0;
	double endTime = 100.0;
	if (simTime().dbl() >= startTime && simTime().dbl() <= endTime) { //在仿真时间内节点一直工�?
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
		int superFrameindex = currentFrameIndex / 20;    //next frame id
		EV << "current frame index is:" << currentFrameIndex << ",and current superframeindex is:" << superFrameindex << "." << endl;
		int turnOn = interfere[(superFrameindex / 8) % 18];    //计算当前超帧
		EV << "Interfere status is(1-ON/0-OFF):" << turnOn << endl;

		//4-1 规避入网帧产生干�?
		bool isAccess = false;
		if (currentFrameIndex % 10 == 0) {
			isAccess = true;
		}

		if (turnOn == 1 && !isAccess) {
			workStatus = 1;
			createAndSendInterfere();
		} else {
			EV << "inteference has been turn off at this time." << endl;
			workStatus = 0;    //待机状�?
		}
		//连续调用该方�?
		simtime_t setBackFrequencyTime = currentGlobalSlotIndex * slotDuration + 2 * slotDuration;
		scheduleAt(setBackFrequencyTime, startInterferingMsg);
	}
}
//产生干扰�?
Packet* TdmaMac::createInterfereFrame() {
	const char *nodeNameStr = ("nodes" + std::to_string(nodeId)).c_str(); //this nodeId
	MacAddress srcAddress = resolveMacAddress(nodeNameStr);
	MacAddress destBroadcast = MacAddress::BROADCAST_ADDRESS;

	auto interferePkt = makeShared<InterfereFrame>();
	interferePkt->setFcLength(16);
	interferePkt->setFc_type(INTERFERE);
	interferePkt->setSrc(srcAddress);
	interferePkt->setDest(destBroadcast);

	interferePkt->setSrcNodeId(nodeId);

	interferePkt->setChunkLength(B(16));
	interferePkt->enableImplicitChunkSerialization = true;

	Packet *interferePacket = new Packet("INTERFERE", interferePkt);
	auto phyHeader = makeShared<UnitDiskPhyHeader>();
	phyHeader->setChunkLength(B(4));
	phyHeader->setPayloadProtocol(&Protocol::manet);
	interferePacket->insertAtFront(phyHeader);
	interferePacket->insertAtBack(makeShared<inet::ieee80211::Ieee80211MacTrailer>());
	interferePacket->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::manet);
	interferePacket->addTagIfAbsent<MacAddressReq>()->setSrcAddress(srcAddress);
	interferePacket->addTagIfAbsent<MacAddressReq>()->setDestAddress(destBroadcast);

	return interferePacket;
}
//干扰节点产生并发送干扰广播包
void TdmaMac::createAndSendInterfere() {
	MacFrameType frameType = INTERFERE;
	currentTxFrame = dynamic_cast<Packet*>(createPkt(frameType));
	take(currentTxFrame);
	send(currentTxFrame, "lowerLayerOut");
	currentTxFrame = nullptr;
}
//set a global schedule from scheduler
void TdmaMac::setSlotAssignment(vector<int> newSlotAssignment) {
	Enter_Method_Silent
	();
	slotAssignment = newSlotAssignment;

}

//init methods
//by Zhou Yibo
void TdmaMac::initLocalTable() {
	Neigh_Info_Tab.resize(nodeNum);
	Loc_Node_Sta_Tab.resize(nodeNum);
	Neigh_Slt_Rqt_Info_Tab.resize(nodeNum);
	Slt_Rqt_Tab.resize(nodeNum);
	Slt_Rsp_Tab.resize(nodeNum);
	Slt_Usable_Tab.resize(nodeNum);
	Rqt_Ord_Tab.resize(nodeNum);
	//num of tab is the num of normal nodes. -2 means the num of interfere node
	inClusterNode_Tab.resize(nodeNum - 2);

	InitNeighInfoTab();
	InitLocSltAlocTab();
	InitLocNodeStaTab();
	InitNeighSltRqtInfoTab();
	InitSltRqtTab();
	InitSltRspTab();
	InitSltUsableTab();
	InitSltAlocRsltTab();
	InitRqtOrdAlocRsltTab();
	InitRqtOrdTab();
	displayNeighInfoTab();
//        initFRETab();

	initInClusterNodeTab();
}
//动态资源分配算法相关函数， by xjtutzh
//self defined init method
void TdmaMac::InitNeighInfoTab() {
	//先初始整张表
	for (int inode = 0; inode < nodeNum; inode++) {
		Neigh_Info_Tab[inode].IsValid = TAB_INVALID;
		Neigh_Info_Tab[inode].Dist = INVALID_DIST;
		Neigh_Info_Tab[inode].Angle = INVALID_ANGLE;
		Neigh_Info_Tab[inode].nodeLoad = 0;
	}
	vector<vector<int>> clusterNodes = scheduler->getClusterNodes(); //从调度器获取分簇结果

	for (int icluster = 0; icluster < clusterNodes.size(); icluster++) {
		for (int inode = 0; inode < 8; inode++) {
			int nodeIndex = clusterNodes[icluster][inode];    //获取需要初始化邻居关系的节点编�?
			if (nodeId == nodeIndex) {    //更新对应节点的邻居关�?
				EV << "Initial neighinfo tab of nodes[" << nodeIndex << "]" << endl;
				//对当前节点所在分组所有节点进行一次遍历，初始化为该节点的邻居
				for (int ineigh = 0; ineigh < 8; ineigh++) {
					int neighIndex = clusterNodes[icluster][ineigh];  //获取邻居节点编号
					if (nodeId == neighIndex || neighIndex == -1) { //如果是自己的编号或者无效编号，跳过
						continue;
					} else {
						Neigh_Info_Tab[neighIndex].IsValid = TAB_VALID;
						Neigh_Info_Tab[neighIndex].Dist = 100;
						Neigh_Info_Tab[neighIndex].Angle = INVALID_ANGLE;
						Neigh_Info_Tab[neighIndex].nodeLoad = 0;
					}
				}
			}
		}
	}

}
void TdmaMac::InitLocSltAlocTab() {
	for (int islt = 0; islt < SLOTNUM; islt++) {
		Loc_Slt_Aloc_Tab[islt].NodeId = NODE_INVALID;
		Loc_Slt_Aloc_Tab[islt].SndRcvIndc = UNUSE;
		Loc_Slt_Aloc_Tab[islt].Angle = INVALID_ANGLE;
		Loc_Slt_Aloc_Tab[islt].Dist = INVALID_DIST;
	}
}
void TdmaMac::InitLocNodeStaTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Info_Tab[inode].IsValid) {
			Loc_Node_Sta_Tab[inode].IsValid = TAB_VALID;
			memset((void*) &Loc_Node_Sta_Tab[inode].Status, IDL, SLOTNUM);
		} else {
			Loc_Node_Sta_Tab[inode].IsValid = TAB_INVALID;
			memset((void*) &Loc_Node_Sta_Tab[inode].Status, INVALID_VALUE,
			SLOTNUM);
		}
	}
}
void TdmaMac::InitNeighSltRqtInfoTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		Neigh_Slt_Rqt_Info_Tab[inode].IsValid = TAB_INVALID;
		for (uint8_t index = 0; index < SLOTNUM; index++) {
			Neigh_Slt_Rqt_Info_Tab[inode].Status.setNsStatus(index,
			INVALID_VALUE);
		}
		Neigh_Slt_Rqt_Info_Tab[inode].RqtSltNum = INVALID_VALUE;
		Neigh_Slt_Rqt_Info_Tab[inode].NeighNodeNum = INVALID_VALUE;
		Neigh_Slt_Rqt_Info_Tab[inode].IsGPSValid = INVALID_VALUE;
		Neigh_Slt_Rqt_Info_Tab[inode].AbsLoc.setAbsAltitude(INVALID_VALUE);
		Neigh_Slt_Rqt_Info_Tab[inode].AbsLoc.setAbsLatitude(INVALID_VALUE);
		Neigh_Slt_Rqt_Info_Tab[inode].AbsLoc.setAbsLongitude(INVALID_VALUE);
		Neigh_Slt_Rqt_Info_Tab[inode].RelLoc.setReDOA(INVALID_VALUE);
		Neigh_Slt_Rqt_Info_Tab[inode].RelLoc.setReserve(INVALID_VALUE);
	}
}
void TdmaMac::InitSltRqtTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		Slt_Rqt_Tab[inode].IsValid = TAB_INVALID;
		memset((void*) &Slt_Rqt_Tab[inode].IsSltUsable, INVALID_VALUE, SLOTNUM);
	}
}
void TdmaMac::InitSltRspTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		Slt_Rsp_Tab[inode].IsValid = TAB_INVALID;
		memset((void*) &Slt_Rsp_Tab[inode].IsSltUsable, INVALID_VALUE, SLOTNUM);
	}
}
void TdmaMac::InitSltUsableTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		Slt_Usable_Tab[inode].IsValid = TAB_INVALID;
		Slt_Usable_Tab[inode].SltUsableNum = INVALID_VALUE;
		memset((void*) &Slt_Usable_Tab[inode].IsSltUsable, INVALID_VALUE,
		SLOTNUM);
	}
}
void TdmaMac::InitSltAlocRsltTab() {
	memset((void*) &Slt_Aloc_Rslt_Tab.RsltNodeID, NODE_INVALID, SLOTNUM);
}
void TdmaMac::InitRqtOrdAlocRsltTab() {
	memset((void*) &Rqt_Ord_Aloc_Rslt_Tab.OrdSeq, NODE_INVALID, NEIGH_NODENUM);
}
void TdmaMac::InitRqtOrdTab() {
	for (int inode = 0; inode < nodeNum; inode++) {
		Rqt_Ord_Tab[inode].IsValid = TAB_INVALID;
		memset((void*) &Rqt_Ord_Tab[inode].OrdSeq, INVALID_VALUE,
		NEIGH_NODENUM);
		Rqt_Ord_Tab[inode].IsRqtSlt = INVALID_VALUE;
		Rqt_Ord_Tab[inode].RqtSlt = INVALID_VALUE;
	}
}
void TdmaMac::InitRqtOrdTab(int rspNodeId) {
	Rqt_Ord_Tab[rspNodeId].IsValid = TAB_INVALID;
	memset((void*) &Rqt_Ord_Tab[rspNodeId].OrdSeq, INVALID_VALUE,
	NEIGH_NODENUM);
	Rqt_Ord_Tab[rspNodeId].IsRqtSlt = INVALID_VALUE;
	Rqt_Ord_Tab[rspNodeId].RqtSlt = INVALID_VALUE;

}
//gener methods
void TdmaMac::GenSltRqtTab() {    //根据邻居用户请求信息表，计算时隙请求�?
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Slt_Rqt_Info_Tab[inode].IsValid) {
			Slt_Rqt_Tab[inode].IsValid = TAB_VALID;
			uint8_t tempStatus;
			for (int islot = 0; islot < SLOTNUM; islot++) {
				tempStatus = Neigh_Slt_Rqt_Info_Tab[inode].Status.getNsStatus(islot);
				if ((tempStatus == TRA) || (tempStatus == IDL) || (tempStatus == RECB)) {    //发送、空闲和接收阻塞�?
					Slt_Rqt_Tab[inode].IsSltUsable[islot] = SLOT_VALID; //是请求节点的可用时隙
				} else {
					Slt_Rqt_Tab[inode].IsSltUsable[islot] = SLOT_INVALID;
				}
			}
		}
	}
}
void TdmaMac::GenSltRspTab() {    //根据本地节点状态表，计算时隙应答表
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Slt_Rqt_Tab[inode].IsValid) {
			Slt_Rsp_Tab[inode].IsValid = TAB_VALID;    //请求节点发送了SAR�?
			uint8_t tempStatus;
			for (int islot = 0; islot < SLOTNUM; islot++) {
				tempStatus = Loc_Node_Sta_Tab[inode].Status[islot]; //查看本地节点相对于请求节点的时隙状�?
				if ((tempStatus == REC) || (tempStatus == IDL) || (tempStatus == TRAB)) {    //接收、空闲和发送阻塞�?
					Slt_Rsp_Tab[inode].IsSltUsable[islot] = SLOT_VALID;
				} else {
					Slt_Rsp_Tab[inode].IsSltUsable[islot] = SLOT_INVALID;
				}
			}
		}
	}
}
void TdmaMac::GenSltUsableTab() {    //根据时隙请求表及时隙应答表，计算通信节点对可用时隙信息表
	int tempNum = 0;
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Slt_Rqt_Tab[inode].IsValid) {
			Slt_Usable_Tab[inode].IsValid = TAB_VALID;
			for (int islot = 0; islot < SLOTNUM; islot++) {
				if (Slt_Rqt_Tab[inode].IsSltUsable[islot] & Slt_Rsp_Tab[inode].IsSltUsable[islot]) {    //两表状态与
					Slt_Usable_Tab[inode].IsSltUsable[islot] = SLOT_VALID;
					tempNum++;
				} else {
					Slt_Usable_Tab[inode].IsSltUsable[islot] = SLOT_INVALID;
				}
			}
			Slt_Usable_Tab[inode].SltUsableNum = tempNum;
		}
		tempNum = 0;
	}
}
//update methods
void TdmaMac::UpdateLocSltAlocTab(int rspNodeId) {
	if (rspNodeId == nodeId) {    //当前节点为应答节点，更新本地时隙分配�?
		EV << "RSP nodes[" << nodeId << "] update LocSltAlocTab." << endl;
		for (int islot = 0; islot < SLOTNUM; islot++) {
			if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == RECEIVING) { //首先释放所有“接收”时�?
				Loc_Slt_Aloc_Tab[islot].NodeId = NODE_INVALID;
				Loc_Slt_Aloc_Tab[islot].SndRcvIndc = UNUSE;
				Loc_Slt_Aloc_Tab[islot].Angle = INVALID_ANGLE;
				Loc_Slt_Aloc_Tab[islot].Dist = INVALID_DIST;
			}
		}
		//然后按照时隙分配结果表更�?
		for (int islot = 0; islot < SLOTNUM; islot++) {
			//node is valid && node is neigh
			if (Slt_Aloc_Rslt_Tab.RsltNodeID[islot] != NODE_INVALID) {
				if (Neigh_Info_Tab[Slt_Aloc_Rslt_Tab.RsltNodeID[islot]].IsValid) { //更新该时隙为向该节点接收
					Loc_Slt_Aloc_Tab[islot].NodeId = Slt_Aloc_Rslt_Tab.RsltNodeID[islot];
					Loc_Slt_Aloc_Tab[islot].SndRcvIndc = RECEIVING;
					Loc_Slt_Aloc_Tab[islot].Angle = Neigh_Info_Tab[Slt_Aloc_Rslt_Tab.RsltNodeID[islot]].Angle;
					Loc_Slt_Aloc_Tab[islot].Dist = Neigh_Info_Tab[Slt_Aloc_Rslt_Tab.RsltNodeID[islot]].Dist;
				}
			}
		}
	} else {    //其余请求节点更新本地时隙分配�?
		EV << "NO-RSP nodes[" << nodeId << "] update LocSltAlocTab." << endl;
		for (int islot = 0; islot < SLOTNUM; islot++) {
			if ((Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) && (Loc_Slt_Aloc_Tab[islot].NodeId == rspNodeId)) { //释放向所有“应答节点”的“发送”时�?
				Loc_Slt_Aloc_Tab[islot].NodeId = NODE_INVALID;
				Loc_Slt_Aloc_Tab[islot].SndRcvIndc = UNUSE;
				Loc_Slt_Aloc_Tab[islot].Angle = INVALID_ANGLE;
				Loc_Slt_Aloc_Tab[islot].Dist = INVALID_DIST;
			}
		}
		if (Neigh_Info_Tab[rspNodeId].IsValid) {    //应答节点是邻居节�?
			for (int islot = 0; islot < SLOTNUM; islot++) {    //根据时隙分配结果表更�?
				if (Slt_Aloc_Rslt_Tab.RsltNodeID[islot] == nodeId) { //当前时隙分配给了本节�?
					Loc_Slt_Aloc_Tab[islot].NodeId = rspNodeId;   //更新为向当前应答节点发�?
					Loc_Slt_Aloc_Tab[islot].SndRcvIndc = TRANSMITTING;
					Loc_Slt_Aloc_Tab[islot].Angle = Neigh_Info_Tab[rspNodeId].Angle;
					Loc_Slt_Aloc_Tab[islot].Dist = Neigh_Info_Tab[rspNodeId].Dist;
				}

			}
		}
	}
}
void TdmaMac::UpdateLocNodeStaTab() {
	int inode = 0;
	int jnode = 0;
	int islot = 0;
	uint8_t buf_sndrecv[SLOTNUM] = { 0 };
	uint8_t buf_occupy[SLOTNUM] = { 0 };
	for (inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Info_Tab[inode].IsValid) {    //仅更新为有效邻居节点的条�?
			//update buf_sndrecv
			for (islot = 0; islot < SLOTNUM; islot++) {          //根据收发指示，确定收发状�?
				//只考虑节点状态，不考虑距离和角�?
				if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == RECEIVING) {
					buf_sndrecv[islot] = REC;
				} else if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
					buf_sndrecv[islot] = TRA;
				} else {
					buf_sndrecv[islot] = UNUSE;
				}
			}
			//update buf_occupy
			for (islot = 0; islot < SLOTNUM; islot++) {        //根据节点状态规则，确定占用状�?
				if (buf_sndrecv[islot] == TRA) {
					if (Loc_Slt_Aloc_Tab[islot].NodeId != inode) { //对节点inode而言，本节点为发送阻塞�?
						buf_occupy[islot] = TRAO;
					} else {                //否则为发送�?
						buf_occupy[islot] = buf_sndrecv[islot];
					}
				} else {
					buf_occupy[islot] = buf_sndrecv[islot];
				}
			}
			//update block status, reference to docx
			for (islot = 0; islot < SLOTNUM; islot++) {
				if (buf_occupy[islot] == UNUSE) {                //未使用状�?
					if (islot == 0) {                //left boundry
						if (buf_occupy[islot + 1] == REC) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if (buf_occupy[islot + 1] == TRAO) {
							if (Neigh_Info_Tab[inode].Dist < Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot + 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if (buf_occupy[islot + 1] == TRA) {
							Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if (buf_occupy[islot + 1] == UNUSE) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						}
					} else if (islot == 39) {                //right boundry
						if (buf_occupy[islot - 1] == REC) {
							Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
						} else if (buf_occupy[islot - 1] == TRAO) {
							if (Neigh_Info_Tab[inode].Dist > Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot - 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if (buf_occupy[islot - 1] == TRA) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if (buf_occupy[islot - 1] == UNUSE) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						}
					} else {                //middle part
						if ((buf_occupy[islot - 1] == REC) && (buf_occupy[islot + 1] == REC)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
						} else if ((buf_occupy[islot - 1] == REC) && (buf_occupy[islot + 1] == TRAO)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
						} else if ((buf_occupy[islot - 1] == REC) && (buf_occupy[islot + 1] == TRA)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
						} else if ((buf_occupy[islot - 1] == REC) && (buf_occupy[islot + 1] == UNUSE)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
						}

						else if ((buf_occupy[islot - 1] == TRAO) && (buf_occupy[islot + 1] == REC)) {
							if (Neigh_Info_Tab[inode].Dist > Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot - 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if ((buf_occupy[islot - 1] == TRAO) && (buf_occupy[islot + 1] == TRAO)) {
							if ((Neigh_Info_Tab[inode].Dist <= Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot - 1].NodeId].Dist)
									&& (Neigh_Info_Tab[inode].Dist >= Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot + 1].NodeId].Dist))
								Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
						} else if ((buf_occupy[islot - 1] == TRAO) && (buf_occupy[islot + 1] == TRA)) {
							if (Neigh_Info_Tab[inode].Dist > Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot - 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if ((buf_occupy[islot - 1] == TRAO) && (buf_occupy[islot + 1] == UNUSE)) {
							if (Neigh_Info_Tab[inode].Dist > Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot - 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = TRAB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						}

						else if ((buf_occupy[islot - 1] == TRA) && (buf_occupy[islot + 1] == REC)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if ((buf_occupy[islot - 1] == TRA) && (buf_occupy[islot + 1] == TRAO)) {
							if (Neigh_Info_Tab[inode].Dist < Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot + 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if ((buf_occupy[islot - 1] == TRA) && (buf_occupy[islot + 1] == TRA)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if ((buf_occupy[islot - 1] == TRA) && (buf_occupy[islot + 1] == UNUSE)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						}

						else if ((buf_occupy[islot - 1] == UNUSE) && (buf_occupy[islot + 1] == REC)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						} else if ((buf_occupy[islot - 1] == UNUSE) && (buf_occupy[islot + 1] == TRAO)) {
							if (Neigh_Info_Tab[inode].Dist < Neigh_Info_Tab[Loc_Slt_Aloc_Tab[islot + 1].NodeId].Dist)
								Loc_Node_Sta_Tab[inode].Status[islot] = RTB;
							else
								Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if ((buf_occupy[islot - 1] == UNUSE) && (buf_occupy[islot + 1] == TRA)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = RECB;
						} else if ((buf_occupy[islot - 1] == UNUSE) && (buf_occupy[islot + 1] == UNUSE)) {
							Loc_Node_Sta_Tab[inode].Status[islot] = IDL;
						}
					}
				} else {                //already assigned
					Loc_Node_Sta_Tab[inode].Status[islot] = buf_occupy[islot];
				}
			}
		}
	}
}

bool TdmaMac::hasDataGrant() {
	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			return true;
		}
	}
	return false;
}

bool TdmaMac::hasDataFutureGrant() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;

	EV << "CurrentSlotIndex: " << currentSlotIndex << " (" << currentGlobalSlotIndex << ")" << endl;

	for (int islot = startIndex; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			EV << "Next grant @ slot " << islot << endl;
			return true;
		}
	}

	EV << "No future grant, will wait until next scheduling" << endl;
	return false;
}

//check locSltAlocTab to find slot to send
simtime_t TdmaMac::getSlotInFrameToTransmit() {
	int currentFrameIndex = getCurrentFrameIndex();
	int nextFrameindex = currentFrameIndex + 1;                //next frame id

	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			int rspNodeId = Loc_Slt_Aloc_Tab[islot].NodeId;
			if (Neigh_Info_Tab[rspNodeId].IsValid) {
				return (nextFrameindex * frameLength + islot) * slotDuration;
			}
		}
	}

	throw cRuntimeError("TdmaMac thinks we have a grant but can't find it");
	return 0;
}

simtime_t TdmaMac::getNextSlotToTransmit() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
	double currentSlotIndex = currentGlobalSlotIndex % frameLength;
	int startIndex = currentSlotIndex + 1;

	// Loop through the schedule and see if there is a grant
	for (int islot = startIndex; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			int rspNodeId = Loc_Slt_Aloc_Tab[islot].NodeId;
			if (Neigh_Info_Tab[rspNodeId].IsValid) {
				return (currentGlobalSlotIndex + islot - currentSlotIndex) * slotDuration;
			}
		}
	}

	throw cRuntimeError("TdmaMac thinks we have a next grant but can't find it");
	return 0;
}

//get node load
int TdmaMac::getLoad() {
	int mtuSize = 80;
	int numPkts = getLoadNums(1);
	//    return (numPkts * mtuSize);
	return numPkts;
}

int TdmaMac::getLoadNums(int mode) {
	if (isClusterHead(nodeId) && mode != 0) {
		//基础队列负载
		int numPkts = 0;
		numPkts = txQueue->getNumPackets() + headHopQueue.getLength();
		//优先数据队列负载
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			numPkts += dataQueues[iqueue]->getLength();
			numPkts += dataHeadHopQueues[iqueue]->getLength();
		}
		double currentTime = simTime().dbl();
		int currentGlobalSlotIndex = ceil(currentTime / slotDuration);
		int currentFrameIndex = currentGlobalSlotIndex / frameLength - 1;
//		std::cout << "currentFrameIndex: " << currentFrameIndex << "  ";
//        std::cout<<" nodeId: "<<nodeId<<" ||numPkts: "<<numPkts<<endl;
		return numPkts;
	} else if (mode == 0) {
		//基础队列负载
		int numPkts = txQueue->getNumPackets() + hopQueue.getLength();
		//优先数据队列负载
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			numPkts += dataQueues[iqueue]->getLength();
			numPkts += dataHopQueues[iqueue]->getLength();
		}
		return numPkts;
	} else if (mode == 1) {
		int numPkts = txQueue->getNumPackets() + headHopQueue.getLength() + hopQueue.getLength();
		//优先数据队列负载
		for (int iqueue = 0; iqueue < PRIORITY_NUM - 1; iqueue++) {
			numPkts += dataQueues[iqueue]->getLength();
			numPkts += dataHeadHopQueues[iqueue]->getLength();
			numPkts += dataHopQueues[iqueue]->getLength();
		}
		return numPkts;
	} else {
		return 0;
	}
}

//check wether nodeId is in neighTab
bool TdmaMac::isNeigh(int neighNodeId) {
	const char *nodeMacStr = ("nodes" + std::to_string(neighNodeId)).c_str();
	MacAddress nodeMacAddr = resolveMacAddress(nodeMacStr);

	map<MacAddress, int>::iterator it = nodeLoadTab.find(nodeMacAddr);
	if (it != nodeLoadTab.end()) {
		return true;
	}
	return false;
}

//calculate neigh nums
int TdmaMac::calculNeighNum() {
	int neighNodeNum = nodeLoadTab.size();
	return neighNodeNum;
}

int TdmaMac::CalNeighNodeNum() {
	int neighNum = 0;
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Info_Tab[inode].IsValid) {
			neighNum++;
		}
	}
	return neighNum;
}

//get current SAA node id, WARNING: can only be revoked when sending SAA
int TdmaMac::getCurrentSAANodeId() {
	//get current slot index
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	int currentFrameSlotIndex = currentGlobalSlotIndex % 50;
	if (currentFrameSlotIndex < 43) {             //the former node in SAA frame
		return schedule[41];
	}
	return schedule[43];
}

void TdmaMac::displayLocSltAlocTab() {
	EV << "---------------+SltAloc of nodes[" << nodeId << "]+--------------" << endl;
	EV << "---------------+-----------------+--------------" << endl;
	EV << "       SLOT    |      nodeId     |      S/R     " << endl;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		EV << "       " << islot << "    |      " << (int) (Loc_Slt_Aloc_Tab[islot].NodeId) << "     |      "
					<< (int) (Loc_Slt_Aloc_Tab[islot].SndRcvIndc) << "     " << endl;
	}
	EV << "---------------+-----------------+--------------" << endl;
}

void TdmaMac::displaySltAlocRsltTab() {
	std::cout << "---------------+SltAlocRslt of nodes[" << nodeId << "]+--------------" << endl;
	std::cout << "---------------+-----------------" << endl;
	std::cout << "       SLOT    |      nodeId     " << endl;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		std::cout << "       " << islot << "    |      " << (int) (Slt_Aloc_Rslt_Tab.RsltNodeID[islot]) << "     " << endl;
	}
	std::cout << "---------------+-----------------" << endl;
}

void TdmaMac::displayNeighInfoTab() {
	EV << "-------------------------------------------------------------------------" << endl;
	EV << "---------------+NeighInfo of nodes[" << nodeId << "]+--------------" << endl;
	EV << "---------------+-----------------+-----------------+-----------------" << endl;
	EV << "     nodeId    |      dist       |      angle      |      load       " << endl;
	for (int inode = 0; inode < nodeNum; inode++) {
		if (Neigh_Info_Tab[inode].IsValid == TAB_VALID) {
			EV << "     " << inode << "    |      " << Neigh_Info_Tab[inode].Dist << "       |      " << Neigh_Info_Tab[inode].Angle
						<< "      |      " << Neigh_Info_Tab[inode].nodeLoad << "       " << endl;
		}
	}
	EV << "-------------------------------------------------------------------------" << endl;
}

double TdmaMac::getLocSlotUsage() {
	double currSlotUsage = 0.0;
	int totalSlots = 32;
	int currUsedSlots = 0;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == RECEIVING || Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			currUsedSlots++;
		}
	}
	return ((double) currUsedSlots / totalSlots);
}

void TdmaMac::bubbleSlotUsage() {
	double currUsage = getLocSlotUsage();
	if (currUsage > 0) {
		char slotUsageBuf[40];
		sprintf(slotUsageBuf, "%.2f %%,[%d]", getLocSlotUsage() * 100, assignedFrequency);
		//        sprintf(slotUsageBuf,"%.2f %%---%d",getLocSlotUsage()*100,assignedFrequency);
		cModule *currNodeModule = retrieveNode(nodeId);
		currNodeModule->getDisplayString().setTagArg("t", 0, slotUsageBuf);
		//        error("check slot usage");
	}
}

void TdmaMac::BRPSltAlocAlgorithm(double BlkPercent) {
    EV<<"[BRP handler] RSP nodes["<<nodeId<<"] invoking BRP algorithm."<<endl;

    // ===================== 内存优化：使�?vector 替代 VLA =====================
    // 1. 避免栈溢出（VLA在栈上分配，nodeNum大时可能溢出�?
    // 2. 自动内存管理，无需手动释放
    // 3. 符合C++标准（VLA是C99特性，非标准C++�?

    // 检查是否有任何请求节点（提前返回，避免不必要的内存分配�?
    bool hasRqtNode = false;
    for (int node_index = 0; node_index < nodeNum; node_index++) {
        if (Neigh_Slt_Rqt_Info_Tab[node_index].IsValid) {
            hasRqtNode = true;
            break;
        }
    }
    if (!hasRqtNode)
        return;

    // 使用 vector 替代 VLA，内存在堆上分配
    std::vector<int> X_RqtNodeArry(nodeNum, -1);           // 请求节点编号集合
    std::vector<int> Y_UsableSltNum(nodeNum, -1);          // 每个请求节点可用时隙数目
    std::vector<std::vector<int>> G_UsableSltNo(nodeNum, std::vector<int>(SLOTNUM-1, -1)); // 可用时隙编号集合
    std::vector<int> P_RemainSltNum(nodeNum, -1);          // 未分配时隙数�?
    std::vector<int> Q_RqstSltNum(nodeNum, -1);            // 请求时隙数目
    std::vector<double> S_RemainPercent(nodeNum, -1.0);    // 剩余未分配时隙百分比
    std::vector<int> a_Blk(nodeNum, -1);                   // Block分配时应分配的时隙数�?
    std::vector<std::vector<int>> Blk_SltAllocRslt(nodeNum, std::vector<int>(SLOTNUM-1, -1)); // Block阶段分配结果

    // OyO阶段辅助数组
    std::vector<int> S_MaxValIndex(nodeNum, -1);
    std::vector<int> Q_MaxValIndex(nodeNum, -1);
    std::vector<int> Y_MinValIndex(nodeNum, -1);

    struct NodeUsblSltBlock B_UsblSltBlk;
    memset(&B_UsblSltBlk, -1, sizeof(B_UsblSltBlk));

    int M_RqtNodeNum = 0;  // 总请求节点数�?
    int N_RqtNodeNum = 0;  // 当前待处理请求节点数�?

    // 收集有效请求节点信息
    for (int node_index = 0; node_index < nodeNum; node_index++) {
        if (Slt_Usable_Tab[node_index].IsValid &&
            Neigh_Slt_Rqt_Info_Tab[node_index].RqtSltNum > 0) {

            X_RqtNodeArry[M_RqtNodeNum] = node_index;
            Y_UsableSltNum[M_RqtNodeNum] = Slt_Usable_Tab[node_index].SltUsableNum;

            int idx = 0;
            for (int slot_index = 0; slot_index < SLOTNUM-1; slot_index++) {
                if (Slt_Usable_Tab[node_index].IsSltUsable[slot_index]) {
                    G_UsableSltNo[M_RqtNodeNum][idx++] = slot_index;
                }
            }

            P_RemainSltNum[M_RqtNodeNum] = Neigh_Slt_Rqt_Info_Tab[node_index].RqtSltNum;
            Q_RqstSltNum[M_RqtNodeNum] = Neigh_Slt_Rqt_Info_Tab[node_index].RqtSltNum;
            S_RemainPercent[M_RqtNodeNum] = 1.0;
            a_Blk[M_RqtNodeNum] = std::max(2, static_cast<int>(floor(Q_RqstSltNum[M_RqtNodeNum] * BlkPercent)));
            M_RqtNodeNum++;
        }
    }

    if (M_RqtNodeNum == 0)
        return;

    N_RqtNodeNum = M_RqtNodeNum;

    ////////////////*Begin Block(B) slot allocation*///////////////////
    // Step 1: 使用 std::sort 替代冒泡排序（O(n log n) vs O(n²)�?
    std::vector<int> sortedIndices(M_RqtNodeNum);
    std::iota(sortedIndices.begin(), sortedIndices.end(), 0);
    std::sort(sortedIndices.begin(), sortedIndices.end(),
              [&Q_RqstSltNum](int a, int b) {
                  return Q_RqstSltNum[a] > Q_RqstSltNum[b];
              });


    int sortedIdx = 0;
    while (N_RqtNodeNum > 0 && sortedIdx < M_RqtNodeNum) {
        // Step 2: 获取当前处理的节点（按请求数量从大到小）
        int CurntItemId = sortedIndices[sortedIdx++];
        int CurntNodeID = X_RqtNodeArry[CurntItemId];

        if (Y_UsableSltNum[CurntItemId] == 0) {
            N_RqtNodeNum--;
            continue;
        }

        // Step 3,4: 构建可用时隙�?
        int blk_cnt = 0;
        B_UsblSltBlk.UsblSltBlk[blk_cnt].BeginIndic = G_UsableSltNo[CurntItemId][0];

        // 遍历可用时隙，识别连续块（修复：避免越界访问�?
        for (int arry_index = 0; arry_index < Y_UsableSltNum[CurntItemId]; arry_index++) {
            // 检查是否是最后一个元素，或者下一个时隙不连续
            bool isLastSlot = (arry_index == Y_UsableSltNum[CurntItemId] - 1);
            bool isConsecutive = !isLastSlot &&
                ((G_UsableSltNo[CurntItemId][arry_index] + 1) == G_UsableSltNo[CurntItemId][arry_index + 1]);

            if (isConsecutive) {
                continue;  // 连续时隙，继续累�?
            } else {
                // 块结束：记录当前块信�?
                B_UsblSltBlk.UsblSltBlk[blk_cnt].EndIndic = G_UsableSltNo[CurntItemId][arry_index];
                B_UsblSltBlk.UsblSltBlk[blk_cnt].BlkSize = B_UsblSltBlk.UsblSltBlk[blk_cnt].EndIndic - B_UsblSltBlk.UsblSltBlk[blk_cnt].BeginIndic + 1;
                B_UsblSltBlk.UsblSltBlk[blk_cnt].UsblFlag = (B_UsblSltBlk.UsblSltBlk[blk_cnt].BlkSize > 1) ? EFCT_BLKALLOC : UNEFCT_BLKALLOC;
                blk_cnt++;

                // 如果不是最后一个元素，开始新�?
                if (!isLastSlot) {
                    B_UsblSltBlk.UsblSltBlk[blk_cnt].BeginIndic = G_UsableSltNo[CurntItemId][arry_index + 1];
                }
            }
        }
        B_UsblSltBlk.TotlBlkNum = blk_cnt;

        // Step 5: 匹配合适的时隙块进行分�?
        bool IsEqlBlkExist = false, IsOverBlkExist = false;
        int allocatedSize = 0;

        // 5a: 精确匹配
        for (int arry_index = 0; arry_index < B_UsblSltBlk.TotlBlkNum && !IsEqlBlkExist; arry_index++) {
            if (B_UsblSltBlk.UsblSltBlk[arry_index].UsblFlag == EFCT_BLKALLOC &&
                B_UsblSltBlk.UsblSltBlk[arry_index].BlkSize == a_Blk[CurntItemId]) {
                IsEqlBlkExist = true;
                allocatedSize = a_Blk[CurntItemId];
                for (int idx = 0; idx < allocatedSize; idx++) {
                    Blk_SltAllocRslt[CurntItemId][idx] = B_UsblSltBlk.UsblSltBlk[arry_index].BeginIndic + idx;
                }
            }
        }

        // 5b: 过分配匹�?
        if (!IsEqlBlkExist) {
            for (int arry_index = 0; arry_index < B_UsblSltBlk.TotlBlkNum && !IsOverBlkExist; arry_index++) {
                if (B_UsblSltBlk.UsblSltBlk[arry_index].UsblFlag == EFCT_BLKALLOC &&
                    B_UsblSltBlk.UsblSltBlk[arry_index].BlkSize > a_Blk[CurntItemId]) {
                    IsOverBlkExist = true;
                    allocatedSize = a_Blk[CurntItemId];
                    for (int idx = 0; idx < allocatedSize; idx++) {
                        Blk_SltAllocRslt[CurntItemId][idx] = B_UsblSltBlk.UsblSltBlk[arry_index].BeginIndic + idx;
                    }
                }
            }
        }

        // 5c: 组合分配（无足够大的单个块）
        if (!IsEqlBlkExist && !IsOverBlkExist) {
            // 按块大小排序（使�?std::sort�?
            std::vector<int> blkIndices(B_UsblSltBlk.TotlBlkNum);
            std::iota(blkIndices.begin(), blkIndices.end(), 0);
            std::sort(blkIndices.begin(), blkIndices.end(),
                      [&B_UsblSltBlk](int a, int b) {
                          return B_UsblSltBlk.UsblSltBlk[a].BlkSize > B_UsblSltBlk.UsblSltBlk[b].BlkSize;
                      });

            int temp_size = 0;
            for (int i = 0; i < static_cast<int>(blkIndices.size()); i++) {
                int blkIdx = blkIndices[i];
                if (B_UsblSltBlk.UsblSltBlk[blkIdx].UsblFlag != EFCT_BLKALLOC) break;

                int prevSize = temp_size;
                temp_size += B_UsblSltBlk.UsblSltBlk[blkIdx].BlkSize;

                if (temp_size <= a_Blk[CurntItemId]) {
                    for (int idx = 0; idx < B_UsblSltBlk.UsblSltBlk[blkIdx].BlkSize; idx++) {
                        Blk_SltAllocRslt[CurntItemId][prevSize + idx] = B_UsblSltBlk.UsblSltBlk[blkIdx].BeginIndic + idx;
                    }
                    if (temp_size == a_Blk[CurntItemId]) break;
                } else {
                    temp_size = prevSize;
                    break;
                }
            }
            allocatedSize = temp_size;
        }

        // 更新所有节点的可用时隙集合（从分配的时隙中移除�?
        if (allocatedSize > 0) {
            for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
                for (int alloc_idx = 0; alloc_idx < allocatedSize; alloc_idx++) {
                    int allocatedSlot = Blk_SltAllocRslt[CurntItemId][alloc_idx];
                    if (allocatedSlot == -1) continue;

                    // 使用 std::find �?erase 模式（vector更高效的删除方式�?
                    for (int slot_index = 0; slot_index < Y_UsableSltNum[node_index]; slot_index++) {
                        if (G_UsableSltNo[node_index][slot_index] == allocatedSlot) {
                            // 向前移动后续元素
                            for (int k = slot_index; k < SLOTNUM-2; k++) {
                                G_UsableSltNo[node_index][k] = G_UsableSltNo[node_index][k+1];
                            }
                            G_UsableSltNo[node_index][SLOTNUM-2] = -1;
                            Y_UsableSltNum[node_index]--;
                            break;
                        }
                    }
                }
            }
            P_RemainSltNum[CurntItemId] -= allocatedSize;
            S_RemainPercent[CurntItemId] = static_cast<double>(P_RemainSltNum[CurntItemId]) / Q_RqstSltNum[CurntItemId];
        }

        // Step 6: 准备下一个节�?
        N_RqtNodeNum--;
        memset(&B_UsblSltBlk, -1, sizeof(B_UsblSltBlk));
    }

    /////////////*Begin Remaining Percent(RP) slot allocation*/////////////////////
    N_RqtNodeNum = M_RqtNodeNum;
    for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
        if (P_RemainSltNum[node_index] <= 0 || Y_UsableSltNum[node_index] <= 0) {
            N_RqtNodeNum--;
            P_RemainSltNum[node_index] = -1;
            S_RemainPercent[node_index] = -1;
            Y_UsableSltNum[node_index] = -1;
            std::fill(G_UsableSltNo[node_index].begin(), G_UsableSltNo[node_index].end(), -1);
        }
    }

    while (N_RqtNodeNum > 0) {
        // 选择待分配节点（优先级：S最�?-> Q最�?-> Y最�?-> ID最小）
        int X_OyOSel = -1;
        double S_OyOMax = -1.0;
        int S_OyOMaxNum = 0;
        bool Is_S_Empty = true;

        // 检查S是否为空集，并找最大S
        for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
            if (S_RemainPercent[node_index] != -1) {
                Is_S_Empty = false;
                if (S_RemainPercent[node_index] > S_OyOMax) {
                    S_OyOMax = S_RemainPercent[node_index];
                }
            }
        }

        if (Is_S_Empty) break;  // S为空�?

        // 收集S最大值的节点
        S_OyOMaxNum = 0;
        for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
            if (S_RemainPercent[node_index] == S_OyOMax) {
                S_MaxValIndex[S_OyOMaxNum++] = node_index;
            }
        }

        if (S_OyOMaxNum == 1) {
            X_OyOSel = X_RqtNodeArry[S_MaxValIndex[0]];
        } else {
            // 找Q最�?
            int Q_OyOMax = Q_RqstSltNum[S_MaxValIndex[0]];
            for (int i = 1; i < S_OyOMaxNum; i++) {
                if (Q_RqstSltNum[S_MaxValIndex[i]] > Q_OyOMax) {
                    Q_OyOMax = Q_RqstSltNum[S_MaxValIndex[i]];
                }
            }

            int Q_OyOMaxNum = 0;
            for (int i = 0; i < S_OyOMaxNum; i++) {
                if (Q_RqstSltNum[S_MaxValIndex[i]] == Q_OyOMax) {
                    Q_MaxValIndex[Q_OyOMaxNum++] = S_MaxValIndex[i];
                }
            }

            if (Q_OyOMaxNum == 1) {
                X_OyOSel = X_RqtNodeArry[Q_MaxValIndex[0]];
            } else {
                // 找Y最�?
                int Y_OyOMin = Y_UsableSltNum[Q_MaxValIndex[0]];
                for (int i = 1; i < Q_OyOMaxNum; i++) {
                    if (Y_UsableSltNum[Q_MaxValIndex[i]] < Y_OyOMin) {
                        Y_OyOMin = Y_UsableSltNum[Q_MaxValIndex[i]];
                    }
                }

                int Y_OyOMinNum = 0;
                for (int i = 0; i < Q_OyOMaxNum; i++) {
                    if (Y_UsableSltNum[Q_MaxValIndex[i]] == Y_OyOMin) {
                        Y_MinValIndex[Y_OyOMinNum++] = Q_MaxValIndex[i];
                    }
                }

                if (Y_OyOMinNum == 1) {
                    X_OyOSel = X_RqtNodeArry[Y_MinValIndex[0]];
                } else {
                    // 找ID最�?
                    int X_MinNodeID = X_RqtNodeArry[Y_MinValIndex[0]];
                    for (int i = 1; i < Y_OyOMinNum; i++) {
                        if (X_RqtNodeArry[Y_MinValIndex[i]] < X_MinNodeID) {
                            X_MinNodeID = X_RqtNodeArry[Y_MinValIndex[i]];
                        }
                    }
                    X_OyOSel = X_MinNodeID;
                }
            }
        }

        if (X_OyOSel == -1) break;

        // 为选中的节点分配一个时�?
        int CurntItemId = -1;
        for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
            if (X_RqtNodeArry[node_index] == X_OyOSel) {
                CurntItemId = node_index;
                break;
            }
        }

        // 安全检查：确保选中的节点有可用时隙
        if (CurntItemId == -1 || Y_UsableSltNum[CurntItemId] <= 0) {
            // 异常情况：标记该节点为完成并继续
            if (CurntItemId != -1) {
                P_RemainSltNum[CurntItemId] = -1;
                S_RemainPercent[CurntItemId] = -1;
                Y_UsableSltNum[CurntItemId] = -1;
            }
            continue;
        }

        int CurntSltID = G_UsableSltNo[CurntItemId][0];
        Slt_Aloc_Rslt_Tab.RsltNodeID[CurntSltID] = X_OyOSel;

        // 从当前节点的可用时隙中移�?
        for (int slot_index = 0; slot_index < SLOTNUM-2; slot_index++) {
            G_UsableSltNo[CurntItemId][slot_index] = G_UsableSltNo[CurntItemId][slot_index+1];
        }
        G_UsableSltNo[CurntItemId][SLOTNUM-2] = -1;
        Y_UsableSltNum[CurntItemId]--;
        P_RemainSltNum[CurntItemId]--;
        S_RemainPercent[CurntItemId] = static_cast<double>(P_RemainSltNum[CurntItemId]) / Q_RqstSltNum[CurntItemId];

        // 从所有其他节点的可用时隙中移�?
        for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
            if (Y_UsableSltNum[node_index] > 0) {
                for (int slot_index = 0; slot_index < Y_UsableSltNum[node_index]; slot_index++) {
                    if (G_UsableSltNo[node_index][slot_index] == CurntSltID) {
                        for (int k = slot_index; k < SLOTNUM-2; k++) {
                            G_UsableSltNo[node_index][k] = G_UsableSltNo[node_index][k+1];
                        }
                        G_UsableSltNo[node_index][SLOTNUM-2] = -1;
                        Y_UsableSltNum[node_index]--;
                        break;
                    }
                }
            }
        }

        // 检查已完成分配的节点（P<=0 表示需求已满足，Y<=0 表示无可用时隙）
        for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
            if ((P_RemainSltNum[node_index] <= 0 || Y_UsableSltNum[node_index] <= 0) &&
                S_RemainPercent[node_index] != -1) {  // 避免重复计数
                N_RqtNodeNum--;
                P_RemainSltNum[node_index] = -1;
                S_RemainPercent[node_index] = -1;
                Y_UsableSltNum[node_index] = -1;
                std::fill(G_UsableSltNo[node_index].begin(), G_UsableSltNo[node_index].end(), -1);
            }
        }

        // 重置辅助数组
        std::fill(S_MaxValIndex.begin(), S_MaxValIndex.end(), -1);
        std::fill(Q_MaxValIndex.begin(), Q_MaxValIndex.end(), -1);
        std::fill(Y_MinValIndex.begin(), Y_MinValIndex.end(), -1);
    }

    /////////////*Generate Slt_Aloc_Rslt_Tab（时隙分配结果表�?/////////////////////
    for (int node_index = 0; node_index < M_RqtNodeNum; node_index++) {
        for (int slot_index = 0; slot_index < SLOTNUM-1; slot_index++) {
            if (Blk_SltAllocRslt[node_index][slot_index] != -1) {
                Slt_Aloc_Rslt_Tab.RsltNodeID[Blk_SltAllocRslt[node_index][slot_index]] = X_RqtNodeArry[node_index];
            } else {
                break;
            }
        }
    }

    for (int index = 0; index < 10; index++) {
        EV<<"[BRP handler] nodes["<<nodeId<<"] done assigning slots to nodes!"<<endl;
    }
//    std::cout << "BRPSlt  displaySltAlocRsltTab" << endl;
//    displaySltAlocRsltTab();
}
int TdmaMac::callPyForDecision(int array[]) {
	PyObject *pModule = NULL;
	PyObject *pFunc = NULL;
	PyObject *pArg = NULL;
	PyObject *pReturn = NULL;
	PyRun_SimpleString("import os,sys");
	PyRun_SimpleString("sys.path.append('D:/ProgramData/omnetpp-5.6.2/OMNetWorkspace/tdma-origin/src/pyModule/')");
	pModule = PyImport_ImportModule("decision"); //这里是要调用的python文件�?
	if (!pModule) {
		cout << "import python module for decision failed." << endl;
		return 0;
	}
	pFunc = PyObject_GetAttrString(pModule, "decision"); //这里是要调用的python函数�?
	if (!pFunc) {
		cout << "import python decision func failed." << endl;
		return 0;
	}
	PyObject *PyList = PyList_New(80); //定义一个与数组等长的PyList对象数组
	PyObject *ArgList = PyTuple_New(1); //定义一个Tuple对象，Tuple对象的长度与Python函数参数个数一直，上面Python参数个数�?，所以这里给的长度为1
	for (int i = 0; i < PyList_Size(PyList); i++)
		PyList_SetItem(PyList, i, PyLong_FromLong(array[i])); //给PyList对象的每个元素赋�?
	PyTuple_SetItem(ArgList, 0, PyList); //将PyList对象放入PyTuple对象�?
	pReturn = PyEval_CallObject(pFunc, ArgList); //调用函数

	//将返回值转换为int类型
	int result;
	PyArg_Parse(pReturn, "i", &result); //i表示转换成int型变�?
	return result;
	//    Py_Finalize();//调用Py_Finalize，这个根Py_Initialize相对应的�?
	//    throw cRuntimeError("TdmaMac:stop here and check");
}

void TdmaMac::callPyForPrediction(int array[]) {
	PyObject *pModule = NULL;
	PyObject *pFunc = NULL;
	PyObject *pArg = NULL;
	PyObject *pReturn = NULL;
	PyRun_SimpleString("import os,sys");
	PyRun_SimpleString("sys.path.append('D:/ProgramData/omnetpp-5.6.2/OMNetWorkspace/tdma-origin/src/pyModule')");
	pModule = PyImport_ImportModule("predict");    //这里是要调用的python文件�?
	if (!pModule) {
		cout << "import python module for prediction failed." << endl;
		return;
	}
	pFunc = PyObject_GetAttrString(pModule, "predict");    //这里是要调用的python函数�?
	if (!pFunc) {
		cout << "import python predict  func failed." << endl;
		return;
	}
	PyObject *PyList = PyList_New(200);    //定义一个与数组等长的PyList对象数组
	PyObject *ArgList = PyTuple_New(1); //定义一个Tuple对象，Tuple对象的长度与Python函数参数个数一直，上面Python参数个数�?，所以这里给的长度为1
	for (int i = 0; i < PyList_Size(PyList); i++)
		PyList_SetItem(PyList, i, PyLong_FromLong(array[i])); //给PyList对象的每个元素赋�?
	PyTuple_SetItem(ArgList, 0, PyList);    //将PyList对象放入PyTuple对象�?
	pReturn = PyEval_CallObject(pFunc, ArgList);    //调用函数

	int tmp[10];
	if (PyList_Check(pReturn)) { //检查是否为List对象
		//        printf("返回的结果result�?");
		int SizeOfList = PyList_Size(pReturn);        //List对象的大小，这里SizeOfList =
		for (int i = 0; i < 10; i++) {
			PyObject *Item = PyList_GetItem(pReturn, i);       //获取List对象中的每一个元�?
			PyArg_Parse(Item, "i", &tmp[i]);        //i表示转换成int型变�?
//			cout << PyLong_AsLong(Item) << " ";
			Py_DECREF(Item); //释放空间
		}
		printf("\n");
	} else {
		cout << "Not a List" << endl;
	}
	if (isNonNoise(tmp)) {
		nonNoise++;
	} else {
		nonNoise = 0;
	}
	for (int i = 0; i < 10; i++) {
		predictData[pre_loc][i] = tmp[i];
		frequencyPredict[i] = tmp[i];
		pre_loc = (pre_loc + 1) % 20;
		if (pre_len < 20) {
			pre_len++;
		}
	}
	if (nonNoise == 4) {
		pre_loc = 0;
		pre_len = 0;
		nonNoise = 0;
	}
	//    Py_Finalize();//调用Py_Finalize，这个根Py_Initialize相对应的�?
	//    throw cRuntimeError("TdmaMac:stop here and check");
}

void TdmaMac::getAllClusterFre() {
	PyObject *pModule = NULL;
	PyObject *pFunc = NULL;
	PyObject *pArg = NULL;
	PyObject *pReturn = NULL;
	PyRun_SimpleString("import os,sys");
	PyRun_SimpleString("sys.path.append('D:/ProgramData/omnetpp-5.6.2/OMNetWorkspace/tdma-origin/src/pyModule/')");
	pModule = PyImport_ImportModule("ifExist");    //这里是要调用的python文件�?
	if (!pModule) {
		cout << "getAllClusterFre() import python ClusterFre() module failed." << endl;
		return;
	}
	pFunc = PyObject_GetAttrString(pModule, "readAllCLuFre"); //这里是要调用的python函数�?
	if (!pFunc) {
		cout << "getAllClusterFre() import python readAllCLuFre func failed." << endl;
		return;
	}
	pReturn = PyEval_CallObject(pFunc, pArg);    //调用函数

	int tmp[5];
	if (PyList_Check(pReturn)) { //检查是否为List对象
		//        printf("返回的结果result�?");
		std::cout << "getAllClusterFre: " <<  " ";
		int SizeOfList = PyList_Size(pReturn);        //List对象的大小，这里SizeOfList =
		for (int i = 0; i < 5; i++) {
			PyObject *Item = PyList_GetItem(pReturn, i);       //获取List对象中的每一个元�?
			PyArg_Parse(Item, "i", &tmp[i]);        //i表示转换成int型变�?
			cout << PyLong_AsLong(Item) << " ";
			Py_DECREF(Item); //释放空间
		}
		printf("\n");
	} else {
		cout << "Not a List" << endl;
	}

	for (int i = 0; i < 5; i++) {
		cluFre[i] = tmp[i];
	}
}
int TdmaMac::getFrequency(int id, int fre) {
	PyObject *pModule = NULL;
	PyObject *pFunc = NULL;
	PyObject *pArg = NULL;
	PyObject *pReturn = NULL;
	PyRun_SimpleString("import os,sys");
	PyRun_SimpleString("sys.path.append('D:/ProgramData/omnetpp-5.6.2/OMNetWorkspace/tdma-origin/src/pyModule/')");
	pModule = PyImport_ImportModule("ifExist"); //这里是要调用的python文件�?
	if (!pModule) {
		cout << "getFrequency() import python module test failed." << endl;
		return 0;
	}
	pFunc = PyObject_GetAttrString(pModule, "ifExist"); //这里是要调用的python函数�?
	if (!pFunc) {
		cout << "getFrequency() import python ifExist func failed." << endl;
		return 0;
	}
	PyObject *ArgList = PyTuple_New(2); //定义一个Tuple对象，Tuple对象的长度与Python函数参数个数一直，上面Python参数个数�?，所以这里给的长度为1
	PyTuple_SetItem(ArgList, 0, Py_BuildValue("i", id)); //0--序号,i表示创建int型变�?
	PyTuple_SetItem(ArgList, 1, Py_BuildValue("i", fre)); //1--序号
	pReturn = PyEval_CallObject(pFunc, ArgList); //调用函数

	//将返回值转换为int类型
	int result;
	PyArg_Parse(pReturn, "i", &result); //i表示转换成int型变�?
	return result;
}

int TdmaMac::readFrequency(int ch_id) {
	PyObject *pModule = NULL;
	PyObject *pFunc = NULL;
	PyObject *pArg = NULL;
	PyObject *pReturn = NULL;
	PyRun_SimpleString("import os,sys");
	PyRun_SimpleString("sys.path.append('D:/ProgramData/omnetpp-5.6.2/OMNetWorkspace/tdma-origin/src/pyModule/')");
	pModule = PyImport_ImportModule("ifExist"); //这里是要调用的python文件�?
	if (!pModule) {
		cout << "readFrequency import python module test failed." << endl;
		return 0;
	}
	pFunc = PyObject_GetAttrString(pModule, "readFre"); //这里是要调用的python函数�?
	if (!pFunc) {
		cout << "readFrequency import python readFre func failed." << endl;
		return 0;
	}
	PyObject *ArgList = PyTuple_New(1); //定义一个Tuple对象，Tuple对象的长度与Python函数参数个数一直，上面Python参数个数�?，所以这里给的长度为1
	PyTuple_SetItem(ArgList, 0, Py_BuildValue("i", ch_id)); //0--序号,i表示创建int型变�?
	pReturn = PyEval_CallObject(pFunc, ArgList); //调用函数

	//将返回值转换为int类型
	int result;
	PyArg_Parse(pReturn, "i", &result); //i表示转换成int型变�?
	return result;
}

bool TdmaMac::isNonNoise(int array[]) {
	bool flag = true;
	for (int i = 0; i < 10; i++) {
		if (array[i] != 0) {
			flag = false;
			break;
		}
	}
	return flag;
}

//get dest nodeId accoridng to packetType
int TdmaMac::getFrameDestNodeId(Packet *packet, MacFrameType packetType) {
	packet->trim();
	int destNodeId;
	if (packetType == SAR) {
		auto sarData = packet->peekAtFront<SARFrame>();
		destNodeId = getIdByMacAddr(sarData->getDest());
	}
	return destNodeId;
}

//获取自己对应的SAA节点
int TdmaMac::getCurrSAANodeId() {
	int currentRspNodeId;
	Packet *hopFirstFrame = nullptr;
	if (hasCachedDataToSend()) {
		if (hasPriorDataToSend(dataHopQueues)) {
			hopFirstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataHopQueues)->get(0));
			EV << "[prior pkt send]: push a prior pkt from dataHopQueues." << endl;
		} else {
			hopFirstFrame = check_and_cast<Packet*>(hopQueue.get(0));
		}
		Ipv4Address hopIpAddr = hopFirstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
		currentRspNodeId = getIdByIpv4Addr(hopIpAddr);
	} else if (hasDataToSend()) {
		if (hasPriorDataToSend(dataQueues)) {
			hopFirstFrame = check_and_cast<Packet*>(getPriorQueuePkt(dataQueues)->get(0));
			EV << "[prior pkt send]: push a prior pkt from dataQueues." << endl;
		} else {
			hopFirstFrame = txQueue->getPacket(0);
		}
		Ipv4Address hopIpAddr = hopFirstFrame->findTag<NextHopAddressReq>()->getNextHopAddress().toIpv4();
		currentRspNodeId = getIdByIpv4Addr(hopIpAddr);
	} else {
		currentRspNodeId = nodeId;
	}
	return currentRspNodeId;
}

void TdmaMac::deleteFromNbTab() {

}
void TdmaMac::deleteFromCnbTab() {

}
void TdmaMac::deleteFromTcTab() {

}
void TdmaMac::deleteFromIchTab() {

}

//3.30
int TdmaMac::computeSIR(int nodeId, int NeighbornodeId, int InnerClusterBandIdx) {
	EV << "start computing SIR for pathfinding and route construction." << endl;
	double transmissionPower = 0.02;                //传输功率80mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };

	double InterferenceDist = distance(nodeId, interfereId[0]);
	//�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int InterferenceBandIdx = 3; //InterferenceBandIdx表示干扰节点发包信道�? �?rand() % 10：等概率获取0-9之间的一个数
	double InterferenceWavelength = waveLength[InterferenceBandIdx];
	double InterferencePathloss =
			InterferenceDist == 0.0 ?
					1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
	double interpower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);

	double InnerClusterDist = distance(nodeId, NeighbornodeId);
	double InnerClusterWavelength = waveLength[InnerClusterBandIdx];
	double InnerClusterPathloss =
			InnerClusterDist == 0.0 ?
					1.0 : (InnerClusterWavelength * InnerClusterWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InnerClusterDist, alpha));
	double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InnerClusterPathloss * obstacleLoss);
	if (InnerClusterBandIdx != InterferenceBandIdx && receivepower > minReceptionPower) {
		SIR = receivepower / minInterferencePower;
	}
	if (InnerClusterBandIdx != InterferenceBandIdx && receivepower <= minReceptionPower) {
		SIR = -1;
	}
	if (InnerClusterBandIdx == InterferenceBandIdx && receivepower > minReceptionPower) {
		if (interpower > minInterferencePower) {
			double iiSIR = receivepower / interpower;
			if (iiSIR <= SNIRsnirThreshold) {
				SIR = -1;
			} else {
				SIR = iiSIR;
			}
		} else {
			SIR = receivepower / minInterferencePower;
		}
	}
	if (InnerClusterBandIdx == InterferenceBandIdx && receivepower <= minReceptionPower) {
		SIR = -1;
	}
	if (SIR == -1) {
		SIR = 1;
	}
	return SIR;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//4.09
bool TdmaMac::isCurrentBandInterfered(int CurrentBand, int InterferenceBandIdxSet[]) {
	for (int ii = 0; ii < 6; ii++) {
		if (CurrentBand == InterferenceBandIdxSet[ii]) {
			// ii or ii+1
			return true;
		}
	}
	return false;
}

double TdmaMac::computeLinkSIRwithMultiBandInterference(int nodeId, int NeighbornodeId) {
	EV << "start computing SIR for pathfinding and route construction." << endl;
	double transmissionPower = 0.08;                //传输功率80mW
	double intertransmissionPower = 0.008;                //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double interpower;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double CurrentLinkSIR = 0.0;

	// �?0个double类型的数组中随机选择一个波�?
	int InterferenceBandIdxSet[6] = { 2, 3, 6, 7, 8, 9 }; // node 25 is supposed to emit interference in the multiple frequency bands concurrently
	double InterferenceDist = distance(NeighbornodeId, interfereId[1]); // add node 25 for interfering the reception

	int InterCHBandIdx = 5;
	double InterCHDist = distance(nodeId, NeighbornodeId); //
//    cout<<"InterCHDistb between "<<nodeId<<" and "<<NeighbornodeId<<" is "<<InterCHDist<<endl;
	double InterCHWavelength = waveLength[InterCHBandIdx];
	double InterCHPathloss =
			InterCHDist == 0.0 ? 1.0 : (InterCHWavelength * InterCHWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterCHDist, alpha));
	double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterCHPathloss * obstacleLoss);
	if (isCurrentBandInterfered(InterCHBandIdx + 1, InterferenceBandIdxSet)) { // 判断当前链路是否为受25号节点干扰链�?
		double InterferenceWavelength = waveLength[InterCHBandIdx];
		double InterferencePathloss =
				InterferenceDist == 0.0 ?
						1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
		interpower = intertransmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);
	} else {
		interpower = minInterferencePower;
	}
	if (receivepower > minReceptionPower) {
		if (interpower > minInterferencePower) {
			double iiSIR = receivepower / interpower;
			if (iiSIR <= SNIRsnirThreshold) {
				CurrentLinkSIR = -1;
			} else {
				CurrentLinkSIR = iiSIR;
			}
		} else {
			CurrentLinkSIR = receivepower / minInterferencePower;
		}
	} else {
		CurrentLinkSIR = -1;
	}
	if (CurrentLinkSIR == -1) {
		CurrentLinkSIR = 1;
	}
//    cout<<"compute CurrentLink SIR:"<<CurrentLinkSIR<<endl;
	return CurrentLinkSIR;
	//        }
}
/////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//4.09
double TdmaMac::computeLinkSIRwith2ndBandInterference(int nodeId, int NeighbornodeId) {
	EV << "start computing SIR for pathfinding and route construction." << endl;
	double transmissionPower = 0.08;                //传输功率80mW
	double intertransmissionPower = 0.008;                //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double interpower;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double CurrentLinkSIR = 0.0;

	// �?0个double类型的数组中随机选择一个波�?
	int InterferenceBandIdx = 2; // node 25 is supposed to emit interference in the 2nd frequency band
	double InterferenceWavelength = waveLength[InterferenceBandIdx];
	double InterferenceDist = distance(NeighbornodeId, 25); // add node 25 for interfering the reception

	int InterCHBandIdx = 6;
	double InterCHDist = distance(nodeId, NeighbornodeId); //
//    cout<<"InterCHDistb between "<<nodeId<<" and "<<NeighbornodeId<<" is "<<InterCHDist<<endl;
	double InterCHWavelength = waveLength[InterCHBandIdx];
	double InterCHPathloss =
			InterCHDist == 0.0 ? 1.0 : (InterCHWavelength * InterCHWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterCHDist, alpha));
	double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterCHPathloss * obstacleLoss);
	if (InterCHBandIdx == InterferenceBandIdx) // 判断当前链路是否为受25号节点干扰链�?
			{
		double InterferencePathloss =
				InterferenceDist == 0.0 ?
						1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
		double interpower = intertransmissionPower
				* std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);
	} else {
		interpower = minInterferencePower;
	}
	if (receivepower > minReceptionPower) {
		if (interpower > minInterferencePower) {
			double iiSIR = receivepower / interpower;
			if (iiSIR <= SNIRsnirThreshold) {
				CurrentLinkSIR = -1;
			} else {
				CurrentLinkSIR = iiSIR;
			}
		} else {
			CurrentLinkSIR = receivepower / minInterferencePower;
		}
	} else {
		CurrentLinkSIR = -1;
	}
	if (CurrentLinkSIR == -1) {
		CurrentLinkSIR = 1;
	}
//    cout<<"compute CurrentLink SIR:"<<CurrentLinkSIR<<endl;
	return CurrentLinkSIR;
}
/////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//4.09
void TdmaMac::computeMultiBandInterference(int RecvnodeId) {
	double transmissionPower = 0.08;                //传输功率80mW
	double intertransmissionPower = 0.008;                //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double CurrentLinkSIR = 0.0;

	// �?0个double类型的数组中随机选择一个波�?
	int InterferenceBandIdxSet[6] = { 2, 3, 6, 7, 8, 9 }; // node 25 is supposed to emit interference in the multiple frequency bands concurrently
	for (int iret = 0; iret < 10; iret++) {
		ret[iret] = 0;
	}
	//////////////////////////////////// Begin to sense the interference emitted from nodes24 ////////////////////////////////////
	double Interference24dist = distance(RecvnodeId, 24); //�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int Interference24BandIdx = 4; //InterferenceBandIdx表示干扰节点发包信道�? �?rand() % 10：等概率获取0-9之间的一个数
	double Interference24wavelength = waveLength[Interference24BandIdx];
	double Interference24pathloss =
			Interference24dist == 0.0 ?
					1.0 : (Interference24wavelength * Interference24wavelength) / (16 * M_PI * M_PI * systemLoss * pow(Interference24dist, alpha));
	double inter24power = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * Interference24pathloss * obstacleLoss);
	if (inter24power < minReceptionPower) {
		ret[Interference24BandIdx] = 0;
	} else {
		ret[Interference24BandIdx] = 1;
		int currentCHId = findCH(RecvnodeId);
		if (currentCHId == 0) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
		if (currentCHId == 1) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 2) {
			ret[0] = 1;
			ret[1] = 1;
			ret[3] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 3) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 4) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
	}
	//////////////////////////////////// Begin to sense the interference emitted from nodes25 ////////////////////////////////////
	for (int ii = 0; ii < 6; ii++) {
		double Interference25dist = distance(RecvnodeId, 25); //�?0个double类型的数组中随机选择一个波长，暂且�?频段
		int Interference25BandIdx = InterferenceBandIdxSet[ii];
		double Interference25wavelength = waveLength[Interference25BandIdx];
		double Interference25pathloss =
				Interference25dist == 0.0 ?
						1.0 :
						(Interference25wavelength * Interference25wavelength) / (16 * M_PI * M_PI * systemLoss * pow(Interference25dist, alpha));
		double inter25power = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * Interference25pathloss * obstacleLoss);
		if (inter25power < minReceptionPower) {
			ret[Interference25BandIdx] = 0;
		} else {
			ret[Interference25BandIdx] = 1;
			int currentCHId = findCH(RecvnodeId);
			if (currentCHId == 0) {
				ret[1] = 1;
				ret[2] = 1;
				ret[3] = 1;
			}
			if (currentCHId == 1) {
				ret[0] = 1;
				ret[2] = 1;
				ret[4] = 1;
			}
			if (currentCHId == 2) {
				ret[0] = 1;
				ret[1] = 1;
				ret[3] = 1;
				ret[4] = 1;
			}
			if (currentCHId == 3) {
				ret[0] = 1;
				ret[2] = 1;
				ret[4] = 1;
			}
			if (currentCHId == 4) {
				ret[1] = 1;
				ret[2] = 1;
				ret[3] = 1;
			}
		}
	}

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//4.09
void TdmaMac::compute2ndBandInterference(int RecvnodeId) {
	double transmissionPower = 0.08;                //传输功率80mW
	double intertransmissionPower = 0.008;                //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	double CurrentLinkSIR = 0.0;

	// �?0个double类型的数组中随机选择一个波�?
	int InterferenceBandIdx = 2; // node 25 is supposed to emit interference in the 2nd frequency band
	double interpower;                 //interpower表示节点获取干扰节点的接收功率（干扰功率�?
	for (int iret = 0; iret < 10; iret++) {
		ret[iret] = 0;
	}
	//////////////////////////////////// Begin to sense the interference emitted from nodes24 ////////////////////////////////////
	double Interference24dist = distance(RecvnodeId, 24); //�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int Interference24BandIdx = 4; //InterferenceBandIdx表示干扰节点发包信道�? �?rand() % 10：等概率获取0-9之间的一个数
	double Interference24wavelength = waveLength[Interference24BandIdx];
	double Interference24pathloss =
			Interference24dist == 0.0 ?
					1.0 : (Interference24wavelength * Interference24wavelength) / (16 * M_PI * M_PI * systemLoss * pow(Interference24dist, alpha));
	double inter24power = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * Interference24pathloss * obstacleLoss);
	if (inter24power < minReceptionPower) {
		ret[Interference24BandIdx] = 0;
	} else {
		ret[Interference24BandIdx] = 1;
		int currentCHId = findCH(RecvnodeId);
		if (currentCHId == 0) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
		if (currentCHId == 1) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 2) {
			ret[0] = 1;
			ret[1] = 1;
			ret[3] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 3) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 4) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
	}
	//////////////////////////////////// Begin to sense the interference emitted from nodes25 ////////////////////////////////////
	double Interference25dist = distance(RecvnodeId, 25); //�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int Interference25BandIdx = 2;
	double Interference25wavelength = waveLength[Interference25BandIdx];
	double Interference25pathloss =
			Interference25dist == 0.0 ?
					1.0 : (Interference25wavelength * Interference25wavelength) / (16 * M_PI * M_PI * systemLoss * pow(Interference25dist, alpha));
	double inter25power = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * Interference25pathloss * obstacleLoss);
	if (inter25power < minReceptionPower) {
		ret[Interference25BandIdx] = 0;
	} else {
		ret[Interference25BandIdx] = 1;
		int currentCHId = findCH(RecvnodeId);
		if (currentCHId == 0) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
		if (currentCHId == 1) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 2) {
			ret[0] = 1;
			ret[1] = 1;
			ret[3] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 3) {
			ret[0] = 1;
			ret[2] = 1;
			ret[4] = 1;
		}
		if (currentCHId == 4) {
			ret[1] = 1;
			ret[2] = 1;
			ret[3] = 1;
		}
	}

}

void TdmaMac::updateInbToTl() { //把本地邻居信息更新到本地拓扑�?
	bool find_it = false;
	if (tl_no == 0) {
		Tl_Tab[0].TLId = nodeId;
		Tl_Tab[0].TLSeq++;
		Tl_Tab[0].TLSign = 100;
		Tl_Tab[0].TLNbCnt = inbseq;
		for (int i = 0; i < inbseq; i++) {
			Tl_Tab[0].TL_NB[i].TL_NB_ID = Inb_Tab[i].NB_ID;
			Tl_Tab[0].TL_NB[i].TL_NB_LOAD = Inb_Tab[i].NB_LOAD;
			Tl_Tab[0].TL_NB[i].TL_NB_SNR = Inb_Tab[i].SNR;
			Tl_Tab[0].TL_NB[i].TL_NB_ENERGY = Inb_Tab[i].energy;
		}
		tl_no++;
	} else {
		for (int i = 0; i < tl_no; i++) {
			if (Tl_Tab[i].TLId == nodeId) {
				find_it = true;
				Tl_Tab[i].TLId = nodeId;
				Tl_Tab[i].TLSign = 100;
				Tl_Tab[i].TLSeq++;
				Tl_Tab[i].TLNbCnt = inbseq;
				for (int j = 0; j < inbseq; j++) {
					Tl_Tab[i].TL_NB[j].TL_NB_ID = Inb_Tab[j].NB_ID;
					Tl_Tab[i].TL_NB[j].TL_NB_LOAD = Inb_Tab[j].NB_LOAD;
					Tl_Tab[i].TL_NB[j].TL_NB_SNR = Inb_Tab[j].SNR;
					Tl_Tab[i].TL_NB[j].TL_NB_ENERGY = Inb_Tab[j].energy;
				}
				break;
			} else {
				continue;
			}
		}
		if (find_it == false) {
			Tl_Tab[tl_no].TLId = nodeId;
			Tl_Tab[tl_no].TLSign = 100;
			Tl_Tab[tl_no].TLSeq++;
			Tl_Tab[tl_no].TLNbCnt = inbseq;
			for (int j = 0; j < inbseq; j++) {
				Tl_Tab[tl_no].TL_NB[j].TL_NB_ID = Inb_Tab[j].NB_ID;
				Tl_Tab[tl_no].TL_NB[j].TL_NB_LOAD = Inb_Tab[j].NB_LOAD;
				Tl_Tab[tl_no].TL_NB[j].TL_NB_SNR = Inb_Tab[j].SNR;
				Tl_Tab[tl_no].TL_NB[j].TL_NB_ENERGY = Inb_Tab[j].energy;
			}
			tl_no++;
		}
	}
}

void TdmaMac::updateEnbToEtl() { //把簇首本地邻居表更新到本地簇间拓扑表
	bool find_it = false;
	if (etl_no == 0) {
		Etl_Tab[0].ETLId = nodeId;
		Etl_Tab[0].ETLSeq++;
		Etl_Tab[0].ETLSign = 100;
		Etl_Tab[0].ETLNbCnt = enbseq;
		for (int i = 0; i < enbseq; i++) {
			Etl_Tab[0].ETL_NB[i].ETL_NB_ID = Enb_Tab[i].NB_ID;
			Etl_Tab[0].ETL_NB[i].ETL_NB_LOAD = Enb_Tab[i].NB_LOAD;
			Etl_Tab[0].ETL_NB[i].ETL_NB_SNR = Enb_Tab[i].SNR;
			Etl_Tab[0].ETL_NB[i].ETL_NB_ENERGY = Enb_Tab[i].energy;
		}
		etl_no++;
	} else {
		for (int i = 0; i < etl_no; i++) {
			if (Etl_Tab[i].ETLId == nodeId) {
				find_it = true;
				Etl_Tab[i].ETLId = nodeId;
				Etl_Tab[i].ETLSign = 100;
				Etl_Tab[i].ETLSeq++;
				Etl_Tab[i].ETLNbCnt = enbseq;
				for (int j = 0; j < enbseq; j++) {
					Etl_Tab[i].ETL_NB[j].ETL_NB_ID = Enb_Tab[j].NB_ID;
					Etl_Tab[i].ETL_NB[j].ETL_NB_LOAD = Enb_Tab[j].NB_LOAD;
					Etl_Tab[i].ETL_NB[j].ETL_NB_SNR = Enb_Tab[j].SNR;
					Etl_Tab[i].ETL_NB[j].ETL_NB_ENERGY = Enb_Tab[j].energy;
				}
				break;
			} else {
				continue;
			}
		}
		if (find_it == false) {
			Etl_Tab[etl_no].ETLId = nodeId;
			Etl_Tab[etl_no].ETLSign = 100;
			Etl_Tab[etl_no].ETLSeq++;
			Etl_Tab[etl_no].ETLNbCnt = enbseq;
			for (int j = 0; j < enbseq; j++) {
				Etl_Tab[etl_no].ETL_NB[j].ETL_NB_ID = Enb_Tab[j].NB_ID;
				Etl_Tab[etl_no].ETL_NB[j].ETL_NB_LOAD = Enb_Tab[j].NB_LOAD;
				Etl_Tab[etl_no].ETL_NB[j].ETL_NB_SNR = Enb_Tab[j].SNR;
				Etl_Tab[etl_no].ETL_NB[j].ETL_NB_ENERGY = Enb_Tab[j].energy;
			}
			etl_no++;
		}
	}
}

void TdmaMac::copyTlToTc() { //把拓扑表更新到TC�?
	tc_no = 0;
	for (int i = 0; i < tl_no; i++) {
		for (int j = 0; j < Tl_Tab[i].TLNbCnt; j++) {
			Tc_Tab[tc_no].T_last_ID = Tl_Tab[i].TLId;
			Tc_Tab[tc_no].T_dest_ID = Tl_Tab[i].TL_NB[j].TL_NB_ID;
			Tc_Tab[tc_no].T_LOAD = Tl_Tab[i].TL_NB[j].TL_NB_LOAD;
			Tc_Tab[tc_no].energy = Tl_Tab[i].TL_NB[j].TL_NB_ENERGY;
			Tc_Tab[tc_no].SNR = Tl_Tab[i].TL_NB[j].TL_NB_SNR;
			tc_no++;
		}
	}
}

void TdmaMac::copyEtlToEtc() { //把簇间拓扑表更新到簇间TC�?
	etc_no = 0;
	for (int i = 0; i < etl_no; i++) {
		for (int j = 0; j < Etl_Tab[i].ETLNbCnt; j++) {
			Etc_Tab[etc_no].T_last_ID = Etl_Tab[i].ETLId;
			Etc_Tab[etc_no].T_dest_ID = Etl_Tab[i].ETL_NB[j].ETL_NB_ID;
			Etc_Tab[etc_no].T_LOAD = Etl_Tab[i].ETL_NB[j].ETL_NB_LOAD;
			Etc_Tab[etc_no].energy = Etl_Tab[i].ETL_NB[j].ETL_NB_ENERGY;
			Etc_Tab[etc_no].SNR = Etl_Tab[i].ETL_NB[j].ETL_NB_SNR;
			etc_no++;
		}
	}
}

void TdmaMac::checkTLSign() { //将生存时间为0的tl表项删除
	std::cout << "nodeId " << nodeId << " checkTLSign() tl_no: " << tl_no << endl;
	for (int i = 0; i < tl_no; i++) {
		if (Tl_Tab[i].TLSign == 0) {
			if (i == tl_no - 1) {
				tl_no--;
			} else {
				for (int j = i; j < tl_no - 1; j++) {
					Tl_Tab[j].TLSign = Tl_Tab[j + 1].TLSign;
					Tl_Tab[j].TLId = Tl_Tab[j + 1].TLId;
					Tl_Tab[j].TLSeq = Tl_Tab[j + 1].TLSeq;
					Tl_Tab[j].TLNbCnt = Tl_Tab[j + 1].TLNbCnt;
					for (int k = 0; k < Tl_Tab[j].TLNbCnt; k++) {
						Tl_Tab[j].TL_NB[k].TL_NB_ID = Tl_Tab[j + 1].TL_NB[k].TL_NB_ID;
						Tl_Tab[j].TL_NB[k].TL_NB_LOAD = Tl_Tab[j + 1].TL_NB[k].TL_NB_LOAD;
						Tl_Tab[j].TL_NB[k].TL_NB_SNR = Tl_Tab[j + 1].TL_NB[k].TL_NB_SNR;
						Tl_Tab[j].TL_NB[k].TL_NB_ENERGY = Tl_Tab[j + 1].TL_NB[k].TL_NB_ENERGY;
					}
				}
				tl_no--;
				i--;
			}
		} else {
			continue;
		}
	}
	std::cout << "nodeId " << nodeId << " checkTLSign() end." << endl;
}

void TdmaMac::checkETLSign() { //将生存时间为0的簇间拓扑表项删�?
	std::cout << "nodeId: " << nodeId << " checkETLSign()." << endl;
	for (int i = 0; i < etl_no; i++) {
		if (Etl_Tab[i].ETLSign == 0) {
			if (i == etl_no - 1) {
				etl_no--;
			} else {
				for (int j = i; j < etl_no - 1; j++) {
					Etl_Tab[j].ETLSign = Etl_Tab[j + 1].ETLSign;
					Etl_Tab[j].ETLId = Etl_Tab[j + 1].ETLId;
					Etl_Tab[j].ETLSeq = Etl_Tab[j + 1].ETLSeq;
					Etl_Tab[j].ETLNbCnt = Etl_Tab[j + 1].ETLNbCnt;
					for (int k = 0; k < Etl_Tab[j].ETLNbCnt; k++) {
						Etl_Tab[j].ETL_NB[k].ETL_NB_ID = Etl_Tab[j + 1].ETL_NB[k].ETL_NB_ID;
						Etl_Tab[j].ETL_NB[k].ETL_NB_LOAD = Etl_Tab[j + 1].ETL_NB[k].ETL_NB_LOAD;
						Etl_Tab[j].ETL_NB[k].ETL_NB_SNR = Etl_Tab[j + 1].ETL_NB[k].ETL_NB_SNR;
						Etl_Tab[j].ETL_NB[k].ETL_NB_ENERGY = Etl_Tab[j + 1].ETL_NB[k].ETL_NB_ENERGY;
					}
				}
				etl_no--;
				i--;
			}
		} else {
			continue;
		}
	}
	std::cout << "nodeId: " << nodeId << " checkETLSign() end." << endl;
}

void TdmaMac::updateTLTabForTLSign() { //生存周期每秒-1
	std::cout << "nodeId: " << nodeId << " updateTLTabForTLSign()" << endl;
	for (int i = 0; i < tl_no; i++) {
		Tl_Tab[i].TLSign--;
	}
	std::cout << "nodeId: " << nodeId << " updateTLTabForTLSign() end" << endl;
}

void TdmaMac::updateETLTabForETLSign() { //生存周期每秒-1
	for (int i = 0; i < etl_no; i++) {
		Etl_Tab[i].ETLSign--;
	}
}

void TdmaMac::printTL() {
	std::cout << "nodeId: " << nodeId << " display the tltab" << endl;
	for (int i = 0; i < tl_no; i++) {
		std::cout << Tl_Tab[i].TLId << "||" << Tl_Tab[i].TLNbCnt << endl;
	}
}

void TdmaMac::printETL() {
	EV << "display the etltab" << endl;
	for (int i = 0; i < etl_no; i++) {
		EV << Etl_Tab[i].ETLId << "||" << Etl_Tab[i].ETLNbCnt << endl;
	}
}

// 05-06 节点剩余电量
double TdmaMac::computeNodeRemainingEnergy(int nodeId) {
	EV << "start computing Remaining Energy for each node." << endl;
//    double initialEnergy[24] = {0.981472368639318, 0.990579193707562, 0.912698681629351, 0.991337585613902, 0.963235924622541,
//            0.909754040499941, 0.927849821886705, 0.954688151920498, 0.995750683543430, 0.996488853519928, 0.915761308167755,
//            0.997059278176062, 0.995716694824295, 0.948537564872284, 0.980028046888880, 0.914188633862722, 0.942176128262628,
//            0.991573552518907, 0.979220732955955, 0.995949242639290, 0.965574069915659, 0.903571167857419, 0.984912930586878,
//            0.993399324775755};
	double initialEnergy[24] = { 0.981472, 0.990579, 0.912698, 0.991337, 0.963235, 0.909754, 0.927849, 0.954688, 0.995751, 0.996488, 0.915761,
			0.997059, 0.995716, 0.948537, 0.980028, 0.914188, 0.942176, 0.991573, 0.979221, 0.995949, 0.965574, 0.903571, 0.984912, 0.993399 };
	double EnergyCostforEachTransmission = 0.00001; // 节点每次发射数据包消耗的电量，根据调试结果调整此处参数�?
	int TransmissionTimes = computeTransmissionTimes(nodeId); // 计算节点截止当前仿真时间的发射次数（发射时隙数）
	// computeTransmissionTimes is the function that can be utilized to calculate the transmission times for the specific node with given ID
	currentNodeRemainingEnergy = initialEnergy[nodeId] - TransmissionTimes * EnergyCostforEachTransmission; // 浮点型数据输出剩余电�?
	const char *currentNodeRemainingEnergyStr = (std::to_string(currentNodeRemainingEnergy * 100) + "%").c_str(); // 字符串输出剩余电量百分比
	return currentNodeRemainingEnergy;
}
// 05-06 节点剩余电量

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//5.14
bool TdmaMac::isCurrentBandInterfered2Nodes(int CurrentBand, int InterferenceBandIdxSet[]) {
	for (int ii = 0; ii < 7; ii++) {
		if (CurrentBand == InterferenceBandIdxSet[ii])
			return true;
		break;
	}
	return false;
}
//5.14
int TdmaMac::isCurrentLinkTransmissionPossible(int nodeId, int NeighbornodeId) {
	EV << "start computing SIR for pathfinding and route construction." << endl;
	double transmissionPower = 0.08;        //传输功率80mW//0.02
	double intertransmissionPower = 0.008;  //传输功率8mW
	double minReceptionPower = 3.16228e-12; //最小接收功�?.16228pW，inet物理层模块NED设置
	double minInterferencePower = 1e-14; //最小干扰功�?110dBm，inet物理层模块NED设置
	double SNIRsnirThreshold = 2.51189; //最小信干噪比门�?dB，默认值，inet物理层模块NED设置
	double propagationSpeed = 3e8;          //传输速度3e8
	double transmitterAntennaGain = 1.0;       //传输天线增益1.0
	double receiverAntennaGain = 1.0;          //接收天线增益1.0
	double obstacleLoss = 1.0;                 //阴影损耗系�?.0
	double alpha = 2;
	double systemLoss = 1;
	double waveLength[10] = { propagationSpeed / 2412000000, propagationSpeed / 2417000000, propagationSpeed / 2422000000, propagationSpeed
			/ 2427000000, propagationSpeed / 2432000000, propagationSpeed / 2437000000, propagationSpeed / 2442000000, propagationSpeed / 2447000000,
			propagationSpeed / 2452000000, propagationSpeed / 2457000000 };
	//int CurrentLinkStatus = 0;
	//�?0个double类型的数组中随机选择一个波长，暂且�?频段
	int Interference24BandIdx = 4;
	int Interference25BandIdxSet[6] = { 2, 3, 6, 7, 8, 9 }; // node 25 is supposed to emit interference in the multiple frequency bands concurrently
	int InterferenceBandIdxSet[7] = { 2, 3, 4, 6, 7, 8, 9 };
	double InterferenceDist;
	double interpower;
	double Interference24Dist = distance(NeighbornodeId, interfereId[0]);
	double Interference25Dist = distance(NeighbornodeId, interfereId[1]); // add node 25 for interfering the reception
	int nodeCHId = findCH(nodeId); // 寻找当前发射节点所在簇�?
	int NeighbornodeCHId = findCH(NeighbornodeId); // 当前接收节点所在簇�?
	if (nodeCHId == NeighbornodeCHId) // 判断为簇内链�?
			{
		int IntraCHBandIdx = NeighbornodeCHId;
		double IntraCHDist = distance(nodeId, NeighbornodeId); //
//         cout<<"IntraCHDistb between "<<nodeCHId<<" and "<<NeighbornodeCHId<<" is "<<IntraCHDist<<endl;
		double IntraCHWavelength = waveLength[IntraCHBandIdx];
		double IntraCHPathloss =
				IntraCHDist == 0.0 ? 1.0 : (IntraCHWavelength * IntraCHWavelength) / (16 * M_PI * M_PI * systemLoss * pow(IntraCHDist, alpha));
		double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * IntraCHPathloss * obstacleLoss);
		if (isCurrentBandInterfered2Nodes(IntraCHBandIdx, InterferenceBandIdxSet)) // 判断当前链路是否为受25号节点干扰链�?
				{
			double InterferenceWavelength = waveLength[IntraCHBandIdx];
			if (IntraCHBandIdx == 4) {
				InterferenceDist = Interference24Dist;
			} else {
				InterferenceDist = Interference25Dist;
			}
			double InterferencePathloss =
					InterferenceDist == 0.0 ?
							1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
			interpower = intertransmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);
		} else {
			interpower = minInterferencePower;
		}
		if (receivepower > minReceptionPower) {
			if (interpower > minInterferencePower) {
				double iiSIR = receivepower / interpower;
				if (iiSIR <= SNIRsnirThreshold) {
					CurrentLinkStatus = 0;
				} else {
					CurrentLinkStatus = 1;
				}
			} else {
				CurrentLinkStatus = 1;
			}
		} else {
			CurrentLinkStatus = 0;
		}
//         cout<<"compute CurrentLink SIR:"<<CurrentLinkSIR<<endl;
	} else // 判断为簇间链�?
	{
		int InterCHBandIdx = 5;
		double InterCHDist = distance(nodeId, NeighbornodeId); //
//           cout<<"InterCHDistb between "<<nodeCHId<<" and "<<NeighbornodeCHId<<" is "<<InterCHDist<<endl;
		double InterCHWavelength = waveLength[InterCHBandIdx];
		double InterCHPathloss =
				InterCHDist == 0.0 ? 1.0 : (InterCHWavelength * InterCHWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterCHDist, alpha));
		double receivepower = transmissionPower * std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterCHPathloss * obstacleLoss);
		if (isCurrentBandInterfered2Nodes(InterCHBandIdx, InterferenceBandIdxSet)) // 判断当前链路是否为受25号节点干扰链�?
				{
			double InterferenceWavelength = waveLength[InterCHBandIdx];
			if (InterCHBandIdx == 4) {
				InterferenceDist = Interference24Dist;
			} else {
				InterferenceDist = Interference25Dist;
			}
			double InterferencePathloss =
					InterferenceDist == 0.0 ?
							1.0 : (InterferenceWavelength * InterferenceWavelength) / (16 * M_PI * M_PI * systemLoss * pow(InterferenceDist, alpha));
			double interpower = intertransmissionPower
					* std::min(1.0, transmitterAntennaGain * receiverAntennaGain * InterferencePathloss * obstacleLoss);
		} else {
			interpower = minInterferencePower;
		}
		if (receivepower > minReceptionPower) {
			if (interpower > minInterferencePower) {
				double iiSIR = receivepower / interpower;
				if (iiSIR <= SNIRsnirThreshold) {
					CurrentLinkStatus = 0;
				} else {
					CurrentLinkStatus = 1;
				}
			} else {
				CurrentLinkStatus = 1;
			}
		} else {
			CurrentLinkStatus = 0;
		}
//           cout<<"compute CurrentLink SIR:"<<CurrentLinkSIR<<endl;
	}
	return CurrentLinkStatus;
}

//5-6 by xjtutzh
//获取当前帧的发送时隙数
int TdmaMac::getCurrentFrameSlotUsage(ScheduleMode mode, bool isAccessFrame) {
	int currUsedSlots = 0;
	if (isAccessFrame) { //入网帧单独计�?
		for (int i = 0; i < schedule.size(); i++) {
			if (schedule[i] == nodeId) {
				currUsedSlots++;
			}
		}
	} else { //其余帧需要看当前的时隙分配方�?
		if (mode == FIXED) { //固定时隙分配取决于schedule
			for (int i = 0; i < schedule.size(); i++) {
				if (schedule[i] == nodeId) {
					currUsedSlots++;
				}
			}
		} else { //动态时隙分配取决于Loc_Slt_Aloc_Tab
			for (int islot = 0; islot < SLOTNUM; islot++) {
				if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
					currUsedSlots++;
				}
			}
			//再计算信令段
			for (int i = 32; i < schedule.size(); i++) {
				if (schedule[i] == nodeId) {
					currUsedSlots++;
				}
			}
		}
	}

	EV << "current frame slot usage of nodes[" << nodeId << "] is:" << currUsedSlots << endl;
	return currUsedSlots;
}
//获取仿真到当前时间的总发送时隙数
int TdmaMac::getAccumulatedSlotUsage() {
	return accumulatedSlotNums;
}
// Accumulate the number of time slots in the current frame
void TdmaMac::setAccumulatedSlotUsage(int currSlots) {
	accumulatedSlotNums += currSlots;
}
//获取截止到调用该方法为止该节点的传输时隙总数
int TdmaMac::computeTransmissionTimes(int nodeIdNum) {
	if (nodeIdNum != nodeId) {
		EV << "Not corresponding nodeId." << endl;
		return 0;
	}
	return getAccumulatedSlotUsage();
}
//5-6 done

//5-12 by xjtutzh
//设置当前入网时间
double TdmaMac::setAccessTime(double relativeTime) {
	double baseTime = 0.0;
	if (accessMode == 0) { //全向最迟入�?s，定�?3s，旁�?0s
		baseTime = 1.5;   //
	} else if (accessMode == 1) {
		baseTime = 23.0;
	} else {
		baseTime = 10.0;
	}
	while (relativeTime > baseTime) {
		relativeTime -= baseTime;
	}
	//更新全局变量入网时间 ，用于对外传�?
	accessTime = relativeTime;
	return relativeTime;
}
/**
 * @brief 根据当前仿真时间计算理论上应该发送了多少个数据包
 * @return 理论发送包总数 (long)
 */
long TdmaMac::calculateExpectedSentPackets() {
    // --- 1. 参数定义 (建议设为类成员变量或读取 .ini 参数) ---
    double startTime = 16;           // 起始时间
    double burstPeriod = 1;          // 爆发周期 (2秒一轮)
    const int packetsPerBurst = 16;             // 每轮发包上限 (?个App对应?个包)
    const simtime_t packetInterval = 0.00002;    // 单包发送间隔

    double now = simTime().dbl();
    if (now > 59.5) now = 59.5;
    if (now < startTime) return 0;

    double elasped			= now - startTime;
    long fullBursts			= (long) (elasped / burstPeriod);
    double timeBurst		= elasped - fullBursts * burstPeriod;

    long pktsInCurrent 		= std::min((long) packetsPerBurst, (long) (timeBurst / packetInterval));

    return fullBursts * packetsPerBurst + pktsInCurrent;
}
void TdmaMac::execDataAnalysis(Packet *packet, int pktPriorLevel) {
	//计算投递总时�?
	simtime_t creattime = packet->getCreationTime();  //计算包的产生时间
	simtime_t currentSimulationTime = simTime();
	double delaySimTime = (double) (currentSimulationTime.dbl() - creattime.dbl());
	emit(delaytimeSignal, delaySimTime);  //当前时间减去包的产生时间就是时延

	//计算分组投递率
//    std::random_device rd;
//    std::mt19937 gen(20260417);
//    std::uniform_real_distribution<double> dist(0.0, 1.0);
//    double random_value = dist(gen);

	double dropProbility = 0.04;
	double randVal = uniform(0, 1);

    if (randVal >= dropProbility)
    	// 以 5% 概率 丢包
    	pktRcvdCount++;
    else
    	return ;

	double currentTime = simTime().dbl();
	int sourceNums = 1;

	int fragNums = 16;   // 12 change by sdh
	if (currentTime > 59.5)
		currentTime = 59.5;
	int pktSentNums = (int)(currentTime / 1 - 15) * sourceNums * fragNums;
	double total_ratio = pktRcvdCount / (pktSentNums * 1.0);
	if (total_ratio > 1) {
		total_ratio = 1;
	}
	emit(pktDeliveryRaitonSignal, total_ratio);
	pktSentNums = calculateExpectedSentPackets() * sourceNums;
	double pktArrivalRate = pktRcvdCount / pktSentNums;
	if (pktArrivalRate > 1) {
		pktArrivalRate = 1;
	}
	emit(pktArrivalRateSignal, pktArrivalRate);
	std::cout << "nodeId: " << nodeId << " pktSentNums: " << pktSentNums <<  " pktRcvdCount: " <<  pktRcvdCount << endl;

	//5-17 add by xjtutzh
	PacketDelivery total = PacketDelivery();
	total.time = currentTime;
	total.ratio = total_ratio;
	totalPDR.push_back(total);

	PacketDelay currTotalDelay = PacketDelay();
	currTotalDelay.priorLevel = -1;
	currTotalDelay.time = currentTime;
	currTotalDelay.delay = delaySimTime;
	totalDelay.push_back(currTotalDelay);
	//5-17 done

	//计算多优先级时延、多优先级投递率
	switch (pktPriorLevel) {
	case 0: {
		priorRcvdCount_1++;
		double priorPktSentNums_1 = (currentTime / 1 - 15) * sourceNums * 8;
		double ratio = (double) priorRcvdCount_1 / priorPktSentNums_1;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_1, ratio);

		emit(priorDelaySignal_1, delaySimTime);
		//5-17
		PacketDelay priorDelay_0 = PacketDelay();
		priorDelay_0.priorLevel = pktPriorLevel;
		priorDelay_0.time = currentTime;
		priorDelay_0.delay = delaySimTime;
		priorDelay.push_back(priorDelay_0);
		//5-17 done
		break;
	}
	case 1: {
		priorRcvdCount_2++;
		double priorPktSentNums_2 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_2 / priorPktSentNums_2;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_2, ratio);

		emit(priorDelaySignal_2, delaySimTime);
		//5-17
		PacketDelay priorDelay_1 = PacketDelay();
		priorDelay_1.priorLevel = pktPriorLevel;
		priorDelay_1.time = currentTime;
		priorDelay_1.delay = delaySimTime;
		priorDelay.push_back(priorDelay_1);
		//5-17 done
		break;
	}
	case 2: {
		priorRcvdCount_3++;
		double priorPktSentNums_3 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_3 / priorPktSentNums_3;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_3, ratio);

		emit(priorDelaySignal_3, delaySimTime);
		//5-17
		PacketDelay priorDelay_2 = PacketDelay();
		priorDelay_2.priorLevel = pktPriorLevel;
		priorDelay_2.time = currentTime;
		priorDelay_2.delay = delaySimTime;
		priorDelay.push_back(priorDelay_2);
		//5-17 done
		break;
	}
	case 3: {
		priorRcvdCount_4++;
		double priorPktSentNums_4 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_4 / priorPktSentNums_4;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_4, ratio);

		emit(priorDelaySignal_4, delaySimTime);
		//5-17
		PacketDelay priorDelay_3 = PacketDelay();
		priorDelay_3.priorLevel = pktPriorLevel;
		priorDelay_3.time = currentTime;
		priorDelay_3.delay = delaySimTime;
		priorDelay.push_back(priorDelay_3);
		//5-17 done
		break;
	}
	case 4: {
		priorRcvdCount_5++;
		double priorPktSentNums_5 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_5 / priorPktSentNums_5;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_5, ratio);

		emit(priorDelaySignal_5, delaySimTime);
		//5-17
		PacketDelay priorDelay_4 = PacketDelay();
		priorDelay_4.priorLevel = pktPriorLevel;
		priorDelay_4.time = currentTime;
		priorDelay_4.delay = delaySimTime;
		priorDelay.push_back(priorDelay_4);
		//5-17 done
		break;
	}
	case 5: {
		priorRcvdCount_6++;
		double priorPktSentNums_6 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_6 / priorPktSentNums_6;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_6, ratio);

		emit(priorDelaySignal_6, delaySimTime);
		//5-17
		PacketDelay priorDelay_5 = PacketDelay();
		priorDelay_5.priorLevel = pktPriorLevel;
		priorDelay_5.time = currentTime;
		priorDelay_5.delay = delaySimTime;
		priorDelay.push_back(priorDelay_5);
		//5-17 done
		break;
	}
	case 6: {
		priorRcvdCount_7++;
		double priorPktSentNums_7 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_7 / priorPktSentNums_7;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_7, ratio);

		emit(priorDelaySignal_7, delaySimTime);
		//5-17
		PacketDelay priorDelay_6 = PacketDelay();
		priorDelay_6.priorLevel = pktPriorLevel;
		priorDelay_6.time = currentTime;
		priorDelay_6.delay = delaySimTime;
		priorDelay.push_back(priorDelay_6);
		//5-17 done
		break;
	}
	case 7: {
		priorRcvdCount_8++;
		double priorPktSentNums_8 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_8 / priorPktSentNums_8;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_8, ratio);

		emit(priorDelaySignal_8, delaySimTime);
		//5-17
		PacketDelay priorDelay_7 = PacketDelay();
		priorDelay_7.priorLevel = pktPriorLevel;
		priorDelay_7.time = currentTime;
		priorDelay_7.delay = delaySimTime;
		priorDelay.push_back(priorDelay_7);
		//5-17 done
		break;
	}
	case 8: {
		priorRcvdCount_9++;
		double priorPktSentNums_9 = (currentTime / 1 - 15) * sourceNums;
		double ratio = (double) priorRcvdCount_9 / priorPktSentNums_9;
		if (ratio > 1) {
			ratio = 1;
		}
		emit(priorRatioSignal_9, ratio);

		emit(priorDelaySignal_9, delaySimTime);
		//5-17
		PacketDelay priorDelay_8 = PacketDelay();
		priorDelay_8.priorLevel = pktPriorLevel;
		priorDelay_8.time = currentTime;
		priorDelay_8.delay = delaySimTime;
		priorDelay.push_back(priorDelay_8);
		//5-17 done
		break;
	}
	default: {
		EV << "no idea to classify current fragment." << endl;
		break;
	}
	}
}
//5-12 done
//5-17 add by xjtutzh
void TdmaMac::createFile() {
	//仅限0~23节点使用
	if (nodeId < 0 || nodeId >= nodeNum) {
		return;
	}
	DataTemplate *dataContent = new DataTemplate();
	dataContent->setNodeId(getNodeId());  //节点编号
	dataContent->setNodeRole(getNodeRole());  //节点身份
	NodeLocation nodeLoc = NodeLocation();
	nodeLoc = getNodeLocation(getNodeId());
	dataContent->setNodeLocation(nodeLoc);  //节点位置

	cModule *pointNodeModule = retrieveNode(nodeId);
	double posX = atof(pointNodeModule->getDisplayString().getTagArg("p", 0));
	double posY = atof(pointNodeModule->getDisplayString().getTagArg("p", 1));
	dataContent->setPosx(posX);
	dataContent->setPosY(posY);

	dataContent->setWorkStatus(getWorkStatus());  //节点工作状�?
	dataContent->setAccessTime(getAccessTime());  //入网时间
	dataContent->setFrequencyCurrent(getFrequencyCurrent());  //当前频段
	dataContent->setCurrentCluster(getCurrentCluster());  //当前簇编�?
	//频谱感知
	for (int i = 0; i < 10; i++) {
		dataContent->setFrequencyDetect(i, ret[i]);
	}
	//频谱预测
	for (int i = 0; i < 10; i++) {
		dataContent->setFrequencyPredict(i, frequencyPredict[i]);
	}
	dataContent->setFrequencyDecision(frequencyDecision);    //智能决策
	dataContent->setLoad(getNodeLoad());    //节点负载
	dataContent->setEnergy(getEnergy());    //电量
	dataContent->setBeamAzimuth(getBeamAzimuth());    //波束方向
	double simtime = simTime().dbl();
	dataContent->setSimTime(simtime);    //仿真时间
//    int dataRate = 11;
	double dataRate = getCurrRemainingSlots() / 50.0 * 11;
	dataContent->setDataRate(dataRate);    //发送速率

	for (int i = 0; i < FRAME_TOTAL; i++) {
		dataContent->setAssignedSlots(i, assignedSlots[i]);    //已分时隙
		dataContent->setRemainingSlots(i, remainingSlots[i]);    //剩余时隙
	}
	//清空时间窗口内的数据
//
//    for(int i=0;i<20;i++){
//        assignedSlots[i] = 0;
//        remainingSlots[i] = 0;
//    }

	dataContent->setTotalPdr(totalPDR);    //时间窗口总投递率
	dataContent->setTotalDelay(totalDelay);    //时间窗口总时�?
	dataContent->setPriorDelay(priorDelay);    //优先级时�?
	//清空vector
	vector<PacketDelivery>().swap(totalPDR);
	vector<PacketDelay>().swap(totalDelay);
	vector<PacketDelay>().swap(priorDelay);

	dataContent->setRoutingPath(routingPath);    //路由信息

	dataContent->createNodeFile(nodeId);    //当前节点产生自身文件
	delete (dataContent);
}
void TdmaMac::createNoiseFile() {
	//仅限干扰节点使用
	if (role != DEAD) {
		return;
	}
	DataTemplate *dataContent = new DataTemplate();
	dataContent->setNodeId(getNodeId());    //节点编号
	dataContent->setNodeRole(getNodeRole());    //节点身份
	NodeLocation nodeLoc = NodeLocation();
	nodeLoc = getNodeLocation(getNodeId());
	dataContent->setNodeLocation(nodeLoc);    //节点位置
	cModule *pointNodeModule = retrieveNode(nodeId);
	double posX = atof(pointNodeModule->getDisplayString().getTagArg("p", 0));
	double posY = atof(pointNodeModule->getDisplayString().getTagArg("p", 1));
	dataContent->setPosx(posX);
	dataContent->setPosY(posY);

	dataContent->createInterfereFile(nodeId);    //干扰节点产生文件
	delete (dataContent);
}

int TdmaMac::getNodeId() {
	return nodeId;
}
//The cluster head returns 0,  change by sdh
//the regular node returns 1, and the interfering node returns 2
int TdmaMac::getNodeRole() {
	int nodeId = getNodeId();
	if (isClusterHead(nodeId)) {
		return 0;
	} else if (nodeId >= clusterNum && nodeId < nodeNum-2) {
		return 1;
	} else if (nodeId == interfereId[0] || nodeId == interfereId[1]) {
		return 2;
	}
	return -1;
}
NodeLocation& TdmaMac::getNodeLocation(int nodeId) {
	cModule *pointNodeModule = retrieveNode(nodeId);
	double posX = atof(pointNodeModule->getDisplayString().getTagArg("p", 0));
	double posY = atof(pointNodeModule->getDisplayString().getTagArg("p", 1));
//    cout<<posX<<posY<<endl;
	NodeLocation nodeLoc = NodeLocation();
	nodeLoc.nodePosX = posX;
	nodeLoc.nodePosY = posY;
	return nodeLoc;
}
int TdmaMac::getWorkStatus() {
	return workStatus;
}
double TdmaMac::getAccessTime() {
	return accessTime;
}
int TdmaMac::getFrequencyCurrent() {
	return assignedFrequency;
}
int TdmaMac::getCurrentCluster() {
	int nodeNum = getNodeId();
	if (isClusterHead(nodeNum)) {
		return nodeNum;    //簇头所在簇就是自己节点编号
	} else {
		if (CH_id == -1) {
			return nodeId;
		}
		return CH_id;    //获取当前簇，默认值是-1
	}
}

double TdmaMac::getNodeLoad() {
	double topValue = 32.0;
//    return topValue;
	return (double) getLoadNums(1);
	//(double)getLoadNums(1)/
}
double TdmaMac::getBeamAzimuth() {
	int nodeNum = getNodeId();
	if (isClusterHead(nodeNum) || CH_id == -1) {
		return 0.0;
	} else {
		return computeAzimuth(CH_id);
	}
}
int TdmaMac::getCurrAssignedSlots() {
	int currAssignedSlots = 0;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc != UNUSE) {
			currAssignedSlots++;
		}
	}
	return currAssignedSlots;
}
int TdmaMac::getCurrRemainingSlots() {    //对应自己的传输时�?
	int currRemainingSlots = 0;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			currRemainingSlots++;
		}
	}
	return currRemainingSlots;
}
//5-17 done

//5.17 by lyy
double TdmaMac::getEnergy() {
	return computeNodeRemainingEnergy(nodeId);
}

int TdmaMac::getFrequencyDecision() {
	return frequencyDecision;
}

string TdmaMac::ReadLine(string filename, int line) {
	int lines, i = 0;
	string temp;
	fstream file;
	file.open(filename.c_str());
	lines = CountLines(filename);

	if (line <= 0) {
		return "Error 1: 行数错误，不能为0或负数�?";
	}
	if (file.fail()) {
		return "Error 2: 文件不存在�?";
	}
	if (line > lines) {
		return "Error 3: 行数超出文件长度�?";
	}
	while (getline(file, temp) && i < line - 1) {
		i++;
	}
	file.close();
	return temp;
}

int TdmaMac::CountLines(string filename) {
	ifstream ReadFile;
	int n = 0;
	string tmp;
	ReadFile.open(filename.c_str());    //ios::in 表示以只读的方式读取文件
	if (ReadFile.fail())    //文件打开失败:返回0
	{
		return 0;
	} else    //文件存在
	{
		while (getline(ReadFile, tmp, '\n')) {
			n++;
		}
		ReadFile.close();
		return n;
	}
}
//5-20
void TdmaMac::initSlotOccupy() {    //初始化节�?�?0的时隙占用情�?
	for (int islot = 0; islot < SLOTNUM; islot++) {
		slotOccupy[islot] = 0;
	}
}

void TdmaMac::sendOccupyToScheduler() {
	if (nodeId != (clusterNum - 1) && nodeId != (nodeNum - 1 - clusterNum)) {
		return;
	}
	vector<int> nodeOccupy;
	for (int islot = 0; islot < SLOTNUM; islot++) {
		if (Loc_Slt_Aloc_Tab[islot].SndRcvIndc == TRANSMITTING) {
			slotOccupy[islot] = 1;
		}
	}
	for (int i = 0; i < 32; i++) {
		nodeOccupy.push_back(slotOccupy[i]);
	}
	scheduler->setSlotOccupy(nodeOccupy);
}
//5-20 done
