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
network Network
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
                @display("p=1543.3348,1715.9447;i=misc/j20s1_s,red;is=s");
        }
        nodes1: AdhocHost {
            parameters:
                //                @display("p=2107.4214,1113.7908;");
                @display("p=3241.3157,984.1103;i=misc/j20s1_s,green;is=s");
        }
        nodes2: AdhocHost {
            parameters:
                //                @display("p=1502,1497.3784;");
                @display("p=2564.9539,2093.557;i=misc/j20s1_s,yellow;is=s");
        }
        nodes3: AdhocHost {
            parameters:
                //                @display("p=785.6615,1936.4246;");
                @display("p=1543.3348,2964.8274;i=misc/j20s1_s,blue;is=s");
        }
        nodes4: AdhocHost {
            parameters:
                //                @display("p=2176.7446,1867.1014;");
                @display("p=2995.288,3046.0557;i=misc/j20s1_s,magenta;is=s");
        }
		//½ڵã5-23ΪÆÕͨ½ڵ
        nodes5: AdhocHost {
            parameters:
                @display("p=3004,1289.4092;i=misc/j20s1_s;is=s");
        }
        nodes6: AdhocHost {
            parameters:
                @display("p=1106.7335,1127.0405;i=misc/j20s1_s;is=s"); // p=925.956,946.764
        }
        nodes7: AdhocHost {
            parameters:
                @display("p=944.2772,1715.9447;i=misc/j20s1_s;is=s"); // p=1165.248,1789.488 p=1019.592,1581.408 p=913.81665,1573.7954
        }
        nodes8: AdhocHost {
            parameters:
                @display("p=3004,549.9631;i=misc/j20s1_s;is=s");
        }
        nodes9: AdhocHost {
            parameters:
                @display("p=1837.7869,1116.8871;i=misc/j20s1_s;is=s"); // p=1945.548,1029.996
        }
        nodes10: AdhocHost {
            parameters:
                @display("p=4162.943,649.8252;i=misc/j20s1_s;is=s");
        }
        nodes11: AdhocHost {
            parameters:
                @display("p=4775.436,1789.488;i=misc/j20s1_s;is=s");
        }
        nodes12: AdhocHost {
            parameters:
                @display("p=2335.3093,1797.1729;i=misc/j20s1_s;is=s");
        }
        nodes13: AdhocHost {
            parameters:
                @display("p=2330.496,2444.94;i=misc/j20s1_s;is=s");
        }
        nodes14: AdhocHost {
            parameters:
                @display("p=3828.672,1425.348;i=misc/j20s1_s;is=s");
        }
        nodes15: AdhocHost {
            parameters:
                @display("p=1391.0321,3523.271;i=misc/j20s1_s;is=s");
        }
        nodes16: AdhocHost {
            parameters:
                @display("p=3412.512,4078.368;i=misc/j20s1_s;is=s");
        }
        nodes17: AdhocHost {
            parameters:
                @display("p=4224.024,4317.66;i=misc/j20s1_s;is=s");
        }
        //        3.29
        nodes18: AdhocHost {
            parameters:
                @display("p=1113.228,3256.452;i=misc/j20s1_s;is=s");  //p=1945.548,3256.452;p=1113.228,3256.452 p=720.89984,3259.2795
        }
        nodes19: AdhocHost {
            parameters:
                @display("p=769.896,3974.328;i=misc/j20s1_s;is=s"); // p=769.896,3974.328 p=913.81665,2599.3008
        }
        nodes20: AdhocHost {
            parameters:
                @display("p=3589.38,2954.736;i=misc/j20s1_s;is=s");
        }
        nodes21: AdhocHost {
            parameters:
                @display("p=3110.796,2684.232;i=misc/j20s1_s;is=s");
        }
        nodes22: AdhocHost {
            parameters:
                @display("p=4067.964,3516.552;i=misc/j20s1_s;is=s");
        }
        nodes23: AdhocHost {
            parameters:
                @display("p=4400.892,2954.736;i=misc/j20s1_s;is=s"); // p=4442.508,3672.612 p=4162.943,3381.1216
        }
        //½ڵã24¡¢25Ϊ¸ÉÈ
        nodes24: AdhocHost {
            parameters:
                @display("p=2996.352,4078.368;i=misc/f_35omnet_s;is=s");
        }
        nodes25: AdhocHost {
            parameters:
                @display("p=2996.352,2091.204;i=misc/f_35omnet_s;is=s");
        }
}
