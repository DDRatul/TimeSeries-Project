
#include<iostream>
#include "CountryTree.h"
#include<string>
#include<vector>
#include<tuple>
#include <unordered_map>
#include <set>
#include <fstream>
#include <sstream>
#include <queue>



CountryTree::CountryTree() : numCountries(0), root(nullptr) {
    for (int i = 0; i < 512; i++) {
        countries[i] = nullptr;
        occupied[i] = false;
        previousoccupied[i] = false;
    }

    //  clear new graph structures
    edgeRelations.clear();
    countrynode.clear();
}


// Destructor
CountryTree::~CountryTree() {
    deleteTree(root);  // Delete BST (Project 3 part)

    for (int i = 0; i < 512; i++) {
        if (countries[i] != nullptr) {  
            delete countries[i];  // Free dynamically allocated country objects
            countries[i] = nullptr;
        }
    }
	 for (int i = 0; i < 512; i++) {
        occupied[i] = false;
        previousoccupied[i] = false;
    }
    root = nullptr;  // Avoid invalid tree access
}



//TreeNode constructor
CountryTree::TreeNode::TreeNode(double minR, double maxR) : minRange(minR), maxRange(maxR), countryCount(0), left(nullptr), right(nullptr) {} 


//hashfunction1

 int CountryTree::primaryhash(const std::string& countryCode){
  
  int D0= countryCode[0]-'A';
  int D1= countryCode[1]-'A';
  int D2= countryCode[2]-'A';

  int W= (D0*26*26)+(D1*26)+D2;
  
  return W%512;

 }

// hash function 2
int CountryTree:: secondaryhash(const std::string& countryCode){
    
   int D0 = countryCode[0] - 'A';
   int D1 = countryCode[1] - 'A';
   int D2 = countryCode[2] - 'A';

   int W = (D0 * 26 * 26) + (D1 * 26) + D2;
   
   int h2=(W / 512) % 512;  // Correct as per the document
   
   if (h2%2==0){
	   return h2+1;
   }
   else{
	   return h2;
}
}

// overall hash function

 int CountryTree::overallhash(const std::string& countryCode, int i){

     return (primaryhash(countryCode) + i * secondaryhash(countryCode)) % 512;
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



//loading data
void CountryTree::loadData(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "failure" << std::endl;
        return;
    }

    std::string line;
    bool inserted = false;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string tempCountryName, tempCountryCode;

        //  Read country name and code
        std::getline(ss, tempCountryName, ',');
        std::getline(ss, tempCountryCode, ',');

        if (tempCountryCode.length() != 3) continue; //  Ignore invalid country codes

        int i = 0;
        int index = primaryhash(tempCountryCode);

        bool alreadyExists = false;

        // Check if country already exists in hash table
        while (i < 512) {
            if (countries[index] == nullptr) {  
                break; //  Stop if empty slot found
            } 
            else if (countries[index]->getCountryCode() == tempCountryCode) {  
                // Country already exists, update data
                countries[index]->loading(ss, tempCountryName, tempCountryCode);
                alreadyExists = true;
                break;
            }

            i++;
            index = overallhash(tempCountryCode, i);
            if (i >= 512) break; // Avoid infinite loop
        }

        if (alreadyExists) continue;  //  Skip insertion if country already exists

        //  If hash table is full, return failure
        if (numCountries >= 512) {
            std::cout << "failurgggge" << std::endl;
            return;
        }

        //  Insert new country in the first empty index found
        countries[index] = new CountryData();
        if (!countries[index]->loading(ss, tempCountryName, tempCountryCode)) {
            delete countries[index];  
            countries[index] = nullptr;
            continue;
        }
		 occupied[index] = true;
        previousoccupied[index] = false;


        inserted = true;
    }

    file.close();

    //  Print success if at least one country was inserted
    std::cout << (inserted ? "success" : "failure") << std::endl;
}








void CountryTree::listCountry(const std::string& countryName) {
    bool found = false;   //boolean value to detect and print failure/success

    for (int i = 0; i < 512; i++) {  //iterating through the country object hash table, until total number of countries

        if (occupied[i] && countries[i] != nullptr && countries[i]->getCountryName() == countryName) {  //get the country name and if it matches with the inputed name
            countries[i]->ListData(); // Only call if valid
            found = true; //boolean flag to true
            break;  // break the loop once found
        }
        }
    

    if (!found) {  // if not found( no country name as parameter), then print failure
        std::cout << "failure" << std::endl;
    }
}












void CountryTree::findRange(const std::string& seriesCode) {
    double minMean = 1e9, maxMean = -1e9; // take the most possible big and small number for min and max range
    bool found = false;  //boolean flag

    for (int i = 0; i < 512; i++) {  //  Iterate over hash table
        if (occupied[i] && countries[i]) {  // Check valid entry
            double mean = countries[i]->BiggestData(seriesCode);  //  Get the mean for the specific series
            if (mean > 0) {  //  Ignore invalid (-1) values, as they carry mean of 0.0
                if (mean < minMean) minMean = mean; // update minimum to mean
                if (mean > maxMean) maxMean = mean; //update maximum to mean until hit ends the object array
                found = true; // boolean flag to true
            }
        }
    }

    if (!found) {
        std::cout << "failure" << std::endl;  // No valid countries found
    } else {
        std::cout << minMean << " " << maxMean << std::endl; //  Correct min-max range
    }
}












void CountryTree::findLimits(const std::string& condition) {
    if (!root) {  // If tree is empty, print failure
        std::cout << "failure" << std::endl;
        return;
    }

    TreeNode* node = root;
    while (node) {  //  Traverse only while valid nodes exist
        if (condition == "lowest" && node->left) { // as per BST rule, if its lower than parent, traverse node to left
            node = node->left;  //  Move left for lowest
        } else if (condition == "highest" && node->right) { // as per BST rule, if its higher than parent, traverse node to right
            node = node->right;  //  Move right for highest
        } else {
            break;  //  Stop when leaf node is reached
        }
    }

    if (node && node->countryCount > 0) {  // print the name of the countries that are present on that node (leaf node)
        for (int i = 0; i < node->countryCount; i++) { 
            std::cout << node->countryNames[i] << " "; 
        }
        std::cout << std::endl; // print a endline after function exists
    } else {
        std::cout << "failure" << std::endl;  //  No valid country found
    }
}



/* CITATION

In developing the buildTreeForSeries function, I was struggling to understand the process of constructing a binary tree to organize countries based on specific series data. To gain insights, I consulted various resources on binary tree structures and their implementation in C++. These references provided foundational knowledge on tree construction, node management, and data partitioning strategies.​Also, TAS in office hours helped me clarifying how to construct the BST, as I never learnt BST before, I learnt in in this term of ECE 250

Additionally, I engaged in discussions with AI language models, such as OpenAI's ChatGPT, to clarify specific aspects of the tree-building process. These interactions offered diverse perspectives and explanations, enhancing my comprehension of the subject matter.​

It's important to note that while these resources and tools informed my understanding, the code implementation of the buildTreeForSeries function is original. I did not directly copy any code from external sources or AI-generated content. Instead, I synthesized the information gathered to develop a solution tailored to the project's requirements.​

References:

OpenAI. (2025). ChatGPT  https://chat.openai.com
By integrating knowledge from reputable sources and interactive AI tools, I was able to design and implement the buildTreeForSeries function effectively, ensuring it met the desired specifications without directly replicating external code. ( I NEVER ASKED GPT TO WRITE CODE FOR ME, I ASKED FOR CLARIFICATION OF THE INSTRUCTIONS). 

HERE IS A DEMO REPLY OF GPT:
Why Are Countries Only Stored in Leaf Nodes?
Binary Tree Construction Rule

The tree is built recursively by splitting the data range into two halves.
The internal (middle) nodes only store the range of values (min/max) but do not store actual country names.
Leaf Nodes Contain Country Names

The actual country names are stored only in the leaves where the splitting stops.
This ensures that each country belongs to a distinct range.
How Internal Nodes Work

Each internal node only acts as a separator, ensuring that:
Left subtree → Countries with lower means.
Right subtree → Countries with higher means.


*/






void CountryTree::buildTreeForSeries(const std::string& seriesCode) {
    std::string countryNames[512]; //country names to store in the tree
    double means[512]; // store the means of the countries for this series Code   
    int count = 0; // this counts the number of countries inserted in the tree

    double minMean = 1e9, maxMean = -1e9; // take large and small value for max and mean
	
	lastSeriesCode = seriesCode; // now we copy the instance of seriesCode to lastseriescode to use it later on find function


    for (int i = 0; i < 512; i++) {  //  iterate through the hash table
        if (occupied[i] && countries[i]) {   // if country exists
            double mean = countries[i]->BiggestData(seriesCode); // get the mean of the country for that seriescode
            if (mean >= 0) { 
                countryNames[count] = countries[i]->getCountryName(); // store that country name into our Countrynames array
                means[count] = mean; // insert the country's mean into our mean array 
                count++; // increase the count once a new country name is inserted

                if (mean < minMean) minMean = mean; // figure out the minimum mean for the root range
                if (mean > maxMean) maxMean = mean; // figure out the maximum mean  for the root range
            }
        }
    }

    if (count == 0) {  // if there are no country name, return 
        return;
    }

    if (root) { // if there was a tree already there, call the delete function to delete the whole tree
        deleteTree(root); // delete the root pointer of the tree
        root = nullptr; // set root to null pointer to avoid memory leak
    }

    root = buildTreeHelper(minMean, maxMean, countryNames, means, count); // call the helper function to build the tree from root recursively

}






    CountryTree::TreeNode* CountryTree::buildTreeHelper(
    double minR, double maxR, std::string countryNames[], double means[], int count) {
    
    if (count == 0) { // if there are no country name, return a null pointer
		return nullptr;
	}		

    TreeNode* node = new TreeNode(minR, maxR); // create a new node
    node->countryCount = count; //get the total number of countries

    for (int i = 0; i < count; i++) { // copy the name of the all countries to our the node
        node->countryNames[i] = countryNames[i];
    }

    if (count == 1) return node;  //  Stop recursion when only one country remains

    double midRange = (minR + maxR) / 2.0; // get the middle range ( as split by half) to construct the binary tree
    
    std::string leftList[512], rightList[512]; //fixed size array for the children nodes (country name)according to mean value
    double leftMeans[512], rightMeans[512]; //fixed size array for the children nodes (their mean value)according to mean value
    int leftCount = 0, rightCount = 0; // counter for left and right nodes

    for (int i = 0; i < count; i++) { // iterate through all of the country names with its names
        if (means[i] < midRange) { // if the mean is less than the middle of the range, as per BST rule, send them to the left
            leftList[leftCount] = countryNames[i]; //update the county names which means are less than middle range
            leftMeans[leftCount] = means[i];//update the means of the countries which means are less than middle range
            leftCount++; //update the total number of countries going to the left (according to left)
        } else {  // if the mean is higher than the middle of the range, as per BST rule, send them to the right
            rightList[rightCount] = countryNames[i];//update the county names which means are higher than middle range
            rightMeans[rightCount] = means[i];//update the means of the countries which means are higher than middle range
            rightCount++; //update the total number of countries going to the right (according to right)
    }
	}

    // Ensure at least one item goes in both left and right partitions
    if (leftCount == 0 || rightCount == 0) {
		return node;
	}

    node->left = buildTreeHelper(minR, midRange, leftList, leftMeans, leftCount); // recruse to build to left tree node where minimum is the first bound of range and max is midrange
    node->right = buildTreeHelper(midRange, maxR, rightList, rightMeans, rightCount);// recruse to build to right tree node where midrange is the first bound of range and max is mixrange value

    return node; // return the tree node once built and only 1/0 country remains on the left or right node(leaf)
}













void CountryTree::findCountries(double mean, const std::string& operation) {
    if (!root) {  // Ensure a tree exists, if not print failure
        std::cout << "failure" << std::endl;
        return;
    }

    bool found = false; //boolean flag to track the found country
    std::string printedCountries[512]; // Static array to track printed countries
    int printedCount = 0; //track counter to already printed countries

    findHelper(root, mean, operation, found, printedCountries, printedCount, lastSeriesCode); // call the helper function to find the desired countries, its a private member function

    if (found) {
        std::cout << std::endl; // Move to the next line after printing all matching countries
    } else {
        std::cout << std::endl; // Print a blank line if no country matches
    }
}



//  Recursive Helper for `findCountries`
void CountryTree::findHelper(TreeNode* node, double mean, const std::string& operation,bool &found, std::string printedCountries[], int &printedCount, std::string& seriesCode) {
    
	
	
	
	if (!node) return;// if there is no node, return

    for (int i = 0; i < node->countryCount; i++) { // iterate through all country objects to get the names
        std::string country = node->countryNames[i];

        double countryMean = getCountryMean(country, seriesCode); // get the mean of the Country for that time-series
    
        bool match = false;     // boolean flag for floating-point comparison

        //conditions testing
        if (operation == "equal" && std::abs(countryMean - mean) < 1e-3) { //when mean is equal with the Country mean
            match = true;
        } 
        else if (operation == "less" && countryMean < mean - 1e-3) {  
            //  Ensure it's strictly less (avoid values classified as "equal")
            match = true;
        } 
        else if (operation == "greater" && countryMean > mean + 1e-3) {  
            //  Ensure it's strictly greater (avoid values classified as "equal")
            match = true;
        }

        // Check if the country was already printed, as they can be printed multiple times during recursion, as a same country may appear many times
        if (match) {
			
            bool alreadyPrinted = false;
            for (int j = 0; j < printedCount; j++) {  // tracking through number of printed countries
                if (printedCountries[j] == country) { // when it sees the country is already printed, breaks to avoid duplication
                    alreadyPrinted = true; // set the already printed flag to true, indicating it was already printed before
                    break;
                }
            }

            // Print the country name only if it's not already printed
            if (!alreadyPrinted) {
                if (found) std::cout << " ";  // Ensure spacing between names
                std::cout << country;
                printedCountries[printedCount++] = country; // inserting the country to printedcount array indicating the country name is already printed, to avoid duplication
                found = true;
            }
        }
    }

    // Continue searching recursively
    findHelper(node->left, mean, operation, found, printedCountries, printedCount, lastSeriesCode); // recurse left to find the countries
    findHelper(node->right, mean, operation, found, printedCountries, printedCount, lastSeriesCode);// recurse left to find the countries
}










// Delete a country from the binary tree
void CountryTree::deleteCountry(const std::string& countryName) {
    if (!root) {  // If no tree exists
        std::cout << "failure" << std::endl;
        return;
    }

    bool deleted = false;
    deleteHelper(root, countryName, deleted);

    if (deleted) {
        std::cout << "success" << std::endl;
    } else {
        std::cout << "failure" << std::endl;  // If country wasn't found in tree
    }
}





// Recursive helper to delete a country from the tree
// Recursive helper to delete a country from the tree
void CountryTree::deleteHelper(TreeNode*& node, const std::string& countryName, bool &deleted) {
    if (!node) return;

    // Remove the country from this node if found
    int newCount = 0; // new variable to count the number of countries with the deleted one
    for (int i = 0; i < node->countryCount; i++) { // traverse the tree
        if (node->countryNames[i] != countryName) { // if the country is not matched witht he targeted country
            node->countryNames[newCount++] = node->countryNames[i];  // Keep non-deleted countries by moving the country to the array using the newCount
        } else {
            deleted = true;  // the desired country has been found and removed as it is not removed
        }
    }
    node->countryCount = newCount;// set total number of countries according to new count (except deleted one)

    // Recursively delete from left and right subtrees
    deleteHelper(node->left, countryName, deleted); // recurse left to delete the country once found same way
    deleteHelper(node->right, countryName, deleted);// recurse right to delete the country once found same way

    // If this node has no nodes on left and right and thus  is a leaf, delete it
    if (node->countryCount == 0 && !node->left && !node->right) { // if this particular leaf node (storing one country name) has not more children, delete the whole node to make the space free and avoiding memory leak
        delete node;
        node = nullptr;
    }
}


double CountryTree::getCountryMean(const std::string& countryName,const std::string& seriesCode) {
    for (int i = 0; i < 512; i++) {  // Search directly in hash table
        if (occupied[i] && countries[i] && countries[i]->getCountryName() == countryName) { 
            		
            return countries[i]->BiggestData(seriesCode);
        }
    }
    return 0.0; 
}





void CountryTree::deleteTree(TreeNode* node) {
    if (!node) return; // if no node remains, return
    deleteTree(node->left); // go right and delete the node
    deleteTree(node->right); // go right and delete the node
    delete node; // delete the node of the BST
}






// GRAPH_______________________________________________________



 void CountryTree::initialize() {
        countrynode.clear(); // clear the existing graph nodes
        edgeRelations.clear(); // clear the edge relation maps, thus it clears all edges between the nodes

        for (int i = 0; i < 512; i++) { // loop through hash table
            if (occupied[i] && countries[i]) { // if countey exists
                std::string code =countries[i]->getCountryCode(); // get the code of the country
                countrynode[code] =countries[i]; // map the country object with the country code, thus country maps with its code
            }
        }

        std::cout << "success" << std::endl;
    }



void CountryTree::updateedges(std::string& seriesCode, double threshold, std::string& relation) {

    
    buildTreeForSeries(seriesCode);  //  Build BST for the seriesCode
    std::tuple<std::string, double, std::string> rel = std::make_tuple(seriesCode, threshold, relation); // initialize the tuple

    bool added = false; // boolean flag to track added

    // Collect matching countries using BST traversal
    std::vector<std::string> matchingCountries;
    std::set<std::string> printed; // Track already added

    findMatching(root, matchingCountries, printed, seriesCode, threshold, relation);
 
    // Now add edges for all pairs in matchingCountries
    for (size_t i = 0; i < matchingCountries.size(); ++i) { // now ireate the vector string 
        for (size_t j = i + 1; j < matchingCountries.size(); ++j) { // iterating i+1 avoids self edges
            std::string code1 = "", code2 = ""; // country code variable

            for (int k = 0; k < 512; ++k) { // itreate through the hash table
                if (occupied[k] && countries[k]) { // if the country is available
                    if (countries[k]->getCountryName() == matchingCountries[i]) // if the country is in our vector string thus it matches with the relationship condition
                        code1 = countries[k]->getCountryCode(); // get the code of the matched country
                    if (countries[k]->getCountryName() == matchingCountries[j])  // get the name of the second member if its matched
                        code2 = countries[k]->getCountryCode(); // get the code of the next matched country
                }
            }

            if (code1 != "" && code2 != "") { // if the country codes are not empty aka match found between two countries, create a edge between them
                if (!edgeRelations[code1][code2].count(rel)) {  // checks if the relationship already exists, if not , continue aka count ==0
                    edgeRelations[code1][code2].insert(rel); // // insert the relationship tuple to match with the two country codes
                    edgeRelations[code2][code1].insert(rel); // undirected graph, so do the same thing oppositely, then they are connected with an edge 
                    added = true; // at least one relationship is added
                }
            }
        }
    }

    std::cout << (added ? "success" : "failure") << std::endl; // if one relation is added, print success, otherwise failure
}







 
    void CountryTree::adjacent(std::string &CountryCode){

    // Check if the given country code exists in the graph
    if (countrynode.find(CountryCode) == countrynode.end()) {
        std::cout << "failure" << std::endl;
        return;
    }

    // Check if the country has any neighbors
    if (edgeRelations[CountryCode].empty()) {
        std::cout << "none" << std::endl;
        return;
    }

    // Loop through all neighbors of this country
    for (const auto& entry : edgeRelations[CountryCode]) {
        // entry.first = neighbor's country code (like "USA")
        // entry.second = set of relationships between this country and the neighbor

        std::string neighborCode = entry.first;

        // Get the name from the node and print it
        std::cout << countrynode[neighborCode]->getCountryName() << " ";
    }

    std::cout << std::endl;
}
    


/*  CITATION:



  I USED BFS ALGORITHM HERE TO IMPLEMENT PATH FUNCTION, THIS FUNCTION HAS BEEN TAUGHT IN THE CLASS OF ECE 259 BY PROFESSOR HUANG
  I HAVE APPLIED THIS STRATEGY HERE DIRECTLY



*/

void CountryTree::path(std::string& countryCode1, std::string& countryCode2) {
    if (countrynode.find(countryCode1) == countrynode.end() || countrynode.find(countryCode2) == countrynode.end()) { // look for the any of two countries in the countrynode map, if at least one is no found, 
                                                                                                                      // then path is not possible, print failure
        std::cout << "false" << std::endl;
        return;
    }

    std::queue<std::string> q; // create a queue to look for countries
    std::set<std::string> visited; // create a set of visited neighbours
    q.push(countryCode1); // push the first country into the queue
    visited.insert(countryCode1); // mark the country as visited

    while (!q.empty()) {  // upto when there are no more countries in the queue
        std::string current = q.front();  // mark the first country of the queue as front
        q.pop(); // FIFO structure, pops the current country to check

        if (current == countryCode2) { // if the current country matches with the second country, path found
            std::cout << "true" << std::endl; // print true
            return;
        }
        // if doesnot match, proceed
        for (const auto& neighbor : edgeRelations[current]) { // explore the neighbours of the current country
            if (visited.find(neighbor.first) == visited.end()) { // if the first neighbour is not in the visited set aka, not seen yet
                q.push(neighbor.first); // push that neighbour to the queue
                visited.insert(neighbor.first); // mark the neighbour country as visited
            }
        }
    }

    std::cout << "false" << std::endl; // queue is empty and no path found return false, aka no path found
}




void CountryTree::relationship(std::string& countryCode1, std::string& countryCode2) {
    if (edgeRelations[countryCode1].find(countryCode2) == edgeRelations[countryCode1].end()) { // this opens the inner map for that countrycode1, and looks for country code 2 for any relationship
                                                                                             // if checking ends with no countrycode2 found in the map, print none
        std::cout << "none" << std::endl;
        return; // returns
    }

    const auto& relationships = edgeRelations[countryCode1][countryCode2]; // retrieves the set of relationships (tuples) between countryCode1 and countryCode2.
    for (const auto& rel : relationships) { // loop through every relationships of the both country
        std::cout << "(" << std::get<0>(rel) << " " << std::get<1>(rel) << " " << std::get<2>(rel) << ") ";  // prints each element of the tuple, get 0,1,2 prints seriescode, thresold, and relation respectively
    }
    std::cout << std::endl;
}





bool CountryTree::match(double mean, double threshold, const std::string& relation) { // this is the helper function of update edges
        if (relation == "greater") return mean > threshold; // if relation is greater, returns mean> thresold
        if (relation == "less") return mean < threshold; // if relation is less, returns mean< thresold
        if (relation == "equal") return std::abs(mean - threshold) < 1e-3; // if relation is equal, returns the mean with an tolerance of 1e-3
        return false; // if nothing matches, return false
    }



void CountryTree::findMatching(TreeNode* node, std::vector<std::string>& matchingCountries, std::set<std::string>& printed, const std::string& seriesCode, double threshold, const std::string& relation) {
    if (!node) return;

    for (int i = 0; i < node->countryCount; i++) {
        std::string name = node->countryNames[i];
        double mean = getCountryMean(name, seriesCode);

        if (match(mean, threshold, relation)) {
            if (printed.find(name) == printed.end()) {
                matchingCountries.push_back(name);
                printed.insert(name);
            }
        }
    }

    findMatching(node->left, matchingCountries, printed, seriesCode, threshold, relation);
    findMatching(node->right, matchingCountries, printed, seriesCode, threshold, relation);
}











