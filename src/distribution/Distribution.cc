/*
 * Distributino.cc
 *
 *  Created on: 2023年4月11日
 *      Author: Zhou Yibo
 */

#include "Distribution.h"

Define_Module(Distribution)

void Distribution::initialize() {
	// 1. Read the raw integer value first
	int rawMode = par("distributionMode").intValue();
	// 2. Check if the value is within the valid range of our enum
	if (rawMode < DistributionMode::Fixed || rawMode > DistributionMode::Random) {
		throw cRuntimeError("Invalid parameter 'distributionMode' value: %d. Allowed values are 0, 1, or 2.", rawMode);
	}
	// 3. If valid, perform the cast
	distributionMode = DistributionMode(rawMode);
	nodeNum = getNodeNum();
	initNodesAndMobility();
	initWlanSetting();
	generateDistribution();
}

void Distribution::initNodesAndMobility() {
	nodes = (cModule**) new cModule*[nodeNum];
	mobility = (DirectionalMobility**) new DirectionalMobility*[nodeNum];
	wlan = (cModule**) new cModule*[nodeNum];
	for (int i = 0; i < nodeNum; i++) {
		nodes[i] = retrieveNode(i);
		std::string fullPath = getMobilityPath(nodes[i]);
		mobility[i] = dynamic_cast<DirectionalMobility*>(getModuleByPath(fullPath.c_str()));

		fullPath = getWlanPath(nodes[i]);
		wlan[i] = dynamic_cast<cModule*>(getModuleByPath(fullPath.c_str()));
	}
}

void Distribution::generateDistribution() {
	switch (distributionMode) {
	case Fixed:
		generateFixedDistribution();
		break;
	case Designated:
		generateDesignatedDistribution();
		break;
	case Random:
		generateRandomDistribution();
		break;
	default:
		break;
	}
}

void Distribution::initWlanSetting() {
	// 干扰机和普通节点传输功率不同，原在 ini 中实现，由于节点数量变动，改为在这里实现
	for (int i = 0; i < nodeNum - 2; i++) {
		cModule *transmitter = wlan[i]->getSubmodule("radio")->getSubmodule("transmitter");
		transmitter->par("power").setDoubleValue(0.08);
		transmitter->callInitialize(0);

	}
	// 对干扰机干扰范围做
	for (int i = nodeNum - 2; i < nodeNum; i++) {
		cModule *radio = wlan[i]->getSubmodule("radio");
		// 可视化干扰范围   干扰机有一个蓝色的圈
		radio->par("displayCommunicationRange").setBoolValue(true);

		radio->getSubmodule("transmitter")->par("power").setDoubleValue(0.02);
		radio->getSubmodule("transmitter")->callInitialize(0);
	}
}

// 按照预设分组以及指定的节点数量，读取节点位置
void Distribution::generateFixedDistribution() {
    // Read the file path in the NED parameter. If it is empty, use the default path
    std::string filePath = par("filePath").str();
    if (!filePath.empty() && filePath.front() == '"' && filePath.back() == '"') {
        filePath = filePath.substr(1, filePath.length() - 2);
    }
    if (filePath.empty()) {
        filePath = getPositionFilePath();
    }
    std::cout << "filePath: " <<  filePath << endl;
    std::ifstream positionFile(filePath, std::ios::in);
	for (int i = 0; i < nodeNum - 2; i++) {
		//read fixed displayString from file and set it to mobility
		std::string displayString;
		getline(positionFile, displayString);
		nodes[i]->getDisplayString().updateWith(displayString.c_str());
		//refresh mobility, this allows mobility reset initial position from displayString
		mobility[i]->resetInitialPosition();
	}
	positionFile.close();
	generateFixedInterfereDistribution();
}

// 读取干扰机位置
void Distribution::generateFixedInterfereDistribution() {
    std::string filePath = par("interferePosfilePath").str();
    if (!filePath.empty() && filePath.front() == '"' && filePath.back() == '"') {
        filePath = filePath.substr(1, filePath.length() - 2);
    }
    if (filePath.empty()) {
        filePath = "../src/distribution/interfereNode102Pos.txt";
    }
    std::cout << "filePath: " <<  filePath << endl;
    std::ifstream positionFile(filePath, std::ios::in);

	// Check whether the file has been successfully opened
	if (!positionFile.is_open()) {
    	// Terminate the simulation directly and print a clear error message
		throw cRuntimeError("Critical Error: Cannot open interference node position file: %s. "
				"Please ensure the file exists and the path is correct.", filePath.c_str());
	}
	for (int i = nodeNum - 2; i < nodeNum; i++) {
		//read fixed displayString from file and set it to mobility
		std::string displayString;
//        getline(positionFile, displayString);
		if (!std::getline(positionFile, displayString)) {
			// 如果读取失败（例如文件内容不足两行），则抛出错误
			throw cRuntimeError("Configuration Error: Interference position file ended unexpectedly "
					"for node index %d. File should contain at least 2 lines.", i);
		}
		nodes[i]->getDisplayString().updateWith(displayString.c_str());
		//refresh mobility, this allows mobility reset initial position from displayString
		mobility[i]->resetInitialPosition();
	}
	positionFile.close();
}

//TO-DO 实现指定节点数量及位置 （目前来说，该函数无作用）
void Distribution::generateDesignatedDistribution() {
	for (int i = 0; i < nodeNum; i++) {
		int initX = nodes[i]->par("initX");
		int initY = nodes[i]->par("initY");

		std::string displayString = getDisplayStringFromPosition(initX, initY);
		nodes[i]->getDisplayString().updateWith(displayString.c_str());
		mobility[i]->resetInitialPosition();
	}
}

//TO-DO 实现根据指定节点数量随机生成节点位置
void Distribution::generateRandomDistribution() {
	switch (nodeNum) {
	case 8:
		/* code */
		break;
	case 24:

		break;
	default:
		break;
	}

}

// 获取指定节点Mobility模块
std::string Distribution::getMobilityPath(cModule *node) {
	std::string nodePath(node->getFullName());
	return (nodePath + ".mobility.element[0]");
}

//获取指定节点Wlan模块
std::string Distribution::getWlanPath(cModule *node) {
	std::string nodePath(node->getFullName());
	return (nodePath + ".wlan[0]");
}

//获取节点位置文件
std::string Distribution::getPositionFilePath() {
	// 1. 定义所有支持的节点范围/文件后缀，必须按升序排列。
	const static std::vector<int> supportedRanges = { 10, 18, 22, 26, 102 };

	int nodeRange = -1; // 默认值表示未找到

	// 2. 遍历查找：找到第一个大于或等于 nodeNum 的范围。
	for (int range : supportedRanges) {
		if (nodeNum <= range) {
			nodeRange = range;
			break;  // 找到即退出。
		}
	}

	// 3. 健壮性处理：如果 nodeNum 超过了所有预设范围。
	if (nodeRange == -1) {
		// 方案：使用最大的可用范围作为回退，并给出警告。
		nodeRange = supportedRanges.back();

		// 警告信息，用于仿真输出
		EV_WARN << "Node count (" << nodeNum << ") exceeds all predefined ranges. Using largest file: position" << nodeRange << ".txt" << endl;
	}
	// 4. 返回最终路径
	return "../src/distribution/position" + std::to_string(nodeRange) + ".txt";
}

std::string Distribution::getDisplayStringFromPosition(int x, int y) {
	return "p=" + std::to_string(x) + ", " + std::to_string(y);
}

