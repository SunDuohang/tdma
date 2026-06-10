/*
 * TdmaMacFrameSerializer.cc
 *
 *  Created on: 2021年10月30日
 *      Author: 45423
 *  Revised in: 2025.12.17 by SDh
 */
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"
#include "TdmaMacFrameSerializer.h"
#include "MacFrame_m.h"

using namespace inet;

namespace inet {

Register_Serializer(frameCtrl, TdmaMacFrameSerializer);
Register_Serializer(SARFrame, TdmaMacFrameSerializer);
Register_Serializer(SAAFrame, TdmaMacFrameSerializer);
Register_Serializer(HELLOFrame, TdmaMacFrameSerializer);
Register_Serializer(gapSARFrame, TdmaMacFrameSerializer);
Register_Serializer(gapSAAFrame, TdmaMacFrameSerializer);
Register_Serializer(TCFrame, TdmaMacFrameSerializer);
Register_Serializer(mAdvFrame, TdmaMacFrameSerializer);
Register_Serializer(mInAdvFrame, TdmaMacFrameSerializer);
Register_Serializer(mJoinFrame, TdmaMacFrameSerializer);
Register_Serializer(mForRelayFrame, TdmaMacFrameSerializer);
Register_Serializer(mRelayFrame, TdmaMacFrameSerializer);
Register_Serializer(mRReplyFrame, TdmaMacFrameSerializer);
Register_Serializer(mScheduleFrame, TdmaMacFrameSerializer);

Register_Serializer(mAdvertisementDirected, TdmaMacFrameSerializer);
Register_Serializer(mJoinDirected, TdmaMacFrameSerializer);
Register_Serializer(mScheduleDirected, TdmaMacFrameSerializer);
Register_Serializer(mInAdvDirected, TdmaMacFrameSerializer);
Register_Serializer(mForRelayDirected, TdmaMacFrameSerializer);
Register_Serializer(mRelayDirected, TdmaMacFrameSerializer);
Register_Serializer(mRReplyDirected, TdmaMacFrameSerializer);

Register_Serializer(mAdvertisementSidelobe, TdmaMacFrameSerializer);
Register_Serializer(mJoinSidelobe, TdmaMacFrameSerializer);
Register_Serializer(mScheduleSidelobe, TdmaMacFrameSerializer);
Register_Serializer(mInAdvSidelobe, TdmaMacFrameSerializer);
Register_Serializer(mForRelaySidelobe, TdmaMacFrameSerializer);
Register_Serializer(mRelaySidelobe, TdmaMacFrameSerializer);
Register_Serializer(mRReplySidelobe, TdmaMacFrameSerializer);

Register_Serializer(CNFrame, TdmaMacFrameSerializer);
Register_Serializer(ICHFrame, TdmaMacFrameSerializer);

Register_Serializer(FREFrame, TdmaMacFrameSerializer);

Register_Serializer(InterfereFrame, TdmaMacFrameSerializer);
//Register_Serializer(REPLYFrame, TdmaMacFrameSerializer);

void TdmaMacFrameSerializer::serialize(MemoryOutputStream &stream, const Ptr<const Chunk> &chunk) const {
	const auto &frameCtrlPkt = staticPtrCast<const frameCtrl>(chunk);
	switch (frameCtrlPkt->getFc_type()) {
	case SAR: {
		const auto &sarFrame = CHK(dynamicPtrCast<const SARFrame>(chunk));
		writeCommonFields(stream, sarFrame);
		stream.writeByte(sarFrame->getSARNodeStat().getNsStatusArraySize());
		for (uint8_t index = 0; index < sarFrame->getSARNodeStat().getNsStatusArraySize(); ++index) {
			stream.writeByte(sarFrame->getSARNodeStat().getNsStatus(sarFrame->getSARNodeStat().getNsStatusArraySize() - (index + 1)));
		}
		stream.writeByte(sarFrame->getSARSlotRequestNum());
		stream.writeByte(sarFrame->getSARNeighNum());
		stream.writeByte(sarFrame->getSARGPSFlag());
		stream.writeUint16Be(sarFrame->getSARAbsLocation().getAbsLongitude());
		stream.writeUint16Be(sarFrame->getSARAbsLocation().getAbsLatitude());
		stream.writeUint16Be(sarFrame->getSARAbsLocation().getAbsAltitude());
		stream.writeUint16Be(sarFrame->getSARReLocation().getReDOA());
		stream.writeByte(sarFrame->getSARReLocation().getReserve());
		break;
	}
	case SAA: {
		const auto &saaFrame = CHK(dynamicPtrCast<const SAAFrame>(chunk));
		writeCommonFields(stream, saaFrame);
		stream.writeByte(saaFrame->getSAANaStatus().getNaStatusArraySize());
		for (uint8_t index = 0; index < saaFrame->getSAANaStatus().getNaStatusArraySize(); ++index) {
			stream.writeByte(saaFrame->getSAANaStatus().getNaStatus(saaFrame->getSAANaStatus().getNaStatusArraySize() - (index + 1)));
		}
		stream.writeByte(saaFrame->getSAANoStatus().getNoStatusArraySize());
		for (uint8_t index = 0; index < saaFrame->getSAANoStatus().getNoStatusArraySize(); ++index) {
			stream.writeByte(saaFrame->getSAANoStatus().getNoStatus(saaFrame->getSAANoStatus().getNoStatusArraySize() - (index + 1)));
		}
		stream.writeByte(saaFrame->getSAAAngleIndic().getAngleIndicationArraySize());
		for (uint8_t index = 0; index < saaFrame->getSAAAngleIndic().getAngleIndicationArraySize(); ++index) {
			stream.writeByte(
					saaFrame->getSAAAngleIndic().getAngleIndication(saaFrame->getSAAAngleIndic().getAngleIndicationArraySize() - (index + 1)));
		}
		stream.writeByte(saaFrame->getSAAValidFlag());
		stream.writeByte(saaFrame->getSAAHopCount());
		stream.writeMacAddress(saaFrame->getSAACurrentSource());
		stream.writeMacAddress(saaFrame->getSAANextAddress());
		break;
	}
	case HELLO: {
		const auto &helloFrame = CHK(dynamicPtrCast<const HELLOFrame>(chunk));
		writeCommonFields(stream, helloFrame);
		stream.writeMacAddress(helloFrame->getHELLOSrc());
		stream.writeUint16Be(helloFrame->getHELLOId());
		stream.writeUint16Be(helloFrame->getHELLOTTL());
		stream.writeByte(helloFrame->getLoad());
		stream.writeUint16Be(helloFrame->getEnergy());
//        stream.writeUint16Be(helloFrame->getSNR());
		break;
	}
	case REPLY: {
		const auto &replyFrame = CHK(dynamicPtrCast<const REPLYFrame>(chunk));
		writeCommonFields(stream, replyFrame);
//            stream.writeMacAddress(replyFrame->getHELLOSrc());
//            stream.writeUint16Be(replyFrame->getHELLOId());
//            stream.writeUint16Be(replyFrame->getHELLOTTL());
//            stream.writeByte(helloFrame->getCnbCnt());
//            stream.writeByte(helloFrame->getEnergy());
		//        stream.writeUint16Be(helloFrame->getSNR());
		uint8_t cnbSize = replyFrame->getCnbArraySize();
		for (uint8_t index = 0; index < cnbSize; index++) {
			stream.writeByte(replyFrame->getCnb(cnbSize - (index + 1)));
		}
		break;
	}
	case GAPSAR: {
		const auto &gapSarFrame = CHK(dynamicPtrCast<const gapSARFrame>(chunk));
		writeCommonFields(stream, gapSarFrame);
		stream.writeByte(gapSarFrame->getSARNodeStat().getNsStatusArraySize());
		for (uint8_t index = 0; index < gapSarFrame->getSARNodeStat().getNsStatusArraySize(); ++index) {
			stream.writeByte(gapSarFrame->getSARNodeStat().getNsStatus(gapSarFrame->getSARNodeStat().getNsStatusArraySize() - (index + 1)));
		}
		stream.writeByte(gapSarFrame->getSARSlotRequestNum());
		stream.writeByte(gapSarFrame->getSARNeighNum());
		stream.writeByte(gapSarFrame->getSARGPSFlag());
		stream.writeUint16Be(gapSarFrame->getSARAbsLocation().getAbsLongitude());
		stream.writeUint16Be(gapSarFrame->getSARAbsLocation().getAbsLatitude());
		stream.writeUint16Be(gapSarFrame->getSARAbsLocation().getAbsAltitude());
		stream.writeUint16Be(gapSarFrame->getSARReLocation().getReDOA());
		stream.writeByte(gapSarFrame->getSARReLocation().getReserve());
		stream.writeByte(gapSarFrame->getFireCtrlSignal());
		break;
	}
	case GAPSAA: {
		const auto &gapSaaFrame = CHK(dynamicPtrCast<const gapSAAFrame>(chunk));
		writeCommonFields(stream, gapSaaFrame);
		stream.writeByte(gapSaaFrame->getSAANaStatus().getNaStatusArraySize());
		for (uint8_t index = 0; index < gapSaaFrame->getSAANaStatus().getNaStatusArraySize(); ++index) {
			stream.writeByte(gapSaaFrame->getSAANaStatus().getNaStatus(gapSaaFrame->getSAANaStatus().getNaStatusArraySize() - (index + 1)));
		}
		stream.writeByte(gapSaaFrame->getSAANoStatus().getNoStatusArraySize());
		for (uint8_t index = 0; index < gapSaaFrame->getSAANoStatus().getNoStatusArraySize(); ++index) {
			stream.writeByte(gapSaaFrame->getSAANoStatus().getNoStatus(gapSaaFrame->getSAANoStatus().getNoStatusArraySize() - (index + 1)));
		}
		stream.writeByte(gapSaaFrame->getSAAAngleIndic().getAngleIndicationArraySize());
		for (uint8_t index = 0; index < gapSaaFrame->getSAAAngleIndic().getAngleIndicationArraySize(); ++index) {
			stream.writeByte(
					gapSaaFrame->getSAAAngleIndic().getAngleIndication(gapSaaFrame->getSAAAngleIndic().getAngleIndicationArraySize() - (index + 1)));
		}
		stream.writeByte(gapSaaFrame->getSAAValidFlag());
		stream.writeByte(gapSaaFrame->getSAAHopCount());
		stream.writeMacAddress(gapSaaFrame->getSAACurrentSource());
		stream.writeMacAddress(gapSaaFrame->getSAANextAddress());
		stream.writeBit(gapSaaFrame->getFireCtrlSignal());
		break;
	}
	case TC: {
		const auto &tcFrame = CHK(dynamicPtrCast<const TCFrame>(chunk));
		writeCommonFields(stream, tcFrame);
//        stream.writeByte(tcFrame->getTC_Seq());
		stream.writeByte(tcFrame->getTCBArraySize());
		for (uint8_t index = 0; index < tcFrame->getTCBArraySize(); index++) {
			stream.writeUint16Be(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getTCBlock_Seq());
			stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getOriginal_ID());
			stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNb_Cnt());
			uint8_t NBSize = tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BLArraySize();
			stream.writeByte(NBSize);
			for (uint8_t innerIt = 0; innerIt < NBSize; innerIt++) {
				stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getNb_ID());
				stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getNB_Load());
				stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getCreateTime());
				stream.writeByte(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getIsValid());
				stream.writeUint16Be(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getSNR());
				stream.writeUint16Be(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getTC_Seq());
				stream.writeUint16Be(tcFrame->getTCB(tcFrame->getTCBArraySize() - (index + 1)).getNB_BL(NBSize - (innerIt + 1)).getEnergy());
			}
		}
		break;
	}
	case M_ADV: {

		const auto &mAdvPkt = CHK(dynamicPtrCast<const mAdvFrame>(chunk));
		writeCommonFields(stream, mAdvPkt);

		stream.writeByte(mAdvPkt->getCH_ID());
		stream.writeByte(mAdvPkt->getMAdvContentArraySize());
		for (uint8_t index = 0; index < mAdvPkt->getMAdvContentArraySize(); index++) {
			stream.writeUint16Be(mAdvPkt->getMAdvContent(mAdvPkt->getMAdvContentArraySize() - (index + 1)).getDist());
		}
		break;
	}
	case M_IN_ADV: {
		const auto &mInAdvPkt = CHK(dynamicPtrCast<const mInAdvFrame>(chunk));
		writeCommonFields(stream, mInAdvPkt);
		stream.writeByte(mInAdvPkt->getCurrNodeId());
		stream.writeByte(mInAdvPkt->getDistArraySize());
		for (uint8_t index = 0; index < mInAdvPkt->getDistArraySize(); index++) {
			stream.writeUint16Be(mInAdvPkt->getDist(mInAdvPkt->getDistArraySize() - (index + 1)));
		}
		stream.writeByte(mInAdvPkt->getInspace());
		break;
	}
	case M_JOIN: {
		const auto &mJoinPkt = CHK(dynamicPtrCast<const mJoinFrame>(chunk));
		writeCommonFields(stream, mJoinPkt);
		stream.writeByte(mJoinPkt->getNodeId());
		stream.writeUint16Be(mJoinPkt->getDist());
		break;
	}
	case M_FOR_RELAY: {
		const auto &mForRelayPkt = CHK(dynamicPtrCast<const mForRelayFrame>(chunk));
		writeCommonFields(stream, mForRelayPkt);
		stream.writeByte(mForRelayPkt->getNodeId());
		stream.writeUint16Be(mForRelayPkt->getDist());
		break;
	}
	case M_RELAY: {
		const auto &mRelayPkt = CHK(dynamicPtrCast<const mRelayFrame>(chunk));
		writeCommonFields(stream, mRelayPkt);
		stream.writeByte(mRelayPkt->getNodeId());
		stream.writeUint16Be(mRelayPkt->getDist());
		stream.writeByte(mRelayPkt->getForRelayIdArraySize());
		for (uint8_t index = 0; index < mRelayPkt->getForRelayIdArraySize(); index++) {
			stream.writeByte(mRelayPkt->getForRelayId(mRelayPkt->getForRelayIdArraySize() - (index + 1)));
		}
		stream.writeByte(mRelayPkt->getForRelayDistArraySize());
		for (uint8_t index = 0; index < mRelayPkt->getForRelayDistArraySize(); index++) {
			stream.writeUint16Be(mRelayPkt->getForRelayDist(mRelayPkt->getForRelayDistArraySize() - (index + 1)));
		}
		break;
	}
	case M_RREPLY: {
		const auto &mRReplyPkt = CHK(dynamicPtrCast<const mRReplyFrame>(chunk));
		writeCommonFields(stream, mRReplyPkt);
		stream.writeByte(mRReplyPkt->getClusterId());
		stream.writeByte(mRReplyPkt->getReplyContentArraySize());
		for (uint8_t index = 0; index < mRReplyPkt->getReplyContentArraySize(); index++) {
			stream.writeByte(mRReplyPkt->getReplyContent(mRReplyPkt->getReplyContentArraySize() - (index + 1)).getRid());
			stream.writeByte(mRReplyPkt->getReplyContent(mRReplyPkt->getReplyContentArraySize() - (index + 1)).getFrid());
		}
		stream.writeByte(mRReplyPkt->getFrequency());
		break;
	}
	case M_SCHEDULE: {
		const auto &mSchedulePkt = CHK(dynamicPtrCast<const mScheduleFrame>(chunk));
		writeCommonFields(stream, mSchedulePkt);
		stream.writeByte(mSchedulePkt->getCH_ID());
		stream.writeByte(mSchedulePkt->getRC_ID());
		stream.writeByte(mSchedulePkt->getInspace());
		stream.writeByte(mSchedulePkt->getDestIdsArraySize());
		for (uint8_t index = 0; index < mSchedulePkt->getDestIdsArraySize(); index++) {
			stream.writeByte(mSchedulePkt->getDestIds(mSchedulePkt->getDestIdsArraySize() - (index + 1)));
		}
		stream.writeByte(mSchedulePkt->getFrequency());
		break;
	}
	case M_ADV_D: {
		const auto &mAdvDirectedPkt = CHK(dynamicPtrCast<const mAdvertisementDirected>(chunk));
		writeCommonFields(stream, mAdvDirectedPkt);
		stream.writeByte(mAdvDirectedPkt->getState());
		stream.writeByte(mAdvDirectedPkt->getNodeId());
		stream.writeByte(mAdvDirectedPkt->getInspace());
		stream.writeByte(mAdvDirectedPkt->getFrequency());

		break;
	}
	case M_JOIN_D: {
		const auto &mJoinDirectedPkt = CHK(dynamicPtrCast<const mJoinDirected>(chunk));
		writeCommonFields(stream, mJoinDirectedPkt);
		stream.writeByte(mJoinDirectedPkt->getState());
		stream.writeByte(mJoinDirectedPkt->getNodeId());
		stream.writeByte(mJoinDirectedPkt->getAzimuth());

		break;
	}
	case M_SCHEDULE_D: {
		const auto &mScheduleDirectedPkt = CHK(dynamicPtrCast<const mScheduleDirected>(chunk));
		writeCommonFields(stream, mScheduleDirectedPkt);
		stream.writeByte(mScheduleDirectedPkt->getState());
		stream.writeByte(mScheduleDirectedPkt->getCHId());
		stream.writeByte(mScheduleDirectedPkt->getInspace());
		stream.writeByte(mScheduleDirectedPkt->getFrequency());

		break;
	}
	case M_IN_ADV_D: {
		const auto &mInAdvDirectedPkt = CHK(dynamicPtrCast<const mInAdvDirected>(chunk));
		writeCommonFields(stream, mInAdvDirectedPkt);
		stream.writeByte(mInAdvDirectedPkt->getState());
		stream.writeByte(mInAdvDirectedPkt->getNodeId());
		stream.writeByte(mInAdvDirectedPkt->getCHId());
		stream.writeByte(mInAdvDirectedPkt->getInspace());
		stream.writeByte(mInAdvDirectedPkt->getFrequency());

		break;
	}
	case M_FOR_RELAY_D: {
		const auto &mForRelayDirectedPkt = CHK(dynamicPtrCast<const mForRelayDirected>(chunk));
		writeCommonFields(stream, mForRelayDirectedPkt);
		stream.writeByte(mForRelayDirectedPkt->getState());
		stream.writeByte(mForRelayDirectedPkt->getNodeId());
		stream.writeByte(mForRelayDirectedPkt->getAzimuth());
		break;
	}
	case M_RELAY_D: {
		const auto &mRelayDirectedPkt = CHK(dynamicPtrCast<const mRelayDirected>(chunk));
		writeCommonFields(stream, mRelayDirectedPkt);
		stream.writeByte(mRelayDirectedPkt->getState());
		stream.writeByte(mRelayDirectedPkt->getNodeId());
		stream.writeByte(mRelayDirectedPkt->getForrelayid());

		break;
	}
	case M_RREPLY_D: {
		const auto &mRReplyDirectedPkt = CHK(dynamicPtrCast<const mRReplyDirected>(chunk));
		writeCommonFields(stream, mRReplyDirectedPkt);
		stream.writeByte(mRReplyDirectedPkt->getState());
		stream.writeByte(mRReplyDirectedPkt->getNodeId());
		stream.writeByte(mRReplyDirectedPkt->getFrid());
		stream.writeByte(mRReplyDirectedPkt->getInspace());
		stream.writeByte(mRReplyDirectedPkt->getFrequency());

		break;
	}
		//对于旁瓣组网数据包的序列化
	case M_ADV_S: {
		const auto &mAdvSidelobePkt = CHK(dynamicPtrCast<const mAdvertisementSidelobe>(chunk));
		writeCommonFields(stream, mAdvSidelobePkt);
		stream.writeByte(mAdvSidelobePkt->getState());
		stream.writeByte(mAdvSidelobePkt->getNodeId());
		stream.writeByte(mAdvSidelobePkt->getInspace());
		stream.writeByte(mAdvSidelobePkt->getFrequency());

		break;
	}
	case M_JOIN_S: {
		const auto &mJoinSidelobePkt = CHK(dynamicPtrCast<const mJoinSidelobe>(chunk));
		writeCommonFields(stream, mJoinSidelobePkt);
		stream.writeByte(mJoinSidelobePkt->getState());
		stream.writeByte(mJoinSidelobePkt->getNodeId());
		stream.writeByte(mJoinSidelobePkt->getAzimuth());

		break;
	}
	case M_SCHEDULE_S: {
		const auto &mScheduleSidelobePkt = CHK(dynamicPtrCast<const mScheduleSidelobe>(chunk));
		writeCommonFields(stream, mScheduleSidelobePkt);
		stream.writeByte(mScheduleSidelobePkt->getState());
		stream.writeByte(mScheduleSidelobePkt->getCHId());
		stream.writeByte(mScheduleSidelobePkt->getInspace());
		stream.writeByte(mScheduleSidelobePkt->getFrequency());

		break;
	}
	case M_IN_ADV_S: {
		const auto &mInAdvSidelobePkt = CHK(dynamicPtrCast<const mInAdvSidelobe>(chunk));
		writeCommonFields(stream, mInAdvSidelobePkt);
		stream.writeByte(mInAdvSidelobePkt->getState());
		stream.writeByte(mInAdvSidelobePkt->getNodeId());
		stream.writeByte(mInAdvSidelobePkt->getCHId());
		stream.writeByte(mInAdvSidelobePkt->getInspace());
		stream.writeByte(mInAdvSidelobePkt->getFrequency());

		break;
	}
	case M_FOR_RELAY_S: {
		const auto &mForRelaySidelobePkt = CHK(dynamicPtrCast<const mForRelaySidelobe>(chunk));
		writeCommonFields(stream, mForRelaySidelobePkt);
		stream.writeByte(mForRelaySidelobePkt->getState());
		stream.writeByte(mForRelaySidelobePkt->getNodeId());
		stream.writeByte(mForRelaySidelobePkt->getAzimuth());
		break;
	}
	case M_RELAY_S: {
		const auto &mRelaySidelobePkt = CHK(dynamicPtrCast<const mRelaySidelobe>(chunk));
		writeCommonFields(stream, mRelaySidelobePkt);
		stream.writeByte(mRelaySidelobePkt->getState());
		stream.writeByte(mRelaySidelobePkt->getNodeId());
		stream.writeByte(mRelaySidelobePkt->getForrelaynum());

		break;
	}
	case M_RREPLY_S: {
		const auto &mRReplySidelobePkt = CHK(dynamicPtrCast<const mRReplySidelobe>(chunk));
		writeCommonFields(stream, mRReplySidelobePkt);
		stream.writeByte(mRReplySidelobePkt->getState());
		stream.writeByte(mRReplySidelobePkt->getNodeId());
		stream.writeByte(mRReplySidelobePkt->getInnum());
		stream.writeByte(mRReplySidelobePkt->getInspace());
		stream.writeByte(mRReplySidelobePkt->getFrequency());

		break;
	}
	case CN: {
		const auto &cnPkt = CHK(dynamicPtrCast<const CNFrame>(chunk));
		writeCommonFields(stream, cnPkt);
		stream.writeByte(cnPkt->getCN_Seq());
		stream.writeByte(cnPkt->getCNBArraySize());
		for (uint8_t index = 0; index < cnPkt->getCNBArraySize(); index++) {
			stream.writeByte(cnPkt->getCNB(cnPkt->getCNBArraySize() - (index + 1)).getChId());
			stream.writeByte(cnPkt->getCNB(cnPkt->getCNBArraySize() - (index + 1)).getVirtualId());
			stream.writeByte(cnPkt->getCNB(cnPkt->getCNBArraySize() - (index + 1)).getRealId());
			stream.writeByte(cnPkt->getCNB(cnPkt->getCNBArraySize() - (index + 1)).getCNB_Seq());
		}

		break;
	}
	case ICH: {
		const auto &ichPkt = CHK(dynamicPtrCast<const ICHFrame>(chunk));
		writeCommonFields(stream, ichPkt);
		stream.writeByte(ichPkt->getICHBArraySize());
		for (uint8_t index = 0; index < ichPkt->getICHBArraySize(); index++) {
			stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getOriginal_ID());
			stream.writeUint16Be(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getICHBlock_Seq());
			stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNb_Cnt());
			uint8_t ichBlockSize = ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BLArraySize();
			stream.writeByte(ichBlockSize);
			for (uint8_t innerIndex = 0; innerIndex < ichBlockSize; innerIndex++) {
				stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getNB_Id());
				stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getNB_Load());
				stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getCreateTime());
				stream.writeByte(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getIsValid());
				stream.writeUint16Be(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getSIR());
				stream.writeUint16Be(ichPkt->getICHB(ichPkt->getICHBArraySize() - (index + 1)).getNB_BL(ichBlockSize - (innerIndex + 1)).getEnergy());
			}
		}

		break;
	}
	case FRE: {
		const auto &freFrame = CHK(dynamicPtrCast<const FREFrame>(chunk));
		//新增 3-23 ATTENTION!
		writeCommonFields(stream, freFrame);
		stream.writeByte(freFrame->getFRE_Cnt());
		stream.writeByte(freFrame->getFREBArraySize());
		for (uint8_t index = 0; index < freFrame->getFREBArraySize(); index++) {
//            stream.writeByte(freFrame->getFREB(freFrame->getFREBArraySize()-(index+1)).getCH_Id());
			stream.writeByte(freFrame->getFREB(freFrame->getFREBArraySize() - (index + 1)).getNode_Id());
			uint8_t freBlockSize = freFrame->getFREB(freFrame->getFREBArraySize() - (index + 1)).getFrequencyArraySize();
			stream.writeByte(freBlockSize);
			for (uint8_t freIndex = 0; freIndex < freBlockSize; freIndex++) {
				stream.writeByte(freFrame->getFREB(freFrame->getFREBArraySize() - (index + 1)).getFrequency(freBlockSize - (freIndex + 1)));
			}
		}
		break;
	}
		//3-23 by xjtutzh
	case INTERFERE: {
		const auto &interFereFrame = CHK(dynamicPtrCast<const InterfereFrame>(chunk));
		writeCommonFields(stream, interFereFrame);
		stream.writeByte(interFereFrame->getSrcNodeId());
	}
	}
}

const Ptr<Chunk> TdmaMacFrameSerializer::deserialize(MemoryInputStream &stream) const {
	MacFrameType macType = static_cast<MacFrameType>(stream.readByte());
	std::cout << "macType:" << (int) macType << endl;
	uint16_t fcLength = stream.readUint16Be();		// fcLength
	MacAddress src = stream.readMacAddress();		// src MacAddress
	MacAddress dest = stream.readMacAddress();		// dest MacAddress
	switch (macType) {
	case SAR: {
		const auto &macFrameSAR = makeShared<SARFrame>();
		setCommonFields(macFrameSAR, fcLength, src, dest);
		macFrameSAR->setFc_type(macType);
		uint8_t size = stream.readByte();
		nodeStat nodeStatus = nodeStat();
		for (uint8_t index = 0; index < size; ++index) {
			nodeStatus.setNsStatus(size - (index + 1), stream.readByte());
		}
		macFrameSAR->setSARNodeStat(nodeStatus);
		macFrameSAR->setSARSlotRequestNum(stream.readByte());
		macFrameSAR->setSARNeighNum(stream.readByte());
		macFrameSAR->setSARGPSFlag(stream.readByte());
		absLocinfo locinfoAbs = absLocinfo();
		locinfoAbs.setAbsLongitude(stream.readUint16Be());
		locinfoAbs.setAbsLatitude(stream.readUint16Be());
		locinfoAbs.setAbsAltitude(stream.readUint16Be());
		macFrameSAR->setSARAbsLocation(locinfoAbs);
		reLocinfo locinfoRe = reLocinfo();
		locinfoRe.setReDOA(stream.readUint16Be());
		locinfoRe.setReserve(stream.readByte());
		macFrameSAR->setSARReLocation(locinfoRe);
		macFrameSAR->setChunkLength(B(42));
		return macFrameSAR;
	}
	case SAA: {
		const auto &macFrameSAA = makeShared<SAAFrame>();
		setCommonFields(macFrameSAA, fcLength, src, dest);
		macFrameSAA->setFc_type(macType);
		uint8_t nodeAssignedSize = stream.readByte();
		nodeAssignedStat naStatus = nodeAssignedStat();
		for (uint8_t index = 0; index < nodeAssignedSize; ++index) {
			naStatus.setNaStatus(nodeAssignedSize - (index + 1), stream.readByte());
		}
		macFrameSAA->setSAANaStatus(naStatus);

		uint8_t nodeOrderSize = stream.readByte();
		nodeOrderStat noStatus = nodeOrderStat();
		for (uint8_t index = 0; index < nodeOrderSize; ++index) {
			noStatus.setNoStatus(nodeOrderSize - (index + 1), stream.readByte());
		}
		macFrameSAA->setSAANoStatus(noStatus);

		uint8_t angleIndicSize = stream.readByte();
		angleIndic angleIndication = angleIndic();
		for (uint8_t index = 0; index < angleIndicSize; ++index) {
			angleIndication.setAngleIndication(angleIndicSize - (index + 1), stream.readByte());
		}
		macFrameSAA->setSAAAngleIndic(angleIndication);

		macFrameSAA->setSAAValidFlag(stream.readByte());
		macFrameSAA->setSAAHopCount(stream.readByte());
		macFrameSAA->setSAACurrentSource(stream.readMacAddress());
		macFrameSAA->setSAANextAddress(stream.readMacAddress());
		macFrameSAA->setChunkLength(B(43));
		return macFrameSAA;
	}
	case HELLO: {
		const auto &macFrameHello = makeShared<HELLOFrame>();
		setCommonFields(macFrameHello, fcLength, src, dest);
		macFrameHello->setFc_type(macType);
		macFrameHello->setHELLOSrc(stream.readMacAddress());
		macFrameHello->setHELLOId(stream.readUint16Be());
		macFrameHello->setHELLOTTL(stream.readUint16Be());
		macFrameHello->setLoad(stream.readByte());
		macFrameHello->setEnergy(stream.readUint16Be());
//        macFrameHello->setSNR(stream.readUint16Be());
		macFrameHello->setChunkLength(B(24));
		return macFrameHello;
	}
	case REPLY: {
		const auto &macFrameReply = makeShared<REPLYFrame>();
		setCommonFields(macFrameReply, fcLength, src, dest);
		macFrameReply->setFc_type(macType);
		macFrameReply->setCnbCnt(stream.readByte());
		uint8_t cnbSize = stream.readByte();
		for (uint8_t index = 0; index < cnbSize; index++) {
			macFrameReply->setCnb(cnbSize - (index + 1), stream.readByte());
		}
//            macFrameReply->setHELLOSrc(stream.readMacAddress());
//            macFrameHello->setHELLOId(stream.readUint16Be());
//            macFrameHello->setHELLOTTL(stream.readUint16Be());
//            macFrameHello->setHELLO_Load(stream.readByte());
//            macFrameHello->setSNR(stream.readUint16Be());
//            macFrameHello->setChunkLength(B(26));
		return macFrameReply;
	}
	case ICR: {
		break;
	}
	case GAPSAR: {
		const auto &macFrameGAPSAR = makeShared<gapSARFrame>();
		setCommonFields(macFrameGAPSAR, fcLength, src, dest);
		macFrameGAPSAR->setFc_type(macType);
		uint8_t size = stream.readByte();
		//            nodeStat nodeStatus = nodeStat();
		nodeStat nodeStatus = macFrameGAPSAR->getSARNodeStatForUpdate();

		for (uint8_t index = 0; index < size; ++index) {
			nodeStatus.setNsStatus(size - (index + 1), stream.readByte());
		}
		//            macFrameGAPSAR->setSARNodeStat(nodeStatus);

		macFrameGAPSAR->setSARSlotRequestNum(stream.readByte());
		macFrameGAPSAR->setSARNeighNum(stream.readByte());
		macFrameGAPSAR->setSARGPSFlag(stream.readByte());

		//            absLocinfo locinfoAbs = absLocinfo();
		absLocinfo locinfoAbs = macFrameGAPSAR->getSARAbsLocationForUpdate();
		locinfoAbs.setAbsLongitude(stream.readUint16Be());
		locinfoAbs.setAbsLatitude(stream.readUint16Be());
		locinfoAbs.setAbsAltitude(stream.readUint16Be());
		//            macFrameGAPSAR->setSARAbsLocation(locinfoAbs);

		//            reLocinfo locinfoRe = reLocinfo();
		reLocinfo locinfoRe = macFrameGAPSAR->getSARReLocationForUpdate();
		locinfoRe.setReDOA(stream.readUint16Be());
		locinfoRe.setReserve(stream.readByte());
		//            macFrameGAPSAR->setSARReLocation(locinfoRe);

		macFrameGAPSAR->setFireCtrlSignal(stream.readByte());
		macFrameGAPSAR->setChunkLength(B(16));
		return macFrameGAPSAR;
	}
	case GAPSAA: {
		const auto &macFrameGAPSAA = makeShared<gapSAAFrame>();
		setCommonFields(macFrameGAPSAA, fcLength, src, dest);
		macFrameGAPSAA->setFc_type(macType);
		uint8_t nodeAssignedSize = stream.readByte();
		nodeAssignedStat naStatus = nodeAssignedStat();
		for (uint8_t index = 0; index < nodeAssignedSize; ++index) {
			naStatus.setNaStatus(nodeAssignedSize - (index + 1), stream.readByte());
		}
		macFrameGAPSAA->setSAANaStatus(naStatus);

		uint8_t nodeOrderSize = stream.readByte();
		nodeOrderStat noStatus = nodeOrderStat();
		for (uint8_t index = 0; index < nodeOrderSize; ++index) {
			noStatus.setNoStatus(nodeOrderSize - (index + 1), stream.readByte());
		}
		macFrameGAPSAA->setSAANoStatus(noStatus);

		uint8_t angleIndicSize = stream.readByte();
		angleIndic angleIndication = angleIndic();
		for (uint8_t index = 0; index < angleIndicSize; ++index) {
			angleIndication.setAngleIndication(angleIndicSize - (index + 1), stream.readByte());
		}
		macFrameGAPSAA->setSAAAngleIndic(angleIndication);

		macFrameGAPSAA->setSAAValidFlag(stream.readByte());
		macFrameGAPSAA->setSAAHopCount(stream.readByte());
		macFrameGAPSAA->setSAACurrentSource(stream.readMacAddress());
		macFrameGAPSAA->setSAANextAddress(stream.readMacAddress());
		macFrameGAPSAA->setChunkLength(B(16));
		return macFrameGAPSAA;
	}
	case TC: {
		const auto &macFrameTC = makeShared<TCFrame>();
		setCommonFields(macFrameTC, fcLength, src, dest);
		macFrameTC->setFc_type(macType);
//        macFrameTC->setTC_Seq(stream.readByte());
		uint8_t tcbSize = stream.readByte();
		for (uint8_t index = 0; index < tcbSize; index++) {
			TC_Block tcb = macFrameTC->getTCBForUpdate(tcbSize - (index + 1));
			tcb.setTCBlock_Seq(stream.readUint16Be());
			tcb.setOriginal_ID(stream.readByte());
			tcb.setNb_Cnt(stream.readByte());
			uint8_t nbSize = stream.readByte();
			for (uint8_t innerIt = 0; innerIt < nbSize; innerIt++) {
				TC_NB nBlock = tcb.getNB_BLForUpdate(nbSize - (innerIt + 1));
				nBlock.setNb_ID(stream.readByte());
				nBlock.setNB_Load(stream.readByte());
				nBlock.setCreateTime(stream.readByte());
				nBlock.setIsValid(stream.readByte());
				nBlock.setSNR(stream.readUint16Be());
				nBlock.setTC_Seq(stream.readUint16Be());
				nBlock.setEnergy(stream.readUint16Be());
			}
		}
		macFrameTC->setChunkLength(B(91));

		return macFrameTC;
	}
	case M_ADV: {
		const auto &macFrameMAdv = makeShared<mAdvFrame>();
		uint8_t mAdvContentSize = stream.readByte();
		setCommonFields(macFrameMAdv, fcLength, src, dest);
		macFrameMAdv->setFc_type(macType);
		// 要初始化包长
		macFrameMAdv->setContentSize(mAdvContentSize);
		macFrameMAdv->setCH_ID(stream.readByte());
		for (uint8_t index = 0; index < mAdvContentSize; index++) {
			mAdvClause mClause = macFrameMAdv->getMAdvContentForUpdate(mAdvContentSize - (index + 1));
			mClause.setDist(stream.readUint16Be());
		}
		macFrameMAdv->setChunkLength(B(217));
		std::cout << "MADV end" << endl;

		return macFrameMAdv;
	}
	case M_IN_ADV: {
		const auto &macFrameMInAdv = makeShared<mInAdvFrame>();
		setCommonFields(macFrameMInAdv, fcLength, src, dest);
		macFrameMInAdv->setFc_type(macType);
		macFrameMInAdv->setCurrNodeId(stream.readByte());
		uint8_t distSize = stream.readByte();
		for (uint8_t index = 0; index < distSize; index++) {
			macFrameMInAdv->setDist(distSize - (index + 1), stream.readUint16Be());
		}
		macFrameMInAdv->setInspace(stream.readByte());

		macFrameMInAdv->setChunkLength(B(218));

		return macFrameMInAdv;
	}
	case M_JOIN: {
		const auto &macFrameMJoin = makeShared<mJoinFrame>();
		setCommonFields(macFrameMJoin, fcLength, src, dest);
		macFrameMJoin->setFc_type(macType);
		macFrameMJoin->setNodeId(stream.readByte());
		macFrameMJoin->setDist(stream.readUint16Be());
		macFrameMJoin->setChunkLength(B(18));

		return macFrameMJoin;

	}
	case M_FOR_RELAY: {
		std::cout << "M_FOR_RELAY" << endl;
		const auto &macFrameForRelay = makeShared<mForRelayFrame>();
		setCommonFields(macFrameForRelay, fcLength, src, dest);
		macFrameForRelay->setFc_type(macType);
		macFrameForRelay->setNodeId(stream.readByte());
		macFrameForRelay->setDist(stream.readUint16Be());
		macFrameForRelay->setChunkLength(B(18));

		return macFrameForRelay;
	}
	case M_RELAY: {
		const auto &macFrameMRelay = makeShared<mRelayFrame>();
		setCommonFields(macFrameMRelay, fcLength, src, dest);
		macFrameMRelay->setFc_type(macType);
		macFrameMRelay->setNodeId(stream.readByte());
		macFrameMRelay->setDist(stream.readUint16Be());
		uint8_t relayIdSize = stream.readByte();
		for (uint8_t index = 0; index < relayIdSize; index++) {
			macFrameMRelay->setForRelayId(relayIdSize - (index + 1), stream.readByte());
		}
		uint8_t relayDistSize = stream.readByte();
		for (uint8_t index = 0; index < relayDistSize; index++) {
			macFrameMRelay->setForRelayDist(relayDistSize - (index + 1), stream.readUint16Be());
		}
		macFrameMRelay->setChunkLength(B(320));

		return macFrameMRelay;
	}
	case M_RREPLY: {
		const auto &macFrameRReply = makeShared<mRReplyFrame>();
		setCommonFields(macFrameRReply, fcLength, src, dest);
		macFrameRReply->setFc_type(macType);
		macFrameRReply->setClusterId(stream.readByte());
		uint8_t replyContentSize = stream.readByte();
		for (uint8_t index = 0; index < replyContentSize; index++) {
			mRReplyClause mClause = macFrameRReply->getReplyContentForUpdate(replyContentSize - (index + 1));
			mClause.setRid(stream.readByte());
			mClause.setFrid(stream.readByte());
		}
		macFrameRReply->setFrequency(stream.readByte());
		macFrameRReply->setChunkLength(B(31));

		return macFrameRReply;
	}
	case M_SCHEDULE: {
		const auto &macFrameSchedule = makeShared<mScheduleFrame>();
		setCommonFields(macFrameSchedule, fcLength, src, dest);
		macFrameSchedule->setFc_type(macType);
		macFrameSchedule->setCH_ID(stream.readByte());
		macFrameSchedule->setRC_ID(stream.readByte());
		macFrameSchedule->setInspace(stream.readByte());
		uint8_t destIdSize = stream.readByte();
		for (uint8_t index = 0; index < destIdSize; index++) {
			macFrameSchedule->setDestIds(destIdSize - (index + 1), stream.readByte());
		}
		macFrameSchedule->setFrequency(stream.readByte());
		macFrameSchedule->setChunkLength(B(26));

		return macFrameSchedule;

	}
	case M_ADV_D: {
		const auto &macFrameMAdvDirected = makeShared<mAdvertisementDirected>();
		setCommonFields(macFrameMAdvDirected, fcLength, src, dest);
		macFrameMAdvDirected->setFc_type(macType);
		macFrameMAdvDirected->setState(stream.readByte());
		macFrameMAdvDirected->setNodeId(stream.readByte());
		macFrameMAdvDirected->setInspace(stream.readByte());
		macFrameMAdvDirected->setFrequency(stream.readByte());

		macFrameMAdvDirected->setChunkLength(B(19));
		return macFrameMAdvDirected;
	}
	case M_JOIN_D: {
		const auto &macFrameMJoinDirected = makeShared<mJoinDirected>();
		setCommonFields(macFrameMJoinDirected, fcLength, src, dest);
		macFrameMJoinDirected->setFc_type(macType);
		macFrameMJoinDirected->setState(stream.readByte());
		macFrameMJoinDirected->setNodeId(stream.readByte());
		macFrameMJoinDirected->setAzimuth(stream.readByte());

		macFrameMJoinDirected->setChunkLength(B(18));
		return macFrameMJoinDirected;
	}
	case M_SCHEDULE_D: {
		const auto &macFrameMScheduleDirected = makeShared<mScheduleDirected>();
		setCommonFields(macFrameMScheduleDirected, fcLength, src, dest);
		macFrameMScheduleDirected->setFc_type(macType);
		macFrameMScheduleDirected->setState(stream.readByte());
		macFrameMScheduleDirected->setCHId(stream.readByte());
		macFrameMScheduleDirected->setInspace(stream.readByte());
		macFrameMScheduleDirected->setFrequency(stream.readByte());

		macFrameMScheduleDirected->setChunkLength(B(19));
		return macFrameMScheduleDirected;
	}
	case M_IN_ADV_D: {
		const auto &macFrameMInAdvDirected = makeShared<mInAdvDirected>();
		setCommonFields(macFrameMInAdvDirected, fcLength, src, dest);
		macFrameMInAdvDirected->setFc_type(macType);
		macFrameMInAdvDirected->setState(stream.readByte());
		macFrameMInAdvDirected->setNodeId(stream.readByte());
		macFrameMInAdvDirected->setCHId(stream.readByte());
		macFrameMInAdvDirected->setInspace(stream.readByte());
		macFrameMInAdvDirected->setFrequency(stream.readByte());

		macFrameMInAdvDirected->setChunkLength(B(20));
		return macFrameMInAdvDirected;
	}
	case M_FOR_RELAY_D: {
		const auto &macFrameMForRelayDirected = makeShared<mForRelayDirected>();
		setCommonFields(macFrameMForRelayDirected, fcLength, src, dest);
		macFrameMForRelayDirected->setFc_type(macType);
		macFrameMForRelayDirected->setState(stream.readByte());
		macFrameMForRelayDirected->setNodeId(stream.readByte());
		macFrameMForRelayDirected->setAzimuth(stream.readByte());

		macFrameMForRelayDirected->setChunkLength(B(18));
		return macFrameMForRelayDirected;
	}
	case M_RELAY_D: {
		const auto &macFrameMRelayDirected = makeShared<mRelayDirected>();
		setCommonFields(macFrameMRelayDirected, fcLength, src, dest);
		macFrameMRelayDirected->setFc_type(macType);
		macFrameMRelayDirected->setState(stream.readByte());
		macFrameMRelayDirected->setNodeId(stream.readByte());
		macFrameMRelayDirected->setForrelayid(stream.readByte());

		macFrameMRelayDirected->setChunkLength(B(18));
		return macFrameMRelayDirected;
	}
	case M_RREPLY_D: {
		const auto &macFrameMRReplyDirected = makeShared<mRReplyDirected>();
		setCommonFields(macFrameMRReplyDirected, fcLength, src, dest);
		macFrameMRReplyDirected->setFc_type(macType);
		macFrameMRReplyDirected->setState(stream.readByte());
		macFrameMRReplyDirected->setNodeId(stream.readByte());
		macFrameMRReplyDirected->setFrid(stream.readByte());
		macFrameMRReplyDirected->setInspace(stream.readByte());
		macFrameMRReplyDirected->setFrequency(stream.readByte());

		macFrameMRReplyDirected->setChunkLength(B(20));
		return macFrameMRReplyDirected;

	}
		//旁瓣组网数据包的解序列化
	case M_ADV_S: {
		const auto &macFrameMAdvSidelobe = makeShared<mAdvertisementSidelobe>();
		setCommonFields(macFrameMAdvSidelobe, fcLength, src, dest);
		macFrameMAdvSidelobe->setFc_type(macType);
		macFrameMAdvSidelobe->setState(stream.readByte());
		macFrameMAdvSidelobe->setNodeId(stream.readByte());
		macFrameMAdvSidelobe->setInspace(stream.readByte());
		macFrameMAdvSidelobe->setFrequency(stream.readByte());

		macFrameMAdvSidelobe->setChunkLength(B(19));
		return macFrameMAdvSidelobe;
	}
	case M_JOIN_S: {
		const auto &macFrameMJoinSidelobe = makeShared<mJoinSidelobe>();
		setCommonFields(macFrameMJoinSidelobe, fcLength, src, dest);
		macFrameMJoinSidelobe->setFc_type(macType);
		macFrameMJoinSidelobe->setState(stream.readByte());
		macFrameMJoinSidelobe->setNodeId(stream.readByte());
		macFrameMJoinSidelobe->setAzimuth(stream.readByte());

		macFrameMJoinSidelobe->setChunkLength(B(18));
		return macFrameMJoinSidelobe;
	}
	case M_SCHEDULE_S: {
		const auto &macFrameMScheduleSidelobe = makeShared<mScheduleSidelobe>();
		setCommonFields(macFrameMScheduleSidelobe, fcLength, src, dest);
		macFrameMScheduleSidelobe->setFc_type(macType);
		macFrameMScheduleSidelobe->setState(stream.readByte());
		macFrameMScheduleSidelobe->setCHId(stream.readByte());
		macFrameMScheduleSidelobe->setInspace(stream.readByte());
		macFrameMScheduleSidelobe->setFrequency(stream.readByte());

		macFrameMScheduleSidelobe->setChunkLength(B(19));
		return macFrameMScheduleSidelobe;
	}
	case M_IN_ADV_S: {
		const auto &macFrameMInAdvSidelobe = makeShared<mInAdvSidelobe>();
		setCommonFields(macFrameMInAdvSidelobe, fcLength, src, dest);
		macFrameMInAdvSidelobe->setFc_type(macType);
		macFrameMInAdvSidelobe->setState(stream.readByte());
		macFrameMInAdvSidelobe->setNodeId(stream.readByte());
		macFrameMInAdvSidelobe->setCHId(stream.readByte());
		macFrameMInAdvSidelobe->setInspace(stream.readByte());
		macFrameMInAdvSidelobe->setFrequency(stream.readByte());

		macFrameMInAdvSidelobe->setChunkLength(B(20));
		return macFrameMInAdvSidelobe;
	}
	case M_FOR_RELAY_S: {
		const auto &macFrameMForRelaySidelobe = makeShared<mForRelaySidelobe>();
		setCommonFields(macFrameMForRelaySidelobe, fcLength, src, dest);
		macFrameMForRelaySidelobe->setFc_type(macType);
		macFrameMForRelaySidelobe->setState(stream.readByte());
		macFrameMForRelaySidelobe->setNodeId(stream.readByte());
		macFrameMForRelaySidelobe->setAzimuth(stream.readByte());

		macFrameMForRelaySidelobe->setChunkLength(B(18));
		return macFrameMForRelaySidelobe;
	}
	case M_RELAY_S: {
		const auto &macFrameMRelaySidelobe = makeShared<mRelaySidelobe>();
		setCommonFields(macFrameMRelaySidelobe, fcLength, src, dest);
		macFrameMRelaySidelobe->setFc_type(macType);
		macFrameMRelaySidelobe->setState(stream.readByte());
		macFrameMRelaySidelobe->setNodeId(stream.readByte());
		macFrameMRelaySidelobe->setForrelaynum(stream.readByte());

		macFrameMRelaySidelobe->setChunkLength(B(18));
		return macFrameMRelaySidelobe;
	}
	case M_RREPLY_S: {
		const auto &macFrameMRReplySidelobe = makeShared<mRReplySidelobe>();
		setCommonFields(macFrameMRReplySidelobe, fcLength, src, dest);
		macFrameMRReplySidelobe->setFc_type(macType);
		macFrameMRReplySidelobe->setState(stream.readByte());
		macFrameMRReplySidelobe->setNodeId(stream.readByte());
		macFrameMRReplySidelobe->setInnum(stream.readByte());
		macFrameMRReplySidelobe->setInspace(stream.readByte());
		macFrameMRReplySidelobe->setFrequency(stream.readByte());

		macFrameMRReplySidelobe->setChunkLength(B(20));
		return macFrameMRReplySidelobe;

	}
	case CN: {
		const auto &macFrameCN = makeShared<CNFrame>();
		setCommonFields(macFrameCN, fcLength, src, dest);
		macFrameCN->setFc_type(macType);
		macFrameCN->setCN_Seq(stream.readByte());
		uint8_t cnBlockSize = stream.readByte();
		for (uint8_t index = 0; index < cnBlockSize; index++) {
			CN_Block cnBlock = macFrameCN->getCNBForUpdate(cnBlockSize - (index + 1));
			cnBlock.setChId(stream.readByte());
			cnBlock.setVirtualId(stream.readByte());
			cnBlock.setRealId(stream.readByte());
			cnBlock.setCNB_Seq(stream.readByte());
		}
		macFrameCN->setChunkLength(B(977));

		return macFrameCN;
	}
	case ICH: {
		const auto &macFrameICH = makeShared<ICHFrame>();
		setCommonFields(macFrameICH, fcLength, src, dest);
		macFrameICH->setFc_type(macType);
		uint8_t ichBlockSize = stream.readByte();
		for (uint8_t index = 0; index < ichBlockSize; index++) {
			ICH_Block ichBlock = macFrameICH->getICHBForUpdate(ichBlockSize - (index + 1));
			ichBlock.setOriginal_ID(stream.readByte());
			ichBlock.setICHBlock_Seq(stream.readUint16Be());
			ichBlock.setNb_Cnt(stream.readByte());
			uint8_t blockSize = stream.readByte();
			for (uint8_t innerIndex = 0; innerIndex < blockSize; innerIndex++) {
				ICH_NB ichNB = macFrameICH->getICHBForUpdate(ichBlockSize - (index + 1)).getNB_BLForUpdate(blockSize - (innerIndex + 1));
				ichNB.setNB_Id(stream.readByte());
				ichNB.setNB_Load(stream.readByte());
				ichNB.setCreateTime(stream.readByte());
				ichNB.setIsValid(stream.readByte());
				ichNB.setSIR(stream.readUint16Be());
				ichNB.setEnergy(stream.readUint16Be());
			}

		}
		macFrameICH->setChunkLength(B(2127));

		return macFrameICH;
	}
	case FRE: {
		const auto &macFrameFre = makeShared<FREFrame>();
		setCommonFields(macFrameFre, fcLength, src, dest);
		macFrameFre->setFc_type(macType);
		macFrameFre->setFRE_Cnt(stream.readByte());
		uint8_t freBlockSize = stream.readByte();
		for (uint8_t index = 0; index < freBlockSize; index++) {
			FRE_Block freBlock = macFrameFre->getFREBForUpdate(freBlockSize - (index + 1));
			freBlock.setNode_Id(stream.readByte());
			uint8_t freSize = stream.readByte();
			for (uint8_t innerIt = 0; innerIt < freSize; innerIt++) {
				freBlock.setFrequency(freSize - (innerIt + 1), stream.readByte());
			}
		}
		macFrameFre->setChunkLength(B(40));

		return macFrameFre;
	}
	case INTERFERE: {
		const auto &macFrameInterfere = makeShared<InterfereFrame>();
		setCommonFields(macFrameInterfere, fcLength, src, dest);
		macFrameInterfere->setFc_type(macType);
		macFrameInterfere->setSrcNodeId(stream.readByte());
		macFrameInterfere->setChunkLength(B(16));
		return macFrameInterfere;
	}
	}
}

}

