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
import tdma.scheduler.TdmaScheduler;
import inet.node.inet.AdhocHost;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.physicallayer.unitdisk.UnitDiskRadioMedium;
import inet.visualizer.contract.IIntegratedVisualizer;
import inet.node.inet.AdhocHost;
import inet.physicallayer.unitdisk.UnitDiskRadioMedium;
import inet.visualizer.integrated.IntegratedMultiVisualizer;
import inet.mobility.single.LinearMobility;
import inet.mobility.single.DirectionalMobility;
import inet.physicallayer.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;

//3.22
import inet.visualizer.integrated.IntegratedVisualizer;

package tdma.simulations;

//
// TODO auto-generated type
//
network NetworkTest26
{
    parameters:
        int nodeNum = 26;
        @display("bgb=5310.29,5198.6016");
    submodules:
        //波束可视化3.22
        visualizer1: IntegratedVisualizer {
            @visualizer;
            @display("p=41.616,72.828;is=s");
        }
        //调度器模块
        scheduler: TdmaScheduler {
            parameters:
                @display("p=478.584,-10.404;is=s");
        }
        //可视化模块
        visualizer: IntegratedMultiVisualizer {
            parameters:
                @visualizer;
                @display("p=1539.792,-10.404;is=s");
        }
        configurator: Ipv4NetworkConfigurator {
            parameters:
                @display("p=1258.884,-10.404;is=s");
        }
        //物理层介质
        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=863.532,72.828;i=misc/node,black;is=vs");
        }

        //节点0-4为默认簇头
        nodes0: node {
            parameters:
                //                @display("p=975.1446,979.7661;");
                @display("p=1512.8743,1340.2644;i=misc/j20s1_s,red;is=s");
                nodeId = 0;
        }
        nodes1: node {
            parameters:
                //                @display("p=2107.4214,1113.7908;");
                @display("p=3276.6707,947.41534;i=misc/j20s1_s,green;is=s");
                nodeId = 1;
        }
        nodes2: node {
            parameters:
                //                @display("p=1502,1497.3784;");
                @display("p=2564.9539,2093.557;i=misc/j20s1_s,yellow;is=s");
                nodeId = 2;
        }
        nodes3: node {
            parameters:
                //                @display("p=785.6615,1936.4246;");
                @display("p=1543.3348,2964.8274;i=misc/j20s1_s,blue;is=s");
                nodeId = 3;
        }
        nodes4: node {
            parameters:
                //                @display("p=2176.7446,1867.1014;");
                @display("p=2995.288,3046.0557;i=misc/j20s1_s,magenta;is=s");
                nodeId = 4;
        }
		//节点5-23为普通节点
        nodes5: node {
            parameters:
                @display("p=3004,1289.4092;i=misc/j20s1_s;is=s");
                nodeId = 5;
        }
        nodes6: node {
            parameters:
                @display("p=1113.228,1029.996;i=misc/j20s1_s;is=s"); // p=925.956,946.764
                nodeId = 6;
        }
        nodes7: node {
            parameters:
                @display("p=1165.248,1789.488;i=misc/j20s1_s;is=s"); // p=1165.248,1789.488 p=1019.592,1581.408 p=913.81665,1573.7954
                nodeId = 7;
        }
        nodes8: node {
            parameters:
                @display("p=3004, 549.9631;i=misc/j20s1_s;is=s");
                nodeId = 8;
        }
        nodes9: node {
            parameters:
                @display("p=1945.548,1029.996;i=misc/j20s1_s;is=s"); // p=1945.548,1029.996
                nodeId = 9;
        }
        nodes10: node {
            parameters:
                @display("p=4162.943,649.8252;i=misc/j20s1_s;is=s");
                nodeId = 10;
        }
        nodes11: node {
            parameters:
                @display("p=4775.436,1789.488;i=misc/j20s1_s;is=s");
                nodeId = 11;
        }
        nodes12: node {
            parameters:
                @display("p=2335.3093,1797.1729;i=misc/j20s1_s;is=s");
                nodeId = 12;
        }
        nodes13: node {
            parameters:
                @display("p=2330.496,2444.94;i=misc/j20s1_s;is=s");
                nodeId = 13;
        }
        nodes14: node {
            parameters:
                @display("p=3828.672,1425.348;i=misc/j20s1_s;is=s");
                nodeId = 14;
        }
        nodes15: node {
            parameters:
                @display("p=1391.0321,3523.271;i=misc/j20s1_s;is=s");
                nodeId = 15;
        }
        nodes16: node {
            parameters:
                @display("p=3269.433,3259.2795;i=misc/j20s1_s;is=s");
                nodeId = 16;
        }
        nodes17: node {
            parameters:
                @display("p=4608.972,4224.024;i=misc/j20s1_s;is=s");
                nodeId = 17;
        }
        //        3.29
        nodes18: node {
            parameters:
                @display("p=1113.228, 3256.452;i=misc/j20s1_s;is=s");  //p=1945.548,3256.452;p=1113.228,3256.452 p=720.89984,3259.2795
        		nodeId = 18;
        }
        nodes19: node {
            parameters:
                @display("p=769.896, 3974.328;i=misc/j20s1_s;is=s"); // p=769.896,3974.328 p=913.81665,2599.3008
                nodeId = 19;
        }
        nodes20: node {
            parameters:
                @display("p=3726.3413,2751.6035;i=misc/j20s1_s;is=s");
                nodeId = 20;
        }
        nodes21: node {
            parameters:
                @display("p=2751.6035,3675.5737;i=misc/j20s1_s;is=s");
                nodeId = 21;
        }
        nodes22: node {
            parameters:
                @display("p=3610.188,3516.552;i=misc/j20s1_s;is=s");
                nodeId = 22;
        }
        nodes23: node {
            parameters:
                @display("p=4162.943,3381.1216;i=misc/j20s1_s;is=s"); // p=4442.508,3672.612 p=4162.943,3381.1216
                nodeId = 23;
        }
        //节点24、25为干扰节点
        nodes24: node {
            parameters:
                @display("p=2996.352,4078.368;i=misc/f_35omnet_s;is=s");
                nodeId = 24;
        }
        nodes25: node {
            parameters:
                @display("p=2996.352,2091.204;i=misc/f_35omnet_s;is=s");
                nodeId = 25;
        }
}
