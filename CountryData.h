#pragma once
#include <iostream>
#include <string>
#include "Timeseries.h"
#include<sstream>
#include<fstream>
#include <cmath>

class CountryData {
	
private:
    // Inner class for the linked list nodes (each node represents a time series)
	
	
    class ListNode {
    public:
        std::string seriesName; //stores the seriesname
        std::string seriesCode; // stores the seriescode
        Timeseries timeseriesData;  // Stores the time series data object
        ListNode* next;  // Pointer to the next node in the list
        ListNode(const std::string& name, const std::string& code) //consturctor of listnode class
            : seriesName(name), seriesCode(code), next(nullptr) {}
    };

    std::string countryname;  // Stores the name of the country
    std::string countrycode;  // Stores the country code
    ListNode* head;  // Head pointer to the linked list of time series
    int numSeries;  // Number of series
	
	
	

public:
    // Constructor and Destructor
    CountryData();
    ~CountryData();

    // Core functionalities
    bool loading(std::stringstream& ss, const std::string& country, const std::string& countryCode);
    void addingData(const std::string& seriesCode, int year, double data); // Adds data to a series
    void updatingData(const std::string& SeriesCode, int year, double data); // Updates data in a series
    void printingData(const std::string& seriesCode); // Prints a specific time series
    void deleteData(const std::string& seriesCode); // Deletes a time series from the country data
    double BiggestData(const std::string& seriesCode); // Finds the time series with the largest mean
    void ListData(); // Prints the country name, code, and all time series names
	
	
	std::string getCountryName()const;
	void setCountryName(const std::string& name);  //  New setter
    void setCountryCode(const std::string& code);  // New setter
	std::string getCountryCode()const;

	
	
};
