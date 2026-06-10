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

//import inet.physicallayer.ieee802154.packetlevel.Ieee802154NarrowbandRadioMedium;
//3.22
import inet.visualizer.integrated.IntegratedVisualizer;

package tdma.simulations;

///////////////////////////////////////////////////////   
//package inet.examples.ospfv3.small;

//import inet.node.ospfv3.Ospfv3Router;
//import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
//import inet.networklayer.configurator.ipv6.Ipv6FlatNetworkConfigurator;
//import inet.common.misc.ThruputMeteringChannel;
//import inet.node.ethernet.EtherSwitch;
//import inet.node.inet.StandardHost;
///////////////////////////////////////////////////////   

//
// TODO auto-generated type
//
network Network1
{
    parameters:
        int numNodes = default(0);
        @display("bgb=5310.29,5198.6016");

    ///////////////////////////////////////////////////////        
//    types:
//        channel Channel extends ThruputMeteringChannel
//        {
//            delay = 0.1us;
//            datarate = 100Mbps;
//            thruputDisplayFormat = "#N";
//        }
///////////////////////////////////////////////////////          

    submodules:
///////////////////////////////////////////////////////  
//        configurator: Ipv4NetworkConfigurator {
//            parameters:
//                config = xml("<config>"+
//                            "<interface among='Router1 Router2 Router3 Router4' address='192.168.1.x' netmask='255.255.255.0' />"+
//							"<interface among='Router1 Host1' address='172.16.10.x' netmask='255.255.255.0' />"+
//							"<interface among='Router2 Host2' address='172.16.20.x' netmask='255.255.255.0' />"+
//							"<interface among='Router3 Host3' address='172.16.30.x' netmask='255.255.255.0' />"+
//							"<interface among='Router4 Host4' address='172.16.40.x' netmask='255.255.255.0' />"+
//                            "</config>");
//                @display("p=211,62");
//        }
//        Router1: Ospfv3Router {
//            parameters:
//                @display("p=1113.228,884.34;is=s");
//            gates:
//                ethg[2];
//        }
//        Router2: Ospfv3Router {
//            parameters:
//                @display("p=4161.6,520.2;is=s");
//            gates:
//                ethg[2];
//        }
//        nodcs2: EtherSwitch {
//            // @display("p=2564.9539,2093.557;is=s");
//            @display("p=2564.9539,2093.557;i=misc/j20s1_s,yellow;is=s");
//        }
//        Router4: Ospfv3Router {
//            @display("p=4161.6,3256.452;is=s");
//            gates:
//                ethg[2];
//        }
//        Router3: Ospfv3Router {
//            @display("p=686.664,3849.48;is=s");
//            gates:
//                ethg[2];
//        }
//        Host1: StandardHost {
//            @display("p=572.22,759.492;is=s");
//            gates:
//                ethg[1];
//        }
//        Host2: StandardHost {
//            @display("p=4671.396,520.2;is=s");
//            gates:
//                ethg[1];
//        }
//        Host4: StandardHost {
//            @display("p=4775.436,3370.896;is=s");
//            gates:
//                ethg[1];
//        }
//        Host3: StandardHost {
//            @display("p=239.292,3943.116;is=s");
//            gates:
//                ethg[1];
//        }
///////////////////////////////////////////////////////  


        //波束可视化3.22
        visualizer1: IntegratedVisualizer {
            @visualizer;
            @display("p=48,117;is=s");
        }
//        nodes[numNodes]: AdhocHost{
//            parameters:
//                  @display("p=300,400;i=misc/node,black;is=vs;");
//        }

        nodes0: AdhocHost {
            parameters:
                //                @display("p=975.1446,979.7661;");
                @display("p=2330.496,1123.632;i=misc/j20s1_s,red;is=s");
        }
        nodes1: AdhocHost {
            parameters:
                //                @display("p=2107.4214,1113.7908;");
                @display("p=2330.496,2392.92;i=misc/j20s1_s,green;is=s");
        }
        nodes2: AdhocHost {
            parameters:
                //                @display("p=1502,1497.3784;");
                @display("p=2330.496,1113.228;i=misc/j20s1_s,yellow;is=s");
        }
        nodes3: AdhocHost {
            parameters:
                //                @display("p=785.6615,1936.4246;");
                @display("p=2330.496,2954.736;i=misc/j20s1_s,blue;is=s");
        }
        nodes4: AdhocHost {
            parameters:
                //                @display("p=2176.7446,1867.1014;");
                @display("p=2330.496,4328.064;i=misc/j20s1_s,magenta;is=s");
        }



        scheduler: TdmaScheduler {
            parameters:
                @display("p=48,181;is=s");
        }
        //        visualizer: <default("IntegratedCanvasVisualizer")> like IIntegratedVisualizer if hasVisualizer() {
        //        	parameters:
        //        	    @visualizer;
        //                @display("p=100,300;i=misc/node,black;is=vs;");
        //        } 
        visualizer: IntegratedMultiVisualizer {
            parameters:
                @visualizer;
                @display("p=48,117;is=s");
        }
        configurator: Ipv4NetworkConfigurator {
            parameters:
                @display("p=48,22;is=s");
        }
        //        radioMedium: UnitDiskRadioMedium {
        //            parameters:
        //                @display("p=47,69;is=s");
        //        }
        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=47,69;i=misc/node,black;is=vs;");
        }
//        radioMedium: Ieee802154NarrowbandRadioMedium {
//            parameters:
//                @display("p=47,69;i=misc/node,black;is=vs;");
//        }
        //show boundary
//        nodes200: AdhocHost {
//            parameters:
//                @display("p=1000,1000;i=misc/node,black;is=vs;");
//        }
//        nodes201: AdhocHost {
//            parameters:
//                @display("p=2000,1000;i=misc/node,black;is=vs;");
//        }
//        nodes202: AdhocHost {
//            parameters:
//                @display("p=3000,1000;i=misc/node,black;is=vs;");
//        }
//        //                nodes203: AdhocHost {
//        //                    parameters:
//        //                        @display("p=4000,1000;i=misc/node,black;is=vs;");
//        //                }
//        nodes204: AdhocHost {
//            parameters:
//                @display("p=1000,2000;i=misc/node,black;is=vs;");
//        }
//        nodes205: AdhocHost {
//            parameters:
//                @display("p=2000,2000;i=misc/node,black;is=vs;");
//        }
//        nodes206: AdhocHost {
//            parameters:
//                @display("p=3000,2000;i=misc/node,black;is=vs;");
//        }
////                nodes207: AdhocHost {
////                    parameters:
////                        @display("p=4000,2000;i=misc/node,black;is=vs;");
////                }




        nodes5: AdhocHost {
            parameters:
                @display("p=1633.428,686.664;i=misc/j20s1_s;is=s");
        }
        nodes6: AdhocHost {
            parameters:
                @display("p=2330.496,291.312;i=misc/j20s1_s;is=s"); // p=925.956,946.764
        }
        nodes7: AdhocHost {
            parameters:
                @display("p=1633.428,686.664;i=misc/j20s1_s;is=s"); // p=1165.248,1789.488 p=1019.592,1581.408 p=913.81665,1573.7954
        }
        nodes8: AdhocHost {
            parameters:
                @display("p=2330.496,291.312;i=misc/j20s1_s;is=s");
        }
        nodes9: AdhocHost {
            parameters:
                @display("p=2985.948,686.664;i=misc/j20s1_s;is=s"); // p=1945.548,1029.996
        }





        nodes10: AdhocHost {
            parameters:
                @display("p=3110.796,2028.78;i=misc/j20s1_s;is=s");
        }
        nodes11: AdhocHost {
            parameters:
                @display("p=3110.796,2028.78;i=misc/j20s1_s;is=s");
        }





        nodes12: AdhocHost {
            parameters:
                @display("p=2330.496,1727.064;i=misc/j20s1_s;is=s");
        }
        nodes13: AdhocHost {
            parameters:
                @display("p=1633.428,2028.78;i=misc/j20s1_s;is=s");
        }
        nodes14: AdhocHost {
            parameters:
                @display("p=1633.428,2028.78;i=misc/j20s1_s;is=s");
        }





        nodes15: AdhocHost {
            parameters:
                @display("p=1633.428,3454.128;i=misc/j20s1_s;is=s");
        }
        nodes16: AdhocHost {
            parameters:
                @display("p=2330.496,4983.516;i=misc/j20s1_s;is=s");
        }
        nodes17: AdhocHost {
            parameters:
                @display("p=2985.948,4525.74;i=misc/j20s1_s;is=s");
        }
        //        3.29
        nodes18: AdhocHost {
            parameters:
                @display("p=2985.948,3370.896;i=misc/j20s1_s;is=s");  //p=1945.548,3256.452;p=1113.228,3256.452 p=720.89984,3259.2795
        }
        nodes19: AdhocHost {
            parameters:
                @display("p=2330.496,3755.844;i=misc/j20s1_s;is=s"); // p=769.896,3974.328 p=913.81665,2599.3008
        }





        nodes20: AdhocHost {
            parameters:
                @display("p=1633.428,3454.128;i=misc/j20s1_s;is=s");
        }
        nodes21: AdhocHost {
            parameters:
                @display("p=1633.428,4525.74;i=misc/j20s1_s;is=s");
        }
        nodes22: AdhocHost {
            parameters:
                @display("p=2985.948,4525.74;i=misc/j20s1_s;is=s");
        }
        nodes23: AdhocHost {
            parameters:
                @display("p=2985.948,3370.896;i=misc/j20s1_s;is=s"); // p=4442.508,3672.612 p=4162.943,3381.1216
        }
                //节点24、25为干扰节点
        nodes24: AdhocHost {
            parameters:
                @display("p=4036.752,5254.02;i=block/cogwheel;is=s");
        }
        nodes25: AdhocHost {
            parameters:
                @display("p=4036.752,5254.02;i=block/cogwheel;is=s");
        }
///////////////////////////////////////////////////////  
//    connections:
//        Router1.ethg[0] <--> Channel <--> nodcs2.ethg++;
//        Router2.ethg[0] <--> Channel <--> nodcs2.ethg++;
//        Router3.ethg[0] <--> Channel <--> nodcs2.ethg++;
//        Router4.ethg[0] <--> Channel <--> nodcs2.ethg++;
//
//        Router1.ethg[1] <--> Channel <--> Host1.ethg[0];
//        Router2.ethg[1] <--> Channel <--> Host2.ethg[0];
//        Router3.ethg[1] <--> Channel <--> Host3.ethg[0];
//        Router4.ethg[1] <--> Channel <--> Host4.ethg[0];
///////////////////////////////////////////////////////  

}
