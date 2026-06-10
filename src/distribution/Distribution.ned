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

package tdma.distribution;

//
// TODO auto-generated type
//
module Distribution
{
    parameters:
        //0:fixed position 1:user designated position 2:random position
        int distributionMode = default(0);
        //used when user designate position, 0:not read 1:read last position
        int readFromCache = default(0);
        //file path for reading position data
        string filePath = default("");
        //file path for reading position data
        string interferePosfilePath = default("");
        @class(Distribution);
}
