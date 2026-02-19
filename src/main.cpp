#include <iostream>
#include <string>
#include <cstring> 
#include <fstream>
#include <vector>
#include <regex>
#include "GatorAVL.h"
#include <sstream>
#include <unordered_map>
#include <limits>

void printTraversalFunction(std::vector<std::shared_ptr<Node>>& vector) {
	if(vector.empty()) return;
	for(size_t i = 0; i < vector.size()-1; i++) {
		std::cout << (vector[i]->name).substr(1, vector[i]->name.size()-2) << ", ";
	}
	if(vector.size() > 0) std::cout << (vector[vector.size()-1]->name).substr(1, vector[vector.size()-1]->name.size()-2) << std::endl;
}

void operatorHandler(const std::string& function, GatorAVL& tree) {
	std::regex insertRegex("^insert\\s+\"([a-zA-Z\\s]+)\"\\s+(\\d{8})$");

	std::regex removeRegex("^remove\\s+(\\d{8})$");
	std::regex removeInorder("^removeInorder\\s+(\\d+)$");
	std::regex searchNameRegex("^search\\s+\"([a-zA-Z\\s]+)\"$");
	std::regex searchIDRegex("^search\\s+(\\d{8})$");


	if (std::regex_match(function, insertRegex)) { 
		std::string getRidofInsert = function.substr(function.find(" ")+1);
		std::string name_argument = getRidofInsert.substr(0, getRidofInsert.find(" "));
		std::string id_argument = getRidofInsert.substr(getRidofInsert.find(" ")+1);
		bool success = tree.Insert(std::stoi(id_argument), name_argument);
		std::cout << (success ? "successful" : "unsuccessful") << std::endl;
	}
	else if (std::regex_match(function, removeRegex)) { 
		std::string id_argument = function.substr(function.find(" ")+1);
		bool success = tree.Remove(std::stoi(id_argument));
		std::cout << (success ? "successful" : "unsuccessful") << std::endl;
	}
	else if (std::regex_match(function, removeInorder)) {
        std::string id_argument = function.substr(function.find(" ")+1);
        bool success = tree.RemoveInorder(std::stoi(id_argument));
        std::cout << (success ? "successful" : "unsuccessful") << std::endl;
    }
	else if (std::regex_match(function, searchIDRegex)) { 
		std::string id_argument = function.substr(function.find(" ")+1);
		auto id = tree.SearchID(std::stoi(id_argument));
		if(id != nullptr) std::cout << (id->name).substr(1, id->name.size()-2) << std::endl;
		else std::cout << "unsuccessful" << std::endl;
	}
	else if (std::regex_match(function, searchNameRegex)) { 
		std::string name_argument = function.substr(function.find(" ")+1);
		auto vectorNames = tree.SearchName(name_argument);
		if(vectorNames.empty()) std::cout << "unsuccessful" << std::endl;
		else {
			for (auto i : vectorNames) 
				std::cout << i << std::endl;
		}
	}
	else if (function == "printInorder") {
		auto vector = tree.TraverseInorder();
		printTraversalFunction(vector);
	}
	else if (function == "printPreorder") {
		auto vector = tree.TraversePreorder();
		printTraversalFunction(vector);
	}
	else if (function == "printPostorder") {
		auto vector = tree.TraversePostorder();
		printTraversalFunction(vector);
	}
	else if (function == "printLevelCount") {
		std::cout << tree.Height() << std::endl;
	 }
	else {
		std::cout << "unsuccessful Capture " << function  << std::endl;
	}
}


int main() {
	std::string numCommandsStr;
	std::getline(std::cin, numCommandsStr, '\n'); // Read number of commands
	int numCommands = std::stoi(numCommandsStr);
	
	
	GatorAVL tree;
	for(int i = 0; i < numCommands; i++) {
		std::string function;
		std::getline(std::cin, function, '\n');
		std::regex regularExpression(function);
		operatorHandler(function, tree);
	}

    return 0;
}


/*
7
insert "Brandon" 45679999
insert "Brian" 35459999
insert "Briana" 87879999
insert "Bella" 95469999
printInorder
remove 45679999
printInorder

*/
/*
// std::cout << (regularExpression.toString() == insertRegex.toString()) << std::endl;
		
		// auto findFunction = commandMap.find(regularExpression);
		// if(findFunction != commandMap.end()) {
		// 	findFunction->second(i, function);
		// } else {
		// 	std::cout << "unsuccessful " << function << std::endl;
		// }
*/