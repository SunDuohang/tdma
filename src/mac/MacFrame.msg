//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
//
import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;
import inet.linklayer.common.MacAddress;

cplusplus {{
using namespace inet;
#define SLOTNUM  32
#define NEIGHNUM 8
//#define NODENUM  26
#define CLUSTER_SPACE 8
}}

//mac frame type
//register here if needed
enum MacFrameType
{
    SAR = 1;
    SAA = 2;
    HELLO =3;
    GAPSAR = 4;
    GAPSAA = 5;
    REPLY = 6;
    TC = 7;
    ICR = 8;
    
    //fullplex pkts
    M_ADV = 9;
    M_IN_ADV = 10;
    M_JOIN = 11;
    M_FOR_RELAY = 12;
    M_RELAY = 13;
    M_RREPLY = 14;
    M_SCHEDULE = 15;
    
    //directed pkts
    M_ADV_D = 16;
    M_JOIN_D = 17;
    M_SCHEDULE_D = 18;
    M_IN_ADV_D = 19;
    M_FOR_RELAY_D = 20;
    M_RELAY_D = 21;
    M_RREPLY_D = 22;
    
    //sidelobe pkts
    M_ADV_S = 23;
    M_JOIN_S = 24;
    M_SCHEDULE_S = 25;
    M_IN_ADV_S = 26;
    M_FOR_RELAY_S = 27;
    M_RELAY_S = 28;
    M_RREPLY_S = 29;
    
    //12-32 by lyy
    CN = 30;
    ICH = 31;
    FRE = 32;
    
    //3-23 ny xjtutzh
    INTERFERE = 33;
};
//common mac frame setting
class frameCtrl extends inet::FieldsChunk
{
	uint16_t fcLength;
	uint8_t fc_type;
	inet::MacAddress src;
    inet::MacAddress dest;
}

//SAR frame setting
//node status
class nodeStat extends inet::FieldsChunk
{
	uint8_t nsStatus[SLOTNUM];
}
//absolute location info
class absLocinfo extends inet::FieldsChunk
{
	uint16_t absLongitude;
	uint16_t absLatitude;
	uint16_t absAltitude;
}
//relative location info
class reLocinfo extends inet::FieldsChunk
{
	uint16_t reDOA;
	uint8_t reserve;
}
//SAR frame
class SARFrame extends frameCtrl
{
	nodeStat SARNodeStat;
	uint8_t SARSlotRequestNum;
	uint8_t SARNeighNum;
	uint8_t SARGPSFlag;
	absLocinfo SARAbsLocation;
	reLocinfo SARReLocation;
}

//SAA frame setting
//node assigned status
class nodeAssignedStat extends inet::FieldsChunk
{
	uint8_t naStatus[SLOTNUM];
}
//node order
class nodeOrderStat extends inet::FieldsChunk
{
	uint8_t noStatus[NEIGHNUM];
}
//angle indication
class angleIndic extends inet::FieldsChunk
{
	uint8_t angleIndication[28];
}
//SAA frame
class SAAFrame extends frameCtrl
{
	nodeAssignedStat SAANaStatus;
	nodeOrderStat SAANoStatus;
	angleIndic SAAAngleIndic;
	uint8_t SAAValidFlag;
	uint8_t SAAHopCount;
	inet::MacAddress SAACurrentSource;
	inet::MacAddress SAANextAddress;
}

//HELLO frame setting
//HELLO frame
class HELLOFrame extends frameCtrl
{
	inet::MacAddress HELLOSrc;
	uint16_t HELLOId = 12;
	uint16_t HELLOTTL = 4;
	uint8_t Load;//节点负载（队列中的数据包数量）
	uint16_t Energy;//节点能量
}

//REPLY frame setting
//REPLY node block
class NodeBlock extends inet::FieldsChunk
{
    uint8_t RE_CanNbID;//一跳节点ID
    uint8_t RE_CanNbSNR;   
}
//REPLY frame setting
class REPLYFrame extends frameCtrl
{
    uint8_t RE_ID;
    uint8_t RE_Load;
    uint8_t cnbCnt;
    uint8_t cnb[16];
    uint8_t RE_CanNbCnt;
    NodeBlock RE_NB[NEIGHNUM];
}

//TC frame setting
//TC node block setting
class TC_NB extends inet::FieldsChunk
{
    uint8_t Nb_ID;
    uint8_t NB_Load;//节点负载
    uint8_t createTime;
    uint8_t isValid;
    uint16_t SNR;
    uint16_t TC_Seq;
    uint16_t energy;
    
}
//TC block setting
class TC_Block extends inet::FieldsChunk
{
    uint16_t TCBlock_Seq;
    uint8_t Original_ID;
	uint8_t Nb_Cnt;
    TC_NB NB_BL[NEIGHNUM];
}
//TC frame
class TCFrame extends frameCtrl
{
    TC_Block TCB[8];
}

//ICR frame setting
//ICR frame
class ICRFrame extends frameCtrl
{
    uint8_t nodeID[12];
    uint8_t reserve[4];
}

//GAP frame setting
//gap SAR frame
class gapSARFrame extends SARFrame
{
    uint8_t fireCtrlSignal = false;
}
//gap SAA frame
class gapSAAFrame extends SAAFrame
{
    uint8_t fireCtrlSignal = false;
} 

//M_ADV frame setting
//mAdv clauses
class mAdvClause extends inet::FieldsChunk{
    uint16_t dist;
}
//mADV frame
class mAdvFrame extends frameCtrl{
    uint8_t CH_ID;
    mAdvClause mAdvContent[] @sizeSetter(setContentSize);	// 设置为 node num
}

//M_IN_ADV frame setting
class mInAdvFrame extends frameCtrl{
	uint8_t currNodeId;
    uint16_t dist[] @sizeSetter(setDistSize); 		// 设置为node num
    uint8_t inspace;
}

//M_JOIN frame setting
class mJoinFrame extends frameCtrl{
    uint8_t nodeId;
    uint16_t dist;
}

//M_FOR_RELAY frame setting
class mForRelayFrame extends frameCtrl{
    uint8_t nodeId;
    uint16_t dist;
}

//M_RELAY frame setting
class mRelayFrame extends frameCtrl{
    uint8_t nodeId;
    uint16_t dist;
    //set constrain to 2-hop request to at most 50?
    uint8_t forRelayId[] @sizeSetter(setRelayIdSize);		// 设置为 node num
    uint16_t forRelayDist[] @sizeSetter(setRelayDistSize);		// 设置为 node num
}
//M_Reply frame setting
class mRReplyClause extends inet::FieldsChunk{
    uint8_t rid;
    uint8_t frid;
}
//M_Reply frame
class mRReplyFrame extends frameCtrl{
    uint8_t clusterId;
	mRReplyClause replyContent[CLUSTER_SPACE];
	uint8_t frequency;
}

//M_SCHEDULE frame setting
class mScheduleFrame extends frameCtrl{
 	uint8_t CH_ID;
 	uint8_t RC_ID;
 	uint8_t inspace; 
 	uint8_t destIds[CLUSTER_SPACE];  
 	uint8_t frequency;
}

//M_ADV_D frame setting
class mAdvertisementDirected extends frameCtrl{
    //簇头标志、自己的节点id、簇内节点个数、簇内频段
	uint8_t state;    
    uint8_t nodeId;
    uint8_t inspace;
    uint8_t frequency;
}

//M_JOIN_D frame setting
class mJoinDirected extends frameCtrl{
    //节点标志、自己的节点id、方位角对应的扇区编号
    uint8_t state;    
    uint8_t nodeId;
    uint8_t azimuth;
    
}

//M_SCHEDULE_D frame setting
class mScheduleDirected extends frameCtrl{
    //簇头标志、簇头Id(即本节点Id)、簇内节点个数、簇内频段
	uint8_t state;
	uint8_t CHId;
	uint8_t inspace;
	uint8_t frequency;
}

//M_IN_ADV_D frame setting
class mInAdvDirected extends frameCtrl{
    //节点标志、自己的节点id、簇头id、所在簇簇内节点个数、簇内频段
	uint8_t state;
	uint8_t nodeId;
	uint8_t CHId;
	uint8_t inspace;
	uint8_t frequency;   
}

//M_FOR_RELAY_D frame setting
class mForRelayDirected extends frameCtrl{
    //节点标志、自己的节点id,方位角对应的扇区编号
    uint8_t state;
    uint8_t nodeId;
    uint8_t azimuth;
}

//M_RELAY_D frame setting
class mRelayDirected extends frameCtrl{
    //节点标志、自己的节点id，请求中继的节点id
	uint8_t state;
	uint8_t nodeId;
	uint8_t forrelayid;   
}

//M_RREPLY_D frame setting
class mRReplyDirected extends frameCtrl{
    //簇头标志，自己的节点id，允许入簇的节点id，簇内节点个数，簇内频段
	uint8_t state;
	uint8_t nodeId;
	uint8_t frid;
	uint8_t inspace;
	uint8_t frequency;   
}


//这里是旁瓣组网的数据包格式定义,by lyy 12-24
//M_ADV_S frame setting
class mAdvertisementSidelobe extends frameCtrl{
    //簇头标志、自己的节点id、簇内节点个数、簇内频段
	uint8_t state;    
    uint8_t nodeId;
    uint8_t inspace;
    uint8_t frequency;
}

//M_JOIN_S frame setting
class mJoinSidelobe extends frameCtrl{
    //节点标志、自己的节点id、方位角对应的扇区编号
    uint8_t state;    
    uint8_t nodeId;
    uint8_t azimuth;
    
}

//M_SCHEDULE_S frame setting
class mScheduleSidelobe extends frameCtrl{
    //簇头标志、簇头Id(即本节点Id)、簇内节点个数、簇内频段
	uint8_t state;
	uint8_t CHId;
	uint8_t inspace;
	uint8_t frequency;
}

//M_IN_ADV_S frame setting
class mInAdvSidelobe extends frameCtrl{
    //节点标志、自己的节点id、簇头id、所在簇簇内节点个数、簇内频段
	uint8_t state;
	uint8_t nodeId;
	uint8_t CHId;
	uint8_t inspace;
	uint8_t frequency;   
}

//M_FOR_RELAY_S frame setting
class mForRelaySidelobe extends frameCtrl{
    //节点标志、自己的节点id,方位角对应的扇区编号
    uint8_t state;
    uint8_t nodeId;
    uint8_t azimuth;
}

//M_RELAY_S frame setting
class mRelaySidelobe extends frameCtrl{
    //节点标志、自己的节点id，请求中继的节点id
	uint8_t state;
	uint8_t nodeId;
	uint8_t forrelaynum;   
}

//M_RREPLY_S frame setting
class mRReplySidelobe extends frameCtrl{
    //簇头标志，自己的节点id，允许入簇的节点id，簇内节点个数，簇内频段
	uint8_t state;
	uint8_t nodeId;
	uint8_t innum;
	uint8_t inspace;
	uint8_t frequency;   
}

//12.31 by lyy,添加了簇内节点表的洪泛数据包的定义
class CN_Block extends inet::FieldsChunk{
    //簇头id，簇内节点虚拟id，簇内节点的真实id，该表项的序列号
	uint8_t chId;
	uint8_t virtualId;
	uint8_t realId;
	uint8_t CNB_Seq;
}

class CNFrame extends frameCtrl{
    uint8_t CN_Seq;//包结构中无用
    uint8_t CN_Cnt;
    CN_Block CNB[] @sizeSetter(setCNBSize); 
}

//12.31 by lyy,添加了簇间拓扑的洪泛数据包的定义
class ICH_NB extends inet::FieldsChunk{
    //节点id
	uint8_t NB_Id;
	uint8_t NB_Load;
	uint8_t createTime;
    uint8_t isValid;
	uint16_t SIR;
	uint16_t energy;
}
class ICH_Block extends inet::FieldsChunk{
    //节点id
    uint8_t Original_ID;
	uint16_t ICHBlock_Seq;
	uint8_t Nb_Cnt;
	ICH_NB NB_BL[16];

}

class ICHFrame extends frameCtrl{
    ICH_Block ICHB[16]; 
}

//3.10 by lyy,添加了每个节点的频段信息的洪泛数据包的定义
class FRE_Block extends inet::FieldsChunk{
    //簇首id和节点id
    uint8_t Node_Id;
	uint8_t Frequency[10];
}
class FREFrame extends frameCtrl{
    uint8_t FRE_Cnt;
    FRE_Block FREB[8]; 
}

//interfere frame with srcNodeId
class InterfereFrame extends frameCtrl{
    uint8_t srcNodeId;
}










