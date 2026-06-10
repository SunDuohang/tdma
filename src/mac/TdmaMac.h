#ifndef __INET_TDMA_MAC_H
#define __INET_TDMA_MAC_H

#include "inet/common/INETDefs.h"
#include "inet/queueing/contract/IPacketQueue.h"
#include "inet/linklayer/base/MacProtocolBase.h"
#include "inet/linklayer/common/MacAddress.h"
#include "inet/physicallayer/contract/packetlevel/IRadio.h"
#include "inet/linklayer/acking/AckingMac.h"
#include "inet/queueing/queue/PacketQueue.h"
#include "MacFrame_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/contract/ipv4/Ipv4Address.h"
#include "inet/networklayer/ipv4/IIpv4RoutingTable.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/networklayer/ipv4/Ipv4InterfaceData.h"
#include "inet/networklayer/ipv4/Ipv4RoutingTable.h"
#include "inet/routing/base/RoutingProtocolBase.h"
#include "../scheduler/TdmaScheduler.h"
#include "inet/mobility/single/DirectionalMobility.h"
#include "inet/physicallayer/antenna/AxiallySymmetricAntenna.h"
#include "inet/physicallayer/contract/packetlevel/IRadio.h"
//5-17
#include "DataTemplate.h"
#include "GlobalDataTemplate.h"
//5-17 done

#include <Python.h>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include "../tools/Tool.h"

using namespace inet;
using namespace std;

/**add dynamic data structure by xjtutzh 2022-2-14 */

/*节点状态定义*/
#define REC                      0b00000000    //接收
#define TRA                      0b00000001    //发送
#define TRAO                     0b00000010    //发送占用
#define RECB                     0b00000011    //接收阻塞
#define TRAB                     0b00000100    //发送阻塞
#define RTB                      0b00000101    //收发阻塞
#define IDL                      0b00000110    //空闲
#define INVALID_VALUE            0xff
#define UNEFCT_BLKALLOC          0x00
#define EFCT_BLKALLOC            0x01
#define BLK_PERCENT              1.0//0.6           //BRP算法中时隙块分部分所占比例

#define NEIGH_NODENUM   8 //最大邻居节点数
#define SLOTNUM    32//40     //业务段时隙数,modified by xjtutzh
#define NODENUM     26//8   //节点数,modified by xjtutzh

//#define TRANSMIT   1    //收发指示-发送
//#define RECEIVE    0    //收发指示-接收
#define TRANSMITTING   1    //收发指示-发送
#define RECEIVING    0    //收发指示-接收

#define UNUSE     0xff    //收发指示-未使用
#define INVALID_ANGLE     0xffff    //无效角度值
#define INVALID_DIST      -2    //无效距离值
#define TAB_VALID   1   //表格条目有效
#define TAB_INVALID     0   //表格条目无效
#define SLOT_VALID               1             //时隙可用
#define SLOT_INVALID             0             //时隙不可用
#define NODE_INVALID    0xfe  //无效节点
//本地时隙分配表
struct LocSltAlocTab {
	uint8_t NodeId; //通信节点ID
	uint8_t SndRcvIndc; //收发指示
	uint16_t Angle; //角度
	double Dist; //通信距离
};
//本地节点状态表
struct LocNodeStaTab {
	uint8_t IsValid; //有效标志位
	uint8_t Status[SLOTNUM]; //时隙状态
};
//邻居用户请求信息表
struct NeighSltRqtInfoTab {
	uint8_t IsValid; //收到SAR包为有效
	nodeStat Status; //各时隙状态
	uint8_t RqtSltNum; //请求时隙数
	uint8_t NeighNodeNum; //邻居节点数
	uint8_t IsGPSValid; //方位标志位
	absLocinfo AbsLoc; //绝对方位信息
	reLocinfo RelLoc; //相对方位信息
};
//时隙请求表
struct SltRqtTab {
	uint8_t IsValid; //与邻居用户请求信息表保持一致
	uint8_t IsSltUsable[SLOTNUM]; //各时隙是否可用于向应答节点发送
};
//时隙应答表
struct SltRspTab {
	uint8_t IsValid; //有效标志位
	uint8_t IsSltUsable[SLOTNUM]; //各时隙是否可用于向请求节点接收
};
//通信节点对可用时隙信息表
struct SltUsableTab {
	uint8_t IsValid; //有效标志位
	uint8_t SltUsableNum; //可用时隙数目
	uint8_t IsSltUsable[SLOTNUM]; //各时隙是否可用于当前请求节点与应答节点通信
};
//时隙分配结果表
struct SltAlocRsltTab {
	uint8_t RsltNodeID[SLOTNUM]; //各时隙分配结果
};
//本地邻居信息表-暂未使用 11-29
struct NeighInfoTab {
	uint8_t IsValid; //有效标志位,收到HELLO包则有效
	uint16_t Angle; //相对于绝对0度方向的角度，绝对0度为正x轴方向，分辨率1度
	double Dist; //距离
	int nodeLoad;
};

/*请求顺序信息表*/
struct RqtOrdTab {
	uint8_t IsValid; //有效标志位，无效则不发送SAR
	uint8_t OrdSeq[NEIGH_NODENUM]; //对应的应答节点最新请求顺序安排结果（0～31）
	uint8_t IsRqtSlt; //为“1”表示OrdSeq中有本节点，反之表示OrdSeq中没有本节点
	uint8_t RqtSlt; //本节点被安排的发送SAR的帧内时隙号（3～10）
};
/*请求顺序分配结果表*/
struct RqtOrdAlocRsltTab {
	uint8_t OrdSeq[NEIGH_NODENUM]; //应答节点对其周围节点下一次请求顺序的安排结果（0～31）
};
/*时隙分配算法相关*/
struct UsblSltBlock {
	int BeginIndic;
	int EndIndic;
	int BlkSize;
	int UsblFlag; //当可用时隙块大小大于等于2时，认为该时隙块在Block时隙分配时可用
};
struct NodeUsblSltBlock {
	struct UsblSltBlock UsblSltBlk[SLOTNUM];
	int TotlBlkNum;
};
/**add dynamic data structure by xjtutzh 2022-2-14 */

#define LIGHTSPEED 300*10e6 // 300,000,000 m/s
#define EPSILON 0.000001 // 1 us
#define ADV_M_SIZE 128 // size of ADV message (bit)
#define INADV_M_SIZE 128
#define JOIN_M_SIZE 128 // size of JOIN message (bit)
#define SCHED_M_SIZE 128+64 // size of
#define DATA_M_SIZE 2000 // size of DATA message (bit)
#define COMP_FACTOR 10.0
#define RELAY_M_SIZE 128
#define MAX_DIST(range) (range)
#define BS_DIST(x,y) (sqrt(pow((x),2) + pow((y),2)))
#define ONE_TX_PER_ROUND
#define BS_ID 999999
#define INVALID_ID 99
#define INVALID_NODE_ENTRY -1  //指示簇头表内无效节点
/**statement:指示6为公共频段编号，0~4为对应簇内频段编号，5为簇头簇频段编号
 * */
#define COMMON_FREQUENCY 5 //指示公共频段
#define MODE_DURATION 20
//指示优先级个数
#define PRIORITY_NUM 9

class TdmaScheduler;
//3.15
//class DirectionalMobility;

struct NbTab { //邻居信息表
	int Local_ID; //本地节点id
	int NB_ID; //邻居节点id
	int NB_LOAD; //邻居负载
	int createTime; //该表项最长的生存时间
	int isValid; //该邻居表项是否有效。1表示有效，0表示无效
	double SNR; //信噪比
	double energy;
};

struct CanNbTab { //候选邻居表
	int can_nb_ID; //候选邻居节点id
	int can_nb_LOAD; //邻居负载
	int createTime; //该表项最长的生存时间
	int isValid; //该邻居表项是否有效。1表示有效，0表示无效
	double can_nb_SNR; //信噪比
	double energy;
};

struct TcTab {
	int T_dest_ID;
	int T_last_ID;
	int T_LOAD; //候选邻居负载
	int createTime; //该表项最长的生存时间
	int isValid; //该拓扑表项是否有效。1表示有效，0表示无效
	double SNR; //信噪比
	double energy;
};
struct TLNB {
	int TL_NB_ID;
	double TL_NB_ENERGY;
	int TL_NB_LOAD; //候选邻居负载
	double TL_NB_SNR; //信噪比
};
struct TLTAB {
	int TLSign;
	int TLSeq;
	int TLId;
	int TLNbCnt;
	TLNB TL_NB[8];
};
struct ETLNB {
	int ETL_NB_ID;
	double ETL_NB_ENERGY;
	int ETL_NB_LOAD; //候选邻居负载
	double ETL_NB_SNR; //信噪比
};
struct ETLTAB {
	int ETLSign;
	int ETLSeq;
	int ETLId;
	int ETLNbCnt;
	ETLNB ETL_NB[16];
};

/**3.10 by lyy，添加了簇内频段信息表*/
struct FreTab {
	int F_node_id;
	int frequency[10];
};

/**12.31 by lyy,添加了簇内节点表，表项包含了节点所属的簇首id，节点在簇内的虚拟id,节点的真实id,该表项的序列号*/
struct InClusterNodeTab {
	int C_head_ID;
	int I_virtual_ID;
	int I_real_ID;
	int I_SEQ;
};

//define nodeRole
enum nodeRole {
	SENSOR,
	IN_CLUSTER,
	CH,
	CH_FULL,
	CH_VACANT,
	DEAD
};

//5-6 by xjtutzh
//define accessmode
enum ScheduleMode {
	FIXED,
	DYNAMIC,
	MIXED,
	RESERVED
};
//5-6 done

//define nodeListEntry
struct nodeListEntry {
	int clusterHeadId; //簇头id
	int virtualNodeId;
	int nodeOriginalId; //节点的原生Id（节点的索引作为节点的簇内id）
	bool isValid; //是否有效（目前为预留位）
	bool isOneHop; //是否一跳（区别一跳和两跳）
};
/** @brief
 * Implementation of the MAC layer
 *
 *    @author Konrad Fuger, TUHH ComNets
 *    @date August 2020
 */
/**
 * 1.2 by lyy,添加了簇首信息传输、数据传输和切频的调度指令
 */
class TdmaMac: public AckingMac {
protected:
	int nodeNum = 0;		  		// nodeNum 网络中节点数量  在接口中重新设置
	int interfereId[2];				// interfereId ID
	int clusterNum;					// cluster num = N_ch
	int interfereNodeNum = 0;
	int superFrameNum = 20; 		// The number of tdma frames included in the superframe

	double maxPktLifeTime = 2.0;			// 包在网络中最大存活时间
	// start time
	simtime_t startTime = 0;

	void initClusterRole();

	// 预设角度集合
	const std::vector<double> angleTable = {
	    0, 25, 45, 60, 85, 95, 115, 125, 145,
	    170, 185, 205, 225, 240, 260, 280, 295, 315, 350
	};

	// 可用频率
	const std::vector<double> availableFre = {0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13};

	//5-12 by xjtutzh
	double accessTime = 0.0; //标志入网时间
	double setAccessTime(double relativeTime);
	long calculateExpectedSentPackets();
	void execDataAnalysis(Packet *packet, int pktPriorLevel);
	//5-12 done

	//5-6 by xjtutzh
	int accumulatedSlotNums = 0;
	int getCurrentFrameSlotUsage(ScheduleMode mode, bool isAccessFrame); //获取当前帧的发送时隙数
	int getAccumulatedSlotUsage(); //获取仿真到当前时间的总发送时隙数
	void setAccumulatedSlotUsage(int currSlots); //用于累加当前帧的时隙数

	int computeTransmissionTimes(int nodeId);
	//5-6 done

	//4-16 by xjtutzh
	int accessMode; //用于指示入网调度,0-全向，1-定向，2-旁瓣
	//4-8 xjtutzh
	int scheduleMode;    //用于指示调度模式

	/**interference related codes: 2022-3-24 by xjtutzh */
	//定义两条调度消息
	cMessage *setFrequencyToFrame = nullptr;
	cMessage *setBackFrequency = nullptr;

	/** */

	/**statistics by xjtutzh*/
	//add 5-12 by xjtutzh
	//统计分组投递总时延
	simsignal_t delaytimeSignal;
	simsignal_t priorDelaySignal_1;
	simsignal_t priorDelaySignal_2;
	simsignal_t priorDelaySignal_3;
	simsignal_t priorDelaySignal_4;
	simsignal_t priorDelaySignal_5;
	simsignal_t priorDelaySignal_6;
	simsignal_t priorDelaySignal_7;
	simsignal_t priorDelaySignal_8;
	simsignal_t priorDelaySignal_9;

	//统计分组投递率
	simsignal_t pktDeliveryRaitonSignal;
	int pktRcvdCount;
	//统计多优先级投递率
	simsignal_t priorRatioSignal_1;
	int priorRcvdCount_1;
	simsignal_t priorRatioSignal_2;
	int priorRcvdCount_2;
	simsignal_t priorRatioSignal_3;
	int priorRcvdCount_3;
	simsignal_t priorRatioSignal_4;
	int priorRcvdCount_4;
	simsignal_t priorRatioSignal_5;
	int priorRcvdCount_5;
	simsignal_t priorRatioSignal_6;
	int priorRcvdCount_6;
	simsignal_t priorRatioSignal_7;
	int priorRcvdCount_7;
	simsignal_t priorRatioSignal_8;
	int priorRcvdCount_8;
	simsignal_t priorRatioSignal_9;
	int priorRcvdCount_9;
	// Calculate the packet loss rate
	simsignal_t pktArrivalRateSignal;


	/** */
	/**添加动态资源分配相关数据结构和方法  by xjtutzh*/
	//TAB data structure
//	LocSltAlocTab Loc_Slt_Aloc_Tab[SLOTNUM];    //本地时隙分配表
//	NeighInfoTab *Neigh_Info_Tab = nullptr;    //本地邻居信息表
//	LocNodeStaTab *Loc_Node_Sta_Tab = nullptr;    //本地节点状态表
//	NeighSltRqtInfoTab *Neigh_Slt_Rqt_Info_Tab = nullptr;    //邻居用户请求信息表
//	SltRqtTab *Slt_Rqt_Tab = nullptr;    //时隙请求表
//	SltRspTab *Slt_Rsp_Tab = nullptr;    //时隙应答表
//	SltUsableTab *Slt_Usable_Tab = nullptr;    //通信节点对可用时隙信息表
//	RqtOrdTab *Rqt_Ord_Tab = nullptr;    //请求顺序信息表
//	SltAlocRsltTab Slt_Aloc_Rslt_Tab;    //时隙分配结果表
//	RqtOrdAlocRsltTab Rqt_Ord_Aloc_Rslt_Tab;    //请求顺序分配结果表
//	/**
//	 * 簇内节点表的定义，因为入网并未告知簇内节点簇首节点id，所以该表在簇首和簇内节点的洪泛并未进行区分，所有的表项均进行洪泛
//	 * 至多需要洪泛5*8个条目,在一个时隙洪泛完成,在业务数据段的33时隙和信令段的43时隙进行洪泛
//	 */
//	InClusterNodeTab *inClusterNode_Tab = nullptr;

	//TAB data structure
	LocSltAlocTab Loc_Slt_Aloc_Tab[SLOTNUM];
	std::vector<NeighInfoTab> Neigh_Info_Tab;
	std::vector<InClusterNodeTab> inClusterNode_Tab;
	std::vector<LocNodeStaTab> Loc_Node_Sta_Tab;
	std::vector<NeighSltRqtInfoTab> Neigh_Slt_Rqt_Info_Tab;
	std::vector<SltRqtTab> Slt_Rqt_Tab;
	std::vector<SltRspTab> Slt_Rsp_Tab;
	std::vector<SltUsableTab> Slt_Usable_Tab;
	std::vector<RqtOrdTab> Rqt_Ord_Tab;
	SltAlocRsltTab Slt_Aloc_Rslt_Tab;
	RqtOrdAlocRsltTab Rqt_Ord_Aloc_Rslt_Tab;

	/**
	 * 预测网络所需要的参数
	 */
	int predictData[20][10] = { { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
								{ 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 } };
	int nonNoise = 0;
	int pre_loc = 0;
	int pre_len = 20;

	int reSendInterCluster = 0;

	//init methods
	void initLocalTable();
	void InitNeighInfoTab();
	void InitLocSltAlocTab();
	void InitLocNodeStaTab();
	void InitNeighSltRqtInfoTab();
	void InitSltRqtTab();
	void InitSltRspTab();
	void InitSltUsableTab();
	void InitSltAlocRsltTab();
	void InitRqtOrdAlocRsltTab();
	void InitRqtOrdTab();
	void InitRqtOrdTab(int rspNodeId);
	//gener methods
	void GenSltRqtTab();
	void GenSltRspTab();
	void GenSltUsableTab();
	//update methods
	void UpdateLocSltAlocTab(int rspNodeId);
	void UpdateLocNodeStaTab();

	int getCurrentSAANodeId();

	cMessage *updateSltAlocSelfMessage = nullptr;
	cMessage *updateFormerSltAlocSelfMessage = nullptr;
	cMessage *updateLaterSltAlocSelfMessage = nullptr;

	cMessage *BRPSltAlocSelfMessage = nullptr;

	simtime_t getNextSlotToTransmit();
	simtime_t getSlotInFrameToTransmit();

	bool hasDataGrant();
	bool hasDataFutureGrant();

	//get node load
	int getLoad();

	int getLoadNums(int mode = -1);

	//check wether nodeId is in neighTab
	bool isNeigh(int neighNodeId);

	//get neigh nums
	int calculNeighNum();

	void BRPSltAlocAlgorithm(double BlkPercent);

	int CalNeighNodeNum();

	void displayLocSltAlocTab();
	void displaySltAlocRsltTab();
	void displayNeighInfoTab();

	double getLocSlotUsage();
	void bubbleSlotUsage();
	/**添加动态资源分配相关数据结构和方法  by xjtutzh*/

	/**添加优先级队列相关数据结构 2022-2-27 by xjtutzh */
	vector<cQueue*> dataQueues;    //对应簇内5个优先级队列，基础队列为txQueue
	vector<cQueue*> dataHopQueues;    //对应簇间5个优先级队列，基础队列为hopQueue
	vector<cQueue*> dataHeadHopQueues;    //对应簇间5个优先级队列，基础队列为headHopQueue

	int getPktPrior(Packet *packet);    //数据包分拣函数，通过“-0”确定数据包的端口号以分配优先级，返回值为端口号，缺省值为3000
	int dispatchPktByPrior(int destPortId);    //根据该函数将对应端口号的包发到对应的优先级队列

	bool hasDataToSend();
	bool hasCachedDataToSend();
	bool hasCachedHeadDataToSend();
	int getClusterHeadPacketNumber();	//	get the number of data packets of the cluster head node change by sdh
	bool hasPriorDataToSend(vector<cQueue*> queues);
	cQueue* getPriorQueuePkt(vector<cQueue*> queues);
	/**添加优先级队列相关数据结构 2022-2-27 done */

	//添加切频相关工具函数，by xjtutzh
	void setNodeFrequency(int currNodeId, int designedFrequency);
	void initNodesFrequency();
	cMessage *setNodesFrequencyToCommonMessage = nullptr;
	cMessage *setNodesFrequencyToDesignedMessage = nullptr;
	//添加簇首节点表和其拷贝,全向版本
	//簇头节点列表条目1.初始化:Initialize;2.增加:1hop应答，createTXSched();2hop应答，CHtoRELAY();3.清除，reset()方法
	nodeListEntry nodeListForAccessing[7];
	nodeListEntry nodeListForTC[7];
	void initNodeListForAccessing();
	void initNodeListForTC();
	void displayNodeList();
	void copyNodeListInThisRound(int maxRound);    //通过修改轮数即可三个版本通用
	void sendClusterNodesToScheduler();
	int assignedFrequency;    //预留的节点簇内频段数，

	/**
	 * 一些参数和数据结构的定义
	 */
	nodeRole role;
	bool alreadyCH = false; // indicates whether the node has elected himself a CH or not in the current round
	vector<Packet*> msgBuf; //used as access-related pkt buffer
	int space; //node nums in cluster
	int range; //it will be the max communication range of nodes
	int CH_id = -1;         // Cluster-Head id
	double CH_dist;         // Cluster-Head distance
	int RELAY_id = -1;         // RELAY id
	double RELAY_dist;
	int clusterN;
	int headerLength = 0;    // AckingMacFrame header length in bytes
	//update or insert when handling pkt from 1-hop node
	//clear at round one
	map<int, bool> clusterNodeTab;
	IIpv4RoutingTable *rt = nullptr;
	IInterfaceTable *ift = nullptr;
	InterfaceEntry *interface80211ptr = nullptr;
	int interfaceId = -1;
	int superFrame[20] = { 0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6 };
	double snr = 0.0;

	/** Reference to the scheduler instance */
	TdmaScheduler *scheduler = nullptr;
//    3.15
	DirectionalMobility *mobility = nullptr;
	//    3.26
	inet::physicallayer::AxiallySymmetricAntenna *basegainMode = nullptr;
	/** Schedule as derived by the scheduler */
	vector<int> schedule;

	/** map for nodeId and macAddress*/
	map<int, MacAddress> nodeMacAddrs;

	/** map for nodeMac and nodeLoad*/
	/**邻居列表中修改存储的信息由源地址变为源节点ID--修改，更正回mac地址*/
	map<MacAddress, int> nodeLoadTab;

	/** used for assign the slot*/
	vector<int> slotAssignment;

	/** Id of this mac layer as obtained by the scheduler */
	int nodeId;

	/** Slot duration */
	double slotDuration;

	/** Number of slots per frame */
	int frameLength;

	/** Counter to control retransmissions */
	int currentTransmissionAttemps = 0;

	/** Max number of retransmissions */
	int numRetries;

	/** Segment Length of data */
	int nodeSection = 32;

	/** Segment Length of ctrl data */
	int ctrlSection = 4;

	/** Segment Length of gap data */
	int gapSection = 4;

	/** Self message to recognize timeouts */
	cMessage *transmissionSelfMessage = nullptr;
	cMessage *inClusterTransmissionSelfMessage = nullptr;

	/** Self message to recognize ctrlMsg */
	cMessage *ctrlSelfMessage = nullptr;
	cMessage *inClusterCtrlSelfMessage = nullptr;

	cMessage *setChannelMessage = nullptr;
	cMessage *setChannel2SelfMessage = nullptr;


	/** Self message to recognize gapMsg */
	cMessage *gapSelfMessage = nullptr;

	/** Self message to recognize access msg */
	cMessage *accessSelfMessage = nullptr;
	cMessage *resetAccessSelfMessage = nullptr;

	cMessage *accessDirectedSelfMessage = nullptr;
	cMessage *resetDirectedAccessSelfMessage = nullptr;

	cMessage *transAccessFrameSelfMessage = nullptr;

	cMessage *updateCHPicSelfMessage = nullptr;
	cMessage *updatePicSelfMessage = nullptr;
	cMessage *updateNodeToCHPicSelfMessage = nullptr;
	cMessage *turnOffBeamSelfMessage = nullptr; 	// 关闭波束显示

	cMessage *callPyForPreAndDecMessage = nullptr;
	/** A packetQueue used for signal control*/
	cQueue ctrlQueue;

	/** A packetQueue used for signal gap*/
	cQueue gapQueue;

	/** A packetQueue used for cache other nodes' packet*/
	cQueue hopQueue;
	cQueue headHopQueue;

	double hopWeight;
	double loadWeight;
	double snrWeight;
	double energyWeight;

	/**簇内邻居信息表,簇内最多8个节点*/
	NbTab Inb_Tab[8];
	/**簇内候选邻居信息表,簇内最多8个节点*/
	CanNbTab Icnb_Tab[8];

	/**簇内邻居表项的个数*/
	int inbseq = 0;

	int icnbseq = 0;

	TLTAB Tl_Tab[8];
	int tl_no = 0;

	ETLTAB Etl_Tab[16];
	int etl_no = 0;

	/**簇内拓扑表*/
	TcTab Tc_Tab[100];

	/**簇内拓扑表项的个数*/
	int tc_no = 0;

	/**簇内拓扑表项遍历的位置*/
	int t_loc = 0;

	/**簇内拓扑表项剩余待发条目*/
	int t_recnt;

	/**簇内TC包序号*/
	int tcseq = 0;

	/**簇内继续组TC包标志位*/
	bool sendtc_flag = true;

	/**簇间邻居信息表，暂定簇首个数为16，后期再进行更改*/
	NbTab Enb_Tab[16];

	CanNbTab Ecnb_Tab[16];

	/**簇间邻居表项的个数*/
	int enbseq = 0;

	int ecnbseq = 0;

	/**簇间拓扑表，簇间拓扑表的条目至多只有16*15，在一个时隙完全可以洪泛完成，在业务数据段的34时隙进行洪泛*/
	TcTab Etc_Tab[240];

	/**簇间拓扑表项的个数*/
	int etc_no = 0;

	/**簇间拓扑表项遍历的位置*/
	int ich_loc = 0;

	/**簇间拓扑表项剩余待发条目*/
	int ich_recnt;

	/**簇间TC包序号*/
	int ichseq = 0;

	/**簇间继续组TC包标志位*/
	bool sendich_flag = true;

	/**簇内节点表项的个数*/
	int in_cn_no = 0;

	/**簇内节点表项遍历的位置*/
	int in_cn_loc = 0;

	/**簇内节点表项剩余待发条目*/
	int in_cn_recnt;

	/**簇内CN包序号*/
	int in_cnseq = 0;

	/**簇间继续组CN包标志位*/
	bool in_sendcn_flag = true;

	/**跟路由有关的数据结构*/
	//限制节点数目最多为128个，簇内最多2跳，簇间最多8跳
	int RtTab[128][2];
	double globalTopology[128][128];
	int dis[128];
	int path[128];
	bool visited[128];

	FreTab fre_tab[8];
	int fre_no = 0;

	int frequency[5];

	/**
	 * 功能函数或者辅助函数
	 */
	/** OMNeT++ initialization function */
	void initialize(int stage) override;

	/** Handle self message */
	virtual void handleSelfMessage(cMessage *message) override;

	/** Handle packet from upper layer (RLC) */
	virtual void handleUpperPacket(Packet *packet) override;

	/** Handle packet from lower layer (radio:upperLayerOut)*/
	virtual void handleLowerPacket(Packet *packet) override;

	/** Handle message when down */
	virtual void handleMessageWhenDown(cMessage *message) override;

	/** Callback function for another MAC instance to acknowledge a frame */
	virtual void acked(Packet *frame) override;

	/** Overwritten function to prohibit the radio from causing transmissions */
	void receiveSignal(cComponent *source, simsignal_t signalID, intval_t value, cObject *details) override;

	/** Get a following transmission slot in current frame */
	simtime_t getNextTransmissionSlot();

	/** Get a following transmission slot in current frame */
	simtime_t getNextTransmissionSlot(int endIndex);

	/** Get the first slot assigned to me in the next frame */
	simtime_t getFirstSlotInNextFrame();

	/** Get the first slot assigned to me in the next frame */
	simtime_t getFirstSlotInNextFrame(int startIndex, int endIndex);

	/** Get current slot index*/
	int getCurrentSlotIndex();
	// get current frame index
	int getCurrentFrameIndex();

	/** Get NodeId by its macAddr */
	int getIdByMacAddr(MacAddress nodeMacAddr);

	/** Get NodeId by its ipv4Addr */
	int getIdByIpv4Addr(Ipv4Address nodeIpv4Addr);

	/** Check wether there is a grant in the current schedule */
	bool hasGrant();

	/** Check wether there is a grant in the current schedule */
	bool hasGrant(int startIndex, int endIndex);

	/** Check wether there is a grant in the current schedule and whether this one is in the future */
	bool hasFutureGrant();

	/** Check wether there is a grant in the current schedule and whether this one is in the future */
	bool hasFutureGrant(int endIndex);

	/** resolve macAddr for given node*/
	MacAddress resolveMacAddress(const char *nodeMacAddr);

	/** resolve ipv4Addr for given node*/
	Ipv4Address resolveIpv4Address(const char *nodeMacAddr);

	//get current frame type
	MacFrameType getFrameType();

	/**
	 * 数据结构打印函数
	 */
	/** display nnodeLoadTAb info*/
	void displayNodeLoadTab();

	//display node schedule
	void displayNodeSchedule();

	void displayClusterNodeTab();

	//dispaly neighbour node table
	void displayNbTab();

	//print a TCTab
	void printfTcTab();
	void printfEtcTab();

	//print a globalTopology
	void printGlobalTopology();

	//display route table
	void printRtTab();

	//dispaly between cluster neighbour node table
	void displayCNbTab();

	//display incluster node table
	void displayInClusterNodeTab();

	//dispaly inClusterHead toplogy table
	void printfICHTab();

	//void printfFRETab();

	/**
	 * 收到包之后的处理函数
	 */
	//handle kinds of packets
	void handlePkt(MacFrameType frameTyp, Packet *packet);

	//handle a HELLO pkt
	void handleHelloFrame(Packet *HelloFrame);

	//handle a TC pkt
	void handleTcFrame(Packet *TcFrame);

	//handle a REPLY pkt
	void handleReplyFrame(Packet *ReplyFrame);

	//handle a CN pkt
	void handleCnFrame(Packet *CnFrame);

	//handle a ICH pkt
	void handleIchFrame(Packet *IchFrame);

	void handleFreFrame(Packet *FreFrame);

	//handle a SAR pkt
	void handleSARFrame(Packet *SarFrame);

	//handle a SAA pkt
	void handleSAAFrame(Packet *SAAFrame);

	//handle a GAPSAA pkt
	void handleGAPSARFrame(Packet *GAPSARFrame);

	//handle a GAPSAR pkt
	void handleGAPSAAFrame(Packet *GAPSAAFrame);

	//handle a ICR pkt
	void handleICR(Packet *packetICR);

	void handleMAdvFrame(Packet *MAdvFrame);
	void handleMInAdvFrame(Packet *MInAdvFrame);
	void handleMJoinFrame(Packet *MJoinFrame);
	void handleMForRelayFrame(Packet *MForRelayFrame);
	void handleMRelayFrame(Packet *MRelayFrame);
	void handleMRReplyFrame(Packet *MRReplyFrame);
	void handleMScheduleFrame(Packet *MScheduleFrame);

	void handleMAdvDirectedFrame(Packet *MAdvDirectedFrame);
	void handleMJoinDirectedFrame(Packet *MJoinDirectedFrame);
	void handleMScheduleDirectedFrame(Packet *MScheduleDirectedFrame);
	void handleMInAdvDirectedFrame(Packet *MInAdvDirectedFrame);
	void handleMForRelayDirectedFrame(Packet *MForRelayDirectedFrame);
	void handleMRelayDirectedFrame(Packet *MRelayDirectedFrame);
	void handleMRReplyDirectedFrame(Packet *MRReplyDirectedFrame);

	void handleMAdvSidelobeFrame(Packet *MAdvSidelobeFrame);
	void handleMJoinSidelobeFrame(Packet *MJoinSidelobeFrame);
	void handleMScheduleSidelobeFrame(Packet *MScheduleSidelobeFrame);
	void handleMInAdvSidelobeFrame(Packet *MInAdvSidelobeFrame);
	void handleMForRelaySidelobeFrame(Packet *MForRelaySidelobeFrame);
	void handleMRelaySidelobeFrame(Packet *MRelaySidelobeFrame);
	void handleMRReplySidelobeFrame(Packet *MRReplySidelobeFrame);

	//判断这个包该节点是否应该接收
	bool dropFrameNotForUs(Packet *packet);

	/**
	 * 各种包的创建函数
	 */
	//create a pointed pkt;
	Packet* createPkt(MacFrameType frameType, int destNodeId = -1, int forRelayId = -1);

	//create a SAR pkt;
	Packet* createSAR(int rspNodeId);

	//create a SAA pkt;
	Packet* createSAA();

	//create a Hello pkt;
	Packet* createHELLO();

	Packet* createREPLY();
	//create a GAPSAA pkt;
	Packet* createGAPSAA();

	//create a GAPSAR pkt;
	Packet* createGAPSAR();

	//create a TC packet and send
	Packet* createTC();
	//create a CN packet and send
	Packet* createCNFrame();

	//create a ICH packet and send
	Packet* createICHFrame();

	Packet* createFREFrame();

	Packet* createMAdvFrame();
	Packet* createMInAdvFrame();
	Packet* createMJoinFrame(int destCHId);
	Packet* createMForRelayFrame(int destRelayId);
	Packet* createMRelayFrame(int relayCHId);
	Packet* createMRReplyFrame();
	Packet* createMScheduleFrame();

	Packet* createMAdvDirectedFrame();
	Packet* createMJoinDirectedFrame(int destCHId);
	Packet* createMScheduleDirectedFrame(int destNodeId);
	Packet* createMInAdvDirectedFrame();
	Packet* createMForRelayDirectedFrame(int destRelayId);
	Packet* createMRelayDirectedFrame(int destCHId, int forRelayId);
	Packet* createMRReplyDirectedFrame(int destRelayId, int forRelayId);

	Packet* createMAdvSidelobeFrame();
	Packet* createMJoinSidelobeFrame(int destCHId);
	Packet* createMScheduleSidelobeFrame(int destNodeId);
	Packet* createMInAdvSidelobeFrame();
	Packet* createMForRelaySidelobeFrame(int destRelayId);
	Packet* createMRelaySidelobeFrame(int destCHId, int forRelayId);
	Packet* createMRReplySidelobeFrame(int destRelayId, int forRelayId);

	/**
	 * 入网相关的功能函数
	 */
	//get node module by nodeId
	virtual cModule* retrieveNode(int moduleNodeId);
	//get distance from currNode to destNode
	virtual double distance(int destNodeId);
	//get distance from 2 pointed node
	virtual double distance(int pointId1, int pointId2);
	//cluster election
	virtual void selfElection();
	// General self-election function - applicable to networks of any scale
	// Dynamically calculate the number of frames required at each stage based on the formula
	// selfElectionGeneral 缓存变量
	bool isElectionFramesInitialized = false;
	int totalElectionFrames = 0;
	int electionBoundary1 = 0;
	int electionBoundary2 = 0;
	int electionBoundary3 = 0;
	int electionBoundary4 = 0;
	int electionBoundary5 = 0;
	int electionBoundary6 = 0;
	int electionBoundary7 = 0;
	void initElectionFrames();
	virtual void selfElectionGeneral();
	// Auxiliary function: Set the display color based on the cluster head ID
	virtual void setClusterHeadColor(int chId);
	virtual void setBeamColor(int chId);

	/**
	 * version 1: full clustering 2021-12-23 by xjtutzh
	 */
	//CH advertisment
	virtual void advertisementPhase();
	virtual void broadcastADV();
	virtual void chooseCH();
	virtual void createTXSched();
	virtual void broadcastIN();
	virtual void chooseRELAY();
	virtual void RELAYtoCH();
	virtual void CHtoRELAY();
	virtual void RelayCreateTXSched();
	virtual void reset();
	bool isClusterHead(int currNodeId);

	/**
	 * version 2: directed clustering 2021-12-23 by xjtutzh
	 */
	/** A packetQueue used for access */
	cQueue accessQueue;
	virtual int computeAzimuth(int destNodeId);
	virtual void roundStart();
	virtual void roundStart100();
	virtual void broadcastADVDirected();
	virtual void chooseCHDirected();
	virtual void OnehopResponse(int relRound);
	virtual void OnehopResponse100(int relRound);
	void sendAccessPktsInBuffer();
	virtual void broadcastINDirected();
	virtual void chooseRELAYDirected();
	virtual void RELAYtoCHDirected();
	virtual void CHtoREALYDirected();
	virtual void TwohopResponse();
	simtime_t getNextUpdatePicSlot();
	virtual void resetDirected();

	/**
	 * version 3: sidelobe clustering 2021-12-25 by xjtutzh
	 */
	cQueue accessSidelobeQueue;
	cMessage *accessSidelobeSelfMessage = nullptr;
	cMessage *resetSidelobeAccessSelfMessage = nullptr;
	cMessage *transSidelobeAccessFrameSelfMessage = nullptr;
	cMessage *updateSidelobeCHPicSelfMessage = nullptr;
	cMessage *updateSidelobePicSelfMessage = nullptr;
	virtual void resetSidelobe();
	virtual int computeAzimuthSidelobe(int destNodeId);
	virtual void sendAccessPktsInBufferSidelobe();
	virtual void roundStartSidelobe();
	virtual void broadcastADVSidelobe();
	virtual void chooseCHSidelobe();
	virtual void OnehopResponseSidelobe(int relRound);
	virtual void broadcastINSidelobe();
	virtual void chooseRELAYSidelobe();
	virtual void RELAYtoCHSidelobe();
	virtual void CHtoREALYSidelobe();
	virtual void TwohopResponseSidelobe();
	simtime_t getSidelobeNextUpdatePicSlot();

	/**
	 *路由相关函数
	 */
	//recieve TC packet
	void recvTC();

	//initialize a TCTab
	void initTcTab();

	// initialize a globalTopology
	void initGlobalTopology(double hopWeight, double loadWeight, double snrWeight, double energyWeight);

	//initialize a ICHTab
	void initICHTab();

	//initialize a inClusterNodeTab
	void initInClusterNodeTab();

	// 迪杰斯特拉算法
	void Dijkstra(int src);

	//路由的计算
	void calcuRoute(int nodeId);

	//获取路径的下一跳地址，此方法暂时弃置
	int getFirstRouteNode(int src, int des);

	//sort a TCTab
	void sortTcTab();

	//sort a ICHTab
	void sortICHTab();

	//sort a inClusterNodeTab
	void sortInClusterNodeTab();

	//void sortFRETab();

	//判断两个节点之间是否可达
	bool isRoutable(int start, int end);

	//return the head id of the node
	int findCH(int nodeId);

	void initFRETab();
	void initInbTab();
	void initIcnbTab();
	void initEnbTab();
	void initEcnbTab();
	void updateInbToTl();
	void updateEnbToEtl();
	void copyTlToTc();
	void copyEtlToEtc();
	void checkTLSign();
	void checkETLSign();
	void updateTLTabForTLSign();
	void updateETLTabForETLSign();
	void printTL();
	void printETL();

	/**
	 * python模块调用函数
	 */
//     int callPythonFunc(int array[]);
	int callPyForDecision(int array[]);
	void callPyForPrediction(int array[]);
	bool isNonNoise(int array[]);
	int getFrequency(int id, int fre);
	int cluFre[5];
	void getAllClusterFre();

	void deleteFromNbTab();
	void deleteFromTcTab();
	void deleteFromCnbTab();
	void deleteFromIchTab();

//     3.15
	virtual double getPosX(int destNodeId);
	virtual double getPosY(int destNodeId);

	int getFrameDestNodeId(Packet *packet, MacFrameType packetType);

	int getCurrSAANodeId();

	//3-24 产生并广播干扰包
	void createAndSendInterfere();
	Packet* createInterfereFrame();
	cMessage *startInterferingMsg = nullptr;

	//3-30 干扰
	void computeInterference(int idNum);
	int ret[10];
	//3-30 SIR
	int computeSIR(int nodeId, int NeighbornodeId, int InnerClusterBandIdx);
	double SIR = 0;

	double computeCHLinkSIR(int nodeCHId, int NeighbornodeCHId);
	cMessage *startCalculatingMsg = nullptr;
	bool isCurrentBandInterfered(int CurrentBand, int InterferenceBandIdxSet[6]);
	double computeLinkSIRwithMultiBandInterference(int nodeId, int NeighbornodeId);
	double computeLinkSIRwith2ndBandInterference(int nodeId, int NeighbornodeId);

	void computeMultiBandInterference(int RecvnodeId);
	void compute2ndBandInterference(int RecvnodeId);

	//计算节点剩余电量
	double computeNodeRemainingEnergy(int nodeId);
	double currentNodeRemainingEnergy = 0;

	//计算链路通断状态
	bool isCurrentBandInterfered2Nodes(int CurrentBand, int InterferenceBandIdxSet[]);
	int isCurrentLinkTransmissionPossible(int nodeId, int NeighbornodeId);
	int CurrentLinkStatus = 0;

public:
	/** Callback function for the scheduler to set a schedule */
	void setSchedule(vector<int> newSchedule);
	//3-24
	void getInterfere();
	void generateInterfere();
	int readFrequency(int ch_id);
	//3-24 干扰节点周期调度表,1表示对应第1个8s持续发干扰包
	int interfere[18] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0 };

	/** Callback function for the scheduler to set a slotAssignment */
	void setSlotAssignment(vector<int> newSlotAssignment);
	/** Standard Constructor */
	TdmaMac();

	/** Standard Destructor */
	virtual ~TdmaMac();

	//4-3 add by xjtutzh
	void callTimer();

	//5-17 add by xjtutzh\
     //实现文件的创建
	void createFile();
	void createNoiseFile();

	int getNodeId();
	int getNodeRole();
	NodeLocation& getNodeLocation(int nodeId);
	int getHeadHopQueueLength();  // Get the number of packets in headHopQueue
	int workStatus = 0;    //0-工作状态，1-待机状态
	int getWorkStatus();
	double getAccessTime();
	int getFrequencyCurrent();
	int getCurrentCluster();

	double getNodeLoad();
	double beamAzimuth;
	double getBeamAzimuth();
	int assignedSlots[FRAME_TOTAL];		// The current frame has been allocated a time slot
	int remainingSlots[FRAME_TOTAL];    // The remaining time slot of the current frame
	int getCurrAssignedSlots();
	int getCurrRemainingSlots();
	vector<PacketDelivery> totalPDR;
	vector<PacketDelay> totalDelay;
	vector<PacketDelay> priorDelay;

	//5.18 add by lyy,routeinfo for a single node
	vector<vector<double>> routingPath;
	vector<double> pathList;
	double minEnergy = 1.0;

	//5.18 add by lyy, linkStatus for the global topology
	vector<vector<int>> linkStatus;

	double getEnergy();

	int frequencyPredict[10];
	int frequencyDecision;
	int getFrequencyDecision();

	string ReadLine(string filename, int line);
	int CountLines(string filename);

	//5-17 done

	//5-20
	int slotOccupy[32];
	void initSlotOccupy();
	void sendOccupyToScheduler();

	double calculateAndMatchAngle(double x1, double y1, double x2, double y2);
};

#endif

