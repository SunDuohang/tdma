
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
network NetworkTest8
{
    parameters:
        int numNodes = default(0);
        @display("bgb=5310.29,5198.6016");
    submodules:
        //²¨Êø¿ÉÊӻ¯3
        visualizer1: IntegratedVisualizer {
            @visualizer;
            @display("p=48,117;is=s");
        }
        //µ÷¶ÈÆ÷ģ
        scheduler: TdmaScheduler {
            parameters:
                @display("p=48,181;is=s");
        }
        //¿ÉÊӻ¯ģ
        visualizer: IntegratedMultiVisualizer {
            parameters:
                @visualizer;
                @display("p=48,117;is=s");
        }
        configurator: Ipv4NetworkConfigurator {
            parameters:
                @display("p=48,22;is=s");
        }
        //ÎïÀí²ã½éÖ
        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=47,69;i=misc/node,black;is=vs;");
        }

        //½ڵã0-4ΪĬÈϴØͷ
        nodes0: AdhocHost {
            parameters:
                //                @display("p=975.1446,979.7661;");
                @display("p=2413.728,2538.576;i=misc/j20s1_s;is=s");
        }



        nodes1: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes2: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes3: AdhocHost {
            parameters:
                @display("p=2413.728,3308.472;i=misc/j20s1_s;is=s");
        }
        nodes4: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes5: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes6: AdhocHost {
            parameters:
                @display("p=2413.728,1446.156;i=misc/j20s1_s;is=s"); // p=925.956,946.764
        }
        nodes7: AdhocHost {
            parameters:
                @display("p=1477.368,1997.568;i=misc/j20s1_s;is=s"); // p=1165.248,1789.488 p=1019.592,1581.408 p=913.81665,1573.7954
        }

        nodes8: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes9: AdhocHost {
            parameters:
                @display("p=3360.492,1997.568;i=misc/j20s1_s;is=s"); // p=1945.548,1029.996
        }
        nodes10: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes11: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes12: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes13: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes14: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes15: AdhocHost {
            parameters:
                @display("p=1477.368,3714.228;i=misc/j20s1_s;is=s");
        }
        nodes16: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes17: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes18: AdhocHost {
            parameters:
                @display("p=3360.492,3714.228;i=misc/j20s1_s;is=s");
        }
        nodes19: AdhocHost {
            parameters:
                @display("p=2413.728,4494.528;i=misc/j20s1_s;is=s");
        }
        nodes20: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes21: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes22: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes23: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
                nodes24: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
        nodes25: AdhocHost {
            parameters:
                @display("p=41.616,114.444;i=misc/node,black;is=vs");
        }
}
