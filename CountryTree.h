#pragma once
#include<iostream>
#include "CountryData.h"
#include<string>
#include<vector>
#include<tuple>
#include <unordered_map>
#include <set>
#include <fstream>
#include <sstream>

#include <functional> 

// Custom hash function for std::tuple<std::string, double, std::string>



class CountryTree {
	
private:

    /*CITATION:
	
	UNDERSTANDING STRUCT: https://www.youtube.com/watch?v=fLgTtaqqJp0 
	https://www.youtube.com/watch?v=9j5KkOC_goQ&t=68s
	
	*/
	
 
    struct TreeNode {
        double minRange, maxRange;  // Range for this single node
        std::string countryNames[512];  // List of country names in this node
        int countryCount;  // Number of countries stored in this node
        TreeNode* left; // pointer to left node
        TreeNode* right; // pointer to right node
        TreeNode(double minR, double maxR);// constructor
    };



    TreeNode* root; // root of the node
    CountryData *countries[512];  // Array storing country data objects
    int numCountries; // count the number of country objects in the array
	std::string lastSeriesCode;  // this variable is a instance of the series_Code from country data class to use during find
    bool occupied[512];
    bool previousoccupied[512];
	
	
	//TREE HELPER______________________________________
	

    TreeNode* buildTreeHelper(double minR, double maxR, std::string countryList[], double means[], int count); //Recursive tree-building helper
	
    void deleteHelper(TreeNode*& node, const std::string& countryName, bool &deleted);   // Helper for deleting country from the tree
	
    void  findHelper(TreeNode* node, double mean, const std::string& operation,  bool &found, std::string printedCountries[], int &printedCount, std::string& seriesCode); // Helper function for FIND command	
	
    double getCountryMean(const std::string& countryName,const std::string& seriesCode);   // Helper function to get the mean of a given country's specific series
	
	void deleteTree(TreeNode* node); // helper function to delete a node
	
	std::string getCountryName(int index);   //Get the name of a country at a specific index

    std::string getCountryCode(int index); // Get the Correct Country Code from CountryData 


    //HASH HELPER_____________________________________
	

    int primaryhash(const std::string& countryCode); // primary hash function

    int secondaryhash(const std::string& countryCode); // secondary hash function in case of collision

    int overallhash(const std::string& countryCode, int i); // the overall hash function
	
	
	//GRAPH HELPER AND VARIABLE____________________________________________
	
    std::unordered_map<std::string, std::unordered_map<std::string,std::set<std::tuple<std::string, double, std::string>>>> edgeRelations; // there are 2 maps, outer map maps the country code and maps with inner map
                                                                                                                                           // which maps the countries with the set of tuples (seriescode, thresold and relation)                                                                                                                                 
    std::unordered_map<std::string, CountryData*> countrynode; // maps the country object to its code

     bool match(double mean, double threshold, const std::string& relation);
     void findMatching(TreeNode* node, std::vector<std::string>& matchingCountries, std::set<std::string>& printed, const std::string& seriesCode, double threshold, const std::string& relation);





//________________________________________________________________________________________________________________



public:


    //_________________________________TREE__________________________________________________
	
    CountryTree();//constructor
	
    ~CountryTree();//destructor
	
    void loadData(const std::string& filename); //Load data into the array
	
    void listCountry(const std::string& countryName);//List time series for a specific country
	
    void buildTreeForSeries(const std::string& seriesCode);// Build a binary tree for a specific time series
	
    void findCountries(double mean, const std::string& operation);// Find countries based on mean values
	
    void deleteCountry(const std::string& countryName);  //Delete a country from the binary tree
	
    void findRange(const std::string& seriesCode);  // Find range for a given time series
	
    void findLimits(const std::string& condition);  //Find countries in the lowest or highest limit

//   __________________HASH_______________________________________


	
	
	//_________________GRAPH_______________________
	void initialize(); // INITIALIZE the nodes
	
    void updateedges(std::string& seriesCode, double threshold, std::string& relation); // update the edges of the countries if matched
	
    void adjacent(std::string &countryCode); // print the names of the adjacent neighbours of a country
	
    void path(std::string &countryCode1, std::string& countryCode2); // looks for any path available in the graph for two countries
	
    void relationship(std::string &countryCode1, std::string& countryCode2); // prints the all edges between two countries
	
	

   
};
