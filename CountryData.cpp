#include "CountryData.h"
#include <iostream>
#include <fstream>
#include <limits>
#include<sstream>
#include <cmath>


// Constructor
CountryData::CountryData() : head(nullptr), numSeries(0) {} // set head to nullptr, number of series code is 0 initially (default constructor)




// Destructor
CountryData::~CountryData() {
    ListNode* current = head;  //current node pointer to head of linked list
    while (current) { //while current node pointer is not null
        ListNode* temp = current; // create a temporary pointer to store current node pointer to avoid memory leak
        current = current->next; // move to the next node of current node
        delete temp; // delete the temp pointer, thus clearing all of the linkedlist pointers at the end of the while loop (when current is null pointer)
    }
}

/*
    CITATION:

    While implementing the `load` function to read and process CSV files in C++, I encountered difficulties 
    in correctly parsing data, specifically handling commas (`,`) and distinguishing between different fields.
    To gain insights into proper file handling, I referred to external resources.

    References:
    - YouTube Video: "Reading CSV Files in C++" (https://www.youtube.com/watch?v=wRj9PZ2wyZI&t=206s)
    - C++ Documentation: `<fstream>`, `<sstream>`, and `getline()` methods for file parsing.

    These resources helped me understand how to handle CSV data using `std::ifstream`, `std::getline()`, 
    and `std::stringstream`. However, an issue persisted where data fields were being misread due to improper 
    handling of delimiters. 

    To debug this, I sought assistance from OpenAI's ChatGPT, where I asked:
    *"Is there any segmentation fault in my code?"* 
    The AI response indicated that commas were not being processed correctly, which was causing 
    parsing errors. The suggested solution involved utilizing:
    
    1. `std::getline()` Function:
       - Purpose: Reads a full line from an input stream and extracts it as a string.
       - Usage: Helps in breaking down CSV data by reading line-by-line.
       - Syntax:
       ```cpp
       std::getline(file, line); // Reads an entire line from the file
       ```

    2. `std::stringstream` (`ss`):
       - Purpose: Acts as an intermediate buffer to extract individual fields from a string.
       - Usage: Once a line is read using `std::getline()`, it can be processed using `std::stringstream` 
         to extract values separated by commas.
       - Syntax:
       ```cpp
       std::stringstream ss(line); // Convert the line into a stream for further parsing
       ```

    3. Handling CSV Delimiters (`std::getline()` with `,` separator):
       - Purpose: Extract individual fields from a CSV-formatted string.
       - Usage: Reads data between commas, allowing structured parsing.
       - Syntax:
       ```cpp
       std::getline(ss, field, ','); // Extracts data until the next comma
       ```

    4. `peek()` and `ignore()` Functions (from `<fstream>`):
       - Purpose: Helps in properly skipping unwanted delimiters.
       - `peek()`: Allows checking the next character without extracting it.
       - `ignore()`: Skips unwanted characters like commas.
       - Syntax:
       ```cpp
       if (ss.peek() == ',') ss.ignore(); // Skip the next comma if present
       ```

    These combined techniques ensured accurate parsing of CSV data, avoiding segmentation faults 
    and incorrect data storage. THEN IT SHOWED A CODE DEMO IN PROJECT ENVIRONMENT

    Note: I did not copy any code directly from external sources. The referenced materials served 
    as a guideline to help understand and resolve the issues in my implementation.
*/

bool CountryData::loading(std::stringstream& ss, const std::string& country, const std::string& countryCode) {
    // Set the country name and code correctly
    if (countryname.empty()) {
        countryname = country;
        countrycode = countryCode;
    }

    bool found = false;

    ListNode* tail = head;
    if (tail) {
        while (tail->next) {
            tail = tail->next;
        }
    }

    std::string seriesNameload, seriesCodeload;
    while (std::getline(ss, seriesNameload, ',') && std::getline(ss, seriesCodeload, ',')) {
        //  Check if series already exists
        ListNode* current = head;
        bool exists = false;
        while (current) {
            if (current->seriesName == seriesNameload) {
                exists = true;
                break;
            }
            current = current->next;
        }

        if (exists) {
            continue; // Skip adding duplicate series
        }

        // ✅ Insert only if series is unique
        ListNode* newNode = new ListNode(seriesNameload, seriesCodeload);

        int year = 1960;
        double value;
        while (ss >> value) {
            newNode->timeseriesData.addData(year, value);
            year++;
            if (ss.peek() == ',') ss.ignore();
        }

        if (!head) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        numSeries++;
        found = true;
    }

    return found;
}






// LIST function 
void CountryData::ListData() {
    if (!head) { // if there are no nodes, return
        return;
    }
    std::cout << countryname << " " << countrycode; //print the country name and its country code first
	
    ListNode* current = head; //current node pointer to head of linked list
    while (current) { //while current node is not nullpointer
        std::cout << " " << current->seriesName; // print a space and then serially traverese linkedlist to detect series Names and print them all
        current = current->next; // move to the next node of linked list
    }
    std::cout << std::endl;  // End the line after printing all series names
}











// Add Data function
void CountryData::addingData(const std::string& Seriescode, int year, double data) {
    ListNode* current = head;//current node pointer to head of linked list
 
    while (current) { //while current node is not nullpointer
        if (current->seriesCode == Seriescode) { //traverse the linked list to find if seriescode exists
            bool success = current->timeseriesData.addData(year, data); //create a boolean variable to detect the output of addData function of the timeseries and call it to add year data of the seriescode
         
            if (success) { //if addData return true, print success
                std::cout << "success" << std::endl;
            } else {
                std::cout << "failure" << std::endl; //if addData return true, print success
            }
            return;// return after adding data
        }
        current = current->next; // move to the next node of linked list
    }
 
    std::cout << "failure" << std::endl; // If seriesCode not found
}












// Update Data function
void CountryData::updatingData(const std::string& SeriesCode, int year, double data){
	
    ListNode* current = head; //current node pointer to head of linked list
	
    while (current) { //while current node is not nullpointer
        if (current->seriesCode == SeriesCode) { //traverse the linked list to find if seriescode exists
            bool success=current->timeseriesData.updateData(year, data); //create a boolean variable to detect the output of updateData function of the timeseries and call it to update data of the seriescode
            if (success){ // if update return true, print success
				std::cout<<"success"<<std::endl;
			}
			else{
				std::cout<<"failure"<<std::endl; //if update return false, print failure
        }
		return; // return after updating data
		}
        current = current->next;// move to the next node of linked list
    
}
 std::cout << "failure" << std::endl;  // if seriescode is not found, print failure
} 










// Print Data function
void CountryData::printingData(const std::string& Seriescode) {
    ListNode* current = head; //current node pointer to head of linked list
    while (current) { //while current node is not nullpointer
        if (current->seriesCode == Seriescode) { //traverse the linked list to find if seriescode exists
            current->timeseriesData.print(); //if found, call the print function from timeseries class to print year and corresponding data of the seriecode
            return; // return after printing data
        }
        current = current->next; // move to the next node of linked list
    }
    std::cout << "failure" << std::endl;
}










//Delete Data function
void CountryData::deleteData(const std::string& Seriescode) {
    ListNode* current = head; //current node pointer to head of linked list
    ListNode* prev = nullptr; // create a previous node to linked list and set it to nullpointer

    while (current) { //while current node is not nullpointer
        if (current->seriesCode == Seriescode) { // iterate through the linked list and try to find if the seriescode is present
            if (prev) { // if previous node is not nullpointer
                prev->next = current->next; // set the next node of previous to the next node of current node
            } else {
                head = current->next; // if previous node is nullpointer, then set the head pointer to the next node of current node
            }
            delete current;// delete the current node
            numSeries--; // decrement the total number of seriescode by 1 as deleted
            std::cout << "success" << std::endl;
            return;
        }
        prev = current; // set the previous node pointer to current ( to delete once found)
        current = current->next; // move to the next (until seriescode not found, traverese the linked list)
    }
    std::cout << "failure" << std::endl; // print failure if the series code is not found
}




double CountryData::BiggestData(const std::string& seriesCode){
    double maxMean = 0; // Initialize to a very low value
    ListNode* current = head;

    while (current) {
        if (current->seriesCode == seriesCode) {  //  Check only for the given seriesCode
            double mean = current->timeseriesData.mean();
            if (mean > maxMean) {
                maxMean = mean;
            }
        }
        current = current->next;
    }

    return (maxMean == -1e9) ? -1 : maxMean;  //  Return -1 if no matching series found
}





std::string CountryData::getCountryName()const  { 
 return countryname; 
 } 


void CountryData::setCountryName(const std::string& name) {
    countryname = name;
}

void CountryData::setCountryCode(const std::string& code) {
    countrycode = code;
}

std::string CountryData::getCountryCode()const  { 
 return countrycode; 
 }
