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
network NetworkTest100
{
    parameters:
        int nodeNum = 102;
        @display("bgb=8000,7000");
    //        @display("bgb=34107.19,19568.91");	
    submodules:
        visualizer1: IntegratedVisualizer {
            @visualizer;
            @display("p=48,117;is=s");
        }
        //注锟斤拷应锟斤拷锟斤拷"锟斤拷色锟斤拷锟斤拷锟斤拷模锟斤拷"
		//锟斤拷锟斤拷锟皆讹拷锟斤拷锟絋DMA锟斤拷锟斤拷锟姐法实锟斤拷; 位锟斤拷锟斤拷(48,181)
        scheduler: TdmaScheduler {
            parameters:
                @display("p=48,181;is=s");
        }
        // 锟斤拷锟缴匡拷锟接伙拷锟斤拷模
        // 锟结供锟斤拷锟斤拷通锟脚的匡拷锟接伙拷锟斤拷示
        visualizer: IntegratedMultiVisualizer {
            parameters:
                @visualizer;
                @display("p=48,117;is=s");
        }
        // 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟皆讹拷为锟斤拷锟叫节碉拷锟斤拷锟斤拷IP锟斤拷址锟斤拷路锟缴憋拷
        configurator: Ipv4NetworkConfigurator {
            parameters:
                @display("p=48,22;is=s");
        }
        //注锟斤拷应锟斤拷锟斤拷"锟斤拷锟竭碉拷锟脚碉拷锟斤拷锟斤拷"
		//使锟斤拷IEEE 802.11锟斤拷锟斤拷锟斤拷锟竭碉拷模锟斤拷锟斤拷GUI锟斤拷锟斤拷示为锟斤拷色锟节碉拷图锟斤拷
        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=47,69;i=misc/node,black;is=vs;");
        }

        nodes0: node {
            parameters:
                @display("p=1512.8743,1340.2644;i=misc/j20s1_s,red;is=s");
                nodeId = 0;
        }
        nodes1: node {
            parameters:
                @display("p=3276.6707,947.41534;i=misc/j20s1_s,green;is=s");
                nodeId = 1;
        }
        nodes2: node {
            parameters:
                @display("p=2564.9539,2093.557;i=misc/j20s1_s,yellow;is=s");
                nodeId = 2;
        }
        nodes3: node {
            parameters:
                @display("p=1543.3348,2964.8274;i=misc/j20s1_s,blue;is=s");
                nodeId = 3;
        }
        nodes4: node {
            parameters:
                @display("p=2995.288,3046.0557;i=misc/j20s1_s,magenta;is=s");
                nodeId = 4;
        }
        nodes5: node {
            parameters:
                @display("p=1653.6906,4323.5044;i=misc/j20s1_s,orange;is=s");
                nodeId = 5;
        }
        nodes6: node {
            parameters:
                @display("p=2649.8896,5369.513;i=misc/j20s1_s,cyan;is=s");
                nodeId = 6;
        }
        nodes7: node {
            parameters:
                @display("p=3536.5068,4323.5044;i=misc/j20s1_s,gold;is=s");
                nodeId = 7;
        }
        nodes8: node {
            parameters:
                @display("p=4717.003,4617.383;i=misc/j20s1_s,maroon;is=s");
                nodeId = 8;
        }
        nodes9: node {
            parameters:
                @display("p=5748.069,3800.4998;i=misc/j20s1_s,navy;is=s");
                nodeId = 9;
        }
        nodes10: node {
            parameters:
                @display("p=5982.176,2789.3574;i=misc/j20s1_s,brown;is=s");
                nodeId = 10;
        }
        nodes11: node {
            parameters:
                @display("p=5608.601,1733.3865;i=misc/j20s1_s,pink;is=s");
                nodeId = 11;
        }
        nodes12: node {
            parameters:
                @display("p=4717.003,901.5602;i=misc/j20s1_s,black;is=s");
                nodeId = 12;
        }

        //锟节碉拷8-99为锟斤拷通锟节点，锟街诧拷锟斤拷8锟斤拷锟斤拷锟斤拷围
        //锟斤拷0锟斤拷通锟节点（围锟斤拷nodes0锟斤拷
        nodes13: node {
            parameters:
                @display("p=1113.228,1029.996;i=misc/j20s1_s;is=s");
                nodeId = 13;
        }
        nodes14: node {
            parameters:
                @display("p=2854.1106,1090.838;i=misc/j20s1_s;is=s");
                nodeId = 14;
        }
        nodes15: node {
            parameters:
                @display("p=2425.7449,1813.0824;i=misc/j20s1_s;is=s");
                nodeId = 15;
        }
        nodes16: node {
            parameters:
                @display("p=1439.5077,3362.172;i=misc/j20s1_s;is=s");
                nodeId = 16;
        }
        nodes17: node {
            parameters:
                @display("p=2649.8896,2819.2434;i=misc/j20s1_s;is=s");
                nodeId = 17;
        }
        nodes18: node {
            parameters:
                @display("p=1185.4769,4617.383;i=misc/j20s1_s;is=s");
                nodeId = 18;
        }
        nodes19: node {
            parameters:
                @display("p=2121.904,5713.202;i=misc/j20s1_s;is=s");
                nodeId = 19;
        }

        //锟斤拷1锟斤拷通锟节碉拷(围锟斤拷nodes1)
        nodes20: node {
            parameters:
                @display("p=3147.9893,4323.5044;i=misc/j20s1_s;is=s");
                nodeId = 20;
        }
        nodes21: node {
            parameters:
                @display("p=4472.934,4896.319;i=misc/j20s1_s;is=s");
                nodeId = 21;
        }
        nodes22: node {
            parameters:
                @display("p=5688.297,3476.7349;i=misc/j20s1_s;is=s");
                nodeId = 22;
        }
        nodes23: node {
            parameters:
                @display("p=7122.8237,2600.0796;i=misc/j20s1_s;is=s");
                nodeId = 23;
        }
        nodes24: node {
            parameters:
                @display("p=5952.2896,1733.3865;i=misc/j20s1_s;is=s");
                nodeId = 24;
        }
        nodes25: node {
            parameters:
                @display("p=4682.1357,493.11856;i=misc/j20s1_s;is=s");
                nodeId = 25;
        }
        nodes26: node {
            parameters:
                @display("p=1215.3629,1648.7096;i=misc/j20s1_s;is=s");
                nodeId = 26;
        }

        // 锟斤拷2锟斤拷围锟侥节点（围锟斤拷nodes2锟斤拷
        nodes27: node {
            parameters:
                @display("p=3103.1602,627.60547;i=misc/j20s1_s;is=s");
                nodeId = 27;
        }
        nodes28: node {
            parameters:
                @display("p=2560.2317,2395.859;i=misc/j20s1_s;is=s");
                nodeId = 28;
        }
        nodes29: node {
            parameters:
                @display("p=1046.009,3043.3884;i=misc/j20s1_s;is=s");
                nodeId = 29;
        }
        nodes30: node {
            parameters:
                @display("p=3536.5068,2963.6924;i=misc/j20s1_s;is=s");
                nodeId = 30;
        }
        nodes31: node {
            parameters:
                @display("p=1653.6906,4682.1357;i=misc/j20s1_s;is=s");
                nodeId = 31;
        }
        nodes32: node {
            parameters:
                @display("p=3103.1602,5249.969;i=misc/j20s1_s;is=s");
                nodeId = 32;
        }
        nodes33: node {
            parameters:
                @display("p=3451.8298,4079.4353;i=misc/j20s1_s;is=s");
                nodeId = 33;
        }

        //锟斤拷3锟斤拷通锟节点（围锟斤拷nodes3锟斤拷
        nodes34: node {
            parameters:
                @display("p=4951.11,4896.319;i=misc/j20s1_s;is=s");
                nodeId = 34;
        }
        nodes35: node {
            parameters:
                @display("p=6156.5107,3546.4688;i=misc/j20s1_s;is=s");
                nodeId = 35;
        }
        nodes36: node {
            parameters:
                @display("p=6550.0093,3043.3884;i=misc/j20s1_s;is=s");
                nodeId = 36;
        }
        nodes37: node {
            parameters:
                @display("p=6206.3203,2022.2842;i=misc/j20s1_s;is=s");
                nodeId = 37;
        }
        nodes38: node {
            parameters:
                @display("p=5185.2163,1090.838;i=misc/j20s1_s;is=s");
                nodeId = 38;
        }
        nodes39: node {
            parameters:
                @display("p=1653.6906,1026.0851;i=misc/j20s1_s;is=s");
                nodeId = 39;
        }
        nodes40: node {
            parameters:
                @display("p=3656.0508,692.3584;i=misc/j20s1_s;is=s");
                nodeId = 40;
        }

        // 锟斤拷4锟斤拷围锟侥节点（围锟斤拷nodes4锟斤拷
        nodes41: node {
            parameters:
                @display("p=2123.8965,2169.2234;i=misc/j20s1_s;is=s");
                nodeId = 41;
        }
        nodes42: node {
            parameters:
                @display("p=801.9403,3421.944;i=misc/j20s1_s;is=s");
                nodeId = 42;
        }
        nodes43: node {
            parameters:
                @display("p=2719.6235,3392.058;i=misc/j20s1_s;is=s");
                nodeId = 43;
        }
        nodes44: node {
            parameters:
                @display("p=1509.2417,4079.4353;i=misc/j20s1_s;is=s");
                nodeId = 44;
        }
        nodes45: node {
            parameters:
                @display("p=2356.011,5165.2925;i=misc/j20s1_s;is=s");
                nodeId = 45;
        }
        nodes46: node {
            parameters:
                @display("p=3397.039,4617.383;i=misc/j20s1_s;is=s");
                nodeId = 46;
        }
        nodes47: node {
            parameters:
                @display("p=5215.1025,4617.383;i=misc/j20s1_s;is=s");
                nodeId = 47;
        }

        // 锟斤拷5锟斤拷围锟侥节点（围锟斤拷nodes5锟斤拷
        nodes48: node {
            parameters:
                @display("p=6216.2827,3949.9294;i=misc/j20s1_s;is=s");
                nodeId = 48;
        }
        nodes49: node {
            parameters:
                @display("p=7048.109,2963.6924;i=misc/j20s1_s;is=s");
                nodeId = 49;
        }
        nodes50: node {
            parameters:
                @display("p=6276.0547,1235.2869;i=misc/j20s1_s;is=s");
                nodeId = 50;
        }
        nodes51: node {
            parameters:
                @display("p=5185.2163,692.3584;i=misc/j20s1_s;is=s");
                nodeId = 51;
        }
        nodes52: node {
            parameters:
                @display("p=1411.614,628.1035;i=misc/j20s1_s;is=s");
                nodeId = 52;
        }
        nodes53: node {
            parameters:
                @display("p=2620.0037,393.49866;i=misc/j20s1_s;is=s");
                nodeId = 53;
        }
        nodes54: node {
            parameters:
                @display("p=2993.5784,2087.037;i=misc/j20s1_s;is=s");
                nodeId = 54;
        }

        // 锟斤拷6锟斤拷围锟侥节点（围锟斤拷nodes6锟斤拷
        nodes55: node {
            parameters:
                @display("p=1479.3557,2540.3079;i=misc/j20s1_s;is=s");
                nodeId = 55;
        }
        nodes56: node {
            parameters:
                @display("p=3103.1602,3421.944;i=misc/j20s1_s;is=s");
                nodeId = 56;
        }
        nodes57: node {
            parameters:
                @display("p=1110.762,4179.055;i=misc/j20s1_s;is=s");
                nodeId = 57;
        }
        nodes58: node {
            parameters:
                @display("p=3566.3928,5937.3467;i=misc/j20s1_s;is=s");
                nodeId = 58;
        }
        nodes59: node {
            parameters:
                @display("p=3900.1196,4119.283;i=misc/j20s1_s;is=s");
                nodeId = 59;
        }
        nodes60: node {
            parameters:
                @display("p=4766.813,4343.428;i=misc/j20s1_s;is=s");
                nodeId = 60;
        }
        nodes61: node {
            parameters:
                @display("p=5369.513,3800.4998;i=misc/j20s1_s;is=s");
                nodeId = 61;
        }

        //锟斤拷7锟斤拷围锟侥节点（围锟斤拷nodes7锟斤拷
        nodes62: node {
            parameters:
                @display("p=6375.6743,2540.3079;i=misc/j20s1_s;is=s");
                nodeId = 62;
        }
        nodes63: node {
            parameters:
                @display("p=6674.534,1529.1656;i=misc/j20s1_s;is=s");
                nodeId = 63;
        }
        nodes64: node {
            parameters:
                @display("p=4682.1357,1329.9258;i=misc/j20s1_s;is=s");
                nodeId = 64;
        }
        nodes65: node {
            parameters:
                @display("p=851.75024,757.1113;i=misc/j20s1_s;is=s");
                nodeId = 65;
        }
        nodes66: node {
            parameters:
                @display("p=3073.2742,244.06879;i=misc/j20s1_s;is=s");
                nodeId = 66;
        }
        nodes67: node {
            parameters:
                @display("p=2913.8823,1813.0824;i=misc/j20s1_s;is=s");
                nodeId = 67;
        }
        nodes68: node {
            parameters:
                @display("p=438.3276,3187.8372;i=misc/j20s1_s;is=s");
                nodeId = 68;
        }

        // 锟斤拷8锟斤拷围锟侥节点（围锟斤拷nodes8锟斤拷
        nodes69: node {
            parameters:
                @display("p=3536.5068,3252.59;i=misc/j20s1_s;is=s");
                nodeId = 69;
        }
        nodes70: node {
            parameters:
                @display("p=1947.5693,4079.4353;i=misc/j20s1_s;is=s");
                nodeId = 70;
        }
        nodes71: node {
            parameters:
                @display("p=2649.8896,5857.651;i=misc/j20s1_s;is=s");
                nodeId = 71;
        }
        nodes72: node {
            parameters:
                @display("p=3900.1196,4502.82;i=misc/j20s1_s;is=s");
                nodeId = 72;
        }
        nodes73: node {
            parameters:
                @display("p=4368.333,4532.706;i=misc/j20s1_s;is=s");
                nodeId = 73;
        }
        nodes74: node {
            parameters:
                @display("p=5812.822,4114.3022;i=misc/j20s1_s;is=s");
                nodeId = 74;
        }
        nodes75: node {
            parameters:
                @display("p=6694.458,2744.5286;i=misc/j20s1_s;is=s");
                nodeId = 75;
        }

        // 锟斤拷9锟斤拷围锟侥节点（围锟斤拷nodes9锟斤拷
        nodes76: node {
            parameters:
                @display("p=6310.9214,1469.3937;i=misc/j20s1_s;is=s");
                nodeId = 76;
        }
        nodes77: node {
            parameters:
                @display("p=6141.5674,3108.1414;i=misc/j20s1_s;is=s");
                nodeId = 77;
        }
        nodes78: node {
            parameters:
                @display("p=1105.781,1329.9258;i=misc/j20s1_s;is=s");
                nodeId = 78;
        }
        nodes79: node {
            parameters:
                @display("p=2560.2317,801.9403;i=misc/j20s1_s;is=s");
                nodeId = 79;
        }
        nodes80: node {
            parameters:
                @display("p=3327.3052,1877.8353;i=misc/j20s1_s;is=s");
                nodeId = 80;
        }
        nodes81: node {
            parameters:
                @display("p=1041.0281,2644.9087;i=misc/j20s1_s;is=s");
                nodeId = 81;
        }
        nodes82: node {
            parameters:
                @display("p=2620.0037,3108.1414;i=misc/j20s1_s;is=s");
                nodeId = 82;
        }

        // 锟斤拷10锟斤拷围锟侥节点（围锟斤拷nodes10锟斤拷
        nodes83: node {
            parameters:
                @display("p=2032.2462,4472.934;i=misc/j20s1_s;is=s");
                nodeId = 83;
        }
        nodes84: node {
            parameters:
                @display("p=1947.5693,5369.513;i=misc/j20s1_s;is=s");
                nodeId = 84;
        }
        nodes85: node {
            parameters:
                @display("p=2993.5784,4079.4353;i=misc/j20s1_s;is=s");
                nodeId = 85;
        }
        nodes86: node {
            parameters:
                @display("p=5180.2354,4343.428;i=misc/j20s1_s;is=s");
                nodeId = 86;
        }
        nodes87: node {
            parameters:
                @display("p=6594.8384,3720.8037;i=misc/j20s1_s;is=s");
                nodeId = 87;
        }
        nodes88: node {
            parameters:
                @display("p=5982.176,2500.4597;i=misc/j20s1_s;is=s");
                nodeId = 88;
        }
        nodes89: node {
            parameters:
                @display("p=6480.2754,1778.2155;i=misc/j20s1_s;is=s");
                nodeId = 89;
        }

        // 锟斤拷11锟斤拷围锟侥节点（围锟斤拷nodes11锟斤拷
        nodes90: node {
            parameters:
                @display("p=5867.613,1414.6028;i=misc/j20s1_s;is=s");
                nodeId = 90;
        }
        nodes91: node {
            parameters:
                @display("p=508.06155,1170.5339;i=misc/j20s1_s;is=s");
                nodeId = 91;
        }
        nodes92: node {
            parameters:
                @display("p=3451.8298,348.66968;i=misc/j20s1_s;is=s");
                nodeId = 92;
        }
        nodes93: node {
            parameters:
                @display("p=3073.2742,2395.859;i=misc/j20s1_s;is=s");
                nodeId = 93;
        }
        nodes94: node {
            parameters:
                @display("p=595.72705,2790.8516;i=misc/j20s1_s;is=s");
                nodeId = 94;
        }
        nodes95: node {
            parameters:
                @display("p=3198.7952,2745.5247;i=misc/j20s1_s;is=s");
                nodeId = 95;
        }
        nodes96: node {
            parameters:
                @display("p=801.9403,4428.105;i=misc/j20s1_s;is=s");
                nodeId = 96;
        }

        // 锟斤拷12锟斤拷围锟侥节点（围锟斤拷nodes12锟斤拷
        nodes97: node {
            parameters:
                @display("p=1509.2417,5937.3467;i=misc/j20s1_s;is=s");
                nodeId = 97;
        }
        nodes98: node {
            parameters:
                @display("p=4308.561,946.38916;i=misc/j20s1_s;is=s");
                nodeId = 98;
        }
        nodes99: node {
            parameters:
                @display("p=5185.2163,348.66968;i=misc/j20s1_s;is=s");
                nodeId = 99;
        }

        //锟斤拷锟斤拷锟斤拷锟斤拷诘锟斤拷歉锟斤拷沤诘悖硷拷锟斤拷锟絤isc/f_35omnet_s
        nodes100: node {
            parameters:
                @display("p=159.39186,64.752945;i=misc/f_35omnet_s;is=s");
                nodeId = 100;
        }
        nodes101: node {
            parameters:
                @display("p=159.39186,114.5629;i=misc/f_35omnet_s;is=s");
                nodeId = 101;
        }
}
