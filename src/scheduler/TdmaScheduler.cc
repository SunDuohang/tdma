#include "TdmaScheduler.h"

Define_Module(TdmaScheduler);

TdmaScheduler::TdmaScheduler() {
}

TdmaScheduler::~TdmaScheduler() {
	cancelAndDelete(schedulingSelfMessage);
	cancelAndDelete(protectionMessage);
	cancelAndDelete(updateSchedulingMessage);
}

// Initialization method
void TdmaScheduler::initialize(int stage) {
	//getting following parameters
	frameLength = par("frameLength");
	slotDuration = par("slotDuration");
	frameDuration = slotDuration * frameLength;

	// Get cluster configuration parameters
	clusterHeadNum = par("clusterHeadNum");
	ordinaryNodeNum = par("ordinaryNodeNum");
	// Node Nums = clusterHeadNum + ordinaryNodeNum + interfereNodeNum
	nodeNum = clusterHeadNum + ordinaryNodeNum + INTERFERENCE_NODES;

	// Get accessMode
	accessMode = par("accessMode");

	//capture signals
	scheduleSignal = registerSignal("schedule");
	utilizationSignal = registerSignal("utilization");

	schedulingSelfMessage = new cMessage("scheduling");
	schedulingSelfMessage->setKind(MSG_INITIAL_SCHEDULING);	// set message kind
//    slotSelfMessage = new cMessage("slot");
//    slotSelfMessage->setKind(MSG_SLOT_MONITOR);
	protectionMessage = new cMessage("protection");
	protectionMessage->setKind(MSG_PROTECTION);
	updateSchedulingMessage = new cMessage("updating");
	updateSchedulingMessage->setKind(MSG_UPDATE_SCHEDULING);
	//3-24
	interfereMessage = new cMessage("interfereMessage");
	interfereMessage->setKind(MSG_INTERFERE);

	WATCH(utilization);
	slotAssignment = createSlotAssignment();	//initialize slotAssignment

	for (int ischedule = 0; ischedule < clusterHeadNum; ischedule++) {
		vector<int> tempSchedule = vector<int>();
		tempSchedule.resize(frameLength, -1);
		groupSchedules.push_back(tempSchedule);
	}
	setGroupIds();
	// Pre-generate directed access schedule table (one-time initialization)
	if (!initScheduleTable(accessMode))
		std::cerr << " init Schedule Table Error. Check Configuration. " << endl;
	// start first scheduling during the last slot of the current frame
	scheduleAt(frameDuration - 0.5 * slotDuration, schedulingSelfMessage);
	scheduleAt(frameDuration - 0.6 * slotDuration, interfereMessage);
}

bool TdmaScheduler::initScheduleTable(int mode) {
	if (mode == 0) {
		// Pre-generate omnidirectional access schedule table (one-time initialization)
		initOmnidirectionalScheduleTable();
	} else if (mode == 1) {	//
		// Calculate the scheduling rule table for omnidirectional network access
		totalScheduleEntries = calculateDirectedTotalEntries();
		cyclePeriod = totalScheduleEntries / 2;
		std::cout << "TdmaScheduler [Directed]: N_ch=" << clusterHeadNum << ", N_ord=" << ordinaryNodeNum << ", TotalEntries=" << totalScheduleEntries
				<< " cyclePeriod=" << cyclePeriod << endl;
		// Pre-generate directed access schedule table (one-time initialization)
		initDirectedScheduleTable();
	} else if (mode == 2) {
		// Calculate the scheduling rule table for sidelobe network access
		totalScheduleEntries = calculateSidelobeTotalEntries();
		cyclePeriod = totalScheduleEntries / 2;
		std::cout << "TdmaScheduler [Sideslobe]: N_ch=" << clusterHeadNum << ", N_ord=" << ordinaryNodeNum
				<< ", TotalEntries=" << totalScheduleEntries << " cyclePeriod=" << cyclePeriod << endl;
		// Pre-generate sidelobe access schedule table (one-time initialization)
		initSidelobeScheduleTable();
	} else {
		std::cerr << "unexpected accessing mode!" << endl;
	}

	if (omnidirectionalScheduleInitialized || directedScheduleInitialized || sidelobeScheduleInitialized)
		return true;
	return false;
}

//Register each mac layer as a client node
int TdmaScheduler::registerClient(TdmaMac *mac, int resolveId, int status, int ctrlStatus, int gapStatus, int hopStatus) {
	Enter_Method_Silent();
	int nodeId = resolveId;
	//update BFS & clients map
	bufferStatus.insert(make_pair(nodeId, status));
	ctrlBufferStatus.insert(make_pair(nodeId, ctrlStatus));
	gapBufferStatus.insert(make_pair(nodeId, gapStatus));
	hopBufferStatus.insert(make_pair(nodeId, hopStatus));

	clients.insert(make_pair(nodeId, mac));

//	std::cout << "TdmaScheduler: Registered " << mac->getName() << " as Node #" << nodeId << " with BSR " << status << endl;
	return nodeId;
}

//update designated part
void TdmaScheduler::updateSchedule() {
	vector<int> nodeIds;
	int slotIndex = 0;
	int bufferSum = 0;
	int ctrlBufferSum = 0;
	int gapBufferSum = 0;
	int hopBufferSum = 0;

	//foreach map BFS key-value(nodeId-status)
	for (auto it = bufferStatus.begin(); it != bufferStatus.end(); ++it) {
		bufferSum = bufferSum + it->second;    //get buffered pkt nums in bufferStatus
		nodeIds.push_back(it->first);    //get nums of nodes
	}
	//foreach map BFS key-value(nodeId-status)
	for (auto ctrlIt = ctrlBufferStatus.begin(); ctrlIt != ctrlBufferStatus.end(); ++ctrlIt) {
		ctrlBufferSum = ctrlBufferSum + ctrlIt->second;    //get buffered pkt nums in ctrlBufferStatus
	}
	//foreach map BFS key-value(nodeId-status)
	for (auto gapIt = gapBufferStatus.begin(); gapIt != gapBufferStatus.end(); ++gapIt) {
		gapBufferSum = gapBufferSum + gapIt->second;    //get buffered pkt nums in gapBufferStatus
	}
	//foreach map BFS key-value(nodeId-status)
	for (auto hopIt = hopBufferStatus.begin(); hopIt != hopBufferStatus.end(); ++hopIt) {
		hopBufferSum = hopBufferSum + hopIt->second;    //get buffered pkt nums in hopBufferStatus
	}
	//display infos
	EV << "nodeIds: " << nodeIds.size() << endl;
	EV << "BUFFERSUM: " << bufferSum << endl;
	EV << "CTRL_BUFFERSUM: " << ctrlBufferSum << endl;
	EV << "GAP_BUFFERSUM: " << gapBufferSum << endl;
	EV << "HOP_BUFFERSUM: " << hopBufferSum << endl;

	int modifyLength = 10;
	modifySchedule.resize(0, -1);
	modifySchedule.resize(modifyLength, -1);

	//Obtain the frame number and determine the frame type to generate the corresponding scheduling.
	getCurrentFrameIndex();
	TimeFrameType TFType = getFrameType();
	//acess schedule setting
	int mode = accessMode;
	switch (TFType) {
	case AcessFrame:
		EV << "next frame type is: access frame" << endl;
		updateAccess(mode);
		break;
	case HelloFrame:
		EV << "next frame type is: hello frame" << endl;
		updateHelloSchedule();
		break;
	case ReplyFrame:
		EV << "next frame type is: reply frame" << endl;
		updateReplySchedule();
		break;
	case SARTimeFrame:
		EV << "next frame type is: SAR time frame" << endl;
		updateSARSchedule();
		break;
	case SAATimeFrame:
		EV << "next frame type is: SAA time frame" << endl;
		updateSAASchedule();
		break;
	case PathFrame:
		EV << "next frame type is: path frame" << endl;
		updatePathSchedule();
		break;
	case TopFrame:
		EV << "next frame type is: top frame" << endl;
		updateTopSchedule();
		break;
	}
	// Apply and distribute schedules based on frame type
	if (TFType != AcessFrame) {
		applyNonAccessFrameSchedule(nodeIds);
	} else {
		applyAccessFrameSchedule(nodeIds, slotIndex);
	}
}

// Apply non-access frame schedule and distribute to cluster nodes
void TdmaScheduler::applyNonAccessFrameSchedule(const vector<int> &nodeIds) {
	SchedulerCounter += 1;
	const int nodeSection = 8 * sectionLength;		// sectionLength = 4
	const int protectionSlotIndex = 40;

	// Generate schedule for each cluster
	for (int icluster = 0; icluster < groupSchedules.size(); icluster++) {
		int inodeIndex = 0;
		int islotIndex = 0;

		// Each node gets 3~5 slots, total = 32 (nodeSection)
		{
			const int numNodes = 8;
			const int totalSlots = nodeSection; // 32
			const int minSlots = 3;
			const int maxSlots = 5;

			// Step 1: Start with minimum allocation (3 each = 24)
			std::vector<int> slotAlloc(numNodes, minSlots);
			int remaining = totalSlots - minSlots * numNodes; // 32 - 24 = 8

			// Step 2: Randomly distribute remaining slots, each node can get at most (maxSlots - minSlots) = 2 more
			// Use a deterministic seed based on SchedulerCounter and icluster for reproducibility
			std::mt19937 rng(SchedulerCounter * 100 + icluster);
			while (remaining > 0) {
				// Collect nodes that can still receive more slots
				std::vector<int> candidates;
				for (int n = 0; n < numNodes; n++) {
					if (slotAlloc[n] < maxSlots) {
						candidates.push_back(n);
					}
				}
				if (candidates.empty()) break;
				// Pick a random candidate
				std::uniform_int_distribution<int> dist(0, candidates.size() - 1);
				int chosen = candidates[dist(rng)];
				slotAlloc[chosen]++;
				remaining--;
			}

			// Step 3: Assign slots according to slotAlloc
			for (int n = 0; n < numNodes; n++) {
				for (int i = 0; i < slotAlloc[n]; i++) {
					groupSchedules[icluster][islotIndex] = groupIds[icluster][n];
					islotIndex++;
				}
			}
		}

		// Phase 1: Assign node section slots (0 to nodeSection-1)
//		while (islotIndex < nodeSection) {
//			for (int i = 0; i < sectionLength; i++) {
//				groupSchedules[icluster][islotIndex] = groupIds[icluster][inodeIndex];
//				islotIndex++;
//			}
//			inodeIndex++;
//		}

		// Phase 2: Fill middle section (nodeSection+1 to 39)
		islotIndex++; // Skip one slot
//		while (islotIndex < protectionSlotIndex) {
////			if (currentFrameIndex % 20 < clusterHeadNum) {
////				groupSchedules[icluster][islotIndex] = currentFrameIndex % 20 - 1;
////			} else {
////				groupSchedules[icluster][islotIndex] = -1;
////			}
//			groupSchedules[icluster][islotIndex] = currentFrameIndex % clusterHeadNum;
//			islotIndex++;
//		}

//		while (islotIndex < 36){	// change by sdh [33, 36) inClusterCtrlMessage
//			groupSchedules[icluster][islotIndex] = SchedulerCounter % clusterHeadNum;
//			islotIndex++;
//		}
		while(islotIndex < protectionSlotIndex){
			groupSchedules[icluster][islotIndex] = SchedulerCounter % clusterHeadNum;
			islotIndex++;
		}

		// Phase 3: Set protection slot
		groupSchedules[icluster][protectionSlotIndex] = protectionCode;

		// Phase 4: Apply modify schedule (slots 41+)
		for (int i = 0; i < modifySchedule.size(); i++) {
			if (i + 40 > frameLength)
				break; // Prevent overflow
			if (i < 5){
				if (modifySchedule[i] != -1) {
					groupSchedules[icluster][i + 40] = groupIds[icluster][modifySchedule[i]];
				} else {
					groupSchedules[icluster][i + 40] = -1;
				}
			} else {
				groupSchedules[icluster][i + 40] = currentFrameIndex % clusterHeadNum;
			}

//			if (modifySchedule[i] != -1) {
//				groupSchedules[icluster][i + 40] = groupIds[icluster][modifySchedule[i]];
//			} else {
//				groupSchedules[icluster][i + 40] = -1;
//			}
		}
	}

	// Debug output: print groupSchedules content
//	std::cout << "Current Frame Type: " << superFrame[currentFrameIndex % 20] << endl;
//	std::cout << "========== [Non-Access Frame] groupSchedules Debug ==========" << endl;
//	std::cout << "currentFrameIndex: " << currentFrameIndex << " (mod 20 = " << (currentFrameIndex % 20) << ")" << endl;
//	std::cout << "modifySchedule: [";
//	for (int i = 0; i < modifySchedule.size(); i++) {
//		std::cout << modifySchedule[i] << (i < modifySchedule.size() - 1 ? ", " : "");
//	}
//	std::cout << "]" << endl;
//
//	for (int icluster = 0; icluster < groupSchedules.size(); icluster++) {
//		std::cout << "Cluster " << icluster << " (CH=" << groupIds[icluster][0] << "): ";
//		for (int slot = 0; slot < groupSchedules[icluster].size(); slot++) {
//			if (slot == 32 || slot == 40 || slot == 41) std::cout << "| ";
//			std::cout << groupSchedules[icluster][slot] << " ";
//		}
//		std::cout << endl;
//	}
//	std::cout << "==============================================================" << endl;

	// Distribute schedules to cluster nodes
	for (int icluster = 0; icluster < groupIds.size(); icluster++) {
		for (int inode = 0; inode < 8; inode++) {
			int nodeId = groupIds[icluster][inode];
			if (nodeId != -1 && clients.find(nodeId) != clients.end()) {
				clients[nodeId]->setSchedule(groupSchedules[icluster]);
			}
		}
	}
//	std::cout << "applyNonAccessFrameSchedule nodeIds: " << nodeIds.size() << endl;
	// Trigger timer for all registered nodes
	for (const auto &nodeId : nodeIds) {
		if (clients.find(nodeId) != clients.end()) {
			clients[nodeId]->callTimer();
		}
	}
}

// Apply access frame schedule and distribute to all nodes
void TdmaScheduler::applyAccessFrameSchedule(const vector<int> &nodeIds, int slotIndex) {
	// Distribute access frame schedule to all nodes
	for (const auto &nodeId : nodeIds) {
		if (clients.find(nodeId) != clients.end()) {
//			std::cout << "applyAccessFrameSchedule currentFrameIndex: " << currentFrameIndex << endl;
			clients[nodeId]->setSchedule(schedule);
			clients[nodeId]->callTimer();
		}
	}

	// Notify all nodes about frequency interference (3-24 feature)
	for (const auto &nodeId : nodeIds) {
		if (clients.find(nodeId) != clients.end()) {
			clients[nodeId]->getInterfere();
		}
	}

	// Calculate and emit utilization statistics
	utilization = (double) slotIndex / (double) frameLength;
	emit(utilizationSignal, utilization);

//	// Log schedule details
//	EV << "[Access Frame] TdmaScheduler: End scheduling:" << endl;
//	EV << "    Slot    |   nodeId" << endl;
//	EV << "------------+--------------" << endl;
//	for (int i = 0; i < schedule.size(); i++) {
//		EV << "       " << i << "    |   " << schedule[i] << endl;
//	}
//	EV << "------------+--------------" << endl;
}

//通锟斤拷模式选锟斤拷锟斤拷锟斤拷锟斤拷锟饺版�?
void TdmaScheduler::updateAccess(int mode) {
	if (mode == 0) { // Omnidirectional Antenna Access
		updateAccessSchedule();
	} else if (mode == 1) { // Directional Antenna Access
		updateAccessDirectedSchedule();
	} else if (mode == 2) { //Sidelobe Access
		updateAccessSidelobeSchedule();
	} else {
		std::cerr << "unexpected accessing mode!" << endl;
	}
}

//=============================================================================
// Pre-generate omnidirectional access schedule table
// Fixed 2x50 structure:
//   - Entry 0: nodes 0-49 (or up to totalNodes-1 if totalNodes <= 50)
//   - Entry 1: nodes 50-99 (or up to totalNodes-1 if 50 < totalNodes <= 100)
// Both entries initialized with -1, then filled with actual node IDs
//=============================================================================
void TdmaScheduler::initOmnidirectionalScheduleTable() {
	if (omnidirectionalScheduleInitialized)
		return;

	const int totalNodes = clusterHeadNum + ordinaryNodeNum;
	const int MAX_SLOTS_PER_ENTRY = 50;   // Maximum slots per entry
	const int MAX_NODES = 100;            // Maximum supported nodes
	const int NUM_ENTRIES = 2;            // Fixed 2 entries

	// Validate node count
	if (totalNodes > MAX_NODES) {
		std::cerr << "Total nodes (" << totalNodes << ") exceeds maximum supported (" << MAX_NODES << ")" << endl;
		return;
	}

	// Initialize table: fixed 2�?0 structure, all filled with -1
	omnidirectionalScheduleTable.resize(NUM_ENTRIES);
	for (int i = 0; i < NUM_ENTRIES; i++) {
		omnidirectionalScheduleTable[i].resize(frameLength, -1);
	}

	// Entry 0: fill nodes 0 to min(49, totalNodes-1)
	int firstEntryNodes = min(totalNodes, MAX_SLOTS_PER_ENTRY);
	for (int nodeId = 0; nodeId < firstEntryNodes; nodeId++) {
		omnidirectionalScheduleTable[0][nodeId] = nodeId;
	}

	// Entry 1: fill nodes 50 to min(99, totalNodes-1) if totalNodes > 50
	if (totalNodes > MAX_SLOTS_PER_ENTRY) {
		int secondEntryNodes = totalNodes - MAX_SLOTS_PER_ENTRY;
		for (int i = 0; i < secondEntryNodes; i++) {
			omnidirectionalScheduleTable[1][i] = MAX_SLOTS_PER_ENTRY + i;
		}
	}

	omnidirectionalScheduleInitialized = true;
	std::cout << "TdmaScheduler: Omnidirectional schedule table initialized (2x50 structure)" << endl;
	std::cout << "  Entry 0: nodes 0-" << (firstEntryNodes - 1) << endl;
	if (totalNodes > MAX_SLOTS_PER_ENTRY) {
		std::cout << "  Entry 1: nodes 50-" << (totalNodes - 1) << endl;
	} else {
		std::cout << "  Entry 1: empty (all -1)" << endl;
	}
}

//=============================================================================
// Omnidirectional Access Schedule - O(1) lookup from pre-generated table
// 00-frame (frames 0-9 in super frame) -> Entry 0 (nodes 0-49)
// 10-frame (frames 10-19 in super frame) -> Entry 1 (nodes 50-99)
//=============================================================================
void TdmaScheduler::updateAccessSchedule() {
	// Alternate between entries based on frame position
	int entryIdx = (currentFrameIndex % 20 < 10) ? 0 : 1;

	// Direct table lookup - O(1) operation
	schedule = omnidirectionalScheduleTable[entryIdx];
}

//=============================================================================
// Calculate total schedule entries based on the formula:
// TotalEntries = 2×[N_ch + ⌈N_ord/38�?+ ⌈N_ch/5⌉]  (Network Discovery: 2 rounds)
//              + N_ord                              (Cluster Broadcast)
//              + ⌈N_ord/38�?                        (Join Request)
//              + ⌈N_ord/8�?+ N_ch + ⌈N_ord/8�?      (Data Transmission)
//=============================================================================
int TdmaScheduler::calculateDirectedTotalEntries() {
	int ordResponseEntries = (ordinaryNodeNum + ORD_SLOTS_PER_ENTRY - 1) / ORD_SLOTS_PER_ENTRY;  // 鈱圢_ord/38鈱�
	int chResponseEntries = (clusterHeadNum + CH_PER_RESPONSE_ENTRY - 1) / CH_PER_RESPONSE_ENTRY; // 鈱圢_ch/5鈱�
	int ordTransmitEntries = (ordinaryNodeNum + ORD_PER_TRANSMIT_ENTRY - 1) / ORD_PER_TRANSMIT_ENTRY; // 鈱圢_ord/8鈱�

	int networkDiscovery = 2 * (clusterHeadNum + ordResponseEntries + chResponseEntries);
	int clusterBroadcast = ordinaryNodeNum;
	int joinRequest = ordResponseEntries;
	int dataTransmission = ordTransmitEntries + clusterHeadNum + ordTransmitEntries;

	int total = networkDiscovery + clusterBroadcast + joinRequest + dataTransmission;		//+1 is for rounding up when it is /2

	if (total % 2)
		total += 1;

//	std::cout << "Schedule Entries Breakdown:" << endl;
//	std::cout << "  Network Discovery (2 rounds): 2x[" << clusterHeadNum << "+" << ordResponseEntries << "+" << chResponseEntries << "] = "
//			<< networkDiscovery << endl;
//	std::cout << "  Cluster Broadcast: " << clusterBroadcast << endl;
//	std::cout << "  Join Request: " << joinRequest << endl;
//	std::cout << "  Data Transmission: " << ordTransmitEntries << "+" << clusterHeadNum << "+" << ordTransmitEntries << " = " << dataTransmission
//			<< endl;
//	std::cout << "  Total: " << total << endl;

	return total;
}

//=============================================================================
// Pre-generate directed access schedule table (called once during initialization)
// Dynamically generates patterns based on N_ch and N_ord
//=============================================================================
void TdmaScheduler::initDirectedScheduleTable() {
	if (directedScheduleInitialized)
		return;

	const int N_ch = clusterHeadNum;
	const int N_ord = ordinaryNodeNum;
	const int firstOrdinaryNodeId = N_ch;  // Ordinary nodes start after cluster heads

	// Pre-calculate entry counts for each phase
	const int ordResponseEntries = (N_ord + ORD_SLOTS_PER_ENTRY - 1) / ORD_SLOTS_PER_ENTRY;
	const int chResponseEntries = (N_ch + CH_PER_RESPONSE_ENTRY - 1) / CH_PER_RESPONSE_ENTRY;
	const int ordTransmitEntries = (N_ord + ORD_PER_TRANSMIT_ENTRY - 1) / ORD_PER_TRANSMIT_ENTRY;

	// Initialize table
	directedScheduleTable.resize(totalScheduleEntries);
	for (int i = 0; i < totalScheduleEntries; i++) {
		directedScheduleTable[i].resize(frameLength, -1);
	}

	//=========================================================================
	// Lambda helpers for filling patterns
	//=========================================================================
	auto fillSlotsForNode = [](vector<int> &pattern, int nodeId, int slotCount) {
		for (int i = 0; i < slotCount && i < (int) pattern.size(); i++) {
			pattern[i] = nodeId;
		}
	};

	auto fillSectionsForNodes = [](vector<int> &pattern, int startNode, int nodeCount, int sectionSize, int maxNodes) {
		int slotIdx = 0;
		int actualCount = min(nodeCount, maxNodes);
		for (int i = 0; i < actualCount; i++) {
			for (int j = 0; j < sectionSize && slotIdx < (int) pattern.size(); j++) {
				pattern[slotIdx++] = startNode + i;
			}
		}
	};

	auto fillOrdinaryNodesOneSlotEach = [&](vector<int> &pattern, int startOrdIdx, int count) {
		for (int i = 0; i < count && i < (int) pattern.size(); i++) {
			int nodeId = firstOrdinaryNodeId + startOrdIdx + i;
			if (nodeId < firstOrdinaryNodeId + N_ord) {
				pattern[i] = nodeId;
			}
		}
	};

	int entryIdx = 0;

	//=========================================================================
	// Phase 1: Network Discovery (2 rounds)
	// Each round: N_ch cluster head broadcasts + ⌈N_ord/38�?ordinary responses + ⌈N_ch/5�?CH responses
	//=========================================================================
	for (int round = 0; round < 2; round++) {
		// 1.1 Cluster head broadcast: each CH gets 36 slots
		for (int ch = 0; ch < N_ch; ch++) {
			fillSlotsForNode(directedScheduleTable[entryIdx++], ch, CLUSTER_HEAD_SLOTS);
		}

		// 1.2 Ordinary nodes response: each entry has up to 38 nodes, 1 slot each
		for (int entry = 0; entry < ordResponseEntries; entry++) {
			int startOrdIdx = entry * ORD_SLOTS_PER_ENTRY;
			int remainingNodes = N_ord - startOrdIdx;
			int nodesThisEntry = min(remainingNodes, ORD_SLOTS_PER_ENTRY);
			fillOrdinaryNodesOneSlotEach(directedScheduleTable[entryIdx++], startOrdIdx, nodesThisEntry);
		}

		// 1.3 Cluster head response: each entry has up to 5 CHs, 7 slots each
		for (int entry = 0; entry < chResponseEntries; entry++) {
			int startCH = entry * CH_PER_RESPONSE_ENTRY;
			int remainingCHs = N_ch - startCH;
			int chsThisEntry = min(remainingCHs, CH_PER_RESPONSE_ENTRY);
			fillSectionsForNodes(directedScheduleTable[entryIdx++], startCH, chsThisEntry, CH_RESPONSE_SECTION, CH_PER_RESPONSE_ENTRY);
		}
	}

	//=========================================================================
	// Phase 2: Cluster Broadcast
	// Each ordinary node broadcasts: N_ord entries, 36 slots each
	//=========================================================================
	for (int ord = 0; ord < N_ord; ord++) {
		int nodeId = firstOrdinaryNodeId + ord;
		fillSlotsForNode(directedScheduleTable[entryIdx++], nodeId, CLUSTER_HEAD_SLOTS);
	}

	//=========================================================================
	// Phase 3: Join Request
	// Ordinary nodes send join requests: ⌈N_ord/38�?entries
	//=========================================================================
	for (int entry = 0; entry < ordResponseEntries; entry++) {
		int startOrdIdx = entry * ORD_SLOTS_PER_ENTRY;
		int remainingNodes = N_ord - startOrdIdx;
		int nodesThisEntry = min(remainingNodes, ORD_SLOTS_PER_ENTRY);
		fillOrdinaryNodesOneSlotEach(directedScheduleTable[entryIdx++], startOrdIdx, nodesThisEntry);
	}

	//=========================================================================
	// Phase 4: Data Transmission
	// 4.1 Ordinary nodes transmit: ⌈N_ord/8�?entries, 8 nodes × 6 slots each
	// 4.2 Cluster heads relay: N_ch entries, 42 slots each
	// 4.3 Ordinary nodes transmit again: ⌈N_ord/8�?entries
	//=========================================================================
	// 4.1 First ordinary node transmission round
	for (int entry = 0; entry < ordTransmitEntries; entry++) {
		int startOrd = entry * ORD_PER_TRANSMIT_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, ORD_PER_TRANSMIT_ENTRY);
		fillSectionsForNodes(directedScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry, ORD_TRANSMIT_SECTION,
				ORD_PER_TRANSMIT_ENTRY);
	}

	// 4.2 Cluster head relay transmission
	for (int ch = 0; ch < N_ch; ch++) {
		fillSlotsForNode(directedScheduleTable[entryIdx++], ch, RELAY_SLOTS);
	}

	// 4.3 Second ordinary node transmission round
	for (int entry = 0; entry < ordTransmitEntries; entry++) {
		int startOrd = entry * ORD_PER_TRANSMIT_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, ORD_PER_TRANSMIT_ENTRY);
		fillSectionsForNodes(directedScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry, ORD_TRANSMIT_SECTION,
				ORD_PER_TRANSMIT_ENTRY);
	}

	directedScheduleInitialized = true;
//    std::cout << "TdmaScheduler: Directed schedule table initialized (" << totalScheduleEntries << " entries)" << endl;
//    std::cout << "  Cluster heads: " << N_ch << " (nodes 0-" << (N_ch-1) << ")" << endl;
//    std::cout << "  Ordinary nodes: " << N_ord << " (nodes " << firstOrdinaryNodeId << "-" << (firstOrdinaryNodeId+N_ord-1) << ")" << endl;
//    //output directedScheduleTable
//	for (auto &pattern : directedScheduleTable) {
//		for (int j = 0; j < pattern.size(); j++) {
//			std::cout << pattern[j] << " ";
//		}
//		std::cout << endl;
//	}
}

//=============================================================================
// Directed Access Schedule - O(1) lookup from pre-generated table
//=============================================================================
void TdmaScheduler::updateAccessDirectedSchedule() {
	// Calculate pattern index: superFrameIndex * 2 + subFrameIndex
	int superFrameIdx = (currentFrameIndex / 20) % 23;
	int subFrameIdx = (currentFrameIndex % 20 < 10) ? 0 : 1;
	int patternIdx = superFrameIdx * 2 + subFrameIdx;

	// Direct table lookup - O(1) operation
	schedule = directedScheduleTable[patternIdx];
}
//=============================================================================
// Calculate total schedule entries for Sidelobe mode based on the formula:
// TotalEntries = 2×[⌈N_ch/8�?+ ⌈N_ord/24�?+ ⌈N_ch/3⌉]  (Network Discovery: 2 rounds)
//              + ⌈N_ord/8�?                             (Cluster Node Broadcast)
//              + ⌈N_ord/24�?                            (Unjoined Node Request)
//              + ⌈N_ord/24�?+ ⌈N_ch/3�?+ ⌈N_ord/4�?     (Data Transmission)
//=============================================================================
int TdmaScheduler::calculateSidelobeTotalEntries() {
	int chBroadcastEntries = (clusterHeadNum + SL_CH_PER_BROADCAST_ENTRY - 1) / SL_CH_PER_BROADCAST_ENTRY;   // 鈱圢_ch/8鈱�
	int ordResponseEntries = (ordinaryNodeNum + SL_ORD_PER_RESPONSE_ENTRY - 1) / SL_ORD_PER_RESPONSE_ENTRY;  // 鈱圢_ord/24鈱�
	int chResponseEntries = (clusterHeadNum + SL_CH_PER_RESPONSE_ENTRY - 1) / SL_CH_PER_RESPONSE_ENTRY;      // 鈱圢_ch/3鈱�
	int ordBroadcastEntries = (ordinaryNodeNum + SL_ORD_PER_BROADCAST_ENTRY - 1) / SL_ORD_PER_BROADCAST_ENTRY; // 鈱圢_ord/8鈱�
	int ordTransmitEntries = (ordinaryNodeNum + SL_ORD_PER_TRANSMIT_ENTRY - 1) / SL_ORD_PER_TRANSMIT_ENTRY;  // 鈱圢_ord/4鈱�

	// Network Discovery (2 rounds): CH broadcast + Ordinary response + CH response
	int networkDiscovery = 2 * (chBroadcastEntries + ordResponseEntries + chResponseEntries);
	// Cluster Node Broadcast
	int clusterBroadcast = ordBroadcastEntries;
	// Unjoined Node Request
	int unjoinedRequest = ordResponseEntries;
	// Data Transmission: Ordinary relay + CH relay + Ordinary transmit
	int dataTransmission = ordResponseEntries + chResponseEntries + ordTransmitEntries;

	int total = networkDiscovery + clusterBroadcast + unjoinedRequest + dataTransmission;

//	std::cout << "Sidelobe Schedule Entries Breakdown:" << endl;
//	std::cout << "  Network Discovery (2 rounds): 2x[" << chBroadcastEntries << "+" << ordResponseEntries << "+" << chResponseEntries << "] = "
//			<< networkDiscovery << endl;
//	std::cout << "  Cluster Node Broadcast: " << ordinaryNodeNum << "/8 = " << clusterBroadcast << endl;
//	std::cout << "  Unjoined Node Request: " << ordinaryNodeNum << "/24 = " << unjoinedRequest << endl;
//	std::cout << "  Data Transmission: " << ordResponseEntries << "+" << chResponseEntries << "+" << ordTransmitEntries << " = " << dataTransmission
//			<< endl;
//	std::cout << "  Total: " << total << endl;

	return total;
}

//=============================================================================
// Pre-generate sidelobe access schedule table (called once during initialization)
// Dynamically generates patterns based on N_ch and N_ord
// Phase 1: Network Discovery (2 rounds)
//   - CH broadcast: ⌈N_ch/8�?entries, each CH gets 6 slots
//   - Ordinary response: ⌈N_ord/24�?entries, each node gets 2 slots
//   - CH response: ⌈N_ch/3�?entries, each CH gets 14 slots
// Phase 2: Cluster Node Broadcast
//   - ⌈N_ord/8�?entries, each node gets 6 slots
// Phase 3: Unjoined Node Request
//   - ⌈N_ord/24�?entries, each node gets 2 slots
// Phase 4: Data Transmission
//   - Ordinary relay: ⌈N_ord/24�?entries, each node gets 2 slots
//   - CH relay: ⌈N_ch/3�?entries, each CH gets 14 slots
//   - Ordinary transmit: ⌈N_ord/4�?entries, each node gets 12 slots
//=============================================================================
void TdmaScheduler::initSidelobeScheduleTable() {
	if (sidelobeScheduleInitialized)
		return;

	const int N_ch = clusterHeadNum;
	const int N_ord = ordinaryNodeNum;
	const int firstOrdinaryNodeId = N_ch;  // Ordinary nodes start after cluster heads

	// Pre-calculate entry counts for each phase
	const int chBroadcastEntries = (N_ch + SL_CH_PER_BROADCAST_ENTRY - 1) / SL_CH_PER_BROADCAST_ENTRY;
	const int ordResponseEntries = (N_ord + SL_ORD_PER_RESPONSE_ENTRY - 1) / SL_ORD_PER_RESPONSE_ENTRY;
	const int chResponseEntries = (N_ch + SL_CH_PER_RESPONSE_ENTRY - 1) / SL_CH_PER_RESPONSE_ENTRY;
	const int ordBroadcastEntries = (N_ord + SL_ORD_PER_BROADCAST_ENTRY - 1) / SL_ORD_PER_BROADCAST_ENTRY;
	const int ordTransmitEntries = (N_ord + SL_ORD_PER_TRANSMIT_ENTRY - 1) / SL_ORD_PER_TRANSMIT_ENTRY;

	// Initialize table
	sidelobeScheduleTable.resize(totalScheduleEntries);
	for (int i = 0; i < totalScheduleEntries; i++) {
		sidelobeScheduleTable[i].resize(frameLength, -1);
	}

	//=========================================================================
	// Lambda helpers for filling patterns
	//=========================================================================
	// Fill consecutive slots for multiple nodes with fixed section size
	auto fillSectionsForNodes = [](vector<int> &pattern, int startNode, int nodeCount, int sectionSize, int maxNodes) {
		int slotIdx = 0;
		int actualCount = min(nodeCount, maxNodes);
		for (int i = 0; i < actualCount; i++) {
			for (int j = 0; j < sectionSize && slotIdx < (int) pattern.size(); j++) {
				pattern[slotIdx++] = startNode + i;
			}
		}
	};

	int entryIdx = 0;

	//=========================================================================
	// Phase 1: Network Discovery (2 rounds)
	// Each round: ⌈N_ch/8�?CH broadcasts + ⌈N_ord/24�?ordinary responses + ⌈N_ch/3�?CH responses
	//=========================================================================
	for (int round = 0; round < 2; round++) {
		// 1.1 Cluster head broadcast: each entry has up to 8 CHs, 6 slots each
		for (int entry = 0; entry < chBroadcastEntries; entry++) {
			int startCH = entry * SL_CH_PER_BROADCAST_ENTRY;
			int remainingCHs = N_ch - startCH;
			int chsThisEntry = min(remainingCHs, SL_CH_PER_BROADCAST_ENTRY);
			fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], startCH, chsThisEntry,
					SL_CH_BROADCAST_SLOTS, SL_CH_PER_BROADCAST_ENTRY);
		}

		// 1.2 Ordinary nodes response: each entry has up to 24 nodes, 2 slots each
		for (int entry = 0; entry < ordResponseEntries; entry++) {
			int startOrd = entry * SL_ORD_PER_RESPONSE_ENTRY;
			int remainingNodes = N_ord - startOrd;
			int nodesThisEntry = min(remainingNodes, SL_ORD_PER_RESPONSE_ENTRY);
			fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry,
					SL_ORD_RESPONSE_SLOTS, SL_ORD_PER_RESPONSE_ENTRY);
		}

		// 1.3 Cluster head response: each entry has up to 3 CHs, 14 slots each
		for (int entry = 0; entry < chResponseEntries; entry++) {
			int startCH = entry * SL_CH_PER_RESPONSE_ENTRY;
			int remainingCHs = N_ch - startCH;
			int chsThisEntry = min(remainingCHs, SL_CH_PER_RESPONSE_ENTRY);
			fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], startCH, chsThisEntry,
					SL_CH_RESPONSE_SLOTS, SL_CH_PER_RESPONSE_ENTRY);
		}
	}

	//=========================================================================
	// Phase 2: Cluster Node Broadcast
	// ⌈N_ord/8�?entries, each entry has up to 8 ordinary nodes, 6 slots each
	//=========================================================================
	for (int entry = 0; entry < ordBroadcastEntries; entry++) {
		int startOrd = entry * SL_ORD_PER_BROADCAST_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, SL_ORD_PER_BROADCAST_ENTRY);
		fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry,
				SL_ORD_BROADCAST_SLOTS, SL_ORD_PER_BROADCAST_ENTRY);
	}

	//=========================================================================
	// Phase 3: Unjoined Node Request
	// ⌈N_ord/24�?entries, each entry has up to 24 ordinary nodes, 2 slots each
	//=========================================================================
	for (int entry = 0; entry < ordResponseEntries; entry++) {
		int startOrd = entry * SL_ORD_PER_RESPONSE_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, SL_ORD_PER_RESPONSE_ENTRY);
		fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry,
				SL_ORD_RESPONSE_SLOTS, SL_ORD_PER_RESPONSE_ENTRY);
	}

	//=========================================================================
	// Phase 4: Data Transmission
	// 4.1 Ordinary nodes relay: ⌈N_ord/24�?entries, 24 nodes × 2 slots each
	// 4.2 Cluster heads relay: ⌈N_ch/3�?entries, 3 CHs × 14 slots each
	// 4.3 Ordinary nodes transmit: ⌈N_ord/4�?entries, 4 nodes × 12 slots each
	//=========================================================================
	// 4.1 Ordinary nodes relay
	for (int entry = 0; entry < ordResponseEntries; entry++) {
		int startOrd = entry * SL_ORD_PER_RESPONSE_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, SL_ORD_PER_RESPONSE_ENTRY);
		fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry,
				SL_ORD_RESPONSE_SLOTS, SL_ORD_PER_RESPONSE_ENTRY);
	}

	// 4.2 Cluster heads relay
	for (int entry = 0; entry < chResponseEntries; entry++) {
		int startCH = entry * SL_CH_PER_RESPONSE_ENTRY;
		int remainingCHs = N_ch - startCH;
		int chsThisEntry = min(remainingCHs, SL_CH_PER_RESPONSE_ENTRY);
		fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], startCH, chsThisEntry,
				SL_CH_RESPONSE_SLOTS, SL_CH_PER_RESPONSE_ENTRY);
	}

	// 4.3 Ordinary nodes transmit
	for (int entry = 0; entry < ordTransmitEntries; entry++) {
		int startOrd = entry * SL_ORD_PER_TRANSMIT_ENTRY;
		int remainingNodes = N_ord - startOrd;
		int nodesThisEntry = min(remainingNodes, SL_ORD_PER_TRANSMIT_ENTRY);
		fillSectionsForNodes(sidelobeScheduleTable[entryIdx++], firstOrdinaryNodeId + startOrd, nodesThisEntry,
				SL_ORD_TRANSMIT_SLOTS, SL_ORD_PER_TRANSMIT_ENTRY);
	}

	sidelobeScheduleInitialized = true;
//	std::cout << "TdmaScheduler: Sidelobe schedule table initialized (" << totalScheduleEntries << " entries)" << endl;
//	std::cout << "  Cluster heads: " << N_ch << " (nodes 0-" << (N_ch - 1) << ")" << endl;
//	std::cout << "  Ordinary nodes: " << N_ord << " (nodes " << firstOrdinaryNodeId << "-" << (firstOrdinaryNodeId + N_ord - 1) << ")" << endl;

	// Debug output: print schedule table
//	std::cout << "Sidelobe Schedule Table:" << endl;
//	for (int i = 0; i < totalScheduleEntries; i++) {
//		for (int j = 0; j < sidelobeScheduleTable[i].size(); j++) {
//				std::cout << sidelobeScheduleTable[i][j] << " ";
//		}
//		std::cout << endl;
//	}
}
//=============================================================================
// Sidelobe Access Schedule - O(1) lookup from pre-generated table
//=============================================================================
void TdmaScheduler::updateAccessSidelobeSchedule() {
	// Calculate pattern index: superFrameIndex * 2 + subFrameIndex
	int superFrameIdx = (currentFrameIndex / 20) % cyclePeriod;
	int subFrameIdx = (currentFrameIndex % 20 < 10) ? 0 : 1;
	int patternIdx = superFrameIdx * 2 + subFrameIdx;

	// Bounds check to prevent array out of bounds
	if (patternIdx >= totalScheduleEntries) {
		patternIdx = patternIdx % totalScheduleEntries;
	}

	// Direct table lookup - O(1) operation
	schedule = sidelobeScheduleTable[patternIdx];
}

//hello frame - Initialize the hello frame signaling segment scheduling
void TdmaScheduler::updateHelloSchedule() {
	int frameIndex = (currentFrameIndex % 10 - 1) * 2;
	int gapNodeIndex = SchedulerCounter % clusterHeadNum; // currentFrameIndex % clusterHeadNum;
	//the first super frame
	if (currentFrameIndex % 40 < 20) {    //0,1,2,3 hello
		modifySchedule = { -1, frameIndex, -1, frameIndex + 1, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
	} else {    //4,5,6,7 hello
		modifySchedule = { -1, frameIndex + 4, -1, frameIndex + 5, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
	}
}
//reply frame - Initialize the signaling segment scheduling of the reply frame
void TdmaScheduler::updateReplySchedule() {
	int frameIndex = (currentFrameIndex % 10 - 1) * 2;
	int gapNodeIndex = SchedulerCounter % clusterHeadNum; // currentFrameIndex % clusterHeadNum;
	//the first super frame
	if (currentFrameIndex % 40 < 20) {    //0,1,2,3 reply
		modifySchedule = { -1, frameIndex, -1, frameIndex + 1, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
	} else {    //4,5,6,7 reply
		modifySchedule = { -1, frameIndex + 4, -1, frameIndex + 5, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
	}
}
//SAR frame - Initialize the SAR frame signaling segment scheduling
void TdmaScheduler::updateSARSchedule() {
	int frameIndex = (currentFrameIndex % 10 - 3) * 2;
	int gapNodeIndex = SchedulerCounter % clusterHeadNum; // currentFrameIndex % clusterHeadNum;
	modifySchedule = { -1, frameIndex, frameIndex, frameIndex + 1, frameIndex + 1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
}
//SAA frame - Initialize the SAA frame signaling segment scheduling
void TdmaScheduler::updateSAASchedule() {
	int frameIndex = (currentFrameIndex % 80 - 8) / 10;
	int gapNodeIndex = SchedulerCounter % clusterHeadNum;	// currentFrameIndex % clusterHeadNum;
	modifySchedule = { -1, frameIndex, -1, frameIndex, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 }; // change by sdh
}
//path frame-TO-DO
void TdmaScheduler::updatePathSchedule() {
	//TO-DO BLOCK
}
//top frame - Initialize the scheduling of the topological frame signaling segment
void TdmaScheduler::updateTopSchedule() {
	int frameIndex = (currentFrameIndex % 80) / 10;
	int gapNodeIndex = SchedulerCounter % clusterHeadNum;	// currentFrameIndex % clusterHeadNum;
	modifySchedule = { -1, frameIndex, frameIndex, frameIndex, -1, gapNodeIndex, gapNodeIndex, gapNodeIndex, gapNodeIndex, -1 };
}
//get current frame index
void TdmaScheduler::getCurrentFrameIndex() {
	double currentTime = simTime().dbl();
	int currentGlobalSlotIndex = (int) (currentTime / slotDuration);
	currentFrameIndex = (currentGlobalSlotIndex / frameLength);
//	std::cout << " slotDuration: " << slotDuration << " frameLength: " << frameLength << endl;
//	EV << "[scheduler frame index] next frame index is:" << currentFrameIndex << endl;
//	EV << "[scheduler frame index] next super frame index is:" << currentFrameIndex / 20 << endl;
}
//get current time frame type
TimeFrameType TdmaScheduler::getFrameType() {
	int nextFrameindex = currentFrameIndex % superFrameNum;    //next frame id

	TimeFrameType currentType = (TimeFrameType) superFrame[nextFrameindex];
	return currentType;
}

// initialization
//create fixed slot assignment
vector<int> TdmaScheduler::createSlotAssignment() {
	vector<int> newSlotAssignment = { 5, -2, 1, 3, 4, 5, 5, 3, -2, 6, 5, 3, 1, -2, 0, 4, 1, -2, 5, 0, -2, 3, -2, 5, 1, 1, 1, 2, 3, -2, -2, 5, 7, 3, 1,
			6, 5, 1, 3, -2 };
	return newSlotAssignment;
}

//get hop id by srcId and destId,corresponding index as (srcId,destId)
int TdmaScheduler::getFirstRouteNode(int srcId, int destId) {
	return globalRouting[srcId][destId];
}

// Scheduler timer - uses message kind for extensible message dispatching
void TdmaScheduler::handleMessage(cMessage *message) {
	int msgKind = message->getKind();
	switch (msgKind) {
	case MSG_INITIAL_SCHEDULING:
		handleSchedulingMessage(true);
		break;
	case MSG_UPDATE_SCHEDULING:
		handleSchedulingMessage(false);
		break;
	case MSG_INTERFERE:
		handleInterfereMessage();
		break;
	case MSG_SLOT_MONITOR:
		// Slot monitoring logic can be added here
		std::cout << "TdmaScheduler: Slot monitor triggered" << endl;
		break;
	case MSG_PROTECTION:
		// Protection mechanism logic can be added here
		std::cout << "TdmaScheduler: Protection triggered" << endl;
		break;
	default:
		std::cout << "TdmaScheduler: Unknown message kind " << msgKind << endl;
		break;
	}
}

// Handle scheduling messages (both initial and periodic updates)
void TdmaScheduler::handleSchedulingMessage(bool isInitial) {
//    std::cout << "TdmaScheduler: " << (isInitial ? "Start" : "Update") << " scheduling" << endl;
	updateSchedule();

	// Generate global file for periodic updates (not for initial scheduling)
	if (!isInitial) {
//        createGlobalFile();
		vector<vector<int>>().swap(slotOccupy);
	}

	scheduleAt(simTime() + frameDuration, updateSchedulingMessage);
}

// Handle interference generation messages
void TdmaScheduler::handleInterfereMessage() {
//	std::cout << "TdmaScheduler: notice nodes24 to generate interfere." << endl;
	// Future implementation: clients[24]->generateInterfere();
}

//get current BFS
void TdmaScheduler::reportBufferStatus(int nodeId, int status) {
	Enter_Method_Silent
	();
	EV << "TdmaScheduler: Node #" << nodeId << " reported a BS of " << status << endl;
	bufferStatus[nodeId] = status;
}
//get current ctrl BFS
void TdmaScheduler::reportCtrlBufferStatus(int nodeId, int ctrlStatus) {
	Enter_Method_Silent
	();
	EV << "TdmaScheduler: Node #" << nodeId << " reported a ctrl BS of " << ctrlStatus << endl;
	ctrlBufferStatus[nodeId] = ctrlStatus;
}
//get current gap BFS
void TdmaScheduler::reportGapBufferStatus(int nodeId, int gapStatus) {
	Enter_Method_Silent
	();
	EV << "TdmaScheduler: Node #" << nodeId << " reported a gap BS of " << gapStatus << endl;
	gapBufferStatus[nodeId] = gapStatus;
}
//get current hop BFS
void TdmaScheduler::reportHopBufferStatus(int nodeId, int hopStatus) {
	Enter_Method_Silent
	();
	EV << "TdmaScheduler: Node #" << nodeId << " reported a hop BS of " << hopStatus << endl;
	hopBufferStatus[nodeId] = hopStatus;
}

// Used to pre-set the initial clustering result (the cluster head must be the first element),
// the cluster head must be specified
void TdmaScheduler::setGroupIds() {

	groupIds.clear();

	// Special case: Manual optimization configuration of 26 nodes and 5 clusters
	if (clusterHeadNum == 5 && nodeNum == 26) {
		initializeOptimizedConfig26Nodes();
		return;
	}
	else if (clusterHeadNum == 13 && nodeNum == 102){
		initializeOptimizedConfig102Nodes();
		return;
	}
	// General situation: Use the polling allocation algorithm
	initializeRoundRobinClustering(MAX_NODES_PER_CLUSTER, INTERFERENCE_NODES);
}

void TdmaScheduler::initializeOptimizedConfig26Nodes() {
	// Manual optimization clustering of 26 nodes (maintaining the original configuration)
	vector<vector<int>> config = { { 0, 6, 7, 9, -1, -1, -1, -1 },
								   { 1, 10, 14, 5, 8, -1, -1, -1 },
								   { 2, 13, 12, -1, -1, -1, -1, -1 },
								   { 3, 18, 15, 19, -1, -1, -1, -1 },
								   { 4, 23, 20, 22, 16, 21, -1, -1 } };

	groupIds = config;
}

void TdmaScheduler::initializeOptimizedConfig102Nodes() {
	// Manual optimization clustering of 26 nodes (maintaining the original configuration)
//	vector<vector<int>> config = { { 0, 13, 14, 15, 16, 17, 18, 19 },
//								   { 1, 20, 21, 22, 23, 24, 25, 26 },
//								   { 2, 27, 28, 29, 30, 31, 32, 33 },
//								   { 3, 34, 35, 36, 37, 38, 39, 40 },
//								   { 4, 41, 42, 43, 44, 45, 46, 47 },
//								   { 5, 48, 49, 50, 51, 52, 53, 54 },
//								   { 6, 55, 56, 57, 58, 59, 60, 61 },
//								   { 7, 62, 63, 64, 65, 66, 67, 68 },
//								   { 8, 69, 70, 71, 72, 73, 74, 75 },
//								   { 9, 76, 77, 78, 79, 80, 81, 82 },
//								   { 10, 83, 84, 85, 86, 87, 88, 89 },
//								   { 11, 90, 91, 92, 93, 94, 95, 96 },
//								   { 12, 97, 98, 99, -1, -1, -1, -1 } };
	vector<vector<int>> config = {{ 0, 13, 26, 39, 52, 65, 78, 91 },
			   { 1, 14, 27, 40, 53, 66, 79, 92 },
			   { 2, 15, 28, 41, 54, 67, 80, 93 },
			   { 3, 16, 29, 42, 55, 68, 81, 94 },
			   { 4, 17, 30, 43, 56, 69, 82, 95 },
			   { 5, 18, 31, 44, 57, 70, 83, 96 },
			   { 6, 19, 32, 45, 58, 71, 84, 97 },
			   { 7, 20, 33, 46, 59, 72, 85, -1 },
			   { 8, 21, 34, 47, 60, 73, 86, -1 },
			   { 9, 22, 35, 48, 61, 74, 87, -1 },
			   { 10, 23, 36, 49, 62, 75, 88, 77 },
			   { 11, 24, 37, 50, 63, 76, 89, 90 },
			   { 12, 25, 38, 51, 64, 98, 99, -1 } };
	groupIds = config;
}

// Initialize the cluster by polling
void TdmaScheduler::initializeRoundRobinClustering(int maxNodesPerCluster, int interferenceNodes) {
	for (int clusterId = 0; clusterId < clusterHeadNum; clusterId++) {
		vector<int> cluster;
		cluster.reserve(maxNodesPerCluster);

		for (int slot = 0; slot < maxNodesPerCluster; slot++) {
			int nodeId = slot * clusterHeadNum + clusterId;

			if (nodeId < nodeNum - interferenceNodes) {
				cluster.push_back(nodeId);
			} else {
				cluster.push_back(-1);
			}
		}

		groupIds.push_back(cluster);
	}
}

//Determine whether it is a cluster head
bool TdmaScheduler::isClusterHead(int currNodeId) {
	if (currNodeId >= 0 && currNodeId < clusterHeadNum) {
		return true;
	}
	return false;
}
//It is used to obtain the clustering results from each cluster head of tdmamac and store them
void TdmaScheduler::setClusterGroupNodes(int CHId, vector<int> clusterNodes) {
	if (isClusterHead(CHId)) {
		groupIds[CHId] = clusterNodes;
	} else {
		throw cRuntimeError("TdmaScheduler: invalid cluster head, check here.");
	}
}

bool TdmaScheduler::searchCurrSAANode(int nodeId, int nodeIndexInCluster) {
	for (int icluster = 0; icluster < groupIds.size(); icluster++) {
		if (nodeId == groupIds[icluster][nodeIndexInCluster]) {
			return true;
		}
	}
	return false;
}

//4-16 Obtain the clustering results
vector<vector<int>> TdmaScheduler::getClusterNodes() {
	return groupIds;
}

//5-18 add by xjtutzh
void TdmaScheduler::addStreamPair(int srcNodeId, int destNodeId) {
	StreamPair *anotherPair = new StreamPair();
	anotherPair->srcNodeId = srcNodeId;
	anotherPair->destNodeId = destNodeId;
	pair.push_back(anotherPair);
}
void TdmaScheduler::createGlobalFile() {
	GlobalDataTemplate *globalDataContent = new GlobalDataTemplate();
	for (int ipair = 0; ipair < pair.size(); ipair++) {
		globalDataContent->addPair(pair[ipair]);
	}
	globalDataContent->setLinkStatus(linkStatus);
	globalDataContent->setNodesOccupy(slotOccupy);
	globalDataContent->createNetworkGlobalFile();
	delete (globalDataContent);
	readFile();
//    error("create file done");
}

void TdmaScheduler::setLinkStatus(vector<vector<int>> netLinkStatus) {
	linkStatus = netLinkStatus;
//	std::cout << "linkStatus (" << linkStatus.size() << "x";
//	if (!linkStatus.empty())
//		std::cout  << linkStatus.front().size();
//	std::cout  << ")" << endl;
//	for (size_t row = 0; row < linkStatus.size(); ++row) {
//		std::cout  << "  row " << row << ": ";
//		for (size_t col = 0; col < linkStatus[row].size(); ++col) {
//			std::cout  << linkStatus[row][col];
//			if (col + 1 < linkStatus[row].size())
//				std::cout  << ' ';
//		}
//		std::cout  << endl;
//	}
}

void TdmaScheduler::setSlotOccupy(vector<int> nodeOccupy) {
	slotOccupy.push_back(nodeOccupy);
}

void TdmaScheduler::readFile() {
	string path = "..\\simulation\\output\\file_write.txt";
	ifstream fs;
	fs.open(path.c_str());

	// Check if file opened successfully
	if (!fs.is_open()) {
		std::cerr << "Error: Failed to open file: " << path << endl;
		std::cerr << "  Please ensure the output directory exists and has write permissions." << endl;
		return;
	}
	string outStr = "";
	if (getline(fs, outStr)) {
		cout << "[File Content] " << outStr << endl;
	} else {
		std::cerr << "Warning: File is empty or cannot read from: " << path << endl;
	}

	fs.close();
}

//=============================================================================
// Calculate total frames needed for network formation phase
// Formula: Num_frame = N_ch × 2 + ⌈N_ord/12⌉ + ⌈N_ch/6⌉ + N_ord × 2
//   - N_ch × 2: CH broadcast (45 slots/frame, 2 frames/CH for 180° scan)
//   - ⌈N_ord/12⌉: Ordinary join (3 slots + 1 guard per node, 12 nodes/frame)
//   - ⌈N_ch/6⌉: CH schedule response (7 slots + 1 guard per CH, 6 CHs/frame)
//   - N_ord × 2: Ordinary neighbor confirm (45 slots/frame, 2 frames/node)
//=============================================================================
int TdmaScheduler::calculateFormationTotalFrames() {
	const int N_ch = clusterHeadNum;
	const int N_ord = ordinaryNodeNum;

	// Phase 1: CH broadcast - 2 frames per CH
	int chBroadcastFrames = N_ch * FORM_CH_BROADCAST_FRAMES;

	// Phase 2: Ordinary node join request - 12 nodes per frame
	int ordJoinFrames = (N_ord + FORM_ORD_PER_JOIN_FRAME - 1) / FORM_ORD_PER_JOIN_FRAME;

	// Phase 3: CH schedule response - 6 CHs per frame
	int chScheduleFrames = (N_ch + FORM_CH_PER_SCHEDULE_FRAME - 1) / FORM_CH_PER_SCHEDULE_FRAME;

	// Phase 4: Ordinary neighbor confirm - 2 frames per node
	int ordConfirmFrames = N_ord * FORM_ORD_CONFIRM_FRAMES;

	// Calculate boundaries for phase tracking
	formationBoundary1 = chBroadcastFrames;
	formationBoundary2 = formationBoundary1 + ordJoinFrames;
	formationBoundary3 = formationBoundary2 + chScheduleFrames;

	int total = chBroadcastFrames + ordJoinFrames + chScheduleFrames + ordConfirmFrames;

	std::cout << "Formation Phase Breakdown:" << endl;
	std::cout << "  Phase 1 - CH Broadcast: " << N_ch << " x 2 = " << chBroadcastFrames << " frames [0, " << formationBoundary1 << ")" << endl;
	std::cout << "  Phase 2 - Ordinary Join: ceil(" << N_ord << "/12) = " << ordJoinFrames << " frames [" << formationBoundary1 << ", " << formationBoundary2 << ")" << endl;
	std::cout << "  Phase 3 - CH Schedule: ceil(" << N_ch << "/6) = " << chScheduleFrames << " frames [" << formationBoundary2 << ", " << formationBoundary3 << ")" << endl;
	std::cout << "  Phase 4 - Ordinary Confirm: " << N_ord << " x 2 = " << ordConfirmFrames << " frames [" << formationBoundary3 << ", " << total << ")" << endl;
	std::cout << "  Total Formation Frames: " << total << endl;

	return total;
}

//=============================================================================
// Pre-generate formation schedule table (called once during initialization)
// Generates all frame patterns based on the formation phase rules
//=============================================================================
void TdmaScheduler::initFormationScheduleTable() {
	if (formationScheduleInitialized)
		return;

	const int N_ch = clusterHeadNum;
	const int N_ord = ordinaryNodeNum;
	const int firstOrdinaryNodeId = N_ch;  // Ordinary nodes start after cluster heads

	// Initialize table
	formationScheduleTable.resize(totalFormationFrames);
	for (int i = 0; i < totalFormationFrames; i++) {
		formationScheduleTable[i].resize(frameLength, -1);
	}

	int frameIdx = 0;

	//=========================================================================
	// Phase 1: CH Broadcast
	// Each CH broadcasts for 2 frames, 45 slots per frame
	// Pattern: [CH_id, CH_id, ..., CH_id (45 slots), -1, -1, -1, -1, -1]
	//=========================================================================
	for (int ch = 0; ch < N_ch; ch++) {
		for (int f = 0; f < FORM_CH_BROADCAST_FRAMES; f++) {
			for (int slot = 0; slot < FORM_CH_BROADCAST_SLOTS && slot < frameLength; slot++) {
				formationScheduleTable[frameIdx][slot] = ch;
			}
			frameIdx++;
		}
	}

	//=========================================================================
	// Phase 2: Ordinary Node Join Request
	// Each node uses 3 slots + 1 guard, 12 nodes per frame
	// Pattern: [13,13,13,-1, 14,14,14,-1, ..., 24,24,24,-1, -1,-1]
	//=========================================================================
	int ordIdx = 0;
	while (ordIdx < N_ord) {
		int slotIdx = 0;
		int nodesThisFrame = min(FORM_ORD_PER_JOIN_FRAME, N_ord - ordIdx);

		for (int n = 0; n < nodesThisFrame; n++) {
			int nodeId = firstOrdinaryNodeId + ordIdx + n;
			// Fill 3 slots for this node
			for (int s = 0; s < FORM_ORD_JOIN_SLOTS && slotIdx < frameLength; s++) {
				formationScheduleTable[frameIdx][slotIdx++] = nodeId;
			}
			// Add 1 guard slot
			if (slotIdx < frameLength) {
				formationScheduleTable[frameIdx][slotIdx++] = -1;
			}
		}
		ordIdx += nodesThisFrame;
		frameIdx++;
	}

	//=========================================================================
	// Phase 3: CH Schedule Response
	// Each CH uses 7 slots + 1 guard, 6 CHs per frame
	// Pattern: [0,0,0,0,0,0,0,-1, 1,1,1,1,1,1,1,-1, ..., 5,5,5,5,5,5,5,-1, -1,-1]
	//=========================================================================
	int chIdx = 0;
	while (chIdx < N_ch) {
		int slotIdx = 0;
		int chsThisFrame = min(FORM_CH_PER_SCHEDULE_FRAME, N_ch - chIdx);

		for (int c = 0; c < chsThisFrame; c++) {
			int chId = chIdx + c;
			// Fill 7 slots for this CH
			for (int s = 0; s < FORM_CH_SCHEDULE_SLOTS && slotIdx < frameLength; s++) {
				formationScheduleTable[frameIdx][slotIdx++] = chId;
			}
			// Add 1 guard slot
			if (slotIdx < frameLength) {
				formationScheduleTable[frameIdx][slotIdx++] = -1;
			}
		}
		chIdx += chsThisFrame;
		frameIdx++;
	}

	//=========================================================================
	// Phase 4: Ordinary Node Neighbor Confirm
	// Each node broadcasts for 2 frames, 45 slots per frame
	// Pattern: [node_id, node_id, ..., node_id (45 slots), -1, -1, -1, -1, -1]
	//=========================================================================
	for (int ord = 0; ord < N_ord; ord++) {
		int nodeId = firstOrdinaryNodeId + ord;
		for (int f = 0; f < FORM_ORD_CONFIRM_FRAMES; f++) {
			for (int slot = 0; slot < FORM_ORD_CONFIRM_SLOTS && slot < frameLength; slot++) {
				formationScheduleTable[frameIdx][slot] = nodeId;
			}
			frameIdx++;
		}
	}

	formationScheduleInitialized = true;
	std::cout << "TdmaScheduler: Formation schedule table initialized (" << totalFormationFrames << " frames)" << endl;

	// Debug output: print first few and last few entries
//	std::cout << "Formation Schedule Table (first 5 frames):" << endl;
//	for (int i = 0; i < min(5, totalFormationFrames); i++) {
//		std::cout << "  Frame " << i << ": [";
//		for (int j = 0; j < min(10, frameLength); j++) {
//			std::cout << formationScheduleTable[i][j] << (j < 9 ? ", " : "");
//		}
//		std::cout << ", ...]" << endl;
//	}
}

//=============================================================================
// Update schedule during formation phase - O(1) lookup from pre-generated table
//=============================================================================
void TdmaScheduler::updateFormationSchedule() {
	// Bounds check
	if (formationFrameCounter >= totalFormationFrames) {
		std::cerr << "Formation frame counter overflow: " << formationFrameCounter << " >= " << totalFormationFrames << endl;
		return;
	}

	// Direct table lookup - O(1) operation
	schedule = formationScheduleTable[formationFrameCounter];

	// Log current formation phase progress
	if (formationFrameCounter < formationBoundary1) {
		EV << "[Formation] Phase 1 - CH Broadcast, frame " << formationFrameCounter << endl;
	} else if (formationFrameCounter < formationBoundary2) {
		EV << "[Formation] Phase 2 - Ordinary Join, frame " << formationFrameCounter << endl;
	} else if (formationFrameCounter < formationBoundary3) {
		EV << "[Formation] Phase 3 - CH Schedule, frame " << formationFrameCounter << endl;
	} else {
		EV << "[Formation] Phase 4 - Ordinary Confirm, frame " << formationFrameCounter << endl;
	}

	// Increment frame counter
	formationFrameCounter++;
}

//=============================================================================
// Check if formation phase is complete and transition to operation phase
//=============================================================================
void TdmaScheduler::checkPhaseTransition() {
	if (currentPhase == PHASE_FORMATION && formationFrameCounter >= totalFormationFrames) {
		currentPhase = PHASE_OPERATION;
		std::cout << "========================================" << endl;
		std::cout << "TdmaScheduler: Phase Transition" << endl;
		std::cout << "  PHASE_FORMATION -> PHASE_OPERATION" << endl;
		std::cout << "  Formation completed after " << totalFormationFrames << " frames" << endl;
		std::cout << "  Simulation time: " << simTime() << endl;
		std::cout << "========================================" << endl;
	}
}
