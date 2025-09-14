#pragma once
#include<sstream>
#include <iostream>
#include <string>
#include <fstream> // this library is used for load data
#include <cmath>

class Timeseries {
	
private:
    std::string countryName;// this string is used to store the country Name, but I will not use it in project1, but I need them to import data from CSV files, otherwise it wouldnot work
    std::string countryCode;// this string is used to store the country Code, but I will not use it in project1, but I need them to import data from CSV files, otherwise it wouldnot work
    std::string seriesName; // this string is used to store the seriesname code, but I will not use it in project1, but I need them to import data from CSV files, otherwise it wouldnot work
    std::string seriesCode;// this string is used to store the seriesncode, but I will not use it in project1, but I need them to import data from CSV files, otherwise it wouldnot work
    int* years; // this pointer variable will store dynamically allocated data of years
    double* data;// this pointer variable will store dyanmicallly allocated info/data of that corresponding year
    int cap; // this private member variable is used to store capacity of our arrays
    int numelements;// this private member variable is used as 'SIZE' of our array. I didnot name as size because it creates confusion

    void resize(int newcap);// this private member function is used to resize the array depending on the size of our dynamically allocated array
    void sort(int* sortedYears, double* sortedData, int n) const;// this private member function is used to sort our data as per years, to later be used in print and MONOTONIC function
public:
    Timeseries(); // constructor of our class
    ~Timeseries();// destructor of our class

    bool addData(int year, double value); // adding data to our array, helper public function
    bool updateData(int year, double value);// updating data to our array, helper public function
    double mean();// finding out mean of data, helper public function
    void print() const;// printing the data in chronological order, helper public function
    bool isMonotonic() const;// function to determine is the series monotonic or not, public member function
    void bestFit(double& m, double& b)const ;// figuring out the series is fit or not, public member function
    void load(const std::string& filename);// load data from csv files, public member function
 

};
