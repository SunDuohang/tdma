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
import tdma.distribution.Distribution;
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

module node extends AdhocHost	
{
    parameters:
        int nodeId;				// 节点ID
        int initX = default(0);	
        int initY = default(0);
}
network VariableNetwork
{
    parameters:
        int nodeNum = default(102);	//26
        int hop = default(2);
//        @display("bgb=8310.29,8198.6016");
        @display("bgb=25000,15000");
    submodules:
        visualizer1: IntegratedVisualizer {
            @visualizer;
            @display("p=48,117;is=s");
        }

        scheduler: TdmaScheduler {
            parameters:
                @display("p=48,181;is=s");
        }

        visualizer: IntegratedMultiVisualizer {
            parameters:
                @visualizer;
                @display("p=116,116;is=s");
        }

        configurator: Ipv4NetworkConfigurator {
            parameters:
                @display("p=48,22;is=s");
        }

        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=47,69;i=misc/node,black;is=vs;");
        }

        nodes[nodeNum]: node {
            parameters:
                @display("i=misc/j20s1_s;is=s");
                nodeId = index;
        }

        distribution: Distribution {
            parameters:
                distributionMode = default(0);
                @display("p=116,22;is=s");
        }
}
