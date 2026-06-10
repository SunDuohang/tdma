/*
 * MyUdpApp.h
 *
 *  Created on: 2021Äê10ÔÂ23ÈÕ
 *      Author: 45423
 */

#ifndef APP_MYUDPAPP_H_
#define APP_MYUDPAPP_H_

#include "inet/applications/udpapp/UdpBasicApp.h"
#include "inet/applications/udpapp/UdpBasicApp.cc"

using namespace inet;
using namespace std;


class MyUdpApp : public UdpBasicApp{

    protected:
        /** indicates final destId*/
        int destIndex = 0;

        /** used as destAddrPointer*/
        int destAddrPointer = -1;

        virtual L3Address chooseDestAddr() override;

        int getDestAddrId();

        /** used for guaranteeing destId is valid */
        int checkDestId(int destId);

        /** recording destIds in sequence */
        vector<int> destAddrs = {0,1,1,2,2};

};



#endif /* APP_MYUDPAPP_H_ */
