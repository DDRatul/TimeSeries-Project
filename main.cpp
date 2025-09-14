#include<iostream>
#include "CountryTree.h"
#include<string>
#include<vector>
#include<tuple>
#include <unordered_map>
#include <unordered_set>
#include <fstream>
#include <sstream>


int main() {
    CountryTree CT;
    std::string CountryName, CountryCode, seriesName, seriesCode, COMMAND, operation, condition,relation,CountryCode1,CountryCode2;
    int year;
    double data, mean;
	double threshold;

    while (std::cin >> COMMAND) {
        if (COMMAND == "LOAD") {
            std::string filename;
            std::cin >> filename;
            CT.loadData(filename);
        } 
		else if (COMMAND== "INITIALIZE"){
			
			CT.initialize();
		}
		
		else if (COMMAND== "UPDATE_EDGES"){
			
			std::cin>>seriesCode>>threshold>>relation;
			CT. updateedges(seriesCode, threshold, relation);
		}
		else if(COMMAND =="ADJACENT"){
			std::cin >>CountryCode;
			CT.adjacent(CountryCode);
		}
		
		else if (COMMAND =="PATH"){
			std::cin>>CountryCode1>>CountryCode2;
			CT.path(CountryCode1, CountryCode2);
		}
		
		else if (COMMAND =="RELATIONSHIPS"){
			
			std::cin>>CountryCode1>>CountryCode2;
			CT.relationship(CountryCode1, CountryCode2);
		}
		
		else if (COMMAND=="EXIT"){
			
			break;
		}     
}
return 0;
}
