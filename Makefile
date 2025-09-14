all: main.cpp CountryTree.cpp 
	g++ -std=c++17 main.cpp CountryData.cpp Timeseries.cpp CountryTree.cpp 
  
  