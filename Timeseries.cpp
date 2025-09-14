#include "Timeseries.h"
#include <fstream>
#include <cmath>



// Constructor!!!!!!!!!!


Timeseries::Timeseries() : years(nullptr), data(nullptr), cap(2), numelements(0) {
    years = new int[cap]; // dynamically allocate array for storing the year data
    data = new double[cap]; // dynamically allocate array for storing the data of that corresponding year
}




// Destructor!!!!!!!!!!!!!!
Timeseries::~Timeseries() {
    delete[] years; // delete and free the address of dynamically allocated array from call stack
    delete[] data; // delete and free the address of dynamically allocated array from call stack
}



//SORTING FUNCTION!!!!!

/*

    CITATION:

    Here I used the selection sort algorithm which was taught to us during ECE-150. I remembered the algorithm,
    but for confirming I saw that video again ,also was a bit confused so asked chatGPT AI that how selection sort 
    nested loops works. I didnot copy any code.

    Link: https://www.youtube.com/watch?v=6yTKpcJQ1wM&feature=youtu.be
    https://ece.uwaterloo.ca/~ece150/Lecture_materials/

*/
void Timeseries::sort(int* years, double* data, int n) const {
    // Using selection sort to sort the arrays
    for (int i = 0; i < n - 1; ++i) {   // Outer loop: moves the "sorted boundary" to the right
        // Find the index of the smallest element in the unsorted portion
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {   // Inner loop: scans the "unsorted portion"
            if (years[j] < years[minIndex]) {  // Compare current element to the smallest found so far
                minIndex = j;  // Update the index of the smallest element
            }
        }

        // Swap the smallest element with the first unsorted element
        if (minIndex != i) {  // Only swap if a smaller element was found
            // Swap years
            int tempYear = years[i];
            years[i] = years[minIndex];
            years[minIndex] = tempYear;

            // Swap corresponding data
            double tempData = data[i];
            data[i] = data[minIndex];
            data[minIndex] = tempData;
        }
    }
}






//RESIZE FUNCTION!!!!!!!!!!!!!!


void Timeseries::resize(int newcap) {
    if (newcap <= cap) {    // if newcapacity is less than capacity, returns the function, this ensures newcapacity never goes below 2
        return;
    }

    int* newyears = new int[newcap]; // dynamically allocating new pointer array, to avoid memory leak
    double* newdata = new double[newcap];// dynamically allocating new pointer array, to avoid memory leak

    for (int i = 0; i < numelements; i++) { //looping to shift old data to new array
        newyears[i] = years[i];
        newdata[i] = data[i];
    }

    delete[] years; // delete the pointer address of old data
    delete[] data;// delete the pointer address of old data

    years = newyears; //copy the new year data to the private member variable 
    data = newdata;//copy the new data to the private member variable 
    cap = newcap;//copy the new cap to the private member variable 
}





//LOAD!!!!!!!!!!!!!!!!!!!!!!!


/*

    CITATION:

    I was unsure of how to load a CSV file into C++ program. I saw a online video tutorial in youtube how
    to load CSV files to a C++ program (fstream). It indicated me the way to do that.

    Link: https://www.youtube.com/watch?v=wRj9PZ2wyZI&t=206s, it just showed me guideline. but it was causing
    me error, file was not currectly loaded, so I asked chat.open.Ai about the fault, saying "is there
    any segmentation fault here" , it replied the COMMAS (,) was not being correctly handeled.
    So it told me about the peek and ignore function of <fstream library>. it replied,

    "1. peek() Function
Purpose: Allows you to look at the next character in the input stream without extracting it (i.e., the character remains in the input buffer).
Return Value: Returns the next character from the input stream as an int (or EOF if the end of the stream is reached).
Usage: It's useful for inspecting a character before deciding how to handle it.
Syntax:

int peek();
Example:

#include <iostream>
#include <fstream>

int main() {
    std::ifstream file("example.txt");
    if (file.is_open()) {
        char nextChar = file.peek(); // Look at the next character
        std::cout << "The next character is: " << nextChar << std::endl;"


    "2. Purpose of ignore()
The function is used solely for skipping characters from an input stream, such as cin or an ifstream. It doesn’t return the skipped characters; instead, it leaves the stream in a state where you can continue reading the remaining data.
Syntax
void ignore(streamsize n = 1, int delim = EOF);
n (optional): The number of characters to skip. Defaults to 1 if not provided.
delim (optional): The delimiter at which skipping stops. Defaults to EOF.
How It Works
The ignore() function skips up to n characters in the stream.
If the delim character is encountered before n characters are skipped, ignore() stops skipping.
Examples of ignore()
1. Skipping a Fixed Number of Characters

#include <iostream>
using namespace std;

int main() {
    string input = "Hello, World!";
    istringstream stream(input); // Simulate input stream
    char firstChar;

    stream >> firstChar; // Read the first character: 'H'
    stream.ignore(5);    // Skip the next 5 characters ("ello,")
    char nextChar;
    stream >> nextChar;  // Read the next character after skipping

    cout << "First character: " << firstChar << endl;  // Output: H
    cout << "Next character: " << nextChar << endl;    // Output: W
    return 0;
}

    "
    I didnot copy any CODE

*/
void Timeseries::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "failure" << std::endl;
        return;
    }

    std::string line, temp;
    int year = 1960;  // ✅ Start year (assuming dataset has values from 1960-2023)
    double value;
    numelements = 0;  // ✅ Reset stored data

    // ✅ Skip metadata (Country Name, Country Code, Series Name, Series Code)
    std::getline(file, temp);  // Skip first line

    while (file >> value) {  // ✅ Read only numerical values
        if (numelements == cap) {
            resize(cap * 2);
        }
        years[numelements] = year++;
        data[numelements] = value;
        ++numelements;

        if (file.peek() == ',') {  // ✅ Skip commas
            file.ignore();
        }
    }

    file.close();

    if (numelements > 0) {
        std::cout << "success" << std::endl;
    } else {
        std::cout << "failure" << std::endl;
    }
}





// Add Data!!!!!!!!!!!!!!!!!!
bool Timeseries::addData(int year, double value) {
 
    for (int i = 0; i < numelements; i++) {
        if (years[i] == year) { // if the year already exists in timeseries
            if (data[i] != -1) { // if the data is valid
           
                return false; // Stop immediately if valid data exists
            } else {
             // if invalid data exists, update the data
                 data[i] = value; // updating the invalid data with valid data (here, value)
                 return true; // Stop after successfully updating invalid data
            }
        }
    }
       if (value==-1){ // if we want to add invalid data, immediately return the function saying success, without storing the data
      
        return true;
    }

    // Resize if needed, when size=capacity
    if (numelements == cap) {
        resize(cap * 2);
    }

    years[numelements] = year;//if the year doesnot exists, add it into our year array
    data[numelements] = value;// add data for the corresponding year
    ++numelements; // increase the size of our array, when we add a new data 
    return true;

}



bool Timeseries::updateData(int year, double value) {
    for (int i = 0; i < numelements; i++) {
        if (years[i] == year) { // Checiking if the year exists
            if (data[i] == -1) { // If the existing data is -1 (invalid)
              return false;
               // Do not allowing  updating invalid data by returning
            }

            if (value == -1) { //I Acknowledge if value is invalid, I update it but not storing it, then the output will be success
                return true;
            }

            // Update valid data into the array
            data[i] = value;
          
            return true;
        }
    }

    // If the year is not found, output is failure
return false;
}



// Mean!!!!!!!!!!!!!!!!!!
double Timeseries::mean() {


    double sum = 0.0;// variable to count the sum
    int validCount = 0;// this variable will count the number of valid data (excluding invalid ones)

    for (int i = 0; i < numelements; ++i) { //iterating through the data array to find out invalid data and count sum
        if (data[i] != -1) { //excluding invalid data
            sum += data[i]; // counting total of the data
            ++validCount;// counting number of valid data in our series
        }
    }

    if (validCount == 0) { // if there are no valid data, print failure as no mean for invalid data
        return 0.0;
    }

    double result = sum / validCount; // to get the mean, divide the total by number of valid data, and store them in the variable result
    return result;// return mean value
}





// Print Data!!!!!!!!!!!!!!!!!1
void Timeseries::print() const {
    if (numelements == 0) { // No data in the series
        std::cout << "failure" << std::endl;
        return;
    }

    sort(years, data, numelements); // sort the array calling sort private function


    bool hasValidData = false;// to detect invalid data
    for (int i = 0; i < numelements; ++i) {
        if (data[i] != -1) { // Print only valid data, excluding invalids
            std::cout << "(" << years[i] << "," << data[i] << ") "; 
            hasValidData = true; // only true for valid data
        }
    }

    if (!hasValidData) { // No valid data found
        std::cout << "failure" << std::endl;
    } else {
        std::cout << std::endl; // End the line after printing
    }
}





// Is Monotonic!!!!!!!!!!!!!!!!!!!
bool Timeseries::isMonotonic() const {
    if (numelements == 0) { // No data in the series
        std::cout << "failure" << std::endl;
        return false;
    }

    // Sort the original arrays (modifies years and data directly)
    sort(years, data, numelements);

    bool increasing = true, decreasing = true; // Assume both monotonic initially
    bool foundValid = false; // To track if valid data exists
    double lastValid;

    for (int i = 0; i < numelements; ++i) {
        if (data[i] == -1) {
            continue; // Skip invalid data
        }

        if (!foundValid) {
            lastValid = data[i]; // Initialize the first valid data
            foundValid = true;
            continue;
        }

        if (data[i] > lastValid) {
            decreasing = false; // If current > lastValid, not decreasing
        }
        if (data[i] < lastValid) {
            increasing = false; // If current < lastValid, not increasing
        }

        lastValid = data[i]; // Update lastValid
    }

    if (!foundValid) { // No valid data found
        std::cout << "failure" << std::endl;
        return false;
    }

    if (increasing || decreasing) { // Check monotonicity
        std::cout << "series is monotonic" << std::endl;
        return true;
    } else {
        std::cout << "series is not monotonic" << std::endl;
        return false;
        }
}






// Best Fit!!!!!!!!!!!!!!!!!!!!
void Timeseries::bestFit(double& m, double& b) const {
  
    double sumX = 0.0, sumY = 0.0, sumXY = 0.0, sumXX = 0.0; // variables to store sums and multiplications
    int validCount = 0;// counter variable to count valid data

    for (int i = 0; i < numelements; ++i) {
        if (data[i] == -1){
            continue;// skip the invalid data
            }

        sumX += years[i]; // adds year data
        sumY += data[i];// adds data corresponding to year
        sumXY += years[i] * data[i]; // multiply year data and its data from the array
        sumXX += years[i] * years[i]; // multiply the year data two times
        ++validCount; //if valid data found, increment the counter by 1
    }

    if (validCount==0) { // if no valid data found, print failure
        std::cout << "failure" << std::endl;
        m = 0.0;// set m to zero when no valid data
        b = 0.0;// set b to zero when no valid data
        return;
    }

    m = (validCount * sumXY - sumX * sumY) / (validCount * sumXX - sumX * sumX); // finding out m as per instructions
    b = (sumY - m * sumX) / validCount; // finding out b as per instructions

    std::cout << "slope is " << m << " intercept is " << b << std::endl; // return as m=slope and b=intercept
}





