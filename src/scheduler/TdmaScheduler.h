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
// author: Konrad Fuger
//

#ifndef __INET_TDMA_SCHEDULER_H
#define __INET_TDMA_SCHEDULER_H

#include "../mac/TdmaMac.h"
#include "inet/common/INETDefs.h"
#include "inet/queueing/contract/IPacketQueue.h"
#include "inet/linklayer/base/MacProtocolBase.h"
#include "inet/linklayer/common/MacAddress.h"
#include "inet/physicallayer/contract/packetlevel/IRadio.h"
#include "inet/linklayer/acking/AckingMac.h"

//5-18
#include "../mac/GlobalDataTemplate.h"
#include <fstream>
#include <random>
#include <vector>

using namespace inet;
using namespace std;

/** @brief The TDMAScheduler is a standalone module which handles the
 * assignment of radio resources to individual MAC layer instances.
 *
 *    @author Konrad Fuger, TUHH ComNets
 *    @date August 2020
 */
/** self-defined routing table*/
static int globalRouting[][8] = { { 0, 2, 2, 3, 4, 2, 2, 2 }, { 2, 1, 2, 2, 2, 5, 6, 7 }, { 0, 1, 2, 3, 4, 5, 1, 1 }, { 0, 2, 2, 3, 4, 2, 2, 2 },
        { 0, 2, 2, 3, 4, 2, 2, 2 }, { 2, 1, 2, 2, 2, 5, 1, 1 }, { 1, 1, 1, 1, 1, 1, 6, 7 }, { 1, 1, 1, 1, 1, 1, 6, 7 } };

enum TimeFrameType
{
    AcessFrame = 0,
	HelloFrame = 1,
	ReplyFrame = 2,
	SARTimeFrame = 3,
	SAATimeFrame = 4,
	PathFrame = 5,
	TopFrame = 6
};

// Message types for self-messages to enable extensibility
enum SchedulerMessageKind
{
    MSG_INITIAL_SCHEDULING = 1,
	MSG_UPDATE_SCHEDULING = 2,
	MSG_INTERFERE = 3,
	MSG_SLOT_MONITOR = 4,
	MSG_PROTECTION = 5
// Add new message types here for future extensions
};

//directed access Slot allocation constants
static const int CLUSTER_HEAD_SLOTS = 36;       // Slots for cluster head broadcast
static const int RELAY_SLOTS = 42;              // Slots for relay transmission (7*6)
static const int CH_RESPONSE_SECTION = 7;       // Section size for cluster head response
static const int ORD_TRANSMIT_SECTION = 6;      // Section size for ordinary node transmission
static const int ORD_SLOTS_PER_ENTRY = 50;      // Max ordinary nodes per response entry (38 slots available)   50?
static const int CH_PER_RESPONSE_ENTRY = 5;     // Cluster heads per response entry (5*7=35 slots)
static const int ORD_PER_TRANSMIT_ENTRY = 8;    // Ordinary nodes per transmit entry (8*6=48 slots)
const int MAX_NODES_PER_CLUSTER = 8;			// Max Nodes per cluster
const int INTERFERENCE_NODES = 2;				// Interference nodes num

// Sidelobe access Slot allocation schedule constants
static const int SL_CH_BROADCAST_SLOTS = 6;           // Slots per CH in broadcast phase
static const int SL_CH_PER_BROADCAST_ENTRY = 8;       // Max CHs per broadcast entry (8*6=48 slots)
static const int SL_ORD_RESPONSE_SLOTS = 2;           // Slots per ordinary node in response phase
static const int SL_ORD_PER_RESPONSE_ENTRY = 24;      // Max ordinary nodes per response entry (24*2=48 slots)
static const int SL_CH_RESPONSE_SLOTS = 14;           // Slots per CH in response phase
static const int SL_CH_PER_RESPONSE_ENTRY = 3;        // Max CHs per response entry (3*14=42 slots)
static const int SL_ORD_BROADCAST_SLOTS = 6;          // Slots per ordinary node in cluster broadcast
static const int SL_ORD_PER_BROADCAST_ENTRY = 8;      // Max ordinary nodes per broadcast entry (8*6=48 slots)
static const int SL_ORD_TRANSMIT_SLOTS = 12;          // Slots per ordinary node in data transmission
static const int SL_ORD_PER_TRANSMIT_ENTRY = 4;       // Max ordinary nodes per transmit entry (4*12=48 slots)

// Network Formation Phase schedule constants
// Phase 1: CH broadcast - 45 slots per frame, 2 frames per CH
// Phase 2: Ordinary join - 3 slots + 1 guard per node, 12 nodes per frame
// Phase 3: CH schedule response - 7 slots + 1 guard per CH, 6 CHs per frame
// Phase 4: Ordinary neighbor confirm - 45 slots per frame, 2 frames per node
static const int FORM_CH_BROADCAST_SLOTS = 45;        // Slots per CH broadcast frame
static const int FORM_CH_BROADCAST_FRAMES = 2;        // Frames per CH for broadcast (180 degree scan)
static const int FORM_ORD_JOIN_SLOTS = 3;             // Slots per ordinary node for join request
static const int FORM_ORD_JOIN_GUARD = 1;             // Guard slot after each join request
static const int FORM_ORD_PER_JOIN_FRAME = 12;        // Ordinary nodes per join frame (12 * 4 = 48 slots)
static const int FORM_CH_SCHEDULE_SLOTS = 7;          // Slots per CH for schedule response (max 7 nodes)
static const int FORM_CH_SCHEDULE_GUARD = 1;          // Guard slot after each CH schedule
static const int FORM_CH_PER_SCHEDULE_FRAME = 6;      // CHs per schedule frame (6 * 8 = 48 slots)
static const int FORM_ORD_CONFIRM_SLOTS = 45;         // Slots per ordinary node confirm frame
static const int FORM_ORD_CONFIRM_FRAMES = 2;         // Frames per ordinary node for neighbor confirm

// Network Phase enumeration
enum NetworkPhase {
    PHASE_FORMATION = 0,  // Network formation phase - pure access control
    PHASE_OPERATION = 1   // Network operation phase - access + functional frames
};

class TdmaScheduler : public cSimpleModule
{
protected:
    //4-16
    int accessMode;

    // Schedule distribution methods
    void applyNonAccessFrameSchedule(const vector<int> &nodeIds);
    void applyAccessFrameSchedule(const vector<int> &nodeIds, int slotIndex);

//        int superFrame[20] = {0,1,1, 3,3,3,3, 5,4,6, 0,2,2, 3,3,3,3, 5,4,6};
    int superFrame[100] = { 0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6,
    						0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6,
							0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6,
							0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6,
							0, 1, 1, 3, 3, 3, 3, 5, 4, 6, 0, 2, 2, 3, 3, 3, 3, 5, 4, 6, };

    int superFrameNum = 100;
    //used for setting groupIds
    int currentFrameIndex;
    simsignal_t scheduleSignal;
    simsignal_t utilizationSignal;
    const int protectionCode = -1;		//used for recognize protection slots
    const int sectionLength = 4;		//length of section
    int slotIndex = 0;

    int SchedulerCounter = 0;			// SchedulerCounter

    map<int, TdmaMac*> clients;
    map<int, int> bufferStatus;

    //add two type of buffer;
    map<int, int> ctrlBufferStatus;
    map<int, int> gapBufferStatus;
    map<int, int> hopBufferStatus;
    map<int, int> headHopBufferStatus;

    vector<int> schedule;
    vector<int> modifySchedule;
    vector<vector<int>> groupSchedules;
    /** used for assign the slot*/
    vector<int> slotAssignment;

    // Dynamic Directed Access Schedule Configuration
    int clusterHeadNum = 0;          // N_ch: Number of cluster heads
    int ordinaryNodeNum = 0;         // N_ord: Number of ordinary nodes
    int totalScheduleEntries = 0;    // Total number of schedule patterns
    int cyclePeriod = 0;			 // Cycle period Twenty tdma frames make up one circle

    int nodeNum = 0;				 // sum of clusterHeadNum + ordinaryNodeNum + INTERFERENCE_NODES

    // init ScheduleTable by accessMode
    bool initScheduleTable(int mode);

    // Pre-generated omnidirectional access schedule table
    // Fixed 2x50 structure:
    //   - Entry 0: nodes 0-49
    //   - Entry 1: nodes 50-99
    vector<vector<int>> omnidirectionalScheduleTable;
    bool omnidirectionalScheduleInitialized = false;
    void initOmnidirectionalScheduleTable();
    // Pre-generated directed access schedule table
    // Index: superFrameIndex * 2 + subFrameIndex (0=00-frame, 1=10-frame)
    vector<vector<int>> directedScheduleTable;
    bool directedScheduleInitialized = false;
    // Schedule generation methods
    int calculateDirectedTotalEntries();  				// Calculate total entries based on N_ch and N_ord
    void initDirectedScheduleTable();
    // Pre-generated sidelobe access schedule table
    // Index: superFrameIndex * 2 + subFrameIndex (0=00-frame, 1=10-frame)
    vector<vector<int>> sidelobeScheduleTable;
    bool sidelobeScheduleInitialized = false;
    // Sidelobe schedule generation methods
    int calculateSidelobeTotalEntries();              // Calculate total entries for sidelobe mode
    void initSidelobeScheduleTable();                 // Pre-generate sidelobe schedule table

    // =========================================================================
    // Network Formation Phase scheduling (Two-phase design)
    // Phase 1: Network Formation - continuous access frames for fast network setup
    // Phase 2: Network Operation - access + functional frames interleaved
    // =========================================================================
    NetworkPhase currentPhase = PHASE_FORMATION;      // Current network phase
    int formationFrameCounter = 0;                    // Frame counter during formation phase
    int totalFormationFrames = 0;                     // Total frames needed for formation
    bool formationScheduleInitialized = false;        // Formation schedule table initialized flag
    vector<vector<int>> formationScheduleTable;       // Pre-generated formation schedule table

    // Formation phase boundary indices (for phase progress tracking)
    int formationBoundary1 = 0;  // End of CH broadcast phase
    int formationBoundary2 = 0;  // End of ordinary join phase
    int formationBoundary3 = 0;  // End of CH schedule response phase
    // formationBoundary4 = totalFormationFrames (end of ordinary confirm phase)

    // Formation schedule methods
    int calculateFormationTotalFrames();              // Calculate total frames for formation
    void initFormationScheduleTable();                // Pre-generate formation schedule table
    void updateFormationSchedule();                   // Update schedule during formation phase
    void checkPhaseTransition();                      // Check if should transition to operation phase

    double frameDuration;
    double slotDuration;
    double utilization = 0;
    int frameLength;

    // self message
    cMessage *schedulingSelfMessage = nullptr;
    cMessage *slotSelfMessage = nullptr;
    cMessage *protectionMessage = nullptr;
    cMessage *updateSchedulingMessage = nullptr;
    //3-24锟斤拷锟斤拷锟斤拷锟斤拷 by xjtutzh
    cMessage *interfereMessage = nullptr;

    void initialize(int stage) override;
    void createSchedule();
    void updateSchedule();

    // Message handler methods for different message types
    void handleSchedulingMessage(bool isInitial);
    void handleInterfereMessage();

    //update designated parts, length = 10
    void updateAccess(int mode);
    void updateAccessSchedule();
    void updateAccessDirectedSchedule();
    void updateHelloSchedule();
    void updateReplySchedule();
    void updateSARSchedule();
    void updateSAASchedule();
    void updatePathSchedule();
    void updateTopSchedule();
    //set initial cluster-division result
    void setGroupIds();
    void initializeOptimizedConfig26Nodes();  // Manually initialize the cluster
    void initializeOptimizedConfig102Nodes();
    void initializeRoundRobinClustering(int maxNodesPerCluster, int interferenceNodes);

    virtual void handleMessage(cMessage *message) override;

    vector<int> createSlotAssignment();
    /**sidelobe clustering */
    void updateAccessSidelobeSchedule();

    bool isClusterHead(int currNodeId);


public:
    vector<vector<int>> groupIds;
    TdmaScheduler();
    //indicating self-defined routing table
    /** get the first hop node id in routing table*/
    int getFirstRouteNode(int srcId, int destId);
    int registerClient(TdmaMac *mac, int resolveId, int bufferStatus, int ctrlStatus, int gapStatus, int hopStatus);
    void reportBufferStatus(int nodeId, int bufferStatus);
    void reportCtrlBufferStatus(int nodeId, int ctrlStatus);
    void reportGapBufferStatus(int nodeId, int gapStatus);
    void reportHopBufferStatus(int nodeId, int hopStatus);

    TimeFrameType getFrameType();
    void getCurrentFrameIndex();

    //锟斤拷锟节斤拷锟秸革拷锟斤拷锟阶凤拷锟斤拷锟侥分簇斤拷锟斤拷锟斤拷锟斤拷锟斤拷卤锟斤拷锟絞roupIds锟斤拷锟斤拷锟芥储锟剿革拷锟斤拷锟节节碉拷锟脚ｏ拷锟斤拷锟节猴拷锟斤拷锟斤拷TDMA锟斤拷锟斤拷帧锟侥碉拷锟斤拷
    void setClusterGroupNodes(int CHId, vector<int> clusterNodes);

    bool searchCurrSAANode(int nodeId, int nodeIndex);

    virtual ~TdmaScheduler();

    //3-24 锟斤拷锟脚节碉拷锟斤拷锟节碉拷锟饺憋拷,1锟斤拷示锟斤拷应锟斤拷1锟斤拷8s锟斤拷锟斤拷锟斤拷锟斤拷锟脚帮拷
    int interfere[18] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0 };

    //4-16 锟斤拷取锟街簇斤拷锟�
    vector<vector<int>> getClusterNodes();

    //5-18
    vector<StreamPair*> pair;
    void addStreamPair(int srcNodeId, int destNodeId);
    void createGlobalFile();
    //5-18 done
    //5-19
    vector<vector<int>> linkStatus;
    void setLinkStatus(vector<vector<int>> netLinkStatus);

    vector<vector<int>> slotOccupy;
    void setSlotOccupy(vector<int> nodeOccupy);

    void readFile();
    //5-19 done
};

#endif

