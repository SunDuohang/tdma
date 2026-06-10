/*
 * TdmaMacFrameSerializer.h
 *
 *  Created on: 2021Äê10ÔÂ30ÈÕ
 *      Author: 45423
 */

#ifndef MAC_TDMAMACFRAMESERIALIZER_H_
#define MAC_TDMAMACFRAMESERIALIZER_H_

#include "inet/common/INETDefs.h"
#include "inet/common/packet/serializer/FieldsChunkSerializer.h"

namespace inet{
/**
 * Converts between MacFrame and binary (network byte order) MacFrame.
 */
class TdmaMacFrameSerializer : public FieldsChunkSerializer
{
    protected:
        virtual void serialize(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
        virtual const Ptr<Chunk> deserialize(MemoryInputStream& stream) const override;
        // Helper function to write common frame header fields during serialization
        template<typename T>
        void writeCommonFields(MemoryOutputStream& stream, const Ptr<const T>& frame) const {
            stream.writeUint16Be(frame->getFcLength());
            stream.writeByte(frame->getFc_type());
            stream.writeMacAddress(frame->getSrc());
            stream.writeMacAddress(frame->getDest());
        }


        // Helper function to set common frame fields
        template<typename T>
        void setCommonFields(const Ptr<T>& frame, uint16_t fcLength, MacAddress src, MacAddress dest) const {
            frame->setFcLength(fcLength);
            frame->setSrc(src);
            frame->setDest(dest);
        }
    public:
        TdmaMacFrameSerializer(): FieldsChunkSerializer() {}
};

}



#endif /* MAC_TDMAMACFRAMESERIALIZER_H_ */
