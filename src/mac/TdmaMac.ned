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

import inet.linklayer.acking.AckingMac;

package tdma.mac;

//
// TODO auto-generated type
//
module TdmaMac extends AckingMac
{
    parameters:
        //5-18
        int destNodeId = default(-1);
        //4-16
        int accessMode = default(0);//0-全向，1-定向，2-旁瓣
        //4-8
        int scheduleMode;
        
        string scheduler = "^.^.^.scheduler";
        string mobility = "^.^.mobility.element[0]";
//        string mobility = "^.^.mobility";
        string basegainMode = "^.^.wlan[0].radio.antenna";
		int clusterHeadNum = default(5);

        double slotDuration @unit(s) = default(200us);
        int frameLength = default(50);
        int numRetries = default(3);
        double hopWeight = default(0.4);
        double loadWeight = default(0.0);
        double snrWeight = default(0.6);
        double energyWeight=default(0.0);
        string routingTableModule = "^.^.ipv4.routingTable";
        interfaceTableModule = default("^.^.interfaceTable");
        
        @class(TdmaMac);
         //statistic
        //统计总时延
        @signal[time](type="double");  
        @statistic[delay_time](title="timesimulation"; source="time"; record=vector; interpolationmode=none);
 		
        //统计各优先级时延
        @signal[priorDelaySignal_1](type="double");  
        @statistic[priorDelay_1](title="delaySimulation_1"; source="priorDelaySignal_1"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_2](type="double");  
        @statistic[priorDelay_2](title="delaySimulation_2"; source="priorDelaySignal_2"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_3](type="double");  
        @statistic[priorDelay_3](title="delaySimulation_3"; source="priorDelaySignal_3"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_4](type="double");  
        @statistic[priorDelay_4](title="delaySimulation_4"; source="priorDelaySignal_4"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_5](type="double");  
        @statistic[priorDelay_5](title="delaySimulation_5"; source="priorDelaySignal_5"; record=vector; interpolationmode=none);
 		
 		//扩展到9个，5-12 by xjtutzh
 		@signal[priorDelaySignal_6](type="double");  
        @statistic[priorDelay_6](title="delaySimulation_6"; source="priorDelaySignal_6"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_7](type="double");  
        @statistic[priorDelay_7](title="delaySimulation_7"; source="priorDelaySignal_7"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_8](type="double");  
        @statistic[priorDelay_8](title="delaySimulation_8"; source="priorDelaySignal_8"; record=vector; interpolationmode=none);
 		
        @signal[priorDelaySignal_9](type="double");  
        @statistic[priorDelay_9](title="delaySimulation_9"; source="priorDelaySignal_9"; record=vector; interpolationmode=none);
        
        //统计分组投递率
        @signal[pktDeliveryRatio](type="double");  
        @statistic[pktTransRatio](title="pktDeliverySimulation"; source="pktDeliveryRatio"; record=vector; interpolationmode=none);
        
        //统计各优先级投递率
        @signal[priorRatioSignal_1](type="double");  
        @statistic[priorTransRatio_1](title="priorDeliverySimulation_1"; source="priorRatioSignal_1"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_2](type="double");  
        @statistic[priorTransRatio_2](title="priorDeliverySimulation_2"; source="priorRatioSignal_2"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_3](type="double");  
        @statistic[priorTransRatio_3](title="priorDeliverySimulation_3"; source="priorRatioSignal_3"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_4](type="double");  
        @statistic[priorTransRatio_4](title="priorDeliverySimulation_4"; source="priorRatioSignal_4"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_5](type="double");  
        @statistic[priorTransRatio_5](title="priorDeliverySimulation_5"; source="priorRatioSignal_5"; record=vector; interpolationmode=none);
        
        //扩展到9个，5-12 by xjtutzh
        @signal[priorRatioSignal_6](type="double");  
        @statistic[priorTransRatio_6](title="priorDeliverySimulation_6"; source="priorRatioSignal_6"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_7](type="double");  
        @statistic[priorTransRatio_7](title="priorDeliverySimulation_7"; source="priorRatioSignal_7"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_8](type="double");  
        @statistic[priorTransRatio_8](title="priorDeliverySimulation_8"; source="priorRatioSignal_8"; record=vector; interpolationmode=none);
        
        @signal[priorRatioSignal_9](type="double");  
        @statistic[priorTransRatio_9](title="priorDeliverySimulation_9"; source="priorRatioSignal_9"; record=vector; interpolationmode=none);
        
        @signal[pktArrivalRateSignal](type="double");
        @statistic[pktArrivalRateTotal](title="pktArrivalRate"; source="pktArrivalRateSignal"; record=vector; interpolationmode=none);
}
